//***************************************************************************
// assert.cpp
// written by Patrick Wyatt
//***************************************************************************


#include "stdafx.h"
#include "Homeland.h"
#include "MainFrm.h"

//#pragma hdrstop


//***************************************************************************
//***************************************************************************
void __cdecl app_fatal(const char * pszFmt,...) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	int iQuit = 1;
	if (pszFmt) {
		char szBuf[256];
		va_list args;
		va_start(args,pszFmt);
		wvsprintf(szBuf,pszFmt,args);
		va_end(args);

		// must turn off repaint or other problems will occur
		if (pMainFrame != NULL) pMainFrame->m_iFatalError = 1;

		/*
		if (MessageBox(NULL, szBuf, "Error", 
			MB_ICONWARNING | MB_RETRYCANCEL | MB_TASKMODAL | MB_SETFOREGROUND | MB_TOPMOST ) 
			== IDRETRY) iQuit = 0;
			*/
		if (AfxMessageBox(szBuf, 
			MB_ICONWARNING | MB_RETRYCANCEL | MB_TASKMODAL | MB_SETFOREGROUND | MB_TOPMOST ) 
			== IDRETRY) iQuit = 0;
	}

	if (iQuit) {
		ExitProcess(1);
	}
	else if (pMainFrame != NULL) pMainFrame->m_iFatalError = 0;
}

int iDebugFileOpen;

void debug_assert(int nLineNo, const char * pszFile, const char * pszFail, int iOK) {
	if (!iDebugFileOpen) return;

	CString szSourceFile( pszFile );
	int iBackSlash = szSourceFile.ReverseFind('\\'); 
	if (iBackSlash > 0) szSourceFile = 
		szSourceFile.Right( szSourceFile.GetLength() - iBackSlash - 1 ); 
	CString szMsg;
	szMsg.Format("%d:%s %s\n", nLineNo, szSourceFile, pszFail );
	if (!iOK) szMsg = szMsg + CString(" FAILED");

	CFile DebugFile;
	if (iDebugFileOpen==1) {
		// open for first time
		iDebugFileOpen = 2;
		if (!DebugFile.Open( "DebugInfo.txt", CFile::modeWrite | CFile::modeCreate )) return;
	} else {
		if (!DebugFile.Open( "DebugInfo.txt", CFile::modeReadWrite )) return;
	}

	DebugFile.SeekToEnd();
	CArchive DebugArchive( &DebugFile, CArchive::store );
	DebugArchive.WriteString( szMsg );
	DebugArchive.Close();
	DebugFile.Close();
}

//***************************************************************************
//***************************************************************************
void assert_ignore() {
}
#if ENABLE_ASSERT && EXTENDED_ASSERT
void assert_fail(int nLineNo,const char * pszFile,const char * pszFail) {
	CString szSourceFile( pszFile );
	int iBackSlash = szSourceFile.ReverseFind('\\'); 
	if (iBackSlash > 0) szSourceFile = 
		szSourceFile.Right( szSourceFile.GetLength() - iBackSlash - 1 ); 

	app_fatal("assertion failed (%d:%s)\n%s",nLineNo, szSourceFile, pszFail);
}
#elif ENABLE_ASSERT
void assert_fail(int nLineNo,const char * pszFile) {
	app_fatal("assertion failed (%d:%s)",nLineNo,pszFile);
}
#endif
