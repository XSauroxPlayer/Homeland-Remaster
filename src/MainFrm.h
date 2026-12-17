// MainFrm.h : interface of the CMainFrame class
//
/////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------
// Inclusions
//-----------------------------------------------------------------
#include <MMSystem.h>
#define DIRECTDRAW_VERSION 0x0300
#include <DDraw.h>
#include <DSound.h>
#include "MIDIStrm.h"
#include "ListDragBox.h"
#include "DDProgress.h"
#include "PalAnim.h"
#include "Point3D.h"
#include "Screen.h"
//#define MIDAS

#ifdef MIDAS
#include "midasdll.h"
#endif

#define MAX_PCS 4
//-----------------------------------------------------------------
// Forward Declarations
//-----------------------------------------------------------------
class CDIBitmap;
class MapMaster;
class Land;
class Player;
class ObjectHolder;
class Object;
class Land;
class LandInfo;
class CBuildOptions;
class CNewWorld;
class Group;
class CDirectDrawButton;
class CMainFrmDialog;
class Spell;
class UnusedNumbers;
class Image;
class Stairs;
class CDDString;
class Wall;
class CTradeWnd;
class CTalkWnd;
class CControlPanel;
class CTimeOfDay;
class CInventory;
class CDDEdit;
class CDDString;
class CDDRectTracker;
class CDSound;
class CStatusWnd;
class CEquipWnd;
class CCombatButtons;
class CGroupControls;
class CAviSurface;
class MonsterGenerator;
class HotKey;
class FiredMissile;
class CSetupWnd;

//-----------------------------------------------------------------
// Defines
//-----------------------------------------------------------------
// this is for screen modes
#define EXCLUSIVE 0
#define WINDOWS 1

enum WhichList { IN_USE, ITEMS, SPELLS_KNOWN, SPELLS_CAST, MORE };

struct saved_struct {
	int saved;
	CString description;
};


class CMainFrame : public CFrameWnd
{
public:
	BOOL VerifyDDSurfaces();
	BOOL VerifyDSBuffers();
	CMainFrame();
	BOOL Create(); 
	void Start();
    void RemovePlayer (Player *pPlayer);
	int	m_iMaxPlayerNum;
	int m_iNumeric; // use of numeric keypad
protected: 
	DECLARE_DYNCREATE(CMainFrame)
	UINT m_uiUpdateTimerID, m_uiLBDownTimerID;
	UINT m_time, m_iDelTime, m_iDelTimeBase;
	int m_PauseTime, m_iDoubleTime;

  // Protected Methods
public:
	void SetDelTime(int iDT = 0 );

	UINT                m_uiTimerID;
	CTimeOfDay			*m_pTimeOfDay;
	CDDRectTracker		*m_pRectTracker;
	BOOL				m_bErase;
	UINT				midi_on;
	BOOL                InitDirectSound();
	void                CleanupDirectSound();
	BOOL                InitDSBuffers();
	BOOL                InitMIDI( const int &iWhich );
	int					m_iWhichMidiSong;
	unsigned long int	m_iSongCheckTime;
	void                CleanupMIDI();
	void				StartStopMIDI(const int &iPlay);
	void				StopAllSounds();
	BOOL				m_bmidi;
	HotKey				*m_pHotKeys;
#ifdef MIDAS
	MIDASmodule			module;
	MIDASsample			sample1, sample2;
	MIDASsamplePlayHandle playHandle1, playHandle2;
#endif

	int					new_world;
	unsigned long int	m_iRunTime;
	int					m_iSpeedUp, m_iSpeedUpFactor, m_iSlowDownFactor;

	BOOL				m_bNewGame;
	int					m_iStr, m_iInt, m_iDex;
	CString				m_szName, m_szDogName;

	int					m_iNNetUpdate;

