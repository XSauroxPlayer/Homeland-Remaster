// SpellsFire.cpp : implementation of the FireSpell class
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
#include "Missile.h"
#include "Globals.h"
#include "Sign.h" // for statuebow for fireball
#include "Objects.h" // for fireball

#include "Group.h"
#include "Player.h"
#include "Map.h"
#include "Line.h"
#include "LightSource.h"
#include "Players.h"
#include "Undead.h"
#include "MagicProperties.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// **********************************************************
// Fire Spells
// **********************************************************

IMPLEMENT_SERIAL( FireSpell, Spell, 1 );
void FireSpell::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Spell));
	Spell::Serialize( ar );
}

FireSpell::FireSpell(CString n) : Spell( n ) {
    m_iManaNeeded = 0;
};

int FireSpell::ChanceToCast( Player *pCaster, Object *pObj ) {
	int iResistSkill = 0;
	if (pObj != NULL) {
		if (pObj->Type() == PLAYER) {
			Player *pRecipient = (Player *) pObj;
			if (pRecipient->m_bMagic && (CombatType() & ATTACK)) 
				iResistSkill = (int) pRecipient->magic->m_fFire;
		}
	}
	int iFireSkill = ( pCaster != NULL && pCaster->magic != NULL) ? (int) pCaster->magic->m_fFire : 50 ;
	int iChance = ( iFireSkill - iResistSkill - m_iSkillNeeded ) * 3 + 50;
	if (iChance < 0) iChance = 0;
	if (iChance > 100) iChance = 100;
	return iChance;
}

void FireSpell::AddSkill( Magic *pMagic, const float &fDelSkill) {
	if (pMagic != NULL)
		pMagic->m_fFire += fDelSkill;
}


IMPLEMENT_SERIAL( Light, FireSpell, 1 );
void Light::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}


Light::Light() : FireSpell("Light") {
    m_iManaNeeded = 5;
	m_iSkillNeeded = 5;
	m_iDuration = 1;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 5000;
}
  
Image Light::m_DDImage;
int Light::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_INV_MAGELIGHT, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


Light::~Light() {
	// remove it from the list first, so ~MageLight cannot find it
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

	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			// turn off light
			LightSource *pLight = pPlayer->GetLightSource();
			if (pLight!=NULL && pLight->LType() ==  LightSource::MAGELIGHT) {
				pPlayer->RemoveUseable( pLight );
			}
		}
	}
}

void Light::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iMageLight)++;
}

MageLight::~MageLight() {
	// kill the spell
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;

	if (m_iRemoving) {
		POSITION POS = pMainFrame->m_SpellsInUse.GetHeadPosition(), POS2;
		while ((POS2 = POS) != NULL) {
			Spell *pSpell = (Spell *) pMainFrame->m_SpellsInUse.GetNext( POS );
			if (pSpell->m_iSpellNum == m_iSpellNum) {
				pMainFrame->m_SpellsInUse.RemoveAt( POS2 );
				delete pSpell;
			}
		}
	}
}

int Light::Cast( Player *pCaster, Object *pObj ) {

	if (pObj->Type() != PLAYER) return 2;

	Player *pPlayer = (Player *) pObj;

	MageLight *pMageLight = new MageLight( m_iSpellNum = m_iSpellNum );
	CCanUse CanUse = pPlayer->CanAddUseable( pMageLight );
	switch( CanUse.m_iError ) {
		case CCanUse::CAN_USE:
		case CCanUse::CONFLICT:
			// will automatically kill old spells
			pPlayer->Use( pMageLight );
			pPlayer->m_pMagicProp->m_iMageLight = 1;
			break;
		case CCanUse::NOT_ABLE:
		case CCanUse::UNUSEABLE:
			delete pMageLight;
			DDMessageBox( "Eh?" );
			break;
					}

	Experience( pCaster, NULL, ANYONE);

    // add to list
    return Spell::Cast( pCaster, pObj );
}

int Light::Do(unsigned long int iTime) {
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

IMPLEMENT_SERIAL( Dazzle, FireSpell, 1 );
void Dazzle::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}

Dazzle::Dazzle() : FireSpell("Dazzle") {
    m_iManaNeeded = 5;
};

Dazzle::~Dazzle() {}

int Dazzle::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( FlameDart, FireSpell, 1 );
void FlameDart::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}

FlameDart::FlameDart() : FireSpell("Flame Dart") {
    m_iManaNeeded = 5;
	m_iSkillNeeded = 5;
	image = &m_DDImage;
	CreateBitmap();
}
  
