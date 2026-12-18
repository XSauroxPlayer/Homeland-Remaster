// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include <math.h>
#include <direct.h>
#include "Homeland.h"

#include "MainFrm.h"
#include "afxwin.h"
#include "land.h"

#include "FileErrors.h"
#include "object.h"
#include "map.h"
#include "mapcell.h"
#include "member.h"
#include "Player.h"
#include "TalkWnd.h"
#include "Store.h"
#include "TradeWnd.h"
#include "StateButton.h"
#include "ListDragBox.h"
#include "Objects.h"
#include "Sign.h"
#include "Traps.h"
#include "Magic.h"
#include "BuildWorld.h"
#include "Walls.h"
#include "useable.h"
#include "land.h"
#include "MapCellEdit.h"
#include "Line.h"
#include "Inventory.h"
#include "Spells.h"
#include "DSound.h"
#include "Globals.h"
#include "Settings.h"
#include "DMouse.h"
#include "Potions.h"
#include "Scroll.h"
#include "PEvent.h"
#include "ControlPanel.h"
#include "StatusWnd.h"
#include "EquipWnd.h"
#include "CombatButtons.h"
#include "GroupControls.h"
#include "PlayerMove.h"
#include "Useables.h"
#include "Group.h"
#include "AviSurface.h"
#include "MagicProperties.h"
#include "HotKey.h"
#include "ListDragBox.h"
#include "Recycle.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainFrame


/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers

extern void BltFastError(const HRESULT &hresult);
static ObjectHolder DummyHolder;

// The T key: the party's active player walks to the nearest person on screen
// who has something to say, then they talk (ActOnTarget, as after a click).
void CMainFrame::TalkToNearest() {
	Player *pActive = m_pPlayer != NULL ? m_pPlayer : traveller;
	if (pActive == NULL || map_master == NULL) return;
	if (traveller != NULL && !traveller->m_Defenders.IsEmpty()) return;  // not in a fight
	MapMaster *mm = map_master;
	CPoint ptCell = mm->cell;
	if (ptCell.x < mm->tx) ptCell.x += mm->worldcellx;
	if (ptCell.y < mm->ty) ptCell.y += mm->worldcelly;
	ptCell.x -= mm->tx;
	ptCell.y -= mm->ty;
	// the cells on screen, as for Tab
	int iExtraX = mm->m_iExtraX + mm->m_iExtraY, iExtraY = mm->m_iExtraY;
	ObjectHolder *pBest = NULL;
	double dBest = 0;
	for (int iY = ptCell.y - 2 - iExtraY; iY <= ptCell.y + 3 + iExtraY; iY++) {
		for (int iX = ptCell.x - 3 - iExtraX; iX <= ptCell.x + 3 + iExtraX; iX++) {
			SortedOHList &ploh = mm->cellarray[iX][iY].celllist;
			for (POSITION POS = ploh.GetHeadPosition(); POS != NULL; ) {
				ObjectHolder *pOH = ploh.GetNext( POS );
				Object *pObj = (*pOH)();
				if (pObj == NULL || pObj->Type() != PLAYER || pObj->m_iHidden) continue;
				Player *p = (Player *) pObj;
				if (p->living <= 0 || p->hostile || p->control_player != 0
					|| GetPlayerNum( p ) != -1 || p->MessageNodeName == CString("HELLO")) continue;
				double dx = pOH->pos.x - pActive->pos.x, dy = pOH->pos.y - pActive->pos.y;
				double d = dx * dx + dy * dy;
				if (pBest == NULL || d < dBest) pBest = pOH, dBest = d;
			}
		}
	}
	if (pBest == NULL) {
		DisplayInfoText( "Nobody to talk to here." );
		return;
	}
	m_pTargetHolder = pBest;
	pActive->SetAsTarget( pBest );
	if (paused) OnPaused();
}

int CMainFrame::IsControlLocked() {
	if (m_bLoadOverride || m_bMajorSave || m_bMajorLoad) return 1;
	if (m_iImmobile) return 1;
	if (traveller == NULL) return 0;
	if (traveller->m_iFollowingNPC >= 0) return 1;

	return 0;
}

