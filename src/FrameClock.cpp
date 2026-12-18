// FrameClock.cpp : see FrameClock.h

#include "stdafx.h"
#include "FrameClock.h"
#include "Settings.h"

#include <dxgi.h>
#include <process.h>
#include <wrl/client.h>

#pragma comment(lib, "dxgi.lib")

using Microsoft::WRL::ComPtr;

namespace {

// One per start: the thread owns it and deletes it when it ends. A thread that
// does not end at once when stopped (a display wait can be slow) is left to end
// by itself; its generation is then old and it posts nothing more.
struct Clock {
	HANDLE hStop;
	LONG lGen;
	HWND hWnd;
	UINT uId;
};

HANDLE g_hThread = NULL;
Clock *g_pClock = NULL;
volatile LONG g_lGen = 0;
volatile LONG g_lPending = 0;          // posted, not yet started
volatile LONGLONG g_llPosted = 0;      // QPC when it was posted
volatile LONG g_lDepth = 0;            // OnTimer calls running (nested in modal loops)
volatile LONGLONG g_llStarted = 0;     // QPC when the outermost one started

LONGLONG Now() {
	LARGE_INTEGER t;
	::QueryPerformanceCounter( &t );
	return t.QuadPart;
}

double Seconds( LONGLONG llTicks ) {
	static LARGE_INTEGER f;
	if (f.QuadPart == 0) ::QueryPerformanceFrequency( &f );
	return llTicks / (double) f.QuadPart;
}

// The DXGI output of the monitor, or NULL.
ComPtr<IDXGIOutput> FindOutput( HMONITOR hMon ) {
	ComPtr<IDXGIFactory1> pFactory;
	if (FAILED( ::CreateDXGIFactory1( IID_PPV_ARGS( &pFactory ) ) )) return NULL;
	ComPtr<IDXGIAdapter1> pAdapter;
	for (UINT a = 0; pFactory->EnumAdapters1( a, &pAdapter ) != DXGI_ERROR_NOT_FOUND; a++) {
		ComPtr<IDXGIOutput> pOutput;
		for (UINT o = 0; pAdapter->EnumOutputs( o, &pOutput ) != DXGI_ERROR_NOT_FOUND; o++) {
			DXGI_OUTPUT_DESC desc;
			if (SUCCEEDED( pOutput->GetDesc( &desc ) ) && desc.Monitor == hMon) return pOutput;
		}
	}
	return NULL;
}

// Whether a tick may be posted now (see FrameClock.h).
bool MayPost( LONGLONG now ) {
	// a tick that never starts was dropped: CMainFrame::PreTranslateMessage drops the
	// main window's messages while one of the game's dialogs is open
	if (g_lPending && Seconds( now - g_llPosted ) < 0.1) return false;
	if (g_lDepth > 0) return Seconds( now - g_llStarted ) > 0.1;
	return true;
}

unsigned __stdcall ClockThread( void *pParam ) {
	Clock *pClock = (Clock *) pParam;
	const double dPeriod = 1.0 / GetFrameRate();
	HANDLE hTimer = ::CreateWaitableTimerExW( NULL, NULL, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS );
	if (hTimer == NULL) hTimer = ::CreateWaitableTimerW( NULL, FALSE, NULL );
	HMONITOR hMon = NULL;
	ComPtr<IDXGIOutput> pOutput;
	LONGLONG llLastPost = 0, llLastBlank = 0, llLastLook = 0;
	double dBlank = 0;  // seconds between blanks, averaged
	while (::WaitForSingleObject( pClock->hStop, 0 ) == WAIT_TIMEOUT) {
		LONGLONG now = Now();
		// the window may move to another display: look again every two seconds
		if (llLastLook == 0 || Seconds( now - llLastLook ) > 2.0) {
			llLastLook = now;
			const HMONITOR hNow = ::MonitorFromWindow( pClock->hWnd, MONITOR_DEFAULTTONEAREST );
			if (hNow != hMon || pOutput == NULL) {
				hMon = hNow;
				pOutput = FindOutput( hMon );
				dBlank = 0;
			}
		}
		bool bBlank = false;
		if (pOutput != NULL) {
			bBlank = SUCCEEDED( pOutput->WaitForVBlank() );
			// a display that is off may not wait at all: then use the timer
			if (bBlank && llLastBlank != 0 && Seconds( Now() - llLastBlank ) < 0.001) bBlank = false;
		}
		if (!bBlank) {
			LARGE_INTEGER due;
			due.QuadPart = -(LONGLONG) (dPeriod * 1e7);  // relative, in 100 ns
			if (hTimer == NULL || !::SetWaitableTimer( hTimer, &due, 0, NULL, NULL, FALSE ))
				::Sleep( (DWORD) (dPeriod * 1000) );
			else {
				const HANDLE h[2] = { pClock->hStop, hTimer };
				if (::WaitForMultipleObjects( 2, h, FALSE, INFINITE ) == WAIT_OBJECT_0) break;
			}
		}
		now = Now();
		if (bBlank) {
			if (llLastBlank != 0) {
				const double d = Seconds( now - llLastBlank );
				if (d > 0.002 && d < 0.05) dBlank = dBlank == 0 ? d : dBlank * 0.9 + d * 0.1;
			}
			llLastBlank = now;
		} else llLastBlank = 0;
		// on a display faster than FrameRate, every second, third... blank
		if (llLastPost != 0 && Seconds( now - llLastPost ) < dPeriod - (bBlank ? dBlank / 2 : 0.001)) continue;
		if (pClock->lGen != g_lGen || !MayPost( now )) continue;
		g_llPosted = now;
		::InterlockedExchange( &g_lPending, 1 );
		if (!::PostMessage( pClock->hWnd, WM_TIMER, pClock->uId, 0 )) ::InterlockedExchange( &g_lPending, 0 );
		llLastPost = now;
	}
	if (hTimer != NULL) ::CloseHandle( hTimer );
	::CloseHandle( pClock->hStop );
	delete pClock;
	return 0;
}

}

UINT FrameClockStart( HWND hWnd, UINT uId ) {
	FrameClockStop();
	Clock *pClock = new Clock;
	pClock->hStop = ::CreateEvent( NULL, TRUE, FALSE, NULL );
	pClock->lGen = g_lGen;
	pClock->hWnd = hWnd;
	pClock->uId = uId;
	g_lPending = 0;
	if (pClock->hStop == NULL) { delete pClock; return 0; }
	g_hThread = (HANDLE) _beginthreadex( NULL, 0, ClockThread, pClock, 0, NULL );
	if (g_hThread == NULL) {
		::CloseHandle( pClock->hStop );
		delete pClock;
		return 0;
	}
	g_pClock = pClock;
	::SetThreadPriority( g_hThread, THREAD_PRIORITY_ABOVE_NORMAL );
	return uId;
}

void FrameClockStop() {
	if (g_hThread == NULL) return;
	::InterlockedIncrement( &g_lGen );
	::SetEvent( g_pClock->hStop );  // the thread runs until this, so g_pClock is still there
	g_pClock = NULL;
	::WaitForSingleObject( g_hThread, 300 );
	::CloseHandle( g_hThread );
	g_hThread = NULL;
}

FrameClockTick::FrameClockTick() {
	::InterlockedExchange( &g_lPending, 0 );
	if (::InterlockedIncrement( &g_lDepth ) == 1) g_llStarted = Now();
}

FrameClockTick::~FrameClockTick() {
	::InterlockedDecrement( &g_lDepth );
}
