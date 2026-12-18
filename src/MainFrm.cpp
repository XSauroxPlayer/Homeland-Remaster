// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "Settings.h"
#include <math.h>
#include <direct.h>
#include "Homeland.h"

#include "MainFrm.h"
#include "FileErrors.h"
#include "afxwin.h"
#include "Wave.h"
#include "Splash.h"
#include "DIBitmap.h"
#include "AddWorld.h"
#include "land.h"

#include "object.h"
#include "map.h"
#include "mapcell.h"
#include "member.h"
#include "Player.h"
#include "Group.h"
#include "NewWorld.h"
#include "Magic.h"
#include "Objects.h" // need this to feed mapmaster the first time things are drawn
#include "UnusedNumber.h"
#include "Walls.h"
#include "MainFrmDialog.h"
#include "DDScrollBar.h"
#include "ControlPanel.h"
#include "SetupWnd.h"
#include "TimeOfDay.h"
#include "DDString.h"
#include "Inventory.h"
#include "DDRectTracker.h"
#include "DSound.h"
#include "DMouse.h"
#include "Globals.h"
#include "RandList.h"
#include "LightSource.h"
#include "CombatButtons.h"
#include "EquipWnd.h"
#include "avisurface.h"
#include "Explosion.h"
#include "HotKey.h"
#include "pevent.h"
#include "Missile.h"
#include "DDErrMsg.h"
#include "SoftDraw.h"
#include "FrameClock.h"


//#define MIDAS

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern int iDebugMode;

//#define HARD_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
	ON_WM_CREATE()
	ON_WM_TIMER()
	ON_WM_ACTIVATE()
	ON_WM_DESTROY()
	ON_WM_KEYDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_RBUTTONDBLCLK()
	ON_WM_MOUSEMOVE()
	ON_COMMAND(ID_BUILD, OnBuild)
	ON_COMMAND(ID_PAUSED, OnPaused)
	ON_COMMAND(ID_TALK, OnTalk)
	ON_COMMAND(ID_TRADE, OnTrade)
	ON_COMMAND(ID_FILE_SAVEWORLD, OnFileSaveWorld)
	ON_COMMAND(ID_TARGET, OnTarget)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_MOVE()
	ON_COMMAND(ID_PLAYER_SHOWSTATS, OnPlayerShowstats)
	ON_COMMAND(IDC_START_MAINFRAME, OnStartMainFrame)
	ON_COMMAND(IDC_THRU_INTRO, OnThruIntro)
	ON_WM_GETMINMAXINFO()
	ON_WM_SETCURSOR()
	ON_WM_WINDOWPOSCHANGING()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_PALETTEISCHANGING()
	ON_WM_PALETTECHANGED()
	ON_WM_SYSCOMMAND()
	ON_WM_KEYUP()
	ON_BN_CLICKED(IDC_PLAYER1, OnPlayer1)
	ON_BN_CLICKED(IDC_PLAYER2, OnPlayer2)
	ON_BN_CLICKED(IDC_PLAYER3, OnPlayer3)
	ON_BN_CLICKED(IDC_PLAYER4, OnPlayer4)
	ON_BN_CLICKED(IDC_PLAYER5, OnPlayer5)
	ON_BN_CLICKED(IDC_PLAYER6, OnPlayer6)
	ON_WM_DRAWITEM()
	ON_BN_CLICKED(IDC_CAST, OnCast)
	ON_BN_CLICKED(IDC_SPELLS, OnSpellsClicked)
	ON_BN_CLICKED(IDC_ITEMS, OnItemsClicked)
	ON_BN_CLICKED(IDC_COMBAT_PREF, OnCombatPref)
	ON_BN_CLICKED(IDC_MORE, OnMore)
	ON_BN_CLICKED(IDC_GROUP_ORDER, OnGroupOrder)
	ON_WM_ACTIVATEAPP()
	//}}AFX_MSG_MAP
	END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // status line indicator
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};

extern void MakeLists();
extern void MakeSpellList();
extern void DeleteLists();
extern void InitializePlayers();


#define NUMSAMPLECHANNELS 4
#define NUMMUSICCHANNELS 16

#ifdef MIDAS
int MIDASerror(void)
{
    int         error;

    error = MIDASgetLastError();
	char msg[80];
    sprintf(msg, "\nMIDAS error: %s\n", MIDASgetErrorMessage(error));
	AfxMessageBox( msg );
    if ( !MIDASclose() )
    {
        sprintf(msg, "\nBIG PANIC! MIDASclose Failed: %s\n", MIDASgetErrorMessage(
            MIDASgetLastError()));
		AfxMessageBox( msg );
	}
	return -1;
}
#endif

static UINT uMessageAutoPlay;
/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

CMainFrame::CMainFrame()
  : m_bActive(TRUE), m_pDirectDraw(NULL), m_pDDSPrimary(NULL),
    m_pDDSOffScreen(NULL), m_pDIB(NULL),
    m_pDirectSound(NULL), m_pmidiStream(NULL) , 
	m_pSpellToCast(NULL), m_pPlayerToCast(NULL), m_pRandomPlayerNums(NULL),
	m_pUseOnTarget(NULL), m_pBackgroundImage(NULL), m_bNewGame(FALSE),
	m_bMajorLoad(TRUE), m_bMajorSave(FALSE), m_pDDPalette(NULL), m_bTalking(FALSE),
	m_bTrading(FALSE), m_bFighting(FALSE), m_iNNetUpdate( 0 ), 
	m_iPlayerControlsCreated( 0 ), 
	m_bDialog( FALSE ), m_pDialogWnd( NULL ), m_iInitObjects( 0 ), m_bFirstCombat( TRUE ),
	m_iWhichPlayer( 0 ), m_pTalkWnd( NULL ),
	m_pTradeWnd( NULL ), m_pTargetHolder( NULL ), m_iFatalError( 0 ), 
	m_pControlPanel( NULL ), m_pTimeOfDay( NULL ),
	m_pInventory( NULL ), m_pInfoWnd( NULL ),
	m_pTimeString( NULL ), m_pRectTracker( NULL ),
	AllGroups( NULL ), m_pStatusWnd( NULL ), m_bStatusing( FALSE ), 
	m_pSkillsWnd( NULL ), m_bSkillsing( FALSE ),
	m_pEquipWnd( NULL ), m_bEquiping( FALSE ),
	m_bOpenContainer( FALSE ), m_pCurImage( NULL ), m_iFlip( 0 ),
	m_iCtrlDown( 0 ), m_iInvulnerable( 0 ), m_iOverloadLights( 0 ),
	m_iEnemiesNear( 0 ), rb_down( 0 ), m_iHoldFormation( 1 ),
	m_iNPCTalk( 0 ), m_pTempInventory( NULL ), m_bCreated( 0 ),
	m_bLoadGame( 1 ), m_bSaveGame( 0 ), m_pFormationImage( NULL ), m_bBaseVectorsSet( FALSE ),
	m_PauseTime( 0 ), m_pPaletteDIB( NULL ), m_iMouseOver( -1 ), m_iBackgroundRedrawn( 0 ),
	m_pGroupTempStorage( NULL ), m_pPegs( NULL ), m_iMindSense( 0 ), m_iDoubleTime( 0 ),
	m_iTargetOverride( 0 ), m_iImmobile( 0 ), m_pLastLand( NULL ), 	m_lpasMovie( NULL ),
	m_bBlow( 0 ), m_iGameStage( PRE_CREATE ), m_pStartThread( NULL ), m_pMonGen( NULL ),
	m_iStruckByLightning( 0 ), m_pHotKeys( NULL ), m_iNumeric( 0 ), m_pSetupWnd( NULL ),
	m_pFiredMissile( NULL ), m_bGameOver( 0 )
{
	if (iDebugMode) {
		AfxMessageBox( "CMainFrame::CMainFrame()" );
	}
	m_iVersion = 0;

	m_pPauseBar[0] = m_pPauseBar[1] = NULL;
	CRand::idum = 123459876;
	m_rcFormation = CRect( 400, 450, 400+28, 450+17 );

	for (int i=0; i<6; i++) m_pPlayers[i] = NULL;
	m_pPlayerIcons = NULL;
	//m_pPauseImage[0] = m_pPauseImage[1] = NULL;
	for (i=0; i<4; i++) {
		m_CombatButtons[i] = NULL;
	}

	m_time = 0;

	// Initialize the mouse cursor position
	m_ptCurPos.x = 320;
	m_ptCurPos.y = 240;
	m_mouse = m_ptCurPos;
	::SetCursorPos(m_ptCurPos.x, m_ptCurPos.y);
	last_move = 0;
	m_nCursor = IDC_WAIT_CURSOR;

	// Initialize view screen width and height: the map view keeps the 640x480
	// frame's borders (3 left and top, the HUD's 101 right and 118 bottom)
	InitScreenSize();
	sw = g_iScreenW - 104;  sh = g_iScreenH - 121;
	sw2 = sw / 2;  sh2 = sh / 2;
	m_rcFormation.OffsetRect( ScreenDX(), ScreenDY() );  // HUD bottom right

	// Initialize member variables
	midi_on = CDSound::m_bSoundOn = 1;
	m_bmidi = TRUE;
	CDSound::m_bDirectSound = FALSE;
	m_iWhichMidiSong = -1;
	lb_down = 0;
	paused = 0;
	m_iDelTime = m_iDelTimeBase = 100;
	m_iSongCheckTime = 0;
#ifdef MIDAS
	module = NULL; // for MIDAS module
#endif
	m_iBuildEver = 0;
	m_bEditor = m_bEditorOpen = FALSE;

	map_master = NULL;
	traveller = NULL;
	m_iPlayerChange = 0;
	m_iRunTime = 0;
	m_iSpeedUp = 0;
	m_iSpeedUpFactor = 5;
	m_iSlowDownFactor = 1;

	// set screen mode initially to windows
	//screen_mode = EXCLUSIVE; 
	screen_mode = WINDOWS; 

	// set ptrs to controls to NULL
	m_iUserSetAttack = 0;
	m_pDialog = NULL;
	build_mode = attack_mode = 0;
	m_iTrainingLoop = m_iLoopEnd = m_iLoopWon = m_iLoopLost = 0;
	m_iTargetMode = 0;
	m_iBitsPerPixel = 0;

	combat_mode = 0;
	for (i=0; i<NUM_SLOTS; i++) {
		saved_games[i].saved = 0;
	}
	m_bAutoSavePending = FALSE;
	m_bRecallPending = FALSE;
	m_iSpeedMult = 1;
	which_saved = 0;
	last_loaded = 0;

	first = 1;
	m_bErase = TRUE;
	m_pBackgroundImage = new Image();
	//m_pPauseImage[0] = new Image();
	//m_pPauseImage[1] = new Image();

	// reset player controls
	m_pPlayer = NULL;
	for (i=0; i<6; i++) m_pWhichPlayer[i] = NULL;
	m_pPlayerChange = NULL;
	m_iWhichList = ITEMS;

	for (i=0; i<6; i++) {
		for (int j=0; j<2; j++) {
			m_pFaceImage[i][j] = NULL;
		}
	}

	if (!m_Font.CreateFont( -13, 0, 0, 0, 400, FALSE, FALSE,
		0, ANSI_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
		FIXED_PITCH | FF_MODERN, "Courier New" )) {
		MessageBox("Could not find Courier New font.\nPossible loss of text in gameplay.",
			"Warning!");
	}

	//BackgroundBitmap.LoadBitmap( IDB_BACKGROUND );

	// initialize the direct draw image numbers
	InitDirectDrawVars();
	m_bLoadOverride = FALSE;
	m_pSaveStairs = NULL;
	m_bNoLoadPlayers = FALSE;

	m_pTimeOfDay = new CTimeOfDay();

	for (i=0; i<3; i++) m_pSavePlayers[i] = NULL;

    static CDDProgress *temp1[6] = {&m_HP1,   &m_HP2,   &m_HP3,
                                    &m_HP4,   &m_HP5,   &m_HP6};
    static CDDProgress *temp2[6] = {&m_Mana1, &m_Mana2, &m_Mana3, 
                                    &m_Mana4, &m_Mana5, &m_Mana6};
    m_hpBar = temp1;
    m_manaBar = temp2;

	m_pHotKeys = new HotKey[ 6 ];
	uMessageAutoPlay = RegisterWindowMessage("QueryCancelAutoPlay");
}