	CPoint3D			m_ptMap;
	CPoint				m_mouse;
	MapMaster			*map_master;
	Player				*traveller;
	Player				*m_pSavePlayers[3];
	int					m_iImmobile;
	void				Mobilize( int iMobile = 1 );
	int					IsControlLocked();
	int					m_iPlayerChange;
	CPoint				m_OffsetVectors[4][6], m_BaseVectors[6];
	CPoint				m_OtherOffsetVectors[4][6], m_OtherBaseVectors[6];
	void				SetBaseVectors();
	BOOL				m_bBaseVectorsSet;
	void				SetOffsetVectors();
	CPoint				GetOffsetVector( const int &iWhich, const int &iDir );
	BOOL				IsOffset( Player *pPlayer, int &iWhichRet, int &iDir );

	int					ChangePlayerDialog();
	Group				*AllGroups, *RandomEncounters, *m_pGroupTempStorage;
	void				UnGroup(); // pull everyone out of group and put in temp storage
	void				ReGroup(); // put everyone from temp storage back in group
	void				Teleport( const CPoint &ptNew ); // move main player (and his group)
	CObList				DoObjects, m_SpellsInUse;
	int					m_iMindSense;
	int					m_iWhichList;
	int					ChangeWorld( CString pWorldName, CPoint ptPos );
	void				SaveStairs( Stairs *pStairs ) { m_pSaveStairs = pStairs; }
	Stairs				*m_pSaveStairs;

	int					last_move;
	int					sw, sh; // screen width & height
	int					sw2, sh2; // screen widht & height / 2
	int					screen_mode;
	Image				*m_pBackgroundImage;
	Image				*m_pPauseImage[2];
	CDIBitmap			*m_pPaletteDIB;
	int					combat_mode;
	void				SetCombatMode( const int &iMode );
	void				Fight( int iFight = 1 );
	void				Target( int iTarget = 1 );
	Object				*m_pUseOnTarget;
	Player				*m_pTargetUser;
	int					m_iTargetOverride;
	int					build_mode, m_iBuildEver;
	// remaster: the world editor in a game (Editor=1 in Homeland.ini, F12), open or not, and the
	// logical screen size it took over
	BOOL				m_bEditor, m_bEditorOpen;
	CSize				m_szBeforeEditor;
	int					play_mode;
	int					talk_mode;
	int					m_iNPCTalk;
	BOOL				m_bTalking;
	BOOL				m_bTrading;
	BOOL				m_bFighting;
	BOOL				m_bStatusing;
	BOOL				m_bSkillsing;
	BOOL				m_bEquiping;
	BOOL				m_bOpenContainer;
	CWnd				*m_pTalkWnd;
	CTradeWnd			*m_pTradeWnd;
	CStatusWnd			*m_pStatusWnd;
	CGroupControls		*m_pSkillsWnd;
	CEquipWnd			*m_pEquipWnd;
	CInventory			*m_pInventory, *m_pTempInventory;
	CDDEdit				*m_pInfoWnd;
	int					trade_mode;
	int					attack_mode, m_iUserSetAttack;
	int					m_iTargetMode;
	ObjectHolder		*m_pTargetHolder;
	int					ActOnTarget( Player *pPlayer, int iOverride = 0 );
	Spell				*m_pSpellToCast;
	Player				*m_pPlayerToCast;
	int					paused;
	int					lb_down, rb_down;
	int					m_iHoldFormation;
	int					m_iCtrlDown, m_iInvulnerable, m_iOverloadLights;
	int					m_iEnemiesNear;
	int					m_iTrainingLoop, m_iLoopEnd, m_iLoopWon, m_iLoopLost;
	int					m_iFatalError;

	int					m_iPlayerControlsCreated;
	CWnd				*m_pDialog;
	int					m_bCreated;

	void				ResetMode();

	void				AddLand(Land *land, CString &filename); 
	BOOL				SaveLand( CString &filename );
	Land				*GetLand( LandInfo *li );
	ObjectHolder		*Add( Object *obj, const CPoint &mouse );
	ObjectHolder		*AddBuildingPiece( Object *obj, const CPoint &p );

