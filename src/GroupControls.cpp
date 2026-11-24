// GroupControls.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "GroupControls.h"
#include "GroupOrdering.h"
#include "GroupFormation.h"
#include "Group.h"
#include "Player.h"
#include "Globals.h"
#include "MainFrm.h"
#include "DMouse.h"
#include "ControlPanel.h"
#include "Magic.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGroupOrdering dialog


CGroupControls::CGroupControls(Player *pPlayer, CWnd* pParent /*=NULL*/)
	: m_pBackgroundImage( NULL )
{
	//{{AFX_DATA_INIT(CGroupOrdering)
	//}}AFX_DATA_INIT

	// create background image
	m_pBackgroundImage = new Image();
	m_pBackgroundImage->UseSystemMemory();
	m_pBackgroundImage->Set( 520, 346, 0, 0, IDB_OPTIONS, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();

	m_pMainSkills = new Image();
	m_pMainSkills->UseSystemMemory();
	m_pMainSkills->Set( 450, 162, 0, 0, IDB_SKILLS_MAIN, 1, 1 );
	m_pMainSkills->DirectDrawInit();

	m_pMagicSkills = new Image();
	m_pMagicSkills->UseSystemMemory();
	m_pMagicSkills->Set( 186, 104, 0, 0, IDB_SKILLS_MAGIC, 1, 1 );
	m_pMagicSkills->DirectDrawInit();

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bSkillsing = TRUE;
	pMainFrame->m_pSkillsWnd = this;

	// create window
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_CHILD | WS_VISIBLE,
		10 + OverlayDX(),
		10 + OverlayDY(),
		520,
		346,
		AfxGetMainWnd()->GetSafeHwnd(),0)) return;

	m_ptTL = CPoint( 10 + OverlayDX(), 10 + OverlayDY() );
	m_iColor = CCREAM;

	// Reorder button
	//CPoint ptReorder( 220, 150 );
	//m_Reorder.UseSystemMemory();
	//m_Reorder.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
	//	CRect( ptReorder.x, ptReorder.y, ptReorder.x+140, ptReorder.y+39), this, IDC_REORDER ) ;
	//m_Reorder.LoadBitmaps( IDB_REORDER_NORM, IDB_REORDER_MOUSE );

	// OK button
	CPoint ptForm( 305 + 10, 236 + 10 );  // in the window
	m_Formation.UseSystemMemory();
	m_Formation.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptForm.x, ptForm.y, ptForm.x+152, ptForm.y+41), this, IDC_FORMATION ) ;
	m_Formation.LoadBitmaps( IDB_FORMATION_UP, IDB_FORMATION_DOWN );

	// OK button
	//CPoint ptOK( 220, 250 );
	//m_OK.UseSystemMemory();
	//m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
	//	CRect( ptOK.x, ptOK.y, ptOK.x+140, ptOK.y+39), this, IDC_OK ) ;
	//m_OK.LoadBitmaps( IDB_OK_NORM, IDB_OK_MOUSE );

	CPoint ptOK( 467, 293 );
	m_OK.UseSystemMemory();
	m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptOK.x, ptOK.y, ptOK.x+41, ptOK.y+40), this, IDC_OK ) ;
	m_OK.LoadBitmaps( IDB_NEWGAME_OK, IDB_NEWGAME_OKDOWN, 0, IDB_NEWGAME_OKINACTIVE );
	//m_OK.m_pTargetSurf = Image::m_pCommonSurf;

	//CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	//pMainFrame->m_pDialogWnd = this;
	//hwnd_prev = pMainFrame->m_hWnd;
	//pMainFrame->m_bDialog = TRUE;
	//if (pMainFrame->m_pControlPanel) pMainFrame->m_pControlPanel->TurnOff();

	SetPlayer( pPlayer );
	SetFocus();
}


CGroupControls::~CGroupControls()
{
	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage, m_pBackgroundImage = NULL;
	if (m_pMainSkills != NULL) delete m_pMainSkills, m_pMainSkills = NULL;
	if (m_pMagicSkills != NULL) delete m_pMagicSkills, m_pMagicSkills = NULL;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bSkillsing = FALSE;
	pMainFrame->m_pSkillsWnd = NULL;
	pMainFrame->m_iBackgroundRedrawn = 1;  // for flipping
	//if (pMainFrame->m_pControlPanel) pMainFrame->m_pControlPanel->TurnOn();
}


