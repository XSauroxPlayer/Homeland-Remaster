#include "stdafx.h"
#include "Homeland.h"
#include "GroupTree.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "object.h"
#include "defs.h"
#include "bitmap.h"

#include "obj_hold.h"
#include "member.h"
#include "player.h"
#include "Dragon.h" 
#include "manip.h"
#include "useable.h"
#include "weapon.h"
#include "armour.h"
#include "PlayerImages.h"
#include "DSound.h"
#include "PEvent.h"
#include "Bag.h"
#include "Globals.h"
#include "Useables.h"
#include "PropDragon.h"
#include "group.h"
#include "map.h"
#include "Spells.h"
#include "TalkWnd.h"
#include "MapCell.h"
#include "MagicProperties.h"

IMPLEMENT_SERIAL( Dragon, Player, VERSIONABLE_SCHEMA|2 );

PlayerImages *Dragon::m_pPlayerImages[ 2 ];
int Dragon::m_iCnt[ 2 ];
void Dragon::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iOpen;
	} else {
		if (nVersion > 1) ar >> m_iOpen;
	}
}

int Dragon::TryLoadTestImages( CString szName, int iForced ) {
	if (m_iGender == FEMALE)
		return Player::TryLoadTestImages( "DragonFemale", iForced );
	else if (m_iGender == CHILD) 
		return Player::TryLoadTestImages( "DragonFemale", iForced );
	else 
		return Player::TryLoadTestImages( "DragonMale", iForced );
}

void Dragon::SetGender( const int &iGender ) {
	if (m_iGender == iGender) {
		TryLoadTestImages( );
		return;
	}

	m_iCnt[m_iGender]--;
	if (m_iCnt[m_iGender]==0) { // delete images
		if (m_pPlayerImages[m_iGender] != NULL) delete m_pPlayerImages[m_iGender];
		m_pPlayerImages[m_iGender] = NULL;
	}

	m_iGender = iGender;
	if (m_iGender == MALE) m_szChatFileName = CString("EarthlingDragon.bmp");
	else m_szChatFileName = CString("KaerolDragon.bmp");
	m_iCnt[m_iGender]++;
	TryLoadTestImages( );
}

CDSound *Dragon::m_pSound[Dragon::st_AllSounds];

Dragon::Dragon() : Player(), m_pTraversable( NULL ) {
	m_szChatFileName = CString("EarthlingDragon.bmp"); // default for male

	m_pTraversable = new Traversable();
	m_iOpen = 0;

	name = special_name = "Dragon";
	m_iCnt[m_iGender]++;
	if ((m_iCnt[0]+m_iCnt[1])==1) { // first creation - need to create image
		m_pSound[st_Wing] = new CDSound( "DrakeWing.wav" );
		m_pSound[st_Wing2] = new CDSound( "DrakeWing.wav" );
	}
	// try skipping image load if loading game... will load with an explicit call to
	// SetGender during serialization
	if (!GetMainFrame()->m_bMajorLoad)
		TryLoadTestImages( "Dragon" );

	m_cWhere |= WATER_OBJECT; // Snake can be placed on water ;)


	// add darkness
	m_iDexterity = m_iDexterityTemp = 70;
	m_iStrength = m_iStrengthTemp = 90;
	m_iIntelligence = m_iIntelligenceTemp = 70;
	m_iHPBase = 20;
	SetLevel( 20 ); // base level is 10
	m_iHPRem = m_iHPTot;
	m_iBaseDamageAbsorption = 50;
	m_iRadius = 15;

	Weapon *wea = new IntrinsicWeapon(IW1, 90, 30, 20, 1, 50, "Chomp");
	Use( wea );

	m_iCurrentSpeed = m_iBaseSpeed = 130;

}