	void				DrawItems( const int &iX, const int &iY, 
							ObjectHolder *pFind = NULL );
	void				DrawPeg( const int &iX, const int &iY );
	void				DrawSideWall( const int &iX, const int &iY );
	Wall				*m_pPegs;
	void				DrawFrontWall( const int &iX, const int &iY );
	CObList				m_DrawnItems;
	int					m_iDrawXMin, m_iDrawXMax;
	int					m_iDrawYMin, m_iDrawYMax;
	int					m_iX, m_iY;


	UnusedNumbers		*m_pRandomPlayerNums;

	CObArray			PlayerArray, GroupArray, LoadedGroupArray;
	CObList				m_StoreList, m_EventList;
	int					m_iStruckByLightning; // storyline event
	void				Shop( const int &iStoreNum, Player *pPlayer );

	void				Load();
	int					PullFromMap( Group *pGroup );
	int					PutInMap( Group *pGroup, int &iNum );
	BOOL				m_bLoadOverride, m_bNoLoadPlayers, m_bLoadGame, m_bSaveGame;

	BOOL				m_bMajorLoad, m_bMajorSave;
	// record of which games have been saved: 0-9 the player's, 10 QuickSave, 11 AutoSave
	// (remaster: made after each change of map, see AutoSave)
	enum { SLOT_QUICK = 10, SLOT_AUTO = 11, NUM_SLOTS = 12 };
	saved_struct		saved_games[NUM_SLOTS];
	BOOL				m_bAutoSavePending;
	int					m_iSpeedMult;  // remaster: game clock multiplier, V key
	// remaster: the Recall spell (SpellsRemaster.cpp) takes the party back to where it came
	// into this map; ChangeWorld keeps that place in script variables, so saves carry it
	BOOL				m_bRecallPending;
	int					RequestRecall();
	int					GetScriptVar( const CString &szName );
	void				SetScriptVar( const CString &szName, int iValue );
	int					CanSaveHere();
	void				AutoSave();
	int					which_saved;
	void				OnFileLoadGame( const int &iWhich );
	void				OnFileSaveGame( const int &iWhich );
	CString				load_dir, temp_dir, base_dir;
	int					last_loaded;
	int					first;
	CString				open_file;
	int					CopyFiles( const CString &from, const CString &to );
	CString				GetDirectory( const int &which );
	void				SaveAll( const int & );
	void				SaveAllTo( const CString &save_dir, BOOL bSlot );
	void				LoadAll( const int & );
	int					ReadPositionFile();
	CString				m_szWorldName;
	BOOL				OnOpenDocument(LPCTSTR lpszPathName);
	BOOL				OnSaveDocument(LPCTSTR lpszPathName);
	//CObArray			KeyArray;
	CObList				m_KeyList;
	void				RemoveFromKeys( Object *pObj );
	void				AddToKeys( Object *pObj );
	int					m_iVersion;
	int					RemoveFromMap( ObjectHolder *pOH );


	void                Update( UINT &time );
	void				UpdateMembers( UINT &time );
	Land				*m_pLastLand;
	LPDDSURFACEVERSION m_pDDSScreen;
	CRect				rcScreen;
	void				DrawObject( ObjectHolder *pOH, const int &iX, const int &iY );
	enum				{ UPDATE, NOUPDATE };
	int					DrawPlayscreen( int iUpdate = CMainFrame::NOUPDATE );
	int					DrawThumbnail( int iUpdate = CMainFrame::NOUPDATE );
	int					m_iBackgroundRedrawn;
	CPoint				GetViewCoordinates( const CPoint &p );
	CPoint				ptTopLeft, m_ptThumbnailTopLeft;

	int					m_iBitsPerPixel;

	CDDString			*m_pTimeString;

	// For Parsing Message File
	CObList				m_MessageVars;
	void				ParseMessageFile();

