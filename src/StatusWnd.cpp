// StatusWnd.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "StatusWnd.h"
#include "Player.h"
#include "Bitmap.h"
#include "MainFrm.h"
#include "Globals.h"
#include "Magic.h"
#include "RandList.h"
#include "Useable.h"
#include "Weapon.h"
#include "EquipWnd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CStatusWnd
#define LCOLOR CWHITE

CStatusWnd::CStatusWnd(Player *pPlayer, CWnd* pParent) : m_pFaceImage( NULL )
{
	m_arLines.SetSize( 20, 20 ); // initialize 20 lines, grow by 20
	m_iLines = 0;
	for (int i=0; i<m_arLines.GetSize(); i++) m_arLines[i] = NULL;
	m_iColor = CCREAM;

	// create background image
	m_pBackgroundImage = new Image();
	//m_pBackgroundImage->SetColorKey( -2 );
	m_pBackgroundImage->SetCommon();
	m_pBackgroundImage->UseSystemMemory();
	//m_pBackgroundImage->m_iNoColorKey = 1; 
	m_pBackgroundImage->Set( 520, 346, 0, 0, IDB_STATUS_BACKGROUND, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();

	
	m_pFrame = new Image();
	m_pFrame->SetCommon();
	m_pFrame->UseSystemMemory();
	m_pFrame->Set( 78, 104, 0, 0, IDB_STATUS_FRAME, 1, 1 );
	m_pFrame->DirectDrawInit();

	m_pMagicProp = new Image();
	m_pMagicProp->SetCommon();
	m_pMagicProp->m_iNoColorKey = 1;
	m_pMagicProp->UseSystemMemory();
	m_pMagicProp->Set( 207, 103, 0, 0, IDB_STATUS_MAGIC, 1, 1 );
	m_pMagicProp->DirectDrawInit();

	// set flag to keep main frame from updating
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bStatusing = TRUE;
	pMainFrame->m_pStatusWnd = this;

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
		pParent->GetSafeHwnd(),0)) return;

	m_ptTL = CPoint( 10 + OverlayDX(), 10 + OverlayDY() );

	// OK button
	/*
	CPoint ptOK = CPoint( 340, 282 );
	m_OK.UseSystemMemory();
	m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptOK.x, ptOK.y, ptOK.x+17, ptOK.y+16), this, IDC_OK ) ;
	m_OK.LoadBitmaps( IDB_MESSAGEBOX_CHECK, IDB_MESSAGEBOX_CHECK_DOWN );
	*/
	CPoint ptOK( 467, 293 );
	m_OK.UseSystemMemory();
	m_OK.m_iNoColorKey = 1; 
	m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptOK.x, ptOK.y, ptOK.x+41, ptOK.y+40), this, IDC_OK ) ;
	m_OK.LoadBitmaps( IDB_NEWGAME_OK, IDB_NEWGAME_OKDOWN, 0, IDB_NEWGAME_OKINACTIVE );
	m_OK.m_pTargetSurf = Image::m_pCommonSurf;

	m_MagicProp.m_iDrawWhileFlipping = 1; // draw quickly
	m_MagicProp.Create(this, CRect( 45+5, 184+24, 45+189, 184+97 ), 0 );
	m_MagicProp.SetBackground( m_pMagicProp, CRect( 5, 24, 199, 97 ) );
	m_MagicPropBar.Create( this, CRect( 45+189, 184+24, 45+189+10, 184+97), CEquipWnd::m_pChatBarImage );
	m_MagicPropBar.Link( &m_MagicProp );

	SetPlayer( pPlayer );

}

