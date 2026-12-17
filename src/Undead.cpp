#include "stdafx.h"
#include "Homeland.h"
#include "GroupTree.h"

#include "MainFrm.h"

#include <afx.h> 
#include "object.h"
#include "defs.h"
#include "bitmap.h"

#include "obj_hold.h"
#include "member.h"
#include "player.h"
#include "players.h" 
#include "manip.h"
#include "useable.h"
#include "weapon.h"
#include "armour.h"
#include "Magic.h"
#include "Spells.h"
#include "PlayerImages.h"
#include "DSound.h"
#include "PEvent.h"
#include "Bag.h"
#include "LightSource.h"
#include "Group.h"
#include "randlist.h"
#include "Undead.h"
#include "Map.h"
#include "Globals.h"
#include "PropUndead.h"
#include "MagicProperties.h"
#include "Money.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


// *************************************************************
// Undead
// *************************************************************

IMPLEMENT_SERIAL( Undead, Player, VERSIONABLE_SCHEMA|2 );
void Undead::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iResistFire;
	} else {
		if (nVersion > 1) ar >> m_iResistFire;
	}
}

Undead::Undead() : Player() {
	name = special_name = "Undead";
	m_iHPSaveRegenPercent = m_iHPDeadRegenPercent = 10;
	m_iResistFire = 0;
}

int Undead::Do(unsigned long int time, MapMaster *map_master) { 
	//if (living < 0) return -1; 
	//if (image->whichx==5) image->whichx=4;

	if (living < 1 && living > -10) {
		Player::Do( time, map_master ); // call this for death throes?
		if (m_iHPDeadRegenPercent != (int) m_iHPRegenPercent) {
			m_iHPSaveRegenPercent = m_iHPRegenPercent;
			m_iHPRegenPercent = m_iHPDeadRegenPercent;
			CalculateLevels();
		}
		if (m_iHPRegenNext == 0) m_iHPRegenNext = time;
		else {
			unsigned long int iDT = ((time - m_iHPRegenNext))/ m_iHPRegenTime;
			if (iDT > 0) {
				int iDel = (int) ( 0.02 * (double) m_iHPTot );  if (iDel < 1) iDel = 1;
				m_iHPRem += iDT * iDel; 
				if (m_iHPRem > m_iHPTot) m_iHPRem = m_iHPTot;
				m_iHPRegenNext += iDT * m_iHPRegenTime;
			}
			if (m_iHPRem > (int) ( 0.8 * double(m_iHPTot))) {
				living = 1;
				m_iHPRegenPercent = m_iHPSaveRegenPercent;
				CalculateLevels();
				// clear out events
				event_queue->ClearAll();
				hostile = 1;
				m_iAlertedAction = Player::ATTACK;  // was ==, a no-op (also in 1.03z)
			}
		}
	}
	else if (living > 0 ) 
		return Player::Do( time, map_master );
	else if (living <= -10) {
		m_iHPRegenPercent = 0;
		Player::Do( time, map_master );
	}

	return 1;
}

Undead::~Undead() { 
	image = NULL;
}

void Undead::ModifyPlayer() {
	m_pMagicProp->m_iFireProt = m_iResistFire;  // proof against fire
}



int Undead::CreatePages( CPropertySheet &propSheet ) {

	Player::CreatePages( propSheet );

	CPropUndead *pUndead = new CPropUndead();
	pUndead->m_iResistFire = m_iResistFire;
	propSheet.AddPage( pUndead );

	return 1;
}

int Undead::InfoFromPages( CPropertySheet &propSheet ) {

	Player::InfoFromPages( propSheet );

	CPropUndead *pUndead = (CPropUndead *) propSheet.GetPage( 0 );
	m_iResistFire = pUndead->m_iResistFire;

	propSheet.RemovePage( 0 );
	delete pUndead;

	return 1;
}