Image FlameDart::m_DDImage;
int FlameDart::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_FLAMEDART, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

FlameDart::~FlameDart() {}

int FlameDart::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) return 0;
	if (pObj->Type() != PLAYER) return 0;
	Player *pDefender = (Player *) pObj;

	// put ObjectHolder in map for drawing
	LightSource *pLight = new LightSource();
	pLight->m_iIntensity = 50;
	Missile *pMissile = new MagicMissile( 1, pCaster, NULL, m_iSkillCaster, Player::FIRE_HIT, pLight );
	double dMult = 1.0;
	if (pCaster != NULL) dMult = pCaster->m_dLevelM;
	pMissile->m_iDamBase = (int) (1.0 * dMult);
	pMissile->m_iDamRange = (int) ((4.0-1.0) * dMult);
	ObjectHolder *pOH = new ObjectHolder( pCaster->pos, pMissile );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CObList Ignore;

	// put FiredMissile in DoObjects for updating position
	FiredMissile *pFired = new FiredMissile( pMissile, pCaster->m_iPlayerNum, pDefender->m_iPlayerNum, 
		pCaster->pos, pDefender->pos, pMainFrame->m_time, 10, pOH );
	pMainFrame->DoObjects.AddHead( pFired );
	pMainFrame->map_master->Insert( pOH->pos, pOH, Ignore );
	
	// make sound

	// gain experience
	Experience( pCaster, pDefender, ENEMY);

	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}

int FlameDart::DamageIfHit( Player *pCaster, Player *pDef) { 
	// does nothing
	double dMult = 1.0;
	if (pCaster != NULL) dMult = pCaster->m_dLevelM;
	return (int) (4.0 * dMult);
}


IMPLEMENT_SERIAL( FlameWeapon, FireSpell, 1 );
void FlameWeapon::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}

FlameWeapon::FlameWeapon() : FireSpell("Flame Weapon") {
    m_iManaNeeded = 5;
};

FlameWeapon::~FlameWeapon() {}

int FlameWeapon::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( ProtectFromFire, FireSpell, 1 );
void ProtectFromFire::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}

ProtectFromFire::ProtectFromFire() : FireSpell("Protect from Fire") {
    m_iManaNeeded = 10;
	m_iSkillNeeded = 10;
	m_iDuration = 1;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
}
  
Image ProtectFromFire::m_DDImage;
int ProtectFromFire::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_PFF, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

ProtectFromFire::~ProtectFromFire() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			// turn off protection
			//if (pPlayer->m_pMagicProp->m_iFireProt==1) pPlayer->m_pMagicProp->m_iProtectFromFire = 0;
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

int ProtectFromFire::Cast( Player *pCaster, Object *pObj ) {

	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iFireProt) {
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			if (pMainFrame == NULL) return 2;

			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::PFF );
		}
		if (pPlayer->m_pMagicProp->m_iFireProt==0) pPlayer->m_pMagicProp->m_iFireProt = 100; // if ==2, its innate
		// gain experience
		Experience( pCaster, pPlayer, FRIEND);
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

int ProtectFromFire::Do(unsigned long int iTime) {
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

void ProtectFromFire::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iFireProt)+=100;
}

int ProtectFromFire::GetCastingWeight( Player *pCaster ) {
	if (pCaster == NULL) return m_iCastingWeight;

	// go thru own team
	Group *pParent = pCaster->Parent;
	POSITION POS = pParent->GetHeadPosition(), POS2;
	POSITION iWhich[100];
	int iCount=0; // max 100 members
	while ((POS2=POS) != NULL) {
		Member *pMem = pParent->GetNext( POS );
		if (pMem->Type() != PLAYER) continue;
		Player *pPlayer = (Player *) pMem;
		if (!pPlayer->m_pMagicProp->m_iFireProt) {
			iWhich[ iCount ] = POS2;
			iCount++;
		}
	}

	if (!iCount) return 0;

	// pick which one
	int iRand = ::rand() % iCount;
	m_pTarget = (Player *) pParent->GetAt( iWhich[ iRand ] );

	return m_iCastingWeight;
}

IMPLEMENT_SERIAL( Sunlight, FireSpell, 1 );
void Sunlight::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}

Sunlight::Sunlight() : FireSpell("Sunlight") {
    m_iManaNeeded = 20;
	m_iSkillNeeded = 25;
	image = &m_DDImage;
	CreateBitmap();
};

