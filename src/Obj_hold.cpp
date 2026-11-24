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
#include "obj_hold.h"
#include "member.h"
#include "player.h"
#include "Missile.h"
#include "Map.h"
#include "Walls.h"


ObjectHolder::~ObjectHolder() {
	if (ob != NULL) {
		/*
		if (ob->Type() == USEABLE) {
			if (( (Useable *) ob)->UType() == WEAPON) {
				if (( (Weapon *) ob)->WType() == MISSILE) {
					Missile *pMissile = (Missile *) ob;
					if (pMissile->m_pFiredMissile != NULL) pMissile->m_pFiredMissile->m_pHolder = NULL;
				}
			}
		}
		*/
		ob = NULL;
	}
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	if (pMainFrame->m_pTargetHolder == this) pMainFrame->m_pTargetHolder = NULL;
};

ObjectType ObjectHolder::Type() { 
	if (ob == NULL) return OBJECT;
	return ob->Type();
}

int ObjectHolder::Do(unsigned long int time, MapMaster *map_master) { 
	return ob->Do( time, map_master ); 
}


int ObjectHolder::Preceeds(ObjectHolder &oh, const int &iCellx, const int &iCelly, int iIgnoreIndependent ) {
	return (oh.Proceeds( *this, iCellx, iCelly, iIgnoreIndependent )) ? 1 : 0;
}

int farther( const CPoint &pt1, const CPoint &pt2 ) {
	int dd = (pt1.x * pt1.x + pt1.y * pt1.y) - (pt2.x * pt2.x + pt2.y * pt2.y);
	if (dd != 0) return (dd > 0);
	// just a hacky heuristic when they are symmetrical
	return (pt1.x > pt2.x);
}

