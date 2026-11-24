// GroupControls.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "Bitmap.h"
#include "Credits.h"
#include "Globals.h"
#include "MainFrm.h"
#include "DMouse.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGroupOrdering dialog


CCredits::CCredits(CWnd* pParent /*=NULL*/)
	: m_pBackgroundImage( NULL ), m_pCredits( NULL ), m_pMenu( NULL), 
	m_pThread( NULL )
{
	//{{AFX_DATA_INIT(CGroupOrdering)
	//}}AFX_DATA_INIT

	// create window
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_POPUP | WS_VISIBLE,
		0, 
		0, 
		640, 
		480, 
		AfxGetMainWnd()->GetSafeHwnd(),0)) return;

	/*
	// OK button
	CPoint ptOK( 480, 410 );
	m_OK.UseSystemMemory();
	m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptOK.x, ptOK.y, ptOK.x+140, ptOK.y+39), this, IDC_OK ) ;
	m_OK.LoadBitmaps( IDB_OK_NORM, IDB_OK_MOUSE );
	*/

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = this;
	hwnd_prev = pMainFrame->m_hWnd;
	pMainFrame->m_bDialog = TRUE;
	m_pWnd = pParent;
}


CCredits::~CCredits()
{
	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage, m_pBackgroundImage = NULL;
	if (m_pCredits != NULL) delete m_pCredits, m_pCredits = NULL;
	if (m_pMenu != NULL) delete m_pMenu, m_pMenu = NULL;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = m_pWnd;
	if (m_pWnd == NULL) pMainFrame->m_bDialog = FALSE;

	if (m_pThread != NULL) delete m_pThread, m_pThread = NULL;
}


BEGIN_MESSAGE_MAP(CCredits, CDDialog)
	//{{AFX_MSG_MAP(CCredits)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_WM_KEYDOWN()
	ON_WM_LBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// GroupOrdering message handlers

static int iDone;

UINT CreditsThreadProc( LPVOID pParam ) {
	CCredits *pCreditsWnd = (CCredits *) pParam;

	// Construct lists of items - must be after DirectDraw 'cause I use pointers to
	// the images in the lists
	pCreditsWnd->m_iCount=0;
	iDone = 0;
	for (int i=1; i<490 && !iDone; i++) {
		Sleep( 17 );
		pCreditsWnd->OnPaint();
		pCreditsWnd->m_iCount++;
	}

	return 0; // thread completed sucessfully
}

int CCredits::DoModal() {

	CDDialog::DoModal();

	// create background image
	m_pBackgroundImage = new Image();
	m_pBackgroundImage->UseSystemMemory();
	m_pBackgroundImage->m_iNoColorKey = 1; 
	m_pBackgroundImage->SetColorKey( 0 );
	m_pBackgroundImage->Set( 640, 480, 0, 0, IDB_BACKGROUND_MENU_CLEAR, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();

	// create credits image (superposed over background)
	m_pMenu = new Image();
	m_pMenu->UseSystemMemory();
	//m_pCredits->SetColorKey( 0 );
	m_pMenu->Set( 334, 423, 0, 0, IDB_MENU10, 1, 1 );
	m_pMenu->DirectDrawInit();

	// create credits image (superposed over background)
	m_pCredits = new Image();
	m_pCredits->UseSystemMemory();
	//m_pCredits->SetColorKey( 0 );
	m_pCredits->Set( 260, 487, 0, 0, IDB_CREDITS_SCROLL, 1, 1 );
	m_pCredits->DirectDrawInit();

	// start a thread for image creation
	m_pThread = AfxBeginThread( CreditsThreadProc, this, 
		THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED );
	m_pThread->m_bAutoDelete = FALSE;
	m_pThread->m_pMainWnd = AfxGetMainWnd();
	m_pThread->SetThreadPriority( THREAD_PRIORITY_BELOW_NORMAL );
	m_pThread->ResumeThread();

	m_pThread->SetThreadPriority( THREAD_PRIORITY_HIGHEST );

	/*
	// now catch up the thread
	DWORD dwExitCode = STILL_ACTIVE;
	while (dwExitCode == STILL_ACTIVE) {
		::GetExitCodeThread( m_pThread->m_hThread, &dwExitCode);
	}
	*/

    return RunModalLoop( MLF_SHOWONIDLE );

}


void CCredits::OnOK() 
{
	EndModalLoop( IDOK );
}

void CCredits::OnPaint() 
{
	if (m_pBackgroundImage == NULL) return;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	int iFlip = (pMainFrame->screen_mode == EXCLUSIVE) ? 1 : 0;

	// draw background
	CRect rcThis( 0, 0, 640, 480 );
	CRect rcDest( 0, 0, 640, 480 );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface( -iFlip ), ptDest, rcDest,
		rcThis, 0, 0 );

	// draw menu
	int iWidth = m_pMenu->width;
	int iHeight = m_pMenu->height;
	int iY = 240, iX = 320;
	iX -= iWidth / 2;
	int iYMenu = iY - iHeight / 2;
	rcThis = CRect( 0, 0, iWidth, iHeight );
	rcDest = CRect( iX, iYMenu, iX + iWidth, iYMenu + iHeight );
	ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
	m_pMenu->put( GetPrimaryDDSurface( -iFlip ), ptDest, rcDest,
		rcThis, 0, 0 );

	// draw credits
	iWidth = m_pCredits->width;
	iHeight = m_pCredits->height;
	iX = 320 - iWidth / 2;
	iY = 340 + iYMenu - m_iCount;
	rcThis = CRect( 0, 0, iWidth, iHeight );
	rcDest = CRect( iX, 83+iYMenu, iX + iWidth, 340+iYMenu );
	ptDest = CPoint3D( rcDest.left, iY, 0 );
	m_pCredits->put( GetPrimaryDDSurface( -iFlip ), ptDest, rcDest,
		rcThis, 0, 0 );

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	GetMouse()->DrawFlipped();
	if (iFlip) {
		while(1) 
		{ 
			HRESULT hresult = pMainFrame->m_pDDSPrimaryFlip->Flip(NULL, 0); 
			if (hresult == DDERR_SURFACELOST) 
			{ 
				hresult = pMainFrame->m_pDDSPrimary->Restore(); 
				if(hresult != DD_OK) 
				{ 
					break; 
				} 
			} 
			if (hresult != DDERR_WASSTILLDRAWING) 
			{ 
				break; 
			}
 		}
		pMainFrame->m_iFlip = !(pMainFrame->m_iFlip);
	}
	//GetMouse()->DrawAfterFlipped();

	ValidateRect( NULL );
	// Do not call CWnd::OnPaint() for painting messages
}

void CCredits::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar == VK_ESCAPE) {
		iDone = 1;
		OnOK();
		return;
	}
		
	CDDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CCredits::OnLButtonDown( UINT nFlags, CPoint point) {
	// get the hell out
	iDone = 1;
	OnOK();
}