// SpellsRemaster.cpp : the spells the original game declared but never wrote (their Cast only
// put them in the list), written for the remaster.
//
// Nothing new is saved: these classes add no serialized member, so saves stay compatible both
// ways. Time-limited effects follow the game's pattern: Cast puts the spell in
// CMainFrame::m_SpellsInUse with its recipients, Player::FightingInfo asks each spell to
// ModifyPlayer, Spell::Do ends it after m_iDuration, and the destructor takes the effect away.
// Some spells got a new name, because the original one needed something the game does not
// have (thirst, weather, drowning): WaterWalk is Regeneration, Translation is Clarity,
// WaterBreathing is Protect from Cold, WeatherChange is Storm, Teleport is Recall.

#include "stdafx.h"
#include "Homeland.h"
#include "defs.h"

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
#include "Objects.h"
#include "LightSource.h"
#include "MagicProperties.h"
#include "Explosion.h"
#include "Map.h"
#include "Translate.h"

namespace {

void InitIcon( Image &img, UINT iID )
{
	img++;
	if (img.m_iNumInUse == 1) {
		img.SetCells( 1, 1 );
		img.SetSurfaceCnt( 1 );
		img.SetSize( 36, 33 );
		img.SetHotPoint( 0, 0 );
		img.SetShading( 0, 1 );
		img.SetImageID( iID, 0, 1, 0 );
		img.DirectDrawInit();
	}
}

// takes a dying spell out of the list and its effect off its recipients
void EndEffect( Spell *pSpell )
{
	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame == NULL) return;
	CObList &Spells = pMainFrame->m_SpellsInUse;
	POSITION POS = Spells.Find( pSpell );
	if (POS != NULL) Spells.RemoveAt( POS );
	for (int i = 0; i < pSpell->m_RecipientNums.GetSize(); i++) {
		Player *pPlayer = FindPlayer( pSpell->m_RecipientNums[i] );
		if (pPlayer != NULL) pPlayer->FightingInfo();
	}
}

// ends the spells on pPlayer that bWhich picks (Player::KillSpellCastOn, by class)
int EndSpellsOn( Player *pPlayer, BOOL (*bWhich)( Spell * ) )
{
	CObList &Spells = GetMainFrame()->m_SpellsInUse;
	CObList Ended;
	for (POSITION POS = Spells.GetHeadPosition(); POS != NULL; ) {
		Spell *pSpell = (Spell *) Spells.GetNext( POS );
		if (!bWhich( pSpell )) continue;
		for (int i = 0; i < pSpell->m_RecipientNums.GetSize(); i++)
			if (FindPlayer( pSpell->m_RecipientNums[i] ) == pPlayer) {
				pSpell->m_RecipientNums.RemoveAt( i );
				if (pSpell->m_RecipientNums.GetSize() == 0) Ended.AddTail( pSpell );
				break;
			}
	}
	int iFound = (int) Ended.GetCount();
	while (!Ended.IsEmpty()) {
		Spell *pSpell = (Spell *) Ended.RemoveHead();
		POSITION POS = Spells.Find( pSpell );
		if (POS != NULL) Spells.RemoveAt( POS );
		delete pSpell;
	}
	pPlayer->FightingInfo();
	return iFound;
}

BOOL IsMindSpell( Spell *p )
{
	return p->IsKindOf( RUNTIME_CLASS( Confusion ) ) || p->IsKindOf( RUNTIME_CLASS( CharmMonster ) )
		|| p->IsKindOf( RUNTIME_CLASS( Hesitation ) ) || p->IsKindOf( RUNTIME_CLASS( Dazzle ) )
		|| p->IsKindOf( RUNTIME_CLASS( MajorDazzle ) );
}

BOOL IsMindOrWeakSpell( Spell *p )
{
	return IsMindSpell( p ) || p->IsKindOf( RUNTIME_CLASS( Weaken ) );
}

BOOL IsStoneSpell( Spell *p )
{
	return p->IsKindOf( RUNTIME_CLASS( Petrify ) ) || p->IsKindOf( RUNTIME_CLASS( FreezeMonster ) )
		|| p->IsKindOf( RUNTIME_CLASS( MajorFreeze ) );
}

BOOL IsFireSpell( Spell *p )
{
	return p->IsKindOf( RUNTIME_CLASS( FlameWeapon ) ) || p->IsKindOf( RUNTIME_CLASS( FireAura ) )
		|| p->IsKindOf( RUNTIME_CLASS( ProtectFromFire ) );
}

BOOL IsInvisSpell( Spell *p )
{
	return p->IsKindOf( RUNTIME_CLASS( Invisibility ) );
}

BOOL IsAnySpell( Spell * ) { return TRUE; }

// whether p fights the side of pCaster (Spell::CanUseOn's rule for the party)
bool InParty( Player *p )
{
	Player *pHero = GetMainFrame()->traveller;
	return p != NULL && pHero != NULL && p->Parent != NULL && p->Parent == pHero->Parent;
}

// the party's foes are the hostile others; anyone else's foes are the party
bool IsFoe( Player *pCaster, Player *p )
{
	if (p == NULL || p == pCaster || p->living <= 0) return false;
	if (!InParty( pCaster )) return InParty( p );
	return !InParty( p ) && (p->hostile || (p->Parent != NULL && p->Parent->hostile));
}

int CellDistance( Player *a, Player *b )
{
	MapMaster *pMapMaster = GetMapMaster();
	CPoint ca = pMapMaster->SetCell( a->pos ), cb = pMapMaster->SetCell( b->pos );
	return max( abs( ca.x - cb.x ), abs( ca.y - cb.y ) );
}

// the foes the caster can see, at most iCells cells away (any distance when iCells < 0)
void FoesAround( Spell *pSpell, Player *pCaster, int iCells, CObList &Foes )
{
	if (pCaster == NULL || pCaster->m_pHolder == NULL) return;
	CMainFrame *pMainFrame = GetMainFrame();
	CObList Visible;
	pSpell->Search( Visible, pCaster, *(pMainFrame->AllGroups), pMainFrame->map_master );
	for (POSITION POS = Visible.GetHeadPosition(); POS != NULL; ) {
		Player *p = (Player *) Visible.GetNext( POS );
		if (IsFoe( pCaster, p ) && (iCells < 0 || CellDistance( pCaster, p ) <= iCells)) Foes.AddTail( p );
	}
}

// the caster's group, the living ones
void PartyOf( Player *pCaster, CObList &Party )
{
	if (pCaster == NULL || pCaster->Parent == NULL) return;
	Group *pGroup = pCaster->Parent;
	for (POSITION POS = pGroup->GetHeadPosition(); POS != NULL; ) {
		Member *pMem = (Member *) pGroup->GetNext( POS );
		if (pMem->Type() == PLAYER && ((Player *) pMem)->living > 0) Party.AddTail( pMem );
	}
}

