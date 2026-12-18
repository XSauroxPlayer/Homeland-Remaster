// MainFrmUpdate.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include <math.h>
#include <direct.h>
#include "Homeland.h"

#include "MainFrm.h"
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
#include "StateButton.h"
#include "NewWorld.h"
#include "Magic.h"
#include "Spells.h"
#include "Missile.h"
#include "MoveLand.h"
#include "UnusedNumber.h"
#include "DDRectTracker.h"
#include "EventPropertySheet.h"
#include "Walls.h"
#include "MainFrmDialog.h"
#include "DDString.h"
#include "ControlPanel.h"
#include "TimeOfDay.h"
#include "BuildWorld.h"
#include "Globals.h"
#include "DMouse.h"
#include "Inventory.h"
#include "Spells.h"
#include "CombatButtons.h"
#include "Traps.h"
#include "MonsterGenerator.h"
#include "HotKey.h"
#include "pevent.h"
#include "SoftDraw.h"
#include "FrameClock.h"

//#define MIDAS

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//#define HARD_DEBUG
//#define FLIP_DEBUG
#ifdef FLIP_DEBUG
	extern int iDebugFileOpen;
	void debug_assert(int nLineNo, const char * pszFile, const char * pszFail, int iOK);
	#define TRACE( x) (debug_assert(__LINE__,__FILE__,x, 1))
#endif


/////////////////////////////////////////////////////////////////////////////
// CMainFrame

extern void MakeLists();
extern void DeleteLists();
extern void InitializePlayers();
static DDBLTFX ddblack;
void SetDDBlack() {
	ddblack.dwSize = sizeof(DDBLTFX);
	ddblack.dwFillColor = GetColor( 0 );
}

void BltFastError(const HRESULT &hresult) {
	if (hresult != DD_OK) {
		switch( hresult ) {
		case DDERR_EXCEPTION:
			AfxMessageBox( "Direct Draw Exception" );
			break;
		case DDERR_GENERIC:
			AfxMessageBox( "Direct Draw Generic Error" );
			break;
		case DDERR_INVALIDOBJECT:
			AfxMessageBox( "Direct Draw Invalid Object" );
			break;
		case DDERR_INVALIDPARAMS:
			AfxMessageBox( "Direct Draw Invalid Parameters" );
			break;
		case DDERR_INVALIDRECT:
			AfxMessageBox( "Direct Draw Invalid Rect" );
			break;
		case DDERR_NOBLTHW:
			AfxMessageBox( "Direct Draw No Blit Hardware" );
			break;
		case DDERR_SURFACEBUSY:
			AfxMessageBox( "Direct Draw Surface Busy" );
			break;
		case DDERR_SURFACELOST:
			AfxMessageBox( "Direct Draw Surface Lost" );
			break;
		case DDERR_UNSUPPORTED:
			AfxMessageBox( "Direct Draw Unsupported" );
			break;
		default:
			AfxMessageBox( "Direct Draw Default Error" );
			break;
		}
	}
}

void RestoreError(const HRESULT &hresult) {
	if (hresult != DD_OK) {
		switch( hresult ) {
		case DDERR_GENERIC:
			AfxMessageBox( "Direct Draw Restore - Generic Error" );
			break;
		case DDERR_IMPLICITLYCREATED:
			AfxMessageBox( "Direct Draw Restore - Implicitly Created Surface" );
			break;
		case DDERR_INCOMPATIBLEPRIMARY:
			AfxMessageBox( "Direct Draw Restore - Incompatible Primary" );
			break;
		case DDERR_INVALIDOBJECT:
			AfxMessageBox( "Direct Draw Restore - Invalid Object" );
			break;
		case DDERR_INVALIDPARAMS:
			AfxMessageBox( "Direct Draw Restore - Invalid Parameters" );
			break;
		case DDERR_NOEXCLUSIVEMODE:
			AfxMessageBox( "Direct Draw Restore - No Exclusive Mode" );
			break;
		case DDERR_OUTOFMEMORY:
			AfxMessageBox( "Direct Draw Restore - Out of Memory" );
			break;
		case DDERR_UNSUPPORTED:
			AfxMessageBox( "Direct Draw Restore - Unsupported" );
			break;
		case DDERR_WRONGMODE:
			AfxMessageBox( "Direct Draw Restore - Wrong Mode" );
			break;
		default:
			AfxMessageBox( "Direct Draw Restore Default Error" );
			break;
		}
	}
}

extern int iDebugFileOpen;

//static int lastshift;