Dragon::~Dragon() { 
	if (m_pTraversable != NULL) delete m_pTraversable, m_pTraversable = NULL;

	m_iCnt[m_iGender]--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if ((m_iCnt[0]+m_iCnt[1])==0) { // delete sounds
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	if (m_iCnt[m_iGender] == 0) {
		if (m_pPlayerImages[m_iGender] != NULL) delete m_pPlayerImages[m_iGender];
		m_pPlayerImages[m_iGender] = NULL;
	}
}

int Dragon::UpdateMovement( int iChangeType, int iMovementType ) {
	//int iRet = Player::UpdateMovement( iChangeType, iMovementType );
	int iRet = 0;
	m_iMovementCount++;
	int iCnt = 15;  if (m_iRunning) iCnt = 45;
	if (m_iMovementCount>=iCnt) {
		m_iMovementCount = 0;

		PlayerImages *pPI = GetPlayerImages();
		if (pPI != NULL) {
			if (++m_iImageNum > pPI->m_iNumActions[m_iMovementType]-1) {
				m_iImageNum = 0;
				iRet = 1; // trigger sounds
			}

		} 
	}

	if (iRet) {
		WingSound();
	}
	return iRet;
}

int Dragon::CreatePages( CPropertySheet &propSheet ) {

	Player::CreatePages( propSheet );

	CPropDragon *pDragon = new CPropDragon();
	pDragon->m_pDragon = this;
	pDragon->m_iTransportNum = m_iKeyNum;
	propSheet.AddPage( pDragon );

	return 1;
}

int Dragon::InfoFromPages( CPropertySheet &propSheet ) {

	Player::InfoFromPages( propSheet );

	CPropDragon *pDragon = (CPropDragon *) propSheet.GetPage( 0 );
	if (m_iKeyNum >= 0) {
		GetMainFrame()->RemoveFromKeys( this );
	}
	m_iKeyNum = pDragon->m_iTransportNum;
	if (m_iKeyNum >= 0) {
		GetMainFrame()->AddToKeys( this );
	}

	propSheet.RemovePage( 0 );
	delete pDragon;

	return 1;
}

int Dragon::ReceiveSignal( const int &iSignal, Player *pPlayer ) {

	if (pPlayer->Parent != NULL && pPlayer->Parent->m_pLeader != NULL)
		pPlayer = pPlayer->Parent->m_pLeader;

	if (pPlayer->m_iPlayerNum != m_iOwnedBy && m_iOwnedBy != -1 && iSignal!=3) {
		// don't own it
		DDMessageBox("This Dragon is not yours!");
		return 0;
	}

	// switch states
	if (iSignal == -1) 
		m_iOpen = !m_iOpen;
	else m_iOpen = iSignal;

	CMainFrame *pMainFrame = GetMainFrame();
	MapMaster *map_master = pMainFrame->map_master;
	if (m_iOpen) { // bridge is up, move stuff off middle

		// grab all people in group operating boat and throw 'em on

		Group *pParent = pPlayer->Parent;
		app_assert( pParent != NULL);
		POSITION POS = pParent->GetHeadPosition();
		CPoint3D ptPos = m_pHolder->pos;
		while (POS != NULL) {
			Member *pMem = (Member *) pParent->GetNext( POS );
			app_assert( pMem->Type() == PLAYER);
			if (pMem->Type() != PLAYER) continue;
			Player *pPlayer1 = (Player *) pMem;
			if (pPlayer1->m_iInactive) continue;
			map_master->UpdateCell(pPlayer1->pos, ptPos, pPlayer1->m_pHolder ); //&Ignore );

			CPoint ptCellNew = map_master->SetCell( pPlayer1->m_pHolder->pos );
			if (!m_pTraversable->m_Traversing.Find( pPlayer1->m_pHolder ))
				m_pTraversable->m_Traversing.Insert( pPlayer1->m_pHolder, ptCellNew.x, ptCellNew.y );
		}

		// note that items cannot be dropped in bridges (I don't think)
		// so its only players that have to be moved
		POS = m_pTraversable->m_Traversing.GetHeadPosition();
		while (POS != NULL) {
			ObjectHolder *pOH = m_pTraversable->m_Traversing.GetNext( POS );
			Object *pObj = (*pOH)();

			//if (pObj != m_pMast) 
			pObj->m_iHidden = -1;
			pObj->m_cWhere |= WATER_OBJECT;
			if (pObj->Type() == PLAYER) {
				Player *pPlay = (Player *) pObj;
				CPoint3D pt3D = pPlay->pos;  pt3D.z = 100; // into the air
				map_master->UpdateCell( pPlay->pos, pt3D, pOH ); //&Ignore );
				if (pPlayer->control_player < 0) {
					CMainFrame *pMainFrame = GetMainFrame();
					pMainFrame->m_ptMap = pPlayer->pos;
					if ((map_master->UpdateOHList( pMainFrame->m_ptMap )) == -3) {
						//pMainFrame->Load();
						SetLoaded( 1 );
					}
				}
			}
		}
		// set player's control over ship
		pPlayer->m_pDriving = this;
		pPlayer->m_iDrivingNum = m_iKeyNum;
	} else {
		POSITION POS = m_pTraversable->m_Traversing.GetHeadPosition();
		while (POS != NULL) {
			ObjectHolder *pOH = m_pTraversable->m_Traversing.GetNext( POS );
			Object *pObj = (*pOH)();

			pObj->m_iHidden = 0;
			pObj->m_cWhere = LAND_OBJECT;
			if (pObj->Type() == PLAYER) {
				Player *pPlay = (Player *) pObj;
				CPoint3D pt3D = pPlay->pos;  pt3D.z = 0; // onto the ground
				map_master->UpdateCell( pPlay->pos, pt3D, pOH ); //&Ignore );
				if (pPlayer->control_player < 0) {
					CMainFrame *pMainFrame = GetMainFrame();
					pMainFrame->m_ptMap = pPlayer->pos;
					if ((map_master->UpdateOHList( pMainFrame->m_ptMap )) == -3) {
						//pMainFrame->Load();
						SetLoaded( 1 );
					}
				}
			}
		}
		m_pTraversable->m_Traversing.Clear();

		pPlayer->m_pDriving = NULL;
		pPlayer->m_iDrivingNum = -1;
	}

	return 1;
}


void Dragon::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 

	m_pTraversable->AddToMap( ptCell, ptPos );

	// move all items along with the Ship
	if (1 || m_ptLast != ptPos) {
		CObList List;
		MapMaster *map_master = GetMapMaster();
		POSITION POS = m_pTraversable->m_Traversing.GetHeadPosition();
		while (POS != NULL) {
			ObjectHolder *pOH = (ObjectHolder *) m_pTraversable->m_Traversing.GetNext( POS );
			List.AddHead( pOH );
			map_master->Remove( pOH->pos, pOH );
		}

		m_pTraversable->m_Traversing.Clear();

		CPoint ptDiff = ptPos - m_ptLast;
		MapMaster *pMapMaster = (MapMaster *) GetMapMaster();
		if (ptDiff.x >= pMapMaster->halfworldx) ptDiff.x -= pMapMaster->worldx;
		if (ptDiff.y >= pMapMaster->halfworldy) ptDiff.y -= pMapMaster->worldy;
		if (ptDiff.x < -pMapMaster->halfworldx) ptDiff.x += pMapMaster->worldx;
		if (ptDiff.y < -pMapMaster->halfworldy) ptDiff.y += pMapMaster->worldy;

		POS = List.GetHeadPosition();
		CObList Ignore;  Ignore.AddHead( this );

        int xLoc, yLoc, deltaX, deltaY;
		xLoc = ptPos.x;
		yLoc = ptPos.y;
		deltaX = 40;
		deltaY = 10;

        while (POS != NULL) {
			ObjectHolder *pOH = (ObjectHolder *) List.GetNext( POS );
			if (pOH->ob == this) {
				continue;
			}
			CPoint3D *ptOld = &(pOH->pos);
			if (pOH->Type() == PLAYER) {
				Player *pPlayer = (Player *) (pOH->ob);
				ptOld = &(pPlayer->pos);
			}
 			CPoint3D ptNew3D = pOH->pos + ptDiff;
  			if (ptNew3D.x - xLoc > map_master->halfworldx) ptNew3D.x -= map_master->worldx;
  			if (ptNew3D.x - xLoc < -map_master->halfworldx) ptNew3D.x += map_master->worldx;
  			if (ptNew3D.y - yLoc > map_master->halfworldy) ptNew3D.y -= map_master->worldy;
  			if (ptNew3D.y - yLoc < -map_master->halfworldy) ptNew3D.y += map_master->worldy;
            while (abs(ptNew3D.x - xLoc ) > deltaX) {
              ptNew3D.x = (ptNew3D.x + xLoc) / 2;
            }
            while (abs(ptNew3D.y - yLoc) > deltaY) {
              ptNew3D.y = (ptNew3D.y + yLoc) / 2;
			}
			CPoint ptCellNew = map_master->SetCell( ptNew3D );
			map_master->UpdateCell( *ptOld, ptNew3D, pOH ); //&Ignore );
			if (!m_pTraversable->m_Traversing.Find( pOH ))
				m_pTraversable->m_Traversing.Insert( pOH, ptCellNew.x, ptCellNew.y );
			if (pOH->Type() == PLAYER) {
				Player *pPlayer = (Player *) (pOH->ob);
				if (pPlayer->control_player < 0) {
					CMainFrame *pMainFrame = GetMainFrame();
					pMainFrame->m_ptMap = pPlayer->pos;
					if ((map_master->UpdateOHList( pMainFrame->m_ptMap )) == -3) {
						//pMainFrame->Load();
						SetLoaded( 1 );
					}
				}
			}
		}
		m_ptLast = ptPos;
	}
}