void CMainFrame::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (m_lpasMovie != NULL) {
		// Only stop it: the thread playing it (CMainFrame::PlayMovie) sees it stop
		// and deletes it. Deleting it here as well freed it twice.
		m_lpasMovie->Stop();
		return;
	}

	// remaster: keys moved in Homeland.ini [Keys] (Settings.h)
	nChar = RemapKey( nChar );
	if (nChar == 0) return;

	// remaster: the world map (RemasterMap.cpp); while it is up, the game waits for M or Escape
	extern bool RemasterMapIsOpen();
	extern void RemasterMapToggle( CMainFrame * );
	if (RemasterMapIsOpen()) {
		if (nChar == 'M' || nChar == VK_ESCAPE) RemasterMapToggle( this );
		return;
	}
	if (nChar == 'M') {
		if (!IsControlLocked() && !m_bTalking && !m_bDialog) RemasterMapToggle( this );
		return;
	}

	int lobyte = LOBYTE( nFlags );
	if (lobyte == 71 || lobyte == 72 || lobyte == 73 ||
		lobyte == 75 || lobyte == 77 ||
		lobyte == 79 || lobyte == 80 || lobyte == 81) {

		// numeric keypad overrides
		if (IsControlLocked()) return;
		/*
		int iSpeedUp = 0;
		if (nFlags & MK_SHIFT) {
			iSpeedUp = 1;
		}
		*/

		if (traveller!=NULL) {
			if (traveller->m_iStayInCell == 1) {
				traveller->m_iStayInCell = 0;
				traveller->m_cView = 'B';  // triggers player to stop following m_Path... thinks he's blocked
			}
			traveller->UnsetAsTarget();
			traveller->ClearPath();
		}

		//m_mouse = point;  // update saved mouse position
		if (GetMouse()->m_bTempCursor) {
			GetMouse()->UnsetTempCursor();
		}
		if (lobyte > 73) lobyte--;
		if (lobyte > 74) lobyte--;
		if (lobyte > 75) lobyte--;
		m_iNumeric = lobyte - 70;

		/*
		int iShift = GetKeyState( VK_SHIFT ) & 0xF0;
		TRACE("iShift %d %d\n", iShift, GetKeyState( VK_SHIFT ) );
		if (!iShift) {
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
		*/

		CFrameWnd::OnKeyDown(nChar, nRepCnt, nFlags);
		if (lb_down) return;
		lb_down = 1;
		/*
		for (int i=0; i<6; i++) {
			if (m_pWhichPlayer[i]!=NULL) m_pWhichPlayer[i]->UnsetAsTarget();
			if (m_pWhichPlayer[i]!=NULL) m_pWhichPlayer[i]->ClearPath();
		}
		*/
		m_iRunTime = 0;
		return;
	}
	if (nChar == VK_ESCAPE) {
		if (m_pInventory != NULL && m_pInventory->m_iLBClicked) {
			m_pInventory->m_iLBClicked = 0;
			paused = 0;
			CDMouse *pMouse = GetMouse();
			if (pMouse == NULL) return;
			if (!pMouse->m_bTempCursor) return;
			if (m_pUseOnTarget != NULL) return;
			pMouse->UnsetTempCursor();
			pMouse->m_pDownInWnd = NULL; 
		}

		if (m_bTalking) { // feed the ESC onward
			WPARAM wParam;
			LPARAM lParam;
			wParam = VK_ESCAPE;
			lParam = (LPARAM) nFlags;
			if (m_pTalkWnd != NULL) 
				m_pTalkWnd->PostMessage( WM_KEYDOWN, wParam, lParam );
			return;
		}
		if (m_bDialog) { // feed the ESC onward
			WPARAM wParam;
			LPARAM lParam;
			wParam = VK_ESCAPE;
			lParam = (LPARAM) nFlags;
			if (m_pDialog != NULL) 
				m_pDialog->PostMessage( WM_KEYDOWN, wParam, lParam );
			return;
		}
		if (m_bStatusing) { // feed the ESC onward
			WPARAM wParam;
			LPARAM lParam;
			wParam = VK_ESCAPE;
			lParam = (LPARAM) nFlags;
			if (m_pStatusWnd != NULL) 
				m_pStatusWnd->PostMessage( WM_KEYDOWN, wParam, lParam );
			return;
		}
		if (m_bEquiping) { // feed the ESC onward
			WPARAM wParam;
			LPARAM lParam;
			wParam = VK_ESCAPE;
			lParam = (LPARAM) nFlags;
			if (m_pEquipWnd != NULL) 
				m_pEquipWnd->PostMessage( WM_KEYDOWN, wParam, lParam );
			return;
		}
		if (m_bSkillsing) { // feed the ESC onward
			WPARAM wParam;
			LPARAM lParam;
			wParam = VK_ESCAPE;
			lParam = (LPARAM) nFlags;
			if (m_pSkillsWnd != NULL) 
				m_pSkillsWnd->PostMessage( WM_KEYDOWN, wParam, lParam );
			return;
		}
		if (m_bOpenContainer) { // feed the ESC onward
			WPARAM wParam;
			LPARAM lParam;
			wParam = VK_ESCAPE;
			lParam = (LPARAM) nFlags;
			if (m_pTempInventory != NULL) 
				m_pTempInventory->PostMessage( WM_KEYDOWN, wParam, lParam );
			return;
		}

		if (m_bTalking || m_bTrading || m_bFighting || m_bStatusing || m_bOpenContainer || m_bEquiping || m_bSkillsing ||
			m_pTempInventory!= NULL || traveller == NULL || traveller->m_iFollowingNPC!=-1)
			return;

		// release targetting
		if (m_iTargetMode == 1) {
			Target( paused = 0 );
			m_pUseOnTarget = NULL;
			m_pInfoWnd->SetText("");
			CDMouse *pMouse = GetMouse();
			if (pMouse != NULL) {
				pMouse->UnsetTempCursor();
			}
			return;
		}

		if (m_iNPCTalk || IsControlLocked()) { // cannot get out of conversations
			return;
		}

		// override targetting
		if (m_iTargetOverride) {
			OnPaused();
			return;
		}

		// bring up options screen
		m_iFullScreenSetup = 0;
		int iSave = 1;
		if (traveller != NULL) {
			POSITION POS = traveller->Parent->GetHeadPosition();
			while (POS != NULL) {
				Member *pMem = traveller->Parent->GetNext( POS );
				if (pMem->Type() == PLAYER) {
					Player *pPlayer = (Player *) pMem;
					if (!pPlayer->m_Defenders.IsEmpty()) iSave = 0;
				}
			}

			// no saving whilst flying... too hard
			if (traveller->m_pDriving != NULL && traveller->m_pDriving->Type() == PLAYER) iSave = 0; 
		}
		if (m_pMonGen != NULL) iSave = 0; // cannot save while in a monster generator fight

		CFrameWnd::OnKeyDown(nChar, nRepCnt, nFlags);
		if (!OnOptions( iSave )) {
			DestroyWindow();
			PostQuitMessage( 0 );
		}
		return;
	} else if (nChar == '\t') {
		if (IsControlLocked()) return;

		if (!paused) OnPaused();
		m_iTargetOverride = 1;

		MapMaster *mm = map_master;
		CObList AlreadyDone;
		// first get ptCell to be the correct entry in cellarray
		CPoint ptCell = mm->cell;
		if (ptCell.x < mm->tx) ptCell.x += mm->worldcellx;
		if (ptCell.y < mm->ty) ptCell.y += mm->worldcelly;
		ptCell.x -= mm->tx;
		ptCell.y -= mm->ty;

		// the same cells DrawPlayscreen draws
		int iExtraX = mm->m_iExtraX + mm->m_iExtraY, iExtraY = mm->m_iExtraY;
		m_iDrawXMin = ptCell.x - 3 - iExtraX;
		m_iDrawXMax = ptCell.x + 3 + iExtraX;
		m_iDrawYMin = ptCell.y - 2 - iExtraY;
		m_iDrawYMax = ptCell.y + 3 + iExtraY;
		int iDone = 0;
		ObjectHolder *pPresentHolder = NULL, *pNextHolder = NULL;
		for (int iY=m_iDrawYMin; iY<=m_iDrawYMax && !iDone; iY++) {
			for (int iX=m_iDrawXMin; iX<=m_iDrawXMax && !iDone; iX++) {
				SortedOHList &ploh = map_master->cellarray[iX][iY].celllist;
				POSITION POS = ploh.GetHeadPosition();
				while (POS != NULL) {
					ObjectHolder *pOH = ploh.GetNext( POS );
					if (AlreadyDone.Find( pOH )) continue; // already done it once
					Object *pObj = (*pOH)();
					int iHidden = pObj->m_iHidden && !build_mode;
					if (iHidden) continue;
					AlreadyDone.AddHead( pOH );
					if (traveller != NULL && !traveller->m_Defenders.IsEmpty()) {
						if (!traveller->m_Defenders.Find( pObj )) continue; // only defenders while in combat
					}
					if (pObj->CanInteract()) {
						if (pPresentHolder != NULL) {
							pNextHolder = pOH;
							POS = NULL;
							iDone = 1;
							continue;
						}
						if (m_pTargetHolder == NULL) {
							pNextHolder = pOH;
							POS = NULL;
							iDone = 1;
							continue;
						}
						//Clickables.AddHead( pOH );
						if (m_pTargetHolder == pOH) pPresentHolder = pOH;
						if (POS == NULL) { // end of the list
							//POSITION POS2 = Clickables.GetHeadPosition();
							//if (POS2 != NULL) { // grab the first one
							//	pNextHolder = (ObjectHolder *) Clickables.GetAt( POS2 );
							//}
						}
					}
				}
			}
		}
		
		m_pTargetHolder = pNextHolder;
		if (m_pTargetHolder == NULL) {
			OnPaused();  // unfreeze
		}

		if (m_pTargetHolder != NULL) {
			CString szLabel("");
			if (m_pTargetHolder == NULL) {
				m_pTargetHolder = NULL; // dummy statement for breakpoint
				//m_pInfoWnd->ClearAll();
			} else {
				Object *pObject = (*m_pTargetHolder)();
				szLabel = pObject->GetSpecialName();
				if (pObject->IsKindOf( RUNTIME_CLASS( Wall ) )) {
					szLabel = CString("Door");
				}
				if (pObject->Type() == PLAYER && GetPlayerNum( (Player *) pObject ) != -1 ) {
					CString szMore;
					Player *pPlayer = (Player *) pObject;
					szMore.Format( "\nHP: %d/%d", pPlayer->m_iHPRem, pPlayer->m_iHPTot );
					szLabel = szLabel + szMore;
					szMore.Format( "\nAlertness: %d", (int) pPlayer->m_dAlertness );
					szLabel = szLabel + szMore;
					if (pPlayer->m_bMagic) {
						szMore.Format( "\nMANA: %d/%d", pPlayer->magic->m_iRemMana, 
							pPlayer->magic->m_iTotMana );
						szLabel = szLabel + szMore;
					}
				}
			}
			m_pInfoWnd->SetText( szLabel );
		}

		/*
		if (!play_mode) return;
		switch (m_iWhichPlayer) {
		case 0:
			OnPlayer2();
			break;
		case 1:
			OnPlayer3();
			break;
		case 2:
			OnPlayer4();
			break;
		case 3:
			OnPlayer5();
			break;
		case 4:
			OnPlayer6();
			break;
		case 5:
			OnPlayer1();
			break;
		default:
			OnPlayer1();
			break;
		}
		*/
	} else if (nChar == 'X') {
		if (!m_iImmobile && m_pTargetHolder != NULL) {
			m_pPlayer->SetAsTarget( m_pTargetHolder );
			OnPaused();
		}
	}
	else if (nChar == 'T') {
		// remaster: walk to the nearest person on screen who talks, and talk (was the
		// editor's talk mode); trading starts from the talk, as with a click
		if (!IsControlLocked() && !m_iImmobile) TalkToNearest();
	}
	else if (nChar == 'J') {  // remaster: the quest journal
		if (!IsControlLocked()) OpenJournal();
	}
	else if (nChar == ' ' || nChar == 'P') { // space bar
		if (!m_iImmobile && m_pTargetHolder != NULL) {
			// found target for spell or use item 
			if (m_iTargetMode > 0 && m_pTargetHolder!=NULL) { 
				m_pPlayer->SetAsTarget( m_pTargetHolder );
				ActOnTarget( m_pPlayer );
				paused = 0;
				Target( 0 );
				SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
				return;
			}
			m_pPlayer->SetAsTarget( m_pTargetHolder );
			OnPaused();
		} else {
			if (m_pTargetHolder == NULL && m_iTargetMode > 0) {
				GetMouse()->UnsetTempCursor();
				Target( 0 );
			}
			OnPaused();
		}
	}
	else if (nChar == '\n' || nChar == '\r') {
		//OnPaused();
		m_iHoldFormation = !m_iHoldFormation;
	}
	else if (nChar == 'Q') {
		// equip
		if (m_pControlPanel != NULL) m_pControlPanel->SetWhich( 2 ); 
	}
	else if (nChar == 'I') {
		// items
		if (m_pControlPanel != NULL) m_pControlPanel->SetWhich( 0 ); 
		else OnItems();
	}
	else if (nChar == 'C') {
		// cast spell list
		if (m_pControlPanel != NULL) m_pControlPanel->SetWhich( 3 ); 
		else OnSpells();
	}
	else if (nChar == 'E') {
		// cast spell list
		if (m_pControlPanel != NULL) m_pControlPanel->SetWhich( 3, 2 ); 
		else OnSpells();
	}
	else if (nChar == 'A') {
		// cast spell list
		if (m_pControlPanel != NULL) m_pControlPanel->SetWhich( 3, 3 ); 
		else OnSpells();
	}
	else if (nChar == 'F') {
		// cast spell list
		if (m_pControlPanel != NULL) m_pControlPanel->SetWhich( 3, 1 ); 
		else OnSpells();
	}
	else if (nChar == 'W') {
		// cast spell list
		if (m_pControlPanel != NULL) m_pControlPanel->SetWhich( 3, 4 ); 
		else OnSpells();
	}
	else if (nChar == 'S') {
		// status
		if (m_pControlPanel != NULL) m_pControlPanel->SetWhich( 1 ); 
		else OnMore();
	}
	else if (nChar == 'K') {
		// skills
		if (m_pControlPanel != NULL) m_pControlPanel->SetWhich( 4 ); 
		else OnGroupOrder();
	}
	else if (nChar == '1' || nChar == '2' || nChar == '3' || nChar == '4') {
		int iWhich = nChar - '1';
		if (m_pWhichPlayer[iWhich] != NULL) {
			if (m_iTargetMode > 0) { 
				m_pTargetHolder = m_pWhichPlayer[iWhich]->m_pHolder;
				Player *pPlayer = m_pPlayer;
				if (m_pTargetUser != NULL) pPlayer = m_pTargetUser;
				pPlayer->SetAsTarget( m_pTargetHolder );
				ActOnTarget( pPlayer );
				paused = 0;
				Target( 0 );
				SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
				return;
			} else {
				switch (iWhich) {
				case 0:
					OnPlayer1();
					break;
				case 1:
					OnPlayer2();
					break;
				case 2:
					OnPlayer3();
					break;
				case 3:
					OnPlayer4();
					break;
				}
			}
		}
	} else if (nChar == '5' || nChar == '6' || nChar == '7' || nChar == '8' || nChar == '9' || nChar == '0' ) {
		// get right hot key
		int iWhich = nChar - '5';
		if (nChar == '0') iWhich = 5;

		// see if that HotKey is set
		int iSetting = 0;
		if (m_pInventory != NULL) {
			// m_iFocus should be set from OnMouseMove
			if (m_pInventory->m_iMode == CInventory::SPELLS) {
				if (m_pInventory->m_iFocus > -1 && m_pInventory->m_pItem[m_pInventory->m_iFocus] != NULL) {
					Spell *pSpell = (Spell *) m_pInventory->m_pItem[m_pInventory->m_iFocus];
					m_pHotKeys[iWhich].m_iPlayerNum = m_pPlayer->m_iPlayerNum;
					if (m_pHotKeys[iWhich].m_pSpell != NULL) 
						delete m_pHotKeys[iWhich].m_pSpell, m_pHotKeys[iWhich].m_pSpell = NULL;
					m_pHotKeys[iWhich].m_pSpell = (Spell *) pSpell->Duplicate();
					iSetting = 1;
				}
			}
		}
		if (!iSetting) { // it's already set, lets use it
			Player *pPlayer = FindPlayer( m_pHotKeys[iWhich].m_iPlayerNum );
			Spell *pSpell = m_pHotKeys[iWhich].m_pSpell;
			if (pPlayer == NULL) return;
			if (pPlayer->m_pMagicProp->m_iFrozen <= 0 && pPlayer->m_pMagicProp->m_iStoned <= 0)
				pSpell->Use( pPlayer );
		}


	} /*else if (nChar == 16) { // speed up
		for (int i=0; i<6; i++) {
			if (m_pWhichPlayer[i] != NULL) {
				m_pWhichPlayer[i]->m_iIgnoreEnemy = 1;
				m_pWhichPlayer[i]->SpeedUp();
			}
		}
	} */else if (nChar == 17) m_iCtrlDown = 1;
	else if (nChar == 113) { // F2.. lights
		if (m_iBuildEver) {
			m_iOverloadLights = !m_iOverloadLights;
			m_iMindSense = !m_iMindSense;
		}
	} else if ( m_iBuildEver && nChar == 114 && m_iCtrlDown) { // <Ctrl-F3> Invulnerability
		m_iInvulnerable = !m_iInvulnerable;
			/*
		if (m_iInvulnerable) { // draw it over inventory window
			CRect rcInvul( 0, 0, 32, 32 );
			HRESULT hresult;
			hresult = m_pDDSOffScreen->BltFast( 640-32-8-1, 480-32-8-1, 
				m_pCurImage[ 8 ]->m_pSurf[0].m_pDDSurface, 
				rcInvul, DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY );
			if (hresult != DD_OK) {
				AfxMessageBox("Error Blitting to offscreen surface");
				BltFastError( hresult );
				return;
			} 
		} else m_pInventory->RedrawWindow(); // erase it
		*/
	} else if (nChar == VK_F12 && m_bEditor) { // remaster: the world editor (Homeland.ini Editor=1)
		OnBuild();
	} else if (nChar == 'V') { // remaster: fast game speed on or off (Homeland.ini FastSpeed)
		if (m_iSpeedMult > 1) m_iSpeedMult = 1;
		else m_iSpeedMult = max( 2, min( 4, GetSetting( "FastSpeed" ) ) );
		DisplayInfoText( m_iSpeedMult > 1 ? "Fast speed" : "Normal speed" );
	} else if (nChar == 116) { // F5... quicksave
		if (CanSaveHere()) {
			m_iFullScreenSetup = 0;
			extern CString RemasterSaveDescription( CMainFrame *, const CString & );  // remaster: + place, date
			saved_games[ SLOT_QUICK ].description = RemasterSaveDescription( this, "QuickSave" );
			saved_games[ SLOT_QUICK ].saved = 1;
			m_bFirstCombat = FALSE;
			OnFileSaveGame( 10 );
			DDMessageBox("QuickSave completed.");
		} else { DDMessageBox("Cannot QuickSave here."); }
	} else if (nChar == 46 && IsBuildMode()) { // delete
		if (m_pTargetHolder != NULL) {
			ObjectHolder *pHolder = m_pTargetHolder;
			// remove from list & delete
			map_master->Remove( pHolder->pos, pHolder );
			Object *pObj = (*pHolder)();
			if (pObj->m_iKeyNum >= 0) {
				RemoveFromKeys( pObj );
			}
			if (pHolder == m_pTargetHolder) m_pTargetHolder = NULL;
			pHolder->ob->m_pHolder = NULL;
			delete (*pHolder)();
			delete pHolder;
		}
	}

	CFrameWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CMainFrame::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags) 
{

	/*
	if (nChar==16) { // slow down
		int iShift = GetKeyState( VK_SHIFT );
		if (!iShift) {
			for (int i=0; i<6; i++) {
				if (m_pWhichPlayer[i] != NULL) {
					m_pWhichPlayer[i]->m_iIgnoreEnemy = 0;
					m_pWhichPlayer[i]->SlowDown();
				}
			}
		}
	} else 
	*/
	if (nChar==17) m_iCtrlDown = 0;
	
	int lobyte = LOBYTE( nFlags );
	if (lobyte == 71 || lobyte == 72 || lobyte == 73 ||
		lobyte == 75 || lobyte == 77 ||
		lobyte == 79 || lobyte == 80 || lobyte == 81) {

		if (lobyte > 73) lobyte--;
		if (lobyte > 74) lobyte--;
		if (lobyte > 75) lobyte--;
		if (m_iNumeric == lobyte - 70) {
			if (IsControlLocked()) return;
			lb_down = 0;
			m_iNumeric = 0;
			m_iRunTime = 0;
		}
	}

	CFrameWnd::OnKeyUp(nChar, nRepCnt, nFlags);
}

