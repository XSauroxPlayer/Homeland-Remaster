// SetupWnd.cpp : implementation file
//

#include "stdafx.h"
#include "Settings.h"
#include "Homeland.h"
#include "SetupWnd.h"
#include "MainFrm.h"
#include "Bitmap.h"
#include "Globals.h"
#include "NewGame.h"
#include "LoadGame.h"
#include "SaveGame.h"
#include "DSound.h"
#include "Credits.h"
//#include "MenuFlipWnd.h"
#include "avisurface.h"
#include "DMouse.h"

// rows of screen options (see ScreenRowRect)
static const int SCREEN_ROWS = 3;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const char *szVersion = "Remaster 1.1.0";
/////////////////////////////////////////////////////////////////////////////
// CSetupWnd
Image *CSetupWnd::m_pBackgroundImage[9];

static int iCDCheck;
int CheckForFile( CString &szFile ) {
	CString szAvi = GetMainFrame()->base_dir + CString("\\") + szFile;
	CFileFind FindFile;
	unsigned char sSrcDir[4096];
	int iFoundFile = FindFile.FindFile( LPCTSTR( szAvi ), 0 );
	if (!iFoundFile) {
		// lets try to find the installation CD
		HKEY hkey;
		DWORD iType;
		CString strSection = "SOFTWARE\\DragonLore\\Homeland";
		hkey = OpenSettingsKey();

		unsigned long vnum = 4096;
		RegQueryValueEx( hkey, "SrcDir", NULL, &iType, sSrcDir, &vnum );
		RegCloseKey( hkey );
		CString szPath( sSrcDir );
		CString szDir = CString("\\");
		if (szPath.GetLength() > 0 && szPath[ szPath.GetLength()-1 ] == '\\') szDir = CString("");
		szAvi = szPath + szDir + szFile;
		iFoundFile = FindFile.FindFile( LPCTSTR( szAvi ), 0 );
	}

	return iFoundFile;
}

