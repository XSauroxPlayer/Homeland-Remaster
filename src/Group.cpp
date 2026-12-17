#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "object.h"
#include "bitmap.h"

#include <math.h>
#include "defs.h" 
#include "Group.h" 
#include "Obj_hold.h"
#include "Map.h"
#include "MapCell.h"
#include "player.h"
#include "pevent.h"
#include "UnusedNumber.h"
#include "AStar.h"
#include "PlayerMove.h"
#include "Globals.h"
 
Group::Group(CString name) : Member(name) {
	m_pLeader = NULL;
	strategy = 0;
	m_iGroupNum = -1;
	m_iLeader = -1;
}

Object *Group::Duplicate() {
	CRuntimeClass* pRuntimeClass = GetRuntimeClass();
	Object *pNewObject = (Object *) pRuntimeClass->CreateObject();

	Group *pGroup = (Group *) pNewObject;
	*pGroup = *this;
	return pGroup;
}

Group::~Group() { 
	Delete_Entries();

	// pull from group array by setting entry to Null
	if (m_iGroupNum >0) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (pMainFrame != NULL) pMainFrame->GroupArray.SetAt( m_iGroupNum, NULL );
	}
}

Group::Group( const Group &grp ) : Member("Group") { 
	m_pLeader = NULL;
	m_iGroupNum = -1;
	m_iLeader = -1;

	*this = grp; 
};
	
Group &Group::operator=( const Group &group ) {
	strategy = group.strategy;

	POSITION POS = group.member.GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = (Member *) group.member.GetNext( POS );
		// create duplicate object
		Member *pNewMem = (Member *) pMem->Duplicate();

		AddMember( pNewMem );
		pNewMem->m_bRandomEncounter = pMem->m_bRandomEncounter;
		m_bRandomEncounter = group.m_bRandomEncounter;

		// still need to set leader
		if (group.m_pLeader == pMem) {
			m_pLeader = (Player *) pNewMem;
			m_iLeader = ((Player *) pNewMem)->m_iPlayerNum;
		}
	}
	return *this;
}


IMPLEMENT_SERIAL( Group, Member, VERSIONABLE_SCHEMA|2 );

void Group::Serialize( CArchive &ar ) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Member));
	Member::Serialize( ar );
	if (ar.IsStoring()) {
		ar << m_iGroupNum;
		ar << m_iLeader;
		if (m_bRandomEncounter) member.Serialize( ar );
	} else {
		ar >> m_iGroupNum;
		if (!m_bRandomEncounter) AddToGroupArray( m_iGroupNum );
		if (nVersion > 1) ar >> m_iLeader;
		if (m_bRandomEncounter) {
			// cannot simply serialize, or the AddMember stuff won't get done...
			// stuff like Parent getting set, getting count right, etc.
			CObList Temp;
			Temp.Serialize( ar );
			while (!Temp.IsEmpty()) {
				// go in reverse order so it loads in same order as saved
				Member *pMem = (Member *) Temp.RemoveTail(); 
				AddMember( pMem );
			}
		}
	}

}

