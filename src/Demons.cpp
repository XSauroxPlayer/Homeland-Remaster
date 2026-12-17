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
#include "Demons.h"
#include "Map.h"
#include "Globals.h"
#include "AStar.h"
#include "Explosion.h"
#include "MagicProperties.h"
#include "Undead.h"
#include "PlayerMove.h"
#include "UnusedNumber.h"

// *************************************************************
// Demon
// *************************************************************

IMPLEMENT_SERIAL( Demon, Player, VERSIONABLE_SCHEMA|2 );
CDSound *Demon::m_pSound[Demon::st_AllSounds];
int Demon::m_iCnt;
void Demon::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iNumSummoned;
	} else {
		if (nVersion > 1) ar >> m_iNumSummoned;  // remaster: was ar << (a write while loading: today's MFC throws, and every land with a demon failed to load)
		else m_iNumSummoned = 0;
	}
}

Demon::Demon() : Player() {
	name = special_name = "Demon";
	m_iNumSummoned = 0;
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Cast] = new CDSound( "SpellOK.wav" );
		m_pSound[st_Cast2] = new CDSound( "SpellOK.wav" );
		m_pSound[st_Cast3] = new CDSound( "SpellOK.wav" );
	}

	ModifyPlayer();
}

void Demon::ModifyPlayer() {
	m_pMagicProp->m_iFireProt = 100;  // proof against fire :)
	m_pMagicProp->m_iColdProt = 90;
	m_pMagicProp->m_iMagicProt = 75;
}

Demon::~Demon() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	image = NULL;
}

int Demon::CombatDefaultDo(unsigned long true_time, MapMaster *map_master) {
	m_iCatchUpTime = move_time;
	CMainFrame *pMainFrame = GetMainFrame();

	if (IsCombatDone()) return 0;

	if (m_iMakingExplosion == 1) return 0;

	CPoint3D ptTarget(0, 0, 0);
	int iRand = ::rand() % 7;
	if (iRand == 0) { // blink
		// chose target position
		Blink blink;
		blink.m_iExplosion = 1;
		blink.Cast( this, this );
	} else if (iRand == 1 && PType() != GUARDIAN ) {
		// make explosion
		m_iMakingExplosion = 1;
		event_queue->Add(ObjectEvent::SPECIAL, 0, NULL, NULL, CPoint( 1, 0) );
		return 1;
	} else if (iRand == 2 && Parent != NULL) {
		int iNumInGroup = 0;
		POSITION POS = Parent->GetHeadPosition();
		while (POS != NULL) {
			Member *pMem = (Member *) Parent->GetNext( POS );
			if (pMem->Type() != PLAYER) continue;
			Player *pPlayer = (Player *) pMem;
			if (pPlayer->living > -10) iNumInGroup++;
		}

		// clip number of slimes to 6
		if (iNumInGroup > 6) return 1;
		if (m_iNumSummoned > 5) return 1;

		m_iNumSummoned++;
		event_queue->Add(ObjectEvent::SPECIAL, 0, NULL, NULL, CPoint( 3, 0) );
		return 1;
	}

	m_iDodgeFoe = GetDodgeFoe();
	return Player::CombatDefaultDo( true_time, map_master );
}