// a burst drawn where a spell strikes
void Burst( CPoint3D pt )
{
	MapMaster *pMapMaster = GetMapMaster();
	CObList Ignore;
	Explosion *pExplosion = new Explosion( 1 );
	pExplosion->SetBlast( 0 );
	ObjectHolder *pOH = new ObjectHolder( pt, pExplosion );
	if (!pMapMaster->Insert( pt, pOH, Ignore )) {
		delete pExplosion;
		delete pOH;
	}
}

// damage that grows with the caster's magic level, like Fireball's
int LevelDamage( Player *pCaster, double dMin, double dMax )
{
	// the magic level, at least 1 (it is 0 until the first magic experience, as no damage at all)
	double dMult = pCaster != NULL ? max( pCaster->m_dLevelM, 1.0 ) : 1.0;
	int iMin = (int) (dMin * dMult), iRange = (int) ((dMax - dMin) * dMult) + 1;
	return iMin + ::rand() % max( iRange, 1 );
}

// a missile like Fireball's (iImage: 1 fire, 2 lightning, 3 cold)
void Shoot( Player *pCaster, Player *pTarget, int iImage, int iHitType, double dMin, double dMax,
	UINT iSkill, int iLight )
{
	if (pCaster == NULL || pTarget == NULL || pTarget->m_pHolder == NULL) return;
	LightSource *pLight = new LightSource();
	pLight->m_iIntensity = iLight;
	Missile *pMissile = new MagicMissile( iImage, pCaster, NULL, iSkill, iHitType, pLight );
	double dMult = max( pCaster->m_dLevelM, 1.0 );
	pMissile->m_iDamBase = (int) (dMin * dMult);
	pMissile->m_iDamRange = (int) ((dMax - dMin) * dMult);
	ObjectHolder *pOH = new ObjectHolder( pCaster->pos, pMissile );
	CMainFrame *pMainFrame = GetMainFrame();
	CObList Ignore;
	FiredMissile *pFired = new FiredMissile( pMissile, pCaster->m_iPlayerNum, pTarget->m_iPlayerNum,
		pCaster->pos, pTarget->m_pHolder->pos, pMainFrame->m_time, 10, pOH );
	pMainFrame->DoObjects.AddHead( pFired );
	pMainFrame->map_master->Insert( pOH->pos, pOH, Ignore );
}

}  // namespace

// MindSense and Aurasight both show what hides; the flag stays on while either lasts
void RecountMindSense( Spell *pEnding )
{
	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame == NULL) return;
	int iOn = 0;
	for (POSITION POS = pMainFrame->m_SpellsInUse.GetHeadPosition(); POS != NULL; ) {
		Spell *p = (Spell *) pMainFrame->m_SpellsInUse.GetNext( POS );
		if (p != pEnding && (p->IsKindOf( RUNTIME_CLASS( MindSense ) ) || p->IsKindOf( RUNTIME_CLASS( Aurasight ) )))
			iOn = 1;
	}
	pMainFrame->m_iMindSense = iOn;
}

// Spells of the mind fail against a MindShield as often as its strength (CastSpell)
int MindShieldStops( Spell *pSpell, Player *pTarget )
{
	if (pTarget == NULL || pTarget->m_pMagicProp->m_iMindShield <= 0 || !IsMindSpell( pSpell )) return 0;
	return ::rand() % 100 < min( pTarget->m_pMagicProp->m_iMindShield, 90 );
}

// **********************************************************
// Fire
// **********************************************************

// Dazzle: a flash of light that confuses one foe for a while
Dazzle::Dazzle() : FireSpell("Dazzle") {
	m_iManaNeeded = 5;
	m_iSkillNeeded = 10;
	m_iDuration = 10000;
	m_iTimeWhenCast = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image Dazzle::m_DDImage;
int Dazzle::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_DAZZLE ); return 1; }
Dazzle::~Dazzle() { EndEffect( this ); }
void Dazzle::ModifyPlayer( Player *pPlayer ) { pPlayer->m_pMagicProp->m_iConfused++; }
int Dazzle::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	Experience( pCaster, (Player *) pObj, ENEMY );
	return Spell::Cast( pCaster, pObj );
}

// Major Dazzle: confuses every foe in sight
MajorDazzle::MajorDazzle() : FireSpell("Major Dazzle") {
	m_iManaNeeded = 20;
	m_iSkillNeeded = 35;
	m_iDuration = 12000;
	m_iTimeWhenCast = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image MajorDazzle::m_DDImage;
int MajorDazzle::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_MAJORDAZZLE ); return 1; }
MajorDazzle::~MajorDazzle() { EndEffect( this ); }
void MajorDazzle::ModifyPlayer( Player *pPlayer ) { pPlayer->m_pMagicProp->m_iConfused++; }
int MajorDazzle::Cast( Player *pCaster, Object *pObj ) {
	CObList Foes;
	FoesAround( this, pCaster, -1, Foes );
	if (Foes.IsEmpty()) return 2;
	for (POSITION POS = Foes.GetHeadPosition(); POS != NULL; ) {
		Player *p = (Player *) Foes.GetNext( POS );
		if (::rand() % 100 < p->m_pMagicProp->m_iMagicProt || MindShieldStops( this, p )) continue;
		Experience( pCaster, p, ENEMY );
		Spell::Cast( pCaster, p );
	}
	return m_RecipientNums.GetSize() > 0 ? 1 : 2;
}

// Flame Weapon: the target's blows burn, half again their damage as fire
FlameWeapon::FlameWeapon() : FireSpell("Flame Weapon") {
	m_iManaNeeded = 10;
	m_iSkillNeeded = 15;
	m_iDuration = 40000;
	m_iTimeWhenCast = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image FlameWeapon::m_DDImage;
int FlameWeapon::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_FLAMEWEAPON ); return 1; }
FlameWeapon::~FlameWeapon() { EndEffect( this ); }
void FlameWeapon::ModifyPlayer( Player *pPlayer ) { pPlayer->m_pMagicProp->m_iFireDamage += 50; }
int FlameWeapon::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	EndSpellsOn( (Player *) pObj, [](Spell *p) -> BOOL { return p->IsKindOf( RUNTIME_CLASS( FlameWeapon ) ); } );
	Experience( pCaster, (Player *) pObj, FRIEND );
	return Spell::Cast( pCaster, pObj );
}