void Group::AddToMap( CPoint pt, int iFirst ) {
	CMainFrame *pMainFrame = GetMainFrame();

	// pick a group number
	m_iInGroup = -1;
	for (int i=-2; i>-1000; i--) {
		POSITION POS2 = pMainFrame->RandomEncounters->GetHeadPosition();
		int iFound = 0;
		while (POS2 != NULL && !iFound) {
			Member *pMem2 = (Member *) pMainFrame->RandomEncounters->GetNext( POS2 );
			if (pMem2->Type() == GROUP) {
				Group *pGroup = (Group *) pMem2;
				if (pGroup->m_iInGroup == i) {
					iFound = 1;
				}
			}
		}
		if (!iFound) { // make a new group
			m_iInGroup = i; 
			i = -1000;
		}
	}


	POSITION POS = member.GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = (Member *) member.GetNext( POS );

		if ( pMem->IsKindOf( RUNTIME_CLASS( Player ) ) ) {
			MapMaster *map_master = GetMapMaster();
			Player *pPlayer = (Player *) pMem;
			int iNum = pMainFrame->m_pRandomPlayerNums->Retrieve();
			if (iNum==0) {
				delete pPlayer;
				continue;
			}
			pPlayer->m_iPlayerNum = iNum;
			pPlayer->pos += pt; // offset to current position
			if (pPlayer->m_pHolder == NULL) {
				pPlayer->m_pHolder = new ObjectHolder( pPlayer->pos, pPlayer );
				CObList Ignore;
				map_master->Insert( pPlayer->pos, pPlayer->m_pHolder, Ignore );
				pPlayer->pos = pPlayer->m_pHolder->pos;
			} else {
				CPoint3D oldpos = pPlayer->m_pHolder->pos;
				pPlayer->m_pHolder->pos = pPlayer->pos;
				map_master->UpdateCell( oldpos, pPlayer->m_pHolder->pos, pPlayer->m_pHolder );
			}

			// now set random movements
			// first get current position
			CPoint ptCell = map_master->SetCell( pPlayer->pos );
			// pick a number of points to add
			int cx = ptCell.x - map_master->tx;
			int cy = ptCell.y - map_master->ty;
			int iRand = 2 + ::rand() % 3, iCnt1 = 0, iCnt2 = 0;

			// add current position to move list
			PlayerMoveTo *pMove = new PlayerMoveTo( ptCell.x, ptCell.y );
			pPlayer->m_MovesList.AddHead( pMove );
			pPlayer->m_ptStayInCell = ptCell;

			// add random points to move list
			while (iCnt1 < iRand && iCnt2 < 2000) {
				iCnt2++;
				// pick a nearby point
				CPoint ptNearby( ptCell.x - 5 + ::rand()%10, ptCell.y - 5 + ::rand()%10 );

				// test to see whether land types are same
				int cx2 = ptNearby.x - pMainFrame->map_master->tx;
				int cy2 = ptNearby.y - pMainFrame->map_master->ty;
				if (cx2 < 0 || cx2 >= map_master->wide || 
					cy2 < 0 || cy2 >= map_master->high) continue;
				if ( map_master->cellarray[cx][cy].land != map_master->cellarray[cx2][cy2].land ) {
					continue;
				}

				// test to see if there is a path to this point
				Path pPath;
				pPath.Init( ptCell.x, ptCell.y, ptNearby.x, ptNearby.y, map_master );

				if (pPath.IsValidPath() && pPath.GetLength() < 16) {
					// see if its already in the list
					CObList &Moves = pPlayer->m_MovesList;
					POSITION POS = Moves.GetHeadPosition();
					int iFound = 0;
					while (POS != NULL) {
						PlayerMoveTo *pMoveTo = (PlayerMoveTo *) Moves.GetNext( POS );
						if (pMoveTo->x == ptNearby.x && pMoveTo->y == ptNearby.y) iFound = 1;
					}

					if (!iFound) {
						// add it to the list
						iCnt1++;
						pMove = new PlayerMoveTo( ptNearby.x, ptNearby.y );
						pPlayer->m_MovesList.AddHead( pMove );
					}
				}
			}

		} else if (pMem->IsKindOf( RUNTIME_CLASS( Group ) ) ) {
			Group *pGroup = (Group *) pMem;
			pGroup->AddToMap( pt, 0 ); // zero 'cause its not the first, so don't want to add
								   // it to RandomEncounters
		}
		pMem->m_iInGroup = m_iInGroup;

	}
	if (!iFirst ) return;
	pMainFrame->RandomEncounters->AddMember( this );

}

void Group::AddToGroupArray( int which ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CObArray &GroupArray = pMainFrame->GroupArray;
	if (which == -1) {
		m_iGroupNum = GroupArray.GetSize();
	} else m_iGroupNum = which;
	// put in player array
	while ( GroupArray.GetSize() - 1 < m_iGroupNum ) GroupArray.Add( NULL );
	GroupArray.SetAtGrow( m_iGroupNum, this );
}

void Group::CalcBoundingBox() {
	// first pick one for center
	POSITION pos = member.GetHeadPosition();
	if (pos == NULL) return;  // no members: nothing to bound (first was used uninitialised)
	Member *first = (Member *) member.GetAt( pos );

	// now reset and get l, b, t, r
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	int l=first->pos.x, r=first->pos.x, t=first->pos.y, b=first->pos.y;
	for (; pos!=NULL; member.GetNext( pos )) {
		Member *mem = (Member *) GetAt( pos );
		if (mem->Type() == GROUP) {
			Group *pGrp = (Group *) mem;
			CRect &bb = pGrp->BoundingBox;
			if (bb.TopLeft().x < l) l = bb.TopLeft().x;
			if (bb.TopLeft().y < t) t = bb.TopLeft().y;
			if (bb.BottomRight().x > r) r = bb.BottomRight().x;
			if (bb.BottomRight().y > b) b = bb.BottomRight().y;
		} else if (mem->Type() == PLAYER) {
			CPoint &p1 = mem->pos;
			if (p1.x < l) l = p1.x;
			if (p1.y < t) t = p1.y;
			if (p1.x > r) r = p1.x;
			if (p1.y > b) b = p1.y;
		}
	}

	BoundingBox = CRect( l, t, r, b);

}