int Demon::SpecialEvent( unsigned long true_time, const int &iEventNum ) {
	if (iEventNum == 1) {
		if (defender != NULL) {
			// draw the flashy image
			PlayerImages *pPI = GetPlayerImages();
			pPI->SetImageAction( this, PlayerImages::CAST, GetMainFrame()->m_time, 1000 );
			event_queue->Add(ObjectEvent::SPECIAL, true_time+int(1000), NULL, NULL, CPoint( 2, 0) );

			//play sound
			SpellSound();
		} else {
			m_iMakingExplosion = 0; // free up change for another splosion
		}
	} else if (iEventNum == 2) {
		if (defender != NULL) { // make explosion
			int iFound = 0;
			CPoint3D ptTarget = defender->pos;
			Explosion *pExplosion = new Explosion(); 
			pExplosion->SetBlast( 2 );
			ObjectHolder *pOHNew = new ObjectHolder( ptTarget, pExplosion );
			CObList Ignore;
			MapMaster *map_master = GetMapMaster();
			for (int i=0; i<4 && !iFound; i++) {
				if (i==0) ptTarget = defender->pos + CPoint3D( 10, 10, 0 );
				else if (i==1) ptTarget = defender->pos + CPoint3D( -10, 10, 0 );
				else if (i==2) ptTarget = defender->pos + CPoint3D( -10, -10, 0 );
				else if (i==3) ptTarget = defender->pos + CPoint3D( 10, -10, 0 );
				iFound = map_master->Insert( ptTarget, pOHNew, Ignore );
			}
			if (!iFound) {
				delete pOHNew;
				delete pExplosion;
			}
		}
		m_iMakingExplosion = 0;
	} else if (iEventNum == 3) {
		if (defender != NULL) {
			// draw the flashy image
			PlayerImages *pPI = GetPlayerImages();
			pPI->SetImageAction( this, PlayerImages::CAST, GetMainFrame()->m_time, 1000 );
			event_queue->Add(ObjectEvent::SPECIAL, true_time+int(1000), NULL, NULL, CPoint( 4, 0) );

			//play sound
			SummonSound();
		} else {
			m_iMakingExplosion = 0; // free up change for another splosion
		}
	} else if (iEventNum == 4) {
		// create helper monsters
		MapMaster *pMapMaster = GetMapMaster();
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (Parent != NULL) {
			// pick position
			int pick[25];
			int i, j;
			for (i=0; i<25; i++) {
				pick[i] = 0;
			}

			int iRem = 25;
			CPoint3D ptCellTo;
			for (int k=0; k<25; k++) {
				int iWhich = ::rand()%iRem;
				iRem--;
				for (i=0, j=0; i<iWhich; i++, j++) {
					while (pick[j]) {j++;}
				}
				pick[j] = 1;
				iWhich = j;
				int iX = iWhich / 5 - 2, iY = iWhich % 5 - 2;
				CPoint3D ptCell(pos.x, pos.y, 0);
				pMapMaster->UpdatePos( ptCell );
				ptCell = pMapMaster->SetCell( CPoint(ptCell.x, ptCell.y) );
				ptCellTo = CPoint3D( ptCell.x + iX, ptCell.y + iY, 0 );
				pMapMaster->MapToWorld( ptCellTo );

				if ( ptCell != ptCellTo) {
					Path pPath;
					int iClosedDoors = 1;
					pPath.Init( ptCell.x, ptCell.y, ptCellTo.x, ptCellTo.y, pMapMaster, iClosedDoors );
				
					if (!pPath && pPath.GetLength() < 5) {
						k = 25;
					}
				}
			}
			Player *pNewPlayer = NULL;
			if (PType() == GUARDIAN) {
				pNewPlayer = (Player *) RUNTIME_CLASS( Chomper )->CreateObject();
			} else {
				pNewPlayer = (Player *) RUNTIME_CLASS( Skeleton )->CreateObject();
				Undead *pUndead = (Undead *) pNewPlayer;
				pUndead->SetResistFire( 100 );
			}
			pNewPlayer->pos = CPoint3D( ptCellTo.x * CELLX + CELLXHALF, ptCellTo.y * CELLY + CELLYHALF, 0);
			pNewPlayer->SetLevel( (int) GetLevel() - 2 - ::rand()%2 );
			pNewPlayer->m_iHPRem = pNewPlayer->m_iHPTot; // recharge
			pNewPlayer->m_iAlertedAction = Player::ATTACK;
			int iNum = pMainFrame->m_pRandomPlayerNums->Retrieve();
			if (iNum==0) {
				delete pNewPlayer;
				return 1;
			}
			pNewPlayer->m_iPlayerNum = iNum;
			pNewPlayer->m_bRandomEncounter = 1;

			// for quasi-random movements
			POSITION POS = m_MovesList.GetHeadPosition();
			while (POS != NULL) {
				PlayerMove *pMove = (PlayerMove *) m_MovesList.GetNext( POS );
				// create duplicate object
				PlayerMove *pNewMove = NULL;
				if (pMove->Type() == PLAYER_MOVE_TO) {
					PlayerMoveTo *pMoveTo = (PlayerMoveTo *) pMove;
					pNewMove = new PlayerMoveTo( pMoveTo->x, pMoveTo->y );
				}
				if (pNewMove != NULL) pNewPlayer->m_MovesList.AddHead( pNewMove );
			}

			Parent->AddMember( pNewPlayer );
			pNewPlayer->m_pHolder = new ObjectHolder( pNewPlayer->pos, pNewPlayer );
			CObList Ignore;
			pMapMaster->Insert( pNewPlayer->pos, pNewPlayer->m_pHolder, Ignore );
			pNewPlayer->pos = pNewPlayer->m_pHolder->pos;
		}
	}

	return 1;
}


IMPLEMENT_SERIAL( Guardian, Demon, 1 );
PlayerImages *Guardian::m_pPlayerImages;
int Guardian::m_iCnt;
CDSound *Guardian::m_pSound[Guardian::st_AllSounds];
void Guardian::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Demon));
	Demon::Serialize( ar );
}