// Aurasight: like MindSense, sees invisible and hidden creatures, for longer
Aurasight::Aurasight() : FireSpell("Aurasight") {
	m_iManaNeeded = 10;
	m_iSkillNeeded = 15;
	m_iDuration = 40000;
	m_iTimeWhenCast = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image Aurasight::m_DDImage;
int Aurasight::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_AURASIGHT ); return 1; }
Aurasight::~Aurasight() {
	EndEffect( this );
	RecountMindSense( this );
}
int Aurasight::Cast( Player *pCaster, Object *pObj ) {
	GetMainFrame()->m_iMindSense = 1;
	Experience( pCaster, NULL, ANYONE );
	return Spell::Cast( pCaster, NULL );
}

// Incinerate: a great fireball at one foe
Incinerate::Incinerate() : FireSpell("Incinerate") {
	m_iManaNeeded = 20;
	m_iSkillNeeded = 30;
	image = &m_DDImage;
	CreateBitmap();
}
Image Incinerate::m_DDImage;
int Incinerate::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_INCINERATE ); return 1; }
Incinerate::~Incinerate() {}
int Incinerate::DamageIfHit( Player *pCaster, Player *pDef ) {
	return (int) (20.0 * (pCaster != NULL ? max( pCaster->m_dLevelM, 1.0 ) : 1.0));
}
int Incinerate::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER || pCaster == NULL) return 0;
	Shoot( pCaster, (Player *) pObj, 1, Player::FIRE_HIT, 6.0, 20.0, m_iSkillCaster, 90 );
	Experience( pCaster, (Player *) pObj, ENEMY );
	return 2;
}

// Fire Aura: flames around the target burn the foes next to it, and keep fire off it
FireAura::FireAura() : FireSpell("Fire Aura") {
	m_iManaNeeded = 25;
	m_iSkillNeeded = 35;
	m_iDuration = 20000;
	m_iTimeWhenCast = 0;
	m_iNextTick = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image FireAura::m_DDImage;
int FireAura::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_FIREAURA ); return 1; }
FireAura::~FireAura() { EndEffect( this ); }
void FireAura::ModifyPlayer( Player *pPlayer ) { pPlayer->m_pMagicProp->m_iFireProt += 50; }
int FireAura::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	EndSpellsOn( (Player *) pObj, [](Spell *p) -> BOOL { return p->IsKindOf( RUNTIME_CLASS( FireAura ) ); } );
	Experience( pCaster, (Player *) pObj, FRIEND );
	m_iNextTick = GetMainFrame()->m_time + 1000;
	return Spell::Cast( pCaster, pObj );
}
int FireAura::Do( unsigned long int iTime ) {
	if (Spell::Do( iTime ) == -1) return -1;
	if (m_iNextTick == 0) m_iNextTick = iTime;  // loaded from a save
	if (iTime < m_iNextTick) return 1;
	m_iNextTick = iTime + 1000;
	Player *pCaster = FindPlayer( m_iCaster );
	for (int i = 0; i < m_RecipientNums.GetSize(); i++) {
		Player *pBearer = FindPlayer( m_RecipientNums[i] );
		if (pBearer == NULL || pBearer->living <= 0) continue;
		CObList Foes;
		FoesAround( this, pBearer, 1, Foes );
		for (POSITION POS = Foes.GetHeadPosition(); POS != NULL; ) {
			Player *p = (Player *) Foes.GetNext( POS );
			p->Hit( LevelDamage( pCaster, 2.0, 5.0 ), Player::FIRE_HIT );
		}
	}
	return 1;
}

// Immolation: fire falls on every foe in sight
Immolation::Immolation() : FireSpell("Immolation") {
	m_iManaNeeded = 40;
	m_iSkillNeeded = 50;
	image = &m_DDImage;
	CreateBitmap();
}
Image Immolation::m_DDImage;
int Immolation::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_IMMOLATION ); return 1; }
Immolation::~Immolation() {}
int Immolation::Cast( Player *pCaster, Object *pObj ) {
	CObList Foes;
	FoesAround( this, pCaster, -1, Foes );
	for (POSITION POS = Foes.GetHeadPosition(); POS != NULL; ) {
		Player *p = (Player *) Foes.GetNext( POS );
		Burst( p->pos );
		Experience( pCaster, p, ENEMY );
		p->Hit( LevelDamage( pCaster, 6.0, 18.0 ), Player::FIRE_HIT );
	}
	return 2;
}

// **********************************************************
// Water
// **********************************************************

// Alertness: wakes the target up
Alertness::Alertness() : WaterSpell("Alertness") {
	m_iManaNeeded = 5;
	m_iSkillNeeded = 5;
	image = &m_DDImage;
	CreateBitmap();
}
Image Alertness::m_DDImage;
int Alertness::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_ALERTNESS ); return 1; }
Alertness::~Alertness() {}
int Alertness::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	Player *pPlayer = (Player *) pObj;
	pPlayer->m_dAlertness = min( 99.0, pPlayer->m_dAlertness + 40.0 );
	Experience( pCaster, pPlayer, FRIEND );
	return 2;
}

// Dispel Thirst: water for the whole party, rest for the weary
DispelThirst::DispelThirst() : WaterSpell("Dispel Thirst") {
	m_iManaNeeded = 15;
	m_iSkillNeeded = 15;
	image = &m_DDImage;
	CreateBitmap();
}
Image DispelThirst::m_DDImage;
int DispelThirst::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_DISPELTHIRST ); return 1; }
DispelThirst::~DispelThirst() {}
int DispelThirst::Cast( Player *pCaster, Object *pObj ) {
	CObList Party;
	PartyOf( pCaster, Party );
	for (POSITION POS = Party.GetHeadPosition(); POS != NULL; ) {
		Player *p = (Player *) Party.GetNext( POS );
		p->m_dAlertness = min( 99.0, p->m_dAlertness + 25.0 );
	}
	Experience( pCaster, NULL, ANYONE );
	return 2;
}

// Regeneration (WaterWalk in the code): wounds close by themselves, seven times as fast
WaterWalk::WaterWalk() : WaterSpell("Regeneration") {
	m_iManaNeeded = 20;
	m_iSkillNeeded = 25;
	m_iDuration = 60000;
	m_iTimeWhenCast = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image WaterWalk::m_DDImage;
int WaterWalk::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_REGENERATION ); return 1; }
WaterWalk::~WaterWalk() { EndEffect( this ); }
void WaterWalk::ModifyPlayer( Player *pPlayer ) { pPlayer->m_pMagicProp->m_iRegeneration += 60; }
int WaterWalk::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	EndSpellsOn( (Player *) pObj, [](Spell *p) -> BOOL { return p->IsKindOf( RUNTIME_CLASS( WaterWalk ) ); } );
	Experience( pCaster, (Player *) pObj, FRIEND );
	return Spell::Cast( pCaster, pObj );
}

