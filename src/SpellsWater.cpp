// SpellsWater.cpp : implementation of the WaterSpell class
//

#include "stdafx.h"
#include "Homeland.h"
#include "defs.h"

#include <math.h>

#include "object.h"
#include "bitmap.h"

#include "manip.h"
#include "Group.h"
#include "player.h"
#include "magic.h"
#include "Spells.h"
#include "MainFrm.h"
#include "Globals.h"
#include "Missile.h"
#include "LightSource.h"
#include "MagicProperties.h"

#include "Group.h"
#include "Player.h"
#include "Map.h"
#include "Line.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// **********************************************************
// Water Spells
// **********************************************************

IMPLEMENT_SERIAL( WaterSpell, Spell, 1 );
void WaterSpell::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Spell));
	Spell::Serialize( ar );
}

WaterSpell::WaterSpell(CString n) : Spell( n ) {
    m_iManaNeeded = 0;
};

int WaterSpell::ChanceToCast( Player *pCaster, Object *pObj ) {
	int iResistSkill = 0;
	if (pObj != NULL) {
		if (pObj->Type() == PLAYER) {
			Player *pRecipient = (Player *) pObj;
			if (pRecipient->m_bMagic && (CombatType() & ATTACK)) 
				iResistSkill = (int) pRecipient->magic->m_fWater;
		}
	}
	int iWaterSkill = ( pCaster != NULL && pCaster->magic != NULL) ? (int) pCaster->magic->m_fWater : 50 ;
	int iChance = ( iWaterSkill - iResistSkill - m_iSkillNeeded ) * 3 + 50;
	if (iChance < 0) iChance = 0;
	if (iChance > 100) iChance = 100;
	return iChance;
}

void WaterSpell::AddSkill( Magic *pMagic, const float &fDelSkill ) {
	if (pMagic != NULL)
		pMagic->m_fWater += fDelSkill;
}


IMPLEMENT_SERIAL( Alertness, WaterSpell, 1 );
void Alertness::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

Alertness::Alertness() : WaterSpell("Alertness") {
    m_iManaNeeded = 5;
};

Alertness::~Alertness() {}

int Alertness::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( DispelThirst, WaterSpell, 1 );
void DispelThirst::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

DispelThirst::DispelThirst() : WaterSpell("Dispel Thirst") {
    m_iManaNeeded = 5;
};

DispelThirst::~DispelThirst() {}

int DispelThirst::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Familiar, WaterSpell, 1 );
void Familiar::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	WaterSpell::Serialize( ar );
}

Familiar::Familiar() : WaterSpell("Familiar") {
    m_iManaNeeded = 20;
	m_iSkillNeeded = 20;
	image = &m_DDImage;
	CreateBitmap();
};

Image Familiar::m_DDImage;
int Familiar::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_FAMILIAR, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Familiar::~Familiar() {
}


IMPLEMENT_SERIAL( WaterWalk, WaterSpell, 1 );
void WaterWalk::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

WaterWalk::WaterWalk() : WaterSpell("Water Walk") {
    m_iManaNeeded = 5;
};

WaterWalk::~WaterWalk() {}

int WaterWalk::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Hesitation, WaterSpell, 1 );
void Hesitation::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

Hesitation::Hesitation() : WaterSpell("Hesitation") {
    m_iManaNeeded = 15;
	m_iSkillNeeded = 15;
	m_iDuration = 20000;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
}

Image Hesitation::m_DDImage;
int Hesitation::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_HESITATE, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Hesitation::~Hesitation() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			// turn off 
			pPlayer->m_pMagicProp->m_iHaste = 0;
		}
	}
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;

	CObList &Spells = pMainFrame->m_SpellsInUse;
	POSITION POS = Spells.GetHeadPosition(), POS2;
	while ((POS2=POS) != NULL) {
		Spell *pSpell = (Spell *) Spells.GetNext( POS );
		if (pSpell == this) {
			Spells.RemoveAt( POS2 );
		}
	}
}

