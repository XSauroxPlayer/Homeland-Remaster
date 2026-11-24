// SpellsAir.cpp : implementation of the AirSpell class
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

#include "Group.h"
#include "Player.h"
#include "Map.h"
#include "Line.h"
#include "Missile.h"
#include "Objects.h"
#include "LightSource.h"
#include "MagicProperties.h"
#include "AStar.h"
#include "Explosion.h"
#include "DSound.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



// **********************************************************
// Air Spells
// **********************************************************

IMPLEMENT_SERIAL( AirSpell, Spell, 1 );
void AirSpell::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Spell));
	Spell::Serialize( ar );
}

AirSpell::AirSpell(CString n) : Spell( n ) {
    m_iManaNeeded = 0;
};

int AirSpell::ChanceToCast( Player *pCaster, Object *pObj ) {
	int iResistSkill = 0;
	if (pObj != NULL) {
		if (pObj->Type() == PLAYER) {
			Player *pRecipient = (Player *) pObj;
			if ((pCaster != NULL && pCaster->Parent != pRecipient->Parent) || pCaster == NULL) {
				if (pRecipient->m_bMagic && (CombatType() & ATTACK)) 
					iResistSkill = (int) pRecipient->magic->m_fAir;
			}
		}
	}
	int iAirSkill = ( pCaster != NULL && pCaster->magic != NULL) ? (int) pCaster->magic->m_fAir : 50 ;
	int iChance = ( iAirSkill - iResistSkill - m_iSkillNeeded ) * 3 + 50;
	if (iChance < 0) iChance = 0;
	if (iChance > 100) iChance = 100;
	return iChance;
}

void AirSpell::AddSkill( Magic *pMagic, const float &fDelSkill ) {
	if (pMagic != NULL)
		pMagic->m_fAir += fDelSkill;
}


IMPLEMENT_SERIAL( Shock, AirSpell, 1 );
void Shock::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

Shock::Shock() : AirSpell("Shock") {
    m_iManaNeeded = 10;
	m_iSkillNeeded = 10;
	m_iDuration = 1;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
};

Image Shock::m_DDImage;
int Shock::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_SHOCK, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Shock::~Shock() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			// turn off shock
			pPlayer->m_pMagicProp->m_iShockDamage = 0;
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

int Shock::Cast( Player *pCaster, Object *pObj ) {

	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iShockDamage) {
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			if (pMainFrame == NULL) return 2;

			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::SHOCK );
		}
		pPlayer->m_pMagicProp->m_iShockDamage = 100;
		Experience( pCaster, pPlayer, FRIEND );
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

int Shock::Do(unsigned long int iTime) {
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

void Shock::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iShockDamage)+=100;
}



IMPLEMENT_SERIAL( CallDragon, AirSpell, 1 );
void CallDragon::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

CallDragon::CallDragon() : AirSpell("CallDragon") {
    m_iManaNeeded = 20;
	m_iSkillNeeded = 20;
	image = &m_DDImage;
	CreateBitmap();
};

Image CallDragon::m_DDImage;
int CallDragon::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_DRAGON_ICON, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

CallDragon::~CallDragon() {
}


IMPLEMENT_SERIAL( Telekinesis, AirSpell, 1 );
void Telekinesis::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

Telekinesis::Telekinesis() : AirSpell("Telekinesis") {
    m_iManaNeeded = 20;
	m_iSkillNeeded = 20;
	image = &m_DDImage;
	CreateBitmap();
};

Image Telekinesis::m_DDImage;
int Telekinesis::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_SHOCK, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Telekinesis::~Telekinesis() {}

int Telekinesis::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) return 2;
    if (pObj->Type() == SCENERY && 
		((Scenery *) pObj)->SType() == IDB_LEVER_2STATE) {
		pObj->ReceiveSignal( -1, NULL );
		Experience( pCaster, NULL, ANYONE);
	}
	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}

int Telekinesis::CanUseOn( Object *pObject ) { 
	if (Spell::CanUseOn( pObject )) return 1;

    if (pObject->Type() == SCENERY && 
		((Scenery *) pObject)->SType() == IDB_LEVER_2STATE) {
		return 1;
	}
	return 0; 
}


IMPLEMENT_SERIAL( Shelter, AirSpell, 1 );
void Shelter::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

Shelter::Shelter() : AirSpell("Shelter") {
    m_iManaNeeded = 5;
};