void
CMainFrame::Update( UINT &time )
{

	if (m_bLoadGame) return;

	// Make sure the app is active
	if (!m_bActive) return;

	if (m_pSaveStairs != NULL) {
		m_bStatusing = 1; // so that the timer won't mess things up
		CString szWorldName = m_pSaveStairs->GetWorldName();
		CPoint ptPos = m_pSaveStairs->m_ptPos;
		m_pSaveStairs = NULL;
		ChangeWorld( szWorldName, ptPos );
		lb_down = 0;
		m_bStatusing = 0; // so that the timer won't mess things up
	}
	if (m_bRecallPending) {  // remaster: the Recall spell
		m_bRecallPending = FALSE;
		m_bStatusing = 1;
		CPoint ptPos( GetScriptVar( "RemasterRecallX" ) - 1, GetScriptVar( "RemasterRecallY" ) - 1 );
		ChangeWorld( CString( open_file ), ptPos );
		lb_down = 0;
		m_bStatusing = 0;
	}

	// remaster: the save after a change of map, once no window or fight is open
	// (HOMELAND_AUTOSAVETEST: once at the start, for tests)
	static bool bAutoSaveTest = GetEnvironmentVariableA( "HOMELAND_AUTOSAVETEST", NULL, 0 ) > 0;
	if (bAutoSaveTest && !m_bErase && traveller != NULL) bAutoSaveTest = false, m_bAutoSavePending = TRUE;
	// (HOMELAND_ALLSPELLS: the hero knows every spell, with skill and mana for them, for tests;
	// a number instead: one first spell of each element and that skill, to find the rest)
	extern void MakeSpellList();
	extern CObList SpellList;
	static char szAllSpells[16] = "";
	static bool bAllSpellsTest = GetEnvironmentVariableA( "HOMELAND_ALLSPELLS", szAllSpells, 16 ) > 0;
	if (bAllSpellsTest && !m_bErase && traveller != NULL) {
		bAllSpellsTest = false;
		if (SpellList.IsEmpty()) MakeSpellList();
		float fSkill = (float) atoi( szAllSpells );
		for (POSITION POS = SpellList.GetHeadPosition(); POS != NULL; ) {
			Spell *pSpell = (Spell *) SpellList.GetNext( POS );
			CString szName = pSpell->GetSpecialName();
			if (fSkill > 0 && szName != "Light" && szName != "Hesitation" && szName != "Shock" && szName != "Heal")
				continue;
			traveller->AddSpell( pSpell );
		}
		Magic *pMagic = traveller->magic;
		if (fSkill <= 0) fSkill = 70.0f;
		pMagic->m_fEarth = pMagic->m_fAir = pMagic->m_fWater = pMagic->m_fFire = fSkill;
		pMagic->m_iTotMana = pMagic->m_iRemMana = 500;
	}
	// remaster: new spells found by practice (SpellsRemaster.cpp), every three seconds
	extern void DiscoverSpells( CMainFrame *pMainFrame );
	static unsigned long s_iNextDiscovery = 0;
	if (!m_bErase && traveller != NULL && (m_time >= s_iNextDiscovery || m_time + 10000 < s_iNextDiscovery)) {
		s_iNextDiscovery = m_time + 3000;
		DiscoverSpells( this );
	}
	extern void PlaceOrphanNpcs( CMainFrame *pMainFrame );  // remaster: people never placed
	if (!m_bErase && traveller != NULL) PlaceOrphanNpcs( this );
	extern void PlaceDepthsGate( CMainFrame *pMainFrame );  // remaster: the stair down to the Depths
	if (!m_bErase && traveller != NULL) PlaceDepthsGate( this );
	extern void WorldDumpTest( CMainFrame *pMainFrame );  // HOMELAND_TELEPORT, _TALKTO, _WORLDDUMP
	if (!m_bErase && traveller != NULL) WorldDumpTest( this );
	extern void TalkTest( CMainFrame *pMainFrame );  // HOMELAND_TALKTEST
	if (!m_bErase && traveller != NULL) TalkTest( this );
	extern void SpellCastTest( CMainFrame *pMainFrame, unsigned long iTime );  // HOMELAND_CASTTEST
	if (!m_bErase && traveller != NULL) SpellCastTest( this, m_time );
	if (m_bAutoSavePending && !m_bErase && !m_bMajorSave && !m_bMajorLoad && CanSaveHere())
		AutoSave();

	if (m_bMajorSave && !m_bErase) {
		Load();
		m_bMajorSave = FALSE;
		m_nCursor = IDC_CURSOR;
		SetCombatMode( 0 );
		SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
		SetPlayer( NULL, 1);
		m_pTargetHolder = NULL;
	}

	if (m_bMajorLoad && !m_bErase) {
		OnPlayerShowstats();
		m_bMajorLoad = FALSE;
		m_nCursor = IDC_CURSOR;
		SetCombatMode( 0 );
		SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
		SetPlayer( NULL, 1);
		m_pTargetHolder = NULL;
	}

	// Erase the surfaces (first time thru)
	if (m_bErase && InitDDSurfaces( m_iInitObjects )) {
		//map_master->Reset( &m_ptMap );
		if (m_iBuildEver) {
			if (m_pDialog != NULL) delete m_pDialog;
			CMainFrmDialog *pDialog = new CBuildWorld();
			m_pDialog = pDialog;
			pDialog->m_pPlayer = traveller;
			pDialog->Create( CBuildWorld::IDD, this );
			//m_pDialog->SetWindowPos( &wndBottom, 640, 0, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW );
			pDialog->SetWindowPos( &wndBottom, 640, 0, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW );
			SetFocus();
		}

		if (screen_mode == EXCLUSIVE) {
			m_pDDSScreen = m_pDDSOffScreen;
			GetMouse()->m_iFlipping = 1;
		} else {
			m_pDDSScreen = m_pDDSOffScreen;
		}

		m_bLoadGame = TRUE;
		Load();
#if DEBUG_ASSERT
		// give another option to debug
		if (AfxMessageBox("Try to debug?", MB_YESNO | MB_DEFBUTTON2 ) == IDYES) {
			//iDebugMode = 1;
			iDebugFileOpen = 1;
		}
#endif

		//if (m_pControlPanel != NULL) delete m_pControlPanel;
		if (m_pControlPanel == NULL) m_pControlPanel = new CControlPanel( this, m_pPlayer );
		m_pControlPanel->SetPlayer( m_pPlayer );
		UpdatePlayerControls();		
		OnPlayerShowstats();
		SetCombatMode( combat_mode );
		if (map_master->UpdateOHList( m_ptMap ) == -3) Load();
#ifdef MIDAS
		PlayMIDASModule( CString("Hl_001.s3m") );
#endif
		m_bErase = FALSE;
		SetPlayer( NULL, 1);
	}


	// if surfaces not initiallized, lets get out of here!
	if (m_bErase) return;

	// peek forward for lbuttonup messages
	MSG Msg;
	if (PeekMessage( &Msg, GetSafeHwnd(), WM_MOUSEFIRST, WM_MOUSELAST, PM_NOREMOVE )) {
		if (Msg.message == WM_LBUTTONUP) {
			lb_down = 0;
		}
	}

	int iShift = GetKeyState( VK_SHIFT ) & 0xF0;
	//TRACE("iShift %d %d %d\n", iShift, GetKeyState( VK_SHIFT ), GetAsyncKeyState( VK_SHIFT ) );
	//if (iShift != lastshift) {
		//lastshift = iShift;
		if (!iShift && lb_down < 2) {
			for (int i=0; i<6; i++) {
				if (m_pWhichPlayer[i] != NULL) {
					m_pWhichPlayer[i]->m_iIgnoreEnemy = 0;
					m_pWhichPlayer[i]->SlowDown();
				}
			}
		} else {
			for (int i=0; i<6; i++) {
				if (m_pWhichPlayer[i] != NULL) {
					m_pWhichPlayer[i]->m_iIgnoreEnemy = 1;
					m_pWhichPlayer[i]->SpeedUp();
				}
			}
		}
	//}

	if ( lb_down && m_iRunTime > 200 || ( lb_down && build_mode )) {
		CPoint point = m_mouse;
		// get correct coordinates
		ClientToScreen( &point );
		point = GetViewCoordinates( point );
		if (m_iNumeric) {
			switch( m_iNumeric ) {
			case 1: //nw
				point = CPoint( sw2 - 100, sh2 - 100 );
				break;
			case 2: //n
				point = CPoint( sw2, sh2 - 100 );
				break;
			case 3: //ne
				point = CPoint( sw2 + 100, sh2 - 100 );
				break;
			case 4: //w
				point = CPoint( sw2 - 100, sh2 );
				break;
			case 5: //e
				point = CPoint( sw2 + 100, sh2 );
				break;
			case 6: //sw
				point = CPoint( sw2 - 100, sh2 + 100 );
				break;
			case 7: //s
				point = CPoint( sw2, sh2 + 100 );
				break;
			case 8: //se
				point = CPoint( sw2 + 100, sh2 + 100 );
				break;
			}
		}
		float x = float( point.x - sw2 );
		float y = float( point.y - sh2 );
		if (x > 0.0) x *= x;
		else x *= -x;
		if (y > 0.0) y *= y;
		else y *= -y;
		float psqr = float( fabs(x) + fabs(y) );
		x /= psqr;
		y /= psqr;
		CPoint d; // distance moved
		//if (traveller != NULL) d = CPoint(5, 5);
		if (traveller != NULL) d = CPoint(100, 100);
		else d = CPoint( CELLX, CELLY );
		CPoint p = m_ptMap;
		int diag_flag = 0;

		if ( fabs(y) > 0.75 ) {
			if (y < 0.0) { //up on screen
				p.x -= d.x;
				p.y -= d.y;
			} else { // down on screen
				p.x += d.x;
				p.y += d.y;
			}
		} else if ( fabs(y) > 0.25) {
			if (y < 0.0) { // up on screen
				if (x > 0.0) { // up-right on screen
					p.y -= d.y;
				} else { //up-left on screen
					p.x -= (d.x+d.x);
					p.y -= d.y;
					diag_flag = 1;
					/*
					// this can switch
					if (last_move) {
						p.x -= d.x;
						p.y -= d.y;
						last_move = 0;
					} else {
						p.x -= d.x;
						last_move = 1;
					}
					*/
				}
			} else { // down on screen
				if (x > 0.0) { // down-right on screen
					p.x += (d.x+d.x);
					p.y += d.y;
					diag_flag = -1;
					/*
					// this can switch
					if (last_move) {
						p.x += d.x;
						p.y += d.y;
						last_move = 0;
					} else {
						p.x += d.x;
						last_move = 1;
					}
					*/
				} else { // down-left on screen
					p.y += d.y;
				}
			}
		} else { // left and right on screen
			if (x > 0.0) { // right on screen
				p.x += d.x;
			} else { // left on screen
				p.x -= d.x;
			}
		}

		// Update Player Position
		if (traveller != NULL) {
			(*traveller->move) = ObjectEvent(ObjectEvent::MOVE, 0, NULL, NULL, p);
		} else { // move view point even without player

			// for up-left and down-right - compensate
			if (diag_flag == 1) {
				if (last_move) p.x += d.x;
				else p += d;
				last_move = !last_move;
			}
			if (diag_flag == -1) {
				if (last_move) p.x -= d.x;
				else p -= d;
				last_move = !last_move;
			}
					
			m_ptMap = p;
			if (map_master->UpdateOHList( m_ptMap ) == -3) Load();
		}



	} else if (traveller != NULL) {
		(*traveller->move) = ObjectEvent(ObjectEvent::NONE, 0, NULL, NULL, CPoint(0, 0));
	}

	SetMouseSelection( m_mouse ); // update mouse position to take care of highlighting
	UpdateMembers( time );

	if (traveller != NULL) 
		if (m_pMonGen) m_pMonGen->Update( traveller->Parent );

	if (!IsPlaying()) return; // playscreen should not be updated if in conversation/etc.

	DrawPlayscreen( CMainFrame::UPDATE );

	if (m_pInventory != NULL && m_pInventory->m_iMode == CInventory::SPELLS) {
		// draw the hotkeys
		// 6 hotkeys
		int iSpacing = (rcScreen.right - rcScreen.left) / 6;
		for (int i=0; i<6; i++) {
			CPoint ptTL( rcScreen.left + (iSpacing-36)/2 + iSpacing * i, iSpacing/3 );
			CPoint ptName(ptTL.x+8, ptTL.y - 14);
			CString szWhich; szWhich.Format( "'%d'", (5+i) > 9 ? 0 : (5+i) );
			CDDString szStr( szWhich, CWHITE );
			szStr.DrawString( ptName );

			Player *pPlayer = FindPlayer( m_pHotKeys[i].m_iPlayerNum );
			if (pPlayer == NULL) continue;
			Spell *pSpell = m_pHotKeys[i].m_pSpell;
			if (pSpell == NULL) continue;
			CRect rcDestItem = CRect( ptTL, ptTL + CPoint(36, 33));

			Image *pImage = pSpell->GetInventoryImage();
			CPoint3D ptDraw( rcDestItem.left, rcDestItem.top, 0 );
			CPoint3D ptOffset( pImage->hotx, pImage->hoty , 0);
			pImage->whichx = pSpell->m_iWhichImageX;
			pImage->whichy = pSpell->m_iWhichImageY;
			CRect rcSrcItem(
				pImage->whichx*pImage->width, pImage->whichy*pImage->height, 
				(pImage->whichx+1)*pImage->width, (pImage->whichy+1)*pImage->height );
			if (rcSrcItem.Width() > 36) rcSrcItem.right = rcSrcItem.left + 36;
			if (rcSrcItem.Height() > 33) rcSrcItem.bottom = rcSrcItem.top + 33;

			pImage->m_iWhichSurf = 0;

			// redraw background
			pImage->put( ::GetPrimaryDDSurface(), 
				ptDraw + ptOffset, rcDestItem, rcSrcItem, 0, 0 );
			//JustRedrew( rcDestItem );
		
		}
	}

	// draw progress bar (the pause meter, in the map view's bottom right corner)
	{
		CRect rcBar( 390, 330, 390+125, 330+25 );
		rcBar.OffsetRect( ScreenDX(), ScreenDY() );
		CRect rcClient( 0, 0, 125, 25 );
		CPoint3D ptDraw( rcBar.left, rcBar.top, 0 );
		double dProgress = double( rcBar.right - rcBar.left - 6 ) * double( m_PauseTime)  / 13000.0 ;
		CRect rProgress( rcBar.left+3, rcBar.top+3, rcBar.left+3+ int(dProgress), rcBar.bottom-3 );

		HRESULT hresult = m_pPauseBar[0]->put(::GetPrimaryDDSurface(), ptDraw, rcBar, 
			   rcClient, 0, 0 );
		if (hresult == DDERR_SURFACELOST) {
			m_pPauseBar[0]->Restore();
			hresult = m_pPauseBar[0]->put(::GetPrimaryDDSurface(), ptDraw, rcBar, 
					   rcClient, 0, 0 );
		}

		hresult = m_pPauseBar[1]->put(::GetPrimaryDDSurface(), ptDraw, rProgress, 
			   rcClient, 0, 0 );
		if (hresult == DDERR_SURFACELOST) {
			m_pPauseBar[1]->Restore();
			hresult = m_pPauseBar[1]->put(::GetPrimaryDDSurface(), ptDraw, rProgress, 
					   rcClient, 0, 0 );
		}
	}

	DrawThumbnail( CMainFrame::UPDATE );

	if (m_pDialog != NULL) {
		((CMainFrmDialog *)m_pDialog)->Update();
	}
	UpdatePlayerControls();

}