int Group::PassBack(int change) {
   m_iHPRem -= change;
   if (Parent) Parent->PassBack( change );
   return 1;
}
   
int Group::CheckStatus() {
	m_iHPRem = 0;
	if (GetCount()) {
		POSITION pos = member.GetHeadPosition();
		for (; pos!=NULL; member.GetNext( pos )) {
			Member *mem = (Member *) member.GetAt( pos );
			m_iHPRem += mem->CheckStatus();
		}
	}
	return m_iHPRem ;
}
   
int Group::Amount() {
   int gold = 1;
   //if (count) 
      //for (member.First(); !member; member++) gold += member()->Amount();
   return gold;
}

int Group::Find( Member *m ) {
	int found = 0;
	POSITION pos = member.GetHeadPosition();
	for (; pos != NULL; member.GetNext( pos )) {
		Member *mem = (Member *) member.GetAt( pos );
		if (mem->Type() == GROUP) {
			if ( ( (Group *) mem )->Find( m ) ) {
				found = 1;
				return found;
			}
		}
		if (mem == m ) {
			found = 1;
			return found;
		} else if (mem->Type() == PLAYER && m->Type() == PLAYER) {
			Player *pPlayer1 = (Player *) mem;
			Player *pPlayer2 = (Player *) m;
			if (pPlayer1->m_iPlayerNum == pPlayer2->m_iPlayerNum && pPlayer1->m_iPlayerNum >=0) {
				found = 1;
				return found;
			}
		}
	}
	return found;
}

double Group::Experience() {
	double e = 0.0;
	if (GetCount()) {
		POSITION pos = member.GetHeadPosition();
		for (; pos != NULL; member.GetNext( pos )) {
			Member *mem = (Member *) member.GetAt( pos );
			e += mem->Experience();
		}
	}
	return e;
}

int Group::DistributeDefaultAction(int ac) {
	POSITION pos = member.GetHeadPosition();
	for (;pos!=NULL; member.GetNext( pos )) {
		Member *mem = (Member *) member.GetAt( pos );
		if (mem->Type() == GROUP) {
			( (Group *) mem )->DistributeDefaultAction( ac );
		}
		else if (mem->Type() == PLAYER) {
			Player *pl = (Player *) mem;
			pl->default_action = ac;
		}
	}
	return 1;
}

int Group::DistributeEvent(ObjectEvent &oe) {
	POSITION pos = member.GetHeadPosition();
	for (;pos!=NULL; member.GetNext( pos )) {
		Member *mem = (Member *) member.GetAt( pos );
		if (mem->Type() == GROUP) {
			( (Group *) mem )->DistributeEvent( oe );
		}
		else if (mem->Type() == PLAYER) {
			Player *pl = (Player *) mem;
			pl->event_queue->Add( oe );
		}
	}
	return 1;
}

int Group::IsUsingVisibleMagic() {
	POSITION pos = member.GetHeadPosition();
	for (;pos!=NULL; member.GetNext( pos )) {
		Member *mem = (Member *) member.GetAt( pos );
		if (mem->Type() == GROUP) {
			if (( (Group *) mem )->IsUsingVisibleMagic()) return 1;
		}
		else if (mem->Type() == PLAYER) {
			Player *pl = (Player *) mem;
			if (pl->IsUsingVisibleMagic()) return 1;
		}
	}
	return 0;
}

int Group::GetCount() { 
   return member.GetCount();
} 

CPoint Group::GetLeaderPosition( Player *pPlayer ) {
	if (m_pLeader != NULL) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		int iWhich, iDir;
		CPoint Offset(0, 0);
		if (pMainFrame->IsOffset( pPlayer, iWhich, iDir) && 
			pPlayer == pMainFrame->traveller) 
			Offset = pMainFrame->GetOffsetVector( iWhich, iDir );
		pPlayer->ptLeaderPos = m_pLeader->pos - Offset;
		return pPlayer->ptLeaderPos;
	} else return CPoint(-1, -1);
}

