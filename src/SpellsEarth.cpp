// SpellsEarth.cpp : implementation of the EarthSpell class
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
#include "MagicProperties.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


// **********************************************************
// Earth Spells
// **********************************************************

IMPLEMENT_SERIAL( EarthSpell, Spell, 1 );
void EarthSpell::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Spell));
	Spell::Serialize( ar );
}

EarthSpell::EarthSpell(CString n) : Spell( n ) {
    m_iManaNeeded = 0;
};

int EarthSpell::ChanceToCast( Player *pCaster, Object *pObj ) {
	int iResistSkill = 0;
	if (pObj != NULL) {
		if (pObj->Type() == PLAYER) {
			Player *pRecipient = (Player *) pObj;
			if (pRecipient->m_bMagic && (CombatType() & ATTACK)) 
				iResistSkill = (int) pRecipient->magic->m_fEarth;
		}
	}
	int iEarthSkill = ( pCaster != NULL && pCaster->magic != NULL) ? (int) pCaster->magic->m_fEarth : 50 ;
	int iChance = ( iEarthSkill - iResistSkill - m_iSkillNeeded ) * 3 + 50;
	if (iChance < 0) iChance = 0;
	if (iChance > 100) iChance = 100;
	return iChance;
}

void EarthSpell::AddSkill( Magic *pMagic, const float &fDelSkill ) {
	if (pMagic != NULL)
		pMagic->m_fEarth += fDelSkill;
}

IMPLEMENT_SERIAL( Heal, EarthSpell, 1 );
void Heal::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );
}

Heal::Heal() : EarthSpell("Heal") {
    m_iManaNeeded = 5;
	m_iSkillNeeded = 5;
	image = &m_DDImage;
	CreateBitmap();
}
  
int Heal::GetCastingWeight( Player *pPlayer ) {
	app_assert( pPlayer != NULL );
	if (pPlayer->m_iHPRem < pPlayer->m_iHPTot/2) return m_iCastingWeight; 
	else return 0;
}

Image Heal::m_DDImage;
int Heal::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_HEAL, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Heal::~Heal() {}

int Heal::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pTarget = (Player *) pObj;
		if (pTarget->living > 0) {
			pTarget->m_iHPRem += 5 + rand() % 10;
			if (pTarget->m_iHPRem > pTarget->m_iHPTot) pTarget->m_iHPRem = pTarget->m_iHPTot;
			Experience( pCaster, pTarget, FRIEND );
		}
	}
	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( MajorHeal, EarthSpell, 1 );
void MajorHeal::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );
}

MajorHeal::MajorHeal() : EarthSpell("Major Heal") {
    m_iManaNeeded = 20;
	m_iSkillNeeded = 30;
	image = &m_DDImage;
	CreateBitmap();
};

Image MajorHeal::m_DDImage;
int MajorHeal::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_MAJORHEAL, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

MajorHeal::~MajorHeal() {}

int MajorHeal::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pTarget = (Player *) pObj;
		if (pTarget->living > 0) {
			int iPerc = 80 + rand() % 20;
			int iNumHP = ((pTarget->m_iHPTot - pTarget->m_iHPRem) * iPerc) / 100;
			pTarget->m_iHPRem += iNumHP;
			if (pTarget->m_iHPRem > pTarget->m_iHPTot) pTarget->m_iHPRem = pTarget->m_iHPTot;
			Experience( pCaster, pTarget, FRIEND );
		}
	}
	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}

int MajorHeal::EvaluateUse( Player *pUser ) {
	return EvaluateUseDefensive( pUser, 40 );
}


IMPLEMENT_SERIAL( GroupHeal, EarthSpell, 1 );
void GroupHeal::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );
}

GroupHeal::GroupHeal() : EarthSpell("Group Heal") {
    m_iManaNeeded = 35;
	m_iSkillNeeded = 40;
	image = &m_DDImage;
	CreateBitmap();
}
  
