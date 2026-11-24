// CGameEvent.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "Object.h"
#include "GameEvent.h"
#include "MainFrm.h"
#include "Group.h"
#include "Player.h"
#include "Globals.h"
#include "TalkWnd.h"
#include "Map.h"
#include "MapCell.h"
#include "Land.h"
#include "Keys.h"
#include "PlayerMove.h"
#include "Inventory.h"
#include "DSound.h"
#include "pevent.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_SERIAL( CGameEvent, Object, VERSIONABLE_SCHEMA|3 );
void CGameEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iEventNum;
		ar << m_iNextEventNum;
		ar << m_iOn;
	} else {
		ar >> m_iEventNum;
		if (nVersion > 1) ar >> m_iNextEventNum;
		else m_iNextEventNum = -1;
		if (nVersion > 2) ar >> m_iOn;
		else m_iOn = 0;
	}
}

CGameEvent::~CGameEvent() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;

	CObList &EventList = pMainFrame->m_EventList;
	POSITION POS = EventList.Find( this );
	if (POS != NULL) {
		EventList.RemoveAt( POS );
	}
}

int CGameEvent::Do() {
	if (m_iNextEventNum < 0) return 1;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CObList &EventList = pMainFrame->m_EventList;
	POSITION POS = EventList.GetHeadPosition(), POS2;
	while ((POS2=POS) != NULL) {
		CGameEvent *pEvent = (CGameEvent *) EventList.GetNext( POS );
		if (m_iNextEventNum == pEvent->m_iEventNum) {
			int iRet = pEvent->Do();
			if (iRet == -1) { // this will remove it from the list
				EventList.RemoveAt( POS2 );
				delete pEvent; 
			}
			if (iRet != 0){
				POS = EventList.GetHeadPosition();
			}
		}
	}

	return 1;
}


IMPLEMENT_SERIAL( CAttackEvent, CGameEvent, 1 );
void CAttackEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(CGameEvent));
	CGameEvent::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iGroup1;
		ar << m_iGroup2;
	} else {
		ar >> m_iGroup1;
		ar >> m_iGroup2;
	}
}

int CAttackEvent::Do() {
	Group *pGrp1, *pGrp2;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	pGrp1 = (Group *) pMainFrame->GroupArray.GetAt( m_iGroup1 );
	pGrp2 = (Group *) pMainFrame->GroupArray.GetAt( m_iGroup2 );
	if (pGrp1 == NULL || pGrp2 == NULL) return 0;

	pGrp1->SetHostile( 1, pGrp2 );
	pGrp2->SetHostile( 1, pGrp1 );
	pGrp1->Attack( pGrp2 );
	return 1;
}


IMPLEMENT_SERIAL( CTalkEvent, CGameEvent, 1 );
void CTalkEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(CGameEvent));
	CGameEvent::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iPlayerNum;
		ar << m_szNodeName;
		ar << m_iNow;
	} else {
		ar >> m_iPlayerNum;
		ar >> m_szNodeName;
		ar >> m_iNow;
	}
}

int CTalkEvent::Do() {
	m_iOn = 1;
	Player *pPlayer;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	pPlayer = (Player *) FindPlayer( m_iPlayerNum );
	if (pPlayer == NULL) {
		return 0;
	}

	pPlayer->MessageNodeName = m_szNodeName;
	pPlayer->m_iAlertedAction = Player::TALK; // send him to talk
	pPlayer->m_ptStayInCell = GetMapMaster()->SetCell( GetMainFrame()->m_ptMap );
	pPlayer->m_iStayInCell = 1;
	pPlayer->SpeedUp();
	pPlayer->move->action = ObjectEvent::MOVE; // override figiting
	GetMainFrame()->m_iImmobile = 1; // lock traveller up
	if (m_iNow) {
		CTalkWnd *pTalk = new CTalkWnd( pMainFrame->traveller, pPlayer, pMainFrame );
	}
	m_iOn = 0;
	return CGameEvent::Do();
}


