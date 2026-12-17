#ifndef _SPELL_H_
#define _SPELL_H_

class MapMaster;
class CDSound;
class Magic;
class MapMaster;
class Group;

class Spell : public Object {
    DECLARE_SERIAL( Spell )
public:
	enum { NONE, FIRE, EARTH, AIR, WATER };
	virtual int SpellType() { return NONE; }
    UINT m_iManaNeeded;
	int m_iDuration;
	enum {NOT_DURATION, PFF, GROUND, STR, LIGHT, WEAK, SHOCK, LEV, 
		MIND, HESITATE, HASTE, INVIS, FREEZE, CONFUSE, CHARMED, SKIN, PETRIFY, ALL,
		// remaster (SpellsRemaster.cpp)
		FLAMEWEAPON, FIREAURA, REGEN, MINDSHIELD, COLDPROT, SHELTER, BARRIER, STORM, MATERIAL, ETHEREAL, WARD}; // duration spells
	virtual int DurationType() { return NOT_DURATION; }
	unsigned long m_iCastTime;
	unsigned long int m_iTimeWhenCast;
	unsigned long int m_iSpellNum;
	static unsigned long int s_iSpellNum;

	Player *m_pTarget; // temp storage during combat

	virtual int GetCastingWeight( Player *pPlayer=NULL );
	void SetCastingWeight( const int &iWeight ) { m_iCastingWeight = iWeight; }

	UINT m_iSkillNeeded, m_iSkillCaster;
	CDWordArray m_RecipientNums;
	int m_iCaster;
	enum { NONCOMBAT = 0x01, ATTACK = 0x02, DEFEND = 0x04};
	virtual int CombatType( ) { return NONCOMBAT; }
    Spell( CString szName="Spell") ;
	Spell( const Spell &spell ){ m_iCnt++; *this = spell; }
	Spell &operator=(const Spell &spell);
	virtual Object *Duplicate();
	virtual ~Spell();
	CString GetDesc();
	virtual int ChanceToCast( Player *pCaster, Object *pOb );
	virtual void AddSkill( Magic *pMagic, const float &fDelSkill ) {};
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Do(unsigned long int time);
	virtual void Serialize( CArchive &ar );
	virtual int Use( Player *pPlayer = NULL, int iVal = 1  );
	virtual int UseOn( Player *pUsing = NULL, Object *pUsedOn = NULL );
	virtual int CanUseOn( Object *pObject );
	virtual void ModifyPlayer( Player *pPlayer ) {};
	enum { ANYONE, FRIEND, ENEMY, NO_TARGET };
	virtual int Target() { return ANYONE; }
	virtual int EvaluateUse( Player *pUser ) ;
	virtual int EvaluateUseDefensive( Player *pUser, const int &iNum );
	virtual int EvaluateUseSR( Player *pUser );
	void Experience( Player *pCaster, Player *pRecip, int iFlag);
	virtual int DamageIfHit( Player *pCaster, Player *pDef) { return 0; }
	void Search( CObList &VisibleList, Player *pPlayer, Group &grp, MapMaster *pMapMaster );
	void PlayerVisible( CObList &VisibleList, Player *pPlayer1, Player *pPlayer2, MapMaster *pMapMaster );

	enum {st_SpellFail, st_SpellFail2, st_SpellFail3, st_SpellOK, st_SpellOK2, st_SpellOK3, st_AllSounds };
	static CDSound *m_pSound[st_AllSounds];
	virtual int SpellFailSound(Object *pCaster);
	virtual int SpellOKSound(Object *pCaster);
	static int m_iCnt;
	virtual CDSound **GetSound() { return m_pSound; }
protected:
	int m_iCastingWeight;
};

// **********************************************************
// Fire Spells
// **********************************************************

class FireSpell : public Spell {
	DECLARE_SERIAL( FireSpell )
public:
	FireSpell(CString n="Fire Spell");
	virtual ~FireSpell() {};
	virtual int SpellType() { return Spell::FIRE; }
	virtual void AddSkill( Magic *pMagic, const float &fDelSkill );
	virtual int ChanceToCast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
};