/*
void Dragon::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 

	m_pTraversable->AddToMap( ptCell, ptPos );

	// move all items along with the Ship
	if (1 || m_ptLast != ptPos) {
		CObList List;
		MapMaster *map_master = GetMapMaster();
		POSITION POS = m_pTraversable->m_Traversing.GetHeadPosition();
		while (POS != NULL) {
			ObjectHolder *pOH = (ObjectHolder *) m_pTraversable->m_Traversing.GetNext( POS );
			List.AddHead( pOH );
			map_master->Remove( pOH->pos, pOH );
		}

		m_pTraversable->m_Traversing.Clear();

		CPoint ptDiff = ptPos - m_ptLast;
		MapMaster *pMapMaster = (MapMaster *) GetMapMaster();
		if (ptDiff.x >= pMapMaster->halfworldx) ptDiff.x -= pMapMaster->worldx;
		if (ptDiff.y >= pMapMaster->halfworldy) ptDiff.y -= pMapMaster->worldy;
		if (ptDiff.x < -pMapMaster->halfworldx) ptDiff.x += pMapMaster->worldx;
		if (ptDiff.y < -pMapMaster->halfworldy) ptDiff.y += pMapMaster->worldy;

		POS = List.GetHeadPosition();
		CObList Ignore;  Ignore.AddHead( this );
        int xLoc = ptPos.x;

        while (POS != NULL) {
			ObjectHolder *pOH = (ObjectHolder *) List.GetNext( POS );
			if (pOH->ob == this) {
				continue;
			}
			CPoint3D *ptOld = &(pOH->pos);
			if (pOH->Type() == PLAYER) {
				Player *pPlayer = (Player *) (pOH->ob);
				ptOld = &(pPlayer->pos);
			}
 			CPoint3D ptNew3D = pOH->pos + ptDiff;
			ptNew3D.z = 100;
            if (abs(ptNew3D.x - xLoc ) > CELLX / 3) {
              ptNew3D.x = (ptNew3D.x + xLoc) / 2;
            }
            if (abs(ptNew3D.y - ptPos.y) > CELLY / 3) {
              ptNew3D.y = (ptNew3D.y + ptPos.y) / 2;
            }
			CPoint ptCellNew = map_master->SetCell( ptNew3D );
			map_master->UpdateCell( *ptOld, ptNew3D, pOH ); //&Ignore );
			if (!m_pTraversable->m_Traversing.Find( pOH ))
				m_pTraversable->m_Traversing.Insert( pOH, ptCellNew.x, ptCellNew.y );
			if (pOH->Type() == PLAYER) {
				Player *pPlayer = (Player *) (pOH->ob);
				if (pPlayer->control_player < 0) {
					CMainFrame *pMainFrame = GetMainFrame();
					pMainFrame->m_ptMap = pPlayer->pos;
					if ((map_master->UpdateOHList( pMainFrame->m_ptMap )) == -3) {
						//pMainFrame->Load();
						SetLoaded( 1 );
					}
				}
			}
		}
		m_ptLast = ptPos;
	}
}
*/

