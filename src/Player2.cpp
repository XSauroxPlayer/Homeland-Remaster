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
#include "object.h"
#include "bitmap.h"
#include "useable.h"
#include "weapon.h"
#include "armour.h"
#include "member.h"
#include "pevent.h"
#include "player.h"
#include "manip.h"
#include "Keys.h" // for Key class
#include "LightSource.h"
#include "Map.h"
#include "MagicProperties.h"

   
int Player::Arm() {
	/*
   if (sk==NULL) sk = Default();
   POSITION pos = ActiveSkill.Find( WeaponSkill );
   if (pos !=NULL) ActiveSkill.RemoveAt( pos );
   WeaponSkill = sk;
   ActiveSkill.AddHead( WeaponSkill );
   */
   return 1;
}

	/*
int Player::AddSkill(Useable *u, int in_use) {
	// match skill with useable
	int match = 0;
	FightSkill *fs = NULL;
	for (POSITION pos = skill.GetHeadPosition(); pos != NULL; skill.GetNext( pos )) {
		fs = (FightSkill *) skill.GetAt( pos );
		if (fs->m_iSkillType == 0) {
			match = 1;
			break;
		}
	}
	if (!match) {  // no matching skill, add a new one
		fs = new FightSkill(0);
		skill.AddHead( fs );
	}
	if (in_use) {
		if (u->UType() == WEAPON) Arm( fs );
		else ActiveSkill.AddHead( fs );
	}
	return 1;
}
	*/

CCanUse Player::CanAddUseable( Object *ob, int mode ) {
	CCanUse CanUse = ob->CanUse( this );
	if (CanUse.m_iError != CCanUse::CAN_USE) return CanUse;

	// the rest is for checking conflicts with manipulators,
	// so bail if its nota a useable
	if (ob->Type() != USEABLE) return CanUse;

	/*
	if (ob->GetLightSource() == ob) { // light source
		return 1;
	}
	if (ob->Type() != USEABLE) {
		int iUse;
		if (mode != 0) return 0;
		
		// try using the item
		if (iUse = ob->Use( this )) { 
			if (iUse == 1) { // this is only for bulk items
				// remove and delete item after use
				RemoveItem( ob ); // this deletes it too
			}
		} else {
			CString mess = special_name + CString(" cannot use ") + ob->GetSpecialName();
			DDMessageBox( mess );
		}
		return 0;
	} else {
		if (ob->Use( this )) return 0;
	}
	*/

	// check for conflict
	Useable *u = (Useable *) ob;

	// manipulator(s) already in use?
	int found = 1;
	CObList &umanip = u->manipulators;
	POSITION pos1;

	Object *pConflict = NULL;
	for (pos1 = umanip.GetHeadPosition(); pos1!=NULL; umanip.GetNext( pos1 )) {
		found = 0;
		Manipulator *m1 = (Manipulator *) umanip.GetAt( pos1 );
		for (POSITION pos2 = manipulator.GetHeadPosition(); pos2!=NULL; manipulator.GetNext( pos2)) {
			Manipulator *m2 = (Manipulator *) manipulator.GetAt( pos2 );
			if (m1->Type() == m2->Type()) {
				if (!m2->InUse() && !m2->Marked() ) {
					found = 1;
					m2->Mark();
					break;
				} else if (m2->InUse() && mode==2) {
					m2->Mark();
					found = 1;
					break;
				} else if (m2->InUse()) {
					pConflict = m2->useable;
				}
			}
		}
		if (!found) {
			Object *obj = (Object *) u;
			CString mess = special_name + CString(" cannot use ") + obj->GetSpecialName() + CString(".");
			if (pConflict != NULL) {
				CanUse.m_iError = CCanUse::CONFLICT;
				CanUse.m_pConflict = pConflict;
			} else {
				CanUse.m_iError = CCanUse::NOT_ABLE;
			}
			break; // so the marks will get cleared
		}
	}

	for (pos1 = manipulator.GetHeadPosition(); pos1!=NULL; manipulator.GetNext( pos1 )) {
		Manipulator *manip = (Manipulator *) manipulator.GetAt( pos1 );
		manip->ClearMark();
	}
	if (!found) return CanUse; // conflict or not able

	// now check for armour
	if (u->UType() == ARMOUR) return CanAddArmour( (Armour *) u, mode );
	else return CanUse;
}