// Clarity (Translation in the code): frees the target's mind from confusion, charm,
// hesitation and weakness
Translation::Translation() : WaterSpell("Clarity") {
	m_iManaNeeded = 10;
	m_iSkillNeeded = 15;
	image = &m_DDImage;
	CreateBitmap();
}
Image Translation::m_DDImage;
int Translation::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_CLARITY ); return 1; }
Translation::~Translation() {}
int Translation::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	EndSpellsOn( (Player *) pObj, IsMindOrWeakSpell );
	Experience( pCaster, (Player *) pObj, FRIEND );
	return 2;
}

// MindShield: spells of the mind (Confusion, CharmMonster, Hesitation, the Dazzles,
// Mindshatter) fail three times in four
MindShield::MindShield() : WaterSpell("Mind Shield") {
	m_iManaNeeded = 15;
	m_iSkillNeeded = 20;
	m_iDuration = 60000;
	m_iTimeWhenCast = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image MindShield::m_DDImage;
int MindShield::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_MINDSHIELD ); return 1; }
MindShield::~MindShield() { EndEffect( this ); }
void MindShield::ModifyPlayer( Player *pPlayer ) { pPlayer->m_pMagicProp->m_iMindShield += 75; }
int MindShield::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	EndSpellsOn( (Player *) pObj, [](Spell *p) -> BOOL { return p->IsKindOf( RUNTIME_CLASS( MindShield ) ); } );
	Experience( pCaster, (Player *) pObj, FRIEND );
	return Spell::Cast( pCaster, pObj );
}

// Protect from Cold (WaterBreathing in the code): the counterpart of Protect from Fire
WaterBreathing::WaterBreathing() : WaterSpell("Protect from Cold") {
	m_iManaNeeded = 10;
	m_iSkillNeeded = 10;
	m_iDuration = 60000;
	m_iTimeWhenCast = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image WaterBreathing::m_DDImage;
int WaterBreathing::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_PFC ); return 1; }
WaterBreathing::~WaterBreathing() { EndEffect( this ); }
void WaterBreathing::ModifyPlayer( Player *pPlayer ) { pPlayer->m_pMagicProp->m_iColdProt += 100; }
int WaterBreathing::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	EndSpellsOn( (Player *) pObj, [](Spell *p) -> BOOL { return p->IsKindOf( RUNTIME_CLASS( WaterBreathing ) ); } );
	Experience( pCaster, (Player *) pObj, FRIEND );
	return Spell::Cast( pCaster, pObj );
}

// Quench Fire: puts out the fire spells on the target; a creature of fire takes the water
// badly
QuenchFire::QuenchFire() : WaterSpell("Quench Fire") {
	m_iManaNeeded = 15;
	m_iSkillNeeded = 20;
	image = &m_DDImage;
	CreateBitmap();
}
Image QuenchFire::m_DDImage;
int QuenchFire::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_QUENCHFIRE ); return 1; }
QuenchFire::~QuenchFire() {}
int QuenchFire::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	Player *pTarget = (Player *) pObj;
	EndSpellsOn( pTarget, IsFireSpell );
	if (IsFoe( pCaster, pTarget )) {
		int iDamage = LevelDamage( pCaster, 2.0, 6.0 );
		if (pTarget->m_pMagicProp->m_iFireProt >= 50 || pTarget->m_pMagicProp->m_iFireDamage > 0) iDamage *= 3;
		Burst( pTarget->pos );
		Experience( pCaster, pTarget, ENEMY );
		pTarget->Hit( iDamage, Player::WATER_HIT );
	} else Experience( pCaster, pTarget, FRIEND );
	return 2;
}

// **********************************************************
// Air
// **********************************************************

// Shelter: the wind turns blows aside, for the whole party
Shelter::Shelter() : AirSpell("Shelter") {
	m_iManaNeeded = 15;
	m_iSkillNeeded = 15;
	m_iDuration = 40000;
	m_iTimeWhenCast = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image Shelter::m_DDImage;
int Shelter::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_SHELTER ); return 1; }
Shelter::~Shelter() { EndEffect( this ); }
void Shelter::ModifyPlayer( Player *pPlayer ) { pPlayer->m_pMagicProp->m_iDamageAbs += 10; }
int Shelter::Cast( Player *pCaster, Object *pObj ) {
	CObList Party;
	PartyOf( pCaster, Party );
	for (POSITION POS = Party.GetHeadPosition(); POS != NULL; ) {
		Player *p = (Player *) Party.GetNext( POS );
		EndSpellsOn( p, [](Spell *s) -> BOOL { return s->IsKindOf( RUNTIME_CLASS( Shelter ) ); } );
		Spell::Cast( pCaster, p );
	}
	Experience( pCaster, NULL, ANYONE );
	return m_RecipientNums.GetSize() > 0 ? 1 : 2;
}

// Dispel: ends every spell on the target, good or bad
Dispel::Dispel() : AirSpell("Dispel") {
	m_iManaNeeded = 15;
	m_iSkillNeeded = 25;
	image = &m_DDImage;
	CreateBitmap();
}
Image Dispel::m_DDImage;
int Dispel::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_DISPEL ); return 1; }
Dispel::~Dispel() {}
int Dispel::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	Player *pTarget = (Player *) pObj;
	EndSpellsOn( pTarget, IsAnySpell );
	RecountMindSense( NULL );
	Experience( pCaster, pTarget, IsFoe( pCaster, pTarget ) ? ENEMY : FRIEND );
	return 2;
}

// Force Barrier: half the spells cast at the target by its foes fail (CastSpell)
ForceBarrier::ForceBarrier() : AirSpell("Force Barrier") {
	m_iManaNeeded = 20;
	m_iSkillNeeded = 30;
	m_iDuration = 60000;
	m_iTimeWhenCast = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image ForceBarrier::m_DDImage;
int ForceBarrier::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_FORCEBARRIER ); return 1; }
ForceBarrier::~ForceBarrier() { EndEffect( this ); }
void ForceBarrier::ModifyPlayer( Player *pPlayer ) { pPlayer->m_pMagicProp->m_iMagicProt += 50; }
int ForceBarrier::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	EndSpellsOn( (Player *) pObj, [](Spell *p) -> BOOL { return p->IsKindOf( RUNTIME_CLASS( ForceBarrier ) ); } );
	Experience( pCaster, (Player *) pObj, FRIEND );
	return Spell::Cast( pCaster, pObj );
}