int Dragon::MoveDo(unsigned long time, CPoint pt, MapMaster *map_master, int iNumCalls) {
	if (m_iOpen) {
		return 1; // rider has control
	} else return Player::MoveDo( time, pt, map_master, iNumCalls );
}

int Dragon::SetPath( CPoint ptTarget, MapMaster *map_master, unsigned long true_time, 
					int &iMoveFast, Object *pIgnore, int iForce ) {
	if (m_iOpen) {
		return 1; // rider has control
	} else return Player::SetPath( ptTarget, map_master, true_time, iMoveFast, pIgnore, iForce );
}


int CallDragon::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) pObj = pCaster;
	Experience( pCaster, NULL, ANYONE );
	CMainFrame *pMainFrame = GetMainFrame();
	MapMaster *pMapMaster = GetMapMaster();
	if (pMainFrame->m_szWorldName != CString("World")) {
		DDMessageBox( "Spell cannot be cast here." );
		return 2;
	}

	CPoint3D ptCast = pCaster->pos;
	CPoint ptCastCell = pMapMaster->SetCell( ptCast );
	if (ptCastCell.x < pMapMaster->tx) ptCastCell.x += pMapMaster->worldcellx;
	if (ptCastCell.y < pMapMaster->ty) ptCastCell.y += pMapMaster->worldcelly;
	int dx = ptCastCell.x - pMapMaster->tx, dy = ptCastCell.y - pMapMaster->ty;

	int &iRoadNum = pMapMaster->cellarray[dx][dy].m_iRoadNum;
	if (iRoadNum == MapCell::DIRT || 
		iRoadNum == MapCell::WOOD ||
		iRoadNum == MapCell::BRICK ||
		iRoadNum == MapCell::WATER ||
		iRoadNum == MapCell::WATER_STORM ) {
		DDMessageBox( "Spell cannot be cast here." );
		return 2;
	}

	if (pMainFrame->PlayerArray.GetSize() > 592) {
		if (pMainFrame->PlayerArray[592] != NULL) {
			DDMessageBox( "Dragon already here." );
			return 2;
		}
	}

	Dragon *pDragon = new Dragon();
	if (::rand()%2) { // 50/50 chance of boy/girl
		// female
		pDragon->special_name = CString( "Dragon - Kaerol" );
		pDragon->SetGender( Player::FEMALE );
		pDragon->MessageNodeName = CString( "DRAGON_RIDE" );
		pDragon->MessageFileName = CString( "Winds.smb" );
	} else {
		// female
		pDragon->special_name = CString( "Dragon - Earthling" );
		pDragon->SetGender( Player::MALE );
		pDragon->MessageNodeName = CString( "DRAGON_RIDE" );
		pDragon->MessageFileName = CString( "Winds.smb" );
	}

	// pull from player array by setting entry to Null
	if (pMainFrame != NULL) {
		if (pDragon->m_iPlayerNum > -1 && pMainFrame->PlayerArray.GetSize() > pDragon->m_iPlayerNum) 
			pMainFrame->PlayerArray.SetAt( pDragon->m_iPlayerNum, NULL );
	}
	pDragon->m_iPlayerNum = pDragon->m_iKeyNum = 592;  // player num 592
	pMainFrame->AddToKeys( pDragon );
	pDragon->AddToPlayerArray( pDragon->m_iPlayerNum );
	CPoint3D ptPos = pMainFrame->traveller->pos;
	pDragon->m_pHolder = new ObjectHolder( ptPos, pDragon );
	CObList Ignore;
	int iOK = 0, i = -5, j = -5;
	while (!iOK) {
		CPoint3D ptInsert = ptPos + CPoint3D( 10 * i, 10 * j, 0 );
		pDragon->m_pHolder->pos = pDragon->pos = ptInsert;
		iOK = GetMapMaster()->Insert( ptInsert, pDragon->m_pHolder, Ignore );
		i++;
		if (i==6) i=-5, j++;
		if (j==6) break;
	}
	Group *pGroup = (Group *) pMainFrame->GroupArray[ 40 ]; // 40 is Isle of Winds
	if (pGroup == NULL) iOK = 0;
	if (!iOK) {
		GetMapMaster()->Remove( pDragon->m_pHolder->pos, pDragon->m_pHolder );
		delete pDragon->m_pHolder;
		delete pDragon;
		return 2;
	}

	pGroup->AddMember( pDragon );
	Player *traveller = pMainFrame->traveller;
	if (traveller && traveller->hostile && traveller->defender) {
		Group *pGroup1 = traveller->Parent;
		Group *pGroup2 = traveller->defender->Parent;
		if (pGroup1 && pGroup2) {
			pGroup1->SetHostile( 0, pGroup2 );
			pGroup2->SetHostile( 0, pGroup1 );
		}
	}

	CTalkWnd *pTalk = new CTalkWnd( pMainFrame->traveller, pDragon, pMainFrame );

	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}


void Dragon::ModifyPlayer() {
	m_pMagicProp->m_iGrounded = 100;  // proof against lightning bolts :)
}