CSetupWnd::CSetupWnd( const int &iFullScreen, const int &iSaveOn, const int &iOKOn ) /*: m_pFlipWnd( NULL )*/
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = this;
	hwnd_prev = pMainFrame->m_hWnd;
	pMainFrame->m_bDialog = TRUE;
	pMainFrame->StopAllSounds();

	m_iFullScreen = iFullScreen;
	m_iOKOn = iOKOn;
	m_iSaveOn = iSaveOn;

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
		AfxGetMainWnd()->GetSafeHwnd(),0)) return;

	if (!iFullScreen) {
		//SetWindowPos( &wndTopMost, 119, 8, 404, 346, NULL );
		SetWindowPos( &wndTopMost, 10 + OverlayDX(), 10 + OverlayDY(), 520, 346, NULL );
	}

	// set initial positions for full-screen mode
	CPoint ptNewGame( 244, 117 );
	CPoint ptLoad( 244, 157 );
	CPoint ptSave( 0, 0 );
	CPoint ptViewIntro( 244, 197 );
	CPoint ptCredits( 244, 237 );
	CPoint ptSound( 0, 0 );
	CPoint ptMusic( 0, 0 );
	CPoint ptOK( 0, 0 );
	CPoint ptExit( 244, 277 );
	CPoint ptQuickLoad( 245, 341 );

	// now modify them for small-screen mode
	if (!iFullScreen) {
		//ptNewGame = CPoint( 20, 180 );
		//ptLoad = CPoint( 20, 230 );
		//ptSave = CPoint( 20, 280 );
		//ptOK = CPoint( 250, 230 );
		//ptExit = CPoint( 250, 280 );
		//ptExit = CPoint( 220, 216 );
		ptNewGame = CPoint( 70, 220 );
		ptLoad = CPoint( 70, 110 );
		ptSave = CPoint( 70, 275 );
		ptSound = CPoint( 250, 130 );
		ptMusic = CPoint( 250, 180 );
		ptOK = CPoint( 295, 220 );
		ptExit = CPoint( 295, 275 );
		ptQuickLoad = CPoint( 70, 165 );
	}

	// NewGame button
	if (m_iFullScreen) {
		m_NewGame.UseSystemMemory();
		m_NewGame.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptNewGame.x, ptNewGame.y, ptNewGame.x+156, ptNewGame.y+40), this, IDC_NEWGAME ) ;
		m_NewGame.LoadBitmaps( IDB_NEW_GAME_UP2, IDB_NEW_GAME_MOUSE2, IDB_NEW_GAME_DOWN2 );
		m_NewGame.m_bHighlightOnMouseMovement = TRUE;
		m_NewGame.SoundOn();
	} else {
		m_NewGame.UseSystemMemory();
		m_NewGame.m_iNoColorKey = 1;
		m_NewGame.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptNewGame.x, ptNewGame.y, ptNewGame.x+157, ptNewGame.y+38), this, IDC_NEWGAME ) ;
		m_NewGame.LoadBitmaps( IDB_NEW_GAME_DOWN, IDB_NEW_GAME_UP );
		//m_NewGame.m_bHighlightOnMouseMovement = TRUE;
		m_NewGame.SoundOn();
	}

	if (m_iFullScreen) {
		// load button
		m_Load.UseSystemMemory();
		m_Load.m_iNoColorKey = 1;
		m_Load.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptLoad.x, ptLoad.y, ptLoad.x+156, ptLoad.y+40), this, IDC_LOAD ) ;
		m_Load.LoadBitmaps( IDB_LOAD_GAME_UP2, IDB_LOAD_GAME_MOUSE2, IDB_LOAD_GAME_DOWN2 );
		m_Load.m_bHighlightOnMouseMovement = TRUE;
		m_Load.SoundOn();
	} else {
		// load button
		m_Load.UseSystemMemory();
		m_Load.m_iNoColorKey = 1;
		m_Load.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptLoad.x, ptLoad.y, ptLoad.x+157, ptLoad.y+38), this, IDC_LOAD ) ;
		m_Load.LoadBitmaps( IDB_LOAD_GAME_DOWN, IDB_LOAD_GAME_UP );
		m_Load.SoundOn();
	}

	// quickload button
	m_QuickLoad.UseSystemMemory();
	m_QuickLoad.m_iNoColorKey = 1;
	//m_Load.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
	//	CRect( ptLoad.x, ptLoad.y, ptLoad.x+153, ptLoad.y+29), this, IDC_LOAD ) ;
	//m_Load.LoadBitmaps( IDB_LOAD_GAME_NORM, IDB_LOAD_GAME_MOUSE );
	m_QuickLoad.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptQuickLoad.x, ptQuickLoad.y, ptQuickLoad.x+157, ptQuickLoad.y+38), this, IDC_QUICKLOAD ) ;
	m_QuickLoad.LoadBitmaps( IDB_QUICK_LOAD_DOWN, IDB_QUICK_LOAD_UP );
	//m_Load.m_bHighlightOnMouseMovement = TRUE;
	m_QuickLoad.SoundOn();
	if (m_iFullScreen) m_QuickLoad.ShowWindow( SW_HIDE );

	// save button
	/*
	m_Save.UseSystemMemory();
	m_Save.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptSave.x, ptSave.y, ptSave.x+140, ptSave.y+39), this, IDC_SAVE ) ;
	m_Save.LoadBitmaps( IDB_SAVE_GAME_NORM, IDB_SAVE_GAME_MOUSE, 0, IDB_SAVE_GAME_OFF );
	//m_Save.m_bHighlightOnMouseMovement = TRUE;
	m_Save.SoundOn();
	*/
	m_Save.m_iNoColorKey = 1;
	m_Save.UseSystemMemory();
	m_Save.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptSave.x, ptSave.y, ptSave.x+157, ptSave.y+38), this, IDC_SAVE ) ;
	m_Save.LoadBitmaps( IDB_SAVE_GAME_DOWN, IDB_SAVE_GAME_UP, 0, IDB_SAVE_GAME_DIS );
	//m_Save.m_bHighlightOnMouseMovement = TRUE;
	m_Save.SoundOn();
	if (!m_iSaveOn) m_Save.m_iWhich = 3; // disable;
	if (m_iFullScreen) m_Save.ShowWindow( SW_HIDE );

	// ViewIntro button
	m_ViewIntro.UseSystemMemory();
	m_ViewIntro.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptViewIntro.x, ptViewIntro.y, ptViewIntro.x+156, ptViewIntro.y+40), this, IDC_VIEWINTRO ) ;
	m_ViewIntro.LoadBitmaps( IDB_VIEW_INTRO_UP, IDB_VIEW_INTRO_MOUSE, IDB_VIEW_INTRO_DOWN );
	m_ViewIntro.m_bHighlightOnMouseMovement = TRUE;
	m_ViewIntro.SoundOn();
	//m_ViewIntro.m_iWhich = 3; // disable
	if (!m_iFullScreen) m_ViewIntro.ShowWindow( SW_HIDE );

	// Credits button
	m_Credits.UseSystemMemory();
	m_Credits.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptCredits.x, ptCredits.y, ptCredits.x+156, ptCredits.y+40), this, IDC_CREDITS ) ;
	m_Credits.LoadBitmaps( IDB_CREDITS_UP, IDB_CREDITS_MOUSE, IDB_CREDITS_DOWN );
	m_Credits.m_bHighlightOnMouseMovement = TRUE;
	m_Credits.SoundOn();
	if (!m_iFullScreen) m_Credits.ShowWindow( SW_HIDE );

	// sound & music
	if (!m_iFullScreen) {
		// moved up from 110 and 165 to make room for the screen rows
		m_MusicBar.Create( this, CRect( 294, 78, 294 + 157, 78 + 36 ), 
			m_pBackgroundImage[MUSICBAR], 0, m_pBackgroundImage[MUSICTAB] );
		m_MusicBar.SetLevels( 15 );
		m_MusicBar.Link( this, 0 );
		m_SoundBar.Create( this, CRect( 294, 136, 294 + 157, 136 + 36 ), 
			m_pBackgroundImage[SOUNDBAR], 0, m_pBackgroundImage[SOUNDTAB] );
		m_SoundBar.SetLevels( 10 );
		m_SoundBar.Link( this, 1 );
	}
	
	// Sound button
	/*
	m_Sound.UseSystemMemory();
	m_Sound.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptSound.x, ptSound.y, ptSound.x+140, ptSound.y+39), this, IDC_SOUND ) ;
	if (!CDSound::m_bDirectSound) m_Sound.EnableWindow( FALSE );
	if (CDSound::m_bSoundOn) m_Sound.LoadBitmaps( IDB_SOUNDON_NORM, IDB_SOUNDON_MOUSE );
	else m_Sound.LoadBitmaps( IDB_SOUNDOFF_NORM, IDB_SOUNDOFF_MOUSE );
	//m_Sound.m_bHighlightOnMouseMovement = TRUE;
	m_Sound.SoundOn();
	if (m_iFullScreen) m_Sound.ShowWindow( SW_HIDE );

	// Music button
	m_Music.UseSystemMemory();
	m_Music.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptMusic.x, ptMusic.y, ptMusic.x+140, ptMusic.y+39), this, IDC_MUSIC ) ;
	if (!pMainFrame->m_bmidi) m_Music.EnableWindow( FALSE );
	if (pMainFrame->midi_on) m_Music.LoadBitmaps( IDB_MUSICON_NORM, IDB_MUSICON_MOUSE );
	else m_Music.LoadBitmaps( IDB_MUSICOFF_NORM, IDB_MUSICOFF_MOUSE );
	//m_Music.m_bHighlightOnMouseMovement = TRUE;
	m_Music.SoundOn();
	if (m_iFullScreen) m_Music.ShowWindow( SW_HIDE );
	*/

	// OK button
	if (m_iFullScreen) {
		/*
		m_OK.UseSystemMemory();
		m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptOK.x, ptOK.y, ptOK.x+140, ptOK.y+39), this, IDC_OK ) ;
		m_OK.LoadBitmaps( IDB_OK_NORM, IDB_OK_MOUSE, 0, IDB_OK_OFF );
		m_OK.m_bHighlightOnMouseMovement = TRUE;
		m_OK.SoundOn();
		m_OK.ShowWindow( SW_HIDE );
 		if (!m_iOKOn) m_OK.m_iWhich = 3; // disable
		*/
	} else {
		m_OK.UseSystemMemory();
		m_OK.m_iNoColorKey = 1;
		m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptOK.x, ptOK.y, ptOK.x+157, ptOK.y+38), this, IDC_OK ) ;
		m_OK.LoadBitmaps( IDB_CONTINUE_DOWN, IDB_CONTINUE_UP, 0, IDB_CONTINUE_DIS );
		//m_OK.m_bHighlightOnMouseMovement = TRUE;
		m_OK.SoundOn();
 		if (!m_iOKOn) m_OK.m_iWhich = 3; // disable
	}

	// Exit button
	if (m_iFullScreen) {
		m_Exit.UseSystemMemory();
		m_Exit.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptExit.x, ptExit.y, ptExit.x+156, ptExit.y+39), this, IDC_EXIT ) ;
		m_Exit.LoadBitmaps( IDB_EXIT_UP2, IDB_EXIT_MOUSE2, IDB_EXIT_DOWN2 );
		m_Exit.m_bHighlightOnMouseMovement = TRUE;
		m_Exit.SoundOn();
	} else {
		m_Exit.UseSystemMemory();
		m_Exit.m_iNoColorKey = 1;
		m_Exit.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptExit.x, ptExit.y, ptExit.x+157, ptExit.y+38), this, IDC_EXIT ) ;
		m_Exit.LoadBitmaps( IDB_EXIT_DOWN, IDB_EXIT_UP );
		m_Exit.SoundOn();
	}

	/*
	if (m_iFullScreen)
		m_pFlipWnd = new CMenuFlipWnd( this );
	else m_pFlipWnd = NULL;
	*/
	//m_pFlipWnd = NULL;

	CString strSection = "SOFTWARE\\DragonLore\\Homeland";
	HKEY hkey;
	hkey = OpenSettingsKey();
	DWORD iType = REG_DWORD;
	unsigned long vnum = 4;
	RegQueryValueEx( hkey, "Sound", 0, &iType, (BYTE *) &CDSound::m_iVolume, &vnum );
	RegCloseKey( hkey );
	SetSoundLevel( CDSound::m_iVolume );

	strSection = CString("SOFTWARE\\DragonLore\\Homeland");
	hkey = OpenSettingsKey();
	iType = REG_DWORD;
	vnum = 4;
	RegQueryValueEx( hkey, "Midi", 0, &iType, (BYTE *) &(CMIDIStream::m_iVolume), &vnum );
	RegCloseKey( hkey );
	SetMusicLevel( CMIDIStream::m_iVolume );

}

