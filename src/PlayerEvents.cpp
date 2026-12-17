#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"
#include "Globals.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include <math.h>
#include <float.h>
//#include <limits>

#include "object.h"
#include "bitmap.h"


#include "useables.h"
#include "weapon.h"
#include "armour.h"
#include "member.h"
#include "pevent.h"
#include "player.h"
#include "magic.h"
#include "Spells.h"
#include "CombatDefs.h"
#include "PlayerImages.h"

#include "map.h"
#include "defs.h"
#include "AStar.h"
#include "Line.h"
#include "Objects.h"
#include "TalkWnd.h"
#include "PlayerMove.h"
#include "MapCell.h"
#include "LightSource.h"
#include "TimeOfDay.h"
#include "Manip.h"
#include "XFerWnd.h"
#include "Pevent.h"
#include "Walls.h"
#include "Keys.h"
#include "GameEvent.h"
#include "Group.h"
#include "combat.h"
#include "Dragon.h"
#include "Players.h"
#include "MagicProperties.h"

// view codes
// 'C' : clear
// 'B' : blocked
/*
int PlayerVisible( Player *pPlayer1, Player *pPlayer2, MapMaster *pMapMaster  ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pPlayer1 == pPlayer2) return 0;
	if (pPlayer1->living < 1) return 0;
	if (pPlayer2->living < 1) return 0;
	if (pPlayer2->m_iInactive == 1) return 0;
	if (pPlayer2->m_iAlertedAction == Player::NO_ACTION && !pPlayer2->m_iHostileByMagic) return 0;

	int iVisible = pMapMaster->WithinRangeScreen( pPlayer1->pos, pPlayer2->pos );
	int iInvisible = 0;
	if (pPlayer1->m_iInvisible) {
		Group *pGrp1 = pPlayer1->Parent, *pGrp2 = pPlayer2->Parent;

		if (pGrp1->IsInvisible() && !pGrp2->CanSeeInvisible()) iInvisible = 1;
	}

	if (iVisible) {
		CPoint ptCell1 = pMapMaster->SetCell( pPlayer1->pos );
		CPoint ptCell2 = pMapMaster->SetCell( pPlayer2->pos );
		CPoint ptDelCell = ptCell2 - ptCell1;

		CPoint ptStart( ptCell1.x-pMapMaster->tx, ptCell1.y-pMapMaster->ty );
		if (ptStart.x < 0) ptStart.x += pMapMaster->worldcellx;
		if (ptStart.y < 0) ptStart.y += pMapMaster->worldcelly;
		iVisible = pMapMaster->IsVisible( ptStart.x, ptStart.y, ptDelCell.x, ptDelCell.y );
	}

	if (iVisible && !iInvisible) {
		if (pPlayer1->m_bAttackRandoms) {
			Group *pGrp1 = pPlayer1->Parent, *pGrp2 = pPlayer2->Parent;
			if (pGrp1 == NULL || pGrp2 == NULL) return 0;
			if ( pGrp1 == pGrp2 ) return 0;
			pGrp1->SetHostile( 1, pGrp2 );
			pGrp2->SetHostile( 1, pGrp1 );
			pGrp1->Attack( pGrp2 );
			//pMainFrame->SetCombatMode( 1 );
			return 1;
		}
		// should make sure the path is clear too
		if (pPlayer2->m_iAlertedAction == Player::ATTACK) {
			if (pPlayer2->hostile) return 0;
			Group *pGrp1 = pPlayer1->Parent, *pGrp2 = pPlayer2->Parent;
			if (pGrp1 == NULL || pGrp2 == NULL) return 0;
			if ( pGrp1 == pGrp2 ) return 0;
			//pPlayer2->m_iAlertedAction = Player::NO_ACTION;

			pGrp1->SetHostile( 1, pGrp2 );
			pGrp2->SetHostile( 1, pGrp1 );
			pGrp1->Attack( pGrp2 );
			return 1;
			//pMainFrame->SetCombatMode( 1 );
		} else if (pPlayer2->m_iAlertedAction == Player::TALK) {
			pPlayer2->SetAsTarget( pPlayer1->m_pHolder );
			pPlayer2->SpeedUp();
			pMainFrame->Mobilize( 0 );
			pMainFrame->m_iNPCTalk = 1;
			//pPlayer1->event_queue->Add( TALK, 0, pPlayer2 );
			pPlayer2->m_iAlertedAction = Player::NO_ACTION;
			return 1;
		} else if (pPlayer2->m_iHostileByMagic && !pPlayer2->hostile) {
			if (pPlayer1->Parent->IsUsingVisibleMagic()) { 
				Group *pGrp1 = pPlayer1->Parent, *pGrp2 = pPlayer2->Parent;
				if (pGrp1 == NULL || pGrp2 == NULL) return 0;
				if ( pGrp1 == pGrp2 ) return 0;
				pGrp1->SetHostile( 1, pGrp2 );
				pGrp2->SetHostile( 1, pGrp1 );
				pGrp1->Attack( pGrp2 );
				DDMessageBox("The Legions of Light see your use of magic... and attack!");
				//pMainFrame->SetCombatMode( 1 );
				return 1;
			}
		}
	} else { // out of range
		if (pPlayer1->m_bAttackRandoms) {
			return 0;
		}
		if (pPlayer2->m_iAlertedAction == Player::ATTACK) {
			Group *pGrp1 = pPlayer1->Parent, *pGrp2 = pPlayer2->Parent;
			if (pGrp1 == NULL || pGrp2 == NULL) return 0;
			if ( pGrp1 == pGrp2 ) return 0;
			if (!pPlayer2->hostile) return 0;
			pPlayer2->hostile = 0;
			while (!pPlayer2->m_Defenders.IsEmpty()) {
				Player *pPlayer = (Player *) pPlayer2->m_Defenders.RemoveHead();
				POSITION POS = pPlayer->m_Defenders.Find( pPlayer2 );
				if (POS != NULL) pPlayer->m_Defenders.RemoveAt( POS );
				//pMainFrame->SetCombatMode( 0 );
			}
			return 1;
		}
	}

	return 0;
}
*/

int Player::IsPlayerVisible( Player *pPlayer ) {
	if (this == pPlayer) return 0;
	if (this->living < 1) return 0;
	if (pPlayer->living < 1) return 0;
	if (pPlayer->m_iInactive == 1) return 0;
	if (pPlayer->m_iAlertedAction == Player::NO_ACTION && !pPlayer->m_iHostileByMagic) return 0;

	CMainFrame *pMainFrame = GetMainFrame();
	MapMaster *pMapMaster = GetMapMaster();

	int iVisible = pMapMaster->WithinRangeScreen( this->pos, pPlayer->pos );
	/*
	int iInvisible = 0;
	if (this->m_pMagicProp->m_iInvisible) {
		Group *pGrp1 = this->Parent, *pGrp2 = pPlayer->Parent;

		if (pGrp1->IsInvisible() && !pGrp2->CanSeeInvisible()) iInvisible = 1;
	}
	*/

	if (iVisible) {
		CPoint ptCell1 = pMapMaster->SetCell( this->pos );
		CPoint ptCell2 = pMapMaster->SetCell( pPlayer->pos );
		CPoint ptDelCell = ptCell2 - ptCell1;

		CPoint ptStart( ptCell1.x-pMapMaster->tx, ptCell1.y-pMapMaster->ty );
		if (ptStart.x < 0) ptStart.x += pMapMaster->worldcellx;
		if (ptStart.y < 0) ptStart.y += pMapMaster->worldcelly;
		iVisible = pMapMaster->IsVisible( ptStart.x, ptStart.y, ptDelCell.x, ptDelCell.y );
	}

	if (iVisible && (m_pDriving != NULL || pPlayer->m_pDriving != NULL)) iVisible = 0;

	if (iVisible /*&& !iInvisible*/) {
		if (this->m_bAttackRandoms) {
			Group *pGrp1 = this->Parent, *pGrp2 = pPlayer->Parent;
			if (pGrp1 == NULL || pGrp2 == NULL) return 0;
			if ( pGrp1 == pGrp2 ) return 0;
			/*
			pGrp1->SetHostile( 1, pGrp2 );
			pGrp2->SetHostile( 1, pGrp1 );
			pGrp1->Attack( pGrp2 );
			*/
			//pMainFrame->SetCombatMode( 1 );
			return 2;
		}
		// should make sure the path is clear too
		if (pPlayer->m_iAlertedAction == Player::ATTACK) {
			//if (pPlayer->hostile) return 0;
			Group *pGrp1 = this->Parent, *pGrp2 = pPlayer->Parent;
			if (pGrp1 == NULL || pGrp2 == NULL) return 0;
			if ( pGrp1 == pGrp2 ) return 0;
			//pPlayer->m_iAlertedAction = Player::NO_ACTION;

			/*
			pGrp1->SetHostile( 1, pGrp2 );
			pGrp2->SetHostile( 1, pGrp1 );
			pGrp1->Attack( pGrp2 );
			*/
			return 2;
			//pMainFrame->SetCombatMode( 1 );
		} else if (pPlayer->m_iAlertedAction == Player::TALK) {
			pMainFrame->m_iNPCTalk = 0;
			pPlayer->SetAsTarget( this->m_pHolder );
			pPlayer->SpeedUp();
			pMainFrame->Mobilize( 0 );
			pMainFrame->m_iNPCTalk = 1;
			//this->event_queue->Add( TALK, 0, pPlayer );
			pPlayer->m_iAlertedAction = Player::NO_ACTION;
			return 1;
		} else if (pPlayer->m_iHostileByMagic && !pPlayer->hostile) {
			if (this->Parent->IsUsingVisibleMagic()) { 
				Group *pGrp1 = this->Parent, *pGrp2 = pPlayer->Parent;
				if (pGrp1 == NULL || pGrp2 == NULL) return 0;
				if ( pGrp1 == pGrp2 ) return 0;

				/*
				pGrp1->SetHostile( 1, pGrp2 );
				pGrp2->SetHostile( 1, pGrp1 );
				pGrp1->Attack( pGrp2 );
				*/
				DDMessageBox("The Legions of Light see your use of magic... and attack!");
				//pMainFrame->SetCombatMode( 1 );
				return 2;
			}
		}
	} else { // out of range
		if (this->m_bAttackRandoms) {
			return 0;
		}
		if (pPlayer->m_iAlertedAction == Player::ATTACK) {
			Group *pGrp1 = this->Parent, *pGrp2 = pPlayer->Parent;
			if (pGrp1 == NULL || pGrp2 == NULL) return 0;
			if ( pGrp1 == pGrp2 ) return 0;
			//if (!pPlayer->hostile) return 0;

			/*
			pPlayer->hostile = 0;
			while (!pPlayer->m_Defenders.IsEmpty()) {
				Player *pPlayer = (Player *) pPlayer->m_Defenders.RemoveHead();
				POSITION POS = pPlayer->m_Defenders.Find( pPlayer );
				if (POS != NULL) pPlayer->m_Defenders.RemoveAt( POS );
				//pMainFrame->SetCombatMode( 0 );
			}
			*/
			return 0;
		}
	}

	return 0;
}