void CMainFrame::UpdateMembers( UINT &time ) {

	// check on spells running
	POSITION POS = m_SpellsInUse.GetHeadPosition();
	int iCount = m_SpellsInUse.GetCount();
	while (POS != NULL) {
		POSITION POS2 = POS;
		Spell *pSpell = (Spell *) m_SpellsInUse.GetNext( POS );
		if (pSpell->Do( time ) == -1) {
			// spell is past duration
			m_SpellsInUse.RemoveAt( POS2 );
			delete pSpell;
		}
		if (iCount != m_SpellsInUse.GetCount()) {
			// start over
			iCount = m_SpellsInUse.GetCount();
			POS = m_SpellsInUse.GetHeadPosition();
		}
	}

	int iReload = AllGroups->Do( time, map_master );
	if (iReload == -3) {
		Load(); 
		return;
	}
	//RandomEncounters->Do( time, map_master );
	POSITION pos = DoObjects.GetHeadPosition(), pos2;
	while ((pos2=pos) != NULL) {
		Object *pObj = (Object *) DoObjects.GetNext( pos );
		int ret = pObj->Do( time, map_master );
		if (ret == -2) { 
			// get rid of it
			DoObjects.RemoveAt( pos2 );
			if (pObj->m_pHolder != NULL) {
				int iRemove = map_master->Remove( pObj->m_pHolder->pos, pObj->m_pHolder );
				if (!iRemove) iRemove = map_master->FindAndRemove( pObj->m_pHolder );
				if (pObj->m_iOnObject) pObj->m_pHolder->ob = NULL;
				else if (iRemove) delete pObj->m_pHolder, pObj->m_pHolder = NULL;
				else pObj->m_pHolder->ob = NULL;
				//app_assert( FALSE /* deleting object w/o Holder */ );
				//pObj->m_pHolder->ob = NULL;
			}
			delete pObj;
		}
	}

	if (traveller != NULL) {
		// check for random encounters
		int i = map_master->cell.x - map_master->tx;
		int j = map_master->cell.y - map_master->ty;
		if (i < 0) i += map_master->worldcellx;
		if (i >= map_master->worldcellx) i -= map_master->worldcellx;
		if (j < 0) j += map_master->worldcelly;
		if (j >= map_master->worldcelly) j -= map_master->worldcelly;
		if (i < map_master->wide && j < map_master->high) { // right after loading, this may be off
			Land *pLand = map_master->cellarray[i][j].land;
			if (pLand != m_pLastLand) {
				if (m_pLastLand != NULL) 
					m_pLastLand->LeaveLand();
				m_pLastLand = pLand;
				if (pLand != NULL) pLand->m_iEncounterTimeNext = 0; // reset random encounter clock
				// should probably have put that in an EnterLand() function
			}
			
			// let there be light
			map_master->m_iLightSource = pLand->m_iLightSource;
			if (pLand->m_iLightSource == MapMaster::LEVEL) 
				map_master->m_iLightLevel = pLand->m_iLightLevel + 1;
			static const bool s_bBright = GetEnvironmentVariableA( "HOMELAND_BRIGHT", NULL, 0 ) != 0;
			if (s_bBright) {  // test aid: full light, to see what a dark map holds
				map_master->m_iLightSource = MapMaster::LEVEL;
				map_master->m_iLightLevel = 128;
			}

			// let the land do what it will
			pLand->Do( time );

			// let there be music
			if (m_iSongCheckTime > 5000) {
				m_iSongCheckTime = 0;
				if (!attack_mode) InitMIDI( pLand->m_iSongExploring );
				else InitMIDI( pLand->m_iSongCombat );
			}
		}
	}

}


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

static int iFlipSpeed;

// remaster: smooth frames. The original added m_iDelTime (100 game ms) at each tick of a
// 50 ms timer, which Windows' 15.6 ms timer steps stretched to 62.5 ms: so the game has
// always run at 100 game ms per 62.5 real ms, 16 frames a second. Now the ticks come in
// step with the display, up to FrameRate a second (FrameClock.h), and each adds the game
// time that really passed, at that same pace: everything moves at its old speed, in
// smaller steps. A tick adds at most one old tick's worth, so a slow frame slows the game
// down, as it always did, instead of making it jump.
static int GameStep( int iDelTime )
{
	const double OLD_TICK_MS = 62.5;
	static LARGE_INTEGER s_freq, s_last;
	static double s_dCarry;
	LARGE_INTEGER now;
	::QueryPerformanceCounter( &now );
	if (s_freq.QuadPart == 0) ::QueryPerformanceFrequency( &s_freq );
	double dMs = OLD_TICK_MS;
	if (s_last.QuadPart != 0) dMs = min( OLD_TICK_MS, (now.QuadPart - s_last.QuadPart) * 1000.0 / s_freq.QuadPart );
	s_last = now;
	const double dStep = iDelTime * dMs / OLD_TICK_MS + s_dCarry;
	const int iStep = (int) dStep;
	s_dCarry = dStep - iStep;
	return iStep;
}