int CStatusWnd::SetStrings() {
	// first delete the old ones
	for (int i=0; i<m_arLines.GetSize(); i++) {
		if (m_arLines[i] != NULL) delete m_arLines[i];
	}
	m_arLines.RemoveAll();
	m_iLines = 0;

	// now set the new ones
	CString szString;
	{
		// Name
		CDDString *pString = new CDDString( m_pPlayer->GetSpecialName(), m_iColor, CSTRINGOUTLINE, 1 );
		m_arLines.SetAtGrow( m_iLines++, pString );
	}

	{
		// Hit Points
		szString.Format( "%d/%d", m_pPlayer->m_iHPRem, m_pPlayer->m_iHPTot );
		CDDString *pString = new CDDString( szString, m_iColor, CSTRINGOUTLINE, 1 );
		m_arLines.SetAtGrow( m_iLines++, pString );
	}

	{
		// Magic
		if (m_pPlayer->magic) {
			szString.Format( "%d/%d", m_pPlayer->magic->m_iRemMana, 
				m_pPlayer->magic->m_iTotMana );
			szString.Format( "%d/%d", m_pPlayer->m_iHPRem, m_pPlayer->m_iHPTot );
			CDDString *pString = new CDDString( szString, m_iColor, CSTRINGOUTLINE, 1 );
			m_arLines.SetAtGrow( m_iLines++, pString );
		}
	}

	{
		// Armour
		int iDamageAbsorbed = (int) (m_pPlayer->m_fDamageAbsorbed * 100.00001 ) ;
		szString.Format( "%d%%", iDamageAbsorbed );
		CDDString *pString = new CDDString( szString, m_iColor, CSTRINGOUTLINE, 1 );
		m_arLines.SetAtGrow( m_iLines++, pString );
	}

	{
		// Strength
		szString.Format( "%d/%d", m_pPlayer->m_iStrengthTemp, m_pPlayer->m_iStrength );
		CDDString *pString = new CDDString( szString, m_iColor, CSTRINGOUTLINE, 1 );
		m_arLines.SetAtGrow( m_iLines++, pString );
	}

	{
		// Dexterity
		szString.Format( "%d/%d", m_pPlayer->m_iDexterityTemp, m_pPlayer->m_iDexterity );
		CDDString *pString = new CDDString( szString, m_iColor, CSTRINGOUTLINE, 1 );
		m_arLines.SetAtGrow( m_iLines++, pString );
	}

	{
		// Intelligence
		szString.Format( "%d/%d", m_pPlayer->m_iIntelligenceTemp, m_pPlayer->m_iIntelligence );
		CDDString *pString = new CDDString( szString, m_iColor, CSTRINGOUTLINE, 1 );
		m_arLines.SetAtGrow( m_iLines++, pString );
	}

	{
		// Burden
		CString szDesc;
		szString.Format( "%d/%d", m_pPlayer->m_iWeightCarried, m_pPlayer->m_iStrengthTemp*7 );
		CDDString *pString = new CDDString( szString, m_iColor, CSTRINGOUTLINE, 1 );
		m_arLines.SetAtGrow( m_iLines++, pString );
	}

	{
		// Speed
		szString.Format( "%d/%d", m_pPlayer->m_iCurrentSpeed, m_pPlayer->m_iBaseSpeed );
		CDDString *pString = new CDDString( szString, m_iColor, CSTRINGOUTLINE, 1 );
		m_arLines.SetAtGrow( m_iLines++, pString );
	}

	return 1;
}

CStatusWnd::~CStatusWnd()
{
	for (int i=0; i<m_arLines.GetSize(); i++) {
		if (m_arLines[i] != NULL) delete m_arLines[i];
	}
	m_arLines.RemoveAll();
	m_iLines = 0;

	if (m_pFaceImage != NULL) delete m_pFaceImage, m_pFaceImage = NULL;
	if (m_pFrame != NULL) delete m_pFrame, m_pFrame = NULL;
	if (m_pMagicProp != NULL) delete m_pMagicProp, m_pMagicProp = NULL;
	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage, m_pBackgroundImage = NULL;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bStatusing = FALSE;
	pMainFrame->m_pStatusWnd = NULL;
	pMainFrame->m_iBackgroundRedrawn = 1;  // for flipping
}


BEGIN_MESSAGE_MAP(CStatusWnd, CDDialog)
	//{{AFX_MSG_MAP(CStatusWnd)
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_WM_NCMOUSEMOVE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CStatusWnd message handlers