/*
int ActivelySearch( Player *pPlayer, Group &grp, MapMaster *pMapMaster ) {
	POSITION POS = grp.GetHeadPosition();
	int iVisionChanged = 0;
	while (POS != NULL) {
		Member *pMem = (Member *) grp.GetNext( POS );
		if ( pMem->Type() == GROUP ) {
			Group *pGroup = (Group *) pMem;
			iVisionChanged += ActivelySearch( pPlayer, *pGroup, pMapMaster  );
		} else {
			Player *pPlayer2 = (Player *) pMem;
			iVisionChanged += PlayerVisible( pPlayer, pPlayer2, pMapMaster );
		}
	}
	return iVisionChanged;
}
*/

int Player::Do(unsigned long int time, MapMaster *map_master) { 
	//if (living < 1) return -1; 
	//if (image->whichx==5) image->whichx=4;

	if (m_iInactive) return 0;

	if (this == GetMainFrame()->traveller) {
		if (!m_Defenders.IsEmpty() || m_pTargetHolder==NULL) // slow down the clock
			GetMainFrame()->m_iDoubleTime = 0;
	}

	if (m_iDrivingNum != -1 && m_pDriving == NULL) {
		// find KeyStorage
		CObList &KeyList = GetMainFrame()->m_KeyList;
		KeyStorage *pKeyFound = NULL;
		POSITION POS = KeyList.GetHeadPosition();
		while (POS != NULL) {
			KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
			if (pKeyStorage->m_iKeyNum == m_iDrivingNum) {
				pKeyFound = pKeyStorage;
				POS = NULL;
			}
		}
		if (pKeyFound != NULL) { // found key
			CObList &Effected = pKeyFound->Attachments;
			POS = Effected.GetHeadPosition();
			while (POS != NULL) {
				Object *pEffected = (Object *) Effected.GetNext( POS );
				if (pEffected->m_iNPCInteract) pEffected->ReceiveSignal( 1, this );
				else { m_iDrivingNum = -1, m_pDriving = NULL; }
			}
		}
	}

	if (living > 0) {
		// set alertness
		int iAlertTime = m_iAlertTime;
		if (m_iRunning) iAlertTime /= 3;
		if (m_iAlertNext == 0) m_iAlertNext = time;
		else {
			unsigned long int iDT = (time - m_iAlertNext) / iAlertTime;
			if (iDT > 0) {
				UseAlertness( ((double) iDT)*0.1 );
				m_iAlertNext += iDT * iAlertTime;
			}
		}

		int iHPRegenTime = m_iHPRegenTime;
		if (m_dAlertness < 50 && m_pMagicProp->m_iPoison > 0) iHPRegenTime *= 2;
		if (m_dAlertness < 25 && m_pMagicProp->m_iPoison > 0) iHPRegenTime *= 10;
		int iPoisonTime = m_pMagicProp->m_iPoison / 10;
		if (m_pMagicProp->m_iPoison > 0) iHPRegenTime /= ( (iPoisonTime == 0) ? 1 : iPoisonTime );
		// remaster: regeneration (armour, the Regeneration spell) was shown but did nothing:
		// R% makes wounds close 1 + R/10 times as fast
		if (m_pMagicProp->m_iRegeneration > 0 && m_pMagicProp->m_iPoison <= 0)
			iHPRegenTime = iHPRegenTime * 10 / (10 + m_pMagicProp->m_iRegeneration);
		if (iHPRegenTime == 0) iHPRegenTime = 1;

		if (m_iHPRegenNext == 0) m_iHPRegenNext = time;
		else {
			unsigned long int iDT = (time - m_iHPRegenNext) / iHPRegenTime;
			if (iDT > 0) {
				if (m_pMagicProp->m_iPoison <= 0) { // normal regeneration
					m_iHPRem += iDT; 
					if (m_iHPRem > m_iHPTot) m_iHPRem = m_iHPTot;
				} else { // poinsoned... degeneration
					Hit( iDT, NON_MAGIC );
					//m_iHPRem -= iDT;
					//if (m_iHPRem < 1) Dead();
				}
				m_iHPRegenNext += iDT * iHPRegenTime;
			}
		}
	} else { // dead
		m_iMovementType = PlayerImages::DEAD;
	}

	if (m_bMagic && living > 0) {
		magic->Do( time, m_dAlertness );
	}

	if (m_iSleepLevel < -5) return 0; // asleep... do nothing

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	int iSqrDist = map_master->sqrdist_visual( pMainFrame->m_ptMap, pos );
	int iSaveMoveTime = move_time;
	if (iSqrDist > 1000000) { // far away... lets slow down
		move_time *= 10;
	}

	UINT dStoreHP = m_iHPRem;
	// grab from Finite State Machine if available

	int ret = 0;
	unsigned long true_time = 0;
	ObjectEvent Peek = event_queue->Peek();
	if (Peek.action == ObjectEvent::CHANGE_IMAGE && 
		(m_iMovementType == PlayerImages::STOP || m_iMovementType == PlayerImages::FIGIT )) {
		// this is to override default movements with mouse controls
		int iClearAll = 0;
		if (move->action == ObjectEvent::MOVE) {
			if (control_player > -1) move->action = ObjectEvent::NONE;
			iClearAll = 1;
		}
		if (m_iFollowingNPC > -1) {
			iClearAll = 1;
		}
		if (m_pTargetHolder != NULL) {
			iClearAll = 1;
		}
		if (control_player && pMainFrame->traveller->move->action == ObjectEvent::MOVE) {
			iClearAll = 1;
		}
		if (control_player && pMainFrame->traveller->m_pTargetHolder != NULL) {
			iClearAll = 1;
		}
		if (hostile) iClearAll = 1;
		if (actively_searching) {
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			if (pMainFrame->AllGroups->ActivelySearch( this ))
				iClearAll = 1;
			//ActivelySearch( this, *(pMainFrame->RandomEncounters), map_master ); // RandomEcounters is part of AllGroups now
		} else if (m_bAttackRandoms) {
			// check players enemy list for randoms following him.
			// or go through ActivelySearch
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			if (pMainFrame->AllGroups->ActivelySearch( this ))
				iClearAll = 1;
		}
		if (iClearAll) {
			event_queue->ClearAll( ObjectEvent::CHANGE_IMAGE );
			event_queue->Add();
		}
	}

	if (Peek.action == ObjectEvent::SPECIAL && event_queue->num == 1) {
		// add default action
		event_queue->Add();
	}

	while (event_queue->Next(time)) {
		ObjectEvent nextmove = event_queue->Get();
		true_time = max(true_time, nextmove.end_time) ;
		unsigned long ftime = (true_time > 0) ? true_time : time;

		if (living < 1 && nextmove.action!=ObjectEvent::CHANGE_IMAGE) ret = -1;
		else {

			switch(nextmove.action) { 
				case ObjectEvent::DELAY: 
					//if ( pNPCWrapper != NULL) ret = 1;
					event_queue->Add( ObjectEvent::NONE, time + nextmove.pos.x ); // override pos.x with time
					break; 
				case ObjectEvent::NONE: 
					//if ( pNPCWrapper != NULL) ret = 1;
					ret = FigureDo(ftime, map_master);
					if (ret == -3) {
						move_time = iSaveMoveTime;
						return -3; // return that Load() has occurred
					}
					break; 
				case ObjectEvent::MOVE:  
					ret = MoveDo(ftime, nextmove.pos, map_master);  
					if (ret == -3) {
						move_time = iSaveMoveTime;
						return -3; // return that Load() has occurred
					}
					break; 
				case ObjectEvent::NOTICE:
					ret = NoticeDo(ftime, nextmove.player, map_master);
					break;
				case ObjectEvent::CAST_ATTACK: 
					ret = CastAttack(ftime, nextmove.player, (Weapon *) nextmove.pObject); 
					break; 
				case ObjectEvent::RECEIVE_ATTACK:
					ret = DeliverAttack(nextmove.player, (Weapon *) nextmove.pObject);
					break;
				case ObjectEvent::CAST_SPELL: {
					Spell *pSpell = (Spell *) nextmove.pObject->Duplicate();
					app_assert( pSpell->IsKindOf( RUNTIME_CLASS( Spell ) ) );
					ret = CastSpell( pSpell, (Object *) nextmove.player, 0 );
					break;
											  }
				case ObjectEvent::SPECIAL:
					ret = SpecialEvent( ftime, nextmove.pos.x );
					break;
				case ObjectEvent::CHANGE_IMAGE: {
					PlayerImages *pPI = GetPlayerImages();
					/*
					if (control_player < 0 && living > 0 && 
						(m_iMovementType == PlayerImages::STOP || m_iMovementType == PlayerImages::FIGIT )) {
						ret = FigureDo(ftime, map_master);
					}
					*/
					if (pPI != NULL && pPI->m_iNumActions[m_iMovementType] > 0) {
						if (m_iMovementType == PlayerImages::MOVE || m_iMovementType == PlayerImages::RUN) break;
						int iImageNum = m_iImageNum + 1;
						if (iImageNum >= pPI->m_iNumActions[m_iMovementType]) {
							if (living > 0) ret = FigureDo( ftime, map_master );
							else ret = -1;
							if (PType() == DRAGON && m_iMovementType == PlayerImages::STOP) {
								((Dragon *) this)->WingSound();
							}
							if (PType() == DRAKE && m_iMovementType == PlayerImages::STOP) {
								((Drake *) this)->WingSound();
							}
						} else {
							m_iImageNum = iImageNum;
							event_queue->Add( ObjectEvent::CHANGE_IMAGE, true_time + m_iImageUpdateTime );
						}
					} else { // old style
						// I don't think this ever happens anymore...
						int iWhichx = -1, iWhichy = 0;
						GetImageNum( iWhichx, iWhichy );
						SetImageNum( iWhichx, ++iWhichy );
						if (iWhichy < 7) event_queue->Add( ObjectEvent::CHANGE_IMAGE, ftime + 50000 );
						if (iWhichy == 7 && m_bRandomEncounter) {
							move_time = iSaveMoveTime;
							return -2;
						}
					}
								   }
					break;
				case ObjectEvent::TALK: {
					Player *pPlayer = nextmove.player;

					CTalkWnd *pTalk = new CTalkWnd( this, pPlayer, AfxGetMainWnd() );

						   }
					break;
				default:  
					ret = FigureDo(ftime, map_master); 
					if (ret == -3) {
						move_time = iSaveMoveTime;
						return -3; // return that Load() has occurred
					}
					break; 
			} 
		}

		/*
		// See if there's any other moves to be added from ftime
		if (pNPCWrapper != NULL && event_queue->Empty()) {
			// if Finite State Machine, set next move based on view
			// 'S' - Stuck
			// 'O' - Out-of-range
			// 'I' - In-range
			// 'H' - Hit
			char m_cView = 'S';
			if (defender != NULL) {
				int dist_squared = map_master->sqrdist( defender->pos, pos );
				if (dist_squared > 100) m_cView = 'O';
				else m_cView = 'I';
			}
			if (ret == 0) m_cView = 'S';  // stuck
           
			// check if hit
			int hit_prob = int(float( dStoreHP - m_iHPRem ) / float(m_iHPTot) * 100.0);
			BOOL hit = (rand() % 100 < hit_prob ) ? TRUE : FALSE;
			if (hit) m_cView = 'H';

			// update move value
			pNPCWrapper->view = m_cView;
			pNPCWrapper->move = pNPCWrapper->Transition( m_cView );
			
			// add move based on this view
			Interpret( pNPCWrapper->move, ftime );
		}
		*/
	}
	if (event_queue->Empty()) {
		if (living <= 0) {
			m_iMovementType = PlayerImages::DEAD;
			PlayerImages *pPI = GetPlayerImages();
			if (pPI != NULL) 
				m_iImageNum = pPI->m_iNumActions[m_iMovementType]-1;
		}

		//if (pNPCWrapper == NULL) {
			int iWhichx = -1, iWhichy = 0;
			GetImageNum( iWhichx, iWhichy );
			if (PType() == GUARDIAN && living < 1) {
				return -4;
			}
			if (living < 1 && iWhichy < 7) event_queue->Add( ObjectEvent::CHANGE_IMAGE, time + 10000 );
			else if (living > 0) {
				PlayerImages *pPI = GetPlayerImages();
				if (pPI != NULL) {
					if (!pPI->SetImageAction( this, PlayerImages::STOP, time, 0 ))
						event_queue->Add(); // no STOP image, so add a default action
				} else event_queue->Add();
			}
		//}
	}

	move_time = iSaveMoveTime;
	return ret;
} 
 