void CMainFrame::SetMouseSelection(CPoint point) {

	// see if keyboard has control
	if (m_iTargetOverride) return;

	// get correct coordinates
	ClientToScreen( &point );
	if (!rcScreen.PtInRect( point )) {
		if (m_pTargetHolder != NULL) {
			m_pInfoWnd->SetText("");
		}
		m_pTargetHolder = NULL;
		return;
	}
	point = GetViewCoordinates( point );

	int dx = point.x - sw2, dy = point.y - sh2;
	CPoint3D p = m_ptMap + CPoint( dx + dy, dy );
	CPoint ptCell = map_master->SetCell( p );
	MapMaster &mm = *map_master;
	ptCell.x -= mm.tx;  ptCell.y -= mm.ty;
	if (ptCell.x < 0) ptCell.x += map_master->worldcellx;
	if (ptCell.x >= map_master->worldcellx) ptCell.x -= map_master->worldcellx;
	if (ptCell.y < 0) ptCell.y += map_master->worldcelly;
	if (ptCell.y >= map_master->worldcelly) ptCell.y -= map_master->worldcelly;

	ObjectHolder *pHolder = NULL;
	
	CPoint ptList[25];
	ptList[0].x = ptCell.x+2, ptList[0].y = ptCell.y+2;
	ptList[1].x = ptCell.x+1, ptList[1].y = ptCell.y+2;
	ptList[2].x = ptCell.x+2, ptList[2].y = ptCell.y+1;
	ptList[3].x = ptCell.x+0, ptList[3].y = ptCell.y+2;
	ptList[4].x = ptCell.x+1, ptList[4].y = ptCell.y+1;
	ptList[5].x = ptCell.x+2, ptList[5].y = ptCell.y+0;
	ptList[6].x = ptCell.x-1, ptList[6].y = ptCell.y+2;
	ptList[7].x = ptCell.x+0, ptList[7].y = ptCell.y+1;
	ptList[8].x = ptCell.x+1, ptList[8].y = ptCell.y+0;
	ptList[9].x = ptCell.x+2, ptList[9].y = ptCell.y+-1;
	ptList[10].x = ptCell.x-2, ptList[10].y = ptCell.y+2;
	ptList[11].x = ptCell.x-1, ptList[11].y = ptCell.y+1;
	ptList[12].x = ptCell.x+0, ptList[12].y = ptCell.y+0;
	ptList[13].x = ptCell.x+1, ptList[13].y = ptCell.y-1;
	ptList[14].x = ptCell.x+2, ptList[14].y = ptCell.y-2;
	ptList[15].x = ptCell.x-2, ptList[15].y = ptCell.y+1;
	ptList[16].x = ptCell.x-1, ptList[16].y = ptCell.y+0;
	ptList[17].x = ptCell.x+0, ptList[17].y = ptCell.y-1;
	ptList[18].x = ptCell.x+1, ptList[18].y = ptCell.y-2;
	ptList[19].x = ptCell.x-2, ptList[19].y = ptCell.y+0;
	ptList[20].x = ptCell.x-1, ptList[20].y = ptCell.y-1;
	ptList[21].x = ptCell.x+0, ptList[21].y = ptCell.y-2;
	ptList[22].x = ptCell.x-2, ptList[22].y = ptCell.y-1;
	ptList[23].x = ptCell.x-1, ptList[23].y = ptCell.y-2;
	ptList[24].x = ptCell.x-2, ptList[24].y = ptCell.y-2;

	for (int i=0; i<25 && pHolder==NULL; i++) {
		int iXCell = ptList[i].x, iYCell = ptList[i].y;

		if (iXCell < 0 || iXCell >= mm.wide || iYCell < 0 || iYCell >= mm.high ) continue;
		SortedOHList &ploh = mm.cellarray[iXCell][iYCell].celllist;
		POSITION POS = ploh.GetHeadPosition();
		while (POS != NULL && (pHolder == NULL || (pHolder!=NULL && pHolder->Type() == WALL)) ) {
			ObjectHolder *pTempHolder = ploh.GetNext( POS );
			CPoint3D offset = mm.Offset( pTempHolder->pos, p );
			CPoint3D p3D( offset.x, offset.y, offset.z /*pTempHolder->pos.z*/);
			Object *pObj = (*pTempHolder)();
			int iHidden = pObj->m_iHidden && !build_mode;
			if (!iHidden && (pObj->CanInteract() || (build_mode && pObj->moveable != 2))
				&& pObj->image->in( p3D/*offset*/, pObj->m_iWhichImageX, pObj->m_iWhichImageY )) {
				if (m_iTargetMode && !m_bFighting) {
					if (m_pUseOnTarget != NULL && 
						!m_pUseOnTarget->CanUseOn( pObj ) ) continue;
				}
				pHolder = pTempHolder;
			}
			if (pObj->Images > 1) {
				int iHidden = pObj->m_iHidden && !build_mode;
				if (!iHidden && pObj->obstacle->in( p3D, pObj->m_iWhichImageX, pObj->m_iWhichImageY )
					&& (pObj->CanInteract() || (build_mode && pObj->moveable != 2)) ) {
					if (m_iTargetMode && !m_bFighting) {
						if (m_pUseOnTarget != NULL && 
							!m_pUseOnTarget->CanUseOn( pObj ) ) continue;
					}
					pHolder = pTempHolder;
				}
			}
		}
	}

	if (pHolder == NULL) { // check for player in square (they move) 
		for (int i=0; i<25 && pHolder==NULL; i++) {
			int iXCell = ptList[i].x, iYCell = ptList[i].y;

			if (iXCell < 0 || iXCell >= mm.wide || iYCell < 0 || iYCell >= mm.high ) continue;
			SortedOHList &ploh = mm.cellarray[iXCell][iYCell].celllist;
			POSITION POS = ploh.GetHeadPosition();
			while (POS != NULL && pHolder == NULL) {
				ObjectHolder *pTempHolder = ploh.GetNext( POS );
				CPoint3D offset = mm.Offset( pTempHolder->pos, p );
				CPoint3D p3D( offset.x, offset.y, offset.z/*pTempHolder->pos.z*/);
				Object *pObj = (*pTempHolder)();
				int iHidden = pObj->m_iHidden && !build_mode;
				if (!iHidden && pObj->image->IsInSquare( p3D/*offset*/ ) && (pObj->CanInteract() || (build_mode && pObj->moveable != 2))) {
					if (m_iTargetMode && !m_bFighting) {
						if (m_pUseOnTarget != NULL && 
							!m_pUseOnTarget->CanUseOn( pObj ) ) continue;
					}
					pHolder = pTempHolder;
				}
			}
		}
	}

	if (m_iTargetMode && !m_bFighting) { // lets see if the mouse is over a target
		if (pHolder != NULL) { // object selected
			SetCursor( AfxGetApp()->LoadCursor( IDC_TARGET_ON ) );
		} else {
			SetCursor( AfxGetApp()->LoadCursor( IDC_TARGET_OFF ) );
			//if (m_pPlayer != NULL) m_pPlayer->m_pTargetHolder = NULL;
		}

	}

	// actually set the ultimate target holder
	ObjectHolder *pOldTargetHolder = m_pTargetHolder;
	m_pTargetHolder = pHolder;
	if (m_pTargetHolder != pOldTargetHolder) {
		CString szLabel("");
		if (m_pTargetHolder == NULL) {
			m_pTargetHolder = NULL; // dummy statement for breakpoint
			//m_pInfoWnd->ClearAll();
		} else {
			Object *pObject = (*m_pTargetHolder)();
			szLabel = pObject->GetSpecialName();
			if (pObject->IsKindOf( RUNTIME_CLASS( Wall ) )) {
				szLabel = CString("Door");
			}
			if (pObject->Type() == PLAYER && GetPlayerNum( (Player *) pObject ) != -1 ) {
				CString szMore;
				Player *pPlayer = (Player *) pObject;
				szMore.Format( "\nHP: %d/%d", pPlayer->m_iHPRem, pPlayer->m_iHPTot );
				szLabel = szLabel + szMore;
				szMore.Format( "\nAlertness: %d", (int) pPlayer->m_dAlertness );
				szLabel = szLabel + szMore;
				if (pPlayer->m_bMagic) {
					szMore.Format( "\nMANA: %d/%d", pPlayer->magic->m_iRemMana, 
						pPlayer->magic->m_iTotMana );
					szLabel = szLabel + szMore;
				}
			}
		}
		m_pInfoWnd->SetText( szLabel );
	}

}

