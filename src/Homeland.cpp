// Homeland.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"
#include "object.h"
#include "map.h"
#include "member.h"
#include "player.h"
#include <math.h>
#include "Splash.h"
#include "DDString.h"
#include "Bitmap.h"
#include "DMouse.h"
#include "AboutDlg.h"
#include "DInput.h"
#include <crtdbg.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define TIMERTICK 42 // = 24 fps
//#define TIMERTICK 21 // = 12 fps

/////////////////////////////////////////////////////////////////////////////
// CHomelandApp

BEGIN_MESSAGE_MAP(CHomelandApp, CWinApp)
	//{{AFX_MSG_MAP(CHomelandApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	// Standard print setup command
	ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHomelandApp construction

int CDDString::m_iCharHeight;
int CDDString::m_iCharWidth;

CHomelandApp::CHomelandApp() : m_pMouse( NULL )
{
	// Place all significant initialization in InitInstance
	// set the character size for the font
	//CDDString::m_iCharHeight = 13;
	//CDDString::m_iCharWidth = 12;

	CDDString::m_iCharHeight = 16; //14;
	CDDString::m_iCharWidth = 9;


    /* 
     * Set the debug-heap flag to keep freed blocks in the
     * heap's linked list - This will allow us to catch any
     * inadvertent use of freed memory
     */
	/*
	int tmpDbgFlag;
	tmpDbgFlag = _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG);
	tmpDbgFlag |= _CRTDBG_DELAY_FREE_MEM_DF;
	tmpDbgFlag |= _CRTDBG_LEAK_CHECK_DF;
	tmpDbgFlag |= _CRTDBG_CHECK_ALWAYS_DF;
	_CrtSetDbgFlag(tmpDbgFlag);
	*/
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CHomelandApp object

CHomelandApp theApp;

int iDebugMode;
/////////////////////////////////////////////////////////////////////////////
// CHomelandApp initialization

// for debuggin purposes
extern int iDebugFileOpen;

BOOL CHomelandApp::InitInstance()
{
	int new_world = 0;
	m_lOldTime = timeGetTime();

	// prompt to set it in debug mode
	iDebugMode = 0;
	iDebugFileOpen = 0;
#if DEBUG_ASSERT
	if (AfxMessageBox("Try to debug?", MB_YESNO | MB_DEFBUTTON2 ) == IDYES) {
		//iDebugMode = 1;
		iDebugFileOpen = 1;
	}
#endif

	SetDialogBkColor();        // Set dialog background color to gray

	// CG: The following block was added by the Splash Screen component.
	/*
	{
		CCommandLineInfo cmdInfo;
		ParseCommandLine(cmdInfo);

		CSplashWnd::EnableSplashScreen(cmdInfo.m_bShowSplash);
	}
	*/

	SetThreadPriority( THREAD_PRIORITY_HIGHEST );

	// Create main window
	if (iDebugMode) {
		AfxMessageBox( "Create main window" );
	}
	m_pMainWnd = new CMainFrame;
	if (m_pMainWnd == NULL) {
		AfxMessageBox("Could not allocate enough memory");
		return FALSE;
	}
	if (((CMainFrame*)m_pMainWnd)->Create( /*m_pszAppName*/ ))
	{
		CMainFrame *pMainFrame = (CMainFrame *) m_pMainWnd;
		pMainFrame->ShowWindow(m_nCmdShow);
		pMainFrame->UpdateWindow();
		//m_pMainWnd->SetIcon( LoadIcon( AFX_IDI_STD_HLANDFRAME ), TRUE );

		return TRUE;
	}
	return FALSE;

/*
#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif
*/

	/*
	//_CrtSetBreakAlloc(437);
    //_crtBreakAlloc = 437;

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.


	LoadStdProfileSettings();  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	CSingleDocTemplate* pDocTemplate;
	pDocTemplate = new CSingleDocTemplate(
		IDR_MAINFRAME,
		RUNTIME_CLASS(CHomelandDoc),
		RUNTIME_CLASS(CMainFrame),       // main SDI frame window
		RUNTIME_CLASS(CHomelandView));
	AddDocTemplate(pDocTemplate);

	// Enable DDE Execute open
	EnableShellOpen();
	RegisterShellFileTypes(TRUE);

	CString key( "Homeland Games");
	SetRegistryKey( key );

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;

	// Enable drag/drop open
	m_pMainWnd->DragAcceptFiles();
	*/

	return TRUE;
}



// App command to run the dialog
void CHomelandApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CHomelandApp commands


int CHomelandApp::ExitInstance() 
{
	if (m_pMouse != NULL) delete m_pMouse, m_pMouse = NULL;
	
	return CWinApp::ExitInstance();
}

BOOL CHomelandApp::OnIdle(LONG lCount) 
{
	/*
    long lNewTime =timeGetTime();
	long lHelp = TIMERTICK - (lNewTime - m_lOldTime);
	
    if (lHelp>0)
		Sleep(lHelp);
	
	((CMainFrame *)m_pMainWnd)->UpdateFrame();
    m_lOldTime= lNewTime;
	*/
	
	return CWinApp::OnIdle(lCount);
}
