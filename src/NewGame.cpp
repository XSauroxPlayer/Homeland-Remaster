// NewGame.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "NewGame.h"
#include "SetupWnd.h"
#include "MainFrm.h"
#include "Bitmap.h"
#include "Globals.h"
#include "ChoosePlayerImage.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNewGame

#define LCOLOR CWHITE

CNewGame::CNewGame( CSetupWnd *pSetupWnd ) : m_bInitWindow( FALSE ), m_pBackgroundImage( NULL ), 
	m_iDone( 0 )
{
	for (int i=0; i<ALL_IMAGES; i++) 
		m_pText[i] = NULL;

	m_pSetupWnd = pSetupWnd;
	hwnd_prev = m_pSetupWnd->m_hWnd;

	m_pBackgroundImage = new Image();
	m_pBackgroundImage->UseSystemMemory();
	m_pBackgroundImage->m_iNoColorKey = 1; 
	m_pBackgroundImage->Set( 640, 480, 0, 0, IDB_BACKGROUND_TITLE2, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();
	m_pStone = NULL;

	m_iFirst = 1;

	// initialize player values
	m_iStr = m_iDex = m_iInt = 
		m_iStrMin = m_iDexMin = m_iIntMin = 50;
	m_iBonus = 10;

	// create window
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_POPUP | WS_VISIBLE | WS_EX_TOPMOST,
		0, //16
		0, //16
		640,
		480,
		pSetupWnd->GetSafeHwnd() ,0)) return;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = this;

	m_ptTL = CPoint( 60, 67 );

	// text windows
	//enum { NAME, STR, DEX, INT, BONUS, BAR, DOG };
	for (i=0; i<ALL_IMAGES; i++) {
		m_pText[i] = new Image();
		m_pText[i]->UseSystemMemory();
		m_pText[i]->m_iNoColorKey = 1; 
		switch( i ) {
		case NAME:
			m_pText[i]->Set( 215, 36, 0, 0, IDB_NEWGAME_NAME, 1, 1 );
			break;
		case ATT_TEXT:
			m_pText[i]->Set( 150, 119, 0, 0, IDB_NEWGAME_ATT_TXT, 1, 1 );
			break;
		case ATT_WIN:
			m_pText[i]->Set( 32, 108, 0, 0, IDB_NEWGAME_ATT_WINDOWS, 1, 1 );
			break;
		case BONUS:
			m_pText[i]->Set( 353, 45, 0, 0, IDB_NEWGAME_BONUS, 1, 1 );
			break;
		case BAR:
			m_pText[i]->Set( 458, 14, 0, 0, IDB_NEWGAME_BAR, 1, 1 );
			break;
		case DOG:
			m_pText[i]->Set( 144, 45, 0, 0, IDB_NEWGAME_DOG, 1, 1 );
			break;
		case NAMEBOX_ON:
			m_pText[i]->Set( 241, 30, 0, 0, IDB_NEWGAME_NAMEBOX_ON, 1, 1 );
			break;
		case DOGBOX_ON:
			m_pText[i]->Set( 242, 32, 0, 0, IDB_NEWGAME_DOGBOX_ON, 1, 1 );
			break;
		case NAMEBOX_OFF:
			m_pText[i]->Set( 241, 30, 0, 0, IDB_NEWGAME_NAMEBOX_OFF, 1, 1 );
			break;
		case DOGBOX_OFF:
			m_pText[i]->Set( 242, 32, 0, 0, IDB_NEWGAME_DOGBOX_OFF, 1, 1 );
			break;
		}
		m_pText[i]->DirectDrawInit();
	}

	// OK button
	CPoint ptOK( 467 + m_ptTL.x, 293 + m_ptTL.y );
	m_OK.UseSystemMemory();
	m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptOK.x, ptOK.y, ptOK.x+41, ptOK.y+40), this, IDC_OK ) ;
	m_OK.LoadBitmaps( IDB_NEWGAME_OK, IDB_NEWGAME_OKDOWN, 0, IDB_NEWGAME_OKINACTIVE );
	m_OK.m_pTargetSurf = Image::m_pCommonSurf;

	// Cancel button
	CPoint ptCancel( 12 + m_ptTL.x, 294 + m_ptTL.y );
	m_Cancel.UseSystemMemory();
	m_Cancel.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptCancel.x, ptCancel.y, ptCancel.x+40, ptCancel.y+39), this, IDC_CANCEL ) ;
	m_Cancel.LoadBitmaps( IDB_NEWGAME_CANCEL, IDB_NEWGAME_CANCEL_DOWN );
	m_Cancel.m_pTargetSurf = Image::m_pCommonSurf;

	// position
	m_iLeft = 50;
	m_iMiddle = 100;
	m_iRight = 200;

	// name window
	m_Name.SetWritable( 1 );
	m_Name.Create(this,
		CRect( m_ptTL.x + 243, m_ptTL.y + 71, m_ptTL.x + 243 + 241, m_ptTL.y + 71 + 30 ), 
		IDC_NAME, 10 );
	m_Name.SetImages( m_pText[ NAMEBOX_ON ], m_pText[ NAMEBOX_OFF ], CRect( 0, 0, 241, 30 ));
	m_Name.SetLines(1, 18);
	m_Name.AddLines( "Korr", LCOLOR, CBLACK );
	m_Name.m_pTargetSurf = Image::m_pCommonSurf;

	// dog name window
	m_NameDog.SetWritable( 1 );
	m_NameDog.Create(this, 
		CRect( m_ptTL.x + 207, m_ptTL.y + 288, m_ptTL.x + 207 + 242, m_ptTL.y + 288 + 32 ), 
		IDC_DOG_NAME, 10 );
	m_NameDog.SetImages( m_pText[ DOGBOX_ON ], m_pText[ DOGBOX_OFF ], CRect( 0, 0, 242, 32 ) );
	m_NameDog.SetLines(1, 18);
	m_NameDog.AddLines( "Kaleb", LCOLOR, CBLACK );
	m_NameDog.m_pTargetSurf = Image::m_pCommonSurf;

	// Str buttons
	CPoint ptPlusStr( m_ptTL.x + 356, m_ptTL.y + 112 );
	m_PlusStr.UseSystemMemory();
	m_PlusStr.m_iNoColorKey = 1;
	m_PlusStr.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptPlusStr.x, ptPlusStr.y, ptPlusStr.x+32, ptPlusStr.y+16), this, IDC_PLUS_STR ) ;
	m_PlusStr.LoadBitmaps( IDB_PLUS_UP, IDB_PLUS_DOWN, 0, IDB_PLUS_OFF );
	m_PlusStr.m_pTargetSurf = Image::m_pCommonSurf;
	CPoint ptMinusStr( m_ptTL.x + 356, m_ptTL.y + 128 );
	m_MinusStr.UseSystemMemory();
	m_MinusStr.m_iNoColorKey = 1;
	m_MinusStr.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptMinusStr.x, ptMinusStr.y, ptMinusStr.x+32, ptMinusStr.y+16), this, IDC_M1 ) ;
	m_MinusStr.LoadBitmaps( IDB_MINUS_UP, IDB_MINUS_DOWN, 0, IDB_MINUS_OFF );
	m_MinusStr.m_pTargetSurf = Image::m_pCommonSurf;

	// Dex buttons
	CPoint ptPlusDex( m_ptTL.x + 356, m_ptTL.y + 151 );
	m_PlusDex.UseSystemMemory();
	m_PlusDex.m_iNoColorKey = 1;
	m_PlusDex.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptPlusDex.x, ptPlusDex.y, ptPlusDex.x+32, ptPlusDex.y+16), this, IDC_PLUS_DEX ) ;
	m_PlusDex.LoadBitmaps( IDB_PLUS_UP, IDB_PLUS_DOWN, 0, IDB_PLUS_OFF );
	m_PlusDex.m_pTargetSurf = Image::m_pCommonSurf;
	CPoint ptMinusDex( m_ptTL.x + 356, m_ptTL.y + 167 );
	m_MinusDex.m_iNoColorKey = 1;
	m_MinusDex.UseSystemMemory();
	m_MinusDex.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptMinusDex.x, ptMinusDex.y, ptMinusDex.x+32, ptMinusDex.y+16), this, IDC_M2 ) ;
	m_MinusDex.LoadBitmaps( IDB_MINUS_UP, IDB_MINUS_DOWN, 0, IDB_MINUS_OFF );
	m_MinusDex.m_pTargetSurf = Image::m_pCommonSurf;

	// Int buttons
	CPoint ptPlusInt( m_ptTL.x + 356, m_ptTL.y + 190 );
	m_PlusInt.UseSystemMemory();
	m_PlusInt.m_iNoColorKey = 1;
	m_PlusInt.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptPlusInt.x, ptPlusInt.y, ptPlusInt.x+32, ptPlusInt.y+16), this, IDC_PLUS_INT ) ;
	m_PlusInt.LoadBitmaps( IDB_PLUS_UP, IDB_PLUS_DOWN, 0, IDB_PLUS_OFF );
	m_PlusInt.m_pTargetSurf = Image::m_pCommonSurf;
	CPoint ptMinusInt( m_ptTL.x + 356, m_ptTL.y + 206 );
	m_MinusInt.UseSystemMemory();
	m_MinusInt.m_iNoColorKey = 1;
	m_MinusInt.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptMinusInt.x, ptMinusInt.y, ptMinusInt.x+32, ptMinusInt.y+16), this, IDC_M3 ) ;
	m_MinusInt.LoadBitmaps( IDB_MINUS_UP, IDB_MINUS_DOWN, 0, IDB_MINUS_OFF );
	m_MinusInt.m_pTargetSurf = Image::m_pCommonSurf;

}