// Storm (WeatherChange in the code): for a while, lightning strikes a foe in sight every
// second and a half
WeatherChange::WeatherChange() : AirSpell("Storm") {
	m_iManaNeeded = 35;
	m_iSkillNeeded = 45;
	m_iDuration = 15000;
	m_iTimeWhenCast = 0;
	m_iNextTick = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image WeatherChange::m_DDImage;
int WeatherChange::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_STORM ); return 1; }
WeatherChange::~WeatherChange() { EndEffect( this ); }
int WeatherChange::Cast( Player *pCaster, Object *pObj ) {
	if (pCaster == NULL) return 2;
	Experience( pCaster, NULL, ANYONE );
	m_iNextTick = GetMainFrame()->m_time;
	return Spell::Cast( pCaster, NULL );
}
int WeatherChange::Do( unsigned long int iTime ) {
	if (Spell::Do( iTime ) == -1) return -1;
	if (iTime < m_iNextTick) return 1;
	m_iNextTick = iTime + 1500;
	Player *pCaster = FindPlayer( m_iCaster );
	if (pCaster == NULL || pCaster->living <= 0) return -1;
	CObList Foes;
	FoesAround( this, pCaster, -1, Foes );
	if (Foes.IsEmpty()) return 1;
	POSITION POS = Foes.FindIndex( ::rand() % Foes.GetCount() );
	Player *p = (Player *) Foes.GetAt( POS );
	Shoot( pCaster, p, 2, Player::AIR_HIT, 3.0, 10.0, m_iSkillCaster, 30 );
	Experience( pCaster, p, ENEMY );
	return 1;
}

// Recall (Teleport in the code): back to where the party came into this region
// (CMainFrame::ChangeWorld keeps the place, Update makes the journey)
Teleport::Teleport() : AirSpell("Recall") {
	m_iManaNeeded = 30;
	m_iSkillNeeded = 40;
	image = &m_DDImage;
	CreateBitmap();
}
Image Teleport::m_DDImage;
int Teleport::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_RECALL ); return 1; }
Teleport::~Teleport() {}
int Teleport::Cast( Player *pCaster, Object *pObj ) {
	CMainFrame *pMainFrame = GetMainFrame();
	if (pCaster == NULL || !InParty( pCaster ) || !pMainFrame->RequestRecall()) return 2;
	Experience( pCaster, NULL, ANYONE );
	return 2;
}

// Force Blast: a blow of air at every foe around the caster
ForceBlast::ForceBlast() : AirSpell("Force Blast") {
	m_iManaNeeded = 25;
	m_iSkillNeeded = 35;
	image = &m_DDImage;
	CreateBitmap();
}
Image ForceBlast::m_DDImage;
int ForceBlast::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_FORCEBLAST ); return 1; }
ForceBlast::~ForceBlast() {}
int ForceBlast::Cast( Player *pCaster, Object *pObj ) {
	CObList Foes;
	FoesAround( this, pCaster, 2, Foes );
	for (POSITION POS = Foes.GetHeadPosition(); POS != NULL; ) {
		Player *p = (Player *) Foes.GetNext( POS );
		Burst( p->pos );
		Experience( pCaster, p, ENEMY );
		p->Hit( LevelDamage( pCaster, 5.0, 14.0 ), Player::NON_MAGIC );
	}
	return 2;
}

// **********************************************************
// Earth
// **********************************************************

// Materialize: the invisible foes in sight (ghosts too) take on a body for a while
Materialize::Materialize() : EarthSpell("Materialize") {
	m_iManaNeeded = 15;
	m_iSkillNeeded = 20;
	m_iDuration = 30000;
	m_iTimeWhenCast = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image Materialize::m_DDImage;
int Materialize::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_MATERIALIZE ); return 1; }
Materialize::~Materialize() { EndEffect( this ); }
void Materialize::ModifyPlayer( Player *pPlayer ) {
	pPlayer->m_pMagicProp->m_iInvisible = 0;
	pPlayer->m_pMagicProp->m_iEthereal = 0;
}
int Materialize::Cast( Player *pCaster, Object *pObj ) {
	CObList Foes;
	FoesAround( this, pCaster, -1, Foes );
	for (POSITION POS = Foes.GetHeadPosition(); POS != NULL; ) {
		Player *p = (Player *) Foes.GetNext( POS );
		if (p->m_pMagicProp->m_iInvisible <= 0 && p->m_pMagicProp->m_iEthereal <= 0) continue;
		EndSpellsOn( p, IsInvisSpell );
		Experience( pCaster, p, ENEMY );
		Spell::Cast( pCaster, p );
	}
	return m_RecipientNums.GetSize() > 0 ? 1 : 2;
}

// Etherealize: the target fades, and blows pass through it more often than not
// (Weapon::ChanceToHit)
Etherealize::Etherealize() : EarthSpell("Etherealize") {
	m_iManaNeeded = 20;
	m_iSkillNeeded = 30;
	m_iDuration = 15000;
	m_iTimeWhenCast = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image Etherealize::m_DDImage;
int Etherealize::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_ETHEREALIZE ); return 1; }
Etherealize::~Etherealize() { EndEffect( this ); }
void Etherealize::ModifyPlayer( Player *pPlayer ) { pPlayer->m_pMagicProp->m_iEthereal++; }
int Etherealize::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	EndSpellsOn( (Player *) pObj, [](Spell *p) -> BOOL { return p->IsKindOf( RUNTIME_CLASS( Etherealize ) ); } );
	Experience( pCaster, (Player *) pObj, FRIEND );
	return Spell::Cast( pCaster, pObj );
}

// Revive: if the target dies while the spell lasts, it gets up again with half its life
// (Player::Hit asks SaveFromDeath)
Revive::Revive() : EarthSpell("Revive") {
	m_iManaNeeded = 40;
	m_iSkillNeeded = 50;
	m_iDuration = 120000;
	m_iTimeWhenCast = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image Revive::m_DDImage;
int Revive::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_REVIVE ); return 1; }
Revive::~Revive() { EndEffect( this ); }
int Revive::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	EndSpellsOn( (Player *) pObj, [](Spell *p) -> BOOL { return p->IsKindOf( RUNTIME_CLASS( Revive ) ); } );
	Experience( pCaster, (Player *) pObj, FRIEND );
	return Spell::Cast( pCaster, pObj );
}
int Revive::SaveFromDeath( Player *pPlayer ) {
	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame == NULL) return 0;
	for (POSITION POS = pMainFrame->m_SpellsInUse.GetHeadPosition(); POS != NULL; ) {
		Spell *pSpell = (Spell *) pMainFrame->m_SpellsInUse.GetNext( POS );
		if (!pSpell->IsKindOf( RUNTIME_CLASS( Revive ) )) continue;
		for (int i = 0; i < pSpell->m_RecipientNums.GetSize(); i++)
			if (FindPlayer( pSpell->m_RecipientNums[i] ) == pPlayer) {
				// used up: Do ends it at the next update (deleting it here could pull it out
				// of a list someone is walking)
				pSpell->m_RecipientNums.RemoveAt( i );
				pSpell->m_iDuration = 0;
				pPlayer->m_iHPRem = max( 1, pPlayer->m_iHPTot / 2 );
				Burst( pPlayer->pos );
				CString sz;
				sz.Format( "%s is revived!", (LPCSTR) pPlayer->GetSpecialName() );  // Tr() translates it when drawn
				DisplayInfoText( sz );
				return 1;
			}
	}
	return 0;
}