class Light : public FireSpell {
    DECLARE_SERIAL( Light )
public:
    Light();
    virtual ~Light();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int Do(unsigned long int time);
	virtual int Target() { return FRIEND; }
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class Dazzle : public FireSpell {
    DECLARE_SERIAL( Dazzle )
public:
    Dazzle();
    virtual ~Dazzle();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return ENEMY; }
	virtual int DurationType() { return CONFUSE; }
	virtual void ModifyPlayer( Player *pPlayer );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class FlameDart : public FireSpell {
    DECLARE_SERIAL( FlameDart )
public:
    FlameDart();
    virtual ~FlameDart();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int DamageIfHit( Player *pCaster, Player *pDef);
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int Target() { return ENEMY; }
private:
	static Image m_DDImage;
};

class FlameWeapon : public FireSpell {
    DECLARE_SERIAL( FlameWeapon )
public:
    FlameWeapon();
    virtual ~FlameWeapon();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return FLAMEWEAPON; }
	virtual void ModifyPlayer( Player *pPlayer );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class ProtectFromFire : public FireSpell {
    DECLARE_SERIAL( ProtectFromFire )
public:
    ProtectFromFire();
    virtual ~ProtectFromFire();
	virtual int GetCastingWeight( Player *pPlayer=NULL );
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int Do(unsigned long int time);
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return Spell::PFF; }
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class Sunlight : public FireSpell {
    DECLARE_SERIAL( Sunlight )
public:
    Sunlight();
    virtual ~Sunlight();
	virtual int CreateBitmap();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
private:
	static Image m_DDImage;
};

class Aurasight : public FireSpell {
    DECLARE_SERIAL( Aurasight )
public:
    Aurasight();
    virtual ~Aurasight();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return NO_TARGET; }
	virtual int DurationType() { return MIND; }
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Incinerate : public FireSpell {
    DECLARE_SERIAL( Incinerate )
public:
    Incinerate();
    virtual ~Incinerate();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return ENEMY; }
	virtual int DamageIfHit( Player *pCaster, Player *pDef);
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class FireAura : public FireSpell {
    DECLARE_SERIAL( FireAura )
public:
    FireAura();
    virtual ~FireAura();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return FIREAURA; }
	virtual void ModifyPlayer( Player *pPlayer );
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
private:
	unsigned long m_iNextTick;
	static Image m_DDImage;
};

class Fireball : public FireSpell {
    DECLARE_SERIAL( Fireball )
public:
	Fireball();
    virtual ~Fireball();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int DamageIfHit( Player *pCaster, Player *pDef);
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int Target() { return ENEMY; }
	virtual int CanUseOn( Object *pObject ); // must override for the stupid statue
private:
	static Image m_DDImage;
};

class MajorDazzle : public FireSpell {
    DECLARE_SERIAL( MajorDazzle )
public:
    MajorDazzle();
    virtual ~MajorDazzle();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return NO_TARGET; }
	virtual int DurationType() { return CONFUSE; }
	virtual void ModifyPlayer( Player *pPlayer );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Immolation : public FireSpell {
    DECLARE_SERIAL( Immolation )
public:
    Immolation();
    virtual ~Immolation();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return NO_TARGET; }
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class InvokeDaemon : public FireSpell {
    DECLARE_SERIAL( InvokeDaemon )
public:
    InvokeDaemon();
    virtual ~InvokeDaemon();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return NO_TARGET; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	unsigned long m_iNextTick;
};



// **********************************************************
// Water Spells
// **********************************************************

class WaterSpell : public Spell {
	DECLARE_SERIAL( WaterSpell )
public:
	WaterSpell(CString n="Water Spell");
	virtual ~WaterSpell() {};
	virtual int SpellType() { return Spell::WATER; }
	virtual void AddSkill( Magic *pMagic, const float &fDelSkill );
	virtual int ChanceToCast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
};