IMPLEMENT_SERIAL( Skeleton, Undead, VERSIONABLE_SCHEMA|2 );
PlayerImages *Skeleton::m_pPlayerImages;
int Skeleton::m_iCnt;
CDSound *Skeleton::m_pSound[Skeleton::st_AllSounds];
void Skeleton::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Undead));
	Undead::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iSetLevel;
	} else {
		if (nVersion > 1) 
			ar >> m_iSetLevel;
	}
}

Skeleton::Skeleton() : Undead() {
	name = special_name = "Undead";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "SkeletonAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "SkeletonAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "SkeletonHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "SkeletonHurt.wav" );
		m_pSound[st_Die] = new CDSound( "SkeletonDie.wav" );
		m_pSound[st_Die2] = new CDSound( "SkeletonDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
		//TryLoadTestImages( name );
	}
	//if (m_iCnt==1) { // first creation - need to create image
		TryLoadTestImages( name );
	//}

	Weapon *wea = new IntrinsicWeapon(IW1, 150, 7, 3, 1, 30, "Claws");
	Use( wea );
	m_iHPBase = 7;
	m_iBaseDamageAbsorption = 15;

	bodyparts.AddHead(new BodyPart(HUMANOIDHEAD) );
	bodyparts.AddHead(new BodyPart(HUMANOIDCHEST) );
	bodyparts.AddHead(new BodyPart(HUMANOIDHANDS) );
	bodyparts.AddHead(new BodyPart(HUMANOIDLEGS) );
	bodyparts.AddHead(new BodyPart(HUMANOIDFEET) );
	bodyparts.AddHead(new BodyPart( HUMANOIDNECK ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDFINGERL ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDFINGERR ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDSHIELD ) );

	manipulator.AddHead(new Manipulator(MFIGHTHAND) );
	manipulator.AddHead(new Manipulator(MHAND) );
	manipulator.AddHead(new Manipulator(LRFIGHTHAND) );
	manipulator.AddHead(new Manipulator(LRHAND) );

	m_iCurrentSpeed = m_iBaseSpeed = 130;
	m_iHPRegenPercent = 3;
	SetLevel( 1 );
	m_iHPRem = m_iHPTot;
	m_iChasing = 1;
	m_iSetLevel = 0;

}

Skeleton::~Skeleton() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	image = NULL;
}

int Skeleton::CombatDefaultDo(unsigned long true_time, MapMaster *map_master) {

	if (!m_iSetLevel) {
		m_iSetLevel = 1;
		// give him some items based on level
		double dLevel = GetLevel();
		if (dLevel < 4.0) { // nothing
		} else if (dLevel < 7.0) {
			if (::rand()%2) Use( new Sword() );
			else Use( new Axe() );
		} else if (dLevel < 9.0) {
			if (::rand()%2) Use( new Sword() );
			else Use( new SwordLong() );
		} else if (dLevel < 11.0) {
			if (::rand()%2) Use( new SwordLong() );
			else Use( new FlamingSword() );
		} else {
			int iRand = ::rand() % 3;
			if (iRand==0) Use( new FlamingSword() );
			else if (iRand==1) Use( new IceBreaker() );
			else if (iRand==2) Use( new Jolt() );
		}
		Money *pMoney = new Money;
		pMoney->m_iBulkNum = (::rand() % ((int) (dLevel * 10.0))) + 1;
		AddItem( pMoney );
	}
	
	return Undead::CombatDefaultDo( true_time, map_master );
}


IMPLEMENT_SERIAL( Mummy, Undead, 1 );
PlayerImages *Mummy::m_pPlayerImages;
int Mummy::m_iCnt;
CDSound *Mummy::m_pSound[Mummy::st_AllSounds];
void Mummy::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Undead));
	Undead::Serialize( ar );
}