Sunlight::~Sunlight() {}

Image Sunlight::m_DDImage;
int Sunlight::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_SUNLIGHT, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


void Spell::PlayerVisible( CObList &VisibleList, Player *pPlayer1, Player *pPlayer2, MapMaster *pMapMaster ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pPlayer1 == pPlayer2) return;

	int iVisible = pMapMaster->WithinRangeScreen( pPlayer1->pos, pPlayer2->pos );
	if (iVisible) {
		CPoint ptCell1 = pMapMaster->SetCell( pPlayer1->pos );
		CPoint ptCell2 = pMapMaster->SetCell( pPlayer2->pos );
		CPoint ptDelCell = ptCell2 - ptCell1;

		CPoint ptStart( ptCell1.x-pMapMaster->tx, ptCell1.y-pMapMaster->ty );
		if (ptStart.x < 0) ptStart.x += pMapMaster->worldcellx;
		if (ptStart.y < 0) ptStart.y += pMapMaster->worldcelly;
		iVisible = pMapMaster->IsVisible( ptStart.x, ptStart.y, ptDelCell.x, ptDelCell.y );
	}

	if (iVisible) {
		VisibleList.AddHead( pPlayer2 );
	}
}

void Spell::Search( CObList &VisibleList, Player *pPlayer, Group &grp, MapMaster *pMapMaster ) {
	POSITION POS = grp.GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = (Member *) grp.GetNext( POS );
		if ( pMem->Type() == GROUP ) {
			Group *pGroup = (Group *) pMem;
			Search( VisibleList, pPlayer, *pGroup, pMapMaster  );
		} else {
			Player *pPlayer2 = (Player *) pMem;
			PlayerVisible( VisibleList, pPlayer, pPlayer2, pMapMaster );
		}
	}
}

int Sunlight::Cast( Player *pCaster, Object *pObj ) {
	// find all undead near caster
	CObList VisibleList;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	Search( VisibleList, pCaster, *(pMainFrame->AllGroups), pMainFrame->map_master );

	POSITION POS = VisibleList.GetHeadPosition();
	while (POS != NULL) {
		Player *pPlayer = (Player *) VisibleList.GetNext( POS );
		if (pPlayer->IsKindOf( RUNTIME_CLASS( Undead ) )) {
			int iDamage = 20 + rand()%40; // 20 - 60 damage
			pPlayer->Hit( iDamage );
			if (pPlayer->living <= 0) pPlayer->living = -10; // stay dead

			Experience( pCaster, pPlayer, ENEMY);
		}
	}

	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Aurasight, FireSpell, 1 );
void Aurasight::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}

Aurasight::Aurasight() : FireSpell("Aurasight") {
    m_iManaNeeded = 5;
};

Aurasight::~Aurasight() {}

int Aurasight::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Incinerate, FireSpell, 1 );
void Incinerate::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}

Incinerate::Incinerate() : FireSpell("Incinerate") {
    m_iManaNeeded = 5;
};

Incinerate::~Incinerate() {}

int Incinerate::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( FireAura, FireSpell, 1 );
void FireAura::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}

FireAura::FireAura() : FireSpell("FireAura") {
    m_iManaNeeded = 5;
};

FireAura::~FireAura() {}

int FireAura::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Fireball, FireSpell, 1 );
void Fireball::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}

Fireball::Fireball() : FireSpell("Fireball") {
    m_iManaNeeded = 10;
	m_iSkillNeeded = 10;
	image = &m_DDImage;
	CreateBitmap();
}

Image Fireball::m_DDImage;
int Fireball::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_FIREBALL, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Fireball::~Fireball() {}

int Fireball::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) return 0;
	if (pObj->m_pHolder == NULL) return 0;
	//if (pObj->Type() != PLAYER) return 0;
	//Player *pDefender = (Player *) pObj;

	// put ObjectHolder in map for drawing
	LightSource *pLight = new LightSource();
	pLight->m_iIntensity = 70;
	Missile *pMissile = new MagicMissile( 1, pCaster, NULL, m_iSkillCaster, Player::FIRE_HIT, pLight );
	double dMult = 1.0;
	if (pCaster != NULL) dMult = pCaster->m_dLevelM;
	pMissile->m_iDamBase = (int) (3.0 * dMult);
	pMissile->m_iDamRange = (int) ((10.0-3.0) * dMult);
	ObjectHolder *pOH = new ObjectHolder( pCaster->pos, pMissile );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CObList Ignore;

	// put FiredMissile in AllGroups for updating position
	int iTargetNum = -1;
	if (pObj != NULL && pObj->Type() == PLAYER) iTargetNum = ((Player *)pObj)->m_iPlayerNum;
	FiredMissile *pFired = new FiredMissile( pMissile, pCaster->m_iPlayerNum, iTargetNum, 
		pCaster->pos, pObj->m_pHolder->pos, pMainFrame->m_time, 10, pOH );
	pMainFrame->DoObjects.AddHead( pFired );
	pMainFrame->map_master->Insert( pOH->pos, pOH, Ignore );
	
	// make sound
	if (pObj->Type() == PLAYER) {
		Player *pDefender = (Player *) pObj;
		Experience( pCaster, pDefender, ENEMY);
	} else {
		Experience( pCaster, NULL, ANYONE );
	}

	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}