IMPLEMENT_SERIAL( CMoveToEvent, CGameEvent, VERSIONABLE_SCHEMA|2 );
void CMoveToEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(CGameEvent));
	CGameEvent::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iPlayerNum;
		ar << m_iStay;
		ar << m_ptCell;
		ar << m_iTeleport;
	} else {
		ar >> m_iPlayerNum;
		ar >> m_iStay;
		ar >> m_ptCell;
		if (nVersion > 1) ar >> m_iTeleport;
	}
}

int CMoveToEvent::Do() {
	Player *pPlayer;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	MapMaster *map_master = pMainFrame->map_master;

	pPlayer = (Player *) FindPlayer( m_iPlayerNum );
	if (pPlayer == NULL) {
		//AfxMessageBox( "Error in performing Move To Event" );
		m_iOn = 1;
		return 0;
	}

	if (pPlayer->control_player != 0) { // something went wrong... a main player cannot be moved like this
		return -1;
	}

	pPlayer->m_iStayInCell = 1;
	pPlayer->m_ptStayInCell = m_ptCell;

	if (m_iTeleport) {
		// lets put him there directly
		CObList Ignore; 
		CPoint3D ptNew = CPoint3D( m_ptCell.x*CELLX+CELLX/2, m_ptCell.y*CELLY+CELLY/2, 0 );
		int iSuccess = 0;
		while (iSuccess < 1 && iSuccess > -3) {
			ObjectHolder *pOH = map_master->GetCollisionPartner( pPlayer, ptNew, Ignore, 0 );
			if (pOH != NULL) {
				if (pOH->pos == CPoint3D(0,0,0)) {
					// off the map... assume ALWAYS in same land
					Land *pLand = NULL;
					ObjectHolder *pOHFound = NULL;
					if (pPlayer->m_pLand==NULL) { // pull him out of the map
						CPoint ptCell = map_master->SetCell( pPlayer->pos );
						ptCell.x -= map_master->tx;
						ptCell.y -= map_master->ty;
						if (ptCell.x < 0) ptCell.x += map_master->worldcellx;
						if (ptCell.y < 0) ptCell.y += map_master->worldcelly;
						app_assert( ptCell.x >= 0 && ptCell.x < map_master->worldcellx );
						app_assert( ptCell.y >= 0 && ptCell.y < map_master->worldcelly );
						pLand = map_master->cellarray[ ptCell.x ][ ptCell.y ].land;
						int iFound = map_master->cellarray[ ptCell.x ][ ptCell.y ].celllist.Find( pPlayer->m_pHolder );
						if (iFound) {
							pOHFound = pPlayer->m_pHolder;

							// need to remove, so that lights get removed properly
							pMainFrame->map_master->Remove( pOHFound->pos, pOHFound );
							pPlayer->pos = ptNew;
							pOHFound->pos = ptNew;

							// lets remove players from Do lists
							if (pOHFound->Type() == PLAYER) {
								Player *pPlayer = (Player *) (*pOHFound)();
								if (pPlayer->m_iInGroup >= 0) {
									Group *pGroup = (Group *) pMainFrame->GroupArray.GetAt( pPlayer->m_iInGroup );
									pGroup->RemoveMember( pPlayer );
								} else if (pPlayer->m_iInGroup < 0 ) { // a random encounter
									pMainFrame->RandomEncounters->RemoveMember( pPlayer );
								}
							}
						}
					} else { // pull him out of the file
						// have to go thru land_graph and loaded lands to find which the player is in
						// marked nonmapped players with the land they are in
						pLand = pPlayer->m_pLand;
						CObList &part = pLand->part;
						int iSuccess = 0;
						POSITION POS = part.GetHeadPosition(), POS2;
						while ((POS2=POS) != NULL) {
							ObjectHolder *pOH = (ObjectHolder *) part.GetNext( POS );
							if (pOH->Type() == PLAYER) {
								Player *pPlayer2 = (Player *) (*pOH)();
								if (pPlayer == pPlayer2) {
									part.RemoveAt( POS2 );
									POS = NULL;
									pOHFound = pOH;
									iSuccess = 1;
									pPlayer->pos = ptNew;
									pOHFound->pos = ptNew;
								}
							}
						}
						app_assert( iSuccess );
					}
					// put him IN the file
					app_assert( pLand != NULL );
					app_assert( pOHFound != NULL );
					pLand->part.AddHead( pOHFound );

					iSuccess = 1;
				} else { // actually hit a 'real' object
					ptNew.x += 10;
					iSuccess--;
				}
			}

			if (pOH == NULL) {
				if (pPlayer->m_pLand==NULL) { // just move 'em over
					iSuccess = pMainFrame->map_master->UpdateCell( pPlayer->pos, ptNew, pPlayer->m_pHolder );
				} else { // pull it out of file
					Land *pLand = pPlayer->m_pLand;
					CObList &part = pLand->part;
					int iSuccess = 0;
					POSITION POS = part.GetHeadPosition(), POS2;
					while ((POS2=POS) != NULL) {
						ObjectHolder *pOH = (ObjectHolder *) part.GetNext( POS );
						if (pOH->Type() == PLAYER) {
							Player *pPlayer = (Player *) (*pOH)();
							if (pPlayer->m_iPlayerNum == pPlayer->m_iPlayerNum) {
								CObList Ignore;
								int successful_add = map_master->Insert( pOH->pos, pOH, Ignore );
								if (successful_add) {
									part.RemoveAt( POS2 );
									POS = NULL;
									iSuccess = 1;
									if (pPlayer->m_iInGroup >= 0) {
										Group *pGroup = (Group *) pMainFrame->GroupArray.GetAt( pPlayer->m_iInGroup );
										pGroup->AddMember( pPlayer );
									} else if (pPlayer->m_iInGroup < 0 ) { // a random encounter
										pMainFrame->RandomEncounters->AddMember( pPlayer );
									}
								}
							}
						}
					}
					app_assert( iSuccess );
				}
			}
		}

		if (iSuccess < 1) return 0;
	}

	CGameEvent::Do();
	m_iOn = 0;

	return -1;
}