Mummy::Mummy() : Undead() {
	name = special_name = "Mummy";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "MummyAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "MummyAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "MummyHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "MummyHurt.wav" );
		m_pSound[st_Die] = new CDSound( "MummyDie.wav" );
		m_pSound[st_Die2] = new CDSound( "MummyDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
		//TryLoadTestImages( name );
	}
	//if (m_iCnt==1) { // first creation - need to create image
		TryLoadTestImages( name );
	//}

	Weapon *wea = new IntrinsicWeapon(IW1, 150, 1, 3, 1, 30, "Hands", LIFE_FORCE_HIT);
	Use( wea );
	m_iHPBase = 7;
	m_iBaseDamageAbsorption = 0;

	bodyparts.AddHead(new BodyPart(HUMANOIDHEAD) );
	bodyparts.AddHead(new BodyPart(HUMANOIDCHEST) );
	bodyparts.AddHead(new BodyPart(HUMANOIDHANDS) );
	bodyparts.AddHead(new BodyPart(HUMANOIDLEGS) );
	bodyparts.AddHead(new BodyPart(HUMANOIDFEET) );
	bodyparts.AddHead(new BodyPart( HUMANOIDNECK ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDFINGERR ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDFINGERL ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDSHIELD ) );

	manipulator.AddHead(new Manipulator(MFIGHTHAND) );
	manipulator.AddHead(new Manipulator(MHAND) );
	manipulator.AddHead(new Manipulator(LRFIGHTHAND) );
	manipulator.AddHead(new Manipulator(LRHAND) );

	m_iCurrentSpeed = m_iBaseSpeed = 50;
	m_iHPRegenPercent = 3;
	SetLevel( 6 );
	m_iHPRem = m_iHPTot;

}

Mummy::~Mummy() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	image = NULL;
}


IMPLEMENT_SERIAL( DeadLord, Undead, 1 );

PlayerImages *DeadLord::m_pPlayerImages;
CDSound *DeadLord::m_pSound[DeadLord::st_AllSounds];
int DeadLord::m_iCnt;
void DeadLord::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Undead));
	Undead::Serialize( ar );
}

DeadLord::DeadLord() : Undead() {
	name = special_name = "DeadLord";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Raise] = new CDSound( "DeadLordCast.wav" );
		m_pSound[st_Raise2] = new CDSound( "DeadLordCast.wav" );
		m_pSound[st_Raise3] = new CDSound( "DeadLordCast.wav" );
		m_pSound[st_Attack] = new CDSound( "DeadLordAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "DeadLordAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "DeadLordHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "DeadLordHurt.wav" );
		m_pSound[st_Die] = new CDSound( "DeadLordDie.wav" );
		m_pSound[st_Die2] = new CDSound( "DeadLordDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
		//TryLoadTestImages( name );
	}
	//if (m_iCnt==1) { // first creation - need to create image
		TryLoadTestImages( name );
	//}

	Weapon *wea = new IntrinsicWeapon(IW1, 150, 10, 5, 1, 30, "Staff");
	Use( wea );
	m_iHPBase = 10;
	m_iBaseDamageAbsorption = 30;

	bodyparts.AddHead(new BodyPart(HUMANOIDHEAD) );
	bodyparts.AddHead(new BodyPart(HUMANOIDCHEST) );
	bodyparts.AddHead(new BodyPart(HUMANOIDHANDS) );
	bodyparts.AddHead(new BodyPart(HUMANOIDLEGS) );
	bodyparts.AddHead(new BodyPart(HUMANOIDFEET) );
	bodyparts.AddHead(new BodyPart( HUMANOIDNECK ) );
	//bodyparts.AddHead(new BodyPart( HUMANOIDFINGERR ) );
	//bodyparts.AddHead(new BodyPart( HUMANOIDFINGERL ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDSHIELD ) );

	manipulator.AddHead(new Manipulator(MFIGHTHAND) );
	manipulator.AddHead(new Manipulator(MHAND) );
	manipulator.AddHead(new Manipulator(LRFIGHTHAND) );
	manipulator.AddHead(new Manipulator(LRHAND) );

	m_iCurrentSpeed = m_iBaseSpeed = 130;
	m_iHPRegenPercent = 3;
	SetLevel( 10 );
	m_iHPRem = m_iHPTot;

}