int CNewGame::DoModal() {

	CDDialog::DoModal();

	m_pStone = new Image();
	//m_pStone->SetColorKey( 0 );
	//m_pStone->m_iNoColorKey = 1; 
	m_pStone->UseSystemMemory();
	m_pStone->Set( 520, 346, 0, 0, IDB_OPTIONS, 1, 1 );
	m_pStone->DirectDrawInit();

	OnPaint();
	UpdateButtons();
	m_Name.SetFocus();
	m_iFocus = IDC_NAME;

    return RunModalLoop( MLF_SHOWONIDLE );
}

CNewGame::~CNewGame()
{
	delete m_pBackgroundImage, m_pBackgroundImage = NULL;

	if (m_pStone != NULL) delete m_pStone, m_pStone = NULL;

	for (int i=0; i<ALL_IMAGES; i++) {
		if (m_pText[i] != NULL) delete m_pText[i], m_pText[i] = NULL;
	}

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = m_pSetupWnd;
}


BEGIN_MESSAGE_MAP(CNewGame, CDDialog)
	//{{AFX_MSG_MAP(CNewGame)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_PLUS_STR, OnPlusStr)
	ON_BN_CLICKED(IDC_PLUS_DEX, OnPlusDex)
	ON_BN_CLICKED(IDC_PLUS_INT, OnPlusInt)
	ON_BN_CLICKED(IDC_M1, OnMinusStr)
	ON_BN_CLICKED(IDC_M2, OnMinusDex)
	ON_BN_CLICKED(IDC_M3, OnMinusInt)
	ON_WM_SETCURSOR()
	ON_WM_KEYDOWN()
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_BN_CLICKED(IDC_CANCEL, OnCancel)
	ON_BN_DOUBLECLICKED(IDC_PLUS_STR, OnPlusStr)
	ON_BN_DOUBLECLICKED(IDC_PLUS_DEX, OnPlusDex)
	ON_BN_DOUBLECLICKED(IDC_PLUS_INT, OnPlusInt)
	ON_BN_DOUBLECLICKED(IDC_M1, OnMinusStr)
	ON_BN_DOUBLECLICKED(IDC_M2, OnMinusDex)
	ON_BN_DOUBLECLICKED(IDC_M3, OnMinusInt)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CNewGame message handlers

