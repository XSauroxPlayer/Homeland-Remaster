// CXferWnd.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "XferWnd.h"
#include "MainFrm.h"
#include "Globals.h"
#include "Bitmap.h"
#include "Object.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGroupOrdering dialog


CXferWnd::CXferWnd(const int &iMaxNum, int iHours, Object *pObj, CWnd* pParent /*=NULL*/)
	: m_pBackgroundImage( NULL )
{
	m_iMaxNum = m_iNum = iMaxNum;
	if (m_iMaxNum > 9999) m_iMaxNum = 9999;
	m_iHours = iHours;
	m_pObj = pObj;

	// create window
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_POPUP | WS_VISIBLE,
		190 + OverlayDX(),
		154 + OverlayDY(),
		260,
		173,
		AfxGetMainWnd()->GetSafeHwnd(),0)) return;

	m_ptTopLeft = CPoint( 190 + OverlayDX(), 154 + OverlayDY() );

	// need points for up & down
	int iTimeNum = (iMaxNum < 10) ? 10 : iMaxNum;
	//int iTime = (m_Up.m_iDelTime * 10) / m_iTimeNum;
	// m_Up.m_iDelTime = m_Up.m_iDelTime = iTime;

	CPoint ptUp( 184, 81 );
	if (!m_iHours) { ptUp = CPoint( 197, 83 ); }
	m_Up.UseSystemMemory();
	m_Up.m_iNoColorKey = 1;
	m_Up.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptUp.x, ptUp.y, ptUp.x+32, ptUp.y+16), this, IDC_UP ) ;
	m_Up.LoadBitmaps( IDB_PLUS_UP, IDB_PLUS_DOWN, 0, IDB_PLUS_OFF );
	m_Up.m_pTargetSurf = Image::m_pCommonSurf;
	m_Up.UseTimer( TRUE );

	CPoint ptDown( 184, 96 );
	if (!m_iHours) { ptDown = CPoint( 197, 98 ); }
	m_Down.UseSystemMemory();
	m_Down.m_iNoColorKey = 1;
	m_Down.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptDown.x, ptDown.y, ptDown.x+32, ptDown.y+16), this, IDC_DOWN ) ;
	m_Down.LoadBitmaps( IDB_MINUS_UP, IDB_MINUS_DOWN, 0, IDB_MINUS_OFF );
	m_Down.m_pTargetSurf = Image::m_pCommonSurf;
	m_Down.UseTimer( TRUE );

	// OK button
	CPoint ptOK( 220, 134 );
	m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptOK.x, ptOK.y, ptOK.x+31, ptOK.y+30), this, IDC_OK ) ;
	m_OK.LoadBitmaps( IDB_MB_OK_UP, IDB_MB_OK_DOWN );

	// Cancel button
	CPoint ptCancel( 10, 134 );
	m_Cancel.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptCancel.x, ptCancel.y, ptCancel.x+31, ptCancel.y+30), this, IDC_CANCEL ) ;
	m_Cancel.LoadBitmaps( IDB_MB_CANCEL_UP, IDB_MB_CANCEL_DOWN );

	// OK button
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = this;
	hwnd_prev = pMainFrame->m_hWnd;
	pMainFrame->m_bDialog = TRUE;
	pMainFrame->m_iBackgroundRedrawn = 1;  // for flipping
}