DeadLord::~DeadLord() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	image = NULL;
}

void DeadLord::ModifyPlayer() {
	m_pMagicProp->m_iFireProt = 100;  // proof against fire
	m_pMagicProp->m_iMagicProt = 30;
}

int DeadLord::CombatDefaultDo(unsigned long true_time, MapMaster *map_master) {
	m_iCatchUpTime = move_time;
	CMainFrame *pMainFrame = GetMainFrame();

	if (IsCombatDone()) return 0;

	// may have previous target
	if (m_pTargetHolder != NULL) {
		if (m_pTargetHolder->Type() == PLAYER) {
			Player *pPlayer = (Player *) m_pTargetHolder->ob;
			if (pPlayer->PType() != SKELETON && pPlayer->PType() != MUMMY) UnsetAsTarget();
			else if (pPlayer->m_iHPRem <= 0) UnsetAsTarget();
			else {
				// continue on to target
				return 1;
			}
		}
	}

	// go thru player list and find undead
	CObList m_Undead;
	int i, iSize = pMainFrame->PlayerArray.GetSize();
	for (i=0; i<iSize; i++) {
		if (pMainFrame->PlayerArray[i] != NULL) {
			Player *pPlayer = (Player *) pMainFrame->PlayerArray[i];
			if (pPlayer->PType() == SKELETON || pPlayer->PType() == MUMMY) m_Undead.AddHead( pPlayer );
		}
	}

	POSITION POS2 = pMainFrame->RandomEncounters->GetHeadPosition();
	while (POS2 != NULL) {
		Member *pMem = (Member *) pMainFrame->RandomEncounters->GetNext( POS2 );
		if (pMem == NULL) continue;
		if (pMem->Type() == GROUP) {
			Group *pGrp = (Group *) pMem;
			POSITION POS3 = pGrp->GetHeadPosition();
			while (POS3 != NULL) {
				Member *pMem2 = (Member *) pGrp->GetNext( POS3 );
				if (pMem2->Type() != PLAYER) continue;
				Player *pPlayer = (Player *) pMem2;
				if (pPlayer->PType() == SKELETON || pPlayer->PType() == MUMMY) m_Undead.AddHead( pPlayer );
			}
		} else if (pMem->Type() == PLAYER) {
			Player *pPlayer = (Player *) pMem;
			if (pPlayer->PType() == SKELETON || pPlayer->PType() == MUMMY) m_Undead.AddHead( pPlayer );
		}
	}

	if (m_Undead.GetCount() == 0) { // none found... must fight
		m_iDodgeFoe = 0;
		return Player::CombatDefaultDo( true_time, map_master );
	}

	// go thru undead and see if any need healing
	POSITION POS = m_Undead.GetHeadPosition();
	Player *pChosen = NULL;
	int iMaxHP = 0, iDead = 0;
	if (control_player) iMaxHP = 10000; // big number
	while (POS != NULL) {
		Player *pPlayer = (Player *) m_Undead.GetNext( POS );

		// see if he's in some decent range
		CPoint3D ptOffset = map_master->Offset( pos, pPlayer->pos );
		int iDistSqr = ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y;
		if (iDistSqr > 250000) continue;
		if (pPlayer->living <= -10) continue; // nothing anyone can do

		// find dead one or most hurt
		int iHPDiff = pPlayer->m_iHPTot - pPlayer->m_iHPRem;
		int iPDead = (pPlayer->living <= 0 && pPlayer->living > -10);

		if (!control_player) { // bad guys raise the dead
			if (iPDead) {
				if (!iDead) {
					iDead = 1;
					iMaxHP = iHPDiff;
					pChosen = pPlayer;
				} else if (iHPDiff > iMaxHP) {
					iMaxHP = iHPDiff;
					pChosen = pPlayer;
				}
			} else {
				if (!iDead && iHPDiff > iMaxHP) {
					iMaxHP = iHPDiff;
					pChosen = pPlayer;
				}
			}
		} else { // good guys 'sleep' the dead
			if (!iDead && iHPDiff < iMaxHP && iHPDiff > 0) {
				iMaxHP = iHPDiff;
				pChosen = pPlayer;
			}
		}
	}

	// if no one chosen, then run
	if (pChosen == NULL) {
		m_iDodgeFoe = 2;
		return Player::CombatDefaultDo( true_time, map_master );
	}

	// target the chosen one
	SetAsTarget( pChosen->m_pHolder );

	return 1;
}