void CStatusWnd::OnPaint() 
{
	SetStrings();
	// CPaintDC dc(this); // device context for painting
	
	int iCount = (405/2+1) * (350/2+1);
	CRandList RandList( iCount );
	//int iTime = 1000 / iCount;
	//if (iTime <= 0) iTime = 1;
	//for (int i=0; i<iCount; i++) Sleep( iTime );

	if (m_pBackgroundImage == NULL) return;

	CRect rcThis, rcDest;
	GetClientRect( rcThis );
	GetWindowRect( rcDest );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,	rcThis, 0, 0 );
	JustRedrew( rcDest );

	if (m_pFaceImage) {
		rcThis = CRect(0, 0, 66, 95);
		rcDest = CRect(395, 78, 395+66, 78+95);  rcDest.OffsetRect( m_ptTL );
		ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
		m_pFaceImage->put( GetPrimaryDDSurface(), ptDest, rcDest, rcThis, 0, 0 );
		JustRedrew( rcDest );

		rcThis = CRect(0, 0, 78, 104);
		rcDest = CRect(388, 71, 388+78, 71+104);  rcDest.OffsetRect( m_ptTL );
		ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
		m_pFrame->put( GetPrimaryDDSurface(), ptDest, rcDest, rcThis, 0, 0 );
	}

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	m_ptDraw = m_ptTL + CPoint( 20, 70 );
	m_iDely = 15;
	int iWhich = 0;
	CString szString;
	{
		// Name
		CPoint ptName(144, 104);  ptName += m_ptTL;
		CDDString *pDDString = m_arLines.GetAt( iWhich++ );
		pDDString->DrawString( ptName );
	}

	{
		// Hit Points
		CPoint ptHP(144, 129);  ptHP += m_ptTL;
		CDDString *pDDString = m_arLines.GetAt( iWhich++ );
		pDDString->DrawString( ptHP );
	}

	{
		// Magic
		if (m_pPlayer->magic) {
			CPoint ptMana(306, 129);  ptMana += m_ptTL;
			CDDString *pDDString = m_arLines.GetAt( iWhich++ );
			pDDString->DrawString( ptMana );
		}
	}

	{
		// Armour
		int iDamageAbsorbed = (int) (m_pPlayer->m_fDamageAbsorbed * 100.00001 ) ;
		CPoint ptArmour(306, 155);  ptArmour += m_ptTL;
		CDDString *pDDString = m_arLines.GetAt( iWhich++ );
		pDDString->DrawString( ptArmour );
	}

	{
		// Strength
		CPoint ptStr(429, 204);  ptStr += m_ptTL;
		CDDString *pDDString = m_arLines.GetAt( iWhich++ );
		pDDString->DrawString( ptStr );
	}

	{
		// Dexterity
		CPoint ptDex( 429, 229 );  ptDex += m_ptTL;
		CDDString *pDDString = m_arLines.GetAt( iWhich++ );
		pDDString->DrawString( ptDex );
	}

	{
		// Intelligence
		CPoint ptInt( 429, 254 );  ptInt += m_ptTL;
		CDDString *pDDString = m_arLines.GetAt( iWhich++ );
		pDDString->DrawString( ptInt );
	}

	{
		// Burden
		CPoint ptBurden( 156, 303 );  ptBurden += m_ptTL;
		CDDString *pDDString = m_arLines.GetAt( iWhich++ );
		pDDString->DrawString( ptBurden );
	}

	{
		// Speed
		CPoint ptSpeed( 372, 303 );  ptSpeed += m_ptTL;
		CDDString *pDDString = m_arLines.GetAt( iWhich++ );
		pDDString->DrawString( ptSpeed );
	}

	ValidateRect( NULL );

	//SetFocus();
	// Do not call CWnd::OnPaint() for painting messages
}

void CStatusWnd::PaintExperience() {

	CString szString;
	{
		// Experience - Short-Range
		szString.Format( "Lvl/Exp/Nxt SR: %d/%d/%d", (int) m_pPlayer->m_dLevelSR, (int) m_pPlayer->m_dExpShortRange, 
			(int) m_pPlayer->m_dSRLevelInc );
		CDDString szStr( szString, m_iColor );
		szStr.DrawString( m_ptDraw );
		m_ptDraw += CPoint( 0, m_iDely );
	}

	{
		// Experience - Long-Range
		szString.Format( "Lvl/Exp/Nxt LR: %d/%d/%d", (int) m_pPlayer->m_dLevelLR, (int) m_pPlayer->m_dExpLongRange, 
			(int) m_pPlayer->m_dLRLevelInc );
		CDDString szStr( szString, m_iColor );
		szStr.DrawString( m_ptDraw );
		m_ptDraw += CPoint( 0, m_iDely );
	}

	{
		// Experience - Magic
		szString.Format( "Lvl/Exp/Nxt M: %d/%d/%d", (int) m_pPlayer->m_dLevelM, (int) m_pPlayer->m_dExpMagic,  
			(int) m_pPlayer->m_dMLevelInc );
		CDDString szStr( szString, m_iColor );
		szStr.DrawString( m_ptDraw );
		m_ptDraw += CPoint( 0, m_iDely );
	}

	{
		// Experience - total
		szString.Format( "Lvl/Exp/Nxt Tot: %d/%d/%d", (int) m_pPlayer->m_dLevel, 
			(int) (m_pPlayer->m_dExpMagic + m_pPlayer->m_dExpLongRange + m_pPlayer->m_dExpShortRange),  
			(int) m_pPlayer->m_dHPInc );
		CDDString szStr( szString, m_iColor );
		szStr.DrawString( m_ptDraw );
		m_ptDraw += CPoint( 0, m_iDely );
	}

}