CMainFrame::~CMainFrame()
{

	if (m_pStartThread != NULL) delete m_pStartThread, m_pStartThread = NULL;

	for (int i=0; i<3; i++) 
		if (m_pSavePlayers[i] != NULL) delete m_pSavePlayers[i], m_pSavePlayers[i] = NULL;

	if (m_pFiredMissile != NULL) delete m_pFiredMissile, m_pFiredMissile = NULL;

	// delete inventory images
	CInventory::DestroyInventoryImages();
	CEquipWnd::DestroyEquipWnd();
	// due to bug, need to release all the sounds here
	FiredMissile::ReleaseAll();

	// extra pegs
	if (m_pPegs != NULL) {
		delete [] m_pPegs, m_pPegs = NULL;
	}

	if (m_pHotKeys != NULL) delete [] m_pHotKeys, m_pHotKeys = NULL;

	// delete spells running
	while (!m_SpellsInUse.IsEmpty()) delete m_SpellsInUse.RemoveHead();

	// get rid of these entries while CMainFrame still exists so that 
	// ~Member can find groups
	if (m_pCurImage != NULL) {
		for (int i=0; i<9; i++) delete m_pCurImage[i];
		delete[] m_pCurImage;
	}

	for (i=0; i<5; i++)
		if (Explosion::m_pSound[i] != NULL) delete Explosion::m_pSound[i], Explosion::m_pSound[i] = NULL;

	// clean up directinput
	for (i=0; i<6; i++) 
		if (m_pPlayers[i] != NULL) 
			delete m_pPlayers[i], m_pPlayers[i] = NULL;
	if (m_pPlayerIcons != NULL) delete m_pPlayerIcons, m_pPlayerIcons = NULL;

	m_bErase = 2; // for quitting

	if (m_pRectTracker != NULL) delete m_pRectTracker, m_pRectTracker = NULL;

	if (m_pTimeString != NULL) delete m_pTimeString, m_pTimeString = NULL;

	if (m_pTimeOfDay != NULL) delete m_pTimeOfDay, m_pTimeOfDay = NULL;

	if (m_pInventory != NULL) delete m_pInventory, m_pInventory = NULL;

	if (m_pInfoWnd != NULL) delete m_pInfoWnd, m_pInfoWnd = NULL;

	if (m_pPaletteDIB != NULL) delete m_pPaletteDIB, m_pPaletteDIB = NULL;

	// Cleanup map - this needs to be before ~CMainFrame, because when groups and
	// players ~destroy themselves, they must be able to find AfxGetMainWnd().

	if (map_master!=NULL) delete map_master, map_master = NULL;

	if (m_pGroupTempStorage!=NULL) delete m_pGroupTempStorage, m_pGroupTempStorage = NULL;

	if (m_pFormationImage != NULL) delete m_pFormationImage, m_pFormationImage = NULL;
	if (m_pPauseBar[0] != NULL) delete m_pPauseBar[0], m_pPauseBar[0] = NULL;
	if (m_pPauseBar[1] != NULL) delete m_pPauseBar[1], m_pPauseBar[1] = NULL;

	for (i=0; i<4; i++) {
		if (m_CombatButtons[i] != NULL) delete m_CombatButtons[i], m_CombatButtons[i] = NULL;
	}

	// Cleanup the graphics - this has to be called before map_master is deleted
	CleanupDirectDraw();
	if (m_pDIB != NULL) delete m_pDIB;
	CDIBitmap::CleanupPalette();

	if (AllGroups != NULL) AllGroups->Delete_Entries();
	delete AllGroups;
	AllGroups = NULL;
	//RandomEncounters->Delete_Entries();
	//delete RandomEncounters;
	RandomEncounters = NULL;

	while (!m_StoreList.IsEmpty()) delete m_StoreList.RemoveHead();
	while (!m_EventList.IsEmpty()) delete m_EventList.RemoveHead();
	while (!m_MessageVars.IsEmpty()) delete m_MessageVars.RemoveHead();

	//if (m_pDCBackground != NULL) delete m_pDCBackground;
	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage;
	//if (m_pPauseImage[0] != NULL) delete m_pPauseImage[0];
	//if (m_pPauseImage[1] != NULL) delete m_pPauseImage[1];
	if (m_pControlPanel != NULL) delete m_pControlPanel;

	if (AllGroups != NULL) { // we must have crashed in OnCreate()
		delete AllGroups;
		//delete RandomEncounters;
		// Cleanup the graphics - this has to be called before map_master is deleted
		CleanupDirectDraw();
		if (m_pDIB != NULL) delete m_pDIB;
		CDIBitmap::CleanupPalette();

		// Cleanup map - this needs to be before ~CMainFrame, because when groups and
		// players ~destroy themselves, they must be able to find AfxGetMainWnd().
		if (map_master!=NULL) delete map_master;

	}

	PlayerArray.RemoveAll();
	DeleteLists();

	if (m_pRandomPlayerNums != NULL) delete m_pRandomPlayerNums;


#ifdef MIDAS
	// stop MIDAS sample
    if ( playHandle1 != 0 )
    {
        if ( !MIDASstopSample(playHandle1) )
            MIDASerror();
    }

	// turn off MIDAS modules
	if ( module != NULL )
	{
		if ( !MIDASstopModule(module) )
			MIDASerror();
		if ( !MIDASfreeModule(module) )
			MIDASerror();
	}

	// Stop Thread
	if ( !MIDASstopPlayThread() )
        MIDASerror();

  	// Cleanup MIDAS
	if ( !MIDASclose() )
        MIDASerror();
#endif

	// Cleanup Sound
	if (CDSound::m_bDirectSound) CleanupDirectSound();
	CleanupMIDI();

	// Cleanup Keys
	/*
	for (int i=0; i<KeyArray.GetSize(); i++) {
		delete KeyArray[i];
	}
	KeyArray.RemoveAll();
	*/
	while (!m_KeyList.IsEmpty()) delete m_KeyList.RemoveHead();

	// cleanup buttons
	if (m_pDialog != NULL) delete m_pDialog;

	/*
	// Update the settings
	SetSetting( "Sound", CDSound::m_bSoundOn );
	SetSetting( "Midi", midi_on );
	SetSetting( "Windows", screen_mode );
	*/

}

//-----------------------------------------------------------------
// Public Methods
//-----------------------------------------------------------------

int CMainFrame::PlayMIDASModule( CString &name ) {
#ifdef MIDAS
	// Play MIDAS intro
	CString sz_Module = base_dir + CString("res\\") + name;
	char *cModDir = sz_Module.GetBuffer( 200 );

 	// turn off MIDAS modules
	if ( module != NULL )
	{
		if ( !MIDASstopModule(module) ) return MIDASerror();
		if ( !MIDASfreeModule(module) ) return MIDASerror();
	}

	if ( (module = MIDASloadModule( cModDir )) == NULL )	return MIDASerror();
    if ( !MIDASplayModule(module, 0) ) return MIDASerror();
#endif
	return 0;
}


int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	// CG: The following line was added by the Splash Screen component.
	//CSplashWnd::ShowSplashScreen(this);

	if (iDebugMode) {
		AfxMessageBox( "CMainFrame::OnCreate()" );
	}

	ShowCursor( FALSE );

	// set up directories
	for (int i=0; i<10; i++) {
		saved_games[i].saved = 0;
	}
	which_saved = 0;
	last_loaded = 0;

	// settings: Homeland.ini, see Settings.h
	CDSound::m_iVolume = GetSetting( "Sound" ) & 0xFF;
	CDSound::m_bSoundOn = (CDSound::m_iVolume > 0);
	for (i=0; i<11; i++) {
		CDSound::m_VolMult[i] = -pow( 10.0, (14-i) * 0.3 );
	}
	CMIDIStream::m_iVolume = GetSetting( "Midi" ) & 0xFF;
	midi_on = (CMIDIStream::m_iVolume > 0);
	screen_mode = GetSetting( "Windows" ) & 0xFF;

	m_iBuildEver = GetSetting( "Build" ) & 0xFF;
	m_bEditor = m_iBuildEver || GetSetting( "Editor" ) != 0;
	m_bEditorOpen = FALSE;
	if (m_iBuildEver) screen_mode = m_iBuildEver;

	base_dir = GetGameDir();  // was the registry "Path" value, see Settings.h