int CSetupWnd::DoModal() {

	ReleaseCapture(); // because this could be from death... and the mainframe could have mouse capture

	CDDialog::DoModal();
	if (m_iFullScreen) {
		m_pBackgroundImage[0] = new Image();
		m_pBackgroundImage[0]->SetCommon();
		m_pBackgroundImage[0]->UseSystemMemory();
		m_pBackgroundImage[0]->SetCommon();
		m_pBackgroundImage[0]->m_iNoColorKey = 1; 
		m_pBackgroundImage[0]->Set( 640, 480, 0, 0, IDB_BACKGROUND_TITLE2, 1, 1 );
		m_pBackgroundImage[0]->DirectDrawInit();
	}

	return RunModalLoop( MLF_SHOWONIDLE );
}

CSetupWnd::~CSetupWnd()
{
	if (m_iFullScreen)
		delete CSetupWnd::m_pBackgroundImage[0], CSetupWnd::m_pBackgroundImage[0] = NULL;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = NULL;
	pMainFrame->m_bDialog = FALSE;
	pMainFrame->m_iBackgroundRedrawn = 1;  // for flipping

	//if (m_pFlipWnd != NULL) delete m_pFlipWnd, m_pFlipWnd = NULL;
}


BEGIN_MESSAGE_MAP(CSetupWnd, CDDialog)
	//{{AFX_MSG_MAP(CSetupWnd)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_NEWGAME, OnNewGame)
	ON_BN_CLICKED(IDC_LOAD, OnLoadGame)
	ON_BN_CLICKED(IDC_QUICKLOAD, OnQuickLoad)
	ON_BN_CLICKED(IDC_SAVE, OnSaveGame)
	ON_BN_CLICKED(IDC_VIEWINTRO, OnViewIntro)
	ON_BN_CLICKED(IDC_CREDITS, OnCredits)
	ON_BN_CLICKED(IDC_SOUND, OnSound)
	ON_BN_CLICKED(IDC_MUSIC, OnMusic)
	ON_BN_CLICKED(IDC_EXIT, OnExit)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_ACTIVATE()
	ON_WM_SETCURSOR()
	ON_WM_KEYDOWN()
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_WM_ACTIVATEAPP()
	ON_COMMAND(IDC_THRU_INTRO, OnThruIntro)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CSetupWnd message handlers