int ObjectHolder::Proceeds(ObjectHolder &oh, const int &iCellx, const int &iCelly, int iIgnoreIndependent ) {
	if (ob->m_iIsRemoveable == -1) return 0; // rugs & carpets
	if (oh()->m_iIsRemoveable == -1) return 1;

	Image &im1 = *(ob->obstacle), &im2 = *(oh()->obstacle);
/*
	if (pos.x() * pos.x() + pos.y() * pos.y() >
	  oh.pos.x() * oh.pos.x() + oh.pos.y() * oh.pos.y() ) return 1;
	else return 0;
*/

	CRect r1( im1.GetObstacleRect() ), r2( im2.GetObstacleRect()  );
	CPoint p1Offset = pos - CPoint( iCellx * CELLX, iCelly * CELLY );
	CPoint p2Offset = oh.pos - CPoint( iCellx * CELLX, iCelly * CELLY );
	r1.OffsetRect( p1Offset );  
	r2.OffsetRect( p2Offset );
	CPoint pt1( r1.TopLeft() ), pt2( r2.TopLeft() );
/*
	pt1.x -= ( (pt1.x/CELLX)*CELLX );
	pt1.y -= ( (pt1.y/CELLY)*CELLY );
	pt2.x -= ( (pt2.x/CELLX)*CELLX );
	pt2.y -= ( (pt2.y/CELLY)*CELLY );
*/
	int iMin1, iMax1, iWhichMin1, iMin2, iMax2, iWhichMin2;
	if (pt1.x < pt1.y) {
		iMin1 = pt1.x;
		iMax1 = pt1.y;
		iWhichMin1=0;
	} else {
		iMin1 = pt1.y;
		iMax1 = pt1.x;
		iWhichMin1=1;
	}
	if (pt2.x < pt2.y) {
		iMin2 = pt2.x;
		iMax2 = pt2.y;
		iWhichMin2=0;
	} else {
		iMin2 = pt2.y;
		iMax2 = pt2.x;
		iWhichMin2=1;
	}

	int iWhichMin;
	if (iMin1 < iMin2) {
		iWhichMin = iWhichMin1;
	} else {
		iWhichMin = iWhichMin2;
	}
   
	if (iWhichMin == 0) { // x direction
		if (r1.left >= r2.right) {
			if (r2.top >= r1.bottom) { // swappable
				if (iIgnoreIndependent) return 0;
				//return farther( p1Offset, p2Offset );
				return farther( pt1, pt2 );
			}
			return 1;
		}
		if (r1.right <= r2.left) {
			if (r2.bottom <= r1.top) { // swappable
				if (iIgnoreIndependent) return 0;
				return farther( pt1, pt2 );
			}
			return 0;
		}
		if (r1.top >= r2.bottom) {
			return 1;
		}
		else return 0;
	} else { // y direction
		if (r1.top >= r2.bottom) {
			if (r1.right <= r2.left) { // swappable
				if (iIgnoreIndependent) return 0;
				return farther( pt1, pt2 );
			}
			return 1;
		}
		if (r1.bottom <= r2.top) {
			if (r1.left >= r2.right) { // swappable
				if (iIgnoreIndependent) return 0;
				return farther( pt1, pt2 );
			}
			return 0;
		}
		if (r1.left >= r2.right) {
			return 1;
		}
		else return 0;
	}

	if (iMin1 > iMin2) return 1;
	else if (iMin1 == iMin2) {
		if (iMax1 > iMax2) return 1;
		else return 0;
	} else return 0;

	return 1;
	/*
   // set the correct image
   if (ob != NULL) {
	   im1.whichx = ob->m_iWhichImageX;
	   im1.whichy = ob->m_iWhichImageY;
   }
   if (oh.ob != NULL) {
	   im2.whichx = oh.ob->m_iWhichImageX;
	   im2.whichy = oh.ob->m_iWhichImageY;
   }

  // check z direction first
   if (pos.z > oh.pos.z) return 1;
   if (pos.y-im1.hoty+im1.Bottom() > oh.pos.y + im2.Top() - im2.hoty) return 1;
   if (pos.y-im1.hoty+im1.Top() < oh.pos.y + im2.Bottom() - im2.hoty) return 0;

  */
/*
   if (pos.y() >= oh.pos.y() + im2.Bottom() - im2.hoty) {
      int index = pos.y() - (oh.pos.y() + im2.Bottom() - im2.hoty);
      char msg[120];
      sprintf(msg, "%s, index %d, hor %d", 
         (const char *) oh()->GetName(), index, im2.hor[index]);
      message(msg);
      if (pos.x() > oh.pos.x() + im2.hor[index] - im2.hotx) return 1;
      else return 0;
   } else return 0;
*/

   // somewhere in-between

   // x-offset due to difference in y
   /*
   int xoffset = pos.y - oh.pos.y;

   if (pos.y - im1.hoty + im1.Bottom() >= oh.pos.y + im2.Bottom() - im2.hoty) {
      //      1        /
      //          /   /
      //         /        2
      int index = pos.y + im1.Bottom() - im1.hoty - 
         (oh.pos.y + im2.Bottom() - im2.hoty);
      if (pos.x + im1.Hor(0) - im1.hotx  + xoffset > 
         oh.pos.x + im2.Hor(index) - im2.hotx) return 1;
      else return 0;
   } else if (pos.y - im1.hoty + im1.Top() <= oh.pos.y + im2.Top() - im2.hoty) {
      //         1  /
      //           /    /   2
      //          /
      int index = pos.y + im1.Top() - im1.hoty -
         (oh.pos.y + im2.Bottom() - im2.hoty);
      if (pos.x + im1.Hor(im1.HorNum()-1) - im1.hotx + xoffset >
         oh.pos.x + im2.Hor(index) - im2.hotx) return 1;
      else return 0;          
   } else {
      //        /         2
      //       /     /
      //    1       /
      int index = oh.pos.y + im2.Bottom() - im2.hoty -
         (pos.y + im1.Bottom() - im1.hoty);
      if (oh.pos.x + im2.Hor(0) - im2.hotx + xoffset <
         pos.x + im1.Hor(index) - im1.hotx) return 1;
      else return 0;
   }
   */
   return 0;

   
}