int Player::AddMove(unsigned long true_time, CPoint p, unsigned long iMT) {
	int iMoveTime = (iMT > 0) ? iMT : move_time;
	double dMoveTime = (double) iMoveTime;
	if (m_iRunning) {
		double dRunFactor = m_dRunFactor;
		if (m_pDriving != NULL) {
			dRunFactor = 20.0;
		};

		dMoveTime /= dRunFactor;
	}
	iMoveTime = (int) dMoveTime;
	event_queue->Add(ObjectEvent::MOVE, true_time + iMoveTime, NULL, NULL, p);
	return 1;
}


int Player::FigureDo(unsigned long true_time, MapMaster *map_master) { 
	if (actively_searching) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		pMainFrame->AllGroups->ActivelySearch( this );
		//ActivelySearch( this, *(pMainFrame->RandomEncounters), map_master ); // RandomEcounters is part of AllGroups now
	} else if (m_bAttackRandoms) {
		// check players enemy list for randoms following him.
		// or go through ActivelySearch
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		//ActivelySearch( this, *(pMainFrame->RandomEncounters), map_master ); // RandomEcounters is part of AllGroups now
		pMainFrame->AllGroups->ActivelySearch( this );
	}

	return DefaultDo(true_time, map_master);
}


int Player::DefaultDo(unsigned long true_time, MapMaster *map_master) {

	//if (pNPCWrapper != NULL) return 1;
	// if player is incapacitated, don't do anything
	if (incapacitated) {
		//event_queue->Add( NONE, true_time + move_time );
		return 0;
	}

	if (m_pMagicProp->m_iFrozen > 0 || m_pMagicProp->m_iStoned > 0) {  // remaster: stone holds too
		AddMove( true_time, pos );
		return 1;
	}
	
	// this is to override default movements with mouse controls
	if (move->action == ObjectEvent::MOVE && control_player < 0 && m_iFollowingNPC < 0) {
		AddMove( true_time, move->pos );
		return 1;
	}

	int iMoveFast = 0;

	// do a check if the player is one of the controlled players, heading for a target
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	int iActOnTarget = 0;
	if (m_pTargetHolder != NULL) {
		m_iStayInCell = 0;
		// ok, Player is heading for a target... lets see if he's there yet
		iActOnTarget = pMainFrame->ActOnTarget( this );
	}

	if (iActOnTarget == -3) return -3; // resets Dos

	if ( m_iStayInCell > 1 ) { // for pausing in a position
		AddMove( true_time, pos );
		m_iStayInCell--;
		return 1;
	}
	
	// check if path already started 
	if (!m_Path && m_cView=='C') { 
		// not done with path (10 moves) and 'Clear'
		CPoint ptMoveTo = m_Path++;
		int iDelx = ptMoveTo.x - pos.x, iDely = ptMoveTo.y - pos.y;
		if (iDelx <= 2 && iDelx >= -2 && iDely <=2 && iDely >= -2) {
			AddMove( true_time, ptMoveTo, m_iCatchUpTime );
			return 1;
		} else {
			m_Path.Clear();
		}
	}

	// from above, if haven't reached the target && path not set
	if (iActOnTarget == 2) {
		SetPath( m_pTargetHolder->pos, map_master, true_time, iMoveFast, (*m_pTargetHolder)() );
		return 1;
	}

	iMoveFast = 0;
	// check if in combat mode
	if (hostile && m_pMagicProp->m_iCharmed <= 0) {
		// don't return if there's no combat occuring -- go on and follow the leader
		if (this->CombatDefaultDo( true_time, map_master )) return 1;
	} else if ( control_player < 0 ) {
		if (m_Defenders.IsEmpty()) {
			// combat is over
			defender = NULL;
			hostile = 0;
		}

		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (m_Defenders.IsEmpty() && pMainFrame->m_iUserSetAttack && !pMainFrame->attack_mode) 
			pMainFrame->m_iUserSetAttack = 0;
		iMoveFast = 1; // this will get reset in combat to zero (I hope)
	} else {
		defender = NULL; // need to clear this out
	}

	// this section is to find a position to move to
	SetPath( TargetPosition( iMoveFast ), map_master, true_time, 
		iMoveFast, Parent->m_pLeader );

	return 1;
}

int Player::IsCombatDone() {
	if (m_Defenders.IsEmpty()) {
		// combat is over
		CalculateLevels();
		//pMainFrame->SetCombatMode( 0 );
		if (m_pOverride != NULL) {
			delete m_pOverride;
			m_pOverride = NULL;
		}
		defender = NULL;
		hostile = 0;
		if (!control_player) SlowDown();

		return 1;
	}

	return 0;
}