Image GroupHeal::m_DDImage;
int GroupHeal::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_GROUPHEAL, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

GroupHeal::~GroupHeal() {}

int GroupHeal::Cast( Player *pCaster, Object *pObj ) {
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
				int iPerc = 80 + rand() % 20;
				int iNumHP = ((pRecipient->m_iHPTot - pRecipient->m_iHPRem) * iPerc) / 100;
				pRecipient->m_iHPRem += iNumHP;
				if (pRecipient->m_iHPRem > pRecipient->m_iHPTot) pRecipient->m_iHPRem = pRecipient->m_iHPTot;
				Experience( pCaster, pRecipient, FRIEND );

				pRecipient->FightingInfo();
			}
		}
	}
	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}

int GroupHeal::EvaluateUse( Player *pUser ) {
	return EvaluateUseDefensive( pUser, 40 );
}


IMPLEMENT_SERIAL( Weaken, EarthSpell, VERSIONABLE_SCHEMA|1 );
void Weaken::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iMod;
	} else {
		ar >> m_iMod;
	}
}

Weaken::Weaken() : EarthSpell("Weaken") {
    m_iManaNeeded = 5;
	m_iSkillNeeded = 10;
	m_iDuration = 20000;
	m_iMod = 10;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
};

Image Weaken::m_DDImage;
int Weaken::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_WEAKNESS, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Weaken::~Weaken() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			pPlayer->m_pMagicProp->m_iStr = 0;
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

int Weaken::Cast( Player *pCaster, Object *pObj ) {
	if (pCaster != NULL) m_iDuration = -1; // infinite time

	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iStr) {
			CMainFrame *pMainFrame = GetMainFrame();
			if (pMainFrame == NULL) return 2;

			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::WEAK );
			if (pPlayer->KillSpellCastOn( Spell::STR )) {
				return 2; // cancel out strength and return
			}
		}
		pPlayer->m_pMagicProp->m_iStr -= m_iMod;
		Experience( pCaster, pPlayer, ENEMY );

		pPlayer->FightingInfo();
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

int Weaken::Do(unsigned long int iTime) {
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

void Weaken::ModifyPlayer( Player *pPlayer ) {
	pPlayer->m_pMagicProp->m_iStr-=m_iMod;
}



IMPLEMENT_SERIAL( Materialize, EarthSpell, 1 );
void Materialize::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );
}

Materialize::Materialize() : EarthSpell("Materialize") {
    m_iManaNeeded = 5;
};

Materialize::~Materialize() {}

int Materialize::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Toughskin, EarthSpell, VERSIONABLE_SCHEMA|2 );
void Toughskin::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iMod;
	} else {
		if (nVersion > 1) ar >> m_iMod;
	}
}

Toughskin::Toughskin() : EarthSpell("Toughskin") {
    m_iManaNeeded = 5;
	m_iMod = 10;
	m_iDuration = 20000;
	m_iSkillNeeded = 10;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
}
  
Image Toughskin::m_DDImage;
int Toughskin::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_TOUGHSKIN, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Toughskin::~Toughskin() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			// turn off protection
			pPlayer->FightingInfo();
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

int Toughskin::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pTarget = (Player *) pObj;
		if (pTarget->living > 0) {
			pTarget->FightingInfo();
			Experience( pCaster, pTarget, FRIEND );
		}
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

int Toughskin::Do(unsigned long int iTime) {
	// cast by a player
	if (iTime < m_iTimeWhenCast) {
		// destroy it
		return -1;
	}

	if (m_iDuration > 0) {
		if (iTime > m_iTimeWhenCast + m_iDuration) {
			return -1;
		}
		return 1;
	}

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

void Toughskin::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iDamageAbs)+=m_iMod;
}



IMPLEMENT_SERIAL( CurePoison, EarthSpell, 1 );
void CurePoison::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );
}

CurePoison::CurePoison() : EarthSpell("Cure Poison") {
    m_iManaNeeded = 5;
	m_iSkillNeeded = 10;
	image = &m_DDImage;
	CreateBitmap();
};