void Player::Use( Object *pObj ) {
	if (pObj->GetLightSource() == pObj) { 
		// light source... treat it seperately
		LightSource *pOldLS = GetLightSource();
		if (pOldLS != NULL && pOldLS != m_pTempLightSource) {
			pOldLS->ReceiveSignal( 0, this );
			POSITION POS = Using.Find( pOldLS );
			if (POS != NULL) Using.RemoveAt( POS );
			if (pOldLS->LType() == LightSource::MAGELIGHT) {
				// it doesn't get added to items
				m_pMagicProp->m_iMageLight = 0;
				MageLight *pMageLight = (MageLight *) pOldLS;
				pMageLight->m_iRemoving = 1;
				m_pLightSource = NULL;
				delete pOldLS;
			} else {
				AddItem( pOldLS );
			}
		}
		Using.AddHead( pObj );
		RemoveItem( pObj );
		m_pLightSource = (LightSource *) pObj;
		m_pLightSource->ReceiveSignal( 1, this ); // turn on
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (m_pHolder != NULL) pMainFrame->map_master->UpdateCell( pos, pos, m_pHolder );
		SetPlayer();
		FightingInfo();
		return;
	}

	if (pObj->Type() != USEABLE) {
		int iUse;
		
		// try using the item
		if (iUse = pObj->Use( this )) { 
			if (iUse == 1) { // this is only for bulk items
				// remove and delete item after use
				RemoveItem( pObj ); // this deletes it too
			}
		} else {
			// shouldn't really get here... should be stopped by CanUse
			app_assert( FALSE );
		}
		FightingInfo();
		return;
	} else {
		// some objects just DO things, then return
		if (pObj->Use( this )) {
			FightingInfo();
			return;
		}
	}

	// if it got here, move it to useables
	FightingInfo();
	RemoveItem( pObj );
	AddUseable( pObj );
}

void Player::AddUseable( Object *ob ) {
	Useable *u = (Useable *) ob;

	// manipulator(s) already in use?
	int found = 1;
	CObList &umanip = u->manipulators;
	POSITION pos1;

      // if they don't have ranged weapon equipped use this value
	for (pos1=umanip.GetHeadPosition(); pos1!=NULL; umanip.GetNext( pos1 )) {
		for (POSITION pos2=manipulator.GetHeadPosition(); pos2!=NULL; manipulator.GetNext( pos2 )) {
			Manipulator *m1 = (Manipulator *) umanip.GetAt( pos1 );
			Manipulator *m2 = (Manipulator *) manipulator.GetAt( pos2 );
			if (m1->Type() == m2->Type()) {
				if ( m2->InUse() ) { // Remove old stuff first
					Useable *pUseable = m2->useable;
					RemoveUseable( pUseable, 1 );
					if (pUseable->UType() == ARMOUR) {
						Armour *pArmour = (Armour *) pUseable;
						if (pArmour->AType() > Armour::IA5) AddItem( pUseable, 1 );
					} else if (pUseable->UType() == WEAPON) {
						Weapon *pWeapon = (Weapon *) pUseable;
						if (pWeapon->WType() > IW5) AddItem( pUseable, 1 );
					}
				}
				// add new one in
				m2->Use(u);
				break;
			}
		}
	}

	// check if its 'useable' armour
	if (u->UType() == ARMOUR) {
		Armour *pArmour = (Armour *) u;
		if (pArmour->AType() > Armour::IA5) Using.AddHead( u );
		AddArmour( pArmour );
	} else if (u->UType() == WEAPON) {
		Weapon *pWeapon = (Weapon *) u;
		if (pWeapon->Range() == Weapon::SHORT_RANGE) m_pShortRange = pWeapon;
        else if (pWeapon->Range() == Weapon::LONG_RANGE) {
          m_iRange = BOTH;
          m_pLongRange = pWeapon;
        }
		//AddSkill( u );
		if (pWeapon->WType() > IW5) Using.AddHead( u );
	} else {
		//AddSkill( u );
		Using.AddHead( u );
	}

	FightingInfo();
	if ( ob->m_iUseType == NOT_USEABLE ) return;

	// Add it to useable list
	pos1 = CanEverUse.Find( ob );
	if (pos1 == NULL) CanEverUse.AddHead( ob );

	FightingInfo();
	SetPlayer();
}