void CMainFrame::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (!DMouseMove( nFlags )) return;

	m_iTargetOverride = 0;

	CRect rcScreen( 0, 0, g_iScreenW, g_iScreenH );
	if (!rcScreen.PtInRect( point )) return;
	SetFocus();

	if (!GetMouse()->m_bActive && screen_mode==WINDOWS) {
		GetMouse()->m_bActive = 1;
		CPoint ptCursor;
		::GetCursorPos( &ptCursor );
		GetMouse()->m_xPos = ptCursor.x;
		GetMouse()->m_yPos = ptCursor.y;
		GetMouse()->SyncAcquire();
		ShowCursor( FALSE );
		TRACE( "DirectInput Mouse\n" );
	}


	// quick check to be sure the game is running
	if (m_pDDSPrimary == NULL || m_bErase) return;
	
	if (m_pInventory != NULL) { // possibly update inventory window
		m_pInventory->ExternalMouseMove( nFlags, point );
/*
		if (m_pInventory->m_iFocus != -1) {
			int iOldFocus = m_pInventory->m_iFocus;
			m_pInventory->m_iFocus = -1; // set this to -1 first, so that no highlighting
			m_pInventory->DrawItem( iOldFocus );
			m_pInfoWnd->SetText("");
			m_pInfoWnd->RedrawWindow();
		}
*/
	}

	// update saved mouse position
	m_mouse = point;

	SetMouseSelection( point );

	// go thru player faces and test
	for (int i=0; i<4; i++) {
		if (m_pWhichPlayer[i] == NULL) continue;
		if (m_rcPlayers[i].PtInRect( point ) ) {
			m_CombatButtons[i]->SetHighlight( point );
			DrawFace( i, m_pPlayers[i]->m_iWhichSurf );
			m_CombatButtons[i]->Draw();
			JustRedrew( m_rcPlayers[i] );
		} else {
			if (m_CombatButtons[i]->m_iHighlight != -1) {
				m_CombatButtons[i]->m_iHighlight = -1;
				DrawFace( i, m_pPlayers[i]->m_iWhichSurf );
				m_CombatButtons[i]->Draw();
				JustRedrew( m_rcPlayers[i] );
			}
		}
	}

	/*
	if (m_bFighting) {
		OnMouseMoveFighting( nFlags, m_mouse );
		return;
	}
	*/

	//if (lb_down) m_mouse = point;  // update saved mouse position

	/*
	// possibly change mouse cursor
	if (pHolder == NULL || m_iTargetMode || pHolder->Type() != PLAYER) {
		if (m_nCursor != IDC_CURSOR) {
			m_nCursor = IDC_CURSOR;
			SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
		}
		return;
	}
	*/

	/*
	// talk or attack
	Player *pTarget = (Player *) (*pHolder)();
	if (pTarget->MessageNodeName != CString("HELLO")) {
		if (m_nCursor != IDC_TALK_ON) {
			m_nCursor = IDC_TALK_ON;
			SetCursor( AfxGetApp()->LoadCursor( IDC_TALK_ON ) );
		}
	} else {
		if (m_nCursor != IDC_SHORT_RANGE_ON) {
			m_nCursor = IDC_SHORT_RANGE_ON;
			SetCursor( AfxGetApp()->LoadCursor( IDC_SHORT_RANGE_ON ) );
		}
	}
	*/
}

CPoint CMainFrame::GetViewCoordinates(const CPoint &pt) {
	CPoint pRet( pt.x - ptTopLeft.x, pt.y - ptTopLeft.y);
	return pRet;
}

void CMainFrame::OnRButtonDown(UINT nFlags, CPoint point) 
{
	m_iTargetOverride = 0;
	if (IsControlLocked()) return;
	//TRACE("R-Button down\n");
	//if (m_pPlayer == NULL) return; // for build mode

	if (m_iTargetMode == 2) return; // lookin for target for spell casting

	if (m_iTargetMode == 1) return; // will do somethin' with it in RButtonUp

	if (!build_mode) {
		SetCapture();
		paused = 1;
		rb_down = 1;
	}

	if (build_mode && traveller == NULL) {
		SetCapture(); // Capture the mouse until button up

		//m_mouse = point;  // update saved mouse position
		lb_down = 1;
		m_iRunTime = 0;
	}
	return;

	CFrameWnd::OnRButtonDown(nFlags, point);
}

void CMainFrame::OnRButtonUp(UINT nFlags, CPoint point) 
{
	if (IsControlLocked()) return;
	CDMouse *pMouse = GetMouse();

	if (m_iTargetMode >= 2 ) {
		if (paused) paused = 0;
		ReleaseCapture();
		SetFocus();
		if (pMouse != NULL) {
			pMouse->UnsetTempCursor();
			if (pMouse != NULL) pMouse->m_iRClickNum = 1;
		}
		m_iTargetMode = 0;
		return; // looking for target for spellcasting
	}

	if (m_iTargetMode == 1) {
		Target( paused = 0 );
		m_pUseOnTarget = NULL;
		m_pInfoWnd->SetText("");
		CDMouse *pMouse = GetMouse();
		if (pMouse != NULL) {
			pMouse->UnsetTempCursor();
		}
		return;
	}

	// get correct coordinates
	CPoint ptSave = point;
	ClientToScreen( &point );
	point = GetViewCoordinates( point );

	if (GetCapture() == this && rb_down && !build_mode) {
		ReleaseCapture();
		rb_down = 0;
		paused = 0;
		ObjectHolder *pHolder = NULL, *pWallHolder = NULL;
		MapMaster &mm = *map_master;
 		int dx = point.x - sw2, dy = point.y - sh2;
		CPoint p = m_ptMap + CPoint( dx + dy, dy );
		pHolder = m_pTargetHolder;

		/*
		if (pHolder == NULL && !combat_mode) { 
			if (traveller != NULL) { // play mode
				// get correct coordinates
				if ( point.x > 0 && point.x < sw && point.y > 0 && point.y < sh) {
					traveller->m_ptStayInCell = map_master->SetCell( p );
					traveller->m_iStayInCell = 1;
				}

				// try Thumbnail
				CPoint ptThumbnail( ptSave.x - m_ptThumbnailTopLeft.x, ptSave.y - m_ptThumbnailTopLeft.y);
				if (ptThumbnail.x > 0 && ptThumbnail.x < 102 && ptThumbnail.y > 0 && ptThumbnail.y < 96) {
					traveller->m_ptStayInCell = CPoint( map_master->tx + ptThumbnail.x/2, map_master->ty + ptThumbnail.y/2 );
					traveller->m_iStayInCell = 1;
				}
			}

			return;  // no object selected	
		}
		*/

		if (pHolder == NULL && traveller!=NULL) {
			// get correct coordinates
			if ( point.x > 0 && point.x < sw && point.y > 0 && point.y < sh) {
				//int iDummy = 0;
				//traveller->SetPath( p, map_master, m_time, iDummy, NULL );
				DummyHolder.pos = CPoint3D(p.x,p.y,0);
				m_pPlayer->SetAsTarget( &DummyHolder );
				ActOnTarget( m_pPlayer );
				//traveller->m_ptStayInCell = map_master->SetCell( p );
				//traveller->m_iStayInCell = 1;
			}
			// try Thumbnail
			CPoint ptThumbnail( point.x - m_ptThumbnailTopLeft.x + 3, point.y - m_ptThumbnailTopLeft.y + 2);
			if (ptThumbnail.x > 0 && ptThumbnail.x < 102 && ptThumbnail.y > 0 && ptThumbnail.y < 96) {
				/*
				if (traveller!=NULL) {
					if (traveller->m_iStayInCell == 1) {
						traveller->m_iStayInCell = 0;
						traveller->m_cView = 'B';  // triggers player to stop following m_Path... thinks he's blocked
					}
				}

				for (int i=0; i<6; i++) {
					if (m_pWhichPlayer[i] != NULL) {
						m_pWhichPlayer[ i ]->UnsetAsTarget();
						m_pWhichPlayer[i]->ClearPath();
						m_pWhichPlayer[i]->m_iIgnoreEnemy = 1;
						m_pWhichPlayer[i]->SpeedUp();
					}
				}
				m_iRunTime = 0;
				*/

				CPoint3D ptThumb( (map_master->tx + ptThumbnail.x/2)*CELLX + CELLX/2, 
					(map_master->ty + ptThumbnail.y/2 + 1)*CELLY + CELLY/2, 0 );
				map_master->UpdatePos( ptThumb );
                if (map_master->IsKnown (ptThumb.x/CELLX, ptThumb.y/CELLY)) {
				  DummyHolder.pos = CPoint3D(ptThumb.x,ptThumb.y,0);
				  traveller->SetAsTarget( &DummyHolder );
				  ActOnTarget( m_pPlayer );
                }
			}
			return;
		}

		if (pHolder == NULL) return;

		if (pHolder->Type() == PLAYER ) {
			Player *pPlayer = (Player *) (*pHolder)();
			if (m_pPlayer != NULL && !m_pPlayer->m_Defenders.IsEmpty()) { // in combat

				// don't talk to people whilst in combat
				if ( pPlayer->MessageNodeName != CString("HELLO") || pPlayer->control_player ) return;

				// right click sets defender, unless you are STAYING and have no ranged weapon
				if (m_pPlayer->m_iStay == Player::STAY && m_pPlayer->m_pLongRange == NULL) {
					m_pPlayer->defender = pPlayer;
				} else {
					m_pPlayer->defender = pPlayer;
					//if (m_pPlayer->m_pLongRange != NULL) return;
				}
			}
		}

		if (m_pPlayer != NULL) {
			m_pPlayer->SetAsTarget( pHolder );
			ActOnTarget( m_pPlayer );
		}
		return;
	}

	if (!build_mode) return;

	if (traveller == NULL) {
		if (GetCapture() != this ) return;
		if (m_iTargetMode || m_bFighting) return;
		
		SetFocus();
		ReleaseCapture(); // Release Capture of the mouse
		//m_mouse = CPoint(-1, -1);  // update saved mouse position
		lb_down = 0;
		if (traveller != NULL && m_iSpeedUp) {
			traveller->FightingInfo();
		}
		m_iRunTime = 0;
		m_iSpeedUp = 0;
		SetDelTime(); // resets the delT
		return;
	} else {
		if (m_pTargetHolder == NULL) return;
		if (m_pTargetHolder->ob == NULL) return;

		int iRet = m_pTargetHolder->ob->Properties();
		//if (iRet) return iRet; // breaks out of Dos
	}

	/*
	// only change combat mode if there's a player playing
	if (m_pPlayer != NULL && !m_bOpenContainer) SetCombatMode( !combat_mode );

	// make sure we're in the view screen
	if (point.x < 0 || point.y < 0 || point.x > sw || point.y > sh ) {
		SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
		return;
	}
	*/


}