IMPLEMENT_SERIAL( CMovePatternEvent, CGameEvent, VERSIONABLE_SCHEMA|1 );
void CMovePatternEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(CGameEvent));
	CGameEvent::Serialize( ar );

	m_MovePoints.Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iPlayerNum;
	} else {
		ar >> m_iPlayerNum;
	}
}

int CMovePatternEvent::AddPosition( const CPoint &pt ) {
	m_MovePoints.AddHead( pt );
	return 1;
}

int CMovePatternEvent::Do() {
	// first get player
	Player *pPlayer = FindPlayer( m_iPlayerNum );
	if (pPlayer == NULL) return 0;

	// get list of moves
	CObList &Moves = pPlayer->m_MovesList;
	// delete old moves
	while (!Moves.IsEmpty()) {
		delete Moves.RemoveTail();
	}

	// put in new moves
	POSITION POS = m_MovePoints.GetHeadPosition();
	while (POS != NULL) {
		CPoint pt = m_MovePoints.GetNext( POS );
		PlayerMoveTo *pMove = new PlayerMoveTo( pt.x, pt.y );
		Moves.AddHead( pMove );
	}

	// invalidate any old moves
	pPlayer->m_iStayInCell = 0;
	pPlayer->QuasiRandomMovement( 1 ); // force a movement

	m_iOn = -1;
	CGameEvent::Do();

	return -1;
}


IMPLEMENT_SERIAL( CSleepEvent, CGameEvent, VERSIONABLE_SCHEMA|1 );
void CSleepEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(CGameEvent));
	CGameEvent::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iPlayerNum;
		ar << m_iSleepLevel;
	} else {
		ar >> m_iPlayerNum;
		ar >> m_iSleepLevel;
	}
}

int CSleepEvent::Do() {
	Player *pPlayer;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	pPlayer = FindPlayer( m_iPlayerNum );
	if (pPlayer == NULL) {
		m_iOn = 1;
		return 0;
	}

	pPlayer->m_iSleepLevel = m_iSleepLevel;

	CGameEvent::Do();
	m_iOn = 0;

	return -1;
}