int Player::CombatDefaultDo(unsigned long true_time, MapMaster *map_master) {
	m_iCatchUpTime = move_time;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (IsCombatDone()) return 0;

	// no movement if holding position
	int iHoldPosition = pMainFrame->m_iHoldFormation && pMainFrame->GetPlayerNum( this ) != -1;
	if (iHoldPosition) {
		// check if path already started 
		if (!m_Path && m_cView=='C') { 
			// not done with path (10 moves) and 'Clear'
			CPoint ptMoveTo = m_Path++;
			int iDelx = ptMoveTo.x - pos.x, iDely = ptMoveTo.y - pos.y;
			if (iDelx <= 2 && iDelx >= -2 && iDely <=2 && iDely >= -2) {
				AddMove( true_time, ptMoveTo, m_iCatchUpTime );
				return 1;
			} else {
				m_Path.Clear();
			}
		}
		int iMoveFast = 0;
		CPoint ptTarget = TargetPosition( iMoveFast );
		if (map_master->sqrdist( ptTarget, pos ) > 10) {
			if (SetPath( ptTarget, map_master, true_time, iMoveFast, Parent->m_pLeader ))
				return 1;
		}
	}


	int iMoveFast = 0; // used for SetPath
	int iOverrideWait = 0;

	// if the player has overridden, use the override
	if (m_pOverride) {
		switch( m_pOverride->action) {
		case ObjectEvent::CAST_ATTACK: {
			if (m_pOverride->player->living < 1) { // He's dead, Jim!
				defender = NULL;
				delete m_pOverride;
				m_pOverride = NULL; }
			else {
				defender = m_pOverride->player;
				if (m_pOverride->pObject == m_pShortRange && m_pShortRange != NULL)
					ShortRangeAttack( true_time, map_master );
				if (m_pOverride->pObject == m_pLongRange && m_pLongRange != NULL)
					LongRangeAttack( true_time, map_master );
				else { //pick one
					if (m_pLongRange == NULL) ShortRangeAttack( true_time, map_master );
					else {
						CPoint ptOffset = map_master->Offset( pos, defender->pos );
						long int iDistSqr = ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y;
						if (iDistSqr < SHORT_RANGE_DIST) ShortRangeAttack( true_time, map_master );
						else LongRangeAttack( true_time, map_master );
					}
				}
				return 1;
			}
						  }
			break;
		case ObjectEvent::MOVE: {
			int iMove = 0;
			CPoint3D ptOffset = map_master->Offset( pos, CPoint3D(m_pOverride->pos.x,m_pOverride->pos.y,0) );
			long int iDistSqr = ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y;
			if (iDistSqr < 10) { // he's reached his destination
				delete m_pOverride;
				m_pOverride = NULL;
			} else {
				SetPath( m_pOverride->pos, map_master, true_time, iMove, NULL, 1 );
				return 1;
			}
				   }
			break;
		case ObjectEvent::NONE: {
			iOverrideWait = 1;
				   }
			break;
		case ObjectEvent::CAST_SPELL: {
			Spell *pSpell = (Spell *) m_pOverride->pObject; //->Duplicate();
// mojo TODO get good angle to cast spell
            event_queue->Add(
				ObjectEvent::CAST_SPELL, 
				true_time+int(pSpell->m_iCastTime), 
				m_pOverride->player, 
				pSpell );
			delete m_pOverride;
			m_pOverride = NULL;
					}
			break;
		default: 
			app_assert( FALSE /*in case*/ );
		}
	}

	// see if enemy has a LR weapon or spells
	int iEnemyHasLRWeapon = 0;
	int iEnemyHasSpells = 0;

	// go thru defenders, and find which is closest
	POSITION POS = m_Defenders.GetHeadPosition();
	Player *pClosest = NULL;
	CPoint ptOffset;
	long int iDistSqrMin = INT_MAX;
	while (POS != NULL) {
		Player *pThisPlayer = (Player *) m_Defenders.GetNext( POS );
		if (pThisPlayer->living < 1) continue;
		if (pThisPlayer->m_pLongRange != NULL) iEnemyHasLRWeapon = 1;
		if (pThisPlayer->magic != NULL) iEnemyHasSpells = 1;
		ptOffset = map_master->Offset( pos, pThisPlayer->pos );
		long int iDistSqr = ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y;
		if (iDistSqr < iDistSqrMin) {
			iDistSqrMin = iDistSqr;
			pClosest = pThisPlayer;
		}
	}

	int iChooseTarget = 0;
	if (defender == NULL) { // no target chosen yet
		iChooseTarget = 1;
	} else { // target already chosen...
		if (defender->Type() == PLAYER) {
			Player *pDef = (Player *) defender;
			if (pDef->living < 1) iChooseTarget = 1;
		} 
		if (!iChooseTarget) {
			CPoint ptOffset = map_master->Offset( pos, defender->pos );
			long int iDistSqr = ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y;
			if (iDistSqrMin < SHORT_RANGE_DIST && iDistSqr >= SHORT_RANGE_DIST) iChooseTarget = 1;
		}
		if (!iChooseTarget && iHoldPosition) {
			CPoint ptOffset = map_master->Offset( pos, defender->pos );
			long int iDistSqr = ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y;
			if (iDistSqrMin < 15 && iDistSqr >= 15) iChooseTarget = 1;
		}
	}

	if (iChooseTarget) {
		defender = pClosest;
		if (m_iChasing && defender->Type() == PLAYER) {
			Player *pDef = (Player *) defender;
			m_iChasePlayerNum = pDef->m_iPlayerNum;
		}
	}

	if (m_iDodgeFoe) {
		// check if path already started 
		if (!m_Path && m_cView=='C') { 
			// not done with path (10 moves) and 'Clear'
			CPoint ptMoveTo = m_Path++;
			int iDelx = ptMoveTo.x - pos.x, iDely = ptMoveTo.y - pos.y;
			if (iDelx <= 2 && iDelx >= -2 && iDely <=2 && iDely >= -2) {
				AddMove( true_time, ptMoveTo, m_iCatchUpTime );
				return 1;
			} else {
				m_Path.Clear();
			}
		}

		if (!(::rand() % m_iDodgeFoe)) {
			CPoint ptOffset = map_master->Offset( pos, pClosest->pos );
			long int iDistSqr = ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y;
			if (iDistSqr <= SHORT_RANGE_DIST) { // dodge
				int iClear[4]; // 4 directions
				for (int i=0; i<4; i++) iClear[i] = 1;
				int iCount = 4;
				CPoint ptCell = map_master->SetCell( pos );
				if (map_master->CellCollision( CPoint( ptCell.x+1, ptCell.y), ptCell, 0 )) {
					iClear[0] = 0;
					iCount--;
				}
				if (map_master->CellCollision( CPoint( ptCell.x, ptCell.y+1), ptCell, 0 )) {
					iClear[1] = 0;
					iCount--;
				}
				if (map_master->CellCollision( CPoint( ptCell.x-1, ptCell.y), ptCell, 0 )) {
					iClear[2] = 0;
					iCount--;
				}
				if (map_master->CellCollision( CPoint( ptCell.x, ptCell.y-1), ptCell, 0 )) {
					iClear[3] = 0;
					iCount--;
				}

				if (iCount>1) {	// possibly eliminate closest direction
					int iDir;
					int iDx = (ptOffset.x > 0) ? ptOffset.x : -ptOffset.x;
					int iDy = (ptOffset.y > 0) ? ptOffset.y : -ptOffset.y;
					if (iDx < iDy) {
						if (ptOffset.x < 0) iDir = 2;
						else iDir = 0;
					} else {
						if (ptOffset.y < 0) iDir = 3;
						else iDir = 1;
					}
					if (iClear[iDir] == 1) {
						iClear[iDir] = 0;
						iCount--;
					}
				}

				if (iCount>1) {	// possibly eliminate closest direction
					int iDir;
					int iDx = (ptOffset.x > 0) ? ptOffset.x : -ptOffset.x;
					int iDy = (ptOffset.y > 0) ? ptOffset.y : -ptOffset.y;
					if (iDx < iDy) {
						if (ptOffset.y < 0) iDir = 3;
						else iDir = 1;
					} else {
						if (ptOffset.x < 0) iDir = 2;
						else iDir = 0;
					}
					if (iClear[iDir] == 1) {
						iClear[iDir] = 0;
						iCount--;
					}
				}

				if (iCount>0) {
					int iWhich0 = ::rand() % iCount;
					int iWhich1 = 0;
					for (int i=0; i<4; i++) {
						if (iClear[i] == 1) {
							if (iWhich0 == 0) iWhich1 = i;
							else iWhich0--;
						}
					}

					// set path to iWHich1 direction cell
					CPoint ptTarget = pos;
					switch( iWhich1 ) {
					case 0: // east
						ptTarget.x += CELLX;
						break;
					case 1: // south
						ptTarget.y += CELLY;
						break;
					case 2: // west
						ptTarget.x -= CELLX;
						break;
					case 3: // north
						ptTarget.y -= CELLY;
						break;
					}

					m_Path.Init( pos.x, pos.y, ptTarget.x, ptTarget.y, this, map_master, NULL, 1, 30 );
					if (!m_Path) {
						ptTarget = m_Path++;
						AddMove( true_time, ptTarget, m_iCatchUpTime );
						return 1;
					}
				}
			}
		}
	}

	int iUseShortRange = 0, iUseLongRange = 0, iUseSpell = 0;
	Spell *pWhichSpell = NULL;

	// if you have only short-range, then use it only if enemy has long-range
	if (iEnemyHasLRWeapon && (m_pLongRange == NULL || m_iRange==MELEE) ) iUseShortRange = 1;

	// if you have only short-range, then use it only if enemy has spells
	if (iEnemyHasSpells && (m_pLongRange == NULL || m_iRange==MELEE) ) iUseShortRange = 1;

	// if you're a bad guy w/o long-range, attack anyway... bad guys are like that
	if (m_pLongRange == NULL && Parent != pMainFrame->traveller->Parent) iUseShortRange = 1;

	// if the enemy has closed, use short-range
	if (iDistSqrMin < SHORT_RANGE_DIST && m_iRange!=RANGED) iUseShortRange = 1;
	// go to it a little if you've got no long-range weapon
	if (m_iCombatMethod == DEFENSIVE) {
		if (iDistSqrMin < SHORT_RANGE_DIST && (m_pLongRange == NULL || m_iRange==MELEE) ) iUseShortRange = 1;
	} else {
		if (/*iDistSqrMin < SHORT_RANGE_DIST &&*/ (m_pLongRange == NULL || m_iRange==MELEE) ) iUseShortRange = 1;
	}
		

	// if you have long-range weapon, use it
	if (((m_iRange!=MELEE) && m_pLongRange) || m_iRange==RANGED) iUseLongRange = 1;

	if (iOverrideWait==1) {
		// wait for enemy to close
		iUseLongRange = 0;
		iUseShortRange = 0;
		if (iDistSqrMin < 2000) iUseShortRange=1;
	}


	// unset if no weapons
	if (m_pShortRange == NULL) iUseShortRange = 0;
	if (m_pLongRange == NULL) iUseLongRange = 0;

	if (magic != NULL && !control_player && !m_pMagicProp->m_iConfused) {
		int iSum = ( iUseShortRange || iUseLongRange ) ? 100 : 0;
		CObList &Spells = magic->m_SpellsKnown;
		POSITION POS = Spells.GetHeadPosition();
		while (POS != NULL) {
			Spell *pSpell = (Spell *) Spells.GetNext( POS );
			app_assert( pSpell->IsKindOf( RUNTIME_CLASS( Spell ) ) );
			iSum += pSpell->GetCastingWeight( this );
		}

		int iRand = ::rand() % iSum;
		if (iRand < 100 && (iUseShortRange || iUseLongRange)) { // use a weapon
		} else {
			iUseSpell = 1;
			iSum = ( iUseShortRange || iUseLongRange ) ? 100 : 0;
			POSITION POS = Spells.GetHeadPosition();
			while (POS != NULL) {
				Spell *pSpell = (Spell *) Spells.GetNext( POS );
				iSum += pSpell->GetCastingWeight( this );
				if (iSum > iRand) {
					pWhichSpell = pSpell;
					POS = NULL;
				}
			}

		}
	}

	if (iUseSpell) { // use a spell
		PlayerImages *pPI = GetPlayerImages();
		if (pPI != NULL) 
			pPI->SetImageAction( this, PlayerImages::CAST, GetMainFrame()->m_time, 0 );
		Player *pTarget = NULL;
		if (pWhichSpell->Target() == Spell::FRIEND) {
			pTarget = this;
		} else if (pWhichSpell->Target() == Spell::ENEMY) {
			app_assert( defender != NULL );
			pTarget = (Player *) defender;
		} else {
			if (::rand()%2 && defender != NULL) pTarget = (Player *) defender;
			else pTarget = this;
		}
		int iTime = pWhichSpell->m_iCastTime;
		double dScal = 1.0 / (1.0 + m_dLevelM*0.15);  if (dScal < 0.25) dScal = 0.25;
		iTime = (int) ( ( (double) iTime ) * dScal );
		event_queue->Add(
			ObjectEvent::CAST_SPELL, GetMainFrame()->m_time+iTime, pTarget, pWhichSpell );
	} else if (iUseShortRange) { // use short-range
		m_iCombatAction = SHORT_RANGE;
		ShortRangeAttack( true_time, map_master );
	} else if (iUseLongRange) { // use long-range
		m_iCombatAction = LONG_RANGE;
		LongRangeAttack( true_time, map_master );
	} else { // wait
		m_iCombatAction = WAIT;
		AddMove( true_time, pos ); // move to current position... stay
	}

	return 1;

}