Guardian::Guardian() : Demon() {
	name = special_name = "Guardienne";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "GuardienneAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "GuardienneHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "GuardienneHurt.wav" );
		m_pSound[st_Die] = new CDSound( "GuardienneDie.wav" );
		m_pSound[st_Summon] = new CDSound( "GuardienneSummon.wav" );
		m_pSound[st_Summon2] = new CDSound( "GuardienneSummon.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
		//TryLoadTestImages( name );
	}
	//if (m_iCnt==1) { // first creation - need to create image
		TryLoadTestImages( name );
	//}

	Weapon *wea = new IntrinsicWeapon(IW1, 150, 70, 30, 1, 30, "Staff" );
	Use( wea );
	m_iHPBase = 10;
	m_iBaseDamageAbsorption = 30;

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
	m_iHPRegenPercent = 10;
	SetLevel( 13 );
	m_iHPRem = m_iHPTot;

	m_iMakingExplosion = m_iBlinking = 0;
	m_iSetLevel = 0;
}

Guardian::~Guardian() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	image = NULL;
}

int Guardian::CombatDefaultDo(unsigned long true_time, MapMaster *map_master) {

	if (!m_iSetLevel) {
		SetLevelFromEnemy();
		m_iSetLevel = 1;
	}

	return Demon::CombatDefaultDo( true_time, map_master );
}

IMPLEMENT_SERIAL( FireSister, Demon, 1 );
PlayerImages *FireSister::m_pPlayerImages;
int FireSister::m_iCnt;
CDSound *FireSister::m_pSound[FireSister::st_AllSounds];
void FireSister::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Demon));
	Demon::Serialize( ar );
}

FireSister::FireSister() : Demon() {
	name = special_name = "FireSister";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "FireSisterAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "FireSisterAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "FireSisterHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "FireSisterHurt.wav" );
		m_pSound[st_Die] = new CDSound( "FireSisterDie.wav" );
		m_pSound[st_Die2] = new CDSound( "FireSisterDie.wav" );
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
	bodyparts.AddHead(new BodyPart( HUMANOIDFINGERL ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDFINGERR ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDSHIELD ) );

	manipulator.AddHead(new Manipulator(MFIGHTHAND) );
	manipulator.AddHead(new Manipulator(MHAND) );
	manipulator.AddHead(new Manipulator(LRFIGHTHAND) );
	manipulator.AddHead(new Manipulator(LRHAND) );

	Spell *pSpell = new Fireball();
	pSpell->SetCastingWeight( 100 );
	AddSpell( pSpell );
	delete pSpell; // a duplicate is made

	m_iCurrentSpeed = m_iBaseSpeed = 130;
	m_iHPRegenPercent = 10;
	SetLevel( 13 );
	m_iHPRem = m_iHPTot;
	magic->m_iRemMana = magic->m_iTotMana;
	magic->m_fFire = 100.0;
	magic->m_iRecovTime = 50; // recovers really fast

	m_iMakingExplosion = m_iBlinking = 0;

}

FireSister::~FireSister() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	image = NULL;
}



IMPLEMENT_SERIAL( Maskim, Demon, 1 );

CDSound *Maskim::m_pSound[Maskim::st_AllSounds];
PlayerImages *Maskim::m_pPlayerImages;
int Maskim::m_iCnt;
void Maskim::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Demon));
	Demon::Serialize( ar );
}

Maskim::Maskim() : Demon() {
	name = special_name = "Maskim";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "MaskimAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "MaskimAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "MaskimHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "MaskimHurt.wav" );
		m_pSound[st_Die] = new CDSound( "MaskimDie.wav" );
		m_pSound[st_Die2] = new CDSound( "MaskimDie.wav" );
		m_pSound[st_Summon] = new CDSound( "MaskimSummon.wav" );
		m_pSound[st_Summon2] = new CDSound( "MaskimSummon.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
		//TryLoadTestImages( name );
	}
	//if (m_iCnt==1) { // first creation - need to create image
		TryLoadTestImages( name );
	//}

	Weapon *wea = new IntrinsicWeapon(IW1, 150, 70, 30, 1, 30, "Staff" );
	Use( wea );
	m_iHPBase = 10;
	m_iBaseDamageAbsorption = 90;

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

	m_iCurrentSpeed = m_iBaseSpeed = 130;
	m_iHPRegenPercent = 10;
	SetLevel( 15 );
	m_iHPRem = m_iHPTot;

	m_iMakingExplosion = m_iBlinking = 0;
	m_iSetLevel = 0;
}

Maskim::~Maskim() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	image = NULL;
}

int Maskim::CombatDefaultDo(unsigned long true_time, MapMaster *map_master) {

	if (!m_iSetLevel) {
		SetLevelFromEnemy();
		m_iSetLevel = 1;
	}

	return Demon::CombatDefaultDo( true_time, map_master );
}

void Maskim::Hit(int iDamage, int iHitType, Weapon *pWeapon, int iFamiliar) { 
	if (pWeapon != NULL) {
		if (pWeapon->GetSpecialName() == CString("DemonSlayer")) {
			Player::Hit( iDamage, iHitType, pWeapon );
			return;
		}
	}
	
	if (iDamage > m_iHPRem) iDamage = m_iHPRem - 1;
	Player::Hit( iDamage, iHitType, pWeapon );
}