void CMainFrame::OnTimer(UINT_PTR nIDEvent) 
{
	FrameClockTick tick;
	LARGE_INTEGER llTickStart;
	::QueryPerformanceCounter( &llTickStart );

	CDMouse *pMouse = GetMouse();
	int iDelTime = GameStep( m_iDelTime );
	if (m_iDoubleTime) iDelTime *= 10;
	// remaster: the V key's fast speed, out of fights (the clock runs faster, as the
	// original's m_iDoubleTime on long walks does)
	else if (m_iSpeedMult > 1 && traveller != NULL && traveller->m_Defenders.IsEmpty())
		iDelTime *= m_iSpeedMult;

	int iOK = IsPlaying();

	if (m_iBackgroundRedrawn && iOK) {
		// copy background to screen
		HRESULT hresult;
		if (m_pBackgroundImage != NULL && m_pDDSOffScreen != NULL) {
			CRect rScreen( 0, 0, g_iScreenW, g_iScreenH );
			if ((hresult=m_pDDSOffScreen->BltFast( 0, 0, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, 
				rScreen, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY )) != DD_OK) {
				if (hresult == DDERR_SURFACELOST) {
					m_pDDSOffScreen->Restore();
					m_pBackgroundImage->m_pSurf[0].m_pDDSurface->Restore();
					hresult=m_pDDSOffScreen->BltFast( 0, 0, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, 
						rScreen, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY );
				}
			}
			JustRedrew( rScreen );
			if (m_pInventory != NULL) m_pInventory->RedrawWindow();
			//if (m_pControlPanel != NULL) m_pControlPanel->RedrawWindow();
			//UpdatePlayerControls( 1 ); // forced
		}
	}

	if (nIDEvent == m_uiTimerID && iOK)
	{
		if (!paused) {
			if (lb_down) m_iRunTime += iDelTime;

			// do the actual time increment
			m_time += iDelTime;
			m_PauseTime += iDelTime;
			if (m_PauseTime > 13000) m_PauseTime = 13000;
			m_iSongCheckTime += iDelTime;

			/*
 			// do palette updates
			if (screen_mode == EXCLUSIVE) {
				LPDIRECTDRAWPALETTE pDDPalette;
				m_pDDSPrimary->GetPalette( &pDDPalette );
				for (int i=0; i<2; i++) {
					if (m_PalAnim[i].TimeToAdvance( m_time )) {
						m_PalAnim[i].Advance( pDDPalette );
					}
				}
			}
			*/

			m_pTimeOfDay->Update( m_time );
			map_master->Update( m_time, m_pTimeOfDay->m_iHour );
			Update( m_time );
		} else {
			m_PauseTime -= iDelTime;
			if (m_PauseTime <= 0) {
				m_PauseTime = 0;
				Target( 0 );
				GetMouse()->UnsetTempCursor();
				OnPaused();
			}
			if ( !m_bErase ) {
				Update( m_time );
			}
		}

		if (screen_mode == EXCLUSIVE && !m_bErase ) {
		} 
	} else if (nIDEvent == m_uiTimerID && !m_bActive) {
		// redraw the descendant window
		//CWnd *pWnd = GetActiveWindow();
		//if (pWnd != NULL) pWnd->RedrawWindow( NULL, NULL, 
		//	RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE | RDW_FRAME );
	
	}

	if (m_pInfoWnd && IsWindow(m_pInfoWnd->m_hWnd) && !m_bDialog && !build_mode) m_pInfoWnd->RedrawWindow();
	CPoint3D ptForm( m_rcFormation.left, m_rcFormation.top, 0 );
	int iHighlight = m_rcFormation.PtInRect( CPoint( pMouse->m_xPos, pMouse->m_yPos ) );
	if (!m_iHoldFormation) m_pFormationImage->putNoClip(::GetPrimaryDDSurface(), ptForm, CRect( 0, 0, 28, 17), iHighlight, 0);
	else m_pFormationImage->putNoClip(::GetPrimaryDDSurface(), ptForm, CRect( 28, 0, 56, 17), iHighlight, 0);
	JustRedrew( m_rcFormation ); // for mouse

	if (nIDEvent == m_uiTimerID && m_bActive && screen_mode == EXCLUSIVE && !m_bErase ) {
		// copy background to screen
#ifdef FLIP_DEBUG
		TRACE("Draw Flipped Mouse\n");
#endif
		pMouse->DrawFlipped();
#ifdef FLIP_DEBUG
		TRACE("Try Flipping\n");
#endif
		HRESULT hresult;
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
 
		//HRESULT hresult = m_pDDSPrimary->Flip( NULL, DDFLIP_WAIT );
		if (hresult != DD_OK) {
			TRACE("Failed Flipping\n");
			//AfxMessageBox("Error Blitting to screen");
			//BltFastError( hresult );
			//return;
		} else { // it worked
#ifdef FLIP_DEBUG
			TRACE("Succeeded Flipping\n");
#endif
			m_iFlip = !m_iFlip;
		}
		//Sleep( 500 );

		// start redrawing background for next flip
#ifdef FLIP_DEBUG
		TRACE("Started redrawing background\n");
#endif
		//hresult = m_pDDSOffScreen->BltFast( 0, 0, m_pBackgroundImage->m_pDDSurface[0], 
		//	rScreen, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY );
		CRect rScreen( 0, 0, g_iScreenW, g_iScreenH );
		CRect rcRightSide( 545 + ScreenDX(), 7, 639 + ScreenDX(), 367 + ScreenDY() );
		hresult = m_pDDSOffScreen->BltFast( rcRightSide.left, rcRightSide.top, m_pDDSPrimary, 
			rcRightSide, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY );
		if (hresult != DD_OK) {
			//AfxMessageBox("Error Blitting to offscreen surface");
			//BltFastError( hresult );
			m_pDDSOffScreen->Restore();
			m_pDDSPrimary->Restore();
			return;
		} 
		if (m_bTalking || m_bTrading || m_bStatusing || m_bEquiping || m_bSkillsing 
			|| m_pTempInventory!=NULL || m_iBackgroundRedrawn) {
			/*
			if (iFlipSpeed==0) {
				iFlipSpeed = 1;
				KillTimer(m_uiTimerID);
				m_uiTimerID = 0;
				m_uiTimerID = SetTimer(IDT_FLIP, 25, NULL);
			}
			*/
			
			m_iBackgroundRedrawn = 0;

			//CRect rcPlayScreen( 3, 3, 540, 364 );
			hresult = m_pDDSOffScreen->BltFast( 0, 0, m_pDDSPrimary, 
				rScreen, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY );
			if (hresult != DD_OK) {
				//AfxMessageBox("Error Blitting to offscreen surface");
				//BltFastError( hresult );
				m_pDDSOffScreen->Restore();
				m_pDDSPrimary->Restore();
				return;
			} 
		} else {
		}
		
		pMouse->DrawAfterFlipped();

#ifdef FLIP_DEBUG
		TRACE("Finished redrawing background\n");
#endif

	} 

	// now draw the current combat options
	/*
	if (traveller != NULL && !traveller->m_Defenders.IsEmpty()) {

		for (int i=0; i<4; i++) {
			if (m_pWhichPlayer[i] == NULL) continue;
			if (!m_iEnemiesNear) {
				m_iEnemiesNear = 1;
				lb_down = 0;
			}
			// get draw point
			CRect rcWindow;
			m_pPlayers[i]->GetWindowRect( rcWindow );
			m_pPlayers[i]->RedrawWindow();
			CPoint ptTL = rcWindow.TopLeft();
			CRect rcIcon( 0, 0, m_pCurImage[0]->width, m_pCurImage[0]->height );

			// get which image
			int iWhich;
			switch (m_pWhichPlayer[i]->m_iCombatAction) {
			case Player::SHORT_RANGE:
				iWhich = 1;
				break;
			case Player::LONG_RANGE:
				iWhich = 3;
				break;
			case Player::WAIT:
				iWhich = 7;
				break;
			case Player::MAGIC:
				iWhich = 7;
				break;
			case Player::USE:
				iWhich = 7;
				break;
			case Player::MOVE:
				iWhich = 5;
				break;
			}

			// draw image to screen
			HRESULT hresult = m_pDDSOffScreen->BltFast( ptTL.x, ptTL.y, 
				m_pCurImage[ iWhich ]->m_pSurf[0].m_pDDSurface, 
				rcIcon, DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY );
			if (hresult != DD_OK) {
				AfxMessageBox("Error Blitting to offscreen surface");
				BltFastError( hresult );
				return;
			} 
		}

	} else {
		if (m_iEnemiesNear) {  // draw over the images
			m_iEnemiesNear = 0;
			for (int i=0; i<4; i++) {
				if (m_pWhichPlayer[i] == NULL) continue;
				m_pPlayers[i]->RedrawWindow();
			}
		}
	}
	*/

	// reload if main player is dead
	if (!m_bMajorSave && iOK) {
		int iQuit = 0;
		CString szDieMsg;
		for (int i=0;i<4;i++) {
			Player *pPlayer = GetPlayer( i );
			if (pPlayer != NULL && pPlayer->living < 1) { // restart game
				int iQuit2 = 1;
				if (m_pMonGen) iQuit2 = m_pMonGen->PlayerDie( pPlayer->Parent );
				if (iQuit2) {
					szDieMsg.Format( "%s has just died!", pPlayer->GetSpecialName() );
					DDMessageBox( szDieMsg );
					iQuit = iQuit2;
				}
			}
		}
		if (m_bGameOver) {
			iQuit = 1;
			m_bGameOver = 0;
		}
		if (iQuit) {
			if (!OnOptions(0, 0)) {
				DestroyWindow();
				PostQuitMessage( 0 );
				return;
			}
		}
	}

	CFrameWnd::OnTimer(nIDEvent);
	SoftDrawPerfTick( llTickStart.QuadPart );
}

