// MessageBox.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "MessageBox.h"
#include "MainFrm.h"
#include "SoftDraw.h"
#include "Bitmap.h"
#include "Globals.h"
#include "Colors.h"
#include "DMouse.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


int DDMessageBox( const CString &szMsg, int iFlag ) {
	CMessageBox MessageBox( szMsg, iFlag );
	return MessageBox.DoModal( );
}

int DDMessageBox( const CString &szMsg ) {
	return DDMessageBox( szMsg, 0 );
}

/////////////////////////////////////////////////////////////////////////////
// CMessageBox

static UINT uMessageAutoPlay;
CMessageBox::CMessageBox( const CString &szMessage, int iFlag ) :
	m_pBackgroundImage( NULL ), m_iYesNo( 0 )
{
	uMessageAutoPlay = RegisterWindowMessage("QueryCancelAutoPlay");
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	m_pWnd = pMainFrame->m_pDialogWnd;
	if (m_pWnd == NULL) m_bWasDialog = FALSE;
	else m_bWasDialog = TRUE;
	if (!m_bWasDialog) m_pWnd = pMainFrame;

	pMainFrame->m_bDialog = TRUE;
	if (pMainFrame->m_pDialogWnd != NULL) {
		hwnd_prev = pMainFrame->m_pDialogWnd->m_hWnd;
	} else hwnd_prev = pMainFrame->m_hWnd;
	pMainFrame->m_pDialogWnd = this;

	// set flag
	m_iYesNo = iFlag;

	// if there is a capture, release it
	ReleaseCapture();

	// create window, in the middle of what is shown
	SIZE szView = SoftDrawGetView();
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_POPUP | WS_VISIBLE | WS_EX_TOPMOST,
		190 + (szView.cx - 640) / 2,
		154 + (szView.cy - 480) / 2,
		260,
		173,
		m_pWnd->GetSafeHwnd() ,0)) return;

	// create background image
	m_pBackgroundImage = new Image();
	//m_pBackgroundImage->m_iNoColorKey = 1;
	m_pBackgroundImage->Set( 260, 173, 0, 0, IDB_MB, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();

	// save old background image
	m_pSavedBackground = new Image();
	m_pSavedBackground->Set( 260, 173, 0, 0, 0, 1, 1 );
	m_pSavedBackground->m_iNoColorKey = 1;
	// hide mouse
	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL) {
		pMouse->DrawOld();
	}
	// copy the present background over to old
	CRect rcScreen, rcThis;
	GetWindowRect( rcScreen );
	GetClientRect( rcThis );
	Image tmpImage;  // just looking for the wrapper to grab screen
	tmpImage.SetSurfaceCnt( 1 );
	tmpImage.m_pSurf[0].m_pDDSurface = GetPrimaryDDSurface();
	tmpImage.m_iNoColorKey = 1;
	tmpImage.put( m_pSavedBackground->m_pSurf[0].m_pDDSurface, CPoint3D(0,0,0),
		rcThis, rcScreen, 0, m_pSavedBackground->m_iSysMem );
	tmpImage.m_pSurf[0].m_pDDSurface = NULL;  // so it won't get deleted

	// Game Desc
	CRect rcBackground( 18, 39, 244, 125 );
	m_Message.Create(this, rcBackground, 0 );
	m_Message.SetBackground( m_pBackgroundImage, rcBackground );
	m_Message.AddLines( szMessage, CCREAM, CBLACK );

	// OK button
	CPoint ptOK( 220, 134 );
	m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptOK.x, ptOK.y, ptOK.x+31, ptOK.y+30), this, IDC_OK ) ;
	m_OK.LoadBitmaps( IDB_MB_OK_UP, IDB_MB_OK_DOWN );

	// Cancel button
	if (m_iYesNo) {
		CPoint ptCancel( 10, 134 );
		m_Cancel.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptCancel.x, ptCancel.y, ptCancel.x+31, ptCancel.y+30), this, IDC_CANCEL ) ;
		m_Cancel.LoadBitmaps( IDB_MB_CANCEL_UP, IDB_MB_CANCEL_DOWN );
	}

}

int CMessageBox::DoModal() {

	CDDialog::DoModal();

	//for (int i=0; i<10; i++) 
	//	if ( !m_SavedGames[ i ].saved ) m_Game[i].Set( 3 ); // disable it

	return RunModalLoop( MLF_SHOWONIDLE );
}

CMessageBox::~CMessageBox()
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (m_bWasDialog) {
		pMainFrame->m_pDialogWnd = m_pWnd;
		pMainFrame->m_bDialog = TRUE;
	} else {
		pMainFrame->m_pDialogWnd = NULL;
		pMainFrame->m_bDialog = FALSE;
	}

	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage, m_pBackgroundImage = NULL;
	if (m_pSavedBackground != NULL) delete m_pSavedBackground, m_pSavedBackground = NULL;
}


BEGIN_MESSAGE_MAP(CMessageBox, CDDialog)
	//{{AFX_MSG_MAP(CMessageBox)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_CANCEL, OnCancel)
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_WM_KEYDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CMessageBox message handlers

BOOL CMessageBox::OnEraseBkgnd(CDC* pDC) 
{
	if (m_pBackgroundImage == NULL) return 0;

	CRect rcThis, rcDest;
	GetWindowRect( rcDest );
	GetClientRect( rcThis );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );
	JustRedrew( rcDest );

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	return 1;
}

void CMessageBox::OnPaint() 
{
	if (m_pBackgroundImage == NULL) return;

	CRect rcThis, rcDest;
	GetWindowRect( rcDest );
	GetClientRect( rcThis );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );
	JustRedrew( rcDest );

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	ValidateRect( NULL );
	// Do not call CWnd::OnPaint() for painting messages
}

void CMessageBox::OnCancel()
{
	// put original background back
	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage, m_pBackgroundImage = NULL;
	CRect rcThis, rcDest;
	GetWindowRect( rcDest );
	GetClientRect( rcThis );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pSavedBackground->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );
	JustRedrew( rcDest );
	//Sleep( 3000 );

	EndModalLoop( IDCANCEL );
}

void CMessageBox::OnOK()
{
	// put original background back
	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage, m_pBackgroundImage = NULL;
	CRect rcThis, rcDest;
	GetWindowRect( rcDest );
	GetClientRect( rcThis );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pSavedBackground->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );
	JustRedrew( rcDest );

	if (m_iYesNo) EndModalLoop( IDYES );
	else EndModalLoop( IDOK );
}

void CMessageBox::OnKeyDown( UINT nChar, UINT nRepCnt, UINT nFlags ) {
	if (nChar == 13) OnOK();
	else CDDialog::OnKeyDown( nChar, nRepCnt, nFlags );
}

LRESULT CMessageBox::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if (message == uMessageAutoPlay) {
		// return 1 to cancel AutoPlay
		// return 0 to allow AutoPlay
		return 1L;
	}
	
	return CDDialog::DefWindowProc(message, wParam, lParam);
}