void CStatusWnd::PaintMagic() {

	CString szString;
	// Magic
	if (m_pPlayer->magic) {
		CString szString( "Magic Skills" );
		CDDString szStr( szString, m_iColor );
		szStr.DrawString( m_ptDraw );
		m_ptDraw += CPoint( 0, m_iDely );

		szString.Format( " Earth %d", int(m_pPlayer->magic->m_fEarth) );
		szStr = szString;
		szStr.DrawString( m_ptDraw );
		m_ptDraw += CPoint( 0, m_iDely );

		CString szString3;
		szString3.Format( " Air %d", (int) m_pPlayer->magic->m_fAir );
		CDDString szStr3( szString3, m_iColor );
		szStr3.DrawString( m_ptDraw );
		m_ptDraw += CPoint( 0, m_iDely );

		CString szString4;
		szString4.Format( " Water %d", (int) m_pPlayer->magic->m_fWater );
		CDDString szStr4( szString4, m_iColor );
		szStr4.DrawString( m_ptDraw );
		m_ptDraw += CPoint( 0, m_iDely );

		CString szString5;
		szString5.Format( " Fire %d", (int) m_pPlayer->magic->m_fFire );
		CDDString szStr5( szString5, m_iColor );
		szStr5.DrawString( m_ptDraw );
		m_ptDraw += CPoint( 0, m_iDely );
	}

}

void CStatusWnd::PaintWeapons() {
	CString szString;

	{
		// Weapon - Short-Range
		CString szWeapon;
		CPoint ptWeapon( 294, 178 );  ptWeapon += m_ptTL;
		if (m_pPlayer->m_pShortRange != NULL) 
			szWeapon.Format( "%s: %d-%d (%d)", m_pPlayer->m_pShortRange->GetSpecialName(), 
			m_pPlayer->m_pShortRange->m_iDamBase,
			m_pPlayer->m_pShortRange->m_iDamBase + m_pPlayer->m_pShortRange->m_iDamRange, 
			(m_pPlayer->m_iStrengthTemp - 50) / 20);

		szString.Format( "%s", szWeapon );
		CDDString szStr( szString, m_iColor );
		szStr.DrawString( ptWeapon );
		//m_ptDraw += CPoint( 0, m_iDely );
	}

	{
		// Weapon - long-Range
		CString szWeapon;
		CPoint ptWeapon( 305, 207 );  ptWeapon += m_ptTL;
		if (m_pPlayer->m_pLongRange != NULL) 
			szWeapon.Format( "%s: %d-%d", m_pPlayer->m_pLongRange->GetSpecialName(), 
			m_pPlayer->m_pLongRange->m_iDamBase,
			m_pPlayer->m_pLongRange->m_iDamBase + m_pPlayer->m_pLongRange->m_iDamRange);

		szString.Format( "%s", szWeapon );
		CDDString szStr( szString, m_iColor );
		szStr.DrawString( ptWeapon );
		//m_ptDraw += CPoint( 0, m_iDely );
	}

}

void CStatusWnd::SetPlayer( Player *pPlayer ) {
	m_pPlayer = pPlayer;

	if (m_pFaceImage != NULL) delete m_pFaceImage, m_pFaceImage = NULL;
	m_pFaceImage = new Image();
	m_pFaceImage->SetColorKey( -2 );
	m_pFaceImage->UseSystemMemory();
	m_pFaceImage->m_iNoColorKey = 1; 
	m_pFaceImage->Set( 66, 95, 0, 0, pPlayer->m_iFaceBitmapOn, 1, 1 );
	m_pFaceImage->DirectDrawInit();

	m_MagicProp.ClearAll();
	m_MagicProp.AddLines( pPlayer->GetMagicDesc(), LCOLOR, LCOLOR );

	RedrawWindow();

}

void CStatusWnd::PostNcDestroy() 
{
	delete this;
	
	CDDialog::PostNcDestroy();
}

void CStatusWnd::OnOK() 
{
	DestroyWindow();
}

void CStatusWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar == VK_ESCAPE || nChar == 'S' ) {
		OnOK();
		return;
	}
	
	CDDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CStatusWnd::OnMouseMove(UINT nFlags, CPoint point) 
{
	//SetFocus();
	
	CDDialog::OnMouseMove(nFlags, point);
}

void CStatusWnd::OnNcMouseMove(UINT nHitTest, CPoint point) 
{
	//SetFocus();
	
	CDDialog::OnNcMouseMove(nHitTest, point);
}