int MakeTransparent( const int &iDx, const int &iDy, Object *pObj ) {
	int iMakeTransparent = 0;
	// Remember, for iYCell+1, the x's are shifted to the right one FOR THIS SIZE CELL
	if (iDy==1 && iDx==-1) {
		if (pObj->IsKindOf( RUNTIME_CLASS( FrontWall ) ) ) {
			iMakeTransparent = 1;
		}
	}
	if (iDy==1 && iDx==0) {
		if (pObj->IsKindOf( RUNTIME_CLASS( FrontWall ) ) ||
			pObj->IsKindOf( RUNTIME_CLASS( Peg ) )) {
			iMakeTransparent = 1;
		}
	}
	if (iDy==1 && iDx==1) {
		if (pObj->IsKindOf( RUNTIME_CLASS( FrontWall ) ) ||
			pObj->IsKindOf( RUNTIME_CLASS( SideWall ) ) ||
			pObj->IsKindOf( RUNTIME_CLASS( Peg ) ) ) {
			iMakeTransparent = 1;
		}
	}
	if (iDy==0 && iDx==1) {
		if (pObj->IsKindOf( RUNTIME_CLASS( SideWall ) ) ) {
			iMakeTransparent = 1;
		}
	}

	if ( ( (iDy == 0 && iDx >=  0 && iDx <= 1) ||
		   (iDy >= 1 && iDy <= 2 && iDx >= -1 && iDx <= 1)) &&
		 !pObj->IsKindOf( RUNTIME_CLASS( Wall ) ) ) iMakeTransparent = 1;

	return iMakeTransparent;
}

void CMainFrame::DrawObject( ObjectHolder *pOH, const int &iX, const int &iY ) {
	if (pOH->ob != NULL && pOH->Type() == PLAYER && ((Player *) pOH->ob)->PType() == DRAGON) {
		pOH = pOH;
	}

	CPoint3D p = map_master->Offset( m_ptMap, pOH->pos );
	p.x = p.x - p.y;  // Due to diagonal shift
	p.y -= p.z; // height offset
	p = p + CPoint(sw2+ptTopLeft.x, sh2+ptTopLeft.y);
	Object *pObj = (*pOH)();
	if (pObj->OnObject()) return;  // let object control drawing

	CPoint3D pos3D( p.x, p.y, pOH->pos.z );
	if (pos3D.z != 0 ) {
		CPoint3D p2 = pos3D;
		p2 = p2 + p2;
	}

	CPoint ptCell = map_master->SetCell( pOH->pos );
	CPoint ptOffset = map_master->CellOffset( map_master->cell, ptCell );

	int iOpaque = (MakeTransparent( ptOffset.x, ptOffset.y, pObj )) ? DRAWTRANSPARENT : DRAWOPAQUE;
	if (pOH == m_pTargetHolder) {
		iOpaque |= DRAWHIGHLIGHTED;
	}
	pObj->DrawObject( m_pDDSScreen, pos3D, rcScreen, pOH->pos, iOpaque );

	// mark object as having been drawn
	pOH->m_bDrawn = -1;
	m_DrawnItems.AddHead( pOH );
}

ObjectHolder *MapMaster::LeftWall( const int &iX, const int &iY ) {
	 return cellarray[iX][iY].IsWallType( SIDE );
}

ObjectHolder *MapMaster::TopWall( const int &iX, const int &iY ) {
	 return cellarray[iX][iY].IsWallType( FRONT );
}

ObjectHolder *MapMaster::RightWall( const int &iX, const int &iY ) {
	 return cellarray[iX+1][iY].IsWallType( SIDE );
}

ObjectHolder *MapMaster::BottomWall( const int &iX, const int &iY ) {
	 return cellarray[iX][iY+1].IsWallType( FRONT );
}

static int iStack;

void CMainFrame::DrawItems( const int &iX, const int &iY, ObjectHolder *pFind ) {
	if (map_master->cellarray[iX][iY].m_bDrawn) return;

	iStack++;
	/*
	// make sure its in range first
	CPoint ptOffset = CPoint( iX, iY ) - map_master->m_ptRelCell;
	int iInRange = 1;
	if (ptOffset.x > 3 || ptOffset.x < -3) iInRange = 0;
	if (iInRange && (ptOffset.y > 3 || ptOffset.y < -3)) iInRange = 0;
	// now see if its visible
	if (iInRange && !map_master->IsVisible( map_master->m_ptRelCell.x, map_master->m_ptRelCell.y, 
		ptOffset.x, ptOffset.y )) iInRange = 0;

	if (!iInRange) return;
	*/

	SortedOHList &ploh = map_master->cellarray[iX][iY].celllist;
	POSITION POS = ploh.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = ploh.GetNext( POS );
		Object *pObj = (*pOH)();
		if (pObj->GetSpecialName() == CString("BookCase")) {
			pObj = pObj;
		}
		if (pOH != pFind) {
			// if its already been drawn just keep on truckin' 
			if (pOH->m_bDrawn == -1) continue;
			if (pOH->m_bDrawn != 0 && pOH->m_bDrawn != iStack) {
				iStack--; // we've already been to this cell once... lets go back
				return;
			}

			if ( pOH->m_bDrawn == 0 && (pObj->Images > 1 || 
				(pObj->Images == 1 && pObj->obstacle != NULL && pObj->obstacle->obstacle == 2))) {
			//if ( pObj->Images > 1 && pOH->m_bDrawn!=2) {
				pOH->m_bDrawn = iStack;
				// search the top and left cells for the same object
				if (pOH->m_ptSplitBL.x != pOH->m_ptSplitBR.x) {
					if (pOH->m_ptSplitBL.x == iX) {
						if (iX+1 <= m_iDrawXMax) 
							DrawItems( iX+1, iY, pOH );
					} else {
						if (iY >= m_iY && iX-1 >= m_iDrawXMin)
							DrawItems( iX-1, iY, pOH );
						// previous x's should already be drawn
						//if (iX-1 > m_iX) 
						//	DrawItems( iX-1, iY, pOH );
					}
				}
				if (pOH->m_ptSplitTL.y != pOH->m_ptSplitBL.y) {
					if (pOH->m_ptSplitTL.y == iY) {
						if (iY+1 <= m_iDrawYMax) 
							DrawItems( iX, iY+1, pOH );
					} else {
						// previous y's should already be drawn
						if (/*iX >= m_iX &&*/ iY-1 >= m_iDrawYMin) 
							DrawItems( iX, iY-1, pOH );
					}
				}
			}
			// if its already been drawn just keep on truckin' 
			if (pOH->m_bDrawn == -1) continue;
			if (pOH->ob->m_iHidden != -1) DrawObject( pOH, iX, iY );
		} else {  // we're in the next cell and have found the matching element
			if (POS == NULL) // drawn everything in this cell
				map_master->cellarray[iX][iY].m_bDrawn = TRUE;
			iStack--;
			return;
		}
	}

	// drawn everything in this cell
	map_master->cellarray[iX][iY].m_bDrawn = TRUE;
	iStack--;
}

void CMainFrame::DrawPeg( const int &iX, const int &iY ) {
	ObjectHolder *pOH = NULL;
	if ((pOH = map_master->cellarray[iX][iY].IsWallType( PEG )) != NULL) {
		DrawObject( pOH, iX, iY );
	}
}

void CMainFrame::DrawSideWall( const int &iX, const int &iY ) {
	ObjectHolder *pOH = NULL;
	if ((pOH = map_master->cellarray[iX][iY].IsWallType( SIDE )) != NULL) {
		DrawObject( pOH, iX, iY );
	}
}

void CMainFrame::DrawFrontWall( const int &iX, const int &iY ) {
	ObjectHolder *pOH = NULL;
	if ((pOH = map_master->cellarray[iX][iY].IsWallType( FRONT )) != NULL) {
		DrawObject( pOH, iX, iY );
	}
}


