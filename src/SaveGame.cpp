// SaveGame.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "SaveGame.h"
#include "MainFrm.h"
#include "Bitmap.h"
#include "Globals.h"
#include "Colors.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSaveGame

CSaveGame::CSaveGame( CWnd *pWnd ) : m_iWhichGame( -1 ), m_pBackgroundImage( NULL )
{
	m_pWnd = pWnd;
	hwnd_prev = m_pWnd->m_hWnd;

	m_pTitle = new Image();
	m_pTitle->UseSystemMemory();
	m_pTitle->m_iNoColorKey = 1;
	m_pTitle->Set( 176, 35, 0, 0, IDB_SAVE_TITLE, 1, 1 );
	m_pTitle->DirectDrawInit();

	m_pDescTitle = new Image();
	m_pDescTitle->UseSystemMemory();
	m_pDescTitle->m_iNoColorKey = 1;
	m_pDescTitle->Set( 185, 32, 0, 0, IDB_SL_GAME_DESC, 1, 1 );
	m_pDescTitle->DirectDrawInit();

	m_pBox = new Image();
	m_pBox->UseSystemMemory();
	m_pBox->m_iNoColorKey = 1;
	m_pBox->Set( 259, 188, 0, 0, IDB_SAVE_GAME_SELECT, 1, 1 );
	m_pBox->DirectDrawInit();

	m_pDescOn = new Image();
	m_pDescOn->UseSystemMemory();
	m_pDescOn->m_iNoColorKey = 1;
	m_pDescOn->Set( 448, 35, 0, 0, IDB_SAVE_GAME_DESC, 1, 1 );
	m_pDescOn->DirectDrawInit();

	m_pDescOff = new Image();
	m_pDescOff->UseSystemMemory();
	m_pDescOff->m_iNoColorKey = 1;
	m_pDescOff->Set( 448, 35, 0, 0, IDB_SAVE_GAME_DESC_INACTIVE, 1, 1 );
	m_pDescOff->DirectDrawInit();

	// create window
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_POPUP | WS_VISIBLE,
		10, 
		10, 
		520, 
		346,
		pWnd->GetSafeHwnd() ,0)) return;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = this;
	m_SavedGames = pMainFrame->saved_games;

	m_ptTL = CPoint( 10, 10 );

	// Game Desc
	//m_Desc.Create(this, CRect( 252, 134, 353, 219 ), 0 );
	//m_Desc.SetWritable( 1 );
	m_Desc.Create(this,
		CRect( 36, 288, 36 + 448, 288 + 35 ), 
		IDC_NAME, 10 );
	m_Desc.SetImages( m_pDescOn, m_pDescOff, CRect( 0, 0, 448, 35 ));
	m_Desc.SetLines(1, 39);
	m_Desc.m_iLastColor = CWHITE;
	//m_Desc.AddLines( "Korr", LCOLOR, CBLACK );
	m_Desc.m_pTargetSurf = Image::m_pCommonSurf;

	// OK button
	CPoint ptOK( 53 + m_ptTL.x, 136 + m_ptTL.y );
	m_OK.UseSystemMemory();
	m_OK.m_iNoColorKey = 1;
	m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptOK.x, ptOK.y, ptOK.x+135, ptOK.y+39), this, IDC_OK ) ;
	m_OK.LoadBitmaps( IDB_SL_SAVE_UP, IDB_SL_SAVE_DOWN, 0, IDB_SL_SAVE_INACTIVE );
	//m_OK.m_bHighlightOnMouseMovement = TRUE;
	m_OK.SoundOn();
 	m_OK.m_iWhich = 3; // disable

	// Cancel button
	CPoint ptCancel( 53 + m_ptTL.x, 186 + m_ptTL.y );
	m_Cancel.UseSystemMemory();
	m_Cancel.m_iNoColorKey = 1;
	m_Cancel.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptCancel.x, ptCancel.y, ptCancel.x+135, ptCancel.y+39), this, IDC_CANCEL ) ;
	m_Cancel.LoadBitmaps( IDB_SL_CANCEL_UP, IDB_SL_CANCEL_DOWN );
	m_Cancel.SoundOn();

	// game buttons
	int iResCnt = IDB_G1U;
	for (int i=0; i<10; i++) {
		int iX = (i < 5) ? 0 : 1;
		int iY = (i < 5) ? i : i - 5;
		CPoint ptGame( 251 + iX * 128, 94 + iY * 30 );
		m_Game[i].m_bHighlightOnMouseMovement = TRUE;
		m_Game[i].m_iNoColorKey = 1;
		m_Game[i].Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptGame.x, ptGame.y, ptGame.x+79, ptGame.y+20), this, IDC_GAME1 + i) ;
		m_Game[i].LoadBitmaps( iResCnt, iResCnt+1, iResCnt+2, iResCnt+3 );
		iResCnt += 4;
	}

	/*
	CPoint ptGame( 304, 241 );
	m_Game[i].m_bHighlightOnMouseMovement = TRUE;
	m_Game[i].m_iNoColorKey = 1;
	m_Game[i].Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptGame.x, ptGame.y, ptGame.x+100, ptGame.y+20), this, IDC_GAME1 + i) ;
	m_Game[i].LoadBitmaps( IDB_GQU, IDB_GQS, IDB_GQO, IDB_GQE );
	*/


	/*
	for (int i=0; i<10; i++) {
		CPoint ptGame( 20, 60 + i * 25 );
		m_Game[i].Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptGame.x, ptGame.y, ptGame.x+1, ptGame.y+1), this, IDC_GAME1 + i) ;
		CString szText;
		szText.Format( "Game %d", i+1 );
		m_Game[i].SetText( szText, CWHITE, CGREEN, CRED, CGREY );
	}
	*/

}