void CMainFrame::OnRButtonDblClk(UINT nFlags, CPoint point) 
{
	if (IsControlLocked()) return;
	if (m_iTargetMode == 2 ) return; // looking for target for spellcasting

	if (m_bFighting) {
		//OnRButtonDownFighting( nFlags, point );
		return;
	}
}


void CMainFrame::OnLButtonDown(UINT nFlags, CPoint point) 
{
	extern bool RemasterMapIsOpen();
	extern void RemasterMapToggle( CMainFrame * );
	if (RemasterMapIsOpen()) {  // remaster: a click closes the world map
		RemasterMapToggle( this );
		return;
	}
	m_iTargetOverride = 0;
	if (IsControlLocked()) return;
	/*
	if (m_bFighting) {
		OnLButtonDownFighting( nFlags, point );
		return;
	}
	*/

	// found target for spell or use item 
	if (m_iTargetMode > 0 && m_pTargetHolder!=NULL) { 
		Player *pPlayer = m_pPlayer;
		if (m_pTargetUser != NULL) pPlayer = m_pTargetUser;
		pPlayer->SetAsTarget( m_pTargetHolder );
		ActOnTarget( pPlayer );
		paused = 0;
		Target( 0 );
		SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
		return;
	}

	if (m_iTargetMode > 0 && m_pTargetHolder==NULL) {
		return;
	}

	// check on turning control over to a new player
	if (m_pTargetHolder != NULL && !build_mode) {
		Object *pObj = (*m_pTargetHolder)();
		if (pObj && pObj->IsKindOf( RUNTIME_CLASS( Player ) )) {
			Player *pPlayer = (Player *) pObj;
			if (pPlayer->control_player != 0) {
				SetPlayer( pPlayer );
				return;
			}
		}
	}

	if (m_rcFormation.PtInRect( point )) {
		m_iHoldFormation = !m_iHoldFormation;
	}

	// go thru player faces and test
	for (int i=0; i<4; i++) {
		CRect rcPlayerIcon( m_ptIcons[i].x, m_ptIcons[i].y, m_ptIcons[i].x+66, m_ptIcons[i].y+11 );
		if (m_pWhichPlayer[i] == NULL) continue;
		if (rcPlayerIcon.PtInRect( point )) {
			for (int j=0; j<6; j++) {
				CRect rcIcon( rcPlayerIcon.left+j*11, rcPlayerIcon.top, rcPlayerIcon.left+(j+1)*11, rcPlayerIcon.bottom);
				if (!rcIcon.PtInRect( point )) continue;
				switch( j ) {
				case 0:
					if (m_pWhichPlayer[i]->m_pMagicProp->m_iFireProt > 0) {
						m_pWhichPlayer[i]->KillSpellCastOn( Spell::PFF );
					}
					break;
				case 1:
					if (m_pWhichPlayer[i]->m_pMagicProp->m_iGrounded > 0) {
						m_pWhichPlayer[i]->KillSpellCastOn( Spell::GROUND );
					}
					break;
				case 2:
					if (m_pWhichPlayer[i]->m_pMagicProp->m_iStr > 0) {
						m_pWhichPlayer[i]->KillSpellCastOn( Spell::STR );
					}
					break;
				case 3:
					if (m_pWhichPlayer[i]->m_pMagicProp->m_iShockDamage > 0) {
						m_pWhichPlayer[i]->KillSpellCastOn( Spell::SHOCK );
					}
					break;
				case 4:
					if (m_pWhichPlayer[i]->m_pMagicProp->m_iLevitate > 0) {
						m_pWhichPlayer[i]->KillSpellCastOn( Spell::LEV );
					}
					break;
				case 5:
					if (m_pWhichPlayer[i]->m_pMagicProp->m_iDamageAbs > 0) {
						m_pWhichPlayer[i]->KillSpellCastOn( Spell::SKIN );
					}
					break;
				default:
					break;
				}
			}
		}
		else if (m_rcPlayers[i].PtInRect( point ) ) {
			int iHitCombatControl = m_CombatButtons[i]->LBDown( point );
			if (!iHitCombatControl)	SetPlayer( m_pWhichPlayer[i] );
			else {
				DrawFace( i, m_pPlayers[i]->m_iWhichSurf );
				m_CombatButtons[i]->Draw();
				JustRedrew( m_rcPlayers[i] );
				m_iBackgroundRedrawn = 1;
			}
		}
	}

	if (build_mode) { // drag & drop
		SetFocus();
		// get correct coordinates
		ClientToScreen( &point );
		point = GetViewCoordinates( point );

		// get box surrounding object
		CRect box;
		ObjectHolder *pHolder = m_pTargetHolder;
		MapMaster &mm = *map_master;

		if (pHolder != NULL) {

			Object *pObject = (*pHolder)();
			CPoint d = mm.Offset( m_ptMap, pHolder->pos);
			d.x -= d.y;
			CPoint p( sw2 + d.x - pObject->image->hotx , 
				  sh2 + d.y - pObject->image->hoty - pObject->image->hotz );

			CPoint offset = p + CPoint( pObject->image->hotx, pObject->image->hoty ) - point;
			// now for mouse
			box = CRect(p.x, p.y, p.x + (*pHolder)()->image->width,
				p.y + (*pHolder)()->image->height);	


			CRectTracker m_rect_tracker( box, CRectTracker::solidLine );

			ReleaseCapture();
			CWnd *cwnd0 = AfxGetMainWnd();
			int ret = m_rect_tracker.Track( this, point, FALSE, cwnd0 );
			if (!ret) return;

			CRect &m_rect = m_rect_tracker.m_rect;
			CPoint relpt = m_rect.TopLeft() - box.TopLeft() + point;
			ClientToScreen( &relpt );


			CWnd *pWnd = cwnd0->WindowFromPoint( relpt );
			if (pWnd == NULL) return;

			if( pWnd->IsKindOf( RUNTIME_CLASS( CListDragBox ) ) )
			{
				//if IsKindOf is true, then cast is all right
				CListDragBox* m_listbox = (CListDragBox *) pWnd;
				int iAmount;
				if (iAmount = m_listbox->CanAdd( pObject ) ) { //&& CanRemove( pObject )) {
					if ( m_listbox->Add( pObject, iAmount ) ) {
						mm.Remove( pHolder->pos, pHolder );
						delete pHolder;
						pObject->m_pHolder = NULL;
					}
				}
			} 
			else if( pWnd->IsKindOf( RUNTIME_CLASS( CMainFrame ) ) )
			{
				Player *pPlayer = NULL;
				for (int i=0; i<4; i++) {
					if ( m_rcPlayers[i].PtInRect( relpt ) ) {
						pPlayer = m_pWhichPlayer[i];
					}
				}
				if (pPlayer == NULL) {
					// map point back to view window
					//cwnd->ScreenToClient( &relpt );
					// make sure its in view window
					relpt -= ptTopLeft;
					CRect rView( 0, 0, sw, sh);
					if ( !rView.PtInRect( relpt ) ) return;

					// check if its ok  
					// put walls where the mouse is
					if (pObject->Type() == WALL) offset = CPoint(0,0); 

					CObList Ignore;  Ignore.AddHead( pObject );
					CPoint3D ptInsert = CPoint3D( relpt.x+offset.x, relpt.y+offset.y, 0 );
					int dy = ptInsert.y - sh2 ; //+ obj->image->hoty;
					int dx = ptInsert.x - sw2 + dy; // + obj->image->hotx;
					CPoint3D ptMap( dx + m_ptMap.x, dy + m_ptMap.y, 0 );
					//CPoint3D ptMap = ptInsert + pHolder->pos;
					int iConflict = 
						(map_master->GetCollisionPartner( pObject, ptMap, Ignore) != NULL);

					// remove it first
					int iRemove = 1;
					if (pObject->m_iBulkNum > 0 && pObject->m_bBulkable) iRemove = 0;
					CPoint ptSaveOldPosition = pHolder->pos;
					if (iRemove) {
						// remove from list
						mm.Remove( pHolder->pos, pHolder );
						// save pHolder for later
						delete pHolder;
					}

					// now add it;
					ObjectHolder *new_oh = Add( pObject, ptInsert );
					if (new_oh == NULL && build_mode) {
						// put old one back
						int dy = ptSaveOldPosition.y + sh2 ; //+ obj->image->hoty;
						int dx = ptSaveOldPosition.x + sw2 - ptSaveOldPosition.y + m_ptMap.y; // + obj->image->hotx;
						CPoint3D ptPos( dx - m_ptMap.x, dy - m_ptMap.y, 0 );

						new_oh = Add( pObject, ptPos );
						if (new_oh == NULL) 
							AfxMessageBox("Problems putting object back where it came from.\n  :(");
						return;
					}
					app_assert( new_oh != NULL );
					(*new_oh)()->m_pHolder = new_oh;
					if (new_oh->Type() == PLAYER) {
						Player *pl = (Player *) (*new_oh)();
						pl->pos = new_oh->pos;
					} 
				}

			}
			else if (build_mode) //if( cwnd->IsKindOf( RUNTIME_CLASS( CRecycle ) ) )
			{
				// remove from list & delete
				mm.Remove( pHolder->pos, pHolder );
				Object *pObj = (*pHolder)();
				if (pObj->m_iKeyNum >= 0) {
					RemoveFromKeys( pObj );
				}
				if (pHolder == m_pTargetHolder) m_pTargetHolder = NULL;
				pHolder->ob->m_pHolder = NULL;
				delete (*pHolder)();
				delete pHolder;
			}
			return; // if moved an object
		}
	}

	ClientToScreen( &point );
	if (!rcScreen.PtInRect( point )) return;
	point = GetViewCoordinates( point );

	// peek forward for lbuttonup messages
	MSG Msg;
	if (PeekMessage( &Msg, GetSafeHwnd(), WM_MOUSEFIRST, WM_MOUSELAST, PM_NOREMOVE )) {
		if (Msg.message == WM_LBUTTONUP) {
			return;
		}
	}

	if (!build_mode || (build_mode && traveller != NULL)) {
		SetCapture(); // Capture the mouse until button up

		int iSpeedUp = 0;
		if (nFlags & MK_SHIFT) {
			iSpeedUp = 1;
		}

		if (traveller!=NULL) {
			if (traveller->m_iStayInCell == 1) {
				traveller->m_iStayInCell = 0;
				traveller->m_cView = 'B';  // triggers player to stop following m_Path... thinks he's blocked
			}
			traveller->UnsetAsTarget();
			traveller->ClearPath();
		}

		//m_mouse = point;  // update saved mouse position
		if (GetMouse()->m_bTempCursor) {
			GetMouse()->UnsetTempCursor();
		}
		lb_down = 1;
		/*
		for (int i=0; i<6; i++) {
			if (m_pWhichPlayer[i]!=NULL) m_pWhichPlayer[i]->UnsetAsTarget();
			if (m_pWhichPlayer[i]!=NULL) m_pWhichPlayer[i]->ClearPath();
		}
		*/
		m_iRunTime = 0;
	}
	
	//CFrameWnd::OnRButtonDown(nFlags, point);
}