long int ObjectHolder::x(const long int &y) {
   Image &im = *(ob->obstacle);

   /*
   int index = y - (pos.y + im.Bottom() - im.hoty);
   if (index < 0 || index >= (im.Top() - im.Bottom()) ) return pos.x;
   return pos.x - im.hotx + im.Hor(index) + y - pos.y;
   */
   return 0;

}




ObjectHolder::ObjectHolder(CPoint3D p, Object *obj) { 
	pos = p;  
	ob = obj; 
	m_bDrawn = FALSE;

	if (ob != NULL)
		ob->m_pHolder = this;
}

IMPLEMENT_SERIAL( ObjectHolder, CObject, VERSIONABLE_SCHEMA|10 );

void ObjectHolder::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	CObject::Serialize( ar );
	
	if (ar.IsStoring()) {
		ar << pos;
		ar << ob;
	} else {
		if (nVersion == 1) {
			CPoint p2d;
			ar >> p2d;
			pos = p2d;
		} else { // nVersion > 1
			ar >> pos;
		}
		if (nVersion < 3) {
			pos.x *= 140;  pos.x /= 67;  
			pos.y *= 100;  pos.y /= 47;  
		}
		if (nVersion < 4) {
			pos.x *= 165; pos.x /= 140;
			pos.y *= 104; pos.y /= 100;
		}
		if (nVersion < 5) {
			pos.x *= 160; pos.x /= 165;
			pos.y *= 96; pos.y /= 104;
		}
		if (nVersion < 6) {
			pos.x *= 165; pos.x /= 160;
			pos.y *= 104; pos.y /= 96;
		}
		if (nVersion < 8) {
			pos.x *= 160; pos.x /= 165;
			pos.y *= 112; pos.y /= 104;
		}

		ar >> ob;
		if (ob != NULL) {
			if (nVersion < 7) {
				if (ob->IsKindOf( RUNTIME_CLASS( FrontWall ))) {
					pos.x += 1;
				}
			}
			if (nVersion < 9) {
				if (ob->IsKindOf( RUNTIME_CLASS( Peg ))) {
					pos.x -= 1;
				}
			}
			if (nVersion < 10) {
				if (ob->IsKindOf( RUNTIME_CLASS( Peg ))) {
					pos.x += 1;
				}
				if (ob->IsKindOf( RUNTIME_CLASS( FrontWall ))) {
					pos.x += 1;
				}
			}
			ob->m_pHolder = this;
		}

	}
}


void ObjectHolder::SetAsTarget( Player *pPlayer ) {
	pPlayer->m_pTargetHolder = this;
	m_ThoseActivating.AddHead( pPlayer );
}

void ObjectHolder::UnsetAsTarget( Player *pPlayer ) {
	pPlayer->m_pTargetHolder = NULL;
	POSITION POS = m_ThoseActivating.Find( pPlayer );
	if (POS != NULL) m_ThoseActivating.RemoveAt( POS );
}

void ObjectHolder::Activate() {
	// go thru list
	POSITION POS = m_ThoseActivating.GetHeadPosition();
	while (POS != NULL) {
		Player *pPlayer = (Player *) m_ThoseActivating.GetNext( POS );
		UnsetAsTarget( pPlayer );
	}
}

void Player::SetAsTarget( ObjectHolder *pOH ) {
	m_iStayInCell = 0;
	UnsetAsTarget();
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->m_iNPCTalk) return;  // can't start anything new if someone is trying to talk

	if (pOH != NULL) pOH->SetAsTarget( this );
}

void Player::UnsetAsTarget() {
	if (m_pTargetHolder != NULL) {
		ObjectHolder *pOH = m_pTargetHolder;
		pOH->UnsetAsTarget( this );
		/*
		Object *pObject = pOH->ob;
		if (pObject == NULL) { // its a fictitious holder
			delete pOH, pOH = NULL;
		}
		*/
	}
}

void Player::ActivateTarget() {
	if (m_pTargetHolder != NULL) m_pTargetHolder->Activate();
}