int CSaveGame::DoModal() {
	CDDialog::DoModal();

 	// create background image
	m_pBackgroundImage = new Image();
	//m_pBackgroundImage->SetColorKey( 0 );
	//m_pBackgroundImage->m_iNoColorKey = 1; 
	//m_pBackgroundImage->Set( 404, 346, 0, 0, IDB_BACKGROUND_LOAD, 1, 1 );
	m_pBackgroundImage->SetCommon();
	m_pBackgroundImage->UseSystemMemory();
	m_pBackgroundImage->Set( 520, 346, 0, 0, IDB_OPTIONS, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();
	//for (int i=0; i<10; i++) 
	//	if ( !m_SavedGames[ i ].saved ) m_Game[i].Set( 3 ); // disable it

	return RunModalLoop( MLF_SHOWONIDLE );
}

CSaveGame::~CSaveGame()
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = m_pWnd;

	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage, m_pBackgroundImage = NULL;
	if (m_pTitle != NULL) delete m_pTitle, m_pTitle = NULL;
	if (m_pDescTitle != NULL) delete m_pDescTitle, m_pDescTitle = NULL;
	if (m_pBox != NULL) delete m_pBox, m_pBox = NULL;
	if (m_pDescOff != NULL) delete m_pDescOff, m_pDescOff = NULL;
	if (m_pDescOn != NULL) delete m_pDescOn, m_pDescOn = NULL;
}


BEGIN_MESSAGE_MAP(CSaveGame, CDDialog)
	//{{AFX_MSG_MAP(CSaveGame)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_GAME1, OnGame1)
	ON_BN_CLICKED(IDC_GAME2, OnGame2)
	ON_BN_CLICKED(IDC_GAME3, OnGame3)
	ON_BN_CLICKED(IDC_GAME4, OnGame4)
	ON_BN_CLICKED(IDC_GAME5, OnGame5)
	ON_BN_CLICKED(IDC_GAME6, OnGame6)
	ON_BN_CLICKED(IDC_GAME7, OnGame7)
	ON_BN_CLICKED(IDC_GAME8, OnGame8)
	ON_BN_CLICKED(IDC_GAME9, OnGame9)
	ON_BN_CLICKED(IDC_GAME10, OnGame10)
	ON_WM_SETCURSOR()
	ON_BN_CLICKED(IDC_CANCEL, OnCancel)
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_WM_KEYDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CSaveGame message handlers

BOOL CSaveGame::OnEraseBkgnd(CDC* pDC) 
{
	if (m_pBackgroundImage == NULL) return 0;

	CRect rcThis;
	CRect rcDest;
	GetWindowRect( rcDest );
	GetWindowRect( rcDest );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );

	return 1;
}