BOOL CNewGame::OnEraseBkgnd(CDC* pDC) 
{

	if (m_pBackgroundImage == NULL) return 0;

	CRect rcThis( 0, 0, 640, 480 );
	CRect rcDest( 0, 0, 640, 480 );
	CPoint3D ptDest( 0, 0, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );

	return 1;
}

void CNewGame::OnPaint() 
{

	if (m_pBackgroundImage == NULL) return;

	/*
	if (!m_bInitWindow) {
		m_bInitWindow = TRUE;
		m_Name.SetFocus();
	}
	*/

	Image::m_Common.m_iNoColorKey = 1; 

	CRect rcThis( 0, 0, 640, 480 );
	//if (m_iFirst) {
		CRect rcDest( 0, 0, 640, 480 );
		CPoint3D ptDest( 0, 0, 0 );
		m_pBackgroundImage->put( Image::m_pCommonSurf, ptDest, rcDest,	rcThis, 0, 0 );

		if (m_pStone != NULL) {
			CRect rcThis2( 0, 0, 520, 346 );
			CRect rcDest2( m_ptTL.x, m_ptTL.y, m_ptTL.x+520, m_ptTL.y+346 );
			CPoint3D ptDest2( rcDest2.left, rcDest2.top, 0 );
			m_pStone->put( Image::m_pCommonSurf, ptDest2, rcDest2, rcThis2, 0, 0 );
		}
		/*
		{
			CRect rcThis( 0, 0, 150, 250 );
			CRect rcDest( 300, 110, 300+150, 110+250 );
			CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
			m_pPlayer[0]->put( GetPrimaryDDSurface(), ptDest, rcDest,
				rcThis, 0, 0 );
			JustRedrew( rcDest );
		}

		*/
		m_iFirst = 0;
		/*
	} else { // just redraw under text
		CRect rcDest( 50, 100, 300, 420 );
		CPoint3D ptDest( 50, 100, 0 );
		m_pBackgroundImage->put( Image::m_pCommonSurf, ptDest, rcDest,	rcDest, 0, 0 );
		JustRedrew( rcDest );

		if (m_pStone != NULL) {
			CRect rcThis( 50-30, 100-30, 300-30, 420-30 );
			CRect rcDest( 50, 100, 300, 420 );
			CPoint3D ptDest( 50, 100, 0 );
			m_pStone->put( GetPrimaryDDSurface(), ptDest, rcDest, rcThis, 0, 0 );
			JustRedrew( rcDest );
		}

	}
	*/

	if (!m_iDone) {
		for (int i=0; i<ALL_IMAGES; i++) {
			CPoint ptOffset;
			int iDraw = 1;
			switch( i ) {
			case NAME:
				ptOffset = m_ptTL + CPoint( 19, 71 );
				rcDest = CRect( ptOffset.x, ptOffset.y, ptOffset.x+215, ptOffset.y+36);
				rcThis = CRect( 0, 0, 215, 36);
				ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
				break;
			case ATT_TEXT:
				ptOffset = m_ptTL + CPoint( 115, 111 );
				rcDest = CRect( ptOffset.x, ptOffset.y, ptOffset.x+150, ptOffset.y+119);
				rcThis = CRect( 0, 0, 150, 119);
				ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
				break;
			case ATT_WIN:
				ptOffset = m_ptTL + CPoint( 302, 114 );
				rcDest = CRect( ptOffset.x, ptOffset.y, ptOffset.x+32, ptOffset.y+108);
				rcThis = CRect( 0, 0, 32, 108);
				ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
				break;
			case BONUS: 
				ptOffset = m_ptTL + CPoint( 49, 229 );
				rcDest = CRect( ptOffset.x, ptOffset.y, ptOffset.x+353, ptOffset.y+45);
				rcThis = CRect( 0, 0, 353, 45);
				ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
				break;
			case BAR:
				ptOffset = m_ptTL + CPoint( 30, 274 );
				rcDest = CRect( ptOffset.x, ptOffset.y, ptOffset.x+458, ptOffset.y+14);
				rcThis = CRect( 0, 0, 458, 14);
				ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
				break;
			case DOG:
				ptOffset = m_ptTL + CPoint( 54, 288 );
				rcDest = CRect( ptOffset.x, ptOffset.y, ptOffset.x+144, ptOffset.y+45);
				rcThis = CRect( 0, 0, 144, 45);
				ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
				break;
			case NAMEBOX_ON:
			case DOGBOX_ON:
			case NAMEBOX_OFF:
			case DOGBOX_OFF:
				iDraw = 0;
				break;
			}
			if (iDraw)
				m_pText[i]->put( Image::m_pCommonSurf, ptDest, rcDest,	rcThis, 0, 0 );
		}


		rcThis = CRect( 0, 0, 640, 480 );
		rcDest = CRect( 0, 0, 640, 480 );
		ptDest = CPoint3D( 0, 0, 0 );

		/*
		CPoint ptName( m_iLeft, 100 );
		CDDString DDName( CString("Player's Name: "), LCOLOR, CBLACK );
		DDName.DrawString( ptName, rcThis, Image::m_pCommonSurf );
		*/

		CString szStr;
		szStr.Format( "%d", m_iStr );
		CPoint ptStr( 310, 124 );
		CDDString DDStr( szStr, LCOLOR, CBLACK );
		DDStr.DrawString( ptStr + m_ptTL, rcThis, Image::m_pCommonSurf );

		CString szDex;
		szDex.Format( "%d", m_iDex );
		CPoint ptDex( 310, 163 );
		CDDString DDDex( szDex, LCOLOR, CBLACK );
		DDDex.DrawString( ptDex + m_ptTL, rcThis, Image::m_pCommonSurf );

		CString szInt;
		szInt.Format( "%d", m_iInt );
		CPoint ptInt( 310, 201 );
		CDDString DDInt( szInt, LCOLOR, CBLACK );
		DDInt.DrawString( ptInt + m_ptTL, rcThis, Image::m_pCommonSurf );

		CString szBonus;
		szBonus.Format( "%d", m_iBonus );
		CPoint ptBonus( 59, 243 );
		CDDString DDBonus( szBonus, LCOLOR, CBLACK );
		DDBonus.DrawString( ptBonus + m_ptTL, rcThis, Image::m_pCommonSurf );

		/*
		CPoint ptNameDog( m_iLeft, 360 );
		CDDString DDDogName( CString("Dog's Name: "), LCOLOR, CBLACK );
		DDDogName.DrawString( ptNameDog, rcThis, Image::m_pCommonSurf );
		*/

		CWnd *pWnd = GetWindow( GW_CHILD );
		while (pWnd != NULL) {
			pWnd->RedrawWindow();
			pWnd = pWnd->GetNextWindow();
		}
		Image::m_Common.put( GetPrimaryDDSurface(), ptDest, rcDest,	rcDest, 0, 0 );
		JustRedrew( rcDest );
	} else {
		Image::m_Common.put( GetPrimaryDDSurface(), ptDest, rcDest,	rcDest, 0, 0 );
	}


	ValidateRect( NULL );
}

