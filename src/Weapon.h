#ifndef _WEAPON_H_
#define _WEAPON_H_

class Useable; 
enum WeaponType {NOWEAPON, IW1, IW2, IW3, IW4, IW5,
	AXE, AXE_BATTLE, DAGGER, FLAIL, HAMMER_FORGE, HAMMER_WAR, MACE, PITCHFORK, 
		SCYTHE, SPEAR, SWORD, SWORD_LONG, TOUCH, WHIP, WHIP_BARBED, 
	BOW, BOW_LONG, MISSILE, SMALLSTONE, MEDIUMSTONE, LARGESTONE, 
		BOULDER, FAIRYDART, THROWINGDAGGER, NEEDLE, BOW_TRAINING};

extern Object * GetWeapon( int wtype );
class Player;

class Weapon : public Useable { 
	DECLARE_SERIAL( Weapon )
	int m_iSpeed; 
	int m_iRange;
	int m_iDamRange, m_iDamBase;
	int m_iStun; // 0 - 100
	int m_iDamageType;
	int m_iToHit;
public: 
	enum {SHORT_RANGE, LONG_RANGE};
	Weapon(int iSpeed=100, int iDamRange=1, int iDamBase=1, 
		int iRange=1, int iStun=50, CString n=CString("Weapon"), int iDamageType=NON_MAGIC );
	virtual ~Weapon() {} 
	virtual ObjectType UType() { return WEAPON; } 
	virtual WeaponType WType() { return NOWEAPON; } 
	virtual int Range() { return SHORT_RANGE; }
	virtual int SearchType() { return (int) WType(); }
	virtual void Serialize( CArchive &ar );
	virtual int EvaluateUse( Player *pUser );
	virtual int ChanceToHit( Player *pAtt, Player *pDef, int iMindSense );
	virtual int DamageIfHit( Player *pAtt, Player *pDef, int iEval=0 );
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	virtual CString GetDesc();
	int &GetStun() { return m_iStun; }
};
 
class IntrinsicWeapon : public Weapon {
	DECLARE_SERIAL( IntrinsicWeapon )
	WeaponType wtype;
public:
	IntrinsicWeapon( WeaponType wt=IW1, int iSpeed=100, int iDamRange=1, int iDamBase=1,
		int iRange=1, int iStun=50, CString n=CString("Weapon"), int iDamageType=NON_MAGIC  );
	virtual WeaponType WType() { return wtype; }
	virtual void Serialize( CArchive &ar );
};

class Axe : public Weapon { 
public: 
	DECLARE_SERIAL( Axe )
	Axe();
	virtual ~Axe() { RemoveBitmap(); }
	virtual WeaponType WType() { return AXE; } 
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
	static Image m_DDImage, m_DDInventoryImage;
}; 

class AxeBattle : public Weapon { 
public: 
	DECLARE_SERIAL( AxeBattle )
	AxeBattle();
	virtual ~AxeBattle() { RemoveBitmap(); }
	virtual WeaponType WType() { return AXE_BATTLE; } 
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual Image *GetInventoryImage();
	static Image m_DDImage, m_DDInventoryImage;
}; 

class IceBreaker : public AxeBattle { 
public: 
 	DECLARE_SERIAL( IceBreaker )
	IceBreaker();
	virtual void Serialize( CArchive &ar );
}; 
 
class Dagger : public Weapon { 
public: 
	DECLARE_SERIAL( Dagger )
	Dagger();
	virtual ~Dagger() { RemoveBitmap(); }
	virtual WeaponType WType() { return DAGGER; } 
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual Image *GetInventoryImage();
	static Image m_DDImage, m_DDInventoryImage[2];
}; 

class IcePick : public Dagger { 
public: 
 	DECLARE_SERIAL( IcePick )
	IcePick();
	virtual void Serialize( CArchive &ar );
}; 
 