int Player::CanRemoveUseable( Object *ob, int ) {
	return 1;
}

int Player::RemoveUseable( Object *ob, int  ) {
	if (ob == NULL) return 0;

	if (GetLightSource() == ob) { 
		// light source... treat it sepeartely
		LightSource *pLight = GetLightSource();
		ob->ReceiveSignal( 0, this );
		POSITION POS;
		POS = Using.Find( ob );
		if (POS != NULL) Using.RemoveAt( POS );
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		POS = pMainFrame->map_master->m_AllLights.Find( m_pHolder );
		if (POS != NULL) pMainFrame->map_master->m_AllLights.RemoveAt( POS );
		if (pLight->LType() == LightSource::MAGELIGHT) {
			// it doesn't get added to items
			m_pMagicProp->m_iMageLight = 0;
			MageLight *pMageLight = (MageLight *) pLight;
			pMageLight->m_iRemoving = 1;
			m_pLightSource = NULL;
			delete pLight;
			FightingInfo();
			return 0;
		}
		m_pLightSource = NULL;
		FightingInfo();
		return 1;
	}

	app_assert( ob->Type() == USEABLE );
	if (ob->Type() != USEABLE) return 1;
	FreeManip( (Useable *) ob );

	if (ob->Type() == USEABLE) { // don't remove intrinsic weapons & armour from caneveruse list
		Useable *pUseable = (Useable *) ob;
		if (pUseable->UType() == ARMOUR) {
			Armour *pArmour = (Armour *) pUseable;
			if (pArmour->AType() <= Armour::IA5) return 1;
			if (pArmour->part == HUMANOIDFINGERR) pArmour->part = HUMANOIDFINGERL;
		} else if (pUseable->UType() == WEAPON) {
			Weapon *pWeapon = (Weapon *) pUseable;
			if (pWeapon->WType() <= IW5) return 1;
		}
	}

	// remove short and long range weapons
	if (m_pShortRange == ob) {
		m_pShortRange = NULL;
		// go thru intrinsic weapons and see if one is short-range... should pick other than first
		POSITION POS = CanEverUse.GetHeadPosition();
		while (POS != NULL) {
			Object *pObject = (Object *) CanEverUse.GetNext( POS );
			if (pObject->Type() == USEABLE) {
				Useable *pUseable = (Useable *) pObject;
				if (pUseable->UType() == WEAPON) {
					Weapon *pWeapon = (Weapon *) pUseable;
					if (pWeapon->WType() <= IW5) {
						if (pWeapon->Range() == Weapon::SHORT_RANGE) m_pShortRange = pWeapon;
					}
				}
			}
		}
	}
	if (m_pLongRange == ob) {
		m_pLongRange = NULL;
		// go thru intrinsic weapons and see if one is long-range... should pick other than first
		POSITION POS = CanEverUse.GetHeadPosition();
		while (POS != NULL) {
			Object *pObject = (Object *) CanEverUse.GetNext( POS );
			if (pObject->Type() == USEABLE) {
				Useable *pUseable = (Useable *) ob;
				if (pUseable->UType() == WEAPON) {
					Weapon *pWeapon = (Weapon *) pUseable;
					if (pWeapon->WType() <= IW5) {
						if (pWeapon->Range() == Weapon::LONG_RANGE) m_pLongRange = pWeapon;
					}
				}
			}
		}
	}

	POSITION POS = Using.Find( ob );
	if (POS != NULL) Using.RemoveAt( POS );

	FightingInfo();

	// Remove it from caneveruse list
	POS = CanEverUse.Find( ob );
	if (POS!=NULL) CanEverUse.RemoveAt( POS );

	SetPlayer();
	return 1;
}