void CNewGame::OnOK()
{
	if (m_iBonus > 0) {
		DDMessageBox("Please use all bonus points before leaving this screen.");
		return;
	}

	if (m_pStone != NULL) delete m_pStone, m_pStone = NULL;
	m_iFirst = m_iDone = 1;
	RedrawWindow();

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bNewGame = TRUE;
	pMainFrame->m_iStr = m_iStr;
	pMainFrame->m_iDex = m_iDex;
	pMainFrame->m_iInt = m_iInt;
	pMainFrame->m_szName = m_Name.GetString();
	pMainFrame->m_szDogName = m_NameDog.GetString();

	pMainFrame->OnFileLoadGame( -1 );
	pMainFrame->SetPlayer( NULL );
	EndModalLoop( IDOK );
}

void CNewGame::OnCancel()
{
	EndModalLoop( IDCANCEL );
}

void CNewGame::OnPlusStr()
{
	if (m_iBonus > 0) {
		m_iStr++;
		m_iBonus--;
	}
	UpdateButtons();
	InvalidateRect( NULL );
}

void CNewGame::OnPlusDex()
{
	if (m_iBonus > 0) {
		m_iDex++;
		m_iBonus--;
	}
	UpdateButtons();
	InvalidateRect( NULL );
}

void CNewGame::OnPlusInt()
{
	if (m_iBonus > 0) {
		m_iInt++;
		m_iBonus--;
	}
	UpdateButtons();
	InvalidateRect( NULL );
}