	BOOL				RestoreDDSurfaces();
	BOOL				RestoreDDSurfacesObjects();
	BOOL				FadeIn( Image *pImage, const int &iMSec, int iX=0, int iY=0);
	BOOL				FadeOut( Image *pImage, const int &iMSec );
	HRESULT				EraseBackground();
// Protected Methods
protected:
public:
	int					CleanUpOnError();
	void				DrawProgressBar( const int &iPercent, int iColor=0, CRect rBorder=CRect( 570, 450, 630, 470 ) );
	LPDIRECTDRAWPALETTE m_pDDPalette;
	BOOL				InitDirectDrawObjects();
	BOOL				InitDirectDraw( int iInitObjects = 1);
	void				CleanupDirectDraw();
	BOOL				InitDDSurfaces( int iInitObjects = 1);
	int					m_iInitObjects;
	int					m_bFirstCombat;
	int					Sleep( DWORD );
	void				InitDirectDrawVars();
	void				CleanupDirectDrawObjects();
	BOOL				InitDDSurfacesObjects();
	void				ComposeHudBackground();
	void				RestartDirectDraw();
protected:

	int					PlayMIDASModule( CString &name );
	

public:
	// Player Controls
	BOOL	CreatePlayerControls();
	void	CreateInfoWnd();
	bool	SetScreenSize( int w, int h );	// the logical screen changes size in the game
	void	DestroyPlayerControls();
	int		UpdatePlayerControls( int iFlag=0 );
	Player	*ChangePlayer();
	int		SetPlayer( Player *pPlayer = NULL, int iForced = 0 );
	void	DrawFace( const int &iWhich, const int &iValue );
	void	HidePlayerControls();
	void	ShowPlayerControls();
	BOOL	LinkPlayerControls();

	int m_iMouseOver;

	Image	*m_pPlayers[6];
	Image	*m_pPlayerIcons;
	CPoint	m_ptIcons[4];
	CRect m_rcPlayers[4];
	CCombatButtons *m_CombatButtons[4];
	CEdit	m_Name6;
	CEdit	m_Name5;
	CEdit	m_Name4;
	CEdit	m_Name3;
	CEdit	m_Name2;
	CEdit	m_Name1;
	CBitmapButton	m_DetailsButton;
	CBitmapButton	m_CombatPref;
	CBitmapButton	m_InUseButton;
	CBitmapButton	m_SpellsInUseButton;
	CBitmapButton	m_ItemsButton;
	CBitmapButton	m_CastButton;
	CBitmapButton	m_GroupOrderButton;

	Player *m_pPlayer, *m_pWhichPlayer[6], *m_pPlayerChange;
	FiredMissile *m_pFiredMissile; // for storage of sounds
	Player *GetPlayer( const int &iPlayerNum );
	int GetPlayerNum( Player *pPlayer );
	void TalkToNearest();  // remaster: the T key
	void OpenJournal();  // remaster: the J key, Journal.cpp
	CFont				m_Font;
	CButton				m_PrevButton, m_NextButton;
	CDDProgress			m_HP1, m_Mana1;
	CDDProgress			m_HP2, m_Mana2;
	CDDProgress			m_HP3, m_Mana3;
	CDDProgress			m_HP4, m_Mana4;
	CDDProgress			m_HP5, m_Mana5;
	CDDProgress			m_HP6, m_Mana6;
    // meters are named, making looping with them akward
    //    use these instead
    CDDProgress ** m_hpBar, **  m_manaBar;
	int					m_iFace[6][3];
	Image				*m_pFaceImage[6][2];
	Image				*m_pFormationImage;
	Image				*m_pPauseBar[2];
	int					m_iWhichPlayer;
	afx_msg void OnSpells( int iWhich=0 );
	afx_msg void OnSpellsClicked() { OnSpells(); }  // message maps need a no-arg handler
	void UpdateFrame();
	int m_iLeftAdd;
	int m_iTopAdd;
	CAviSurface *m_lpasMovie;
	int PlayMovie( CString szFile, int iSound, int iIgnoreMissing );
	int PlayMovieThread( CString szFile, int iSound, int iIgnoreMissing );
	CString m_szMovie;
	int m_iMovieSound;
	int m_iMovieIgnore;

	BOOL m_bBlow;
	MonsterGenerator *m_pMonGen;