/*
	int right_side = base_dir.ReverseFind( '\\' );
	CString szRight = base_dir.Right( base_dir.GetLength() - right_side - 1 );
	if (szRight == CString("Homeland.exe"))	base_dir = base_dir.Left( right_side+1 );
*/
	temp_dir = CString( "tmp\\" );
	first = 1;

	// get to correct directory
	load_dir = GetDirectory( 0 );
	CString dir = base_dir + load_dir;
	chdir( dir );
	ReadPositionFile(); // read in "Position" file to get default world



	// read in save file descriptions
	if (iDebugMode) {
		AfxMessageBox( "read in save file descriptions" );
	}
	{
		CString filename = base_dir + CString("saved");

		try {
			CFile desc_file( filename, CFile::modeRead );
			if (iDebugMode) {
				AfxMessageBox( "successfully opened file" );
			}
			CArchive ar( &desc_file, CArchive::load );
			for (int i=0; i<11; i++) {
				ar >> saved_games[ i ].description;
				ar >> saved_games[ i ].saved;
			}
			// the AutoSave slot follows; files of the original game end here
			try {
				ar >> saved_games[ SLOT_AUTO ].description;
				ar >> saved_games[ SLOT_AUTO ].saved;
			} catch (CArchiveException *e) {
				e->Delete();
				saved_games[ SLOT_AUTO ].saved = 0;
			}
			ar.Close();
			desc_file.Close();
		}
		catch( CFileException *e )
		{
			//AfxMessageBox("File:  save not found.\nCreating new one.");
			e->Delete();
			//FileError( e );
		}
	}


	// Initialize DirectDraw
	if (iDebugMode) {
		AfxMessageBox( "Initialize DirectDraw" );
	}
	if (!InitDirectDraw( m_iInitObjects )) {
		AfxMessageBox( "Error Initiating DirectDraw");
		return -1;
	}

	m_pFormationImage = new Image();
	//m_pFormationImage->UseSystemMemory();
	//m_pFormationImage->m_iNoColorKey = 1; 
	m_pFormationImage->Set( 28, 17, 0, 0, IDB_FORMATION, 2, 1 );
	m_pFormationImage->DirectDrawInit();

	m_pPauseBar[0] = new Image();
	m_pPauseBar[0]->Set( 125, 25, 0, 0, IDB_PAUSE_OUTLINE, 1, 1 );
	m_pPauseBar[0]->DirectDrawInit();
	m_pPauseBar[1] = new Image();
	m_pPauseBar[1]->Set( 125, 25, 0, 0, IDB_PAUSE_FILL, 1, 1 );
	m_pPauseBar[1]->DirectDrawInit();

	// create mouse
	Image **pImage = new Image * [ 9 ];
	for (i=0; i<9; i++) 
		pImage[i] = new Image();
	//pImage->Set( 32, 30, 0, 0, IDB_CURSOR2, 1, 1 );
	pImage[0]->Set( 75, 56, 37, 10, IDB_CUR1, 1, 1 );
	pImage[1]->Set( 75, 56, 55, 15, IDB_CUR2, 1, 1 );
	pImage[2]->Set( 75, 56, 66, 27, IDB_CUR3, 1, 1 );
	pImage[3]->Set( 75, 56, 60, 43, IDB_CUR4, 1, 1 );
	pImage[4]->Set( 75, 56, 37, 51, IDB_CUR5, 1, 1 );
	pImage[5]->Set( 75, 56, 15, 43, IDB_CUR6, 1, 1 );
	pImage[6]->Set( 75, 56,  8, 27, IDB_CUR7, 1, 1 );
	pImage[7]->Set( 75, 56, 18, 14, IDB_CUR8, 1, 1 );
	pImage[8]->SetColorKey( 9 );
	pImage[8]->Set( 18, 19, 0, 0, IDB_CUR10, 7, 1 );
	for (i=0; i<9; i++) 
		pImage[i]->DirectDrawInit();
	((CHomelandApp *) AfxGetApp())->m_pMouse = new CDMouse( pImage );
	if (!((CHomelandApp *) AfxGetApp())->m_pMouse->
		DIInit( AfxGetApp()->m_hInstance, AfxGetMainWnd()->m_hWnd )) {
		AfxMessageBox( "Error Initiating DirectInput");
		return FALSE;
	}
	m_pCurImage = new Image * [ 9 ];
	m_pCurImage[0] = new Image();
	m_pCurImage[0]->Set( 32, 30, 5, 7, IDB_CUR_SR_OFF, 1, 1 );
	m_pCurImage[0]->DirectDrawInit();
	m_pCurImage[1] = new Image();
	m_pCurImage[1]->Set( 32, 30, 5, 7, IDB_CUR_SR_ON, 1, 1 );
	m_pCurImage[1]->DirectDrawInit();
	m_pCurImage[2] = new Image();
	m_pCurImage[2]->Set( 32, 30, 5, 7, IDB_CUR_LR_OFF, 1, 1 );
	m_pCurImage[2]->DirectDrawInit();
	m_pCurImage[3] = new Image();
	m_pCurImage[3]->Set( 32, 30, 5, 7, IDB_CUR_LR_ON, 1, 1 );
	m_pCurImage[3]->DirectDrawInit();
	m_pCurImage[4] = new Image();
	m_pCurImage[4]->Set( 32, 30, 16, 28, IDB_CUR_MV_OFF, 1, 1 );
	m_pCurImage[4]->DirectDrawInit();
	m_pCurImage[5] = new Image();
	m_pCurImage[5]->Set( 32, 30, 16, 28, IDB_CUR_MV_ON, 1, 1 );
	m_pCurImage[5]->DirectDrawInit();
	m_pCurImage[6] = new Image();
	m_pCurImage[6]->Set( 32, 30, 15, 15, IDB_CUR_WT_OFF, 1, 1 );
	m_pCurImage[6]->DirectDrawInit();
	m_pCurImage[7] = new Image();
	m_pCurImage[7]->Set( 32, 30, 15, 15, IDB_CUR_WT_ON, 1, 1 );
	m_pCurImage[7]->DirectDrawInit();
	m_pCurImage[8] = new Image();
	m_pCurImage[8]->Set( 32, 32, 0, 0, IDB_INVULNERABLE, 1, 1 );
	m_pCurImage[8]->DirectDrawInit();

	// create map
	if (iDebugMode) {
		AfxMessageBox( "create MapMaster" );
	}
	map_master = new MapMaster();

	// make Groups 
	AllGroups = new Group(); // that inserts AllGroups into GroupArray as '0'
	AllGroups->SetName( CString("All Groups") );
	RandomEncounters = new Group();
	RandomEncounters->SetName( CString("Random Encounters") );
	AllGroups->AddMember( RandomEncounters );
	AllGroups->AddToGroupArray();

	/*
	// set up info for palette animation
	int iEntry = 50;
	int iHalfEntry = iEntry/2;
	PALETTEENTRY *peWater1 = new PALETTEENTRY [ iEntry ];
	for (i=0; i<iHalfEntry; i++) {
		peWater1[i].peRed = peWater1[iEntry-i-1].peRed = 0;
		peWater1[i].peGreen = peWater1[iEntry-i-1].peGreen = 0 + (200 * i) / iHalfEntry;
		peWater1[i].peBlue = peWater1[iEntry-i-1].peBlue = 170 + ((230-170) * ( i ))/iHalfEntry;
		peWater1[i].peFlags = peWater1[iEntry-i-1].peFlags = 0;
	}
	m_PalAnim[0].Set( 245, peWater1, iEntry, 300 );
	PALETTEENTRY *peWater2 = new PALETTEENTRY [ iEntry ];
	for (i=0; i<iHalfEntry; i++) {
		peWater2[i].peRed = peWater2[iEntry-i-1].peRed = 0;
		peWater2[i].peGreen = peWater2[iEntry-i-1].peGreen = 0 + (200 * i) / iHalfEntry;
		peWater2[i].peBlue = peWater2[iEntry-i-1].peBlue = 170 + ((230-170) * ( i ))/iHalfEntry;
		peWater2[i].peFlags = peWater2[iEntry-i-1].peFlags = 0;
	}
	m_PalAnim[1].Set( 244, peWater2, iEntry, 500 );
	*/

#ifdef MIDAS
	// Startup MIDAS
	if ( !MIDASstartup() )
        return MIDASerror();

	// Decrease the size of buffer used: 
    MIDASsetOption(MIDAS_OPTION_MIXBUFLEN, 150);
    MIDASsetOption(MIDAS_OPTION_MIXBUFBLOCKS, 4);

    // Initialize MIDAS and start play thread:
    if ( !MIDASinit() )
        return MIDASerror();

	// start thread
    if ( !MIDASstartPlayThread(0) )
        MIDASerror();

    // Open all channels: 
    if ( !MIDASopenChannels(NUMSAMPLECHANNELS + NUMMUSICCHANNELS) )
        return MIDASerror();

    // The first NUMSAMPLECHANNELS are used for samples and the rest for
    // music 

    // Set automatic sample channel range:
	if ( !MIDASsetAutoEffectChannels(0, NUMSAMPLECHANNELS) )
        return MIDASerror();

	// Play MIDAS intro
	int ret;
	if ((ret=PlayMIDASModule( CString("homeland.mod") ))) return ret;
#endif

	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// Initialize DirectSound
	if (!InitDirectSound()) {
		m_bmidi = FALSE;
		CDSound::m_bSoundOn = 0;
		midi_on = 0;
	}
    //return -1;

	//return -1;
	// CG: The following block was added by the ToolTips component.
	{
		// Create the ToolTip control.
		/*
		m_tooltip.Create(this, TTS_ALWAYSTIP);
		m_tooltip.Activate(TRUE);
		m_tooltip.SetDelayTime( 300 );
		*/

	}

	/*
	if (!m_wndToolBar.Create(this) ||
		!m_wndToolBar.LoadToolBar(IDR_MAINFRAME))
	{
		TRACE0("Failed to create toolbar\n");
		return -1;      // fail to create
	}

	if (!m_wndStatusBar.Create(this) ||
		!m_wndStatusBar.SetIndicators(indicators,
		  sizeof(indicators)/sizeof(UINT)))
	{
		TRACE0("Failed to create status bar\n");
		return -1;      // fail to create
	}

	// TODO: Remove this if you don't want tool tips or a resizeable toolbar
	m_wndToolBar.SetBarStyle(m_wndToolBar.GetBarStyle() |
		CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC);

	// TODO: Delete these three lines if you don't want the toolbar to
	//  be dockable
	m_wndToolBar.EnableDocking(CBRS_ALIGN_ANY);
	EnableDocking(CBRS_ALIGN_ANY);
	DockControlBar(&m_wndToolBar);
	*/

   

	//InitMIDI( 1 );

	/*
	// Seed the random number generator
	::srand((UINT)timeGetTime());
	*/

	// get screen coordinates
	CRect rScreen;
	GetWindowRect( rScreen );
	ptTopLeft = rScreen.TopLeft() + CPoint(3, 3);
	m_ptThumbnailTopLeft = rScreen.TopLeft() + CPoint( 207, 371 + ScreenDY() );
	rcScreen = CRect( ptTopLeft.x, ptTopLeft.y, ptTopLeft.x + sw, ptTopLeft.y + sh );
	//rcScreen = CRect( ptTopLeft.x, ptTopLeft.y, ptTopLeft.x + sw+2, ptTopLeft.y + sh+26 );

    PostMessage(WM_COMMAND, IDC_START_MAINFRAME, 0);

	return 0;

}