int CMainFrame::DrawPlayscreen( int iUpdate ) {

	if (iUpdate == CMainFrame::UPDATE) {

		if (screen_mode == EXCLUSIVE) {
			// black out the mainscreen
			HRESULT hresult = DDERR_SURFACELOST;
			int iSurfaceLostCnt = 0;
			while (hresult == DDERR_SURFACELOST && iSurfaceLostCnt < 1000) {
				hresult=m_pDDSOffScreen->Blt( rcScreen, NULL, NULL, DDBLT_WAIT | DDBLT_COLORFILL, &ddblack);
				if (hresult == DDERR_SURFACELOST) {
					HRESULT hResult2 = m_pDDSOffScreen->Restore();
					if (hResult2 != DD_OK) {
						AfxMessageBox("Error Restoring Primary Surface");
						RestoreError( hResult2 );
					}
					hResult2 = m_pDDSScreen->Restore();
					if (hResult2 != DD_OK) {
						AfxMessageBox("Error Restoring Screen Surface");
						RestoreError( hResult2 );
					}
					iSurfaceLostCnt++;
				}
			}
			if (hresult != DD_OK) {
				//AfxMessageBox("Error Blitting to screen");
				if (iSurfaceLostCnt == 1000) AfxMessageBox( "Repeated Surface Loss" );
				//BltFastError( hresult );
			}
		}

		map_master->Reset( m_ptMap, m_time );
		// get initial data for map_master mapping
		int x, y;
		map_master->cell = map_master->SetCell( m_ptMap );
		int done=0;
		int x1, y1;
		while (!done) {
			map_master->SetXY( m_ptMap, x, y );
			x1 = x - sw2;  if (x1 < 0) x1 += map_master->worldx;
			y1 = y - sh2;  if (y1 < 0) y1 += map_master->worldy;
			done = 1;
			if (x1 + sw > g_iScreenW) done = 0;
			if (y1 + sh > g_iScreenH) done = 0;
			if (!done) map_master->Reset( m_ptMap, m_time );
		}	

		// finds which cells are visible and sets them in KnownWorld
		map_master->SetVisible();


		// copy background to screen
		HRESULT hresult = DDERR_SURFACELOST;
		int iSurfaceLostCnt = 0;
		// copy Junk to screen
		MapMaster *mm = map_master;

		// first get ptCell to be the correct entry in cellarray
		CPoint ptCell = mm->cell;
		if (ptCell.x < mm->tx) ptCell.x += mm->worldcellx;
		if (ptCell.y < mm->ty) ptCell.y += mm->worldcelly;
		ptCell.x -= mm->tx;
		ptCell.y -= mm->ty;

		// a larger view needs more cells; each extra row leans the view by
		// most of a cell sideways
		int iExtraX = mm->m_iExtraX + mm->m_iExtraY, iExtraY = mm->m_iExtraY;
		m_iDrawXMin = ptCell.x - 3 - iExtraX;
		m_iDrawXMax = ptCell.x + 3 + iExtraX;
		m_iDrawYMin = ptCell.y - 2 - iExtraY;
		m_iDrawYMax = ptCell.y + 3 + iExtraY;
		for (m_iY=m_iDrawYMin; m_iY<=m_iDrawYMax; m_iY++) {
			for (m_iX=m_iDrawXMin; m_iX<=m_iDrawXMax; m_iX++) {
				iStack = 0;
				DrawItems( m_iX, m_iY );
			}
		}

		// mark them undrawn for next time
		for (m_iY=m_iDrawYMin; m_iY<=m_iDrawYMax; m_iY++) {
			for (m_iX=m_iDrawXMin; m_iX<=m_iDrawXMax; m_iX++) {
				map_master->cellarray[m_iX][m_iY].m_bDrawn = FALSE;
			}
		}
	}


	// this is for the box on the bottom -- identify whatever is highlighted
	if (m_pTargetHolder != NULL && !m_iTargetOverride) {
		int iLabel = 1;
		CPoint ptNearMouse = m_mouse;
		Object *pObject = (*m_pTargetHolder)();
		CString szLabel = pObject->GetSpecialName();
		if (pObject->IsKindOf( RUNTIME_CLASS( Wall ) )) {
			if (pObject->IsKindOf( RUNTIME_CLASS( FrontDoorBrick )) ||
				pObject->IsKindOf( RUNTIME_CLASS( SideDoorBrick )))
				iLabel = 0;
			szLabel = CString("Door");
		}
		if (iLabel) {
			CDDString DDString( szLabel, 255 ); // white
			// move it up a little
			ptNearMouse.y -= 15;
			if (ptNearMouse.x < rcScreen.left+1) ptNearMouse.x = rcScreen.left+1;
			if (ptNearMouse.y < rcScreen.top+1) ptNearMouse.y = rcScreen.top+1;
			if (ptNearMouse.x + DDString.GetLength() * DDString.m_iCharWidth > rcScreen.right-1)
				ptNearMouse.x = rcScreen.right -1 - DDString.GetLength() * DDString.m_iCharWidth;
			if (ptNearMouse.y + DDString.m_iCharHeight > rcScreen.bottom-1)
				ptNearMouse.x = rcScreen.bottom -1 - DDString.m_iCharHeight;
			DDString.DrawString( ptNearMouse, rcScreen, m_pDDSScreen );
		}
	} else {
	}

	/*
	// draw time
	DDBLTFX ddbltfx;
	ddbltfx.dwSize = sizeof(DDBLTFX);
	ddbltfx.dwFillColor = CBLACK;
	CRect rcTime( 8, 221, 109, 247 );
	HRESULT hresult;
	if ((hresult=m_pDDSPrimary->Blt( rcTime, NULL, NULL, DDBLT_WAIT |
		DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			m_pDDSPrimary->Restore();
			if ((hresult=m_pDDSPrimary->Blt( rcTime, NULL, NULL, DDBLT_WAIT |
				DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
				AfxMessageBox("Error with ColorFill & Clock");
				return 0;
			}
		}
	}
	*/

	/*
	int iColor = CGOLD;
	if (paused) iColor = CRED;
	if (m_pTimeString == NULL) {
		m_pTimeString = new CDDString( m_pTimeOfDay->m_szTimeOfDay, iColor, CBLACK );
		m_pTimeString->m_pStringImage->m_iNoColorKey = 1;
	} 
	if ( m_pTimeOfDay->m_iUpdated) {
		*m_pTimeString = m_pTimeOfDay->m_szTimeOfDay;
		m_pTimeString->m_pStringImage->m_iNoColorKey = 1;
	} 
	CPoint ptTime( 38, 228 );
	m_pTimeString->DrawString( ptTime, CRect(0,0,g_iScreenW,g_iScreenH) );
	CRect rcTime( 38, 228, 38 + m_pTimeString->GetPixelLength(), 228 + CDDString::m_iCharHeight );
	JustRedrew( rcTime );
	*/

	// draw paused
	//CPoint3D ptPaused(360, 370, 0);
	//m_pPauseImage[paused]->put(m_pDDSPrimary, ptPaused, CRect(0,0,640,480), 0, 0, 0 );

	extern void RemasterMapDraw( CMainFrame *, LPDDSURFACEVERSION, const CRect & );
	RemasterMapDraw( this, m_pDDSScreen, rcScreen );  // remaster: the world map, over everything

	// actually blit to screen
	int iRet = 1;
	GetMouse()->JustRedrew( rcScreen, GetMouse()->m_pTmp2Image );
	if (screen_mode == EXCLUSIVE) {
		// copy background to screen
		HRESULT hresult = DDERR_SURFACELOST;
		int iSurfaceLostCnt = 0;
		/*
		while (hresult == DDERR_SURFACELOST && iSurfaceLostCnt < 1000) {
			hresult=m_pDDSPrimary->BltFast(ptTopLeft.x, ptTopLeft.y, m_pDDSScreen, rcScreen,
			DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY);
			if (hresult == DDERR_SURFACELOST) {
				HRESULT hResult2 = m_pDDSPrimary->Restore();
				if (hResult2 != DD_OK) {
					AfxMessageBox("Error Restoring Primary Surface");
					RestoreError( hResult2 );
				}
				hResult2 = m_pDDSScreen->Restore();
				if (hResult2 != DD_OK) {
					AfxMessageBox("Error Restoring Screen Surface");
					RestoreError( hResult2 );
				}
				iSurfaceLostCnt++;
			}
		}
		if (hresult != DD_OK) {
			AfxMessageBox("Error Blitting to screen");
			if (iSurfaceLostCnt == 1000) AfxMessageBox( "Repeated Surface Loss" );
			BltFastError( hresult );
			return 0;
		}
		*/

	} else { // windows
		// copy background to screen
		HRESULT hresult = DDERR_SURFACELOST;
		int iSurfaceLostCnt = 0;
		while (hresult == DDERR_SURFACELOST && iSurfaceLostCnt < 1000) {
			hresult=m_pDDSPrimary->BltFast(ptTopLeft.x, ptTopLeft.y, m_pDDSScreen, rcScreen,
			DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY);
			if (hresult == DDERR_SURFACELOST) {
				HRESULT hResult2 = m_pDDSPrimary->Restore();
				if (hResult2 != DD_OK) {
					AfxMessageBox("Error Restoring Primary Surface");
					RestoreError( hResult2 );
				}
				hResult2 = m_pDDSScreen->Restore();
				if (hResult2 != DD_OK) {
					AfxMessageBox("Error Restoring Screen Surface");
					RestoreError( hResult2 );
				}
				iSurfaceLostCnt++;
			}
		}
		if (hresult != DD_OK) {
			//AfxMessageBox("Error Blitting to screen");
			if (iSurfaceLostCnt == 1000) AfxMessageBox( "Repeated Surface Loss" );
			BltFastError( hresult );
			iRet = 0;
		}
	}

	// clear out drawn markers
	while (!m_DrawnItems.IsEmpty() ) {
		ObjectHolder *pOH = (ObjectHolder *) m_DrawnItems.RemoveHead();
		pOH->m_bDrawn = FALSE;
	}

	if (m_bOpenContainer) {
		m_pTempInventory->RedrawWindow();
		return 1;
	}

	return iRet;
}