int CXferWnd::DoModal() {

	CDDialog::DoModal();

	// create background image
	m_pBackgroundImage = new Image();
	m_pBackgroundImage->UseSystemMemory();
	//m_pBackgroundImage->m_iNoColorKey = 1; 
	if (!m_iHours) m_pBackgroundImage->Set( 260, 173, 0, 0, IDB_XFER_SCREEN, 1, 1 );
	else m_pBackgroundImage->Set( 260, 173, 0, 0, IDB_SLEEP_SCREEN, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();

    return RunModalLoop( MLF_SHOWONIDLE );
}

CXferWnd::~CXferWnd()
{
	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage;
	m_pBackgroundImage = NULL;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = NULL;
	pMainFrame->m_bDialog = FALSE;
}


BEGIN_MESSAGE_MAP(CXferWnd, CDDialog)
	//{{AFX_MSG_MAP(CXferWnd)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_BN_CLICKED(IDC_CANCEL, OnCancel)
	ON_BN_CLICKED(IDC_UP, OnUp)
	ON_BN_CLICKED(IDC_DOWN, OnDown)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// GroupOrdering message handlers

void CXferWnd::OnCancel() 
{
	m_iNum = 0;
	EndModalLoop( IDCANCEL );
}

void CXferWnd::OnOK() 
{
	EndModalLoop( IDOK );
}

void CXferWnd::OnPaint() 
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

	DrawAmount();

	if (m_pObj != NULL) {
		Object *pObject = m_pObj;
		if (pObject == NULL) return;
		CRect rcDestItem( m_ptTopLeft.x+171, m_ptTopLeft.y+42, m_ptTopLeft.x+171+36, m_ptTopLeft.y+42+33 );

		Image *pImage = pObject->GetInventoryImage();
		CPoint3D ptDraw( rcDestItem.left, rcDestItem.top, 0 );
		CPoint3D ptOffset( pImage->hotx, pImage->hoty , 0);
		pImage->whichx = pObject->m_iWhichImageX;
		pImage->whichy = pObject->m_iWhichImageY;
		CRect rcSrcItem(
			pImage->whichx*pImage->width, pImage->whichy*pImage->height, 
			(pImage->whichx+1)*pImage->width, (pImage->whichy+1)*pImage->height );
		if (rcSrcItem.Width() > 36) rcSrcItem.right = rcSrcItem.left + 36;
		if (rcSrcItem.Height() > 33) rcSrcItem.bottom = rcSrcItem.top + 33;

		pImage->m_iWhichSurf = 0;
		pImage->put( GetPrimaryDDSurface(), 
			ptDraw + ptOffset, rcDestItem, rcSrcItem, 0, 0 );
		
		JustRedrew( rcDestItem );
	}

	ValidateRect( NULL );
	// Do not call CWnd::OnPaint() for painting messages
}

void CXferWnd::DrawAmount() {
	CRect rcThis( 103, 77, 103+95, 77+85), 
		rcDest( m_ptTopLeft.x+103, m_ptTopLeft.y+77, m_ptTopLeft.x+95+103, m_ptTopLeft.y+85+77);
	//GetWindowRect( rcDest );
	//GetClientRect( rcThis );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );
	JustRedrew( rcDest );

	CPoint ptCurAmt( 127, 91 );
	ptCurAmt += m_ptTopLeft;
	CString szAmt;

	szAmt.Format("%d", m_iNum );
	int iLen = szAmt.GetLength();
	if (iLen > 4) szAmt = CString("XXXX");
	else {
		for (int i=0; i<9-iLen; i++) {
			szAmt = CString(" ") + szAmt;
		}
	}	
	CDDString szCurAmt( szAmt );
	//szCurAmt.GetImage()->m_iNoColorKey = 1;
	szCurAmt.DrawString(ptCurAmt );

	// draw total
	CPoint ptTotAmt( 127, 132 );
	ptTotAmt += m_ptTopLeft;
	CString szTmp;
	szTmp.Format( "%d", m_iMaxNum );
	iLen = szTmp.GetLength();
	if (iLen > 4) szTmp = CString("XXXX");
	else {
		for (int i=0; i<9-iLen; i++) {
			szTmp = CString(" ") + szTmp;
		}
	}	
	CDDString szTotAmt( szTmp );
	szTotAmt.DrawString( ptTotAmt );
}

void CXferWnd::OnUp() {
	if (m_iNum < m_iMaxNum) m_iNum++;
	DrawAmount();
}

void CXferWnd::OnDown() {
	if (m_iNum > 0) m_iNum--;
	DrawAmount();
}