// Depetrification: frees the target from stone and ice
Depetrification::Depetrification() : EarthSpell("Depetrification") {
	m_iManaNeeded = 10;
	m_iSkillNeeded = 15;
	image = &m_DDImage;
	CreateBitmap();
}
Image Depetrification::m_DDImage;
int Depetrification::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_DEPETRIFY ); return 1; }
Depetrification::~Depetrification() {}
int Depetrification::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL || pObj->Type() != PLAYER) return 2;
	EndSpellsOn( (Player *) pObj, IsStoneSpell );
	Experience( pCaster, (Player *) pObj, FRIEND );
	return 2;
}

// Earthquake: the ground shakes under every foe in sight that is not flying
Earthquake::Earthquake() : EarthSpell("Earthquake") {
	m_iManaNeeded = 40;
	m_iSkillNeeded = 50;
	image = &m_DDImage;
	CreateBitmap();
}
Image Earthquake::m_DDImage;
int Earthquake::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_EARTHQUAKE ); return 1; }
Earthquake::~Earthquake() {}
int Earthquake::Cast( Player *pCaster, Object *pObj ) {
	CObList Foes;
	FoesAround( this, pCaster, -1, Foes );
	for (POSITION POS = Foes.GetHeadPosition(); POS != NULL; ) {
		Player *p = (Player *) Foes.GetNext( POS );
		if (p->m_pMagicProp->m_iLevitate > 0) continue;
		Burst( p->pos );
		Experience( pCaster, p, ENEMY );
		p->Hit( LevelDamage( pCaster, 8.0, 20.0 ), Player::NON_MAGIC );
	}
	return 2;
}

// **********************************************************
// Summoning. The summoned do not walk the map as creatures of their own: the combat AI
// pairs whole groups as foes, and a hostile group next to the party starts and ends the
// party's own fights. They strike from the spell instead, for its duration.
// **********************************************************

namespace {

// one strike on a random visible foe of the caster every iEvery ms; false: the caster is gone
bool SummonStrike( Spell *pSpell, unsigned long iTime, unsigned long &iNextTick, unsigned long iEvery,
	void (*pStrike)( Player *pCaster, Player *pFoe ) )
{
	if (iTime < iNextTick) return true;
	iNextTick = iTime + iEvery;
	Player *pCaster = FindPlayer( pSpell->m_iCaster );
	if (pCaster == NULL || pCaster->living <= 0) return false;
	CObList Foes;
	FoesAround( pSpell, pCaster, -1, Foes );
	if (Foes.IsEmpty()) return true;
	Player *pFoe = (Player *) Foes.GetAt( Foes.FindIndex( ::rand() % Foes.GetCount() ) );
	pStrike( pCaster, pFoe );
	pSpell->Experience( pCaster, pFoe, Spell::ENEMY );
	return true;
}

}  // namespace

// Invoke Daemon: a daemon of fire stands by the caster and hurls flame at the foes
InvokeDaemon::InvokeDaemon() : FireSpell("Invoke Daemon") {
	m_iManaNeeded = 50;
	m_iSkillNeeded = 60;
	m_iDuration = 25000;
	m_iTimeWhenCast = 0;
	m_iNextTick = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image InvokeDaemon::m_DDImage;
int InvokeDaemon::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_INVOKEDAEMON ); return 1; }
InvokeDaemon::~InvokeDaemon() {}
int InvokeDaemon::Cast( Player *pCaster, Object *pObj ) {
	if (pCaster == NULL) return 2;
	Experience( pCaster, NULL, ANYONE );
	Burst( pCaster->pos );
	m_iNextTick = GetMainFrame()->m_time + 800;
	return Spell::Cast( pCaster, NULL );
}
int InvokeDaemon::Do( unsigned long int iTime ) {
	if (Spell::Do( iTime ) == -1) return -1;
	return SummonStrike( this, iTime, m_iNextTick, 1600, []( Player *pCaster, Player *pFoe ) {
		Burst( pFoe->pos );
		pFoe->Hit( LevelDamage( pCaster, 6.0, 14.0 ), Player::FIRE_HIT );
	} ) ? 1 : -1;
}

// Summon Animals: the beasts of the land come to the caster's call and bite the foes
SummonAnimals::SummonAnimals() : AirSpell("Summon Animals") {
	m_iManaNeeded = 30;
	m_iSkillNeeded = 30;
	m_iDuration = 20000;
	m_iTimeWhenCast = 0;
	m_iNextTick = 0;
	image = &m_DDImage;
	CreateBitmap();
}
Image SummonAnimals::m_DDImage;
int SummonAnimals::CreateBitmap() { InitIcon( m_DDImage, IDB_SPELL_SUMMONANIMALS ); return 1; }
SummonAnimals::~SummonAnimals() {}
int SummonAnimals::Cast( Player *pCaster, Object *pObj ) {
	if (pCaster == NULL) return 2;
	Experience( pCaster, NULL, ANYONE );
	m_iNextTick = GetMainFrame()->m_time + 1000;
	return Spell::Cast( pCaster, NULL );
}
int SummonAnimals::Do( unsigned long int iTime ) {
	if (Spell::Do( iTime ) == -1) return -1;
	return SummonStrike( this, iTime, m_iNextTick, 1200, []( Player *pCaster, Player *pFoe ) {
		pFoe->Hit( LevelDamage( pCaster, 3.0, 8.0 ), Player::NON_MAGIC );
	} ) ? 1 : -1;
}

// **********************************************************
// Test aid: HOMELAND_CASTTEST="Name>who;Name>who;..." casts those spells one every two
// seconds once the game runs (who: hero, dog, npc = the nearest other person, foe = the
// nearest other person made hostile first, none) and logs each target's state after it to
// casttest.txt in the game folder. Not for play.
// **********************************************************