Shelter::~Shelter() {}

int Shelter::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Dispel, AirSpell, 1 );
void Dispel::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

Dispel::Dispel() : AirSpell("Dispel") {
    m_iManaNeeded = 5;
};

Dispel::~Dispel() {}

int Dispel::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Blink, AirSpell, 1 );
void Blink::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

CDSound *Blink::m_pSound[Blink::st_AllSounds];
int Blink::m_iCnt;
Blink::Blink() : AirSpell("Blink") {
    m_iManaNeeded = 15;
	m_iSkillNeeded = 20;
	image = &m_DDImage;
	CreateBitmap();
	m_iExplosion = 0;

	m_iCnt++;
	if (m_iCnt==1) {
		m_pSound[st_BlinkDepart] = new CDSound( "SpellBlink.wav" );
		m_pSound[st_BlinkDepart2] = new CDSound( "SpellBlink.wav" );
		m_pSound[st_BlinkDepart3] = new CDSound( "SpellBlink.wav" );
		m_pSound[st_BlinkArrive] = new CDSound( "SpellBlink.wav" );
		m_pSound[st_BlinkArrive2] = new CDSound( "SpellBlink.wav" );
		m_pSound[st_BlinkArrive3] = new CDSound( "SpellBlink.wav" );
	}
};

Image Blink::m_DDImage;
int Blink::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_BLINK, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Blink::~Blink() {
	m_iExplosion = 0;
	m_iCnt--;
	if (m_iCnt==0) {
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
}

int Blink::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) pObj = pCaster;
	if (pObj->Type() == PLAYER) {
		Player *pTarget = (Player *) pObj;
		ObjectHolder *pHolder = pTarget->m_pHolder;
		if (pHolder == NULL) return 2;

		if (pTarget->living > 0) {
			MapMaster *pMapMaster = GetMapMaster();
			CPoint3D ptTarget(0, 0, 0);

			// chose target position
			int iCnt2 = 0;
			while (iCnt2 < 20) {
				iCnt2++;
				// pick a nearby point
				CPoint ptCell = GetMapMaster()->SetCell( pTarget->pos );
				CPoint ptNearby( ptCell.x - 2 + ::rand()%4, ptCell.y - 2 + ::rand()%4 );

				// test to see if there is a path to this point
				Path pPath;
				pPath.Init( ptCell.x, ptCell.y, ptNearby.x, ptNearby.y, 
					pMapMaster );

				if (pPath.IsValidPath()) {
					iCnt2 = 20;
					ptTarget.x = ptNearby.x * CELLX + CELLX / 2;
					ptTarget.y = ptNearby.y * CELLY + CELLY / 2;
				}
			}
			if (ptTarget.x != 0 && ptTarget.y != 0) {
				CObList Ignore;
				if (m_iExplosion) {
					Explosion *pExplosion = new Explosion( 1 ); // only upward direction
					pExplosion->SetBlast( 0 ); // no reprocussions
					ObjectHolder *pOHNew = new ObjectHolder( ptTarget, pExplosion );
					int iExplode = pMapMaster->Insert( ptTarget, pOHNew, Ignore );
					if (!iExplode) {
						delete pExplosion;
						delete pOHNew;
					}
				}
				CPoint3D ptOld = pTarget->pos;
				BlinkDepartSound( pTarget );

				pMapMaster->UpdateCell( pTarget->pos, ptTarget, pHolder );
				if (pTarget->control_player < 0) {
					CMainFrame *pMainFrame = GetMainFrame();
					pMainFrame->m_ptMap = pTarget->pos;
					if ((pMapMaster->UpdateOHList( pMainFrame->m_ptMap )) == -3) {
						//pMainFrame->Load();
						SetLoaded( 1 );
					}
				}
				BlinkArriveSound( pTarget );

				if (m_iExplosion) {
					Explosion *pExplosion = new Explosion( 1 ); // only upward direction
					pExplosion->SetBlast( 0 ); // no reprocussions
					ObjectHolder *pOHNew = new ObjectHolder( ptOld, pExplosion );
					int iExplode = pMapMaster->Insert( ptOld, pOHNew, Ignore );
					if (!iExplode) {
						delete pExplosion;
						delete pOHNew;
					}
				}
				return 2; //Spell::Cast( pCaster, pObj );
			}

			Experience( pCaster, pTarget, FRIEND );
		}
	}
	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}

