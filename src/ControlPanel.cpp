// ControlPanel.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "ControlPanel.h"
#include "MainFrm.h"
#include "Player.h"
#include "Map.h"
#include "Globals.h"
#include "DSound.h"
#include "EquipWnd.h"
#include "StatusWnd.h"
#include "GroupControls.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CControlPanel

CControlPanel::CControlPanel(CWnd *pParent, Player *pPlayer) : m_pBackgroundImage( NULL ),
	m_iIgnoreMouse( 0 ), m_iLBFocus( -1 ), m_iEquip( 0 ), m_iInv( 1 ), m_iSpells( 0 ),
	m_iWhichSpells( 0 )
{
	// initialize variables
	
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_CHILD | WS_VISIBLE,
		543 + ScreenDX(),
		259 + ScreenDY(),
		96,
		108,
		pParent->GetSafeHwnd(),0)) return;

	m_pBackgroundImage = new Image();
	//m_pBackgroundImage->SetColorKey( -2 );
	m_pBackgroundImage->m_iNoColorKey = 1;
	m_pBackgroundImage->Set( 96, 108, 0, 0, IDB_MENU_ACTION, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();

	for (int i=0; i<5; i++) {
		m_pButtons[i] = new Image [ 4 ];
		m_rcButtons[i] = CRect( 0, 0, 0, 0 );
		m_iState[i] = 0;
	}

	m_iOn = 1;

	/*
	m_pButtons[0][0].SetColorKey( -2 );
	m_pButtons[0][0].Set( 70, 15, 0, 0, IDB_BUT_INV_NORM, 1, 1 );
	m_pButtons[0][0].DirectDrawInit();
	m_pButtons[0][1].SetColorKey( -2 );
	m_pButtons[0][1].Set( 70, 15, 0, 0, IDB_BUT_INV_NORM, 1, 1 );
	m_pButtons[0][1].DirectDrawInit();
	m_pButtons[0][2].SetColorKey( -2 );
	m_pButtons[0][2].Set( 70, 15, 0, 0, IDB_BUT_INV_SEL, 1, 1 );
	m_pButtons[0][2].DirectDrawInit();
	m_rcButtons[0] = CRect( 0, 1, 70, 1+15 );
	m_iState[ 0 ] = 2;
	*/

	for (i=0; i<5; i++) {
		for (int j=0; j<4; j++) {
			//m_pButtons[i][j].SetColorKey( -2 );
			m_pButtons[i][j].m_iNoColorKey = 1; 
		}
	}
	m_pButtons[1][0].Set( 90, 21, 0, 0, IDB_BUT_STAT_NORM, 1, 1 );
	m_pButtons[1][1].Set( 90, 21, 0, 0, IDB_BUT_STAT_NORM, 1, 1 ); // mouse
	m_pButtons[1][2].Set( 90, 21, 0, 0, IDB_BUT_STAT_SEL, 1, 1 );
	m_pButtons[1][3].Set( 90, 21, 0, 0, IDB_BUT_STAT_OFF, 1, 1 );
	m_rcButtons[1] = CRect( 3, 43, 3+90, 43+21 );

	m_pButtons[2][0].Set( 90, 21, 0, 0, IDB_BUT_EQUIP_NORM, 1, 1 );
	m_pButtons[2][1].Set( 90, 21, 0, 0, IDB_BUT_EQUIP_NORM, 1, 1 );
	m_pButtons[2][2].Set( 90, 21, 0, 0, IDB_BUT_EQUIP_SEL, 1, 1 );
	m_pButtons[2][3].Set( 90, 21, 0, 0, IDB_BUT_EQUIP_OFF, 1, 1 );
	m_rcButtons[2] = CRect( 3, 22, 3+90, 22+21 );

	m_pButtons[3][0].Set( 90, 21, 0, 0, IDB_BUT_SPELLS_NORM, 1, 1 );
	m_pButtons[3][1].Set( 90, 21, 0, 0, IDB_BUT_SPELLS_NORM, 1, 1 );
	m_pButtons[3][2].Set( 90, 21, 0, 0, IDB_BUT_SPELLS_SEL, 1, 1 );
	m_pButtons[3][3].Set( 90, 21, 0, 0, IDB_BUT_SPELLS_OFF, 1, 1 );
	m_rcButtons[3] = CRect( 3, 85, 3+90, 85+21 );

	m_pButtons[4][0].Set( 90, 21, 0, 0, IDB_BUT_SKILLS_NORM, 1, 1 );
	m_pButtons[4][1].Set( 90, 21, 0, 0, IDB_BUT_SKILLS_NORM, 1, 1 );
	m_pButtons[4][2].Set( 90, 21, 0, 0, IDB_BUT_SKILLS_SEL, 1, 1 );
	m_pButtons[4][3].Set( 90, 21, 0, 0, IDB_BUT_SKILLS_OFF, 1, 1 );
	m_rcButtons[4] = CRect( 3, 64, 3+90, 64+21 );

	m_pButtons[0][0].Set( 90, 21, 0, 0, IDB_BUT_OPTIONS_NORM, 1, 1 );
	m_pButtons[0][1].Set( 90, 21, 0, 0, IDB_BUT_OPTIONS_NORM, 1, 1 );
	m_pButtons[0][2].Set( 90, 21, 0, 0, IDB_BUT_OPTIONS_SEL, 1, 1 );
	m_pButtons[0][3].Set( 90, 21, 0, 0, IDB_BUT_OPTIONS_OFF, 1, 1 );
	m_rcButtons[0] = CRect( 3, 1, 3+90, 1+21 );

	for (i=0; i<5; i++) {
		for (int j=0; j<4; j++) {
			m_pButtons[i][j].DirectDrawInit();
		}
	}

	m_pSoundSelected = NULL;
	m_pSoundClicked = new CDSound( "ControlClick.wav" );
	/*
	CPoint ptItems( 3, 19 );
	m_Items.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptItems.x, ptItems.y, ptItems.x+45, ptItems.y+32), this, IDC_ITEMS ) ;
	m_Items.LoadBitmaps( IDB_ITEMS_OFF, IDB_ITEMS_ON, IDB_ITEMS_SEL, IDB_ITEMS_DIS );

	CPoint ptEquip( 3, 61 );
	m_Equip.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptEquip.x, ptEquip.y, ptEquip.x+45, ptEquip.y+32), this, IDC_EQUIP ) ;
	m_Equip.LoadBitmaps( IDB_EQUIP_OFF, IDB_EQUIP_ON, IDB_EQUIP_SEL, IDB_EQUIP_DIS );

	CPoint ptStats( 3, 103 );
	m_Stats.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptStats.x, ptStats.y, ptStats.x+45, ptStats.y+32), this, IDC_STATUS ) ;
	m_Stats.LoadBitmaps( IDB_STAT_OFF, IDB_STAT_ON, IDB_STAT_SEL, IDB_STAT_DIS );

	CPoint ptRegroup( 54, 19 );
	m_Regroup.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptRegroup.x, ptRegroup.y, ptRegroup.x+45, ptRegroup.y+32), this, IDC_REGROUP ) ;
	m_Regroup.LoadBitmaps( IDB_RGRP_OFF, IDB_RGRP_ON, IDB_RGRP_SEL, IDB_RGRP_DIS );

	CPoint ptCast( 54, 61 );
	m_Cast.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptCast.x, ptCast.y, ptCast.x+45, ptCast.y+32), this, IDC_CAST ) ;
	m_Cast.LoadBitmaps( IDB_COMBAT_MG_OFF, IDB_COMBAT_MG_ON, IDB_COMBAT_MG_SEL, IDB_COMBAT_MG_DIS );

	CPoint ptUse( 54, 103 );
	m_Use.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptUse.x, ptUse.y, ptUse.x+45, ptUse.y+32), this, IDC_USE ) ;
	m_Use.LoadBitmaps( IDB_COMBAT_USE_OFF, IDB_COMBAT_USE_ON, IDB_COMBAT_USE_SEL, IDB_COMBAT_USE_DIS );
	*/

	//ShowWindow( SW_SHOW );

	//::ReleaseCapture();
	//ShowWindow( SW_SHOW );
	//EnableWindow( TRUE );

	SetPlayer( pPlayer );
}

