#include "stdafx.h"
#include "Homeland.h"

#include "Globals.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "object.h"
#include "bitmap.h"

#include "member.h"
#include "player.h"
#include "useable.h"
#include "weapon.h"
#include "armour.h"
#include "MainFrm.h"
#include "XferWnd.h"
#include "Bag.h"
#include "LightSource.h"
#include "MagicProperties.h"

int Player::CanAddItem( Object *pObj, int mode ) {
	int iMoveAmount = 1;
	if (mode == 0) {
		if (pObj->m_iBulkNum > 1 ) {
			CXferWnd dlg( pObj->m_iBulkNum, 0, pObj );

			if (dlg.DoModal() == IDOK) {
				iMoveAmount = dlg.m_iNum;
			} else {
				iMoveAmount = 0;
			}
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			pMainFrame->m_iBackgroundRedrawn = 1;
			//return iMoveAmount;
		}
	} else {
		iMoveAmount = mode;
	}

	if (m_pBag != NULL) {
		// see if bag is full
		if (m_pBag->CanAddItem( pObj )) return iMoveAmount;
		else return -1;
	}

	return 0;
}

void Player::AddItem( Object *pObject, int mode ) {
	// mode=0 means the amount moved is a prompted, variable amount
	// mode=1 means all of a bulk item will be moved
	if (pObject == NULL) return;

	if (pObject->GetLightSource() == pObject) { 
		// light source... treat it seperately
		LightSource *pLS = (LightSource *) pObject;
		if (pLS->LType() == LightSource::MAGELIGHT) {
			// it doesn't get added to items
			m_pMagicProp->m_iMageLight = 0;
			delete pLS;
			FightingInfo();
			return;
		} 
	}

	if (pObject->Type() == USEABLE) { // don't add intrinsic weapons & armour to items list
		Useable *pUseable = (Useable *) pObject;
		if (pUseable->UType() == ARMOUR) {
			Armour *pArmour = (Armour *) pUseable;
			if (pArmour->AType() <= Armour::IA5) return;
		} else if (pUseable->UType() == WEAPON) {
			Weapon *pWeapon = (Weapon *) pUseable;
			if (pWeapon->WType() <= IW5) return;
		}
	}

	app_assert( m_pBag != NULL );

	// see if item is already in possesion
	if (m_pBag->Find( pObject )) return;
 
	m_pBag->AddItem( pObject );
	FightingInfo();

	//SetPlayer();
	if ( pObject->m_iUseType == NOT_USEABLE ) return;

	// Add it to useable list
	if ( !(CanAddUseable( pObject, 2 )).m_iError ) {
		POSITION pos1 = CanEverUse.Find( pObject );
		if (pos1 == NULL) CanEverUse.AddHead( pObject );
		app_assert( pos1 == NULL );
	}

}


int Player::CanRemoveItem( Object *pOb, int amount ) {
	return 1;
}

void Player::RemoveItem( Object *ob, int iAmount ) {
	m_pBag->RemoveItem( ob, iAmount );

	FightingInfo();
	if (control_player) SetPlayer();
	if ( ob->m_iUseType == NOT_USEABLE ) return;

	// Remove it from useable list
	if (!m_pBag->Find( ob )) {
		POSITION pos = CanEverUse.Find( ob );
		if (pos != NULL) CanEverUse.RemoveAt( pos );
	}

	FightingInfo();
}

void Player::GetAllItems( CObList &Items ) {
	app_assert( m_pBag != NULL );

	m_pBag->ItemsSubBags( Items );
}

Money *Player::GetMoney() {
	app_assert( m_pBag != NULL );

	return m_pBag->FindMoney();
}