Image CurePoison::m_DDImage;
int CurePoison::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_CURE_POISON, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

CurePoison::~CurePoison() {
}

int CurePoison::Cast( Player *pCaster, Object *pObj ) {
	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iPoison) {
			if (pCaster == NULL) { // potion
				pPlayer->m_iPoison -= 100;
			} else {
				pPlayer->m_iPoison -= ::rand() % ( (int) (pCaster->magic->m_fEarth*3.0));
			}
			if (pPlayer->m_iPoison < 0) pPlayer->m_iPoison = 0;
			Experience( pCaster, pPlayer, FRIEND );
		}
	}
    // DO NOT add to list
    //return Spell::Cast( pCaster, pObj );
	return 2;
}


IMPLEMENT_SERIAL( Haste, EarthSpell, VERSIONABLE_SCHEMA|2 );
void Haste::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iMod;
	} else {
		if (nVersion > 1) ar >> m_iMod;
	}
}

Haste::Haste() : EarthSpell("Haste") {
    m_iManaNeeded = 5;
	m_iSkillNeeded = 10;
	m_iDuration = 20000;
	m_iMod = 100;
	image = &m_DDImage;
	CreateBitmap();
}
  
Image Haste::m_DDImage;
int Haste::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_HASTE, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Haste::~Haste() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			pPlayer->m_pMagicProp->m_iHaste -= m_iMod;
			pPlayer->FightingInfo();
		}
	}
}

int Haste::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pTarget = (Player *) pObj;
		if (pTarget->living > 0) {
			pTarget->m_pMagicProp->m_iHaste += m_iMod;
			pTarget->FightingInfo();
			Experience( pCaster, pTarget, FRIEND );
		}
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

int Haste::EvaluateUse( Player *pUser ) {
	return EvaluateUseDefensive( pUser, 0 );
}

void Haste::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iHaste)+=m_iMod;
	if (pPlayer->m_pMagicProp->m_iHaste > 100) pPlayer->m_pMagicProp->m_iHaste = 100;
}


IMPLEMENT_SERIAL( Grounding, EarthSpell, 1 );
void Grounding::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );
}

Grounding::Grounding() : EarthSpell("Grounding") {
    m_iManaNeeded = 10;
	m_iSkillNeeded = 10;
	m_iDuration = 1;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
};

Image Grounding::m_DDImage;
int Grounding::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_GROUNDING, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Grounding::~Grounding() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			// turn off protection
			pPlayer->m_pMagicProp->m_iGrounded = 0;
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

int Grounding::Cast( Player *pCaster, Object *pObj ) {

	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iGrounded) {
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			if (pMainFrame == NULL) return 2;

			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::GROUND );
			Experience( pCaster, pPlayer, FRIEND );
		}
		pPlayer->m_pMagicProp->m_iGrounded = 100;
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

int Grounding::Do(unsigned long int iTime) {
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

void Grounding::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iGrounded)+=100;
}


IMPLEMENT_SERIAL( Strength, EarthSpell, VERSIONABLE_SCHEMA|2 );
void Strength::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iMod;
	} else {
		ar >> m_iMod;
	}
}

Strength::Strength() : EarthSpell("Strength") {
    m_iManaNeeded = 5;
	m_iSkillNeeded = 5;
	m_iMod = 10;
	m_iDuration = 20000;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
};

Image Strength::m_DDImage;
int Strength::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_STRENGTH, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Strength::~Strength() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			pPlayer->m_pMagicProp->m_iStr = 0;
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

int Strength::Cast( Player *pCaster, Object *pObj ) {
	if (pCaster != NULL) m_iDuration = -1; // infinite time

	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iStr) {
			CMainFrame *pMainFrame = GetMainFrame();
			if (pMainFrame == NULL) return 2;

			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::STR  );
			if (pPlayer->KillSpellCastOn( Spell::WEAK )) {
				return 2; // cancel out weakness and return
			}
		}
		pPlayer->m_pMagicProp->m_iStr += m_iMod;
		Experience( pCaster, pPlayer, FRIEND );
		pPlayer->FightingInfo();
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