class Flail: public Weapon {
public:
	DECLARE_SERIAL( Flail )
	Flail();
	virtual WeaponType WType() { return FLAIL; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	static Image m_DDImage;
};

class HammerForge: public Weapon {
public:
	DECLARE_SERIAL( HammerForge )
	HammerForge();
	virtual WeaponType WType() { return HAMMER_FORGE; }	
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	static Image m_DDImage;
};

class HammerWar: public Weapon {
public:
	DECLARE_SERIAL( HammerWar )
	HammerWar();
	virtual WeaponType WType() { return HAMMER_WAR; }	
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	static Image m_DDImage;
};

class ForgeFire : public HammerWar { 
public: 
 	DECLARE_SERIAL( ForgeFire )
	ForgeFire();
	virtual void Serialize( CArchive &ar );
}; 
 
class Mace : public Weapon { 
public: 
	DECLARE_SERIAL( Mace )
	Mace();
	virtual WeaponType WType() { return MACE; } 
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	static Image m_DDImage;
}; 

class Pitchfork : public Weapon { 
public: 
	DECLARE_SERIAL( Pitchfork )
	Pitchfork();
	virtual WeaponType WType() { return PITCHFORK; } 
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	static Image m_DDImage;
}; 

class Scythe: public Weapon {
public:
	DECLARE_SERIAL( Scythe )
	Scythe();
	virtual WeaponType WType() { return SCYTHE; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	static Image m_DDImage, m_DDInventoryImage;
};

class Spear: public Weapon {
public:
	DECLARE_SERIAL( Spear )
	Spear();
	virtual WeaponType WType() { return SPEAR; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	static Image m_DDImage, m_DDInventoryImage;
};

class Spell;
// Touch is used by mages to cast "touch" based spells, like shock, petrify, blink...
class Touch : public Weapon {
public:
	DECLARE_SERIAL( Touch )
	Touch();
	virtual WeaponType WType() { return TOUCH; } 
	virtual void Serialize( CArchive &ar );
	Spell *pSpell;
}; 
	
class Sword : public Weapon { 
public: 
 	DECLARE_SERIAL( Sword )
	Sword();
	virtual ~Sword() { RemoveBitmap(); }
	virtual WeaponType WType() { return SWORD; } 
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
	static Image m_DDImage, m_DDInventoryImage[1];
};
 
class FrostBite : public Sword { 
public: 
 	DECLARE_SERIAL( FrostBite )
	FrostBite();
	virtual void Serialize( CArchive &ar );
}; 
 
 
class SwordLong: public Weapon {
public:
	DECLARE_SERIAL( SwordLong )
	SwordLong();
	virtual ~SwordLong() { RemoveBitmap(); }
	virtual WeaponType WType() { return SWORD_LONG; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual Image *GetInventoryImage();
	static Image m_DDImage, m_DDInventoryImage[1];
};

class Jolt : public SwordLong { 
public: 
 	DECLARE_SERIAL( Jolt )
	Jolt();
	virtual void Serialize( CArchive &ar );
}; 
 
class FlamingSword : public SwordLong { 
public: 
 	DECLARE_SERIAL( FlamingSword )
	FlamingSword();
	virtual void Serialize( CArchive &ar );
}; 
 
class DemonSlayer : public SwordLong { 
public: 
 	DECLARE_SERIAL( DemonSlayer )
	DemonSlayer();
	virtual int ChanceToHit( Player *pAtt, Player *pDef, int iMindSense );
	virtual int DamageIfHit( Player *pAtt, Player *pDef, int iEval=0 );
	virtual void Serialize( CArchive &ar );
}; 
 

class Whip: public Weapon {
public:
	DECLARE_SERIAL( Whip )
	Whip();
	virtual WeaponType WType() { return WHIP; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	static Image m_DDImage;
};

class Zapper : public Whip { 
public: 
 	DECLARE_SERIAL( Zapper )
	Zapper();
	virtual void Serialize( CArchive &ar );
}; 
 

class WhipBarbed: public Weapon {
public:
	DECLARE_SERIAL( WhipBarbed )
	WhipBarbed();
	virtual WeaponType WType() { return WHIP_BARBED; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	static Image m_DDImage;
};



////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////


class Missile;

class LRWeapon : public Weapon {
	DECLARE_SERIAL( LRWeapon )
	Missile *m_pMissile;
public:
	LRWeapon(int iSpeed=100, int iDamRange=1, int iDamBase=1, int iStun=50,
		Missile *m = NULL, CString n="LRWeapon") 
		: Weapon(iSpeed, iDamRange, iDamBase, -1, iStun, n) { m_pMissile = m; };
	virtual int Range() { return LONG_RANGE; }
	Missile *Cast() { return m_pMissile; }
	Missile *CreateMissile( Player *pPlayer = NULL );
	virtual void Serialize( CArchive &ar );
};

class BowTraining : public LRWeapon {
	DECLARE_SERIAL( BowTraining )
public:
	BowTraining(Missile *m = NULL);
	virtual ~BowTraining() { RemoveBitmap(); }
	virtual WeaponType WType() { return BOW_TRAINING; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
	static Image m_DDImage, m_DDInventoryImage[1];
};

class Bow : public LRWeapon {
	DECLARE_SERIAL( Bow )
public:
	Bow(Missile *m = NULL);
	virtual ~Bow() { RemoveBitmap(); }
	virtual WeaponType WType() { return BOW; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
	static Image m_DDImage, m_DDInventoryImage[1];
};

class Longbow: public LRWeapon {
	DECLARE_SERIAL( Longbow )
public:
	Longbow(Missile *m = NULL);
	virtual ~Longbow() { RemoveBitmap(); }
	virtual WeaponType WType() { return BOW_LONG; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
	static Image m_DDImage, m_DDInventoryImage[1];
private:
};

class FireBow : public Longbow {
	DECLARE_SERIAL( FireBow )
public:
	FireBow(Missile *m = NULL);
	virtual ~FireBow() { RemoveBitmap(); }
	virtual void Serialize( CArchive &ar );
};

class ColdBow : public Longbow {
	DECLARE_SERIAL( ColdBow )
public:
	ColdBow(Missile *m = NULL);
	virtual ~ColdBow() { RemoveBitmap(); }
	virtual void Serialize( CArchive &ar );
};

class ShockBow : public Longbow {
	DECLARE_SERIAL( ShockBow )
public:
	ShockBow(Missile *m = NULL);
	virtual ~ShockBow() { RemoveBitmap(); }
	virtual void Serialize( CArchive &ar );
};

class Player;
class FiredMissile;

class Missile : public Weapon {
	DECLARE_SERIAL( Missile )
public:
	Object *m_pFiredFrom;
	Weapon *m_pWeapon;
	FiredMissile *m_pFiredMissile;
	Missile(Object *pObject = NULL, Weapon *pWeapon = NULL );
	virtual ~Missile();
	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	virtual WeaponType WType() { return MISSILE; }
	virtual int Range() { return LONG_RANGE; }
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 0; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	static Image m_DDImage;
};

class LightSource;

class MagicMissile : public Missile {
	DECLARE_SERIAL( MagicMissile )
public:
	UINT m_iSkillCaster;
	MagicMissile( const int iWhich = 0, Object *pObject = NULL, Weapon *pWeapon = NULL, UINT iSkillCaster = 0, int iDamageType = 0, LightSource *pLight = NULL);
	~MagicMissile();
	int m_iWhich;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 0; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	LightSource *m_pLightSource;
	virtual LightSource *GetLightSource() { return m_pLightSource; }
	static Image m_DDImage;
};

#endif