/*
int Player::RemoveActiveSkill( Useable *u ) {
	// match skill with useable
	POSITION pos = ActiveSkill.GetHeadPosition();
	for (; pos!=NULL; ActiveSkill.GetNext( pos )) {
		FightSkill *fs = (FightSkill *) ActiveSkill.GetAt( pos );
		if (fs->m_iSkillType == 0) {
			POSITION pos2 = ActiveSkill.Find( fs );
			if (pos2 != NULL) ActiveSkill.RemoveAt( pos2 );
			return 1;
		}
	}
	return 0;
}   
*/

void Player::FreeManip(Useable *u) {
	// free up manipulators for a given useable
	POSITION pos = manipulator.GetHeadPosition();
	for (; pos!=NULL; manipulator.GetNext( pos )) {
		Manipulator *manip = (Manipulator *) manipulator.GetAt( pos );
		if ( manip->InUse() ) {
			if (manip->Using() == u) manip->UnUse();
		}
	}


	pos = Using.Find( u );
	if (pos != NULL) Using.RemoveAt( pos );
	if (u->UType() == ARMOUR) {
		pos = ArmourWorn.Find( u );
		if (pos != NULL) ArmourWorn.RemoveAt( pos );
	}
	if (u->UType() == WEAPON) Arm();
	//RemoveActiveSkill( u );
	FightingInfo();

	SetPlayer();
}

CCanUse Player::CanAddArmour(Object *ob, int mode) {
	CCanUse CanUse;
	Armour *a = (Armour *) ob;
	// is armour wearable by character?
	int wearable = 0;
	POSITION pos = bodyparts.GetHeadPosition();
	if (a->Covers() != MANIPULATOR) {
		for (; pos != NULL; bodyparts.GetNext( pos )) {
			BodyPart *bp = (BodyPart *) bodyparts.GetAt( pos );
			if (bp->part == a->Covers()) wearable = 1;
		}
	} else wearable = 1;

	if (!wearable && mode==0) {
		CanUse.m_iError = CCanUse::NOT_ABLE;
		return CanUse;
	}

	// is armour already covering this part?
	pos = ArmourWorn.GetHeadPosition();
	for (; pos != NULL; ArmourWorn.GetNext( pos )) {
		Armour *aw = (Armour *) ArmourWorn.GetAt( pos );
		if (aw->Covers() == ALL || aw->Covers() == a->Covers()) {
			if (a->Covers() == HUMANOIDFINGERL) {
				a->part = HUMANOIDFINGERR;
				CanUse = CanAddArmour( ob, mode );
				if (CanUse.m_iError == CCanUse::CONFLICT) {
					a->part = HUMANOIDFINGERR;
					return CanUse;
				} else return CanUse;
			}
			CanUse.m_iError = CCanUse::CONFLICT;
			CanUse.m_pConflict = aw;
			return CanUse;
		}
	}

	return CanUse;
}

void Player::AddArmour( Object *ob ) {
	Armour *a = (Armour *) ob;

	// OK, wear it
	ArmourWorn.AddHead(a);
	 // match skill with useable
	//AddSkill( a );

	FightingInfo();

	SetPlayer();
}

void Player::RemoveArmour( Object *ob, int ) {
	if (ob->Type() == USEABLE) {
		FreeManip( (Useable *) ob );
	} else {
		POSITION pos = ArmourWorn.Find( ob );
		if (pos!=NULL) ArmourWorn.RemoveAt( pos );
		//RemoveActiveSkill( (Useable *) ob );
	}
	Armour *a = (Armour *) ob;
	if (a->part == HUMANOIDFINGERR) a->part = HUMANOIDFINGERL;

	FightingInfo();

	SetPlayer();
}