BOOL CSetupWnd::OnEraseBkgnd(CDC* pDC) 
{
	return 1;

	if (m_pBackgroundImage[!m_iFullScreen] == NULL) return 0;

	CRect rcThis, rcDest;
	GetWindowRect( rcDest );
	GetClientRect( rcThis );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage[!m_iFullScreen]->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );
	JustRedrew( rcDest );

	return 1;
}

void CSetupWnd::OnPaint() 
{
	if (m_pBackgroundImage[!m_iFullScreen] == NULL) return;

	CRect rcThis, rcDest;
	GetWindowRect( rcDest );  CRect rcDestSave( rcDest );
	GetClientRect( rcThis );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage[!m_iFullScreen]->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );

	if (m_iFullScreen == 1) {
		Sleep( 200 );
		m_iFullScreen = 2;
	} else if (m_iFullScreen == 3) return;

	/*
	if (m_iFullScreen) {
		rcThis = CRect( 0, 0, 520, 346 );
		rcDest = CRect( 60, 67, 520+60, 346+67);
		CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
		m_pBackgroundImage[1]->put( GetPrimaryDDSurface(), ptDest, rcDest,
			rcThis, 0, 0 );
	}
	*/

	if (!m_iFullScreen) {
		const CPoint ptOffset = rcDestSave.TopLeft();
		rcDest = CRect( ptOffset.x+30, ptOffset.y+70, ptOffset.x+30+200, ptOffset.y+70+39);
		rcThis = CRect( 0, 0, 200, 39);
		ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
		m_pBackgroundImage[TITLE]->put( GetPrimaryDDSurface(), ptDest, rcDest,
			rcThis, 0, 0 );

		rcDest = CRect( ptOffset.x+347, ptOffset.y+56, ptOffset.x+54+347, ptOffset.y+22+56);
		rcThis = CRect( 0, 0, 54, 22);
		ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
		m_pBackgroundImage[MUSIC]->put( GetPrimaryDDSurface(), ptDest, rcDest,
			rcThis, 0, 0 );

		rcDest = CRect( ptOffset.x+347, ptOffset.y+114, ptOffset.x+54+347, ptOffset.y+22+114);
		rcThis = CRect( 0, 0, 54, 22);
		ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
		m_pBackgroundImage[SOUND]->put( GetPrimaryDDSurface(), ptDest, rcDest,
			rcThis, 0, 0 );

		rcDest = CRect( ptOffset.x+294, ptOffset.y+78, ptOffset.x+154+294, ptOffset.y+36+78);
		rcThis = CRect( 294, 78, 294+154, 78+36);
		ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
		m_pBackgroundImage[REDUCED]->put( GetPrimaryDDSurface(), ptDest, rcDest,
			rcThis, 0, 0 );

		rcDest = CRect( ptOffset.x+294, ptOffset.y+136, ptOffset.x+154+294, ptOffset.y+36+136);
		rcThis = CRect( 294, 136, 294+154, 136+36);
		ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
		m_pBackgroundImage[REDUCED]->put( GetPrimaryDDSurface(), ptDest, rcDest,
			rcThis, 0, 0 );

		// resolution and scale, each between arrows that step it, and the
		// characters' graphics
		const ScreenMode mode = GetScreenMode();
		CString szRow[SCREEN_ROWS];
		szRow[0].Format( "<  %d x %d  >", mode.iWidth, mode.iHeight );
		szRow[1].Format( "<  Scale %dx  >", mode.iScale );
		szRow[2] = GetHDCharacters() ? "<  Characters HD  >" : "<  Characters Original  >";
		for (int i = 0; i < SCREEN_ROWS; i++) {
			rcThis = ScreenRowRect( i );
			rcDest = rcThis;
			rcDest.OffsetRect( ptOffset );
			ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
			m_pBackgroundImage[REDUCED]->put( GetPrimaryDDSurface(), ptDest, rcDest,
				rcThis, 0, 0 );
			CDDString szDD( szRow[i], CWHITE );
			szDD.DrawString( CPoint( rcDest.CenterPoint().x - szDD.GetPixelLength() / 2, rcDest.top ),
				CRect( 0, 0, g_iScreenW, g_iScreenH ) );
		}
	}

	JustRedrew( rcDestSave );

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	// the version, on the full-screen menu only: the in-game one has the screen
	// rows where it was
	if (m_iFullScreen) {
		CDDString szDD( szVersion, CWHITE );
		szDD.DrawString( CPoint( 480, 3 ) );
	}

	if (m_iFullScreen && !iCDCheck) {
		int iFilesThere = CheckForFile( CString("Intro.avi") );
		if (iFilesThere) iFilesThere = CheckForFile( CString("Credits.avi") );
		if (iFilesThere) iFilesThere = CheckForFile( CString("Final.avi") );
		if (!iFilesThere) {
			// lets try to find the installation CD
			HKEY hkey;
			DWORD iType;
			CString strSection = "SOFTWARE\\DragonLore\\Homeland";
			hkey = OpenSettingsKey();

			unsigned long vnum = 4096;
			unsigned char sSrcDir[4096];
			RegQueryValueEx( hkey, "SrcDir", NULL, &iType, sSrcDir, &vnum );

			vnum = 4;
			int Demo = 0;
			RegQueryValueEx( hkey, "Demo", NULL, &iType, (unsigned char *) &Demo, &vnum );
			RegCloseKey( hkey );

			if (!Demo) {
				CString szMsg;
				szMsg.Format("Not all files were found locally.  Please insert the Homeland CD in %s and restart Homeland.", sSrcDir );
				DDMessageBox( szMsg ); 
				EndModalLoop( IDCANCEL );
				return;
			}
		}
		iCDCheck = 1;
	}


	ValidateRect( NULL );

	// Do not call CWnd::OnPaint() for painting messages
}