int Hesitation::Cast( Player *pCaster, Object *pObj ) {

	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iHaste) {
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			if (pMainFrame == NULL) return 2;

			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::HASTE );
			pPlayer->KillSpellCastOn( Spell::HESITATE );
		}
		pPlayer->m_pMagicProp->m_iHaste = -100;
		Experience( pCaster, pPlayer, ENEMY);
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

int Hesitation::Do(unsigned long int iTime) {
	// potions or scrolls
	if (m_iDuration > 0) {
		if (iTime > m_iTimeWhenCast + m_iDuration) {
			return -1;
		}
		return 1;
	}

	// cast by a player
	while (iTime > m_iTimeWhenCast + m_iDelT && m_iCaster!=-1) {
		m_iTimeWhenCast += m_iDelT;
		Player *pPlayer = FindPlayer( m_iCaster );
		if (pPlayer != NULL) {
			// lose some alertness
			pPlayer->UseAlertness( 0.1, Player::ALERT_SPELL );
		}
	}

	return 1;
}

void Hesitation::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iHaste)-=100;
	if (pPlayer->m_pMagicProp->m_iHaste < -100) pPlayer->m_pMagicProp->m_iHaste = -100;
}


IMPLEMENT_SERIAL( Translation, WaterSpell, 1 );
void Translation::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

Translation::Translation() : WaterSpell("Translation") {
    m_iManaNeeded = 5;
};

Translation::~Translation() {}

int Translation::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( MindSense, WaterSpell, 1 );
void MindSense::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

MindSense::MindSense() : WaterSpell("MindSense") {
    m_iManaNeeded = 20;
	m_iSkillNeeded = 20;
	m_iDuration = 20000;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
}
  
Image MindSense::m_DDImage;
int MindSense::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_MINDSENSE, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

MindSense::~MindSense() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;

	// turn off protection
	pMainFrame->m_iMindSense = 0;

	CObList &Spells = pMainFrame->m_SpellsInUse;
	POSITION POS = Spells.GetHeadPosition(), POS2;
	while ((POS2=POS) != NULL) {
		Spell *pSpell = (Spell *) Spells.GetNext( POS );
		if (pSpell == this) {
			Spells.RemoveAt( POS2 );
		}
	}
}

int MindSense::Cast( Player *pCaster, Object *pObj ) {

	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (pPlayer->m_pMagicProp->m_iMindSense) {
			if (pMainFrame == NULL) return 2;

			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::MIND );
			Experience( pCaster, NULL, ANYONE );
		}
		pMainFrame->m_iMindSense = 1;
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

int MindSense::Do(unsigned long int iTime) {
	// time-based
	if (m_iDuration > 0) {
		if (iTime > m_iTimeWhenCast + m_iDuration) {
			return -1;
		}
		return 1;
	}

	return 1;
}

void MindSense::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iMindSense)++;
}


IMPLEMENT_SERIAL( MindShield, WaterSpell, 1 );
void MindShield::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

MindShield::MindShield() : WaterSpell("MindShield") {
    m_iManaNeeded = 5;
};

MindShield::~MindShield() {}

int MindShield::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}



IMPLEMENT_SERIAL( ColdRay, WaterSpell, 1 );
void ColdRay::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

ColdRay::ColdRay() : WaterSpell("ColdRay") {
    m_iManaNeeded = 5;
	m_iSkillNeeded = 10;
	image = &m_DDImage;
	CreateBitmap();
}
  
Image ColdRay::m_DDImage;
int ColdRay::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_COLD_RAY, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

ColdRay::~ColdRay() {}