int Player::NoticeDo(unsigned long true_time, Player *pl, MapMaster *map_master) {
	return 1; 
} 
 

CPoint Player::TargetPosition( int &iMoveFast ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// if there's no leader, set leader position to current position
	if (Parent == NULL || Parent->m_pLeader == NULL) ptLeaderPos = pos;
	else ptLeaderPos = Parent->GetLeaderPosition( this );

	if (m_iFollowingNPC > -1) {
		// now find the player
		Player *pPlayer = (Player *) FindPlayer( m_iFollowingNPC );
		if (pPlayer != NULL) {
			ptLeaderPos = pPlayer->pos;
			switch( pPlayer->direction ) {
			case LEFT:
				ptLeaderPos += CPoint( 15, 0);
				break;
			case UPLEFT:
				ptLeaderPos += CPoint(10, 10);
				break;
			case UP:
				ptLeaderPos += CPoint(0, 15);
				break;
			case UPRIGHT:
				ptLeaderPos += CPoint(-10, 10);
				break;
			case RIGHT:
				ptLeaderPos += CPoint( -15, 0);
				break;
			case DOWNRIGHT:
				ptLeaderPos += CPoint(-10, -10);
				break;
			case DOWN:
				ptLeaderPos += CPoint(0, -15);
				break;
			case DOWNLEFT:
				ptLeaderPos += CPoint(10, -10);
				break;
			}
		}

	}

	if (m_iStayInCell || m_bAttackRandoms) {
		CPoint ptCurrentCell = pMainFrame->map_master->SetCell( pos );
		CPoint ptToCell;
		if (m_bAttackRandoms) ptToCell = m_ptCellGuard; // for guards
		else ptToCell = m_ptStayInCell;

		if (ptToCell != ptCurrentCell) {
			int iXlimit, iYlimit;
			float fDx, fDy;
			if ( ptToCell.x > ptCurrentCell.x) {
				iXlimit = pMainFrame->map_master->tx + pMainFrame->map_master->wide-1;
			} else {
				iXlimit = pMainFrame->map_master->tx;
			}
			int dx = ptToCell.x - ptCurrentCell.x;
			if (dx == 0) fDx = FLT_MAX;
			else fDx = float( iXlimit - ptCurrentCell.x) / float( dx );

			if ( ptToCell.y > ptCurrentCell.y) {
				iYlimit = pMainFrame->map_master->ty + pMainFrame->map_master->high-1;
			} else {
				iYlimit = pMainFrame->map_master->ty;
			}

			int dy = ptToCell.y - ptCurrentCell.y;
			if (dy == 0) fDy = FLT_MAX;
			else fDy = float( iYlimit - ptCurrentCell.y) / float( dy );
			
			if (fabs(fDx) < fabs(fDy)) {
				if (fabs(fDx) < 1.0) {
					ptToCell = CPoint( iXlimit,
						int( fDx * float( ptToCell.y - ptCurrentCell.y)) + ptCurrentCell.y);
				}
			} else {
				if (fabs(fDy) < 1.0) {
					ptToCell = CPoint( 
						int( fDy * float( ptToCell.x - ptCurrentCell.x)) + ptCurrentCell.x ,
						iYlimit );
				}
			}
		} else {
			if (m_iFollowingNPC == -2) { // leader has reached the target
				Player *pPlayer2 = (Player *) FindPlayer( m_iFollowingNPCTalk );
				if (pPlayer2 == NULL) {
					CTalkEvent *pEvent = new CTalkEvent( "NPCTalk", 0, -1, 
						m_iFollowingNPCTalk, m_szFollowingNPCTalkNode );
					pEvent->m_iOn = 1;
					pMainFrame->m_EventList.AddHead( pEvent );
				} else {
					pPlayer2->m_iAlertedAction = Player::TALK;
					pPlayer2->MessageNodeName = m_szFollowingNPCTalkNode;
				}
				m_iFollowingNPC = -1;
				GetMainFrame()->traveller->m_iFollowingNPC = -1;
			}
			// this will change the target position for NEXT time
			QuasiRandomMovement();
		}

		CPoint pt( ptToCell.x * CELLX + CELLXHALF/*+ ::rand()%CELLX*/, 
			ptToCell.y * CELLY + CELLYHALF/*+ ::rand()%CELLY*/ );
		return pt;
	} 

	int iWhich, iDir;
	CPoint Offset(0, 0);
	if (pMainFrame->IsOffset( this, iWhich, iDir)) 
		Offset = pMainFrame->GetOffsetVector( iWhich, iDir );

	//if (control_player != 0) iMoveFast = 1;
	if (Parent!=NULL && Parent->m_pLeader!=NULL) iMoveFast = 1;

	// don't really want to put position in a different cell if there's a wall between
	CPoint ptCell1 = pMainFrame->map_master->SetCell( ptLeaderPos );
	CPoint ptCell2 = pMainFrame->map_master->SetCell( ptLeaderPos + Offset );
	pMainFrame->map_master->MapToWorld( ptCell1 );
	pMainFrame->map_master->MapToWorld( ptCell2 );

	if (ptCell1 != ptCell2) {
		CPoint ptOffset = pMainFrame->map_master->CellOffset( ptCell1, ptCell2 );
		CPoint ptCell = ptCell1;
		if (ptCell.x < pMainFrame->map_master->tx) ptCell.x += pMainFrame->map_master->worldcellx;
		if (ptCell.y < pMainFrame->map_master->ty) ptCell.y += pMainFrame->map_master->worldcelly;
		int iX = ptCell.x - pMainFrame->map_master->tx, iY = ptCell.y - pMainFrame->map_master->ty;

		if (!pMainFrame->map_master->IsVisible( iX, iY, ptOffset.x, ptOffset.y )) 
			return ptLeaderPos;
	}

	// do a check if the player is getting skrunched up near water or mountains
	if (ptCell2.x < pMainFrame->map_master->tx) ptCell2.x += pMainFrame->map_master->worldcellx;
	if (ptCell2.y < pMainFrame->map_master->ty) ptCell2.y += pMainFrame->map_master->worldcelly;
	int iX = ptCell2.x - pMainFrame->map_master->tx, iY = ptCell2.y - pMainFrame->map_master->ty;
	if (iX < 0 || iX >= pMainFrame->map_master->wide || iY < 0 || iY >= pMainFrame->map_master->high)
		return ptLeaderPos;

	int iWhichImage = pMainFrame->map_master->cellarray[iX][iY].WhichImage();
	if (iWhichImage == MapCell::WATER || 
		iWhichImage == MapCell::HEAVY_MOUNTAIN ||
		iWhichImage == MapCell::ICE_MOUNTAIN ||
		iWhichImage == MapCell::CAVE ||
		iWhichImage == MapCell::SPACE ||
		iWhichImage == MapCell::LAVA ||
		iWhichImage == MapCell::LIGHT_MOUNTAIN ) {

		// what can I do that is an intelligent default here...
		
		return ptLeaderPos;
	}

	CPoint3D ptTarget( ptLeaderPos.x + Offset.x, ptLeaderPos.y + Offset.y, 0);
	ObjectHolder *pCrashHolder = NULL;
	CObList Ignore;
	if ( (pCrashHolder=pMainFrame->map_master->GetCollisionPartner( this, ptTarget, Ignore, 0)) ) { 
		return ptLeaderPos;
	}

	return ptLeaderPos + Offset;
}