/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}

#endif //_DEBUG


/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers


/*
void CALLBACK TimerProc(HWND hwnd, UINT uMsg, UINT idEvent, DWORD dwTime ) {
	CMainFrame *m_CMF = (CMainFrame *) FromHandle( hwnd );
	if (idEvent == m_CMF->m_uiUpdateTimerID) {
		CHomelandView *m_CHV = (CHomelandView *) m_CMF->GetActiveView();

		// update time in doc
		CHomelandDoc *m_CHD = m_CHV->GetDocument();
		m_CHD->m_time += 1;

		// update drawing
		//m_CMF->Update();
	}
}
*/

int CMainFrame::CleanUpOnError() {
	// should shut down DirectDraw
	CleanupDirectDraw();
	if (m_pDIB != NULL) delete m_pDIB;
	CDIBitmap::CleanupPalette();
	CleanupMIDI();
	AfxMessageBox("Major Crash!  Hope we escaped DirectX OK.");
	return 1;
}

void CMainFrame::OnDestroy() 
{
	while (!DoObjects.IsEmpty()) {
		 Object *pObj = (Object *) DoObjects.RemoveHead();
		 delete pObj;
	}

	ShowWindow( SW_HIDE );
	CFrameWnd::OnDestroy();
	
	// Kill the timer
	FrameClockStop();  // remaster: was KillTimer (FrameClock.h)
	
}


void CMainFrame::SetCombatMode( const int &iMode ) {
	combat_mode = iMode;
	if (combat_mode) {
		// disable control panel
		//m_pControlPanel->ShowWindow( SW_HIDE );
		//m_pControlPanel->EnableWindow( FALSE );
		
		// show combat controls
		//m_pCombatOptions->ShowWindow( SW_SHOW );
		//m_pCombatOptions->EnableWindow( TRUE );
		//m_pCombatOptions->SetPlayer( m_pPlayer );
		m_bFighting = TRUE;

		// pause and turn off any targeting
		paused = 1;
		m_pUseOnTarget = NULL;
		m_pTargetUser = NULL;
		CDMouse *pMouse = GetMouse();
		if (pMouse != NULL) {
			pMouse->UnsetTempCursor();
		}
		Target( 0 );
		m_pSpellToCast = NULL;
		m_pPlayerToCast = NULL;

		// clear out targets
		for (int i=0; i<6; i++) {
			Player *pPlayer = GetPlayer( i );
			if (pPlayer != NULL) pPlayer->UnsetAsTarget();
		}
		lb_down = 0;
	} else {
		// disable combat controls
		//m_pCombatOptions->ShowWindow( SW_HIDE );
		//m_pCombatOptions->EnableWindow( FALSE );
		
		// show control panel
		//m_pControlPanel->ShowWindow( SW_SHOW );
		//m_pControlPanel->EnableWindow( TRUE );
		m_bFighting = FALSE;

		// unpause and turn off any targeting
		paused = 0;
		m_pUseOnTarget = NULL;
		m_pTargetUser = NULL;
		CDMouse *pMouse = GetMouse();
		if (pMouse != NULL) {
			pMouse->UnsetTempCursor();
		}
		Target( 0 );
		m_pSpellToCast = NULL;
		m_pPlayerToCast = NULL;

		// clear out targets
		for (int i=0; i<6; i++) {
			Player *pPlayer = GetPlayer( i );
			if (pPlayer != NULL) pPlayer->UnsetAsTarget();
		}

		// return old mouse
		GetMouse()->UnsetTempCursor();
	}

}

void CMainFrame::OnMove(int x, int y) 
{
	CFrameWnd::OnMove(x, y);
	
	ptTopLeft = CPoint( x + 3, y + 3 );
	m_ptThumbnailTopLeft = CPoint( x + 207, y + 371 + ScreenDY() );
	rcScreen = CRect( ptTopLeft.x, ptTopLeft.y, ptTopLeft.x + sw, ptTopLeft.y + sh );
	//rcScreen = CRect( ptTopLeft.x, ptTopLeft.y, ptTopLeft.x + sw+2, ptTopLeft.y + sh+26 );
	
}

// Changes the logical screen to w x h during the game (the resolution and the
// scale in Options): the display, the map view and the HUD follow at once, the
// HUD's parts keeping to the screen's edges as they do at start-up. Then it
// redraws the frame and its windows, so a window that moves with the screen
// (as Options does) should be moved first.
bool CMainFrame::SetScreenSize( int w, int h )
{
	const int ddx = w - g_iScreenW, ddy = h - g_iScreenH;
	if (ddx == 0 && ddy == 0) return true;
	if (m_iGameStage != GAMEPLAY || !SoftDrawSetMode( w, h )) return false;
	g_iScreenW = w;  g_iScreenH = h;

	// map view, and the cells around the party if the larger view needs more
	sw = w - 104;  sh = h - 121;
	sw2 = sw / 2;  sh2 = sh / 2;
	rcScreen = CRect( ptTopLeft.x, ptTopLeft.y, ptTopLeft.x + sw, ptTopLeft.y + sh );
	map_master->ResizeView();
	if (!map_master->ViewInMemory( map_master->cell )) Load();

	// the HUD art spread out to the new edges
	LPDDSURFACEVERSION pBack = m_pBackgroundImage->m_pSurf[0].m_pDDSurface;
	pBack->Restore();
	m_pBackgroundImage->DirectDrawInit();
	pBack = m_pBackgroundImage->m_pSurf[0].m_pDDSurface;
	ComposeHudBackground();

	// a child window moved by x,y: where it is now, in the frame's coordinates
	auto move = [this]( CWnd *pWnd, int x, int y ) {
		CRect rc;
		pWnd->GetWindowRect( rc );
		ScreenToClient( rc );
		rc.OffsetRect( x, y );
		pWnd->MoveWindow( rc, FALSE );
		return rc;
	};
	// the bottom bar keeps to the bottom edge, its right half to the right one
	for (int i = 0; i < 4; i++) {
		const int x = (i < 2) ? 0 : ddx;
		m_ptIcons[i].Offset( x, ddy );
		m_rcPlayers[i].OffsetRect( x, ddy );
		m_CombatButtons[i]->m_ptTopLeft.Offset( x, ddy );
		m_hpBar[i]->SetBackground( pBack, move( m_hpBar[i], x, ddy ) );
		m_manaBar[i]->SetBackground( pBack, move( m_manaBar[i], x, ddy ) );
	}
	// the info panel changes width: a new one, empty, as its lines wrap anew
	if (m_pInfoWnd != NULL) {
		m_pInfoWnd->DestroyWindow();
		delete m_pInfoWnd;
	}
	CreateInfoWnd();
	m_rcFormation.OffsetRect( ddx, ddy );
	m_ptThumbnailTopLeft.y += ddy;
	// the right column keeps to the right edge, its buttons to the bottom one
	if (m_pInventory != NULL) m_pInventory->ShiftX( ddx );
	if (m_pControlPanel != NULL) move( m_pControlPanel, ddx, ddy );

	CDMouse *pMouse = GetMouse();
	pMouse->m_rcScreen = CRect( 0, 0, w, h );
	if (screen_mode == EXCLUSIVE) {
		pMouse->m_xLimit = w - 8;
		pMouse->m_yLimit = h - 8;
		pMouse->m_xPos = min( pMouse->m_xPos, pMouse->m_xLimit );
		pMouse->m_yPos = min( pMouse->m_yPos, pMouse->m_yLimit );
	}

	// draw it all: the background and the map in the back buffer, which the
	// frame's OnPaint shows before it draws the minimap and the windows, then
	// the portraits, which go straight to the screen
	SoftDrawSetView( w, h );
	CRect rScreen( 0, 0, w, h );
	m_pDDSOffScreen->BltFast( 0, 0, pBack, rScreen, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY );
	DrawPlayscreen( UPDATE );
	RedrawWindow( NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW );
	UpdatePlayerControls( 1 );
	return true;
}

int CMainFrame::OnOptions( int iSaveOn, int iOKOn )
{
	m_pSetupWnd = new CSetupWnd( m_iFullScreenSetup, iSaveOn, iOKOn );
	int iRet = m_pSetupWnd->DoModal();
	if (!m_iFullScreenSetup) delete m_pSetupWnd, m_pSetupWnd = NULL;

	if (iRet == IDOK) return 1;
	else if (iRet == 3) { // switch from small screen to large
		m_pSetupWnd = new CSetupWnd( 1, 0, 0 );
		int iRet = m_pSetupWnd->DoModal();
		delete m_pSetupWnd, m_pSetupWnd = NULL;
		if (iRet== IDOK) return 1;
	}

	return 0;
}

void CMainFrame::OnSyncAquire() {
	TRACE("CMainFrame::OnSyncAquire\n");
    GetMouse()->SyncAcquire();
}

//static int inActivate = 0;