void CMainFrame::Mobilize( int iMobile ) {
	if (iMobile == 0) {
		SetFocus();
		ReleaseCapture(); // Release Capture of the mouse

		//m_mouse = CPoint(-1, -1);  // update saved mouse position
		lb_down = 0;
		if (traveller != NULL && m_iSpeedUp) {
			traveller->FightingInfo();
		}
		m_iRunTime = 0;
		m_iSpeedUp = 0;
		SetDelTime(); // resets the delT
	}

	m_iImmobile = !iMobile;
}

void CMainFrame::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (IsControlLocked()) return;
	for (int i=0; i<6; i++) {
		if (m_pWhichPlayer[i] != NULL) {
			m_pWhichPlayer[i]->m_iIgnoreEnemy = 0;
			m_pWhichPlayer[i]->SlowDown();
		}
	}

	if (m_iTargetMode || m_bFighting) return;
	
	SetFocus();
	ReleaseCapture(); // Release Capture of the mouse

	//m_mouse = CPoint(-1, -1);  // update saved mouse position
	lb_down = 0;
	if (traveller != NULL && m_iSpeedUp) {
		traveller->FightingInfo();
	}
	m_iRunTime = 0;
	m_iSpeedUp = 0;
	SetDelTime(); // resets the delT

	CFrameWnd::OnLButtonUp(nFlags, point);
}

void CMainFrame::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	if (IsControlLocked()) return;
	if (m_iTargetMode) return;
	if (m_bFighting) return;

	if (!build_mode || (build_mode && traveller != NULL)) {
		lb_down = 2;
		SetCapture(); // Capture the mouse until button up

		if (traveller!=NULL) {
			if (traveller->m_iStayInCell == 1) {
				traveller->m_iStayInCell = 0;
				traveller->m_cView = 'B';  // triggers player to stop following m_Path... thinks he's blocked
			}
		}

		for (int i=0; i<6; i++) {
			if (m_pWhichPlayer[i] != NULL) {
				m_pWhichPlayer[ i ]->UnsetAsTarget();
				m_pWhichPlayer[i]->ClearPath();
				m_pWhichPlayer[i]->m_iIgnoreEnemy = 1;
				m_pWhichPlayer[i]->SpeedUp();
			}
		}
		m_iRunTime = 0;

		return;
	}


	// get correct coordinates
	ClientToScreen( &point );
	CPoint ptSave = point;
	point = GetViewCoordinates( point );
	//if (!rcScreen.PtInRect( point )) return;

	// get box surrounding object
	CRect box;
    ObjectHolder *pHolder = NULL, *pWallHolder = NULL;
    MapMaster &mm = *map_master;
 	int dx = point.x - sw2, dy = point.y - sh2;
	CPoint p = m_ptMap + CPoint( dx + dy, dy );
	/*
	if (point.x > 0 && point.x < sw && point.y > 0 && point.y < sh) { 
		for (mm.First(); !mm && pHolder==NULL; mm++) {
			ObjectHolder *pTempHolder = mm();
			Object *pObj = (*pTempHolder)();
			CPoint offset = mm.Offset( pTempHolder->pos, p );
			CPoint3D p3D( offset.x, offset.y, pTempHolder->pos.z);
			if (pObj->image->in( p3D, pObj->m_iWhichImageX, pObj->m_iWhichImageY  ) ) {
				if (pObj->Type() == WALL) pWallHolder = pTempHolder;
				else pHolder = pTempHolder;
			}
			if (pObj->Images > 1) {
				if (pObj->obstacle->in( p3D, pObj->m_iWhichImageX, pObj->m_iWhichImageY ) ) {
					if (pObj->Type() == WALL) pWallHolder = pTempHolder;
					else pHolder = pTempHolder;
				}
			}
		}	



		// if we found only a wall
		if (pHolder == NULL & pWallHolder != NULL) pHolder = pWallHolder;

		if (pHolder == NULL) { // check for anything
			for (mm.First(); !mm; mm++) {
				ObjectHolder *pTempHolder = mm();
				CPoint offset = mm.Offset( pTempHolder->pos, p );
				CPoint3D p3D( offset.x, offset.y, pTempHolder->pos.z);
				Object *pObj = (*pTempHolder)();
				if (pObj->image->IsInSquare( p3D ) ) {
					pHolder = pTempHolder;
				}
				if (pHolder) 
					if ( (*pHolder)()->moveable==0 )
						if (!build_mode) pHolder = NULL;
				if (pHolder) 
					if ( (*pHolder)()->moveable==2 ) pHolder = NULL; // can never move background
			}
		}
	}
	*/
	pHolder = m_pTargetHolder;

	if (pHolder == NULL) { 
		if (build_mode) {
			// add item by double-clicking in build mode
			// see if there's something selected
			CBuildWorld *pBuild = (CBuildWorld *) m_pDialog;
			int iWhich = pBuild->m_PartList.GetCurSel();
			int iMaterial = pBuild->m_WallMaterial.GetCurSel();
			if (iMaterial == CB_ERR) { // really shouldn't be able to get here
				AfxMessageBox( "Which Material is Selected???" );
				return; 
			}

			if (iWhich != LB_ERR) {
				Object *pObject = (Object *) pBuild->m_PartList.GetItemData( iWhich );
				Object *pNewObject = pObject->Duplicate();
				if (pNewObject->Type() == WALL) {
					Wall *pWall = (Wall *) pNewObject;
					pWall->SetMaterial( iMaterial );
				}
				ptSave -= ptTopLeft;
				CRect rView( 0, 0, sw, sh);
				if ( rView.PtInRect( ptSave ) ) {
					if (Add( pNewObject, ptSave ) == NULL) {
						// it didn't work - probably a piece there already
						delete pNewObject;
					}
				}
			}
		} else if (traveller != NULL) { // play mode
			// get correct coordinates
			if ( point.x > 0 && point.x < sw && point.y > 0 && point.y < sh) {
				traveller->m_ptStayInCell = map_master->SetCell( p );
				traveller->m_iStayInCell = 1;
			}

			// try Thumbnail
			CPoint ptThumbnail( ptSave.x - m_ptThumbnailTopLeft.x, ptSave.y - m_ptThumbnailTopLeft.y);
			if (ptThumbnail.x > 0 && ptThumbnail.x < 102 && ptThumbnail.y > 0 && ptThumbnail.y < 96) {
				traveller->m_ptStayInCell = CPoint( map_master->tx + ptThumbnail.x/2, map_master->ty + ptThumbnail.y/2 );
				traveller->m_iStayInCell = 1;
				if (traveller->m_pDriving) {
					if (traveller->m_pDriving->Type() == PLAYER) { // a dragon is the only ridible player for now
						ObjectHolder *pOHDragon = traveller->m_pDriving->m_pHolder;
						Player *pDragon = (Player *) traveller->m_pDriving;
						pDragon->m_ptStayInCell = CPoint( map_master->tx + ptThumbnail.x/2, map_master->ty + ptThumbnail.y/2 );
						pDragon->m_iStayInCell = 1;
					}
				}
			}
		}

		CFrameWnd::OnLButtonDblClk(nFlags, point);
		return;  // no object selected	
	}

	if (pHolder == NULL) return;

	if (m_pPlayer != NULL) m_pPlayer->SetAsTarget( pHolder );
	ActOnTarget( m_pPlayer );
	if (paused) OnPaused();
	
	
	CFrameWnd::OnLButtonDblClk(nFlags, point);
}