int Player::SetPath( CPoint ptTarget, MapMaster *map_master, unsigned long true_time, 
					int &iMoveFast, Object *pIgnore, int iForce ) {
	if (m_ptStayInCell == CPoint( 0, 0 ) && !control_player) {
		QuasiRandomMovement();
	}

	if (m_iStayInCell == -2) {
		// see if he's in the correct cell
		CPoint ptCell = GetMapMaster()->SetCell( pos );
		if (ptCell.x == m_ptStayInCell.x && ptCell.y == m_ptStayInCell.y) {
			// get next cell
			if (m_MovesList.GetCount() == 0) { // done
				// umm, lets trigger an event I guess
				CMainFrame *pMainFrame = GetMainFrame();
				pMainFrame->m_iImmobile = 0; // remobilize player
				CTalkWnd *pTalk = new CTalkWnd( pMainFrame->traveller, this, pMainFrame );
				pMainFrame->m_iNPCTalk = 0;
				m_iStayInCell = 0;
			} else {
				PlayerMoveTo *pMove = (PlayerMoveTo *) m_MovesList.RemoveHead();
				m_ptStayInCell = CPoint( pMove->x, pMove->y );
			}
		}
	}

	moveto = ptTarget;
	int iSqrDist;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	// map it so relative coordinates are close
	if (ptTarget.x - pos.x >= map_master->halfworldx) ptTarget.x -= map_master->worldx;
	if (ptTarget.y - pos.y >= map_master->halfworldy) ptTarget.y -= map_master->worldy;
	if (ptTarget.x - pos.x < -map_master->halfworldx) ptTarget.x += map_master->worldx;
	if (ptTarget.y - pos.y < -map_master->halfworldy) ptTarget.y += map_master->worldy;
   

	m_iCatchUpTime = move_time;
	int iCompareDist = 10;
	if (m_iStayInCell < 0) iCompareDist = 100; // larger radius for whole cell kind of thing
	if (iForce & LAND_OBJECT) iCompareDist = 1;
	if ( (iSqrDist = map_master->sqrdist_visual( ptTarget, pos )) > iCompareDist ) {
		int iPathClear = 1;
		ObjectHolder *pCrashHolder = NULL;
		if (iSqrDist > 160000 || m_pDriving) {
			iPathClear = 0; // too far away
		} else {
			// first see if path is clear
			Line line( ptTarget, pos  );
			CObList Ignore;  
			if (pIgnore != NULL) Ignore.AddHead( pIgnore );
			while (!line.Done()) {
				CPoint point = line.Iterate();
				CPoint3D p3D(point.x, point.y, 0);
				if ( (pCrashHolder=map_master->GetCollisionPartner( this, p3D, Ignore, iForce & WATER_OBJECT)) ) { 
					iPathClear = 0;
					break;
				}
			}
		}
		if (pCrashHolder == m_Path.m_pCrashHolder && pCrashHolder != NULL) {
			// do nothing... it'll continue on original path
		} else if (!iPathClear) {
			// first find relevant cells
			CPoint3D ptCell(pos.x, pos.y, 0), ptCellTo( ptTarget.x, ptTarget.y, 0 );
			map_master->UpdatePos( ptCell );
			map_master->UpdatePos( ptCellTo );
			ptCell = map_master->SetCell( CPoint(ptCell.x, ptCell.y) );
			ptCellTo = map_master->SetCell( CPoint(ptCellTo.x, ptCellTo.y) );

			CPoint ptTo = ptTarget;
			if ( ptCell != ptCellTo) {

				Path pPath;
				int iClosedDoors = 1;
				if (m_pDriving && m_pDriving->Type() == TRAVERSABLE) iClosedDoors=2; // kludge for driving
				if (m_pDriving && m_pDriving->Type() == PLAYER) iClosedDoors=3; // kludge for driving
				pPath.Init( ptCell.x, ptCell.y, ptCellTo.x, ptCellTo.y, map_master, iClosedDoors );
			
				if (!pPath) {
					CPoint ptPos = pPath++;
					ptTo = map_master->CelltoMap( ptPos );
				} else {
					// pick a new target
					if (!QuasiRandomMovement()) {
						if (m_pTargetHolder != NULL && m_pTargetHolder->Type() == TRAVERSABLE) {
							ptTo = ptTarget;
						}
						else ptTo = pos; // sits still if fails
					}
				}
				if (iMoveFast) m_iCatchUpTime = move_time / pPath.GetLength();
				if (this == pMainFrame->traveller) {
					if (pPath.GetLength() > 4 && m_Defenders.IsEmpty()) // speed up the clock
						pMainFrame->m_iDoubleTime = 1;
					else 
						pMainFrame->m_iDoubleTime = 0;
				}
			}
			ptTarget = ptTo;

		} else {
			int iLength = (int) sqrt( (float) iSqrDist ) / 55;
			if (iLength < 1) iLength = 1;
			if (iMoveFast) m_iCatchUpTime = move_time / iLength;
		}

		int iNumMoves = 8 + ::rand() % 8;
		if (iMoveFast) iNumMoves += 20;
		if (m_pDriving) iNumMoves += 60;
		Object *pObject = defender;
		if (pObject == NULL && m_pTargetHolder != NULL) pObject = m_pTargetHolder->ob;
		m_Path.Init( pos.x, pos.y, ptTarget.x, ptTarget.y, this, map_master, pObject, 1, iNumMoves );
		if (!m_Path) ptTarget = m_Path++;
		else {
			if (m_pTargetHolder == NULL && !QuasiRandomMovement()) {  //failed
				moveto = pos;
				ptTarget = pos;
				return 0;
			}
		}

		AddMove( true_time, ptTarget, m_iCatchUpTime );
	} else {
		if (control_player < 0) {
			if (event_queue->Empty()) {
				PlayerImages *pPI = GetPlayerImages();
				if (pPI != NULL && m_iFollowingNPC == -1) {
					pPI->SetImageAction( this, PlayerImages::FIGIT, true_time, 0 );
				} else event_queue->Add(ObjectEvent::NONE, true_time + move_time);
			}
/*
		// random movement
		else if (pos != moveto) {
			if (drand() > 0.90) moveto = pos;
			AddMove(true_time, moveto);
*/
		} else {
			// lets add some NPC patterned "quasi-random" movement
			// pull an entry of the MovesList
			if (!QuasiRandomMovement()) {
				/*
				if (drand() > 0.5) { // x direction
					double which = drand();
					int how_far = 3 + (int) (drand() * 10.0);
					if (which < 0.05) moveto = moveto + CPoint(how_far,0);
					else if (which < 0.10) moveto = moveto + CPoint(-how_far,0); 
				}
				if (drand() > 0.5) { // y direction
					double which = drand();
					int how_far = 3 + (int) (drand() * 10.0);
					if (which < 0.05) moveto = moveto + CPoint(0,how_far); 
					else if (which < 0.10) moveto = moveto + CPoint(0,-how_far); 
				}
				*/
				moveto = pos;
			}
			PlayerImages *pPI = GetPlayerImages();
			if (pPI != NULL) {
				int iStop = 1;
				if (control_player && pMainFrame->traveller != NULL) {
					if (pMainFrame->traveller->moveto != pMainFrame->traveller->pos) {
						iStop = 0;
						AddMove( true_time, moveto );
					}
				} 
				if (iStop) pPI->SetImageAction( this, PlayerImages::STOP, true_time, 0 );
			} else AddMove(true_time, moveto);
		}
	}
	return 1;
}

void Player::ClearPath() 
{ 
	while (!m_Path) m_Path++;
	m_Path.m_pCrashHolder = NULL;
}

int iGetDirection( const CPoint3D &pos, const CPoint3D &ptTarget, CrashPath *pPath ) {
	CPoint dir_offset = GetMapMaster()->Offset( pos, ptTarget );

	int iDirection;

	float pfx = float(dir_offset.x), pfy = float(dir_offset.y);
	pfx = pfx - pfy;
	if (pfx > 0.0) pfx *= pfx;
	else pfx *= - pfx;
	if (pfy > 0.0) pfy *= pfy;
	else pfy *= - pfy;
	float psqr = float( fabs(pfx) + fabs(pfy) );
	pfx /= psqr;  
	pfy /= psqr;

	int iPath = (pPath == NULL) ? 0 : (!(*pPath));
	if (pfy == 0.0 && iPath) {
		if (pPath->path[ pPath->path.GetSize() - 1].y - pos.y > 0) pfy = 1e-3f;
		else pfy = -1e-3f;
	} else if (pfx == 0.0 && iPath) {
		if (pPath->path[ pPath->path.GetSize() - 1].x - pos.x > 0) pfx = 1e-3f;
		else pfx = -1e-3f;
	}

	if ( fabs(pfy) > 0.75) {
		if (pfy < 0.0) { // up on screen
			iDirection = UP;
		} else { // down on screen
			iDirection = DOWN;
		}
	} else if ( fabs(pfy) > 0.25) {
		if (pfy < 0.0) { // up on screen
			if (pfx > 0.0) { // up-right on screen
				iDirection = UPRIGHT;
			} else { // up-left on screen
				iDirection = UPLEFT;
			}
		} else { // down on screen
			if (pfx > 0.0) { // down-right on screen
				iDirection = DOWNRIGHT;
			} else { // down-left on screen
				iDirection = DOWNLEFT;
			}
		}
	} else { // left and right on screen
		if (pfx > 0.0) { // right on screen
			iDirection = RIGHT;
		} else { // left on screen
			iDirection = LEFT;
		}
	}

	return iDirection;
}