void DeadLord::ActivateTarget() {
	// see if target is skeleton
	if (m_pTargetHolder != NULL) {
		if (m_pTargetHolder->Type() == PLAYER) {
			Player *pPlayer = (Player *) m_pTargetHolder->ob;
			if ((pPlayer->PType() == SKELETON || pPlayer->PType() == MUMMY) &&
				pPlayer->living > -10 ) {
				event_queue->Add(ObjectEvent::SPECIAL, 0, NULL, NULL, CPoint( 1, 0) );
			} else 	Player::ActivateTarget();
		} else 	Player::ActivateTarget();
	}

}

int DeadLord::SpecialEvent( unsigned long true_time, const int &iEventNum ) {
	if (iEventNum == 1) {
		// see if target is skeleton
		if (m_pTargetHolder != NULL) {
			if (m_pTargetHolder->Type() == PLAYER) {
				Player *pPlayer = (Player *) m_pTargetHolder->ob;
				if (pPlayer->PType() == SKELETON || pPlayer->PType() == MUMMY) {

					// draw the flashy image
					PlayerImages *pPI = GetPlayerImages();
					pPI->SetImageAction( this, PlayerImages::CAST, GetMainFrame()->m_time, 500 );
					event_queue->Add(ObjectEvent::SPECIAL, true_time+int(500), NULL, NULL, CPoint( 2, 0) );

					//play sound
					CastSound();
				}
			}
		}
	} else if (iEventNum == 2) {
		if (m_pTargetHolder != NULL) {
			if (m_pTargetHolder->Type() == PLAYER) {
				Player *pPlayer = (Player *) m_pTargetHolder->ob;
				if (pPlayer->PType() == SKELETON || pPlayer->PType() == MUMMY) {
					if (!control_player) { // raise 'em
						if (pPlayer->living > -10) { // raise dead
							pPlayer->event_queue->ClearAll( ObjectEvent::CHANGE_IMAGE );
							pPlayer->event_queue->Add();
							pPlayer->living = 1;
						} else {
							Player::ActivateTarget(); 
							return 0;
						}
						int iHPDiff = (pPlayer->m_iHPTot - pPlayer->m_iHPRem);
						int iHP = (::rand() % (pPlayer->m_iHPTot / 10 + 1)) * 10;
						if (iHP > iHPDiff) iHP = iHPDiff;
						pPlayer->m_iHPRem += iHP;
						Player::ActivateTarget();
					} else { // sleep 'em
						int iHPDiff = (pPlayer->m_iHPTot - pPlayer->m_iHPRem);
						int iHP = (::rand() % (pPlayer->m_iHPTot / 10 + 1)) * 10;
						if (iHP > pPlayer->m_iHPRem) iHP = pPlayer->m_iHPRem;
						pPlayer->m_iHPRem -= iHP;
						if (pPlayer->m_iHPRem <= 0) {
							// permanent dead
							pPlayer->Dead();
							pPlayer->living = -10;
							Player::ActivateTarget(); 
						}
					}
				}
			}
		}
	}

	return 1;
}