int ColdRay::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) return 0;
	if (pObj->Type() != PLAYER) return 0;
	Player *pDefender = (Player *) pObj;

	// put ObjectHolder in map for drawing
	LightSource *pLight = new LightSource();
	pLight->m_iIntensity = 10;
	Missile *pMissile = new MagicMissile( 3, pCaster, NULL, m_iSkillCaster, Player::WATER_HIT, pLight );
	double dMult = 1.0;
	if (pCaster != NULL) dMult = pCaster->m_dLevelM;
	pMissile->m_iDamBase = (int) (2.0 * dMult);
	pMissile->m_iDamRange = (int) ((8.0-2.0) * dMult);
	ObjectHolder *pOH = new ObjectHolder( pCaster->pos, pMissile );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CObList Ignore;

	// put FiredMissile in DoObjects for updating position
	FiredMissile *pFired = new FiredMissile( pMissile, pCaster->m_iPlayerNum, pDefender->m_iPlayerNum, 
		pCaster->pos, pDefender->pos, pMainFrame->m_time, 10, pOH );
	pMainFrame->DoObjects.AddHead( pFired );
	pMainFrame->map_master->Insert( pOH->pos, pOH, Ignore );
	

	// make sound

	Experience( pCaster, pDefender, ENEMY);

	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}

int ColdRay::DamageIfHit( Player *pCaster, Player *pDef) { 
	double dMult = 1.0;
	if (pCaster != NULL) dMult = pCaster->m_dLevelM;
	return (int) (8.0 * dMult);
}



IMPLEMENT_SERIAL( FreezeMonster, WaterSpell, 1 );
void FreezeMonster::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

FreezeMonster::FreezeMonster() : WaterSpell("FreezeMonster") {
    m_iManaNeeded = 20;
	m_iSkillNeeded = 30;
	m_iDuration = 20000;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
};

Image FreezeMonster::m_DDImage;
int FreezeMonster::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_FREEZE, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

FreezeMonster::~FreezeMonster() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			pPlayer->m_pMagicProp->m_iFrozen--;
			pPlayer->FightingInfo();
		}
	}

	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame == NULL) return;

	CObList &Spells = pMainFrame->m_SpellsInUse;
	POSITION POS = Spells.GetHeadPosition(), POS2;
	while ((POS2=POS) != NULL) {
		Spell *pSpell = (Spell *) Spells.GetNext( POS );
		if (pSpell == this) {
			Spells.RemoveAt( POS2 );
		}
	}
}

int FreezeMonster::Cast( Player *pCaster, Object *pObj ) {
	//if (pCaster != NULL) m_iDuration = -1; // infinite time

	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iFrozen) {
			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::FREEZE );
		}
		pPlayer->m_pMagicProp->m_iFrozen++;
		Experience( pCaster, pPlayer, ENEMY );

		m_iDuration = (int)  ((double) m_iDuration * (( 100.0 - (double) pPlayer->m_pMagicProp->m_iColdProt ) / 100.0));
		pPlayer->FightingInfo();
	}
    
	// add to list
    return Spell::Cast( pCaster, pObj );
}

int FreezeMonster::Do(unsigned long int iTime) {
	// potions or scrolls
	if (m_iDuration > 0) {
		if (iTime > m_iTimeWhenCast + m_iDuration) {
			return -1;
		}
		return 1;
	}

	// cast by a player
	while (iTime > m_iTimeWhenCast + m_iDelT && m_iCaster!=-1) {
		m_iTimeWhenCast += m_iDelT;
		Player *pPlayer = FindPlayer( m_iCaster );
		if (pPlayer != NULL) {
			// lose some alertness
			pPlayer->UseAlertness( 0.1, Player::ALERT_SPELL );
		}
	}

	return 1;
}

void FreezeMonster::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iFrozen)++;
}


IMPLEMENT_SERIAL( WaterBreathing, WaterSpell, 1 );
void WaterBreathing::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

WaterBreathing::WaterBreathing() : WaterSpell("WaterBreathing") {
    m_iManaNeeded = 5;
};

WaterBreathing::~WaterBreathing() {}

int WaterBreathing::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( QuenchFire, WaterSpell, 1 );
void QuenchFire::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

QuenchFire::QuenchFire() : WaterSpell("QuenchFire") {
    m_iManaNeeded = 5;
};

QuenchFire::~QuenchFire() {}