int CMainFrame::ActOnTarget( Player *pActivePlayer, int iOverride ) {

	// do a quick override in combat to set a now default opponent
	if (pActivePlayer != NULL && pActivePlayer->m_pTargetHolder != NULL && m_iTargetMode < 2) {
		if (pActivePlayer->m_pTargetHolder->Type() == PLAYER) {
			Player *pPlayerTarget = (Player *) (*pActivePlayer->m_pTargetHolder)();
			if (pPlayerTarget->Parent != pActivePlayer->Parent) {
				if ( pPlayerTarget->living > 0 && 
					pPlayerTarget->MessageNodeName == CString("HELLO") &&
					!pPlayerTarget->control_player &&
					pActivePlayer->PType() != DEADLORD) {

					pActivePlayer->defender = pPlayerTarget;
					if (pActivePlayer->m_pOverride != NULL) delete pActivePlayer->m_pOverride;
					pActivePlayer->m_pOverride = new ObjectEvent(ObjectEvent::CAST_ATTACK, 0, 
						(Player *) pPlayerTarget, NULL);

					pActivePlayer->ActivateTarget();  // automatically unsets

					// clear out the path to get to the object cause he's already close enough
					pActivePlayer->ClearPath();

					return 1;
				}
			}
		}
	}

	/*
	if (m_bFighting) {
		ActOnTargetFighting(0, m_mouse) ;
		return 1;
	}
	*/

	ObjectHolder *pOH = NULL;
	Object *pObject = NULL;
	CPoint3D ptPos = m_ptMap;

	if (pActivePlayer == NULL) {
		pOH = m_pTargetHolder;
		app_assert( pOH != NULL );
		pObject = (*pOH)();
	} else {
		pOH = pActivePlayer->m_pTargetHolder;
		if (pOH == NULL ) return 0;
		pObject = (*pOH)();
		ptPos = pActivePlayer->pos;
	}

	// see if player is close enough
	if (m_iTargetMode < 2 && !build_mode && pActivePlayer != NULL && !iOverride) {
		int ret = 0;
		/*
		if (pObject != NULL && pObject->obstacle != NULL) {
			Image &im1 = *(ob->obstacle), &im2 = *(oh()->obstacle);
			CRect r1( im1.GetObstacleRect() );
			r1.OffsetRect( pos - CPoint( iCellx * CELLX, iCelly * CELLY ) );  
		}
		*/
		CPoint3D ptOffset = map_master->Offset( ptPos, pOH );
		// make adjustments for certain types
		if (pObject != NULL) {
			if (pObject->IsKindOf( RUNTIME_CLASS( FrontDoorBrick ) )) {
				if (ptOffset.x < -21) ptOffset.x += 21;
				else if (ptOffset.x < 21) ptOffset.x = 0;
				else ptOffset.x -= 21;
				if (ptOffset.y < -8) ptOffset.y += 8;
				else if (ptOffset.y < 8) ptOffset.y = 0;
				else ptOffset.y -= 8;
			}
			if (pObject->IsKindOf( RUNTIME_CLASS( SideDoorBrick ) )) {
				if (ptOffset.x < -11) ptOffset.x += 11;
				else if (ptOffset.x < 15) ptOffset.x = 0;
				else ptOffset.x -= 15;
				if (ptOffset.y < -19) ptOffset.y += 19;
				else if (ptOffset.y < 8) ptOffset.y = 0;
				else ptOffset.y -= 8;
			}
			if (pObject->Type() == MAST) {
				Mast *pMast = (Mast *) pObject;
				if (pMast->GetShip() != NULL && pMast->GetShip()->m_iOpen) {
					if (ptOffset.x > -100 && ptOffset.x < 100) ptOffset.x = 0;
					if (ptOffset.y > -20 && ptOffset.y < 20) ptOffset.y = 0;
				}
			}
			if (pObject->IsKindOf( RUNTIME_CLASS( Player ) )) {
				// take abs
				ptOffset.x = (ptOffset.x > 0) ? ptOffset.x : -ptOffset.x;
				ptOffset.y = (ptOffset.y > 0) ? ptOffset.y : -ptOffset.y;
				if (ptOffset.x > ptOffset.y) {
					ptOffset.x -= ((Player *) pObject)->m_iRadius;
					if (ptOffset.x < 0) ptOffset.x = 0;
				} else {
					ptOffset.y -= ((Player *) pObject)->m_iRadius;
					if (ptOffset.y < 0) ptOffset.y = 0;
				}
			}
		}
		long int iDistSqr = ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y;
		if (iDistSqr < 200) {
			if (pObject != NULL && pObject->Type() != PLAYER && iDistSqr > 1) { // players can act with stuff between them
				// see if path is clear
				MapMaster *pMapMaster = (MapMaster *) GetMapMaster();
				CPoint ptTarget = pOH->pos;
				if (ptTarget.x - ptPos.x >= pMapMaster->halfworldx) ptTarget.x -= pMapMaster->worldx;
				if (ptTarget.y - ptPos.y >= pMapMaster->halfworldy) ptTarget.y -= pMapMaster->worldy;
				if (ptTarget.x - ptPos.x < -pMapMaster->halfworldx) ptTarget.x += pMapMaster->worldx;
				if (ptTarget.y - ptPos.y < -pMapMaster->halfworldy) ptTarget.y += pMapMaster->worldy;

				Line line( ptPos, ptTarget );
				int iCnt = 0;
				int empty_space = 1;
				ObjectHolder *pOHCollide = NULL;
				int iDone = 0;
				while (!line.Done() && !iDone) {
					CPoint point = line.Iterate();
					CPoint3D p3D(point.x, point.y, 0);
					CObList Ignore;  //Ignore.AddHead( pObject );
					pOHCollide = map_master->GetCollisionPartner( pActivePlayer, p3D, Ignore, 1 );
					if (pOHCollide != NULL) {
						if (pOHCollide != pOH) empty_space = 0;
						else if (iCnt > 4) empty_space = 0;
						iDone = 1;
					}
					iCnt++;
				}

				if (!empty_space) {
					// not there yet, keep on
					ret = 2;
				}
			}
		} else {
			// see if you're about to hit the object
			MapMaster *pMapMaster = (MapMaster *) GetMapMaster();
			CPoint ptTarget = pOH->pos;
			if (ptTarget.x - ptPos.x >= pMapMaster->halfworldx) ptTarget.x -= pMapMaster->worldx;
			if (ptTarget.y - ptPos.y >= pMapMaster->halfworldy) ptTarget.y -= pMapMaster->worldy;
			if (ptTarget.x - ptPos.x < -pMapMaster->halfworldx) ptTarget.x += pMapMaster->worldx;
			if (ptTarget.y - ptPos.y < -pMapMaster->halfworldy) ptTarget.y += pMapMaster->worldy;

			Line line( ptPos, ptTarget );
			int iCnt = 0;
			int empty_space = 1;
			ObjectHolder *pOHCollide = NULL;
			int iDone = 0;
			CPoint point = line.Iterate();
			CPoint3D p3D(point.x, point.y, 0);
			CObList Ignore;  //Ignore.AddHead( pObject );
			pOHCollide = map_master->GetCollisionPartner( pActivePlayer, p3D, Ignore, 1 );

			if (pOHCollide != pOH) ret = 2;
		}

		if (ret == 2) {
			// if its a player, have him move closer too
			if (pObject != NULL &&
				pObject->IsKindOf( RUNTIME_CLASS( Player ) ) && !m_iNPCTalk) {
				Player *pOtherPlayer = (Player *) pObject;
				if (pOtherPlayer->living > 0 && pOtherPlayer->MessageNodeName != CString("HELLO")) {
					// ok, he's alive and wants to talk
					if (!(pOtherPlayer->m_pTargetHolder == pActivePlayer->m_pHolder)) {
						pOtherPlayer->SetAsTarget( pActivePlayer->m_pHolder );
					}
				}
				// check if the control player has changed targets
				if (pOtherPlayer->control_player != 0 && 
					pOtherPlayer->m_pTargetHolder != pActivePlayer->m_pHolder) {
					pActivePlayer->UnsetAsTarget();
					return 0;
				}
			}
			return ret;
		}
	}


	// ok, he's close enough

	if (m_pTargetUser && m_pTargetUser != pActivePlayer) {
		if (m_pTargetUser->m_pTargetHolder && 
			m_pTargetUser->m_pTargetHolder->ob == m_pUseOnTarget) {
			GetMouse()->UnsetTempCursor();
			Target( 0 );
		}
	}

	if (pObject == NULL) {
		pActivePlayer->UnsetAsTarget();
		for (int i=0; i<6; i++) {
			if (m_pWhichPlayer[i] != NULL) {
				m_pWhichPlayer[i]->m_iIgnoreEnemy = 0;
				m_pWhichPlayer[i]->SlowDown();
			}
		}

		// clear out the path to get to the object cause he's already close enough
		pActivePlayer->ClearPath();
		return 1;
	}

	if (pActivePlayer != NULL) {
		pActivePlayer->ActivateTarget();  // automatically unsets

		// clear out the path to get to the object cause he's already close enough
		pActivePlayer->ClearPath();
	}
	
	Object *pUseOnTarget = NULL;
	Player *pTargetUser = NULL;

	if (m_pUseOnTarget && m_pTargetUser && m_pTargetUser == pActivePlayer) {
		pUseOnTarget = m_pUseOnTarget;
		m_pUseOnTarget = NULL;
		pTargetUser = m_pTargetUser;
		m_pTargetUser = NULL;
	}

	if (pActivePlayer != NULL) { 
		if (!pActivePlayer->control_player) {
			if (pObject != NULL && pObject->Type() == PLAYER) {
				Player *pPlayer = (Player *) pObject;
				if (!pPlayer->control_player && !pObject->NPCInteract( pActivePlayer )) return 0;
			} else {
				if (pObject!=NULL && !pObject->NPCInteract( pActivePlayer )) return 0;
			}
		}
	}


	// if searching for a target for use of some item
	if (pUseOnTarget != NULL) {
		if (pUseOnTarget->UseOn( pTargetUser, pObject )) {
			delete pUseOnTarget;
		}
		CDMouse *pMouse = GetMouse();
		if (pMouse != NULL) {
			pMouse->UnsetTempCursor();
		}
		return 1;
	}

	/*
	if (m_iTargetMode == 2) { // spells
		pActivePlayer = m_pTargetUser;
		Spell *pSpell = (Spell *) m_pUseOnTarget->Duplicate();
		pActivePlayer->CastSpell( pSpell, pObject, 1 );
		m_pUseOnTarget = NULL;
		m_pTargetUser = NULL;
		return 1;
	}
	*/


	if (pObject->Type() == PLAYER) {
		Player *pTarget = (Player *) pObject;

		if (pActivePlayer != NULL && pActivePlayer->living > 0 && 
			(GetPlayerNum( pActivePlayer ) != -1 || m_iNPCTalk)) {
			if (pTarget->living < 1) {
				if (!pActivePlayer->IsInReach( map_master, pObject, pOH->pos, 10000 ) ) {
					pActivePlayer->SetAsTarget( pOH );
					//SetCursor( LoadCursor( NULL, IDC_NO ) );
					//MessageBeep( 0xFFFFFFFF );
					return 0;
				}

				if (pActivePlayer->PType() == DEADLORD && 
					(pTarget->PType() == SKELETON ||
					pTarget->PType() == MUMMY) &&
					pTarget->living > -10 ) return 0;

				if (m_pTempInventory != NULL) {
					delete m_pTempInventory, m_pTempInventory = NULL;
				}
				m_pInventory->SaveMode();
				m_pInventory->SetPlayer( m_pPlayer, 1 ); // force it to items
				m_pTempInventory = new CInventory( 1 );
				// if the player was manually set to dead, then the bag type probly didn't get changed
				pTarget->m_pBag->m_iBagType = CBag::DEAD;
				m_pTempInventory->SetInventory( pTarget->m_pBag );
				//CEquipWnd Equip( pTarget, this );
				//Equip.DoModal();
			} else if (pTarget->MessageNodeName != CString("HELLO") ||
				(pTarget->control_player != 0 && pActivePlayer->MessageNodeName != CString("HELLO"))) {
				/*
				if (!pActivePlayer->IsInReach( map_master, pObject, pOH->pos, 1000000, 1 ) ) {
					pActivePlayer->SetAsTarget( pOH );
					return 0;
				}
				*/
				// might have to switch active and target
				if (pTarget->control_player < 0) {
					Player *pTemp = pTarget;
					pTarget = pActivePlayer;
					pActivePlayer = pTemp;
				}

				if (pTarget->MessageNodeName==CString("HELLO")) {
					DDMessageBox( "No Response." );
					return 0;
				}
				m_iImmobile = 0; // remobilize player
				CTalkWnd *pTalk = new CTalkWnd( pActivePlayer, pTarget, this );
				m_iNPCTalk = 0;
				// since both players are heading toward each other, must tell other to stop

				pActivePlayer->UnsetAsTarget();
				pTarget->UnsetAsTarget();

				return -3;  // so that Do loop gets left
			} else /*if (trade_mode) {
				if (!pActivePlayer->IsInReach( map_master, pObject, pOH->pos, 1000000, 1 ) ) {
					SetCursor( LoadCursor( NULL, IDC_NO ) );
					MessageBeep( 0xFFFFFFFF );
					return 0;
				}
				if (pTarget->m_iStoreNum >= 0) {
					Shop( pTarget->m_iStoreNum );
				} else {
					char msg[80];
					sprintf( msg, "%s is not a store owner.", pTarget->GetSpecialName() );
					AfxMessageBox( msg );
				}
			} else if (attack_mode)*/ {
				if (!pActivePlayer->IsInReach( map_master, pObject, pOH->pos, 1000000 ) ) {
					pActivePlayer->SetAsTarget( pOH );
					return 0;
				}
				// get attacked group and pActivePlayer group
				Group *pGrp1 = pActivePlayer->Parent, *pGrp2 = pTarget->Parent;
				if (pGrp1 == NULL || pGrp2 == NULL) return 0;
				if (pGrp1 == pGrp2) return 0;

				pGrp1->SetHostile( 1, pGrp2 );
				pGrp2->SetHostile( 1, pGrp1 );
				pGrp1->Attack( pGrp2 );
			}
		}
	} else if ( pObject->Type() == STAIRS ) {
		Stairs *pStairs = (Stairs *) pObject;
		if (build_mode) {
			pStairs->Properties();
		} else if ( GetPlayerNum( pActivePlayer ) != -1) {
			if (pActivePlayer->Parent != NULL && pActivePlayer->Parent->m_pLeader != NULL 
				&& pActivePlayer->Parent->m_pLeader->m_pDriving != NULL) return 0;
			if (DDMessageBox(pStairs->GetMessage(), MB_YESNO) == IDYES) {
				CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
				Stairs *pStairs = (Stairs *) pObject;
				pMainFrame->SaveStairs( pStairs );
			}
		}
	} else if ( !build_mode && pObject->Type() == SCENERY && 
		(((Scenery *) pObject)->SType() == IDB_BED ||
		((Scenery *) pObject)->SType() == IDB_LEVER_2STATE)) {
		pObject->Use( pActivePlayer );
	} else if (pObject->moveable == 1 && !build_mode && pActivePlayer != NULL) {
		// pick it up
		int iAmount;
		if ((iAmount = pActivePlayer->CanAddItem( pObject )) > 0) {
			int iRemove = 1;
			if (iAmount < pObject->m_iBulkNum) {
				iRemove = 0;
				Object *pNewObject = pObject->Duplicate();
				pNewObject->m_iBulkNum = iAmount;
				pObject->m_iBulkNum -= iAmount;
				pObject = pNewObject;
			}

			pActivePlayer->AddItem( pObject );
			if (iRemove) {
				// remove from list & delete
				if (pOH == m_pTargetHolder) m_pTargetHolder = NULL; // so mouse isn't confused
				map_master->Remove( pOH->pos, pOH );
				pObject->m_pHolder = NULL;
				delete pOH;
			}
		} else if (iAmount < 0) {
			if (CInventory::m_pSoundNoRoom) CInventory::m_pSoundNoRoom->Play();
		}
		// update the list box if its had a member added or removed
		SetPlayer( );
		//ShowPlayerControls();
	} else {
		if (build_mode && pActivePlayer == NULL) {
			// alter characteristics of an object
			int iRet = pObject->Properties();
			//if (iRet) return iRet; // breaks out of Dos
			return -3;
		} else {
			int iRet = pObject->ReceiveSignal( -1, pActivePlayer );
			if (iRet == -3) return -3; // breaks out of Dos
		}
	}

	return 1;
}