	// Player Control Message Handlers
//protected:
    afx_msg void OnPlayer1();
	afx_msg void OnPlayer2();
	afx_msg void OnPlayer3();
	afx_msg void OnPlayer4();
	afx_msg void OnPlayer5();
	afx_msg void OnPlayer6();
	afx_msg void OnNextButton();
	afx_msg void OnPrevButton();
	afx_msg void OnCast();
	afx_msg void OnItems( int iForced = 0 );
	afx_msg void OnItemsClicked() { OnItems(); }
	afx_msg void OnCombatPref();
	afx_msg void OnMore();
	afx_msg void OnGroupOrder();


  // Message Handler Methods
protected:
  void OnPlayer( int iWhich);

  // Private Data
public:
  LPDIRECTDRAW2        m_pDirectDraw;
  LPDDSURFACEVERSION m_pDDSPrimary;
  LPDIRECTDRAWSURFACE		m_pDDSPrimaryFlip;
  LPDDSURFACEVERSION m_pDDSOffScreen;
  int m_iFlip;
  CDIBitmap*          m_pDIB;
  CPoint              m_ptCurPos;
  PalAnim			  m_PalAnim[5]; // five colors which are varied... 3 for fire/ 2 for water


// Attributes
public:
	LPDDSURFACEVERSION GetPrimaryDDSurface() { return m_pDDSPrimary; }
	LPDIRECTDRAW2 GetDD() { return m_pDirectDraw; }
	void ResetPalette();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
	public:
	virtual void Serialize(CArchive& ar);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // control bar embedded members
	CStatusBar  m_wndStatusBar;
	CToolBar    m_wndToolBar;
	//CToolTipCtrl m_tooltip;


  // Private Data
private:
  BOOL                m_bActive;
public:
  LPDIRECTSOUND       m_pDirectSound;
private:
  CMIDIStream*        m_pmidiStream;

// Generated message map functions
protected:
	int OnFileNew();
	int OnFileLoadWorld();
	PALETTEENTRY m_pePalette[256];
public:
	UINT m_nCursor;
	Image **m_pCurImage;
	void SetMouseSelection(CPoint point);
	enum { SWITCH_PLAYER, SWITCH_ACTION };
	BOOL m_bDialog;
	CWnd *m_pDialogWnd;
	CControlPanel *m_pControlPanel;
	int	m_iFullScreenSetup;
	int OnOptions(int iSaveOn=1, int iOKOn=1);
	CSetupWnd *m_pSetupWnd;
	CRect m_rcFormation;
	int m_iGameStage;
	int m_bGameOver;
	enum { PRE_CREATE, INTRO_AVI, INTRO_SETUP, LOADING_GAME, GAMEPLAY };
	CWinThread *m_pStartThread;
	int SetScreenColor( const int &iBitCnt );
	int IsPlaying();
protected:
	//{{AFX_MSG(CMainFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnDestroy();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLandLabelCells1();
	afx_msg void OnUpdateLandLabelCells1(CCmdUI* pCmdUI);
	afx_msg void OnLandLabelCells2();
	afx_msg void OnUpdateLandLabelCells2(CCmdUI* pCmdUI);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBuild();
	afx_msg void OnPaused();
	afx_msg void OnTalk();
	afx_msg void OnTrade();
	afx_msg void OnStartMainFrame();
	afx_msg void OnThruIntro();
	afx_msg void OnFileSaveWorld();
	afx_msg void OnTarget();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnPlayerShowstats();
	afx_msg void OnGetMinMaxInfo(MINMAXINFO FAR* lpMMI);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnWindowPosChanging(WINDOWPOS FAR* lpwndpos);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaletteIsChanging(CWnd* pRealizeWnd);
	afx_msg void OnPaletteChanged(CWnd* pFocusWnd);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnSyncAquire();
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnActivateApp(BOOL bActive, DWORD hTask);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	friend class CWorld;
	friend class CNewWorld;
	friend class CDirectDrawButton;
	friend class Image;
	friend class CDDString;
	friend class CDDListBox;
	friend class CDDProgress;
	friend class CDSound;
};

/////////////////////////////////////////////////////////////////////////////

void inline CMainFrame::SetDelTime( int iDT ) {
	if (iDT == 0) m_iDelTime = m_iDelTimeBase;
	else m_iDelTime = iDT;
}