IMPLEMENT_SERIAL( SummonAnimals, AirSpell, 1 );
void SummonAnimals::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

SummonAnimals::SummonAnimals() : AirSpell("SummonAnimals") {
    m_iManaNeeded = 5;
};

SummonAnimals::~SummonAnimals() {}

int SummonAnimals::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( LightningBolt, AirSpell, 1 );
void LightningBolt::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}


LightningBolt::LightningBolt() : AirSpell("LightningBolt") {
    m_iManaNeeded = 5;
	m_iSkillNeeded = 5;
	image = &m_DDImage;
	CreateBitmap();
};

Image LightningBolt::m_DDImage;
int LightningBolt::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_LIGHTNING, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

int LightningBolt::DamageIfHit( Player *pCaster, Player *pDef) { 
	// not called
	double dMult = 1.0;
	if (pCaster != NULL) dMult = pCaster->m_dLevelM;
	return (int) (8.0 * dMult);
}

LightningBolt::~LightningBolt() {}

int LightningBolt::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) return 0;
	if (pObj->Type() != PLAYER) return 0;
	Player *pDefender = (Player *) pObj;

	// put ObjectHolder in map for drawing
	LightSource *pLight = new LightSource();
	pLight->m_iIntensity = 20;
	Missile *pMissile = new MagicMissile( 2, pCaster, NULL, m_iSkillCaster, Player::AIR_HIT, pLight );
	double dMult = 1.0;
	if (pCaster != NULL) dMult = pCaster->m_dLevelM;
	pMissile->m_iDamBase = (int) (2.0 * dMult);
	pMissile->m_iDamRange = (int) ((8.0-2.0) * dMult);
	ObjectHolder *pOH = new ObjectHolder( pCaster->pos, pMissile );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CObList Ignore;

	// put FiredMissile in AllGroups for updating position
	FiredMissile *pFired = new FiredMissile( pMissile, pCaster->m_iPlayerNum, pDefender->m_iPlayerNum,
		pCaster->pos, pDefender->pos, pMainFrame->m_time, 6, pOH );
	pMainFrame->DoObjects.AddHead( pFired );
	pMainFrame->map_master->Insert( pOH->pos, pOH, Ignore );
	
	// experience
	Experience( pCaster, pDefender, ENEMY );

	// make sound

	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}

int LightningBolt::EvaluateUse( Player *pUser ) {
	return EvaluateUseSR( pUser );
}


IMPLEMENT_SERIAL( SheetLightning, AirSpell, 1 );
void SheetLightning::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}


SheetLightning::SheetLightning() : AirSpell("Sheet Lightning") {
    m_iManaNeeded = 20;
	m_iSkillNeeded = 50;
	image = &m_DDImage;
	CreateBitmap();
};

Image SheetLightning::m_DDImage;
int SheetLightning::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_LIGHTNING_SHEET, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

int SheetLightning::DamageIfHit( Player *pCaster, Player *pDef) { 
	// not called
	double dMult = 1.0;
	if (pCaster != NULL) dMult = pCaster->m_dLevelM;
	return (int) (8.0 * dMult);
}

SheetLightning::~SheetLightning() {}

int SheetLightning::Cast( Player *pCaster, Object *pObj ) {

	POSITION POS = pCaster->m_Defenders.GetHeadPosition();
	while (POS != NULL) {
		Player *pDefender = (Player *) pCaster->m_Defenders.GetNext( POS );

		// put ObjectHolder in map for drawing
		LightSource *pLight = new LightSource();
		pLight->m_iIntensity = 20;
		Missile *pMissile = new MagicMissile( 2, pCaster, NULL, m_iSkillCaster, Player::AIR_HIT, pLight );
		double dMult = 1.0;
		if (pCaster != NULL) dMult = pCaster->m_dLevelM;
		pMissile->m_iDamBase = (int) (2.0 * dMult);
		pMissile->m_iDamRange = (int) ((8.0-2.0) * dMult);
		ObjectHolder *pOH = new ObjectHolder( pCaster->pos, pMissile );
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		CObList Ignore;

		// put FiredMissile in AllGroups for updating position
		FiredMissile *pFired = new FiredMissile( pMissile, pCaster->m_iPlayerNum, pDefender->m_iPlayerNum, 
			pCaster->pos, pDefender->pos, pMainFrame->m_time, 6, pOH );
		pMainFrame->DoObjects.AddHead( pFired );
		pMainFrame->map_master->Insert( pOH->pos, pOH, Ignore );
		
		// experience
		Experience( pCaster, pDefender, ENEMY );
	}

	// make sound

	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}