void CMainFrame::OnActivateApp(BOOL bActive, DWORD hTask) 
{
	if (screen_mode==WINDOWS) return;

	if (m_iGameStage==PRE_CREATE) {
		CFrameWnd::OnActivateApp(bActive, hTask);
		return;
	}

	TRACE2( "OnActivateApp %d, GameStage %d\n", bActive, m_iGameStage );
	if (bActive && hTask == NULL) m_bActive = 0;
	else m_bActive = bActive;

	if (m_bActive) {
	}
	if (!m_bActive) {
		FrameClockStop();  // remaster: was KillTimer (FrameClock.h)
		m_uiTimerID = 0;
		if (m_iGameStage!=INTRO_AVI) {
		//EnableWindow( FALSE );
			ShowWindow( SW_MINIMIZE );
			//ShowWindow( SW_HIDE );
			CDMouse *pMouse = GetMouse();
			if (pMouse != NULL) {
				pMouse->m_bActive = 0;
				pMouse->m_bShowCursor = 0;
			}
		} else return; // sneak out?
	} else {
		ShowWindow( SW_RESTORE );
		//PostMessage( WM_ACTIVATE, WA_ACTIVE, 0 );
		if (m_uiTimerID == 0 && m_iGameStage==GAMEPLAY) 
			m_uiTimerID = FrameClockStart( m_hWnd, IDT_FLIP );  // remaster: was SetTimer, 50 ms (FrameClock.h)
		if (/*screen_mode == EXCLUSIVE && */m_iGameStage==INTRO_SETUP) {
			RestartDirectDraw();
			Load();
		}
		if (m_iGameStage==GAMEPLAY) {
			m_pBackgroundImage->m_pSurf[0].m_pDDSurface->Restore();
			m_pBackgroundImage->DirectDrawInit();
			ComposeHudBackground();
			m_pDDSOffScreen->Restore();
			m_pDDSPrimary->Restore();
			CDMouse *pMouse = GetMouse();
			for (int i=0; i<9; i++) { 
				pMouse->m_pMainImages[i]->Restore();
				pMouse->m_pMainImages[i]->DirectDrawInit();
			}
			pMouse->m_bActive = 1;
			pMouse->SyncAcquire();
			CRect rScreen( 0, 0, g_iScreenW, g_iScreenH );
			m_pDDSOffScreen->BltFast( 0, 0, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, 
				rScreen, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY );
			m_pDDSPrimary->BltFast( 0, 0, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, 
				rScreen, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY ); 
            /*m_pDDSPrimary->Blt(
                &rScreen,                // dest rect
				m_pDDSOffScreen,     // src surface
				NULL,                   // src rect (all of it)
				DDBLT_WAIT,
				NULL); mojo*/
		}
	}
	
	CFrameWnd::OnActivateApp(bActive, hTask);
}

void CMainFrame::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized) 
{
	//if (!m_bActive || nState!=WA_INACTIVE) {
	//	nState = WA_INACTIVE;
	//}
	//if (inActivate) return;
	//inActivate = 1;

	if ((m_iFatalError && nState == WA_INACTIVE) || m_bErase==2) {
		TRACE0( "No Activation during Error Report or while Quitting\n" );
		m_bActive = FALSE;
		//inActivate = 0;
		return; 
	}

	CFrameWnd::OnActivate(nState, pWndOther, bMinimized);
	
	if (traveller != NULL && m_iSpeedUp) {
		traveller->FightingInfo();
		m_iSpeedUp = 0;
		SetDelTime(); // resets delTime
		m_iRunTime = 0;
		lb_down = 0;
	}

	CWnd *pWnd;
	if (pWndOther) pWnd = pWndOther->GetTopLevelFrame();
	else pWnd = NULL;

	CDMouse *pMouse = GetMouse();

	// Update active flags
	if (nState == WA_INACTIVE) {

		// Pause the music
		if (pWnd != this) {
			if (m_pmidiStream != NULL)
				if (m_bmidi) 
					if (midi_on) m_pmidiStream->Pause();

		}
	} else {

		// reset the palette... ignore any errors
		if (m_pDDPalette != NULL && m_pDDSPrimary != NULL) {
			m_pDDPalette->SetEntries( 0, 0, 256, m_pePalette );
			m_pDDSPrimary->SetPalette(m_pDDPalette);
		}
		//SetRedraw( TRUE );

		//if (!m_bErase) {
			InvalidateRect( CRect(0, 0, g_iScreenW, g_iScreenH) );

			// activate tool tips, once everythin is drawn the first time (m_bErase)
			//m_tooltip.Activate(TRUE);

		//}
		// Restart the music
		if (pWnd != this)
			if (m_pmidiStream != NULL)
				if (m_bmidi) 
					if (midi_on) m_pmidiStream->Restart();

	
		/*
		if (m_iGameStage==1 && pWnd != this) {
			ShowWindow( SW_RESTORE );
			if (m_pDIB != NULL) RestartDirectDraw();
		}
		*/
		
	}

	if (pMouse != NULL && m_iGameStage != INTRO_AVI) {
		int iShowCursor = 0;
		if (nState == WA_ACTIVE || nState == WA_CLICKACTIVE) {
			m_bActive = pMouse->m_bActive = 1;
			TRACE("OnActivate Active\n");
		} else { 
			// main frame going inactive... but a child window could be activating,
			// so mouse should still be acitve.
			TRACE2("OnActivate InActive %d %d\n", pWnd == NULL, pWnd == this);
			m_bActive = pMouse->m_bActive = (pWnd == this);

			// now check the case where its a subwindow of MainFrame which is windows based
			if (pWndOther != NULL && pMouse->m_bActive) {
				if (pWndOther->GetStyle() & WS_POPUP) {
					if (m_iBuildEver || m_bEditorOpen) {
						m_bActive = pMouse->m_bActive = 0;
						iShowCursor = 1; 
					}
					else m_bActive = pMouse->m_bActive = 1;
				}
			}

			// now for the special cases of dialog
			if (pWndOther != NULL && m_pDialog != NULL) {
				if (pWndOther == m_pDialog || m_pDialog->IsChild( pWndOther ) ) {
					m_bActive = pMouse->m_bActive = 0;
					iShowCursor = 1;
				}
			}
			// remaster: the world editor's windows (its Controls and the dialogs they open) leave
			// the game running and drawing, so what they change shows at once; only the game's
			// mouse rests while the Windows cursor is over them
			if (m_bEditorOpen && pWndOther != NULL && !pMouse->m_bActive) {
				DWORD dwPid = 0;
				::GetWindowThreadProcessId( pWndOther->m_hWnd, &dwPid );
				if (dwPid == ::GetCurrentProcessId()) m_bActive = 1;
			}
		}
		TRACE2("CMainFrame::OnActivate %d %d\n", iShowCursor, pMouse->m_bActive);
		pMouse->SyncAcquire( iShowCursor );
	}

	if (m_bActive) TRACE0( "Homeland is Active\n" );
	else TRACE0( "Homeland is Inactive\n");

	//inActivate = 0;

}

BOOL CMainFrame::VerifyDDSurfaces()
{
	return TRUE;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs) 
{
/*
typedef struct tagCREATESTRUCT {
	LPVOID    lpCreateParams;
	HANDLE    hInstance;
	HMENU     hMenu;
	HWND      hwndParent;
	int       cy;
	int       cx;
	int       y;
	int       x;
	LONG      style;
	LPCSTR    lpszName;
	LPCSTR    lpszClass;
	DWORD     dwExStyle;
} CREATESTRUCT;
*/

	//cs.style = 0;
	//cs.dwExStyle = 0;
	cs.x = 0;
	cs.y = 0;

	if (screen_mode == EXCLUSIVE) {
		cs.cx = 640;
		cs.cy = 480;
	} else {
		cs.cx = 820;//640  mojo
		cs.cy = 480;
	}

	//cs.style ^= WS_MAXIMIZEBOX;

	//return TRUE;

	BOOL ret = CFrameWnd::PreCreateWindow(cs);

	// above adds the damn border back on 
	if (cs.dwExStyle & WS_EX_CLIENTEDGE) cs.dwExStyle ^= WS_EX_CLIENTEDGE;

	return ret;
}

UINT MyThreadProc( LPVOID pParam ) {
	CMainFrame *pMainFrame = (CMainFrame *) pParam;

	if (pMainFrame == NULL ||
			!pMainFrame->IsKindOf(RUNTIME_CLASS(CMainFrame)))
	return -1; // illegal parameter

	// Construct lists of items - must be after DirectDraw 'cause I use pointers to
	// the images in the lists
	TRACE( "Make Lists\n" );
	if (pMainFrame->m_iBuildEver) MakeLists();
	//MakeLists();

	TRACE( "InitDirectDrawObjects\n" );
	if (!pMainFrame->InitDirectDrawObjects()) {
	    pMainFrame->MessageBox("Could not Initiate DirectDraw Objects!", "DirectDraw Error");
		pMainFrame->CleanupDirectDraw();
		return -1;
	}

	TRACE( "InitDDSurfacesObjects\n" );
	if (!pMainFrame->InitDDSurfacesObjects()) {
		return -1;
	}
	TRACE( "Done Initiating Objects\n" );

	return 0; // thread completed sucessfully
}

BOOL
CMainFrame::Create()
{

	CString sTitle("Homeland");
	CString sClassName;
	CBrush BackgroundBrush( (COLORREF) 0x00000000 );

	HICON hicon = AfxGetApp()->LoadIcon( AFX_IDI_STD_MDIFRAME );

	sClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
		AfxGetApp()->LoadCursor( IDC_CURSOR ),
		BackgroundBrush ,
		hicon );

	//CPoint tl( rectDefault.TopLeft() );
	CRect rcScreen;
	if (screen_mode == EXCLUSIVE) {
		rcScreen = CRect(0, 0, 640, 480);
	} else {
		rcScreen = CRect(0, 0, 900, 480);// 640 mojo
	}

	// As in 1.03z: only one copy of the game may run (both would fight over
	// exclusive DirectDraw and the shared tmp directory).
	if (::FindWindow( NULL, sTitle ) != NULL) {
		::MessageBoxEx( NULL, "An instance of a program called \"Homeland\" is already running.",
			"Error starting Homeland", 0, 0 );
		return FALSE;
	}

	m_bCreated = CFrameWnd::Create(sClassName, sTitle, 
		WS_VISIBLE | WS_POPUP | WS_SYSMENU,
		rcScreen, NULL, NULL,
		WS_EX_TOPMOST
		);

	if (!m_bCreated) return FALSE;

	// its created... lets do first time stuff

	return m_bCreated = 2;
}