// The resolution (0), scale (1) and HD characters (2) rows, in this window: a
// click on the left half steps back, on the right half forward; on the last
// one it switches between the original and the HD characters.
CRect CSetupWnd::ScreenRowRect( int iRow )
{
	return CRect( 294, 172 + iRow * 16, 452, 188 + iRow * 16 );
}

void CSetupWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (!m_iFullScreen) {
		for (int i = 0; i < SCREEN_ROWS; i++) {
			const CRect rc = ScreenRowRect( i );
			if (rc.PtInRect( point )) {
				if (i == 2) {
					SetHDCharacters( !GetHDCharacters() );
					RedrawWindow();
					return;
				}
				const int iStep = (point.x < rc.CenterPoint().x) ? -1 : 1;
				StepScreen( (i == 0) ? iStep : 0, (i == 1) ? iStep : 0 );
				return;
			}
		}
	}
	CDDialog::OnLButtonDown( nFlags, point );
}

// Switches to the next resolution or scale at once, and keeps it for next time.
void CSetupWnd::StepScreen( int iResStep, int iScaleStep )
{
	const ScreenMode mode = StepScreenMode( iResStep, iScaleStep ), cur = GetScreenMode();
	if (mode.iWidth == cur.iWidth && mode.iHeight == cur.iHeight && mode.iScale == cur.iScale) return;
	int w, h;
	if (!ScreenModeSize( mode, w, h )) return;

	// this window stays in the middle of the screen: moved first, since the
	// frame redraws everything once the screen has its new size
	const UINT uFlags = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW;
	SetWindowPos( NULL, 10 + (w - 640) / 2, 10 + (h - 480) / 2, 0, 0, uFlags );
	if (GetMainFrame()->SetScreenSize( w, h )) SetScreenMode( mode );
	else SetWindowPos( NULL, 10 + OverlayDX(), 10 + OverlayDY(), 0, 0, uFlags );
	RedrawWindow();
}