void CMainFrame::Shop( const int &iStoreNum, Player *pPlayer ) {
	if (traveller == NULL) return;

	Store *pFound = NULL;

	POSITION pos = m_StoreList.GetHeadPosition();
	while (pos != NULL) {
		Store *pStore = (Store *) m_StoreList.GetNext( pos ) ;
		if (pStore->m_iStoreNum == iStoreNum) {
			pFound = pStore;
			break;
		}
	}
	if (pFound == NULL) return;

	// we found the store
	CTradeWnd *pTrade = new CTradeWnd( this, pFound, pPlayer, m_pPlayer );

}


void CMainFrame::Teleport( const CPoint &ptNewCell ) {
	app_assert( traveller != NULL );


	if (traveller->m_pDriving) {
		// pull the ship off the map
		Object *pShip = traveller->m_pDriving;
		app_assert( pShip->m_pHolder != NULL );
		map_master->Remove( pShip->m_pHolder->pos, pShip->m_pHolder );
	}

	// remaster: the party off the map first. Load() hands what stands in a cell to its land, and a
	// land left behind is saved and deleted with it: the party went with its land when the new place
	// was far away (a crash next). The loop below puts it back, at the new place.
	CObList Party;
	traveller->Parent->GetPlayers( Party );
	for (POSITION POS = Party.GetHeadPosition(); POS != NULL; ) {
		Player *pPlayer = (Player *) Party.GetNext( POS );
		pPlayer->m_pLand = NULL;
		if (pPlayer->m_pHolder != NULL) {
			map_master->Remove( pPlayer->m_pHolder->pos, pPlayer->m_pHolder );
			if (m_pTargetHolder == pPlayer->m_pHolder) m_pTargetHolder = NULL;
			delete pPlayer->m_pHolder, pPlayer->m_pHolder = NULL;
		}
	}

	// first move the game position
	CPoint3D ptNew( ptNewCell.x*CELLX+CELLXHALF, ptNewCell.y*CELLY+CELLYHALF, 0 );
	m_ptMap = ptNew;
	Load();
	for (POSITION POS = Party.GetHeadPosition(); POS != NULL; ) {  // Load() lists only what the lands hold
		Player *pPlayer = (Player *) Party.GetNext( POS );
		if (!pPlayer->m_bRandomEncounter) pPlayer->AddToPlayerArray( pPlayer->m_iPlayerNum );
	}
	map_master->UpdateOHList( m_ptMap );

	if (traveller->m_pDriving) {
		// add ship back in
		Object *pShip = traveller->m_pDriving;
		app_assert( pShip->m_pHolder != NULL );
		CObList Ignore;
		CPoint3D pt3D( m_ptMap.x, m_ptMap.y, 0 );
		map_master->Insert( pt3D, pShip->m_pHolder, Ignore );
	}

	int iRet = 1;

	Group *pGroup = traveller->Parent;

	// go thru and put the members in the map
	POSITION POS = pGroup->GetHeadPosition();
	int iNum = 0;
	while (POS != NULL) {
		Member *pMem = (Member *) pGroup->GetNext( POS );
		if (pMem->Type() == GROUP) iRet = PutInMap( (Group *) pMem, iNum ); // send groups into this loop
		else { // put players in map
			Player *pPlayer = (Player *) pMem;
			CPoint3D ptNewPos(m_ptMap.x, m_ptMap.y, 0);
			int iXMod = iNum % 3;
			int iYMod = iNum / 3;
			ptNewPos += CPoint( iXMod*20 + 10, iYMod*20 + 10 );
			if (pPlayer->m_pHolder == NULL) {
				pPlayer->m_pHolder = new ObjectHolder( pPlayer->pos, pPlayer );
			}
			int iSuccess = map_master->UpdateCell( pPlayer->pos, ptNewPos, pPlayer->m_pHolder );
			iNum++;
		}
	}


	m_ptMap = traveller->m_pHolder->pos;
	if (map_master->UpdateOHList( m_ptMap ) == -3) { // out of range
		Load();
		map_master->UpdateOHList( m_ptMap );
	}

	//int iSuccess = map_master->UpdateCell( traveller->pos, ptNew, traveller->m_pHolder );
	//if (!iOKMapPosition) {
	//	DDMessageBox( "Teleport Failed" );
	//}
	//pMainFrame->m_ptMap = ptNew;
	//pMainFrame->Load();
}

void CMainFrame::UnGroup() {
	app_assert( traveller != NULL );
	Group *pParent = traveller->Parent;

	if (m_pGroupTempStorage == NULL) m_pGroupTempStorage = new Group();
	m_pGroupTempStorage->m_bRandomEncounter = 1;  // for saving and loading members

	POSITION POS = pParent->GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = (Member *) pParent->GetNext( POS );
		app_assert( pMem->Type() == PLAYER );
		Player *pPlayer = (Player *) pMem;
		if (pPlayer == traveller) continue;
		pPlayer->m_iSleepLevel = -10; // put 'em to sleep
		pPlayer->control_player = 0;
		pPlayer->m_iInTempStorage = 1;

		if (pPlayer->m_pHolder != NULL) { // remove from map
			map_master->Remove( pPlayer->m_pHolder->pos, pPlayer->m_pHolder );
			delete pPlayer->m_pHolder, pPlayer->m_pHolder = NULL;
		}

		pParent->RemoveMember( pPlayer );
		m_pGroupTempStorage->AddMemberLast( pPlayer );
	}

	for (int i=1; i<6; i++) 
		m_pWhichPlayer[i] = NULL;

	m_pPlayer = traveller;

	// save player file
	Group *pGroup = traveller->Parent;
	//PullFromMap( pGroup );
	// write out player's group
	{
		CString filename = CString("players");

		try {
			CFile desc_file( filename, CFile::modeCreate | CFile::modeWrite );
			CArchive ar( &desc_file, CArchive::store );
			ar << pGroup;
			ar.Close();
			desc_file.Close();
		}
		catch( CFileException *e ) {
			FileError( e );
		}
	}

//	LinkPlayerControls(); // re-link players
	ShowPlayerControls(); // gotta re-show them too
	SetOffsetVectors();
}

void CMainFrame::ReGroup() {
	app_assert( traveller != NULL );
	Group *pParent = traveller->Parent;

	if (m_pGroupTempStorage == NULL) {
		DDMessageBox( "No Group to ReGroup");
		return;
	}

	POSITION POS = m_pGroupTempStorage->GetHeadPosition();
	int iWhichNum = 1;
	while (POS != NULL) {
		Member *pMem = (Member *) m_pGroupTempStorage->GetNext( POS );
		app_assert( pMem->Type() == PLAYER );
		Player *pPlayer = (Player *) pMem;
		if (pPlayer == traveller) continue;
		pPlayer->m_iSleepLevel = 0; // wake 'em up
		m_pGroupTempStorage->RemoveMember( pPlayer );
		pParent->AddMemberLast( pPlayer );
		if (pPlayer->m_pHolder == NULL) {
			pPlayer->m_pHolder = new ObjectHolder( pPlayer->pos, pPlayer );
		}
		pPlayer->control_player = iWhichNum;
		pPlayer->m_iInTempStorage = 0;
		m_pWhichPlayer[iWhichNum] = pPlayer; iWhichNum++;
	}

	if (m_pGroupTempStorage != NULL) delete m_pGroupTempStorage, m_pGroupTempStorage = NULL;

	// save player file
	Group *pGroup = traveller->Parent;
	//PullFromMap( pGroup );
	// write out player's group
	{
		CString filename = CString("players");

		try {
			CFile desc_file( filename, CFile::modeCreate | CFile::modeWrite );
			CArchive ar( &desc_file, CArchive::store );
			ar << pGroup;
			ar.Close();
			desc_file.Close();
		}
		catch( CFileException *e ) {
			FileError( e );
		}
	}

//	LinkPlayerControls(); // re-link players
	ShowPlayerControls(); // gotta re-show them too
	SetOffsetVectors();
}
