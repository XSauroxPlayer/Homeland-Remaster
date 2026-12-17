// FileErorrs.cpp - report on file errors

#include "stdafx.h"
#include "afxwin.h"
#include "Homeland.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


void FileError( CFileException *e ) {
	if (e->m_cause == CFileException::fileNotFound) {
		CString msg;
		msg.Format( "%s not found.", (LPCSTR) e->m_strFileName );
		AfxMessageBox( msg );
	} else {
		CString msg;
		msg.Format( "Problems with file %s", (LPCSTR) e->m_strFileName );
		AfxMessageBox( msg );
	}
	e->Delete();

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame != NULL) {
		pMainFrame->DestroyWindow();
		PostQuitMessage( 2 );
	} else ExitProcess( 2 );
}