int Player::MoveDo(unsigned long true_time, CPoint p, MapMaster *map_master, int iNumCalls) { 

	if (!m_Defenders.IsEmpty()) { // in combat
		// if STAYING and no target, don't move (don't chase defender)
		if (m_pTargetHolder == NULL && m_iStay == STAY) return 0;
	}

	if (m_iImmobile) { // cannot move
		event_queue->Add();
		return 1;
	}

	m_cView = 'C'; // Clear to start
	CPoint3D orig_offset = map_master->Offset( pos, CPoint3D(p.x, p.y, 0) );
	int new_direction = direction;

	if (orig_offset.x == 0 && orig_offset.y == 0 && m_iFollowingNPC == -1) { 
		// player not actually trying to move... get out of here
		event_queue->Add();
		return 1;
	}

	if (last_moveto != p) { // redo directions if "to" position has changed
		last_moveto = p;
		CPoint3D ptTarget(p.x, p.y, 0);

		int iPath = !m_Path;
		// peek ahead a few moves
		if (iPath && m_Path.path.GetSize() - m_Path.which > 3) {
			if (move->action != ObjectEvent::MOVE)
				ptTarget = m_Path.path[ m_Path.which + 3];
		}

		new_direction = iGetDirection( pos, ptTarget, &m_Path );
		// lets throw in a little hysteresis for these strange directions
		if ((new_direction == DOWN && direction == DOWNRIGHT) ||
			(new_direction == DOWNRIGHT && direction == DOWN) ||
			(new_direction == UPLEFT && direction == UP) ||
			(new_direction == UP && direction == UPLEFT) 
			) {
			m_iDirectionIter++;
			if (m_iDirectionIter<4) {
				new_direction = direction;
				m_iDirectionIter = 0;
			}
		} else m_iDirectionIter = 0;
	} else {
		new_direction = direction;
		m_iDirectionIter = 0;
	}

	SetDirection( new_direction );
	UpdateMovement();

	// get correct image movement
	PlayerImages *pPI = GetPlayerImages();
	if (pPI != NULL) {
		if (m_iMovementType != PlayerImages::MOVE && !m_iRunning) {
			m_iMovementType = PlayerImages::MOVE;
			m_iImageNum = 0;
		} 
		if (m_iMovementType != PlayerImages::RUN && m_iRunning) {
			m_iMovementType = PlayerImages::RUN;
			if (pPI->m_iNumActions[ m_iMovementType ] == 0) { // no images for running
				m_iMovementType = PlayerImages::MOVE;
			} else {
				m_iImageNum = 0;
			}

		} 
	}

	CPoint3D newpos = pos, oldpos = pos;
	CPoint3D offset = map_master->Offset( newpos, CPoint3D(p.x, p.y, 0) );
	int iSuccess = 0, attempt0 = 1, attempt1 = 1;
	// for up-left and down-right
	//if (offset.x > 0 && offset.x > 2*offset.y) offset = CPoint(1, 0);
	//if (offset.x < 0 && offset.x < 2*offset.y) offset = CPoint(-1, 0);

	if (offset.x > 0) newpos.x += 2; 
	else if (offset.x < 0) newpos.x -= 2;
	else attempt0 = 0;
	if (offset.y > 0) newpos.y += 2;
	else if (offset.y < 0) newpos.y -= 2; 
	else attempt1 = 0;
	if (attempt0 || attempt1) {
		// first set this to zero, then it may get raised
		//pos.z = 0;
		// if you're driving something
		int iDone = 0;
		if (m_pDriving != NULL) {
			if (m_pDriving->Type() == TRAVERSABLE) { // A Ship is the only moving traversable for now
				ObjectHolder *pOHShip = m_pDriving->m_pHolder;
				Ship *pShip = (Ship *) m_pDriving;
				map_master->Remove( pOHShip->pos, pOHShip );
				int iOldDir = pShip->m_iDir; // try to turn
				pShip->SetDirection( direction / 2 );
				CObList &Ignore = pShip->GetObjects();
				CPoint3D ptShipPos = newpos - (pos - pOHShip->pos);  ptShipPos.z = 0;
				iSuccess = map_master->Insert( ptShipPos, pOHShip, Ignore );
				if (!iSuccess) {// put it back
					// try old direction
					pShip->SetDirection( iOldDir );
					iSuccess = map_master->Insert( ptShipPos, pOHShip, Ignore );
					if (!iSuccess)
						iSuccess = map_master->Insert( pOHShip->pos, pOHShip, Ignore );
					else pOHShip->pos = ptShipPos;
				} else {
					pOHShip->pos = ptShipPos;
				}
			} else if (m_pDriving->Type() == PLAYER) { // a dragon is the only ridible player for now
				ObjectHolder *pOHDragon = m_pDriving->m_pHolder;
				Dragon *pDragon = (Dragon *) m_pDriving;
				map_master->Remove( pOHDragon->pos, pOHDragon );
				CObList &Ignore = pDragon->m_pTraversable->GetObjects();
				CPoint3D ptDragonPos = newpos - (pos - pOHDragon->pos);  ptDragonPos.z = 0;
				CPoint3D ptOldPos = pOHDragon->pos;
				pDragon->pos = ptDragonPos;
				pDragon->SetDirection( direction );
				pDragon->m_iRunning = m_iRunning;
				pDragon->UpdateMovement();
				iSuccess = map_master->Insert( ptDragonPos, pOHDragon, Ignore );
				if (!iSuccess) {// put it back
					pDragon->pos = ptOldPos;
					iSuccess = map_master->Insert( ptOldPos, pOHDragon, Ignore );
				} else {
					pOHDragon->pos = ptDragonPos;
				}
			}
			iDone = 1;
		} else if (Parent != NULL && Parent->m_pLeader != NULL && Parent->m_pLeader->m_pDriving != NULL) {
			if (Parent->m_pLeader != this) {
				iDone = 1;
				iSuccess = 1;
			}
		}

			//else // update player position
				//m_pHolder->pos = pos = newpos;


		CObList Ignore; 
		ObjectHolder *pOH = NULL;
		while (!iDone) {
			pOH = map_master->GetCollisionPartner( this, newpos, Ignore, 0 );
			if (pOH != NULL) {
				Object *pObject = (*pOH)();
				// if its a door, open it
				if (pObject->Type() == WALL && pObject->CanInteract()) {
					Wall *pWall = (Wall *) pObject;
					if (pWall->m_iState == Wall::CLOSED && !pWall->m_bLocked) { // its closed
						pWall->ReceiveSignal( -1, this ); // open it
						//if (m_pTargetHolder == NULL) SetAsTarget( pOH );
					}
					iDone = 1;
					continue;
				}

				// if you can walk on it, continue
				if (pObject->WalkUpon( newpos, this )) {
					pOH = NULL;
					if ( pObject->IsKindOf( RUNTIME_CLASS( Traversable ) ) ) {
						Traversable *pTraversable = (Traversable *) pObject;
						if (!m_pDriving) // can't go on bridges whilst driving
							pOH = map_master->GetCollisionPartner( this, newpos, Ignore, 0, pTraversable->m_Traversing );
						iDone = 1;
					}
					Ignore.AddHead( pObject );
				} else {
					iDone = 1;
				}
			} else {
				m_iOnObject = 0; // not on anything
				newpos.z = 0; // probly should do this differently
				iDone = 1;
			}
		}

		if (pOH == NULL) {
			/*
			if (m_iOnObject) {
				if (m_pOnObject == NULL) {
					CObList &KeyList = GetMainFrame()->m_KeyList;
					KeyStorage *pKeyFound = NULL;
					POSITION POS = KeyList.GetHeadPosition();
					while (POS != NULL) {
						KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
						if (pKeyStorage->m_iKeyNum == m_iOnObject) {
							pKeyFound = pKeyStorage;
							POS = NULL;
						}
					}
					if (pKeyFound != NULL) { // found key
						CObList &Effected = pKeyFound->Attachments;
						POSITION pos = Effected.GetHeadPosition();
						while (pos != NULL) {
							m_pOnObject = (Object *) Effected.GetNext( pos );
						}
					}
				}
				if (m_pOnObject != NULL) {
					if (m_pOnObject->Type() == SHIP) {
						ObjectHolder *pOHShip = m_pOnObject->m_pHolder;
						Ship *pShip = (Ship *) pOHShip->ob;
						if (pShip->m_iOpen) {
							if (Parent != NULL && Parent->m_pLeader!= NULL && Parent->m_pLeader == this) {
								map_master->Remove( pOHShip->pos, pOHShip );
								CObList &Ignore = pShip->GetObjects();
								CPoint3D ptShipPos = newpos - (pos - pOHShip->pos);  ptShipPos.z = 0;
								iSuccess = map_master->Insert( ptShipPos, pOHShip, Ignore );
								if (!iSuccess) {// put it back
									map_master->Insert( pOHShip->pos, pOHShip, Ignore );
								} else {
									pOHShip->pos = ptShipPos;
								}
								//else // update player position
									//m_pHolder->pos = pos = newpos;
							} else {
								iSuccess = 1; // cannot move
							}
						}
					}
				}
			} else m_pOnObject = NULL;
				*/
			if (!iSuccess) iSuccess += map_master->UpdateCell( pos, newpos, m_pHolder );
		} else {
			if (m_pTargetHolder == pOH) {
				// ok, Player is heading for a target... and he's there
				int iOverride = 1;
				CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
				pMainFrame->ActOnTarget( this, iOverride );
			}
		}
	}

	if (iNumCalls>0) {
		if (iSuccess) return 1;
		else return 0;
	}

	if (!iSuccess && iNumCalls==0) { // for certain cases, lets give 'em another try
		if (new_direction == LEFT) { // slant down
			newpos = CPoint( pos.x, pos.y+2 );
			iSuccess = MoveDo( true_time, newpos, map_master, ++iNumCalls );
		} else if (new_direction == RIGHT) { // slant up
			newpos = CPoint( pos.x, pos.y-2 );
			iSuccess = MoveDo( true_time, newpos, map_master, ++iNumCalls );
		} else if (new_direction == UPRIGHT || new_direction == UP) { // slant right
			newpos = CPoint( pos.x+2, pos.y );
			iSuccess = MoveDo( true_time, newpos, map_master, ++iNumCalls );
		} else if (new_direction == DOWNLEFT || new_direction == DOWN) { // slant left
			newpos = CPoint( pos.x-2, pos.y );
			iSuccess = MoveDo( true_time, newpos, map_master, ++iNumCalls );
		} else if (new_direction == DOWNRIGHT) { // try down, then right
			newpos = CPoint( pos.x, pos.y+2 );
			if (!(iSuccess = MoveDo( true_time, newpos, map_master, ++iNumCalls ))) {
				newpos = CPoint( pos.x+2, pos.y );
				iSuccess = MoveDo( true_time, newpos, map_master, ++iNumCalls );
			}
		} else if (new_direction == UPLEFT) { // try left, then up
			newpos = CPoint( pos.x-2, pos.y );
			if (!(iSuccess = MoveDo( true_time, newpos, map_master, ++iNumCalls ))) {
				newpos = CPoint( pos.x, pos.y-2 );
				iSuccess = MoveDo( true_time, newpos, map_master, ++iNumCalls );
			}
		}

	}

	//if (pNPCWrapper==NULL) 
	if (event_queue->Empty()) event_queue->Add();
	ObjectEvent Peek = event_queue->Peek();
	if (Peek.action == ObjectEvent::SPECIAL && event_queue->num == 1) {
		// add default action
		event_queue->Add();
	}


	if (iSuccess) { 
		int ret = 1;
		if (control_player < 0) {
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			pMainFrame->m_ptMap = pos;
			ret = pMainFrame->map_master->UpdateOHList( pMainFrame->m_ptMap );
		}

		if (prisoner != NULL) {
			if (prisoner->incapacitated) {
				if (prisoner->Type() == PLAYER) {
					Player *pl = (Player *) prisoner;
					pl->AddMove( true_time, p, (unsigned long) move_time);
				}
			}
		}
		return ret;
	} else {
		m_cView = 'B'; // blocked
		return 0;
	}
} 