int CMainFrame::DrawThumbnail( int iUpdate ) {

	int i = map_master->cell.x - map_master->tx;
	int j = map_master->cell.y - map_master->ty;
	if (i < 0) i += map_master->worldcellx;
	if (i >= map_master->worldcellx) i -= map_master->worldcellx;
	if (j < 0) j += map_master->worldcelly;
	if (j >= map_master->worldcelly) j -= map_master->worldcelly;
	app_assert( i >= 0 && i < map_master->wide && j >=0 && j < map_master->high );
	Land *pLand = map_master->cellarray[i][j].land;
	CPoint ptCellRel = m_ptMap - 
		CPoint( map_master->cell.x*CELLX, map_master->cell.y*CELLY );
	int iQuadrant;
	if (ptCellRel.x < CELLXHALF) {
		if (ptCellRel.y < CELLYHALF) iQuadrant = 0;
		else iQuadrant = 2;
	} else {
		if (ptCellRel.y < CELLYHALF) iQuadrant = 1;
		else iQuadrant = 3;
	}
	
	// save color value
	int iColorVal = pLand->GetThumbnailValue( map_master->m_pThumbnailMap->m_pDIB[0], i, j);
	map_master->SetThumbnailValue( i, j, 255 /*, iQuadrant*/ );
	DDSURFACEDESC ddsdDesc;
	ddsdDesc.dwSize = sizeof(DDSURFACEDESC);

	LPDDSURFACEVERSION pSurf = map_master->m_pThumbnailMap->m_pSurf[0].m_pDDSurface;

	/*
	if (pSurf->Lock( NULL, &ddsdDesc, DDLOCK_WAIT, NULL) != DD_OK) {
		pSurf->Restore();
		return 0;
	}
	map_master->m_pThumbnailMap->m_pDIB[0]->Blit((BYTE*)ddsdDesc.lpSurface, ddsdDesc.lPitch, 
		0, 0, map_master->m_pThumbnailMap->width, map_master->m_pThumbnailMap->height);
	if (pSurf->Unlock(NULL) != DD_OK) {
		pSurf->Restore();
		return 0;
	}
	*/
	map_master->m_pThumbnailMap->DirectDrawInit();
	CRect rcSrc(0, 0, map_master->m_pThumbnailMap->width, map_master->m_pThumbnailMap->height );

	HRESULT hresult = DDERR_SURFACELOST;
	int iSurfaceLostCnt = 0;		
	while (hresult == DDERR_SURFACELOST && iSurfaceLostCnt < 1000) {
		hresult=::GetPrimaryDDSurface()->BltFast(m_ptThumbnailTopLeft.x, m_ptThumbnailTopLeft.y,
			pSurf, rcSrc, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY);
		if (hresult == DDERR_SURFACELOST) {
			m_pDDSPrimary->Restore();
			pSurf->Restore();
			iSurfaceLostCnt++;
		}
	}
	if (hresult != DD_OK) {
		//AfxMessageBox("Error Blitting Thumbnail");
		if (iSurfaceLostCnt == 1000) AfxMessageBox( "Repeated Surface Loss" );
		BltFastError( hresult );
		return 0;
	}

	CRect rcThumb( m_ptThumbnailTopLeft, m_ptThumbnailTopLeft + CPoint(51*2,48*2));
	JustRedrew( rcThumb );

	// restore color value
	map_master->SetThumbnailValue( i, j, -1);

	return 1;

}