int SheetLightning::EvaluateUse( Player *pUser ) {
	return EvaluateUseSR( pUser );
}


IMPLEMENT_SERIAL( Invisibility, AirSpell, 1 );
void Invisibility::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

Invisibility::Invisibility() : AirSpell("Invisibility") {
    m_iManaNeeded = 20;
	m_iSkillNeeded = 20;
	m_iDuration = 20000;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
};

Image Invisibility::m_DDImage;
int Invisibility::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_INVIS, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Invisibility::~Invisibility() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			// turn off invisibility
			pPlayer->m_pMagicProp->m_iInvisible = 0;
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

int Invisibility::Cast( Player *pCaster, Object *pObj ) {
	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iInvisible) {
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			if (pMainFrame == NULL) return 2;

			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::INVIS );
		}
		pPlayer->m_pMagicProp->m_iInvisible = 1;
		Experience( pCaster, pPlayer, FRIEND );
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

void Invisibility::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iInvisible)++;
}

int Invisibility::Do(unsigned long int iTime) {
	// cast by scroll
	if (m_iCaster == -1) return Spell::Do( iTime );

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


IMPLEMENT_SERIAL( Levitate, AirSpell, 1 );
void Levitate::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

Levitate::Levitate() : AirSpell("Levitate") {
    m_iManaNeeded = 15;
	m_iSkillNeeded = 15;
	m_iDuration = 1;
	image = &m_DDImage;
	CreateBitmap();
	m_iDelT = 2000;
};

Image Levitate::m_DDImage;
int Levitate::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( 1 );
		m_DDImage.SetSize( 36, 32 );
		m_DDImage.SetHotPoint( 0, 0 );
		m_DDImage.SetShading( 0, 1 );
		m_DDImage.SetImageID( IDB_SPELL_LEVITATE, 0, 1, 0 ); 
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

Levitate::~Levitate() {
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			// turn off shock
			pPlayer->m_pMagicProp->m_iLevitate = 0;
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

int Levitate::Cast( Player *pCaster, Object *pObj ) {

	if (pObj->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObj;
		if (pPlayer->m_pMagicProp->m_iLevitate) {
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			if (pMainFrame == NULL) return 2;

			// kill any current spells
			pPlayer->KillSpellCastOn( Spell::LEV );
		}
		pPlayer->m_pMagicProp->m_iLevitate = 100;
		Experience( pCaster, pPlayer, FRIEND );
	}
    // add to list
    return Spell::Cast( pCaster, pObj );
}

int Levitate::Do(unsigned long int iTime) {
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

void Levitate::ModifyPlayer( Player *pPlayer ) {
	(pPlayer->m_pMagicProp->m_iLevitate)+=100;
}


IMPLEMENT_SERIAL( ForceBarrier, AirSpell, 1 );
void ForceBarrier::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

ForceBarrier::ForceBarrier() : AirSpell("ForceBarrier") {
    m_iManaNeeded = 5;
};

ForceBarrier::~ForceBarrier() {}

int ForceBarrier::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( WeatherChange, AirSpell, 1 );
void WeatherChange::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

WeatherChange::WeatherChange() : AirSpell("WeatherChange") {
    m_iManaNeeded = 5;
};

WeatherChange::~WeatherChange() {}

int WeatherChange::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( Teleport, AirSpell, 1 );
void Teleport::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

Teleport::Teleport() : AirSpell("Teleport") {
    m_iManaNeeded = 5;
};

Teleport::~Teleport() {}

int Teleport::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}


IMPLEMENT_SERIAL( ForceBlast, AirSpell, 1 );

void ForceBlast::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(AirSpell));
	AirSpell::Serialize( ar );
}

ForceBlast::ForceBlast() : AirSpell("ForceBlast") {
    m_iManaNeeded = 5;
};

ForceBlast::~ForceBlast() {}

int ForceBlast::Cast( Player *pCaster, Object *pObj ) {
    // add to list
    return Spell::Cast( pCaster, pObj );
}