namespace {

Player *NearestOther( CMainFrame *pMainFrame )
{
	Player *pHero = pMainFrame->traveller, *pBest = NULL;
	int iBest = 1 << 30;
	for (int i = 0; i < pMainFrame->PlayerArray.GetSize(); i++) {
		Player *p = (Player *) pMainFrame->PlayerArray[i];
		if (p == NULL || p == pHero || p->living <= 0 || p->m_pHolder == NULL) continue;
		if (pHero->Parent != NULL && p->Parent == pHero->Parent) continue;
		int d = CellDistance( pHero, p );
		if (d < iBest) iBest = d, pBest = p;
	}
	return pBest;
}

void LogState( FILE *f, const char *szWhat, Player *p )
{
	if (p == NULL) { fprintf( f, "  %s: none\n", szWhat ); return; }
	MagicProperties *m = p->m_pMagicProp;
	fprintf( f, "  %s %s: hp %d/%d alert %.0f living %d | conf %d frozen %d stoned %d invis %d ether %d "
		"firedam %d fireprot %d coldprot %d mindshield %d magicprot %d regen %d damabs %d\n",
		szWhat, (LPCSTR) p->GetSpecialName(), p->m_iHPRem, p->m_iHPTot, p->m_dAlertness, p->living,
		m->m_iConfused, m->m_iFrozen, m->m_iStoned, m->m_iInvisible, m->m_iEthereal,
		m->m_iFireDamage, m->m_iFireProt, m->m_iColdProt, m->m_iMindShield, m->m_iMagicProt,
		m->m_iRegeneration, m->m_iDamageAbs );
}

}  // namespace

void SpellCastTest( CMainFrame *pMainFrame, unsigned long iTime )
{
	static CString s_szLeft;
	static int s_iState = 0;  // 0 not read, 1 running, 2 done
	static unsigned long s_iNext = 0;
	static int s_iLast = -1;  // the player to log next time, by number
	static int s_iHold = -1;  // "hold>foe": this one stays hostile, every frame
	if (s_iState == 2 || pMainFrame->traveller == NULL) return;
	if (s_iHold >= 0) {
		for (int i = 0; i < pMainFrame->PlayerArray.GetSize(); i++) {
			Player *p = (Player *) pMainFrame->PlayerArray[i];
			if (p != NULL && p->m_iPlayerNum == s_iHold) p->hostile = 1;
		}
	}
	if (s_iState == 0) {
		char sz[2048];
		if (!GetEnvironmentVariableA( "HOMELAND_CASTTEST", sz, sizeof(sz) )) { s_iState = 2; return; }
		s_szLeft = sz;
		s_iState = 1;
		s_iNext = iTime + 3000;
	}
	if (iTime < s_iNext) return;
	s_iNext = iTime + 2000;
	FILE *f = NULL;
	if (fopen_s( &f, pMainFrame->base_dir + "casttest.txt", "a" ) != 0 || f == NULL) { s_iState = 2; return; }
	Player *pHero = pMainFrame->traveller;
	if (s_iLast >= 0) {  // by its number: a change of map makes the players anew
		Player *pLast = NULL;
		for (int i = 0; i < pMainFrame->PlayerArray.GetSize(); i++) {
			Player *p = (Player *) pMainFrame->PlayerArray[i];
			if (p != NULL && p->m_iPlayerNum == s_iLast) pLast = p;
		}
		LogState( f, "after, target", pLast );
		s_iLast = -1;
	}
	if (s_szLeft.IsEmpty()) {
		LogState( f, "end, hero", pHero );
		LogState( f, "end, nearest", NearestOther( pMainFrame ) );
		fprintf( f, "mindsense %d\n", pMainFrame->m_iMindSense );
		for (POSITION POS = pMainFrame->m_SpellsInUse.GetHeadPosition(); POS != NULL; ) {
			Spell *pSpell = (Spell *) pMainFrame->m_SpellsInUse.GetNext( POS );
			fprintf( f, "in use: %s cast %lu for %d on", (LPCSTR) pSpell->GetSpecialName(), pSpell->m_iTimeWhenCast, pSpell->m_iDuration );
			for (int i = 0; i < pSpell->m_RecipientNums.GetSize(); i++) fprintf( f, " %lu", (unsigned long) pSpell->m_RecipientNums[i] );
			fprintf( f, "\n" );
		}
		fprintf( f, "time %lu\n", pMainFrame->m_time );
		fclose( f );
		s_iState = 2;
		return;
	}
	CString szOne = s_szLeft.SpanExcluding( ";" );
	s_szLeft = s_szLeft.Mid( min( s_szLeft.GetLength(), szOne.GetLength() + 1 ) );
	CString szName = szOne.SpanExcluding( ">" ), szWho = szOne.Mid( szName.GetLength() + 1 );
	Player *pTarget = NULL;
	if (szWho == "hero") pTarget = pHero;
	else if (szWho == "dog") {
		for (POSITION POS = pHero->Parent->GetHeadPosition(); POS != NULL; ) {
			Member *pMem = (Member *) pHero->Parent->GetNext( POS );
			if (pMem != pHero && pMem->Type() == PLAYER) pTarget = (Player *) pMem;
		}
	} else if (szWho == "npc" || szWho == "foe" || szWho == "area") {
		pTarget = NearestOther( pMainFrame );
		if (pTarget != NULL && szWho != "npc") pTarget->hostile = 1;
		if (szWho == "area") {  // the nearest made hostile, the spell cast at no one
			if (pTarget != NULL) pTarget->m_iHPRem = pTarget->m_iHPTot;  // fresh for each spell
			LogState( f, "area, nearest", pTarget );
			s_iLast = pTarget ? pTarget->m_iPlayerNum : -1;
			pTarget = NULL;
		}
	}
	if (szName == "hold") { s_iHold = s_iLast = pTarget ? pTarget->m_iPlayerNum : -1; fclose( f ); return; }
	if (szName == "wait") {
		fprintf( f, "%lu wait, spells in use %d\n", iTime, (int) pMainFrame->m_SpellsInUse.GetCount() );
		s_iLast = pTarget ? pTarget->m_iPlayerNum : -1;
		fclose( f );
		return;
	}
	if (szName == "markrecall") {  // Recall leads to the target's cell, or 3 cells from the hero
		CPoint ptCell = pMainFrame->map_master->SetCell( (pTarget ? pTarget : pHero)->pos );
		if (pTarget == NULL) ptCell.x += 3;
		pMainFrame->SetScriptVar( "RemasterRecallX", ptCell.x + 1 );
		pMainFrame->SetScriptVar( "RemasterRecallY", ptCell.y + 1 );
		fprintf( f, "  recall mark at %d,%d; hero at %d,%d\n", ptCell.x, ptCell.y,
			pMainFrame->map_master->SetCell( pHero->pos ).x, pMainFrame->map_master->SetCell( pHero->pos ).y );
		fclose( f );
		return;
	}
	if (szName == "where") {
		CPoint ptCell = pMainFrame->map_master->SetCell( pHero->pos );
		fprintf( f, "  hero at %d,%d in %s\n", ptCell.x, ptCell.y, (LPCSTR) pMainFrame->open_file );
		fclose( f );
		return;
	}
	if (szName == "kill" && pTarget != NULL) {  // a blow just past the target's health
		LogState( f, "kill, before", pTarget );
		pTarget->Hit( pTarget->m_iHPRem + 5, Player::NON_MAGIC );
		s_iLast = pTarget ? pTarget->m_iPlayerNum : -1;
		fclose( f );
		return;
	}
	extern CObList SpellList;
	extern void MakeSpellList();
	if (SpellList.IsEmpty()) MakeSpellList();
	Spell *pFound = NULL;
	for (POSITION POS = SpellList.GetHeadPosition(); POS != NULL; ) {
		Spell *p = (Spell *) SpellList.GetNext( POS );
		if (p->GetSpecialName() == szName) pFound = p;
	}
	fprintf( f, "%lu cast %s on %s\n", iTime, (LPCSTR) szName, (LPCSTR) szWho );
	if (pFound == NULL) fprintf( f, "  no such spell\n" );
	else if (pHero->magic != NULL) {
		LogState( f, "before, target", pTarget );
		CObList Foes, Visible;
		FoesAround( pFound, pHero, -1, Foes );
		pFound->Search( Visible, pHero, *(pMainFrame->AllGroups), pMainFrame->map_master );
		fprintf( f, "  visible %d foes %d, hero in party %d, target foe %d hostile %d group hostile %d\n",
			(int) Visible.GetCount(), (int) Foes.GetCount(), (int) InParty( pHero ), (int) IsFoe( pHero, pTarget ),
			pTarget ? pTarget->hostile : -1, pTarget && pTarget->Parent ? pTarget->Parent->hostile : -1 );
		pHero->magic->m_iRemMana = 1000;
		int iCast = pHero->CastSpell( (Spell *) pFound->Duplicate(), pTarget, 0 );
		fprintf( f, "  CastSpell %d, spells in use %d, fire skill %.0f air %.0f\n", iCast, (int) pMainFrame->m_SpellsInUse.GetCount(),
			pHero->magic->m_fFire, pHero->magic->m_fAir );
		if (pTarget != NULL || s_iLast < 0) s_iLast = (pTarget != NULL ? pTarget : pHero)->m_iPlayerNum;
	}
	fclose( f );
}