/*
		for (int iDiag=-3; iDiag <= 3; iDiag++) {
			{ // first go down and do side walls and pegs
				int iX = iDiag;
				for (int iY=-2; iY < iX; iY++) {
					ObjectHolder *pOH = NULL;
					if ((pOH = mm->cellarray[ptCell.x+iX][ptCell.y+iY].IsWallType( SIDE )) != NULL) {
						DrawObject( pOH, iX, iY );
						ObjectHolder *pOH2 = mm->cellarray[ptCell.x+iX][ptCell.y+iY+1].IsWallType( SIDE );
						if (iY+1 != iX) { // only do this check for ones that have already been drawn
							// redraw peg in x, y+1 and items in x-1, y+1
							if ((pOH = mm->cellarray[ptCell.x+iX][ptCell.y+iY+1].IsWallType( PEG )) != NULL) {
								DrawObject( pOH, iX, iY+1 );
							}
							if (pOH2 == NULL) { // no wall blocking them, so redraw items
								SortedOHList &ploh = mm->cellarray[ptCell.x+iX-1][ptCell.y+iY+1].celllist;
								POSITION POS = ploh.GetHeadPosition();
								while (POS != NULL) {
									pOH = ploh.GetNext( POS );
									Object *pObj = (*pOH)();
									if (pObj->IsKindOf( RUNTIME_CLASS( FrontWall )) ||
										pObj->IsKindOf( RUNTIME_CLASS( SideWall )) ||
										pObj->IsKindOf( RUNTIME_CLASS( Peg ))) {
										// skip it... its already been drawn
									} else {
										DrawObject( pOH, iX, iY );
									}
								}
							}
						}
					}
					if ((pOH = mm->cellarray[ptCell.x+iX+1][ptCell.y+iY].IsWallType( PEG )) != NULL) {
						DrawObject( pOH, iX+1, iY );
					}
				}
			}
			{ // now go across and do front walls
				int iY = iDiag;
				for (int iX=-2; iX < iY; iX++) {
					ObjectHolder *pOH = NULL;
					if ((pOH = mm->cellarray[ptCell.x+iX][ptCell.y+iY].IsWallType( FRONT )) != NULL) {
						DrawObject( pOH, iX, iY );
						// redraw peg in x+1, y and items in x+1, y-1
						if ((pOH = mm->cellarray[ptCell.x+iX+1][ptCell.y+iY].IsWallType( PEG )) != NULL) {
							DrawObject( pOH, iX+1, iY );
						}
						ObjectHolder *pOH2 = mm->cellarray[ptCell.x+iX+1][ptCell.y+iY].IsWallType( FRONT );
						if (pOH2 == NULL) { // no wall blocking them, so redraw items
							SortedOHList &ploh = mm->cellarray[ptCell.x+iX+1][ptCell.y+iY-1].celllist;
							POSITION POS = ploh.GetHeadPosition();
							while (POS != NULL) {
								pOH = ploh.GetNext( POS );
								Object *pObj = (*pOH)();
								if (pObj->IsKindOf( RUNTIME_CLASS( FrontWall )) ||
									pObj->IsKindOf( RUNTIME_CLASS( SideWall )) ||
									pObj->IsKindOf( RUNTIME_CLASS( Peg ))) {
									// skip it... its already been drawn
								} else {
									DrawObject( pOH, iX, iY );
								}
							}
						}
					}
					if ((pOH = mm->cellarray[ptCell.x+iX][ptCell.y+iY+1].IsWallType( PEG )) != NULL) {
						DrawObject( pOH, iX, iY+1 );
					}
				}
			}
			{ // now do diagonal and pegs
				ObjectHolder *pOH = NULL;
				int iX = iDiag, iY = iDiag;
				if ((pOH = mm->cellarray[ptCell.x+iX][ptCell.y+iY].IsWallType( PEG )) != NULL) {
						DrawObject( pOH, iX, iY );
				}
			}

			// now go put everything else in in same order
			{ // first go down and do side walls and pegs
				int iX = iDiag;
				for (int iY=-2; iY < iX; iY++) {
					ObjectHolder *pOH = NULL, *pOHFront = NULL, *pOHSide = NULL;
					pOHFront = mm->cellarray[ptCell.x+iX][ptCell.y+iY].IsWallType( FRONT );
					pOHSide = mm->cellarray[ptCell.x+iX][ptCell.y+iY].IsWallType( SIDE );
					if (pOHFront != NULL) { // redraw the peg
						if ((pOH = mm->cellarray[ptCell.x+iX][ptCell.y+iY].IsWallType( PEG )) != NULL) {
							if (pOHSide == NULL) DrawObject( pOH, iX, iY );
						}
						DrawObject( pOHFront, iX, iY );
						if ((pOH = mm->cellarray[ptCell.x+iX+1][ptCell.y+iY].IsWallType( PEG )) != NULL) {
							DrawObject( pOH, iX+1, iY );
						}
						if (pOHSide == NULL) { //redraw stuff in sqaure back
							SortedOHList &ploh = mm->cellarray[ptCell.x+iX-1][ptCell.y+iY].celllist;
							POSITION POS = ploh.GetHeadPosition();
							while (POS != NULL) {
								pOH = ploh.GetNext( POS );
								Object *pObj = (*pOH)();
								if (pObj->IsKindOf( RUNTIME_CLASS( FrontWall )) ||
									pObj->IsKindOf( RUNTIME_CLASS( SideWall )) ||
									pObj->IsKindOf( RUNTIME_CLASS( Peg ))) {
									// skip it... its already been drawn
								} else {
									DrawObject( pOH, iX-1, iY );
								}
							}
						}
					}

					SortedOHList &ploh = mm->cellarray[ptCell.x+iX][ptCell.y+iY].celllist;
					POSITION POS = ploh.GetHeadPosition();
					while (POS != NULL) {
						pOH = ploh.GetNext( POS );
						Object *pObj = (*pOH)();
						if (pObj->IsKindOf( RUNTIME_CLASS( FrontWall )) ||
							pObj->IsKindOf( RUNTIME_CLASS( SideWall )) ||
							pObj->IsKindOf( RUNTIME_CLASS( Peg ))) {
							// skip it... its already been drawn
						} else {
							DrawObject( pOH, iX, iY );
						}
					}
				}
			}
			{ // now go across and everything else
				int iY = iDiag;
				for (int iX=-2; iX < iY; iX++) {
					ObjectHolder *pOH = NULL, *pOHFront = NULL, *pOHSide = NULL;
					pOHSide = mm->cellarray[ptCell.x+iX][ptCell.y+iY].IsWallType( SIDE );
					pOHFront = mm->cellarray[ptCell.x+iX][ptCell.y+iY].IsWallType( FRONT );
					if (pOHSide != NULL) { // redraw the peg
						if ((pOH = mm->cellarray[ptCell.x+iX][ptCell.y+iY].IsWallType( PEG )) != NULL) {
							if (pOHFront == NULL) DrawObject( pOH, iX, iY );
						}
						DrawObject( pOHSide, iX, iY );
						if ((pOH = mm->cellarray[ptCell.x+iX][ptCell.y+iY+1].IsWallType( PEG )) != NULL) {
							DrawObject( pOH, iX, iY+1 );
						}
						if (pOHFront == NULL) { //redraw stuff in sqaure up
							SortedOHList &ploh = mm->cellarray[ptCell.x+iX][ptCell.y+iY-1].celllist;
							POSITION POS = ploh.GetHeadPosition();
							while (POS != NULL) {
								pOH = ploh.GetNext( POS );
								Object *pObj = (*pOH)();
								if (pObj->IsKindOf( RUNTIME_CLASS( FrontWall )) ||
									pObj->IsKindOf( RUNTIME_CLASS( SideWall )) ||
									pObj->IsKindOf( RUNTIME_CLASS( Peg ))) {
									// skip it... its already been drawn
								} else {
									DrawObject( pOH, iX, iY-1 );
								}
							}
						}
					}

					SortedOHList &ploh = mm->cellarray[ptCell.x+iX][ptCell.y+iY].celllist;
					POSITION POS = ploh.GetHeadPosition();
					while (POS != NULL) {
						pOH = ploh.GetNext( POS );
						Object *pObj = (*pOH)();
						if (pObj->IsKindOf( RUNTIME_CLASS( FrontWall )) ||
							pObj->IsKindOf( RUNTIME_CLASS( SideWall )) ||
							pObj->IsKindOf( RUNTIME_CLASS( Peg ))) {
							// skip it... its already been drawn
						} else {
							DrawObject( pOH, iX, iY );
						}
					}
				}
			}
			{ // now do diagonal everything else
				{
					int iX = iDiag, iY = iDiag;
					SortedOHList &ploh = mm->cellarray[ptCell.x+iX][ptCell.y+iY].celllist;
					ObjectHolder *pOH = NULL, *pOHFront = NULL, *pOHSide = NULL;
					pOHFront = mm->cellarray[ptCell.x+iX][ptCell.y+iY].IsWallType( FRONT );
					pOHSide = mm->cellarray[ptCell.x+iX][ptCell.y+iY].IsWallType( SIDE );
					if (pOHFront != NULL || pOHSide != NULL ) { // redraw the peg
						if ((pOH = mm->cellarray[ptCell.x+iX][ptCell.y+iY].IsWallType( PEG )) != NULL) {
							DrawObject( pOH, iX, iY );
						}
					}
					if (pOHFront != NULL) {
						DrawObject( pOHFront, iX, iY );
					}
					if (pOHSide != NULL) {
						DrawObject( pOHSide, iX, iY );
					}
					if ((pOH = mm->cellarray[ptCell.x+iX][ptCell.y+iY+1].IsWallType( PEG )) != NULL) {
						DrawObject( pOH, iX, iY+1 );
					}
					if ((pOH = mm->cellarray[ptCell.x+iX+1][ptCell.y+iY].IsWallType( PEG )) != NULL) {
						DrawObject( pOH, iX+1, iY );
					}
					POSITION POS = ploh.GetHeadPosition();
					while (POS != NULL) {
						pOH = ploh.GetNext( POS );
						Object *pObj = (*pOH)();
						if (pObj->IsKindOf( RUNTIME_CLASS( FrontWall )) ||
							pObj->IsKindOf( RUNTIME_CLASS( SideWall )) ||
							pObj->IsKindOf( RUNTIME_CLASS( Peg ))) {
							// skip it... its already been drawn
						} else {
							DrawObject( pOH, iX, iY );
						}
					}
				}
			}
		}
	}
*/

/*
void CMainFrame::DrawItems( const int &iX, const int &iY, ObjectHolder *pFind ) {
	SortedOHList &ploh = map_master->cellarray[iX][iY].celllist;
	POSITION POS = ploh.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = ploh.GetNext( POS );
		Object *pObj = (*pOH)();
		if (pFind != NULL) {
			if (pOH == pFind) {
				pFind = NULL;  // all items after this in list will be drawn
			}
		}
		if (pFind == NULL) {
			if (pObj->IsKindOf( RUNTIME_CLASS( FrontWall )) ||
				pObj->IsKindOf( RUNTIME_CLASS( SideWall )) ||
				pObj->IsKindOf( RUNTIME_CLASS( Peg ))) {
				// skip it... 
			} else {
				Object *pObj = (*pOH)();
				int iDraw = 1;
				if ( pObj->Images > 1 ) {
					// search the top and left cells for the same object
					if (pOH->m_ptSplitBL.x != pOH->m_ptSplitBR.x) {
						if (pOH->m_ptSplitBR.x == iX) {
							DrawItems( iX-1, iY, pOH );
							iDraw = 0; // don't redraw this item
						}
						else { // clear out
							//POS = NULL;
						}
					}
					if (pOH->m_ptSplitTL.y != pOH->m_ptSplitBL.y) {
						if (pOH->m_ptSplitBL.y == iY) {
							DrawItems( iX, iY-1, pOH );
							iDraw = 0; // don't redraw this item
						}
						else { // clear out
							//POS = NULL;
						}
					}
				}
				if (iDraw) DrawObject( pOH, iX, iY );
			}
		}
	}
}

*/