int QuenchFire::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Confusion, WaterSpell, 1 );
void Confusion::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

Confusion::Confusion() : WaterSpell("Confusion") {
    m_iManaNeeded = 20;
	m_iSkillNeeded = 40;
	m_iDuration = 20000;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
};

Image Confusion::m_DDImage;
int Confusion::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_CONFUSED, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Confusion::~Confusion() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			pPlayer->m_pMagicProp->m_iConfused--;
			pPlayer->FightingInfo();
		}
	}

	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame == NULL) return;

	CObList &Spells = pMainFrame->m_SpellsInUse;
	POSITION POS = Spells.GetHeadPosition(), POS2;
	while ((POS2=POS) != NULL) {
		Spell *pSpell = (Spell *) Spells.GetNext( POS );
		if (pSpell == this) {
			Spells.RemoveAt( POS2 );
		}
	}
}

int Confusion::Cast( Player *pCaster, Object *pObj ) {
	//if (pCaster != NULL) m_iDuration = -1; // infinite time

	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iConfused) {
			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::CONFUSE );
		}
		pPlayer->m_pMagicProp->m_iConfused++;
		Experience( pCaster, pPlayer, ENEMY );

		pPlayer->FightingInfo();
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

void Confusion::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iConfused)++;
}

int Confusion::Do(unsigned long int iTime) {
	// potions or scrolls
	if (m_iDuration > 0) {
		if (iTime > m_iTimeWhenCast + m_iDuration) {
			return -1;
		}
		return 1;
	}

	// cast by a player
	while (iTime > m_iTimeWhenCast + m_iDelT && m_iCaster!=-1) {
		m_iTimeWhenCast += m_iDelT;
		Player *pPlayer = FindPlayer( m_iCaster );
		if (pPlayer != NULL) {
			// lose some alertness
			pPlayer->UseAlertness( 0.1, Player::ALERT_SPELL );
		}
	}

	return 1;
}


IMPLEMENT_SERIAL( CharmMonster, WaterSpell, 1 );
void CharmMonster::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

CharmMonster::CharmMonster() : WaterSpell("CharmMonster") {
    m_iManaNeeded = 25;
	m_iSkillNeeded = 50;
	m_iDuration = 20000;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
};

Image CharmMonster::m_DDImage;
int CharmMonster::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_CHARM, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

CharmMonster::~CharmMonster() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			pPlayer->m_pMagicProp->m_iCharmed--;
			pPlayer->FightingInfo();
		}
	}

	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame == NULL) return;

	CObList &Spells = pMainFrame->m_SpellsInUse;
	POSITION POS = Spells.GetHeadPosition(), POS2;
	while ((POS2=POS) != NULL) {
		Spell *pSpell = (Spell *) Spells.GetNext( POS );
		if (pSpell == this) {
			Spells.RemoveAt( POS2 );
		}
	}
}

int CharmMonster::Cast( Player *pCaster, Object *pObj ) {
	//if (pCaster != NULL) m_iDuration = -1; // infinite time

	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iCharmed) {

			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::CHARMED );
		}
		pPlayer->m_pMagicProp->m_iCharmed++;
		Experience( pCaster, pPlayer, ENEMY );

		pPlayer->FightingInfo();
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

void CharmMonster::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iCharmed)++;
}

int CharmMonster::Do(unsigned long int iTime) {
	// potions or scrolls
	if (m_iDuration > 0) {
		if (iTime > m_iTimeWhenCast + m_iDuration) {
			return -1;
		}
		return 1;
	}

	// cast by a player
	while (iTime > m_iTimeWhenCast + m_iDelT && m_iCaster!=-1) {
		m_iTimeWhenCast += m_iDelT;
		Player *pPlayer = FindPlayer( m_iCaster );
		if (pPlayer != NULL) {
			// lose some alertness
			pPlayer->UseAlertness( 0.1, Player::ALERT_SPELL );
		}
	}

	return 1;
}


IMPLEMENT_SERIAL( MajorFreeze, WaterSpell, 1 );
void MajorFreeze::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