class Alertness : public WaterSpell {
    DECLARE_SERIAL( Alertness )
public:
    Alertness();
    virtual ~Alertness();
   	virtual int CombatType( ) { return DEFEND | NONCOMBAT; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return FRIEND; }
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class DispelThirst : public WaterSpell {
    DECLARE_SERIAL( DispelThirst )
public:
    DispelThirst();
    virtual ~DispelThirst();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return NO_TARGET; }
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Familiar : public WaterSpell {
    DECLARE_SERIAL( Familiar )
public:
    Familiar();
    virtual ~Familiar();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Target() { return ANYONE; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class WaterWalk : public WaterSpell {
    DECLARE_SERIAL( WaterWalk )
public:
    WaterWalk();
    virtual ~WaterWalk();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return REGEN; }
	virtual void ModifyPlayer( Player *pPlayer );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Hesitation : public WaterSpell {
    DECLARE_SERIAL( Hesitation )
public:
    Hesitation();
    virtual ~Hesitation();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Target() { return ENEMY; }
	virtual void Serialize( CArchive &ar );
	virtual int DurationType() { return STR; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class Translation : public WaterSpell {
    DECLARE_SERIAL( Translation )
public:
    Translation();
    virtual ~Translation();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return FRIEND; }
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class MindSense : public WaterSpell {
    DECLARE_SERIAL( MindSense )
public:
    MindSense();
    virtual ~MindSense();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Target() { return FRIEND; }
	virtual void Serialize( CArchive &ar );
	virtual int DurationType() { return STR; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class MindShield : public WaterSpell {
    DECLARE_SERIAL( MindShield )
public:
    MindShield();
    virtual ~MindShield();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return MINDSHIELD; }
	virtual void ModifyPlayer( Player *pPlayer );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class ColdRay : public WaterSpell {
    DECLARE_SERIAL( ColdRay )
public:
    ColdRay();
    virtual ~ColdRay();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int DamageIfHit( Player *pCaster, Player *pDef);
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int Target() { return ENEMY; }
private:
	static Image m_DDImage;
};

class FreezeMonster : public WaterSpell {
    DECLARE_SERIAL( FreezeMonster )
public:
    FreezeMonster();
    virtual ~FreezeMonster();
 	virtual int CombatType( ) { return ATTACK; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Target() { return ENEMY; }
	virtual void Serialize( CArchive &ar );
	virtual int DurationType() { return FREEZE; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};


class WaterBreathing : public WaterSpell {
    DECLARE_SERIAL( WaterBreathing )
public:
    WaterBreathing();
    virtual ~WaterBreathing();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return COLDPROT; }
	virtual void ModifyPlayer( Player *pPlayer );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class QuenchFire : public WaterSpell {
    DECLARE_SERIAL( QuenchFire )
public:
    QuenchFire();
    virtual ~QuenchFire();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return ANYONE; }
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Confusion : public WaterSpell {
    DECLARE_SERIAL( Confusion )
public:
    Confusion();
    virtual ~Confusion();
  	virtual int CombatType( ) { return ATTACK; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Target() { return ENEMY; }
	virtual void Serialize( CArchive &ar );
	virtual int DurationType() { return CONFUSE; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class CharmMonster : public WaterSpell {
    DECLARE_SERIAL( CharmMonster )
public:
    CharmMonster();
    virtual ~CharmMonster();
  	virtual int CombatType( ) { return ATTACK; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Target() { return ENEMY; }
	virtual void Serialize( CArchive &ar );
	virtual int DurationType() { return CHARMED; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class MajorFreeze : public WaterSpell {
    DECLARE_SERIAL( MajorFreeze )
public:
    MajorFreeze();
    virtual ~MajorFreeze();
  	virtual int CombatType( ) { return ATTACK; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Target() { return ENEMY; }
	virtual void Serialize( CArchive &ar );
	virtual int DurationType() { return FREEZE; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class Mindshatter : public WaterSpell {
    DECLARE_SERIAL( Mindshatter )
public:
    Mindshatter();
    virtual ~Mindshatter();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Target() { return ENEMY; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};



// **********************************************************
// Air Spells
// **********************************************************

class AirSpell : public Spell {
	DECLARE_SERIAL( AirSpell )
public:
	AirSpell(CString n="Air Spell");
	virtual ~AirSpell() {};
	virtual int SpellType() { return Spell::AIR; }
	virtual void AddSkill( Magic *pMagic, const float &fDelSkill );
	virtual int ChanceToCast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
};

class Shock : public AirSpell {
    DECLARE_SERIAL( Shock )
public:
	Shock();
	virtual ~Shock();
	virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int Do(unsigned long int time);
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return Spell::SHOCK; }
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class CallDragon : public AirSpell {
    DECLARE_SERIAL( CallDragon )
public:
    CallDragon();
    virtual ~CallDragon();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Target() { return NO_TARGET; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Telekinesis : public AirSpell {
    DECLARE_SERIAL( Telekinesis )
public:
    Telekinesis();
    virtual ~Telekinesis();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int CreateBitmap();
	virtual int Target() { return ANYONE; }  // remaster: a lever (was NO_TARGET: no way to aim it)
	virtual void Serialize( CArchive &ar );
	virtual int CanUseOn( Object *pObject ); // must override for the stupid statue
private:
	static Image m_DDImage;
};

class Shelter : public AirSpell {
    DECLARE_SERIAL( Shelter )
public:
    Shelter();
    virtual ~Shelter();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return NO_TARGET; }
	virtual int DurationType() { return SHELTER; }
	virtual void ModifyPlayer( Player *pPlayer );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Dispel : public AirSpell {
    DECLARE_SERIAL( Dispel )
public:
    Dispel();
    virtual ~Dispel();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return ANYONE; }
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Blink : public AirSpell {
    DECLARE_SERIAL( Blink )
public:
    Blink();
    virtual ~Blink();
  	virtual int CombatType( ) { return DEFEND | NONCOMBAT | ATTACK; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int Target() { return ANYONE; }
	int m_iExplosion;
	enum {st_BlinkDepart, st_BlinkDepart2, st_BlinkDepart3, st_BlinkArrive, st_BlinkArrive2, st_BlinkArrive3, st_AllSounds };
	static CDSound *m_pSound[st_AllSounds];
	int BlinkDepartSound( Object *pBlinkee ) { 	return PlaySound( pBlinkee, st_BlinkDepart, 3, 0 ); }
	int BlinkArriveSound( Object *pBlinkee ) { 	return PlaySound( pBlinkee, st_BlinkArrive, 3, 0 ); }
	virtual CDSound **GetSound() { return m_pSound; }
private:
	static int m_iCnt;
	static Image m_DDImage;
};

class SummonAnimals : public AirSpell {
    DECLARE_SERIAL( SummonAnimals )
public:
    SummonAnimals();
    virtual ~SummonAnimals();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return NO_TARGET; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	unsigned long m_iNextTick;
};

class LightningBolt : public AirSpell {
    DECLARE_SERIAL( LightningBolt )
public:
    LightningBolt();
    virtual ~LightningBolt();
	virtual int Cast( Player *pCaster, Object *pOb );
 	virtual int EvaluateUse( Player *pUser ) ;
	virtual void Serialize( CArchive &ar );
	virtual int DamageIfHit( Player *pCaster, Player *pDef);
	virtual int CreateBitmap();
	virtual int Target() { return ENEMY; }
private:
	static Image m_DDImage;
};

class SheetLightning : public AirSpell {
    DECLARE_SERIAL( SheetLightning )
public:
    SheetLightning();
    virtual ~SheetLightning();
	virtual int Cast( Player *pCaster, Object *pOb );
 	virtual int EvaluateUse( Player *pUser ) ;
	virtual void Serialize( CArchive &ar );
	virtual int DamageIfHit( Player *pCaster, Player *pDef);
	virtual int CreateBitmap();
	virtual int Target() { return NO_TARGET; }
private:
	static Image m_DDImage;
};

class Invisibility : public AirSpell {
    DECLARE_SERIAL( Invisibility )
public:
    Invisibility();
    virtual ~Invisibility();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return STR; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class Levitate : public AirSpell {
    DECLARE_SERIAL( Levitate )
public:
	Levitate();
	virtual ~Levitate();
	virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int Do(unsigned long int time);
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return Spell::LEV; }
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class ForceBarrier : public AirSpell {
    DECLARE_SERIAL( ForceBarrier )
public:
    ForceBarrier();
    virtual ~ForceBarrier();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return BARRIER; }
	virtual void ModifyPlayer( Player *pPlayer );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class WeatherChange : public AirSpell {
    DECLARE_SERIAL( WeatherChange )
public:
    WeatherChange();
    virtual ~WeatherChange();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return NO_TARGET; }
	virtual int DurationType() { return STORM; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
private:
	unsigned long m_iNextTick;
	static Image m_DDImage;
};

class Teleport : public AirSpell {
    DECLARE_SERIAL( Teleport )
public:
    Teleport();
    virtual ~Teleport();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return NO_TARGET; }
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class ForceBlast : public AirSpell {
    DECLARE_SERIAL( ForceBlast )
public:
    ForceBlast();
    virtual ~ForceBlast();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return NO_TARGET; }
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};




// **********************************************************
// Earth Spells
// **********************************************************

class EarthSpell : public Spell {
	DECLARE_SERIAL( EarthSpell )
public:
	EarthSpell(CString n="Earth Spell");
	virtual ~EarthSpell() {};
	virtual int SpellType() { return Spell::EARTH; }
	virtual void AddSkill( Magic *pMagic, const float &fDelSkill );
	virtual int ChanceToCast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
};

class Heal : public EarthSpell {
    DECLARE_SERIAL( Heal )
public:
    Heal();
    virtual ~Heal();
 	virtual int CombatType( ) { return DEFEND | NONCOMBAT; }
	virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int GetCastingWeight( Player *pPlayer=NULL );
	virtual int CreateBitmap();
	virtual int Target() { return FRIEND; }
private:
	static Image m_DDImage;
};

class MajorHeal : public EarthSpell {
    DECLARE_SERIAL( MajorHeal )
public:
    MajorHeal();
    virtual ~MajorHeal();
 	virtual int CombatType( ) { return DEFEND | NONCOMBAT; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int EvaluateUse( Player *pUser ) ;
	virtual int Target() { return FRIEND; }
	virtual int CreateBitmap();
	static Image m_DDImage;
};

class GroupHeal : public EarthSpell {
    DECLARE_SERIAL( GroupHeal )
public:
    GroupHeal();
    virtual ~GroupHeal();
 	virtual int CombatType( ) { return DEFEND | NONCOMBAT; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int EvaluateUse( Player *pUser ) ;
	virtual int Target() { return NO_TARGET; }
	virtual int CreateBitmap();
	static Image m_DDImage;
};

class Weaken : public EarthSpell {
    DECLARE_SERIAL( Weaken )
public:
	int m_iMod;
    Weaken();
    virtual ~Weaken();
 	virtual int CombatType( ) { return ATTACK; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Target() { return ENEMY; }
	virtual void Serialize( CArchive &ar );
	virtual int DurationType() { return WEAK; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class Materialize : public EarthSpell {
    DECLARE_SERIAL( Materialize )
public:
    Materialize();
    virtual ~Materialize();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return NO_TARGET; }
	virtual int DurationType() { return MATERIAL; }
	virtual void ModifyPlayer( Player *pPlayer );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Toughskin : public EarthSpell {
    DECLARE_SERIAL( Toughskin )
public:
	int m_iMod;
    Toughskin();
    virtual ~Toughskin();
  	virtual int CombatType( ) { return DEFEND | NONCOMBAT; }
	virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
	virtual int DurationType() { return Spell::SKIN; }
	virtual int Target() { return FRIEND; }
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class CurePoison : public EarthSpell {
    DECLARE_SERIAL( CurePoison )
public:
    CurePoison();
    virtual ~CurePoison();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Haste : public EarthSpell {
    DECLARE_SERIAL( Haste )
public:
	int m_iMod;
    Haste();
    virtual ~Haste();
 	virtual int CombatType( ) { return DEFEND | NONCOMBAT; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int EvaluateUse( Player *pUser ) ;
	virtual int Target() { return FRIEND; }
	virtual int CreateBitmap();
	virtual void ModifyPlayer( Player *pPlayer );
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Grounding : public EarthSpell {
    DECLARE_SERIAL( Grounding )
public:
    Grounding();
    virtual ~Grounding();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int Do(unsigned long int time);
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return Spell::GROUND; }
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class Strength : public EarthSpell {
    DECLARE_SERIAL( Strength )
public:
 	int m_iMod;
	Strength();
    virtual ~Strength();
 	virtual int CombatType( ) { return DEFEND | NONCOMBAT; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Target() { return FRIEND; }
	virtual void Serialize( CArchive &ar );
	virtual int DurationType() { return STR; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class Stoneskin : public EarthSpell {
    DECLARE_SERIAL( Stoneskin )
public:
	int m_iMod;
    Stoneskin();
    virtual ~Stoneskin();
 	virtual int CombatType( ) { return DEFEND | NONCOMBAT; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
	virtual int DurationType() { return Spell::SKIN; }
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class Etherealize : public EarthSpell {
    DECLARE_SERIAL( Etherealize )
public:
    Etherealize();
    virtual ~Etherealize();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return ETHEREAL; }
	virtual void ModifyPlayer( Player *pPlayer );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Revive : public EarthSpell {
    DECLARE_SERIAL( Revive )
public:
	static int SaveFromDeath( Player *pPlayer );
    Revive();
    virtual ~Revive();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return FRIEND; }
	virtual int DurationType() { return WARD; }
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Depetrification : public EarthSpell {
    DECLARE_SERIAL( Depetrification )
public:
    Depetrification();
    virtual ~Depetrification();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return FRIEND; }
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Petrify : public EarthSpell {
    DECLARE_SERIAL( Petrify )
public:
    Petrify();
    virtual ~Petrify();
 	virtual int CombatType( ) { return ATTACK; }
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual int Target() { return ENEMY; }
	virtual void Serialize( CArchive &ar );
	virtual int DurationType() { return PETRIFY; }
	virtual int Do(unsigned long int time);
	virtual int CreateBitmap();
	virtual void ModifyPlayer( Player *pPlayer );
private:
	UINT m_iDelT;
	static Image m_DDImage;
};

class Earthquake : public EarthSpell {
    DECLARE_SERIAL( Earthquake )
public:
    Earthquake();
    virtual ~Earthquake();
    virtual int Cast( Player *pCaster, Object *pOb );
	virtual void Serialize( CArchive &ar );
	virtual int Target() { return NO_TARGET; }
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};


// SpellsRemaster.cpp
void RecountMindSense( Spell *pEnding );
int MindShieldStops( Spell *pSpell, Player *pTarget );

#endif