CControlPanel::~CControlPanel()
{
	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage, m_pBackgroundImage = NULL;

	if (m_pSoundSelected) delete m_pSoundSelected;  m_pSoundSelected = NULL;
	if (m_pSoundClicked) delete m_pSoundClicked;  m_pSoundClicked = NULL;

	for (int i=0; i<5; i++) {
		delete [] m_pButtons[ i ];
	}
}


BEGIN_MESSAGE_MAP(CControlPanel, CWnd)
	//{{AFX_MSG_MAP(CControlPanel)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_CAST, OnCast)
	ON_BN_CLICKED(IDC_USE, OnUse)
	ON_BN_CLICKED(IDC_ITEMS, OnItems)
	ON_BN_CLICKED(IDC_EQUIP, OnEquip)
	ON_BN_CLICKED(IDC_REGROUP, OnRegroup)
	ON_BN_CLICKED(IDC_STATUS, OnStats)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_KILLFOCUS()
	ON_WM_KEYDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CControlPanel message handlers

BOOL CControlPanel::OnEraseBkgnd(CDC* pDC) 
{
	if (m_pBackgroundImage == NULL) return 0;

	CRect rcThis, rcDest;
	GetWindowRect( rcDest );
	GetClientRect( rcThis );
	HRESULT hresult;
	if ((hresult = GetPrimaryDDSurface()->Blt( rcDest, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcThis, 
		DDBLT_WAIT, NULL)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			m_pBackgroundImage->m_pSurf[0].m_pDDSurface->Restore();
			if ((hresult = GetPrimaryDDSurface()->Blt( rcDest, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcThis, 
				DDBLT_WAIT, NULL)) != DD_OK) return 0;
		}
	}

	return 1;
	//return CWnd::OnEraseBkgnd(pDC);
}