void CMainFrame::Start() {
	//return;

	// Initialize MIDI
	if (!InitMIDI( 0 )) {
		m_bmidi = FALSE;
		midi_on = 0;
	}

	// start a thread for image creation
	m_iGameStage = LOADING_GAME;
	SoftDrawSetView( 640, 480 );
	//SECURITY_ATTRIBUTES sa;
	CWinThread *pThread = AfxBeginThread( MyThreadProc, this, 
		THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED );
	pThread->m_bAutoDelete = FALSE;
	pThread->m_pMainWnd = this;
	pThread->SetThreadPriority( THREAD_PRIORITY_BELOW_NORMAL );
	//pThread->ResumeThread();

	// initialize counters for player images
	InitializePlayers();

	if (m_iBuildEver) {
//#ifdef _DEBUG
		// continue loading with faster thread
		pThread->ResumeThread();
		pThread->SetThreadPriority( THREAD_PRIORITY_HIGHEST );
 
		// now catch up the thread
		DWORD dwExitCode = STILL_ACTIVE;
		while (dwExitCode == STILL_ACTIVE) {
			::GetExitCodeThread( pThread->m_hThread, &dwExitCode);
		}

		if (dwExitCode != 0) {
			delete pThread;
			DestroyWindow();
			PostQuitMessage( 3 );
			return;
		}
		delete pThread;

		ShowCursor( TRUE );
		CNewWorld dlg;
		m_bNoLoadPlayers = TRUE;
		dlg.m_bNoLoadPlayers = m_bNoLoadPlayers;
		dlg.m_Path = base_dir;
		m_pDialog = &dlg;
		dlg.DoModal();
		m_pDialog = NULL;
		m_bNoLoadPlayers = dlg.m_bNoLoadPlayers;
		m_bLoadOverride = !m_bNoLoadPlayers;
		m_bNewGame = 1;
		m_iStr = 60;
		m_iDex = 50;
		m_iInt = 50;
//#endif
	} else {
		// should do some kind of intro screen

		if (screen_mode != WINDOWS && m_iBitsPerPixel == 8) {
			// Erase the background
			EraseBackground();

			// try a fadein
			Image HomelandGames, and, RedDragon, present, Homeland;

			// do not remap palette
			HomelandGames.SetRemap( 0 );
			HomelandGames.m_iNoColorKey = 1; 
			RedDragon.SetRemap( 0 );
			RedDragon.m_iNoColorKey = 1; 
			present.SetRemap( 0 );
			present.m_iNoColorKey = 1; 
			Homeland.SetRemap( 0 );
			Homeland.m_iNoColorKey = 1; 

			HomelandGames.Set( 640, 480, 0, 0, IDB_LOGO_DLORE, 1, 1 );
			RedDragon.Set( 640, 480, 0, 0, IDB_LOGO_RED_DRAGON, 1, 1 );
			present.Set( 640, 480, 0, 0, IDB_LOGO_PRESENT, 1, 1 );
			Homeland.Set( 640, 480, 0, 0, IDB_LOGO_HOMELAND, 1, 1 );

			HomelandGames.DirectDrawInit();
			RedDragon.DirectDrawInit();
			present.DirectDrawInit();
			Homeland.DirectDrawInit();


			//CDSound SoundLostChild( IDW_LOST_CHILD );
			//SoundLostChild.Play();

			BOOL bOK = 1;
			bOK = FadeIn( &HomelandGames, 1000, 0, 0 );
			if (bOK) bOK = Sleep( 1000 );
			if (bOK) bOK = FadeOut( &HomelandGames, 500 );

			/*
			if (bOK) bOK = FadeIn( &RedDragon, 1000, 0, 0 );
			if (bOK) bOK = Sleep( 1000 );
			if (bOK) bOK = FadeOut( &RedDragon, 500 );
			*/

			if (bOK) bOK = FadeIn( &present, 1000, 0, 0 );
			if (bOK) bOK = Sleep( 500 );
			if (bOK) bOK = FadeOut( &present, 500 );

			if (bOK) bOK = FadeIn( &Homeland, 3000, 0, 0 );
			if (bOK) bOK = Sleep( 3000 );

			EraseBackground();

			PALETTEENTRY pePalette[256];
			m_pDIB->GetPaletteEntries(pePalette);
			LPDIRECTDRAWPALETTE pDDPalette;
			m_pDDSPrimary->GetPalette( &pDDPalette );
			if (pDDPalette != NULL) 
				pDDPalette->SetEntries( 0, 0, 256, pePalette );
		}

		ShowCursor( TRUE );
		m_iFullScreenSetup = 1;
		if (!OnOptions()) {
			pThread->SuspendThread();
			delete pThread;
			if (m_pSetupWnd != NULL) delete m_pSetupWnd, m_pSetupWnd = NULL;
			DestroyWindow();
			PostQuitMessage( 2 );
			return;
		}

		TRACE( "Make Lists\n" );
		if (m_iBuildEver) MakeLists();
		//MakeLists();

		TRACE( "InitDirectDrawObjects\n" );
		if (!InitDirectDrawObjects()) {
			MessageBox("Could not Initiate DirectDraw Objects!", "DirectDraw Error");
			CleanupDirectDraw();
			return;
		}

		TRACE( "InitDDSurfacesObjects\n" );
		if (!InitDDSurfacesObjects()) {
			return;
		}
		TRACE( "Done Initiating Objects\n" );

		/*
		// continue loading with faster thread
		pThread->ResumeThread();
		pThread->SetThreadPriority( THREAD_PRIORITY_HIGHEST );
 
		// now catch up the thread
		DWORD dwExitCode = STILL_ACTIVE;
		while (dwExitCode == STILL_ACTIVE) {
			::GetExitCodeThread( pThread->m_hThread, &dwExitCode);
		}
		if (dwExitCode != 0) {
			delete pThread;
			DestroyWindow();
			PostQuitMessage( 3 );
			if (m_pSetupWnd != NULL) delete m_pSetupWnd, m_pSetupWnd = NULL;
			return;
		}
		*/
		delete pThread;
		if (m_pSetupWnd != NULL) delete m_pSetupWnd, m_pSetupWnd = NULL;

		m_iGameStage = GAMEPLAY;
		SoftDrawSetView( g_iScreenW, g_iScreenH );

	}
	
	TRACE(" done with thread ");
	GetMouse()->m_pTmp2Image->m_pSurf[0].m_pDDSurface = m_pDDSOffScreen;
	if (screen_mode == EXCLUSIVE) {
		GetMouse()->m_xLimit = g_iScreenW - 8;
		GetMouse()->m_yLimit = g_iScreenH - 8;
	} else {
		GetMouse()->m_xLimit = 1152 - 8;//640 mojo
		GetMouse()->m_yLimit = 864 - 8;//480 1152, 864 );
	}

	// set this to zero so that next time thru (in MainFrameUpdate) it doesn't re-initialize Objects
	m_iInitObjects = 0;
	m_iFullScreenSetup = 0;

	map_master->UpdateOHList( m_ptMap );
	TRACE(" done with map ");
	CRect rScreen( 0, 0, g_iScreenW, g_iScreenH );
	HRESULT hresult;
	hresult = m_pDDSOffScreen->BltFast( 0, 0, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, 
		rScreen, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY );
	hresult = //m_pDDSPrimary->BltFast( 0, 0, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, 
		//rScreen, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY );mojo
            m_pDDSPrimary->Blt(
				&rScreen,              // dest rect
				m_pDDSOffScreen,     // src surface
				NULL,                   // src rect (all of it)
				DDBLT_WAIT,
				NULL);

#ifdef FLIP_DEBUG
	if (AfxMessageBox("Try to debug?", MB_YESNO | MB_DEFBUTTON2 ) == IDYES) {
		//iDebugMode = 1;
		iDebugFileOpen = 1;
	} else iDebugFileOpen = 0;
#endif

	// Set the timer
	m_uiTimerID = FrameClockStart( m_hWnd, IDT_FLIP );  // remaster: was SetTimer, 50 ms (FrameClock.h)
	if (m_uiTimerID == 0) {
		DestroyWindow();
		PostQuitMessage( 3 );
	} else {
		m_iGameStage = GAMEPLAY;
		SoftDrawSetView( g_iScreenW, g_iScreenH );
	}

}

void CMainFrame::OnGetMinMaxInfo(MINMAXINFO FAR* lpMMI) 
{
	if (screen_mode == EXCLUSIVE) {
		lpMMI->ptMinTrackSize.x = 640;
		lpMMI->ptMinTrackSize.y = 480;
		lpMMI->ptMaxTrackSize.x = 640;
		lpMMI->ptMaxTrackSize.y = 480;
	} else {
		lpMMI->ptMinTrackSize.x = 900;//640 mojo
		lpMMI->ptMinTrackSize.y = 480;
		lpMMI->ptMaxTrackSize.x = 900;//640 mojo
		lpMMI->ptMaxTrackSize.y = 480;
	}
	
	CFrameWnd::OnGetMinMaxInfo(lpMMI);
}

BOOL CMainFrame::PreTranslateMessage(MSG* pMsg) 
{

	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL && pMouse->m_bActive) {
		pMouse->OnMouseInput();
	}

	// remaster: 1-9 choose a talk answer (CTalkWnd::OnKeyDown), wherever the focus is
	if (pMsg->message == WM_KEYDOWN && m_bTalking && m_pTalkWnd != NULL
		&& pMsg->hwnd != m_pTalkWnd->GetSafeHwnd()
		&& ((pMsg->wParam >= '1' && pMsg->wParam <= '9')
			|| (pMsg->wParam >= VK_NUMPAD1 && pMsg->wParam <= VK_NUMPAD9))) {
		m_pTalkWnd->PostMessage( WM_KEYDOWN, pMsg->wParam, pMsg->lParam );
		return TRUE;
	}

	// remaster: the mouse wheel scrolls talk, trade and other lists (DDScrollBar.cpp)
	if (pMsg->message == WM_MOUSEWHEEL) {
		static int s_iDelta = 0;  // high-resolution wheels send less than a notch
		s_iDelta += GET_WHEEL_DELTA_WPARAM( pMsg->wParam );
		int iNotches = s_iDelta / WHEEL_DELTA;
		s_iDelta -= iNotches * WHEEL_DELTA;
		CPoint pt( GET_X_LPARAM( pMsg->lParam ), GET_Y_LPARAM( pMsg->lParam ) );  // screen
		if (iNotches != 0 && m_pInventory != NULL && m_pInventory->m_iMode == CInventory::SPELLS
			&& m_pInventory->GetSafeHwnd() != NULL) {  // the spell panel: its pages
			CRect rc;
			m_pInventory->GetWindowRect( rc );
			if (rc.PtInRect( pt )) {
				m_pInventory->PageSpells( iNotches > 0 ? -1 : 1 );
				return TRUE;
			}
		}
		if (iNotches != 0) CDDScrollBar::Wheel( pt, iNotches );
		return TRUE;
	}

	if (pMsg->message == uMessageAutoPlay) {
		// return 1 to cancel AutoPlay
		// return 0 to allow AutoPlay
		return 1L;
	}
	
	if (pMsg->message == WM_SYNCACQUIRE) {
		TRACE("CMainFrame::PreTranslateMessage -> SyncAcQuire\n");
		GetMouse()->SyncAcquire();
		//return 1;
	}

	if (pMsg->message == WM_ACTIVATEAPP) {
		return CFrameWnd::PreTranslateMessage(pMsg);
	}
	// CG: The following block was added by the ToolTips component.
	{
		// Let the ToolTip process this message.
		//m_tooltip.RelayEvent(pMsg);

		if (m_bDialog && m_pDialogWnd!=NULL) {
			if (pMsg->hwnd != m_pDialogWnd->GetSafeHwnd()) {
				CWnd *pWnd = FromHandle( pMsg->hwnd );
				if (!m_pDialogWnd->IsChild( pWnd )) {
					return 1;
				} else {
					return CFrameWnd::PreTranslateMessage(pMsg);
				}
			}
		} else {

			/*
			// bring up Options on ESCAPE
			CWnd *pWnd = FromHandle( pMsg->hwnd );
			if (pMsg->hwnd == GetSafeHwnd() || IsChild( pWnd )) {
				if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_ESCAPE) {
					// only allow save if not talking, trading, or fighting
					PeekMessage(pMsg, pMsg->hwnd, WM_KEYDOWN, WM_KEYDOWN, PM_REMOVE); // get rid of it
					if (m_bTalking || m_bTrading || m_bFighting || m_bStatusing || m_bOpenContainer )
						return TRUE;
					else m_iFullScreenSetup = 0;
					if (!OnOptions()) {
						DestroyWindow();
						PostQuitMessage( 0 );
					}
					return TRUE;
				}
			}
			*/
		}

		return CFrameWnd::PreTranslateMessage(pMsg);
	}
}