void CSetupWnd::HideButtons() {
	//m_OK.ShowWindow( SW_HIDE );
	m_NewGame.ShowWindow( SW_HIDE );
	//m_Save.ShowWindow( SW_HIDE );
	//m_Options.ShowWindow( SW_HIDE );
	m_ViewIntro.ShowWindow( SW_HIDE );
	m_Credits.ShowWindow( SW_HIDE );
	//m_Sound.ShowWindow( SW_HIDE );
	//m_Music.ShowWindow( SW_HIDE );
	m_Exit.ShowWindow( SW_HIDE );
	m_Load.ShowWindow( SW_HIDE );
	//m_OK.ShowWindow( SW_HIDE );
	//m_QuickLoad.ShowWindow( SW_HIDE );
	m_iFullScreen = 3;
	RedrawWindow();
}

void CSetupWnd::Enable( const int &iEnable ) {
	//m_OK.EnableWindow( iEnable );
	m_NewGame.EnableWindow( iEnable );
	m_ViewIntro.EnableWindow( iEnable );
	m_Credits.EnableWindow( iEnable );
	m_Exit.EnableWindow( iEnable );
	m_Load.EnableWindow( iEnable );
	CDMouse *pMouse = GetMouse();
	if (iEnable) {
		OnPaint();
		if (pMouse != NULL) {
			pMouse->m_bActive = 1;
			pMouse->m_bShowCursor = 1;
		}
	} else {
		if (pMouse != NULL) {
			pMouse->m_bActive = 0;
			pMouse->m_bShowCursor = 0;
		}
	}

}

void CSetupWnd::OnNewGame() 
{
	CNewGame NewGame( this );
	if (NewGame.DoModal() == IDOK) {
		HideButtons();
		EndModalLoop( IDOK );
	} else if (!m_iFullScreen) {
		EndModalLoop( 3 );
	}
}

void CSetupWnd::OnLoadGame() 
{
	CLoadGame LoadGame( this );
	if (m_iFullScreen) {
		LoadGame.SetWindowPos( &wndTop, 65, 72, 0, 0, SWP_NOSIZE | SWP_NOREDRAW );
		LoadGame.m_ptTL = CPoint( 65, 72 );
	} else {
		LoadGame.m_ptTL = CPoint( 10 + OverlayDX(), 10 + OverlayDY() );
		LoadGame.SetWindowPos( &wndTop, LoadGame.m_ptTL.x, LoadGame.m_ptTL.y, 0, 0, SWP_NOSIZE | SWP_NOREDRAW );
	}
	if (LoadGame.DoModal() == IDOK) {
		HideButtons();
		EndModalLoop( IDOK );
	}

}

void CSetupWnd::OnQuickLoad() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bFirstCombat = FALSE;
	if ( !pMainFrame->saved_games[ 10 ].saved ) {
		DDMessageBox("QuickLoad file is empty." );
	} else {
		pMainFrame->OnFileLoadGame( 10 );
		EndModalLoop( IDOK );
	}
}

