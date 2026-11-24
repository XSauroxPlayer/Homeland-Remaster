#include "stdafx.h"
#include "fileio.h"
#include "MainFrm.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CString GetBasePath() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	return pMainFrame->base_dir;
}