BOOL CMainFrame::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	//SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
	// All children get sword cursor
	if (this == pWnd->GetTopLevelFrame() && pWnd != this) {
		SetCursor( AfxGetApp()->LoadCursor( m_nCursor ) );
		return TRUE; 
	}
	// if in combat mode, might not have cursor
	if (combat_mode) return TRUE;

	// if targeting, might not have the cursor
	if (m_iTargetMode) return TRUE;
	
	return TRUE;

	return CFrameWnd::OnSetCursor(pWnd, nHitTest, message);
}

void CMainFrame::OnWindowPosChanging(WINDOWPOS FAR* lpwndpos) 
{
	//if (screen_mode == EXCLUSIVE) lpwndpos->flags |= SWP_NOMOVE;
	CFrameWnd::OnWindowPosChanging(lpwndpos);
	
	// TODO: Add your message handler code here
	
}

int CMainFrame::IsPlaying() {
	return  m_bActive && !m_bTalking && !m_bTrading && !m_bStatusing
		 && !m_bOpenContainer && !m_bEquiping && !m_bSkillsing && m_pTempInventory==NULL; 
}

void CMainFrame::OnPaint() 
{
	if (m_iFatalError || m_bErase==2) {
		ValidateRect( NULL );
		return; 
	}

	//CPaintDC dc(this); // device context for painting
	
	/*
	CBrush Brush( 0x00000000 );
	CBrush *pSaveBrush = dc.SelectObject( &Brush );
	*/
	// get update Rect
	CRect rcUpdate;
	BOOL bUpdate = GetUpdateRect( rcUpdate );
	ClientToScreen( rcUpdate );
	CPoint pTopLeft = rcUpdate.TopLeft();

	//CRect rcPlayer1;
	//m_Player1.GetUpdateRect( rcPlayer1 );

	// copy background to screen
	HRESULT hresult;
	if (bUpdate && m_pBackgroundImage != NULL && m_pDDSPrimary != NULL && !m_bErase && m_bActive
		&& !m_bTalking) {
		CRect rScreen( 0, 0, g_iScreenW, g_iScreenH );
		if ((hresult=//m_pDDSPrimary->BltFast( pTopLeft.x, pTopLeft.y, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, 
			//rcUpdate, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY )) mojo
            m_pDDSPrimary->Blt(
				&rScreen,              // dest rect
				m_pDDSOffScreen,     // src surface
				NULL,                   // src rect (all of it)
				DDBLT_WAIT,
				NULL))!= DD_OK) {
			m_pDDSPrimary->Restore();
			m_pBackgroundImage->m_pSurf[0].m_pDDSurface->Restore();
			//m_pDDSPrimary->BltFast( pTopLeft.x, pTopLeft.y, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, 
			//	rcUpdate, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY );mojo
                        m_pDDSPrimary->Blt(
				&rScreen,              // dest rect
				m_pDDSOffScreen,     // src surface
				NULL,                   // src rect (all of it)
				DDBLT_WAIT,
				NULL);

		}
		JustRedrew( rcUpdate );
		SetMouseSelection( m_mouse ); // update mouse position to take care of highlighting
		if (!m_bMajorSave && !m_bMajorLoad) {
			DrawPlayscreen( UPDATE );
			DrawThumbnail( UPDATE );
		}
	} /*else if (m_bActive && m_pDDSPrimary != NULL && m_iGameStage == LOADING_GAME) {
		Image::m_Common.Set( 640, 480, 0, 0, IDB_BACKGROUND_TITLE2, 1, 1 );
		Image::m_pCommonSurf = Image::m_Common.m_pSurf[0].m_pDDSurface;
		Image::m_Common.DirectDrawInit();
		Image::m_Common.putNoClip( m_pDDSPrimary, CPoint3D(0,0,0), CRect(0,0,640,480), 0, 1);
	}*/

	ValidateRect( NULL );

	//if (!m_bErase && !build_mode && m_bActive) {
	if (!m_bErase && m_bActive) {
		//ShowPlayerControls( );
		// go thru 'em
		CWnd *pWnd = GetWindow( GW_CHILD );
		while (pWnd != NULL) {
			CRect rcOverlap, rcWindow;
			pWnd->GetWindowRect( rcWindow );
			if (rcOverlap.IntersectRect( rcUpdate, rcWindow )) {
				pWnd->RedrawWindow();
			}
			pWnd->RedrawWindow();
			pWnd = pWnd->GetNextWindow();
		}

	} 
	if (build_mode && m_pDialog != NULL && m_bActive) {
		((CMainFrmDialog *) m_pDialog)->Update( 1 );
	}

	/*
	if (!m_bActive) {
		// redraw the descendant window
		CWnd *pWnd = GetActiveWindow();
		if (pWnd != NULL) pWnd->RedrawWindow( NULL, NULL, 
			RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE | RDW_FRAME );
	}
	*/

	ValidateRect( NULL );
	//SetRedraw( FALSE );
	// Do not call CFrameWnd::OnPaint() for painting messages
}

BOOL CMainFrame::OnEraseBkgnd(CDC* pDC) 
{
	/*
	if (m_bActive && m_pDDSPrimary != NULL && m_iGameStage == LOADING_GAME) {
		Image::m_Common.Set( 640, 480, 0, 0, IDB_BACKGROUND_TITLE2, 1, 1 );
		Image::m_Common.DirectDrawInit();
		Image::m_Common.putNoClip( m_pDDSPrimary, CPoint3D(0,0,0), CRect(0,0,640,480), 0, 1);
	}	ValidateRect( NULL );
	*/
	return 1;
	if (m_bErase) return 1; // quitting


	CRect rcUpdate;
	BOOL bUpdate = GetUpdateRect( rcUpdate );
	ClientToScreen( rcUpdate );
	CPoint pTopLeft = rcUpdate.TopLeft();

	if (!bUpdate) return 1;
	
	// copy background to screen
	if (bUpdate && m_pBackgroundImage != NULL && m_pDDSPrimary != NULL && !m_bErase && m_bActive) {
		CRect rScreen( 0, 0, 640, 480 );
		if (rcUpdate.Width() > 600) rcUpdate = rScreen;
		if (m_pDDSPrimary->BltFast( pTopLeft.x, pTopLeft.y, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, 
          rcUpdate, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY ) != DD_OK) {
/*                m_pDDSPrimary->Blt(
				&rScreen,              // dest rect
				m_pDDSOffScreen,     // src surface
				NULL,                   // src rect (all of it)
				DDBLT_WAIT,
				NULL)!= DD_OK) {*/
			m_pDDSPrimary->Restore();
			m_pBackgroundImage->m_pSurf[0].m_pDDSurface->Restore();
			m_pDDSPrimary->BltFast( pTopLeft.x, pTopLeft.y, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, 
				rcUpdate, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY );
                /*m_pDDSPrimary->Blt(
				&rScreen,              // dest rect
				m_pDDSOffScreen,     // src surface
				NULL,                   // src rect (all of it)
				DDBLT_WAIT,
				NULL);*/

		}
		DrawPlayscreen( UPDATE );
		DrawThumbnail( UPDATE );
	} /*else if (m_bActive && m_pDDSPrimary != NULL && m_iGameStage == LOADING_GAME) {
		Image::m_Common.Set( 640, 480, 0, 0, IDB_BACKGROUND_TITLE2, 1, 1 );
		Image::m_Common.DirectDrawInit();
		Image::m_Common.putNoClip( m_pDDSPrimary, CPoint3D(0,0,0), CRect(0,0,640,480), 0, 1);
	}*/

	ValidateRect( NULL );

	if (!m_bErase && m_bActive) {
		//ShowPlayerControls( );
		// go thru 'em
		CWnd *pWnd = GetWindow( GW_CHILD );
		while (pWnd != NULL) {
			CRect rcOverlap, rcWindow;
			pWnd->GetWindowRect( rcWindow );
			if (rcOverlap.IntersectRect( rcUpdate, rcWindow )) {
				pWnd->RedrawWindow();
			}
			pWnd->RedrawWindow();
			pWnd = pWnd->GetNextWindow();
		}

	} 
	if (build_mode && m_pDialog != NULL) {
		m_pDialog->RedrawWindow( NULL, NULL, RDW_NOERASE );
	}

	if (!m_bActive) {
		// redraw the descendant window
		CWnd *pWnd = GetActiveWindow();
		if (pWnd != NULL) pWnd->RedrawWindow( NULL, NULL, 
			RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE | RDW_FRAME );
		ValidateRect( NULL );
	}

	ValidateRect( NULL );
	return 1;
	//return CFrameWnd::OnEraseBkgnd(pDC);
}

void CMainFrame::OnPaletteIsChanging(CWnd* pRealizeWnd) 
{
	CFrameWnd::OnPaletteIsChanging(pRealizeWnd);
	
	//if (pFocusWnd == this) return;  // avoid infinite loop

	// reset the palette... ignore any errors
	//if (m_pDDPalette != NULL) m_pDDSPrimary->SetPalette(m_pDDPalette);

}