int Fireball::DamageIfHit( Player *pCaster, Player *pDef) { 
	// not used
	double dMult = 1.0;
	if (pCaster != NULL) dMult = pCaster->m_dLevelM;
	return (int) (12.0 * dMult);
}


int Fireball::CanUseOn( Object *pObject ) { 
	if (Spell::CanUseOn( pObject )) return 1;

	if (pObject->IsKindOf( RUNTIME_CLASS( StatueBow ) ) ) {
		return 1;
	}
	if (pObject->IsKindOf( RUNTIME_CLASS( StatueMelcor ) ) ) {
		return 1;
	}
	if (pObject->IsKindOf( RUNTIME_CLASS( IceCrystal ) ) ) {
		return 1;
	}
	return 0; 
}

void StatueBow::Hit(int iDamage, int iHitType, Weapon *pWeapon) { 
	if (iDamage <= 0) return;
	if (iHitType != Object::FIRE_HIT) return;

	if (MessageNodeName == CString("STATUE") || 
		MessageNodeName == CString("")) return;

	// now find the player
	Player *pPlayer = (Player *) FindPlayer( 2369 );
	if (pPlayer == NULL) {
		DDMessageBox("Invalid Player Number in NPC_ACTIVATE.");
	} else
		pPlayer->Activate( 1 );

	// trigger statue destruction
	if (m_pHolder == NULL) return;
	GetMapMaster()->Remove( m_pHolder->pos, m_pHolder);
	delete m_pHolder, m_pHolder = NULL;
	delete this;

} 

void StatueMelcor::Hit(int iDamage, int iHitType, Weapon *pWeapon) { 
	if (iDamage <= 0) return;
	if (iHitType != Object::FIRE_HIT) return;

	if (MessageNodeName == CString("STATUE") || 
		MessageNodeName == CString("")) return;

	// now find the player
	Player *pPlayer = (Player *) FindPlayer( 2369 );
	if (pPlayer == NULL) {
		DDMessageBox("Invalid Player Number in NPC_ACTIVATE.");
	} else
		pPlayer->Activate( 1 );

	// trigger statue destruction
	if (m_pHolder == NULL) return;
	GetMapMaster()->Remove( m_pHolder->pos, m_pHolder);
	delete m_pHolder, m_pHolder = NULL;
	delete this;

} 

void IceCrystal::Hit(int iDamage, int iHitType, Weapon *pWeapon) { 
	if (iDamage <= 0) return;
	if (iHitType != Object::FIRE_HIT) return;

	// trigger IceCrystal destruction
	if (m_pHolder == NULL) return;
	GetMapMaster()->Remove( m_pHolder->pos, m_pHolder);
	delete m_pHolder, m_pHolder = NULL;
	delete this;

} 


IMPLEMENT_SERIAL( MajorDazzle, FireSpell, 1 );
void MajorDazzle::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}

MajorDazzle::MajorDazzle() : FireSpell("Major Dazzle") {
    m_iManaNeeded = 5;
};

MajorDazzle::~MajorDazzle() {}

int MajorDazzle::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Immolation, FireSpell, 1 );
void Immolation::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}

Immolation::Immolation() : FireSpell("Immolation") {
    m_iManaNeeded = 5;
};

Immolation::~Immolation() {}

int Immolation::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( InvokeDaemon, FireSpell, 1 );

void InvokeDaemon::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FireSpell));
	FireSpell::Serialize( ar );
}

InvokeDaemon::~InvokeDaemon() {}

InvokeDaemon::InvokeDaemon() : FireSpell("Invoke Daemon") {
    m_iManaNeeded = 5;
};

int InvokeDaemon::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}

