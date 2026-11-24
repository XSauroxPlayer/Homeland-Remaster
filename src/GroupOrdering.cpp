// GroupOrdering.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "GroupOrdering.h"
#include "Group.h"
#include "Player.h"
#include "Globals.h"
#include "MainFrm.h"
#include "DMouse.h"
#include "ControlPanel.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGroupOrdering dialog


CGroupOrdering::CGroupOrdering(Group *pGroup, CWnd* pParent /*=NULL*/)
	: m_pBackgroundImage( NULL )
{
	m_pWnd = pParent;
	//{{AFX_DATA_INIT(CGroupOrdering)
	//}}AFX_DATA_INIT
	m_pGroup = pGroup;
	for (int i=0; i<6; i++) m_pPlayer[i] = NULL;
	m_iCount = m_iWhich = 0;

	// create window
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_POPUP | WS_VISIBLE,
		119 + OverlayDX(),
		8 + OverlayDY(),
		404, 
		346, 
		AfxGetMainWnd()->GetSafeHwnd(),0)) return;

	// OK button
	CPoint ptOK( 220, 250 );
	m_OK.UseSystemMemory();
	m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptOK.x, ptOK.y, ptOK.x+140, ptOK.y+39), this, IDC_OK ) ;
	m_OK.LoadBitmaps( IDB_OK_NORM, IDB_OK_MOUSE );

	// Cancel button
	CPoint ptCancel( 220, 300 );
	m_Cancel.UseSystemMemory();
	m_Cancel.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptCancel.x, ptCancel.y, ptCancel.x+140, ptCancel.y+39), this, IDC_CANCEL ) ;
	m_Cancel.LoadBitmaps( IDB_CANCEL_NORM, IDB_CANCEL_MOUSE );

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = this;
	hwnd_prev = pMainFrame->m_hWnd;
	pMainFrame->m_bDialog = TRUE;

	if (pMainFrame->m_pControlPanel != NULL) {
		pMainFrame->m_pControlPanel->TurnOff();
	}
}


CGroupOrdering::~CGroupOrdering()
{
	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage;
	m_pBackgroundImage = NULL;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = NULL;
	if (pMainFrame->m_pDialogWnd == NULL) pMainFrame->m_bDialog = FALSE;

	if (pMainFrame->m_pControlPanel != NULL) {
		pMainFrame->m_pControlPanel->TurnOn();
	}
	pMainFrame->m_iBackgroundRedrawn = 1;  // for flipping
}


BEGIN_MESSAGE_MAP(CGroupOrdering, CDDialog)
	//{{AFX_MSG_MAP(CGroupOrdering)
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_BN_CLICKED(IDC_CANCEL, OnCancel)
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_CLEAR, OnClear)
	ON_WM_KEYDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// GroupOrdering message handlers