void CMainFrame::OnPaletteChanged(CWnd* pFocusWnd) 
{
	//CFrameWnd::OnPaletteChanged(pFocusWnd);
	
	if (pFocusWnd == this) return;  // avoid infinite loop

	// reset the palette... ignore any errors
	if (m_pDDPalette != NULL) m_pDDSPrimary->SetPalette(m_pDDPalette);

}

void CMainFrame::ResetPalette() {
	if (m_pDDPalette == NULL || m_pDDSPrimary == NULL) return;

	m_pDDPalette->SetEntries( 0, 0, 256, m_pePalette );
	m_pDDSPrimary->SetPalette(m_pDDPalette);

	/*
	PALETTEENTRY pePalette[256];
	m_pDIB->GetPaletteEntries(pePalette);
	LPDIRECTDRAWPALETTE pDDPalette;
	m_pDDSPrimary->GetPalette( &pDDPalette );
	pDDPalette->SetEntries( 0, 0, 256, pePalette );
	//m_pDDSPrimary->SetPalette(m_pDDPalette);
	*/

}


void CMainFrame::OnSysCommand(UINT nID, LPARAM lParam) 
{
	UINT nModID = nID & 0xFFF0;
    switch (nModID) {
    //  Eat the screen-saver notification.
    case SC_SCREENSAVE:
		nModID = nModID;
    case SC_KEYMENU:
    case SC_MOUSEMENU:
    case SC_MONITORPOWER:		
		return;
        break;
    default:
        break;
    }

	CFrameWnd::OnSysCommand(nID, lParam);
}

LRESULT CMainFrame::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL && pMouse->m_bActive) {
		pMouse->OnMouseInput();
	}
	
	if (message == WM_SYSCOMMAND) {
		UINT nModID = wParam & 0xFFF0;
		if (nModID == SC_SCREENSAVE || nModID == SC_MONITORPOWER ||
			nModID == SC_KEYMENU || nModID == SC_MOUSEMENU) {
			return 0;
		}
	} else if(message == uMessageAutoPlay) {
		// return 1 to cancel AutoPlay
		// return 0 to allow AutoPlay
		return 1L;
	}

	return CFrameWnd::DefWindowProc(message, wParam, lParam);
}

#define XRES 640
#define YRES 480


void CMainFrame::UpdateFrame()
{
  RECT rcBackTarget={0,0,XRES,YRES};
  HRESULT hresult;
  CRect rcWindow( 0, 0, 640, 480);
  // This you should do outside 
  //GetWindowRect(&rcWindow);

  /*
  rcWindow.top    += m_iTopAdd;
  rcWindow.left   += m_iLeftAdd;
  rcWindow.bottom += m_iTopAdd;
  rcWindow.right  += m_iLeftAdd;
  */

    
	if (m_lpasMovie)
	{
		// Now draw the new Video-Frame to the Backbuffer
		if (m_bBlow)
		{
			m_lpasMovie->StretchBlitTo(&rcBackTarget,m_pDDSOffScreen);
		}
		else
		{
			m_lpasMovie->BlitTo(0,0,m_pDDSOffScreen);
		}

		if (screen_mode == EXCLUSIVE) {
		while(1) 
		{ 
			hresult = m_pDDSPrimaryFlip->Flip(NULL, 0); 
#ifdef FLIP_DEBUG
			if(hresult == DD_OK) 
			{ 
				TRACE("Flip OK\n");
				break; 
			} 
#endif
			if (hresult == DDERR_SURFACELOST) 
			{ 
				hresult = m_pDDSPrimary->Restore(); 
				if(hresult != DD_OK) 
				{ 
#ifdef FLIP_DEBUG
					TRACE("Surface lost and can't be restored\n");
#endif
					break; 
				} 
#ifdef FLIP_DEBUG
				TRACE("Surface lost, but restored successfully\n");
#endif
			} 
			if (hresult != DDERR_WASSTILLDRAWING) 
			{ 
#ifdef FLIP_DEBUG
				TRACE("Not WasStillDrawing\n");
#endif
				break; 
#ifdef FLIP_DEBUG
			} else {
				TRACE("Flip Was Still Drawing\n");
#endif
			}
		} 

		} else {
			hresult = m_pDDSPrimary->Blt(
				&rcWindow,              // dest rect
				m_pDDSOffScreen,     // src surface
				NULL,                   // src rect (all of it)
				DDBLT_WAIT,
				NULL);
			}

		if (hresult!=DD_OK) {
#ifdef _DEBUG
			afxDump << DDErrCodeToString(hresult,__FILE__,__LINE__);
#endif
		}
	}
}




BOOL CMainFrame::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	return CFrameWnd::OnCommand(wParam, lParam);
}

UINT MyMovieThreadProc( LPVOID pParam ) {
	CMainFrame *pMainFrame = (CMainFrame *) pParam;

	if (pMainFrame == NULL ||
			!pMainFrame->IsKindOf(RUNTIME_CLASS(CMainFrame)))
	return -1; // illegal parameter

	// Construct lists of items - must be after DirectDraw 'cause I use pointers to
	// the images in the lists
	//pMainFrame->m_iGameStage = pMainFrame->INTRO_AVI;
	pMainFrame->m_iGameStage = pMainFrame->INTRO_AVI;
	pMainFrame->PlayMovie( pMainFrame->m_szMovie, pMainFrame->m_iMovieSound, pMainFrame->m_iMovieIgnore );
	pMainFrame->m_iGameStage = pMainFrame->GAMEPLAY;
	SoftDrawSetView( g_iScreenW, g_iScreenH );
	//pMainFrame->m_iGameStage = pMainFrame->INTRO_SETUP;
	if (pMainFrame->m_pSetupWnd)
		pMainFrame->m_pSetupWnd->PostMessage(WM_COMMAND, IDC_THRU_INTRO, 0);

    return 0; // thread completed sucessfully
}

int CMainFrame::PlayMovieThread( CString szFile, int iSound, int iIgnoreMissing ) {
	m_iMovieSound = iSound;
	m_szMovie = szFile;
	m_iMovieIgnore = iIgnoreMissing;

	CWinThread *pStartThread = AfxBeginThread( MyMovieThreadProc, this, THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED );
	if (pStartThread == NULL) return 0;

	pStartThread->m_bAutoDelete = TRUE;
	pStartThread->m_pMainWnd = this;
	//pStartThread->SetThreadPriority( THREAD_PRIORITY_HIGHEST );
	pStartThread->ResumeThread();

	return 1;
}

static int movie_found;
int MovieFound() { return movie_found; }
static CString szMovieLoc;
CString GetMovieLoc() { return szMovieLoc; }

int CMainFrame::PlayMovie( CString szFile, int iSound, int iIgnoreMissing ) {
	int iDone = 0;
	movie_found = 1;
	while (!iDone) {
		iDone = 1;
		CString szAvi = base_dir + CString("\\") + szFile;
		CFileFind FindFile;
		CString sSrcDir;
		int iFoundFile = FindFile.FindFile( LPCTSTR( szAvi ), 0 );
		if (!iFoundFile && !iIgnoreMissing) {
			// lets try to find the installation CD
			sSrcDir = GetSettingString( "SrcDir" );
			CString szPath( sSrcDir );
			CString szDir = CString("\\");
			if (szPath.GetLength() > 0 && szPath[ szPath.GetLength()-1 ] == '\\') szDir = CString("");
			szAvi = szPath + szDir + szFile;
			iFoundFile = FindFile.FindFile( LPCTSTR( szAvi ), 0 );
		}
		szMovieLoc = sSrcDir;
		if (iFoundFile) {
			if (m_lpasMovie != NULL) return 0;

			if (iSound && m_pDirectSound != NULL) {
				m_lpasMovie = new CAviSurfaceWithSound( LPCTSTR( szAvi ), 
					m_pDirectDraw, 
					m_pDirectSound,
					0);
			} else {
				m_lpasMovie = new CAviSurface( LPCTSTR( szAvi ), 
					m_pDirectDraw, 
					0);
			}
			m_lpasMovie->Start();

			while (m_lpasMovie && m_lpasMovie->IsRunning() != NULL) {}

			if (m_lpasMovie) delete m_lpasMovie, m_lpasMovie = NULL;
		} else if (!iIgnoreMissing) {
			movie_found = 0;
			/*
			CString szMsg;
			szMsg.Format( "Please enter the Homeland CD in %s", sSrcDir );
			if ( DDMessageBox( szMsg, MB_YESNO ) != IDCANCEL)
				iDone = 0;
			else return 0;
			*/
		}
	}

	return 1;
}


UINT MyStartThreadProc( LPVOID pParam ) {
	CMainFrame *pMainFrame = (CMainFrame *) pParam;

	if (pMainFrame == NULL ||
			!pMainFrame->IsKindOf(RUNTIME_CLASS(CMainFrame)))
	return -1; // illegal parameter

	// Construct lists of items - must be after DirectDraw 'cause I use pointers to
	// the images in the lists
	pMainFrame->m_iGameStage = pMainFrame->INTRO_AVI;
	pMainFrame->PlayMovie( "Intro.avi", 1, 1 );
	pMainFrame->m_iGameStage = pMainFrame->INTRO_SETUP;
    pMainFrame->PostMessage(WM_COMMAND, IDC_THRU_INTRO, 0);

    return 0; // thread completed sucessfully
}

void CMainFrame::OnStartMainFrame()
{
	int i = 0;

	CString szAvi = base_dir + CString("\\Intro.avi");
	CFileFind FindFile;
	int iFoundFile = FindFile.FindFile( LPCTSTR( szAvi ), 0 );
	if (iFoundFile && 0) 
		SetScreenColor( 32 ); // try setting screen to 32 bit

	CWinThread *pStartThread = AfxBeginThread( MyStartThreadProc, this, THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED );
	pStartThread->m_bAutoDelete = TRUE;
	pStartThread->m_pMainWnd = this;
	//pStartThread->SetThreadPriority( THREAD_PRIORITY_HIGHEST );
	pStartThread->ResumeThread();
 

}

void CMainFrame::OnThruIntro() {
	//if (m_pStartThread != NULL) delete m_pStartThread, m_pStartThread = NULL;

	// reset back to 16 bit
	CString szAvi = base_dir + CString("\\Intro.avi");
	CFileFind FindFile;
	int iFoundFile = FindFile.FindFile( LPCTSTR( szAvi ), 0 );
	if (iFoundFile && 0) 
		SetScreenColor( 16 );

	Start();
}