void CSaveGame::OnPaint() 
{
	if (m_pBackgroundImage == NULL) return;

	CRect rcThis;
	CRect rcDest;
	GetWindowRect( rcDest );
	GetClientRect( rcThis );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );

	CPoint ptTL( m_ptTL.x + 20, m_ptTL.y + 67 );
	{
		rcThis = CRect( 0, 0, 176, 35);
		CPoint3D ptDest( ptTL.x, ptTL.y, 0 );
		m_pTitle->put( GetPrimaryDDSurface(), ptDest, rcDest, rcThis, 0, 0 );
	}

	ptTL = CPoint( m_ptTL.x + 26, m_ptTL.y + 256 );
	{
		rcThis = CRect( 0, 0, 185, 32);
		CPoint3D ptDest( ptTL.x, ptTL.y, 0 );
		m_pDescTitle->put( GetPrimaryDDSurface(), ptDest, rcDest, rcThis, 0, 0 );
	}

	ptTL = CPoint( m_ptTL.x + 225, m_ptTL.y + 83 );
	{
		rcThis = CRect( 0, 0, 259, 188);
		CPoint3D ptDest( ptTL.x, ptTL.y, 0 );
		m_pBox->put( GetPrimaryDDSurface(), ptDest, rcDest, rcThis, 0, 0 );
	}
	GetWindowRect( rcDest );
	JustRedrew( rcDest );

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	ValidateRect( NULL );
	// Do not call CWnd::OnPaint() for painting messages
}

void CSaveGame::OnCancel()
{
	EndModalLoop( IDCANCEL );
}

void CSaveGame::OnOK()
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bFirstCombat = FALSE;
	if (m_iWhichGame == -1) EndModalLoop( IDCANCEL );
	int iOKSave = 1;
	if (m_SavedGames[ m_iWhichGame ].saved != 0) {
		char msg[80];
		sprintf( msg, "Sure you want to save over Game %d?", m_iWhichGame+1 );
		if (DDMessageBox( msg, MB_YESNO ) == IDCANCEL ) iOKSave = 0;
	}
	if (iOKSave) {
		extern CString RemasterSaveDescription( CMainFrame *, const CString & );  // remaster: + place, date
		m_SavedGames[ m_iWhichGame ].description = RemasterSaveDescription( pMainFrame, m_Desc.GetString() );
		m_SavedGames[ m_iWhichGame ].saved = 1;
		pMainFrame->OnFileSaveGame( m_iWhichGame );
		EndModalLoop( IDOK );
	}
}

void CSaveGame::SetDesc( const int &iWhich ) {
	m_iWhichGame = iWhich;
	m_Desc.ClearAll();
	extern CString RemasterSaveTypedPart( const CString & );  // remaster: the place and date are not edited
	m_Desc.AddLines( RemasterSaveTypedPart( m_SavedGames[ iWhich ].description ), CWHITE, CBLACK );

	for (int i=0; i<10; i++) {
		if (i != iWhich) {
			m_Game[i].Set( 0 );
		}
		else m_Game[i].Set( 1 );
	}
	m_Desc.SetWritable( 1 );
	m_Desc.SetFocus();
	m_OK.Set( 0 );
}

void CSaveGame::OnGame1() {	SetDesc( 0 ); }
void CSaveGame::OnGame2() {	SetDesc( 1 ); }
void CSaveGame::OnGame3() {	SetDesc( 2 ); }
void CSaveGame::OnGame4() {	SetDesc( 3 ); }
void CSaveGame::OnGame5() {	SetDesc( 4 ); }
void CSaveGame::OnGame6() {	SetDesc( 5 ); }
void CSaveGame::OnGame7() {	SetDesc( 6 ); }
void CSaveGame::OnGame8() {	SetDesc( 7 ); }
void CSaveGame::OnGame9() {	SetDesc( 8 ); }
void CSaveGame::OnGame10() { SetDesc( 9 ); }

void CSaveGame::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (!DMouseMove( nFlags )) return;
	
	CWnd::OnMouseMove(nFlags, point);
}

BOOL CSaveGame::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// All children get sword cursor
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == pWnd->GetTopLevelFrame() /*&& pWnd != this*/) {
		SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
		return TRUE; 
	}
	
	return CWnd::OnSetCursor(pWnd, nHitTest, message);
}

void CSaveGame::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar == VK_ESCAPE) {
		OnCancel();
		return;
	}
	
	CDDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}