MajorFreeze::MajorFreeze() : WaterSpell("MajorFreeze") {
    m_iManaNeeded = 20;
	m_iSkillNeeded = 30;
	m_iDuration = 20000;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
};

Image MajorFreeze::m_DDImage;
int MajorFreeze::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_FREEZE2, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

MajorFreeze::~MajorFreeze() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			pPlayer->m_pMagicProp->m_iFrozen--;
			pPlayer->FightingInfo();
		}
	}

	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame == NULL) return;

	CObList &Spells = pMainFrame->m_SpellsInUse;
	POSITION POS = Spells.GetHeadPosition(), POS2;
	while ((POS2=POS) != NULL) {
		Spell *pSpell = (Spell *) Spells.GetNext( POS );
		if (pSpell == this) {
			Spells.RemoveAt( POS2 );
		}
	}
}

int MajorFreeze::Cast( Player *pCaster, Object *pObj ) {
	//if (pCaster != NULL) m_iDuration = -1; // infinite time

	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		// do all of player's group
		Player *pPlayer = (Player *) pObj;
		Group *pGroup = pPlayer->Parent;
		app_assert( pGroup != NULL );
		POSITION POS = pGroup->GetHeadPosition();
		while (POS != NULL) {
			Member *pMem = (Member *) pGroup->GetNext( POS );
			if (pMem->Type() == PLAYER) {
				Player *pRecipient = (Player *) pMem;
				if (pRecipient->m_pMagicProp->m_iFrozen) {
					// kill any current spells
					pRecipient->KillSpellCastOn( Spell::FREEZE );
				}
				pRecipient->m_pMagicProp->m_iFrozen++;
				Experience( pCaster, pRecipient, ENEMY );

				pRecipient->FightingInfo();

				// add to list
				Spell::Cast( pCaster, pRecipient );
				m_iDuration = (int)  ((double) m_iDuration * (( 100.0 - (double) pRecipient->m_pMagicProp->m_iColdProt ) / 100.0));
			}
		}
	}
	
	return 1;
}

void MajorFreeze::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iFrozen)++;
}

int MajorFreeze::Do(unsigned long int iTime) {
	// potions or scrolls
	if (m_iDuration > 0) {
		if (iTime > m_iTimeWhenCast + m_iDuration) {
			return -1;
		}
		return 1;
	}

	// cast by a player
	while (iTime > m_iTimeWhenCast + m_iDelT && m_iCaster!=-1) {
		m_iTimeWhenCast += m_iDelT;
		Player *pPlayer = FindPlayer( m_iCaster );
		if (pPlayer != NULL) {
			// lose some alertness
			pPlayer->UseAlertness( 0.1, Player::ALERT_SPELL );
		}
	}

	return 1;
}


IMPLEMENT_SERIAL( Mindshatter, WaterSpell, 1 );

void Mindshatter::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	WaterSpell::Serialize( ar );
}

Mindshatter::Mindshatter() : WaterSpell("Mindshatter") {
    m_iManaNeeded = 30;
	m_iSkillNeeded = 80;
	image = &m_DDImage;
	CreateBitmap();
};

Image Mindshatter::m_DDImage;
int Mindshatter::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_WEAKNESS, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Mindshatter::~Mindshatter() {
}

int Mindshatter::Cast( Player *pCaster, Object *pObj ) {
	if (pCaster != NULL) m_iDuration = -1; // infinite time

	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		int iCast = 1;
		if (pPlayer->m_pMagicProp->m_iMindShield) { // a chance of protection
			double dCasterLevel = pCaster->GetLevel();
			double dTargetLevel = pPlayer->GetLevel();
			
			int iChance = 5 + (int) (90.0 * ( dCasterLevel / (dCasterLevel + dTargetLevel )));
			if ((::rand() % 100) > iChance) iCast = 0;
		}

		if (iCast && pPlayer->PType() != MASKIM) pPlayer->Dead();
	}
	
	return 2;
}