void CControlPanel::OnPaint() 
{
	if (m_pBackgroundImage == NULL || m_hWnd == NULL) return;

	CRect rcThis, rcDest;
	GetWindowRect( rcDest );
	GetClientRect( rcThis );
	HRESULT hresult;
	if ((hresult = GetPrimaryDDSurface()->Blt( rcDest, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcThis, 
		DDBLT_WAIT, NULL)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			m_pBackgroundImage->m_pSurf[0].m_pDDSurface->Restore();
			if ((hresult = GetPrimaryDDSurface()->Blt( rcDest, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcThis, 
				DDBLT_WAIT, NULL)) != DD_OK) return;
		}
	}
	//TRACE( "hresult

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	for (int i=0; i<5; i++) {
		DrawButton( i );
	}
	JustRedrew( rcDest );

	ValidateRect( NULL );
	
	// Do not call CWnd::OnPaint() for painting messages
}

void CControlPanel::OnCast() {
	app_assert( m_pPlayer != NULL );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	pMainFrame->OnSpells( m_iWhichSpells );
	//SetSpells( m_pPlayer, 0 );

}

void CControlPanel::OnItems() {
	app_assert( m_pPlayer != NULL );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	pMainFrame->OnItems( 1 );
	//SetPlayer( m_pPlayer );

}

void CControlPanel::OnEquip() {
	app_assert( m_pPlayer != NULL );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (pMainFrame->m_pStatusWnd != NULL) {
		pMainFrame->m_pStatusWnd->OnOK();
	}

	if (pMainFrame->m_pSkillsWnd != NULL) {
		pMainFrame->m_pSkillsWnd->OnOK();
	}

	CEquipWnd Equip( m_pPlayer, pMainFrame );
	Equip.DoModal();

}

void CControlPanel::OnRegroup() {
	app_assert( m_pPlayer != NULL );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (pMainFrame->m_pStatusWnd != NULL) {
		pMainFrame->m_pStatusWnd->OnOK();
	}
	if (pMainFrame->m_pEquipWnd != NULL) {
		pMainFrame->m_pEquipWnd->OnOK();
	}

	pMainFrame->OnGroupOrder();
	SetPlayer( m_pPlayer );
}

void CControlPanel::OnStats() {
	app_assert( m_pPlayer != NULL );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (pMainFrame->m_pEquipWnd != NULL) {
		pMainFrame->m_pEquipWnd->OnOK();
	}

	if (pMainFrame->m_pSkillsWnd != NULL) {
		pMainFrame->m_pSkillsWnd->OnOK();
	}

	pMainFrame->OnMore();
	SetPlayer( m_pPlayer );
}

void CControlPanel::OnUse() {
	app_assert( m_pPlayer != NULL );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	SetPlayer( m_pPlayer );
}

void CControlPanel::SetPlayer( Player *pPlayer ) {
	m_pPlayer = pPlayer;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
}

void CControlPanel::DrawButton( const int &iWhich ) {
	Image *pImage = &m_pButtons[ iWhich ] [ m_iState[ iWhich ] ];
	CRect rcThis, rcDest;
	GetWindowRect( rcDest );
	GetClientRect( rcThis );
	CPoint3D ptDraw( m_rcButtons[ iWhich ].left + rcDest.left, 
		m_rcButtons[ iWhich ].top + rcDest.top, 0 );

	pImage->put( GetPrimaryDDSurface(), ptDraw, rcDest, 0, 0, 0 );
}

void CControlPanel::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (!m_iOn) return;
	SetFocus();
	int iOldFocus = m_iFocus;
	m_iFocus = -1;

	for (int i=0; i<5; i++) {
		//if (m_iInv && i==0) continue;
		if (m_iEquip && i==2) continue;
		//if (m_iSpells && i==3) continue;
		if (m_iState[i]) m_iState[i] = 0;
		if (m_iIgnoreMouse && i != m_iLBFocus) continue;
		if (m_rcButtons[i].PtInRect( point )) {
			// now see if its actually in the image
			CPoint ptNew = point - m_rcButtons[i].TopLeft();
			CPoint3D ptNew3D = CPoint3D(ptNew.x, ptNew.y, 0 );
			ptNew3D.x += ptNew3D.y; // it'll be subtracted back off in in()
			Image *pImage = &m_pButtons[ i ] [ 0 ];
			if (pImage->IsInSquare( ptNew3D)) {
				m_iFocus = i;
				if (m_iIgnoreMouse) m_iState[i] = 2;
				else m_iState[i] = 1;
			}
		}
	}
	
	if (m_iFocus != iOldFocus) {
		//DrawButton( iOldFocus );
		//DrawButton( m_iFocus );
		OnPaint();
	}
	CWnd::OnMouseMove(nFlags, point);
}