int Group::Do(unsigned long time, MapMaster *map_master) {
	POSITION pos = member.GetHeadPosition();
	while (pos!=NULL) {
		Member *pMem = (Member *) member.GetNext( pos );
		if (pMem->Type() == PLAYER) {  // lets play follow-the-leader
			Player *pPlayer = (Player *) pMem;
			if (m_pLeader != NULL) {
				CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
				int iWhich, iDir;
				CPoint Offset(0, 0);
				if (pMainFrame->IsOffset( pPlayer, iWhich, iDir) && 
					pPlayer == pMainFrame->traveller) 
					Offset = pMainFrame->GetOffsetVector( iWhich, iDir );
				pPlayer->ptLeaderPos = m_pLeader->pos - Offset;
			}
		}
		int done = pMem->Do(time, map_master );
		if (done == -2) {
			// get rid of it
			RemoveMember( pMem );
			/*
			if (pMem->Type() == PLAYER) {
				CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
				Player *pPlayer = (Player *) pMem;
				pMainFrame->map_master->Remove( pPlayer->m_pHolder->pos, pPlayer->m_pHolder );
				delete pPlayer->m_pHolder;
			}
			delete pMem;
			*/
		}
		if (done == -3 || HasLoaded()) { // a Load() has occurred, lets get out of here...
			if (HasLoaded()) SetLoaded( 0 ); // done with it
			return -3;
			//pos = NULL; 
		}
		if (done == -4) {
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			if (pMainFrame->RandomEncounters == pMem) return 1; // don't delete the major group
			RemoveMember( pMem );
			if (pMem->Type() == PLAYER) { // remove from map
				Player *pPlayer = (Player *) pMem;
				if (pPlayer->m_iPlayerNum > 0) pMainFrame->PlayerArray[pPlayer->m_iPlayerNum] = NULL;
				if (pPlayer->m_pHolder != NULL) {
					pMainFrame->map_master->Remove( pPlayer->m_pHolder->pos, pPlayer->m_pHolder );
					if (pMainFrame->m_pTargetHolder == pPlayer->m_pHolder) pMainFrame->m_pTargetHolder = NULL;
					pPlayer->m_pHolder->Activate();
					delete pPlayer->m_pHolder;
				}
			}
			delete pMem;
		}
	}
	if (IsEmpty() && m_bRandomEncounter) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (pMainFrame->RandomEncounters == this) return 1; // don't delete the major group
		return -4;
	}
	return 1;
}

void Group::GetPlayers( CObList &List ) {
	POSITION POS = member.GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = (Member *) member.GetNext( POS );
		if (pMem->Type() == PLAYER) List.AddHead( pMem );
		else if (pMem->Type() == GROUP) ((Group *) pMem)->GetPlayers( List );
	}
}

void Group::Delete_Entries() {
	while (!member.IsEmpty() ) {
		Member *mem = (Member *) member.RemoveHead();
		if (mem->Type() == GROUP) {
			Group *grp = (Group *) mem; 
			grp->Delete_Entries();
		} else {
			Player *pPlayer = (Player *) mem;
			if (pPlayer->m_pHolder != NULL) {
				CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
				if (pMainFrame != NULL) 
					pMainFrame->map_master->Remove( pPlayer->m_pHolder->pos, pPlayer->m_pHolder );
				delete pPlayer->m_pHolder;
				pPlayer->m_pHolder = NULL;
			}
		}
		delete mem;
	}
}

Group &Group::AddMember(Member *pMem) { 
	// make sure mem is not already in group
	POSITION POS = member.Find( pMem );
	if (POS != NULL) return *this;

	if (pMem->Type() == GROUP) {
		pMem->Parent = this;
		member.AddHead( pMem ); 
		m_iHPRem = CheckStatus();
		return *this;
	}
	
	//if (!m_bRandomEncounter) 
	if (pMem->m_iInGroup < -1) {
		if (pMem->m_iInGroup != m_iInGroup) {
			// scan through the list
			POSITION POS2 = member.GetHeadPosition();
			int iFound = 0;
			while (POS2 != NULL) {
				Member *pMem2 = (Member *) member.GetNext( POS2 );
				if (pMem2->Type() == GROUP) {
					Group *pGroup = (Group *) pMem2;
					if (pGroup->m_iInGroup == pMem->m_iInGroup) {
						iFound = 1;
						pGroup->AddMember( pMem );
					}
				}
			}
			if (!iFound) { // make a new group
				Group *pGroup = new Group("Random");
				pGroup->m_iInGroup = pMem->m_iInGroup;
				AddMember( pGroup );
				pGroup->AddMember( pMem );
			}
		} else { // don't set pMem->m_iInGroup = m_iGroupNum... for m_iGorupNum is still -1
			pMem->Parent = this;
			member.AddHead( pMem ); 
			m_iHPRem = CheckStatus();
		}
		return *this;
	}

	pMem->m_iInGroup = m_iGroupNum;


	pMem->Parent = this;
	member.AddHead( pMem ); 
	m_iHPRem = CheckStatus();
	return *this; 
} 
 