BEGIN_MESSAGE_MAP(CGroupControls, CDDialog)
	//{{AFX_MSG_MAP(CGroupControls)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_BN_CLICKED(IDC_REORDER, OnReorder)
	ON_BN_CLICKED(IDC_FORMATION, OnFormation)
	ON_WM_KEYDOWN()
	ON_WM_MOUSEMOVE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// GroupOrdering message handlers

void CGroupControls::SetPlayer( Player *pPlayer ) {
	m_pPlayer = pPlayer;
	RedrawWindow();
}

void CGroupControls::OnOK() 
{
	DestroyWindow();
}

void CGroupControls::PostNcDestroy() 
{
	delete this;
	
	CDDialog::PostNcDestroy();
}

void CGroupControls::OnPaint() 
{

	if (m_pBackgroundImage == NULL) return;

	{
		CRect rcDest;
		GetWindowRect( rcDest );
		CRect rcThis;
		GetClientRect( rcThis );
		CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
		m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
			rcThis, 0, 0 );
		JustRedrew( rcDest );
	}

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	m_iDely = 15;
	m_ptDraw = m_ptTL + CPoint( 150, 70 );
	PaintExperience();
	PaintMagic();

	ValidateRect( NULL );
	// Do not call CWnd::OnPaint() for painting messages

	SetFocus();
}

void CGroupControls::OnReorder() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->traveller == NULL) return;

	if (pMainFrame->m_pControlPanel) pMainFrame->m_pControlPanel->TurnOff();
	CGroupOrdering dlg( pMainFrame->traveller->Parent, this );
	dlg.DoModal();
	if (pMainFrame->m_pControlPanel) pMainFrame->m_pControlPanel->TurnOn();
}

void CGroupControls::OnFormation() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->traveller == NULL) return;

	if (pMainFrame->m_pControlPanel) pMainFrame->m_pControlPanel->TurnOff();
	CGroupFormation dlg( pMainFrame->traveller->Parent, this );
	dlg.DoModal();
	if (pMainFrame->m_pControlPanel) pMainFrame->m_pControlPanel->TurnOn();
}

void CGroupControls::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar == VK_ESCAPE|| nChar == 'K' ) {
		OnOK();
		return;
	}
	
	CDDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CGroupControls::OnMouseMove(UINT nFlags, CPoint point) 
{
	SetFocus();
	
	CDDialog::OnMouseMove(nFlags, point);
}