void CSetupWnd::OnSaveGame() 
{
	CSaveGame SaveGame( this );
	if (m_iFullScreen) {
		SaveGame.SetWindowPos( &wndTop, 65, 72, 0, 0, SWP_NOSIZE | SWP_NOREDRAW );
		SaveGame.m_ptTL = CPoint( 65, 72 );
	} else {
		SaveGame.m_ptTL = CPoint( 10 + OverlayDX(), 10 + OverlayDY() );
		SaveGame.SetWindowPos( &wndTop, SaveGame.m_ptTL.x, SaveGame.m_ptTL.y, 0, 0, SWP_NOSIZE | SWP_NOREDRAW );
	}
	if (SaveGame.DoModal() == IDOK) EndModalLoop( IDOK );
}

void CSetupWnd::OnSound() 
{
	if (!CDSound::m_bDirectSound) return;

	CDSound::m_bSoundOn = !CDSound::m_bSoundOn;
	if (CDSound::m_bSoundOn) m_Sound.LoadBitmaps( IDB_SOUNDON_NORM, IDB_SOUNDON_MOUSE );
	else m_Sound.LoadBitmaps( IDB_SOUNDOFF_NORM, IDB_SOUNDOFF_MOUSE );
	m_Sound.DrawItem( NULL );

	// Update Registry Values
	CString strSection = "SOFTWARE\\DragonLore\\Homeland";

	HKEY hkey;
	hkey = OpenSettingsKey();

	unsigned long vnum = 4;
	DWORD iType = REG_DWORD;

	RegSetValueEx( hkey, "Sound", 0, iType, (CONST BYTE *) &CDSound::m_bSoundOn, 4 );

	RegCloseKey( hkey );

}

int CSetupWnd::SetSoundLevel( const int &iLevel ) {
	if (!CDSound::m_bDirectSound) {
		if (m_SoundBar.m_hWnd != NULL) m_SoundBar.SetVal( 0 );
		return 0;
	}

	CDSound::m_iVolume = iLevel;
	CDSound::m_bSoundOn = (iLevel > 0);
	//if (CDSound::m_bSoundOn) m_Sound.LoadBitmaps( IDB_SOUNDON_NORM, IDB_SOUNDON_MOUSE );
	//else m_Sound.LoadBitmaps( IDB_SOUNDOFF_NORM, IDB_SOUNDOFF_MOUSE );
	//m_Sound.DrawItem( NULL );

	// Update Registry Values
	CString strSection = "SOFTWARE\\DragonLore\\Homeland";
	HKEY hkey;
	hkey = OpenSettingsKey();
	unsigned long vnum = 4;
	DWORD iType = REG_DWORD;
	RegSetValueEx( hkey, "Sound", 0, iType, (CONST BYTE *) &CDSound::m_iVolume, 4 );
	RegCloseKey( hkey );

	if (!m_iFullScreen)
		if (m_SoundBar.m_hWnd != NULL) m_SoundBar.SetVal( iLevel );
	return iLevel;
}

void CSetupWnd::OnMusic() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (!pMainFrame->m_bmidi) m_Music.EnableWindow( FALSE );

	pMainFrame->midi_on = !pMainFrame->midi_on;
	pMainFrame->StartStopMIDI( 1 );
	if (pMainFrame->midi_on) m_Music.LoadBitmaps( IDB_MUSICON_NORM, IDB_MUSICON_MOUSE );
	else m_Music.LoadBitmaps( IDB_MUSICOFF_NORM, IDB_MUSICOFF_MOUSE );
	m_Music.DrawItem( NULL );

	// Update Registry Values
	CString strSection = "SOFTWARE\\DragonLore\\Homeland";

	HKEY hkey;
	hkey = OpenSettingsKey();

	unsigned long vnum = 4;
	DWORD iType = REG_DWORD;

	RegSetValueEx( hkey, "Midi", 0, iType, (CONST BYTE *) &(pMainFrame->midi_on), 4 );

	RegCloseKey( hkey );
}