void CControlPanel::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_iFocus < 0) return;

	m_iLBFocus = m_iFocus;
	m_iState[ m_iFocus ] = 2;
	SetCapture();
	m_iIgnoreMouse = 1;
	DrawButton( m_iFocus );
	//OnPaint();
	
	CWnd::OnLButtonDown(nFlags, point);
}

void CControlPanel::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (GetCapture() == this) ReleaseCapture();

	m_iLBFocus = -1;
	m_iIgnoreMouse = 0;
	if (m_iFocus < 0) return;
	m_iState[ m_iFocus ] = 0;
	SetWhich( m_iFocus );
	CWnd::OnLButtonUp(nFlags, point);

}

void CControlPanel::SetWhich( int iWhich, int iWhichSpells ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (iWhich == -1) iWhich = m_iFocus;
	m_iWhichSpells = iWhichSpells;

	if (m_pSoundClicked != NULL) m_pSoundClicked->Play();
	switch ( iWhich ) {
	case 0: // options
			if (!m_iOn) return;
			{
				WPARAM wParam;
				LPARAM lParam;
				wParam = VK_ESCAPE;
				lParam = (LPARAM) 0;
				if (pMainFrame != NULL) 
					pMainFrame->PostMessage( WM_KEYDOWN, wParam, lParam );
			}
		break;
	case 1: { // status
			if (!m_iOn) return;
			if (pMainFrame->m_pStatusWnd != NULL) {
				pMainFrame->m_pStatusWnd->OnOK();
			} else {
				OnStats();
			}
			}
		break;
	case 2: // equipment
		{
			if (!m_iOn) return;
			if (pMainFrame->m_pEquipWnd != NULL) {
				pMainFrame->m_pEquipWnd->OnOK();
			} else {
				OnPaint();
				OnEquip();
			}
		}
		break;
	case 3: // spells
		{
			if (!m_iOn) return;
			int iSpells = m_iSpells;
			if (m_pPlayer == NULL) break;
			if (m_pPlayer->magic == NULL) {
				iSpells = 1;
			}
			if (iSpells) {
				OnItems();
				m_iState[ 2 ] = 0;
				m_iState[ 0 ] = 0;
				m_iState[ 3 ] = 0;
				m_iEquip = 0;
				m_iInv = 0;
				m_iSpells = 0;
			} else {
				OnCast();
				m_iState[ 2 ] = 0;
				m_iState[ 0 ] = 0;
				m_iState[ 3 ] = 0;
				m_iEquip = 0;
				m_iInv = 0;
				m_iSpells = 1;
			}
		}
		break;
	case 4: // skills
			if (!m_iOn) return;
			if (pMainFrame->m_pSkillsWnd != NULL) {
				pMainFrame->m_pSkillsWnd->OnOK();
			} else {
				OnRegroup();
			}
		break;
	}
	OnPaint();
}

void CControlPanel::OnKillFocus(CWnd* pNewWnd) 
{
	CWnd::OnKillFocus(pNewWnd);
	
	for (int i=0; i<5; i++) {
		if (!m_iIgnoreMouse && m_iState[i] == 2) continue;
		if (m_iState[i] == 1) m_iState[i] = 0;
	}
	m_iFocus = -1;
	OnPaint();
	
}

void CControlPanel::TurnOn() { 
	m_iOn = 1;  
	SetPlayer( m_pPlayer ); 
	for (int i=0; i<5; i++) {
		m_iState[i] = 0;
	}

	OnPaint();
}

void CControlPanel::TurnOff() { 
	m_iOn = 0;  
	SetPlayer( m_pPlayer ); 
	for (int i=0; i<5; i++) {
		m_iState[i] = 3;
	}

	OnPaint();
}

void CControlPanel::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar == VK_ESCAPE || nChar == 'Q') nChar = VK_ESCAPE;
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		WPARAM wParam;
		LPARAM lParam;
		wParam = nChar;
		lParam = (LPARAM) nFlags;
		if (pMainFrame != NULL) 
			pMainFrame->PostMessage( WM_KEYDOWN, wParam, lParam );
	//}
	
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}
