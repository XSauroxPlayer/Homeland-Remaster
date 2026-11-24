// ChoosePlayerImage.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "ChoosePlayerImage.h"
#include "NewGame.h"
#include "MainFrm.h"
#include "Bitmap.h"
#include "Globals.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CChoosePlayerImage

CChoosePlayerImage::CChoosePlayerImage( CNewGame *pNewGameWnd ) : m_bInitWindow( FALSE ), m_pBackgroundImage( NULL )
{
	m_pPlayer[0] = m_pPlayer[1] = NULL;
	m_pNewGameWnd = pNewGameWnd;
	m_pBackgroundImage = pNewGameWnd->m_pBackgroundImage;

	// create window
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_POPUP | WS_VISIBLE,
		0, //16
		0, //16
		640,
		480,
		pNewGameWnd->GetSafeHwnd() ,0)) return;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = this;

	// OK button
	CPoint ptOK( 480, 350 );
	//m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
	//	CRect( ptOK.x, ptOK.y, ptOK.x+140, ptOK.y+39), this, IDC_OK ) ;
	//m_OK.LoadBitmaps( IDB_OK_NORM, IDB_OK_MOUSE );

	// Cancel button
	CPoint ptCancel( 480, 400 );
	m_Cancel.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptCancel.x, ptCancel.y, ptCancel.x+140, ptCancel.y+39), this, IDC_CANCEL ) ;
	m_Cancel.LoadBitmaps( IDB_CANCEL_NORM, IDB_CANCEL_MOUSE );

}

int CChoosePlayerImage::DoModal() {
	m_pPlayer[0] = new Image();
	m_pPlayer[0]->m_iNoColorKey;
	m_pPlayer[0]->Set( 150, 250, 0, 0, IDB_KORR, 1, 1 );
	m_pPlayer[0]->DirectDrawInit();
	m_pPlayer[1]->m_iNoColorKey;
	m_pPlayer[1] = new Image();
	m_pPlayer[1]->Set( 150, 250, 0, 0, IDB_KORR, 1, 1 );
	m_pPlayer[1]->DirectDrawInit();

    return RunModalLoop( MLF_SHOWONIDLE );
}


CChoosePlayerImage::~CChoosePlayerImage()
{
	if (m_pPlayer[0] != NULL) delete m_pPlayer[0];
	if (m_pPlayer[1] != NULL) delete m_pPlayer[1];
	m_pBackgroundImage = NULL;
	
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = m_pNewGameWnd;
}


BEGIN_MESSAGE_MAP(CChoosePlayerImage, CWnd)
	//{{AFX_MSG_MAP(CChoosePlayerImage)
	ON_WM_LBUTTONDOWN()
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_BN_CLICKED(IDC_CANCEL, OnCancel)
	ON_WM_SETCURSOR()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CChoosePlayerImage message handlers

void CChoosePlayerImage::OnLButtonDown(UINT nFlags, CPoint point) 
{
	EndModalLoop( IDOK );
	
	CWnd::OnLButtonDown(nFlags, point);
}

BOOL CChoosePlayerImage::OnEraseBkgnd(CDC* pDC) 
{

	if (m_pBackgroundImage == NULL) return 0;

	return 1;
}

void CChoosePlayerImage::OnPaint() 
{

	if (m_pBackgroundImage == NULL) return;

	if (!m_bInitWindow) {
		m_bInitWindow = TRUE;
	}

	{
		CRect rcThis( 0, 0, 640, 480 );
		HRESULT hresult;
		CRect rcDest( 0, 0, 640, 480 );
		if ((hresult = GetPrimaryDDSurface()->Blt( rcDest, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcThis, 
			DDBLT_WAIT, NULL)) != DD_OK) {
			if (hresult == DDERR_SURFACELOST) {
				m_pBackgroundImage->m_pSurf[0].m_pDDSurface->Restore();
				if ((hresult = GetPrimaryDDSurface()->Blt( rcDest, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcThis, 
					DDBLT_WAIT, NULL)) != DD_OK) return;
			}
		}
	}

	{
		CRect rcThis( 0, 0, 150, 250 );
		HRESULT hresult;
		CRect rcDest( 70, 110, 70+150, 110+250 );
		if ((hresult = GetPrimaryDDSurface()->Blt( rcDest, m_pPlayer[0]->m_pSurf[0].m_pDDSurface, rcThis, 
			DDBLT_WAIT, NULL)) != DD_OK) {
			if (hresult == DDERR_SURFACELOST) {
				m_pPlayer[0]->m_pSurf[0].m_pDDSurface->Restore();
				if ((hresult = GetPrimaryDDSurface()->Blt( rcDest, m_pPlayer[0]->m_pSurf[0].m_pDDSurface, rcThis, 
					DDBLT_WAIT, NULL)) != DD_OK) return;
			}
		}
	}

	{
		CRect rcThis( 0, 0, 150, 250 );
		HRESULT hresult;
		CRect rcDest( 400, 110, 400+150, 110+250 );
		if ((hresult = GetPrimaryDDSurface()->Blt( rcDest, m_pPlayer[1]->m_pSurf[0].m_pDDSurface, rcThis, 
			DDBLT_WAIT, NULL)) != DD_OK) {
			if (hresult == DDERR_SURFACELOST) {
				m_pPlayer[1]->m_pSurf[0].m_pDDSurface->Restore();
				if ((hresult = GetPrimaryDDSurface()->Blt( rcDest, m_pPlayer[1]->m_pSurf[0].m_pDDSurface, rcThis, 
					DDBLT_WAIT, NULL)) != DD_OK) return;
			}
		}
	}

	CRect rcThis( 0, 0, 640, 480 );
	CPoint ptName( 100, 200 );
	CDDString DDName( CString("Player's Name: "), CGOLD, CBLACK );
	//DDName.DrawString( GetPrimaryDDSurface(), ptName, rcThis );

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	ValidateRect( NULL );
}

void CChoosePlayerImage::OnOK()
{
	EndModalLoop( IDOK );
}

void CChoosePlayerImage::OnCancel()
{
	EndModalLoop( IDCANCEL );
}

BOOL CChoosePlayerImage::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// All children get sword cursor
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == pWnd->GetTopLevelFrame() /*&& pWnd != this*/) {
		SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
		return TRUE; 
	}

	return CWnd::OnSetCursor(pWnd, nHitTest, message);
}