void CNewGame::OnMinusStr()
{
	if (m_iStr >= m_iStrMin) {
		m_iStr--;
		m_iBonus++;
	}
	UpdateButtons();
	InvalidateRect( NULL );
}

void CNewGame::OnMinusDex()
{
	if (m_iDex >= m_iDexMin) {
		m_iDex--;
		m_iBonus++;
	}
	UpdateButtons();
	InvalidateRect( NULL );
}

void CNewGame::OnMinusInt()
{
	if (m_iInt >= m_iIntMin) {
		m_iInt--;
		m_iBonus++;
	}
	UpdateButtons();
	InvalidateRect( NULL );
}

void CNewGame::UpdateButtons() 
{
	if (m_iStr > m_iStrMin) GetDlgItem( IDC_M1 )->EnableWindow( TRUE );
	else GetDlgItem( IDC_M1 )->EnableWindow( FALSE );
	if (m_iBonus <= 0) GetDlgItem( IDC_PLUS_STR )->EnableWindow( FALSE );
	else GetDlgItem( IDC_PLUS_STR )->EnableWindow( TRUE );

	if (m_iDex > m_iDexMin) GetDlgItem( IDC_M2 )->EnableWindow( TRUE );
	else GetDlgItem( IDC_M2 )->EnableWindow( FALSE );
	if (m_iBonus <= 0) GetDlgItem( IDC_PLUS_DEX )->EnableWindow( FALSE );
	else GetDlgItem( IDC_PLUS_DEX )->EnableWindow( TRUE );

	if (m_iInt > m_iIntMin) GetDlgItem( IDC_M3 )->EnableWindow( TRUE );
	else GetDlgItem( IDC_M3 )->EnableWindow( FALSE );
	if (m_iBonus <= 0) GetDlgItem( IDC_PLUS_INT )->EnableWindow( FALSE );
	else GetDlgItem( IDC_PLUS_INT )->EnableWindow( TRUE );

	if (m_iBonus <= 0) {
		GetDlgItem( IDC_PLUS_STR )->EnableWindow( FALSE );
		GetDlgItem( IDC_PLUS_DEX )->EnableWindow( FALSE );
		GetDlgItem( IDC_PLUS_INT )->EnableWindow( FALSE );
		//GetDlgItem( IDC_OK )->EnableWindow( TRUE );
	} else {
		//GetDlgItem( IDC_OK )->EnableWindow( FALSE );
	}

}

BOOL CNewGame::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	/*
	// All children get sword cursor
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == pWnd->GetTopLevelFrame()) {
		SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
		return TRUE; 
	}
*/
	
	return CWnd::OnSetCursor(pWnd, nHitTest, message);
}

void CNewGame::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar == VK_ESCAPE) {
		OnCancel();
		return;
	}
		
	CDDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}