int Strength::Do(unsigned long int iTime) {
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

void Strength::ModifyPlayer( Player *pPlayer ) {
	pPlayer->m_pMagicProp->m_iStr+=m_iMod;
}




IMPLEMENT_SERIAL( Stoneskin, EarthSpell, VERSIONABLE_SCHEMA|1 );
void Stoneskin::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iMod;
	} else {
		ar >> m_iMod;
	}
}

Stoneskin::Stoneskin() : EarthSpell("Stoneskin") {
    m_iManaNeeded = 15;
	m_iMod = 30;
	m_iDuration = 20000;
	m_iSkillNeeded = 20;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
}
  
Image Stoneskin::m_DDImage;
int Stoneskin::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_STONESKIN, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Stoneskin::~Stoneskin() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			// turn off protection
			pPlayer->FightingInfo();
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

int Stoneskin::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pTarget = (Player *) pObj;
		if (pTarget->living > 0) {
			pTarget->FightingInfo();
			Experience( pCaster, pTarget, FRIEND );
		}
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

int Stoneskin::Do(unsigned long int iTime) {
	// cast by a player
	if (iTime < m_iTimeWhenCast) {
		// destroy it
		return -1;
	}

	if (m_iDuration > 0) {
		if (iTime > m_iTimeWhenCast + m_iDuration) {
			return -1;
		}
		return 1;
	}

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

void Stoneskin::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iDamageAbs)+=m_iMod;
}





IMPLEMENT_SERIAL( Etherealize, EarthSpell, 1 );
void Etherealize::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );
}

Etherealize::Etherealize() : EarthSpell("Etherealize") {
    m_iManaNeeded = 5;
};

Etherealize::~Etherealize() {}

int Etherealize::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Revive, EarthSpell, 1 );
void Revive::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );
}

Revive::Revive() : EarthSpell("Revive") {
    m_iManaNeeded = 5;
};

Revive::~Revive() {}

int Revive::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Depetrification, EarthSpell, 1 );
void Depetrification::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );
}

Depetrification::Depetrification() : EarthSpell("Depetrification") {
    m_iManaNeeded = 5;
};

Depetrification::~Depetrification() {}

int Depetrification::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Petrify, EarthSpell, 1 );
void Petrify::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(WaterSpell));
	EarthSpell::Serialize( ar );
}

Petrify::Petrify() : EarthSpell("Petrify") {
    m_iManaNeeded = 20;
	m_iSkillNeeded = 30;
	m_iDuration = 20000;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
};

Image Petrify::m_DDImage;
int Petrify::CreateBitmap() {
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

Petrify::~Petrify() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			pPlayer->m_pMagicProp->m_iStoned--;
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

int Petrify::Cast( Player *pCaster, Object *pObj ) {
	//if (pCaster != NULL) m_iDuration = -1; // infinite time

	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iFrozen) {
			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::FREEZE );
		}
		pPlayer->m_pMagicProp->m_iStoned++;
		Experience( pCaster, pPlayer, ENEMY );

		m_iDuration = (int)  ((double) m_iDuration * (( 100.0 - (double) pPlayer->m_pMagicProp->m_iEarthProt ) / 100.0));
		pPlayer->FightingInfo();
	}
    
	// add to list
    return Spell::Cast( pCaster, pObj );
}

int Petrify::Do(unsigned long int iTime) {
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

void Petrify::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iStoned)++;
}


IMPLEMENT_SERIAL( Earthquake, EarthSpell, 1 );

void Earthquake::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(EarthSpell));
	EarthSpell::Serialize( ar );
}

Earthquake::Earthquake() : EarthSpell("Earthquake") {
    m_iManaNeeded = 5;
};

Earthquake::~Earthquake() {}

int Earthquake::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}