IMPLEMENT_SERIAL( CActivateEvent, CGameEvent, VERSIONABLE_SCHEMA|1 );
void CActivateEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(CGameEvent));
	CGameEvent::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iPlayerNum;
		ar << m_iActivate;
	} else {
		ar >> m_iPlayerNum;
		ar >> m_iActivate;
	}
}

int CActivateEvent::Do() {
	Player *pPlayer;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	pPlayer = FindPlayer( m_iPlayerNum );
	if (pPlayer == NULL) {
		m_iOn = 1;
		return 0;
	}

	pPlayer->Activate( m_iActivate );

	CGameEvent::Do();
	m_iOn = 0;

	return -1;
}


IMPLEMENT_SERIAL( CDeathEvent, CGameEvent, VERSIONABLE_SCHEMA|1 );
void CDeathEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(CGameEvent));
	CGameEvent::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iPlayerNum;
	} else {
		ar >> m_iPlayerNum;
	}
}

int CDeathEvent::Do() {
	Player *pPlayer;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// make sure player and group arrays are large enough to contain these entries
	if (pMainFrame->PlayerArray.GetSize() <= m_iPlayerNum) return 0;

	// make sure these entries are currently available
	pPlayer = (Player *) FindPlayer( m_iPlayerNum );
	if (pPlayer == NULL) {
		return 0;
	}

	// kill player
	pPlayer->Dead();

	m_iOn = -1;
	CGameEvent::Do();

	return -1;
}


IMPLEMENT_SERIAL( CVanishEvent, CGameEvent, VERSIONABLE_SCHEMA|1 );
void CVanishEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(CGameEvent));
	CGameEvent::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iPlayerNum;
	} else {
		ar >> m_iPlayerNum;
	}
}

int CVanishEvent::Do() {
	Player *pPlayer;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// make sure player and group arrays are large enough to contain these entries
	if (pMainFrame->PlayerArray.GetSize() <= m_iPlayerNum) return 0;

	// make sure these entries are currently available
	pPlayer = (Player *) FindPlayer( m_iPlayerNum );
	if (pPlayer == NULL) {
		return 0;
	}

	// vanish player
	Group *pParent = pPlayer->Parent;
	pParent->RemoveMember( pPlayer );
	ObjectHolder *pOH = pPlayer->m_pHolder;
	if (pOH != NULL) {
		pMainFrame->RemoveFromMap( pPlayer->m_pHolder );
		delete pOH;
	}
	delete pPlayer;

	m_iOn = -1;
	CGameEvent::Do();

	return -1;
}


IMPLEMENT_SERIAL( CChangeDoorEvent, CGameEvent, 1 );
void CChangeDoorEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(CGameEvent));
	CGameEvent::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iKeyNum;
		ar << m_iSignal;
	} else {
		ar >> m_iKeyNum;
		ar >> m_iSignal;
	}
}

int CChangeDoorEvent::Do() {
	int iDone = 0;
	if (m_iKeyNum >= 0) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

		// find KeyStorage
		KeyStorage *pKeyFound = NULL;
		POSITION POS = pMainFrame->m_KeyList.GetHeadPosition();
		while (POS != NULL) {
			KeyStorage *pKeyStorage = (KeyStorage *) pMainFrame->m_KeyList.GetNext( POS );
			if (pKeyStorage->m_iKeyNum == m_iKeyNum) {
				pKeyFound = pKeyStorage;
			}
		}
		if (pKeyFound != NULL) {
			CObList &Effected = pKeyFound->Attachments;
			POSITION pos = Effected.GetHeadPosition();
			for (; pos != NULL; Effected.GetNext( pos ) ) {
				Object *pEffected = (Object *) Effected.GetAt( pos );
				pEffected->ReceiveSignal( m_iSignal );
				iDone = -1;
			}
		}
	}

	CGameEvent::Do();
	return iDone;
}


IMPLEMENT_SERIAL( CGiveEvent, CGameEvent, 1 );
void CGiveEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(CGameEvent));
	CGameEvent::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iKeyNum;
		ar << m_iGivePlayerNum;
		ar << m_iReceivePlayerNum;
	} else {
		ar >> m_iKeyNum;
		ar >> m_iGivePlayerNum;
		ar >> m_iReceivePlayerNum;
	}
}