int Player::QuasiRandomMovement(int iForceMove) {
	// lets add some NPC patterned "quasi-random" movement
	// check possibility of 'switching'
	if (m_iAlertedAction == Player::WAIT_EVENT) {
		// stand around until action occurrs
		m_iStayInCell = 2;
		m_ptStayInCell = GetMapMaster()->SetCell( pos );
		return 1;
	}

	if (m_iStayInCell < 0) { // for keeping someone in a position... no QuasiRandom movement
		return 1;
	}

	if (Parent != NULL && Parent->m_pLeader != NULL) {
		if (Parent->m_pLeader != this) {
			m_iStayInCell = 0;
			return 0;
		}
	}

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->GetPlayerNum( this ) != -1) return 0;  // party-members don't do randomthings

	CObList &m_AllSwitches = pMainFrame->map_master->m_Switchables;
	CObList m_Switches;
	POSITION POS = m_AllSwitches.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = (ObjectHolder *) m_AllSwitches.GetNext( POS );
		if (pOH->ob == NULL) continue;
		CPoint ptOH = pOH->pos;
		ptOH -= pos;
		if (ptOH.x > -400 && ptOH.x < 400 && ptOH.y > -200 && ptOH.y < 200) {
			if ( (*pOH)()->NPCInteract( this )) 
				m_Switches.AddHead( pOH );
		}
	}

	// first choose between switching and just moving
	int iBase = m_MovesList.GetCount() + m_Switches.GetCount();
	int iStill = 5;
	iBase += iStill;
	int iRand = ::rand() % iBase;
	if (iRand < m_MovesList.GetCount() || iForceMove) {
		// pull an entry of the MovesList
		iBase = m_MovesList.GetCount();
		if (iBase != 0) {
			iRand = ::rand() % iBase + 1;
		} else iRand = 0;
		POSITION POS = m_MovesList.GetHeadPosition();
		PlayerMove *pMove = NULL;
		int iCnt = 0;
		while (POS != NULL && iCnt != iRand) {
			pMove = (PlayerMove *) m_MovesList.GetNext( POS );
			iCnt++;
		}
		
		if (pMove != NULL && pMove->Type() == PLAYER_MOVE_TO) {
			PlayerMoveTo *pMoveTo = (PlayerMoveTo *) pMove;
			m_ptStayInCell = CPoint( pMoveTo->x, pMoveTo->y );
			m_iStayInCell = 1;
			return 1;
		} else return 0;
	} else if (iRand < iBase - iStill) {
		// pick an entry from the switchables
		iBase = m_Switches.GetCount();
		if (iBase != 0) {
			iRand = ::rand() % iBase + 1;
		} else iRand = 0;
		POSITION POS = m_Switches.GetHeadPosition();
		ObjectHolder *pOH = NULL;
		int iCnt = 0;
		while (POS != NULL && iCnt != iRand) {
			pOH = (ObjectHolder *) m_Switches.GetNext( POS );
			iCnt++;
		}
		
		if (pOH != NULL) {
			SetAsTarget( pOH );
			return 1;
		} else return 0;
	} else { // pause
		m_iStayInCell = ::rand() % 3; // this is a countdown
		return 1;
	}
}

int LightSource::NPCInteract( Player *pPlayer ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	CObList &Manip = pPlayer->manipulator;
	POSITION POS = Manip.GetHeadPosition();
	int iFound = 0;
	while (POS != NULL && !iFound) {
		Manipulator *pManip = (Manipulator *) Manip.GetNext( POS );
		if (pManip->Type() == MHAND) iFound = 1;
	}
	if (!iFound) return 0; // no hand with which to light fires

	// light sources should only be switched at appropriate
	// times
	int iHour = pMainFrame->m_pTimeOfDay->m_iHour;
	if ((iHour > 15 || iHour < 5) && !m_iOn) return 1;
	if ((iHour >=5 && iHour <=15) && m_iOn) return 1;

	return 0;
}

double Player::UseAlertness( double dAmt, int iType ) {
	if (!control_player) return m_dAlertness;  // bad guys last forever

	switch( iType ) {
	case ALERT:
		break;
	case ALERT_COMBAT: {
		double dDenom = m_dLevelLR + m_dLevelSR;
		if (dDenom < 1.0) dDenom = 1.0;
		dAmt /= ( dDenom );
		break;
					   }
	case ALERT_SPELL:  {
		double dDenom = m_dLevelM;
		if (dDenom < 1.0) dDenom = 1.0;
		dAmt /= ( dDenom );
		break;
					   }
	}
	if (dAmt < 0) dAmt = 0;
	m_dAlertness -= dAmt;
	if (m_dAlertness < 0) m_dAlertness = 0;

	if (m_dAlertness == 0) {
		// kill all running spells
		KillSpellCastBy( Spell::ALL );
	}

	return m_dAlertness;
}

double Player::RestoreAlertness( const int &iHours, double dAmt ) {
	if (living < 1) return 0;

	if (dAmt != 0) m_dAlertness += dAmt;
	m_dAlertness += iHours * 10.0;

	if (m_dAlertness > 100.0) m_dAlertness = 100.0;

	if (iHours) {
		unsigned long int iDT = (iHours * 900000) / m_iHPRegenTime;
		if (iDT > 0) {
			m_iHPRem += iDT; 
			if (m_iHPRem > m_iHPTot) m_iHPRem = m_iHPTot;
		}
		if (magic != NULL) {
			iDT = (iHours * 900000 ) / magic->m_iRecovTime;
			magic->m_iRemMana += iDT;
			if (magic->m_iRemMana > magic->m_iTotMana) magic->m_iRemMana = magic->m_iTotMana;
		}

	}

	return m_dAlertness;
}

int Player::SpecialEvent( unsigned long, const int &iEventNum ) {
	// default does nothing
	return 1;
}

int Bed::Use( Player *pPlayer, int iVal ) {
	if (pPlayer == NULL) return 0;
	if (!pPlayer->control_player) return 0;

	int iHours = 10;
	CXferWnd dlg( iHours, 1, NULL );
	dlg.XferHours();

	if (dlg.DoModal() == IDOK) {
		CMainFrame *pMainFrame = GetMainFrame();

		iHours = dlg.m_iNum;
		if (iHours == 0) return 0;

		int i, iSize = pMainFrame->PlayerArray.GetSize();
		for (i=0; i<iSize; i++) {
			if (pMainFrame->PlayerArray[i] != NULL)
			((Player *)pMainFrame->PlayerArray[i])->RestoreAlertness( iHours );
		}
		// kill all running spells
        for (i = 0; i < MAX_PCS; i++) {
			if (pMainFrame->m_pWhichPlayer[i] != NULL)
				pMainFrame->m_pWhichPlayer[i]->KillSpellCastBy( Spell::ALL );
        }
		pMainFrame->m_pTimeOfDay->ForwardHours( iHours );
		pMainFrame->m_iBackgroundRedrawn = 1;

		// lets fix up the heap here
		HANDLE hheap = GetProcessHeap();
		if (hheap != NULL) HeapCompact( hheap, 0 );

		return 1;
	} 

	return 0;
}
  