int CSetupWnd::SetMusicLevel( const int &iLevel ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	CMIDIStream::m_iVolume = iLevel;
	pMainFrame->midi_on = (iLevel > 0);
	pMainFrame->StartStopMIDI( 1 );
	//if (pMainFrame->midi_on) m_Music.LoadBitmaps( IDB_MUSICON_NORM, IDB_MUSICON_MOUSE );
	//else m_Music.LoadBitmaps( IDB_MUSICOFF_NORM, IDB_MUSICOFF_MOUSE );
	//m_Music.DrawItem( NULL );

	// Update Registry Values
	CString strSection = "SOFTWARE\\DragonLore\\Homeland";
	HKEY hkey;
	hkey = OpenSettingsKey();
	unsigned long vnum = 4;
	DWORD iType = REG_DWORD;
	RegSetValueEx( hkey, "Midi", 0, iType, (CONST BYTE *) &(CMIDIStream::m_iVolume), 4 );
	RegCloseKey( hkey );

	if (!m_iFullScreen)
		if (m_MusicBar.m_hWnd != NULL) m_MusicBar.SetVal( iLevel );
	return iLevel;
}

extern int MovieFound();
extern CString GetMovieLoc();
static int movie; // 0 is intro, 1 is credits

void CSetupWnd::OnThruIntro() {
	if (!MovieFound()) {
		CString szMsg;
		szMsg.Format( "Please enter the Homeland CD in %s", GetMovieLoc() );
		if ( DDMessageBox( szMsg, MB_YESNO ) != IDCANCEL) {
			if (movie==0) OnViewIntro();
			else if (movie==1) OnCredits();
			return;
		} 
	}

	Enable( TRUE );
}

void CSetupWnd::OnViewIntro() 
{
	Enable( FALSE );
	movie = 0;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->PlayMovieThread( "Intro.avi", 0, 0 );

	OnPaint();
}

void CSetupWnd::OnCredits() 
{
	Enable( FALSE );
	movie = 1;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->InitMIDI( 20 ); // credits music
	pMainFrame->PlayMovieThread( "Credits.avi", 0, 0 );

	OnPaint();
		/*
	m_Credits.ShowWindow( SW_HIDE );
	m_pFlipWnd->m_iMode = 0;
	m_pFlipWnd->DoModal();

	CCredits dlg( this );
	dlg.DoModal();

	m_pFlipWnd->m_iMode = 1; // spin back
	m_pFlipWnd->DoModal();
	m_Credits.ShowWindow( SW_SHOW );
	*/
}

void CSetupWnd::OnExit() 
{
	if ( DDMessageBox( "Are you sure you want to Quit?", MB_YESNO ) != IDCANCEL) {
		EndModalLoop( IDCANCEL );
	}
}

void CSetupWnd::OnOK() 
{
	EndModalLoop( IDOK );
}

void CSetupWnd::OnMouseMove(UINT nFlags, CPoint point) 
{
	/*
	m_NewGame.Set( 0 );
	m_Load.Set( 0 );
	m_Save.Set( 0 );
	m_ViewIntro.Set( 0 );
	m_Credits.Set( 0 );
	m_Music.Set( 0 );
	m_Sound.Set( 0 );
	m_OK.Set( 0 );
	m_Exit.Set( 0 );
	*/
	if (m_iFullScreen) SetFocus();
	
	CWnd::OnMouseMove(nFlags, point);
}

void CSetupWnd::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized) 
{
	CDDialog::OnActivate(nState, pWndOther, bMinimized);
	
	//CWnd *pWnd = pWndOther->GetTopLevelFrame();
	//CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (nState == WA_ACTIVE) {
		// reset the palette... ignore any errors
		//if (pWnd != pMainFrame) pMainFrame->ShowWindow( SW_RESTORE );
		//pMainFrame->ResetPalette();
		//pMainFrame->PostMessage( WM_ACTIVATE, WA_ACTIVE, 0 );

		InvalidateRect( CRect(0, 0, 640, 480) );
	} else {
		//pMainFrame->PostMessage( WM_ACTIVATE, WA_INACTIVE, 0 );
		//if (pWnd != pMainFrame) pMainFrame->ShowWindow( SW_MINIMIZE );
	}


}

BOOL CSetupWnd::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// All children get sword cursor
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == pWnd->GetTopLevelFrame() /*&& pWnd != this*/) {
		SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
		return TRUE; 
	}
	
	return CWnd::OnSetCursor(pWnd, nHitTest, message);
}


void CSetupWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->m_lpasMovie != NULL) {
		// Only stop it: the thread playing it (CMainFrame::PlayMovie) sees it stop
		// and deletes it. Deleting it here as well freed it twice.
		pMainFrame->m_lpasMovie->Stop();
		return;
	}

	if (nChar == VK_ESCAPE) {
		if (!m_iFullScreen && m_iOKOn) {
			OnOK();
			return;
		} else return;  // ignore it
	}
	
	CDDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CSetupWnd::OnActivateApp(BOOL bActive, DWORD hTask) 
{
	CDDialog::OnActivateApp(bActive, hTask);
	
	if (bActive == 1) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		pMainFrame->ShowWindow( SW_RESTORE );
	}
	
}