// **********************************************************
// The remaster's spells are learned by practice: a party member who knows a spell of an
// element finds that element's new spells as the skill reaches what each needs. Update
// calls this every few seconds.
// **********************************************************

void DiscoverSpells( CMainFrame *pMainFrame )
{
	static CObList s_NewSpells;  // one of each, made once
	if (s_NewSpells.IsEmpty()) {
		CRuntimeClass *classes[] = {
			RUNTIME_CLASS( Dazzle ), RUNTIME_CLASS( MajorDazzle ), RUNTIME_CLASS( FlameWeapon ),
			RUNTIME_CLASS( Aurasight ), RUNTIME_CLASS( Incinerate ), RUNTIME_CLASS( FireAura ),
			RUNTIME_CLASS( Immolation ), RUNTIME_CLASS( InvokeDaemon ),
			RUNTIME_CLASS( Alertness ), RUNTIME_CLASS( DispelThirst ), RUNTIME_CLASS( WaterWalk ),
			RUNTIME_CLASS( Translation ), RUNTIME_CLASS( MindShield ), RUNTIME_CLASS( WaterBreathing ),
			RUNTIME_CLASS( QuenchFire ),
			RUNTIME_CLASS( Shelter ), RUNTIME_CLASS( Dispel ), RUNTIME_CLASS( SummonAnimals ),
			RUNTIME_CLASS( ForceBarrier ), RUNTIME_CLASS( WeatherChange ), RUNTIME_CLASS( Teleport ),
			RUNTIME_CLASS( ForceBlast ),
			RUNTIME_CLASS( Materialize ), RUNTIME_CLASS( Etherealize ), RUNTIME_CLASS( Revive ),
			RUNTIME_CLASS( Depetrification ), RUNTIME_CLASS( Earthquake ) };
		for (CRuntimeClass *pClass : classes) s_NewSpells.AddTail( pClass->CreateObject() );
	}
	Player *pHero = pMainFrame->traveller;
	if (pHero == NULL || pHero->Parent == NULL) return;
	for (POSITION POS = pHero->Parent->GetHeadPosition(); POS != NULL; ) {
		Member *pMem = (Member *) pHero->Parent->GetNext( POS );
		if (pMem->Type() != PLAYER) continue;
		Player *pPlayer = (Player *) pMem;
		Magic *pMagic = pPlayer->magic;
		if (pPlayer->living <= 0 || pMagic == NULL) continue;
		int bKnows[5] = { 0 };  // the elements it has a spell of
		for (POSITION P2 = pMagic->m_SpellsKnown.GetHeadPosition(); P2 != NULL; ) {
			int iType = ((Spell *) pMagic->m_SpellsKnown.GetNext( P2 ))->SpellType();
			if (iType > Spell::NONE && iType <= Spell::WATER) bKnows[iType] = 1;
		}
		for (POSITION P2 = s_NewSpells.GetHeadPosition(); P2 != NULL; ) {
			Spell *pSpell = (Spell *) s_NewSpells.GetNext( P2 );
			int iType = pSpell->SpellType();
			if (iType <= Spell::NONE || iType > Spell::WATER || !bKnows[iType]) continue;
			float fSkill = iType == Spell::FIRE ? pMagic->m_fFire : iType == Spell::EARTH ? pMagic->m_fEarth
				: iType == Spell::AIR ? pMagic->m_fAir : pMagic->m_fWater;
			if (fSkill < (float) pSpell->m_iSkillNeeded) continue;
			if (!pPlayer->AddSpell( pSpell )) continue;  // known already
			CString sz;
			sz.Format( "%s has discovered the spell %s!", (LPCSTR) pPlayer->GetSpecialName(),
				(LPCSTR) Tr( pSpell->GetSpecialName() ) );
			DisplayInfoText( sz );
			break;  // one at a time, so each one is seen
		}
	}
}

// Test aid: HOMELAND_TALKTEST="<script>.smb <NODE>" gives that node to the nearest other person
// once the game runs, so T talks it (the remaster's townsfolk chatter). Not for play.
void TalkTest( CMainFrame *pMainFrame )
{
	static bool s_bDone = false;
	if (s_bDone || pMainFrame->traveller == NULL) return;
	s_bDone = true;
	char sz[256];
	if (!GetEnvironmentVariableA( "HOMELAND_TALKTEST", sz, sizeof(sz) )) return;
	CString szFile( sz ), szNode;
	int iSpace = szFile.Find( ' ' );
	if (iSpace < 0) return;
	szNode = szFile.Mid( iSpace + 1 );
	szFile = szFile.Left( iSpace );
	Player *p = NearestOther( pMainFrame );
	if (p == NULL) return;
	p->MessageFileName = szFile;
	p->MessageNodeName = szNode;
}