Group &Group::AddMemberLast(Member *mem) { 
	// make sure mem is not already in group
	POSITION POS = member.Find( mem );
	if (POS != NULL) return *this;

	member.AddTail( mem ); 
	if (!m_bRandomEncounter) mem->m_iInGroup = m_iGroupNum;
	//if (mem->Parent == NULL) {
		mem->Parent = this;
	//}
	m_iHPRem = CheckStatus();
	return *this; 
} 
 
Group &Group::RemoveMember(Member *mem) { 
	int done = 0;
	POSITION pos = member.GetHeadPosition(), pos2;
	while ( (pos2 = pos)!=NULL ) {
		Member *mem2 = (Member *) member.GetNext( pos );
		if (mem == mem2) {
			member.RemoveAt( pos2 );
			mem->Parent = NULL;
            ((Player*) mem)->control_player = 0;
			break;
		} else if (mem2->Type() == GROUP) {
			Group *grp = (Group *) mem2;
			grp->RemoveMember( mem );
		}
   }
   return *this; 
} 
 
void Group::MoveToGroup(Group &grp, Member *mem) { 
	mem->Parent = &grp;
	RemoveMember( mem );
	grp.AddMember( mem );
} 
 

int Group::ActivelySearch(Player *pPlayerSearching) { 

	// start gathering statistics
	int iNewWithinReach = 0, iWithinReach = 0;
	int iWasWithinReach = 0;
	int iTot = 0;

	Group *pGroupSearching = pPlayerSearching->Parent;
	app_assert( pGroupSearching != NULL );

	POSITION POS = member.GetHeadPosition();
	while ( POS != NULL ) {
		Member *pMem = (Member *) member.GetNext( POS );
		if (pMem->Type() == GROUP) {
			Group *pGrp = (Group *) pMem;
			if (pGrp != pGroupSearching)
				pGrp->ActivelySearch( pPlayerSearching );
		} else {
			iTot++;
			Player *pPlayer = (Player *) pMem;
			int iIsVisible = pPlayerSearching->IsPlayerVisible( pPlayer );
			if ( iIsVisible == 2) {
				iWithinReach++;
				if (!pPlayer->hostile) iNewWithinReach++;
			} else if (iIsVisible == 0) {
				if (pPlayer->hostile==1) iWasWithinReach++;
			}
		}
	}

	if (iNewWithinReach) { // have groups fight
		this->SetHostile( 1, pGroupSearching );
		pGroupSearching->SetHostile( 1, this );
		pGroupSearching->Attack( this );
	}

	if (iWasWithinReach && !iWithinReach) { // no players are within reach
		this->SetHostile( 0, pGroupSearching );
		pGroupSearching->SetHostile( 0, this );
	}

	return 1;
} 

CString PullOffCount( const CString &szStr ) {
	int iWhiteSpace = szStr.Find("(");
	if (iWhiteSpace < 0) return szStr;
	else {
		CString szTmp = szStr.Left( iWhiteSpace );
		szTmp.TrimRight();
		return szTmp;
	}
}

BOOL Group::FindItem(Object * & pObj, Player * & pPlayer, CString & name, int iSearch) {
  CObList  items;
  Member  *pMem = NULL;
  POSITION pos = GetHeadPosition(),
           pos2;

        // we'll either find it return true
        //   or run out of players and return false
  while (true) {
    pPlayer = NULL;
          // get next 'player'
    while (pos) {
      pMem = (Member *) GetNext (pos);
      if (pMem->Type() == PLAYER) {
        pPlayer = (Player *) pMem;
        break;  // while (pos)
      }
    }
          // out of players to try, party must not have it
    if (!pPlayer) {
      pObj = NULL;
      return false;
    }

    if (iSearch & 1) {
      pPlayer->GetAllItems (items);
    }  // value of 3 searches both groups
    if (iSearch & 2) {
      items.AddTail (&pPlayer->ArmourWorn);
      items.AddTail (&pPlayer->Using);
    }

    pos2 = items.GetHeadPosition();        
    while (pos2) {
      pObj = (Object *) items.GetNext (pos2);
              // we have a match, return variables are set. return true
      if (PullOffCount(pObj->GetSpecialName()) == name) {
        return true;
      }
    }
    items.RemoveAll ();
  }

}