int CGiveEvent::Do() {
	if (m_iOn > -1) m_iOn = 1;
	else return 0;
	Player *pPlayerGive, *pPlayerReceive;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	pPlayerGive = FindPlayer( m_iGivePlayerNum );
	pPlayerReceive = FindPlayer( m_iReceivePlayerNum );
	if (pPlayerGive == NULL || pPlayerReceive == NULL) {
		return 0;
	}

	int iDone = 0;
	CObList Items;
	pPlayerGive->GetAllItems( Items );
	POSITION pos2, pos = Items.GetHeadPosition();
	while ((pos2=pos) != NULL) {
		Object *pObject = (Object *) Items.GetNext( pos );
		if (pObject->m_iKeyNum == m_iKeyNum) {
			// Found IT!!!
			int iAmount;
			if ((iAmount = pPlayerReceive->CanAddItem( pObject, 1 )) > 0) {
				pPlayerReceive->AddItem( pObject );
				Items.RemoveAt( pos2 );
				pos = NULL;
				iDone = 1;
			} else if (iAmount < 0) {
				if (CInventory::m_pSoundNoRoom) CInventory::m_pSoundNoRoom->Play();
			}
		}
	}

	if (!iDone) return 0;  // don't turn off m_iOn flag, something went wrong

	m_iOn = -1;
	return CGameEvent::Do();
}


IMPLEMENT_SERIAL( CJoinEvent, CGameEvent, 1 );
void CJoinEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(CGameEvent));
	CGameEvent::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iPlayerNum;
		ar << m_iGroupNum;
	} else {
		ar >> m_iPlayerNum;
		ar >> m_iGroupNum;
	}
}

int CJoinEvent::Do() {
	if (m_iOn > -1) m_iOn = 1;
	else return 0;
	Player *pPlayer;
	Group *pGroup;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// make sure player and group arrays are large enough to contain these entries
	if (pMainFrame->PlayerArray.GetSize() <= m_iPlayerNum) return 0;
	if (pMainFrame->GroupArray.GetSize() <= m_iGroupNum) return 0;

	// make sure these entries are currently available
	pPlayer = (Player *) FindPlayer( m_iPlayerNum );
	pGroup = (Group *) pMainFrame->GroupArray.GetAt( m_iGroupNum );
	if (pPlayer == NULL || pGroup == NULL) {
		return 0;
	}

	// remove player from old group and add to new one
	if (pPlayer->Parent != NULL) pPlayer->Parent->RemoveMember( pPlayer );
	pGroup->AddMember( pPlayer );

	m_iOn = -1;
	return CGameEvent::Do();
}


CLearnSpellEvent::CLearnSpellEvent( CString szDesc, int iEventNum, int iNextEventNum, 
	int iPlayerNum, Object *pSpell ) :
	CGameEvent( szDesc, iEventNum, iNextEventNum ) {
	m_iPlayerNum = iPlayerNum;
	if (pSpell != NULL) m_pSpell = pSpell->Duplicate();
	else m_pSpell = NULL;
}

IMPLEMENT_SERIAL( CLearnSpellEvent, CGameEvent, 1 );

void CLearnSpellEvent::Serialize(CArchive &ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(CGameEvent));
	CGameEvent::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iPlayerNum;
		ar << m_pSpell;
	} else {
		ar >> m_iPlayerNum;
		ar >> m_pSpell;
	}
}

int CLearnSpellEvent::Do() {
	if (m_iOn > -1) m_iOn = 1;
	else return 0;
	Player *pPlayer;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// make sure player and group arrays are large enough to contain these entries
	if (pMainFrame->PlayerArray.GetSize() <= m_iPlayerNum) return 0;

	// make sure these entries are currently available
	pPlayer = (Player *) FindPlayer( m_iPlayerNum );
	if (pPlayer == NULL) {
		return 0;
	}

	// add spell
	pPlayer->AddSpell( (Spell *) m_pSpell );
	pPlayer->ReceiveExperience( 10.0, Player::MAGIC );

	m_iOn = -1;
	return CGameEvent::Do();
}

