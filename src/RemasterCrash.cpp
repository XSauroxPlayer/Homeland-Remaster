// RemasterCrash.cpp : test aid, HOMELAND_CRASHLOG=<file> writes where a fatal exception happened.
//
// An exception inside a window message (the game's timer runs the whole world from there) does not
// reach an unhandled-exception filter on x64: Windows ends the program (0xC000041D, or a plain exit
// code). A vectored handler sees it first. Only the kinds that are never part of normal play are
// logged (access violation, stack overflow, divide by zero...), with the call stack, by name when
// the .pdb is next to the exe.

#include "stdafx.h"
#include <dbghelp.h>
#pragma comment( lib, "dbghelp.lib" )

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

namespace {

char s_szLog[MAX_PATH];

bool IsFatal( DWORD dwCode )
{
	switch (dwCode) {
	case EXCEPTION_ACCESS_VIOLATION: case EXCEPTION_STACK_OVERFLOW: case EXCEPTION_INT_DIVIDE_BY_ZERO:
	case EXCEPTION_ILLEGAL_INSTRUCTION: case EXCEPTION_ARRAY_BOUNDS_EXCEEDED: case EXCEPTION_PRIV_INSTRUCTION:
	case EXCEPTION_IN_PAGE_ERROR: case 0xC0000409:  // stack buffer overrun / fail fast
		return true;
	}
	return false;
}

EXCEPTION_RECORD s_Record;
CONTEXT s_Context;
HANDLE s_hThread;

void Line( FILE *f, HANDLE hProcess, DWORD64 dwAddr )
{
	char buf[sizeof( SYMBOL_INFO ) + 256] = {};
	SYMBOL_INFO *pSym = (SYMBOL_INFO *) buf;
	pSym->SizeOfStruct = sizeof( SYMBOL_INFO );
	pSym->MaxNameLen = 255;
	DWORD64 dwDisp = 0;
	IMAGEHLP_LINE64 line = { sizeof( line ) };
	DWORD dwLineDisp = 0;
	fprintf( f, "  %p %s", (void *) dwAddr, SymFromAddr( hProcess, dwAddr, &dwDisp, pSym ) ? pSym->Name : "?" );
	if (SymGetLineFromAddr64( hProcess, dwAddr, &dwLineDisp, &line ))
		fprintf( f, "  %s:%lu", line.FileName, line.LineNumber );
	fprintf( f, "\n" );
}

// Runs on a thread of its own: the faulting thread may have no stack left (a stack overflow).
// Returns 0 when a C++ exception never went through the game's own code (Windows throws and
// catches a few of its own): nothing is written then.
DWORD WINAPI Report( void * )
{
	HANDLE hProcess = GetCurrentProcess();
	SymSetOptions( SYMOPT_LOAD_LINES | SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS );
	static bool s_bSym = false;
	if (!s_bSym) s_bSym = SymInitialize( hProcess, NULL, TRUE ) != FALSE;
	CONTEXT ctx = s_Context;
	STACKFRAME64 frame = {};
#ifdef _WIN64
	const DWORD dwMachine = IMAGE_FILE_MACHINE_AMD64;
	frame.AddrPC.Offset = ctx.Rip; frame.AddrFrame.Offset = ctx.Rbp; frame.AddrStack.Offset = ctx.Rsp;
#else
	const DWORD dwMachine = IMAGE_FILE_MACHINE_I386;
	frame.AddrPC.Offset = ctx.Eip; frame.AddrFrame.Offset = ctx.Ebp; frame.AddrStack.Offset = ctx.Esp;
#endif
	frame.AddrPC.Mode = frame.AddrFrame.Mode = frame.AddrStack.Mode = AddrModeFlat;
	// the first frames, then the last ones (a recursion repeats in between)
	CArray<DWORD64> addrs;
	while (addrs.GetSize() < 200000 && StackWalk64( dwMachine, hProcess, s_hThread, &frame, &ctx, NULL,
		SymFunctionTableAccess64, SymGetModuleBase64, NULL ))
		addrs.Add( frame.AddrPC.Offset );
	const DWORD64 dwBase = (DWORD64) GetModuleHandle( NULL );
	const DWORD64 dwEnd = dwBase + ((IMAGE_NT_HEADERS *) (dwBase + ((IMAGE_DOS_HEADER *) dwBase)->e_lfanew))->OptionalHeader.SizeOfImage;
	bool bOurs = s_Record.ExceptionCode != 0xE06D7363;
	for (int i = 0; i < addrs.GetSize() && !bOurs; i++) bOurs = addrs[i] >= dwBase && addrs[i] < dwEnd;
	if (!bOurs) return 0;
	FILE *f = NULL;
	if (fopen_s( &f, s_szLog, "a" ) != 0 || f == NULL) return 1;
	fprintf( f, "exception %08lX at %p", s_Record.ExceptionCode, s_Record.ExceptionAddress );
	if (s_Record.ExceptionCode == EXCEPTION_ACCESS_VIOLATION && s_Record.NumberParameters >= 2)
		fprintf( f, " (%s %p)", s_Record.ExceptionInformation[0] ? "writing" : "reading",
			(void *) s_Record.ExceptionInformation[1] );
	fprintf( f, "\n" );
	fprintf( f, "%d frames\n", (int) addrs.GetSize() );
	for (int i = 0; i < addrs.GetSize(); i++) {
		if (i == 30 && addrs.GetSize() > 80) {
			fprintf( f, "  ...\n" );
			i = (int) addrs.GetSize() - 50;
		}
		Line( f, hProcess, addrs[i] );
	}
	fclose( f );
	return 1;
}

LONG CALLBACK OnException( EXCEPTION_POINTERS *pInfo )
{
	// only the first (old code may catch some with catch (...)); HOMELAND_CRASHLOG_CPP=n: also the
	// first n C++ exceptions (MFC's CException and the like, most of them caught and harmless)
	static LONG s_lCount = 0, s_lCpp = 0;
	static const LONG s_lCppMax = [] { char sz[16]; return GetEnvironmentVariableA( "HOMELAND_CRASHLOG_CPP", sz, sizeof( sz ) ) ? atol( sz ) : 0L; }();
	const DWORD dwCode = pInfo->ExceptionRecord->ExceptionCode;
	if (dwCode == 0xE06D7363) {
		if (s_lCpp >= s_lCppMax) return EXCEPTION_CONTINUE_SEARCH;
	} else if (!IsFatal( dwCode ) || InterlockedIncrement( &s_lCount ) > 1) return EXCEPTION_CONTINUE_SEARCH;
	s_Record = *pInfo->ExceptionRecord;
	s_Context = *pInfo->ContextRecord;
	if (s_hThread == NULL)
		DuplicateHandle( GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &s_hThread, 0, FALSE, DUPLICATE_SAME_ACCESS );
	HANDLE h = CreateThread( NULL, 1 << 20, Report, NULL, 0, NULL );
	if (h != NULL) {
		DWORD dwWritten = 0;
		if (WaitForSingleObject( h, 60000 ) == WAIT_OBJECT_0 && GetExitCodeThread( h, &dwWritten ) && dwWritten
			&& dwCode == 0xE06D7363)
			s_lCpp++;
		CloseHandle( h );
	}
	return EXCEPTION_CONTINUE_SEARCH;
}

struct Install {
	Install() {
		if (!GetEnvironmentVariableA( "HOMELAND_CRASHLOG", s_szLog, sizeof( s_szLog ) )) return;
		AddVectoredExceptionHandler( 1, OnException );
		FILE *f = NULL;
		if (fopen_s( &f, s_szLog, "w" ) == 0 && f != NULL) fprintf( f, "watching\n" ), fclose( f );
	}
} s_Install;

}  // namespace