int CGroupOrdering::DoModal() {

	CDDialog::DoModal();

	// create background image
	m_pBackgroundImage = new Image();
	m_pBackgroundImage->UseSystemMemory();
	m_pBackgroundImage->m_iNoColorKey = 1; 
	m_pBackgroundImage->SetColorKey( 0 );
	m_pBackgroundImage->Set( 404, 346, 0, 0, IDB_PARTY_ORDER, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();

	CObList &member = m_pGroup->member;
	POSITION POS = member.GetHeadPosition();

	for (int i=0; i<6; i++) m_iEnabled[i] = 1;

	int iDone = 0;
	while (POS != NULL && !iDone) {
		Member *pMem = (Member *) member.GetNext( POS );
		if (pMem->Type() == PLAYER) {
			m_pPlayer[0] = (Player *) pMem;
			iDone = 1;
			m_iCount++;
		}
	}

	iDone = 0;
	while (POS != NULL && !iDone) {
		Member *pMem = (Member *) member.GetNext( POS );
		if (pMem->Type() == PLAYER) {
			m_pPlayer[1] = (Player *) pMem;
			iDone = 1;
			m_iCount++;
		}
	}

	iDone = 0;
	while (POS != NULL && !iDone) {
		Member *pMem = (Member *) member.GetNext( POS );
		if (pMem->Type() == PLAYER) {
			m_pPlayer[2] = (Player *) pMem;
			iDone = 1;
			m_iCount++;
		}
	}

	iDone = 0;
	while (POS != NULL && !iDone) {
		Member *pMem = (Member *) member.GetNext( POS );
		if (pMem->Type() == PLAYER) {
			m_pPlayer[3] = (Player *) pMem;
			iDone = 1;
			m_iCount++;
		}
	}

	iDone = 0;
	while (POS != NULL && !iDone) {
		Member *pMem = (Member *) member.GetNext( POS );
		if (pMem->Type() == PLAYER) {
			m_pPlayer[4] = (Player *) pMem;
			iDone = 1;
			m_iCount++;
		}
	}

	iDone = 0;
	while (POS != NULL && !iDone) {
		Member *pMem = (Member *) member.GetNext( POS );
		if (pMem->Type() == PLAYER) {
			m_pPlayer[5] = (Player *) pMem;
			iDone = 1;
			m_iCount++;
		}
	}

	// unenable those that are not used
	for (i=m_iCount; i<6; i++) 
		m_iEnabled[i] = 0;

	// clear text for names
	m_ptTopLeft = CPoint( 119 + OverlayDX(), 8 + OverlayDY() );
	for (i=0; i<m_iCount; i++) {
		// copy original order
		m_pOrigPlayer[i] = m_pPlayer[i];

		// remove them from the list
		m_pGroup->RemoveMember( m_pPlayer[i] );

		// set text and rect
		CPoint ptOffset( 30, 80 + i * 20 );
		CPoint ptSize( 20 * CDDString::m_iCharWidth, CDDString::m_iCharHeight );
		CPoint ptTopLeft = m_ptTopLeft + ptOffset;
		m_rcName[i] = CRect( ptTopLeft, ptTopLeft + ptSize );
	}

    return RunModalLoop( MLF_SHOWONIDLE );

}

void CGroupOrdering::OnLButtonDown(UINT nFlags, CPoint point)
{
	point += m_ptTopLeft;
	int iChanged = 0;
	for (int i=0; i<m_iCount; i++) {
		if (m_iEnabled[i] && m_rcName[i].PtInRect( point )) {
			// the old swaperoonee
			Player *pTempPlayer = m_pPlayer[m_iWhich];
			m_pPlayer[m_iWhich] = m_pPlayer[i];
			m_pPlayer[i] = pTempPlayer;
			m_iEnabled[m_iWhich] = 0; // cannot change again
			m_iWhich++;
			i = m_iCount; // to break out of loop
			iChanged = 1;
		}
	}
	if (iChanged) OnPaint();
}

void CGroupOrdering::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!DMouseMove( nFlags )) return;

	point += m_ptTopLeft;
	int iChanged = 0;
	for (int i=0; i<m_iCount; i++) {
		if (m_rcName[i].PtInRect( point )) {
			if (m_iEnabled[i] == 1) {
				m_iEnabled[i] = 2;
				iChanged = 1;
			}
		} else {
			if (m_iEnabled[i] == 2) {
				m_iEnabled[i] = 1;
				iChanged = 1;
			}
		}
	}
	if (iChanged) DrawNames();
}

void CGroupOrdering::OnClear() 
{
	for (int i=0; i<m_iCount; i++) 
		m_iEnabled[i] = 1;

	// reset count
	m_iWhich = 0;
}

void CGroupOrdering::OnCancel() 
{
	// put 'em back in backwards, cause they're always added to the front
	for (int i=m_iCount-1; i>=0; i--) 
		m_pGroup->AddMember( m_pOrigPlayer[i] );
	
	EndModalLoop( IDCANCEL );
}

void CGroupOrdering::OnOK() 
{
	// put 'em back in backwards, cause they're always added to the front
	for (int i=m_iCount-1; i>=0; i--) 
		m_pGroup->AddMember( m_pPlayer[i] );
	
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->LinkPlayerControls(); // gotta relink after changing order
	// switch order of Base Vectors
	CPoint OldVectors[ 6 ];
	for (i=0; i<6; i++) OldVectors[i] = pMainFrame->m_BaseVectors[ i ];
	for (i=0; i<m_iCount; i++) {
		int iMatch = -1;
		for (int j=0; j<m_iCount; j++) 
			if (m_pPlayer[i] == m_pOrigPlayer[j]) iMatch = j;
		pMainFrame->m_BaseVectors[ i ] = OldVectors[ iMatch ];
	}
	// set offset vectors for player positioning
	//pMainFrame->SetBaseVectors();
	pMainFrame->SetOffsetVectors();

	EndModalLoop( IDOK );
}

void CGroupOrdering::OnPaint() 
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

	DrawNames();

	ValidateRect( NULL );
	// Do not call CWnd::OnPaint() for painting messages
}

void CGroupOrdering::DrawNames() {
	// go thru and draw names
	if (!IsFlipping()) GetMouse()->DrawOld();
	for (int i=0; i<m_iCount; i++) {
		int iColor = CGREY;
		if (m_iEnabled[i] == 1) iColor = CGREEN;
		else if (m_iEnabled[i] == 2) iColor = CRED;
		CDDString szDraw( m_pPlayer[i]->GetSpecialName(), iColor );
		szDraw.DrawString( m_rcName[i].TopLeft() );
	}
	CRect rcIntersect;
	rcIntersect.IntersectRect( CRect( 0, 0, g_iScreenW, g_iScreenH ), GetMouse()->m_rcCurrent );
	if (!IsFlipping()) GetMouse()->CopyScreen( rcIntersect );
}

void CGroupOrdering::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar == VK_ESCAPE) {
		OnCancel();
		return;
	}
	
	CDDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}