void CGroupControls::PaintExperience() {

	CPoint ptTL( m_ptTL.x + 31, m_ptTL.y + 66 );
	{
		CRect rcDest;
		GetWindowRect( rcDest );
		CRect rcThis( 0, 0, 450, 162);
		CPoint3D ptDest( ptTL.x, ptTL.y, 0 );
		m_pMainSkills->put( GetPrimaryDDSurface(), ptDest, rcDest,
			rcThis, 0, 0 );
		JustRedrew( rcDest );
	}

	m_pPlayer->CalculateLevels();
	CString szString( m_pPlayer->GetSpecialName() );
	CDDString szStr( szString, m_iColor );
	CPoint ptDraw = CPoint( 63, 7 ) + ptTL;
	szStr.DrawString( ptDraw );

	{
		// Experience - Tot
		szString.Format( "%d", (int) m_pPlayer->m_dLevel ); 
		CDDString sz1( szString, m_iColor );
		ptDraw = CPoint( 194, 66 ) + ptTL;
		sz1.DrawString( ptDraw );

		szString.Format( "%d", (int) (m_pPlayer->m_dExpTot) ); 
		CDDString sz2( szString, m_iColor );
		ptDraw = CPoint( 274, 66 ) + ptTL;
		sz2.DrawString( ptDraw );

		szString.Format( "%d", (int) m_pPlayer->m_dHPInc ); 
		CDDString sz3( szString, m_iColor );
		ptDraw = CPoint( 369, 66 ) + ptTL;
		sz3.DrawString( ptDraw );

	}

	{
		// Experience - Short-Range
		szString.Format( "%d", (int) m_pPlayer->m_dLevelSR ); 
		CDDString sz1( szString, m_iColor );
		ptDraw = CPoint( 194, 92 ) + ptTL;
		sz1.DrawString( ptDraw );

		szString.Format( "%d", (int) (m_pPlayer->m_dExpShortRange) ); 
		CDDString sz2( szString, m_iColor );
		ptDraw = CPoint( 274, 92 ) + ptTL;
		sz2.DrawString( ptDraw );

		szString.Format( "%d", (int) m_pPlayer->m_dSRLevelInc ); 
		CDDString sz3( szString, m_iColor );
		ptDraw = CPoint( 369, 92 ) + ptTL;
		sz3.DrawString( ptDraw );
	}

	{
		// Experience - Long-Range
		szString.Format( "%d", (int) m_pPlayer->m_dLevelLR ); 
		CDDString sz1( szString, m_iColor );
		ptDraw = CPoint( 194, 117 ) + ptTL;
		sz1.DrawString( ptDraw );

		szString.Format( "%d", (int) (m_pPlayer->m_dExpLongRange) ); 
		CDDString sz2( szString, m_iColor );
		ptDraw = CPoint( 274, 117 ) + ptTL;
		sz2.DrawString( ptDraw );

		szString.Format( "%d", (int) m_pPlayer->m_dLRLevelInc ); 
		CDDString sz3( szString, m_iColor );
		ptDraw = CPoint( 369, 117 ) + ptTL;
		sz3.DrawString( ptDraw );
	}

	{
		// Experience - Magic
		szString.Format( "%d", (int) m_pPlayer->m_dLevelM ); 
		CDDString sz1( szString, m_iColor );
		ptDraw = CPoint( 194, 143 ) + ptTL;
		sz1.DrawString( ptDraw );

		szString.Format( "%d", (int) (m_pPlayer->m_dExpMagic) ); 
		CDDString sz2( szString, m_iColor );
		ptDraw = CPoint( 274, 143 ) + ptTL;
		sz2.DrawString( ptDraw );

		szString.Format( "%d", (int) m_pPlayer->m_dMLevelInc ); 
		CDDString sz3( szString, m_iColor );
		ptDraw = CPoint( 369, 143 ) + ptTL;
		sz3.DrawString( ptDraw );
	}

}

void CGroupControls::PaintMagic() {

	CString szString;
	// Magic
	if (m_pPlayer->magic) {
		CPoint ptTL( m_ptTL.x + 70, m_ptTL.y + 228 );
		{
			CRect rcDest;
			GetWindowRect( rcDest );
			CRect rcThis( 0, 0, 186, 104);
			CPoint3D ptDest( ptTL.x, ptTL.y, 0 );
			m_pMagicSkills->put( GetPrimaryDDSurface(), ptDest, rcDest,
				rcThis, 0, 0 );
			JustRedrew( rcDest );
		}


		CString szString;
		CPoint ptDraw;
		szString.Format( "%d", (int) m_pPlayer->magic->m_fFire ); 
		CDDString sz4( szString, m_iColor );
		ptDraw = CPoint( 155, 6 ) + ptTL;
		sz4.DrawString( ptDraw );

		szString.Format( "%d", (int) m_pPlayer->magic->m_fWater ); 
		CDDString sz3( szString, m_iColor );
		ptDraw = CPoint( 155, 32 ) + ptTL;
		sz3.DrawString( ptDraw );

		szString.Format( "%d", (int) (m_pPlayer->magic->m_fAir) ); 
		CDDString sz2( szString, m_iColor );
		ptDraw = CPoint( 155, 57 ) + ptTL;
		sz2.DrawString( ptDraw );

		szString.Format( "%d", (int) m_pPlayer->magic->m_fEarth ); 
		CDDString sz1( szString, m_iColor );
		ptDraw = CPoint( 155, 83 ) + ptTL;
		sz1.DrawString( ptDraw );
	}

}

