#ifndef _PLAYERS_H_
#define _PLAYERS_H_
			 
#include "player.h"
#include "bitmap.h"
#include "RGB.h"
#include <MMSystem.h>
#include <DSound.h>

class PlayerImages;
class CDSound;
class LightSource;


class ClearHound: public Player {
	DECLARE_SERIAL( ClearHound )
public:
	ClearHound() ;
	virtual ~ClearHound();
	virtual PlayerType PType() { return CLEARHOUND; }
	virtual void Serialize( CArchive &ar );
	virtual void ModifyPlayer();

	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_BarkAttack, 3 ); }
	virtual int HitSound() { return PlaySound( st_Whimper, 2 ); }
	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_BarkAttack, st_BarkAttack2, st_BarkAttack3, st_Whimper, st_Whimper2, 
		st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
private:
	LightSource *m_pLight;
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};

class Chomper: public Player {
	DECLARE_SERIAL( Chomper )
public:
	Chomper() ;
	virtual ~Chomper();
	virtual PlayerType PType() { return CHOMPER; }
	virtual void Serialize( CArchive &ar );
	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	virtual int Dead();
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};


class DarkHound: public Player {
	DECLARE_SERIAL( DarkHound )
public:
	DarkHound() ;
	virtual ~DarkHound();
	virtual PlayerType PType() { return DARKHOUND; }
	virtual void Serialize( CArchive &ar );

	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_BarkAttack, 3 ); }
	virtual int HitSound() { return PlaySound( st_Whimper, 2 ); }
	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_BarkAttack, st_BarkAttack2, st_BarkAttack3, st_Whimper, st_Whimper2, 
		st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
private:
	LightSource *m_pLight;
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};


class Dog: public Player {
	DECLARE_SERIAL( Dog )
public:
	Dog() ;
	virtual ~Dog();
	virtual PlayerType PType() { return DOG; }
	virtual void Serialize( CArchive &ar );

	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_BarkAttack, 3 ); }
	virtual int HitSound() { return PlaySound( st_Whimper, 3 ); }
	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_BarkAttack, st_BarkAttack2, st_BarkAttack3, st_Whimper, st_Whimper2, st_Whimper3, 
		st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];

public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};


class Dothraki: public Player {
	DECLARE_SERIAL( Dothraki )
public:
	Dothraki() ;
	virtual ~Dothraki();
	virtual PlayerType PType() { return DOTHRAKI; }
	virtual void Serialize( CArchive &ar );
	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	virtual CDSound **GetSound() { return m_pSound; }
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};


class Drake: public Player {
	DECLARE_SERIAL( Drake )
public:
	Drake() ;
	virtual ~Drake();
	virtual PlayerType PType() { return DRAKE; }
	virtual void Serialize( CArchive &ar );
	virtual int UpdateMovement( int iChangeType = 0, int iMovementType = Player::stNormal );
	virtual int Dead();
	virtual void ModifyPlayer();
	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	virtual int WingSound() { return PlaySound( st_Wing, 4 ); }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_Wing, st_Wing2, st_Wing3, st_Wing4, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	virtual CDSound **GetSound() { return m_pSound; }
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};


class FireHound: public Player {
	DECLARE_SERIAL( FireHound )
public:
	FireHound() ;
	virtual ~FireHound();
	virtual PlayerType PType() { return FIREHOUND; }
	virtual void Serialize( CArchive &ar );
	virtual void Hit(int iDamage, int iHitType=NON_MAGIC, Weapon *pWeapon = NULL, int iFamiliar=0);
	virtual void ModifyPlayer();

	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_BarkAttack, 3 ); }
	virtual int HitSound() { return PlaySound( st_Whimper, 2 ); }
	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_BarkAttack, st_BarkAttack2, st_BarkAttack3, st_Whimper, st_Whimper2,
		st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
private:
	LightSource *m_pLight;
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};

class GiantRat: public Player {
	DECLARE_SERIAL( GiantRat )
public:
	CRGB m_rgbHair;
	GiantRat() ;
	virtual ~GiantRat();
	virtual PlayerType PType() { return GIANT_RAT; }
	virtual void Serialize( CArchive &ar );

	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};

class GiantRatGrey: public GiantRat {
	DECLARE_SERIAL( GiantRatGrey )
public:
	GiantRatGrey() ;
	virtual ~GiantRatGrey();
	virtual PlayerType PType() { return GIANT_RAT_GREY; }
	virtual void Serialize( CArchive &ar );
private:
	friend class CMainFrame;
public:
};

class GiantRatBrown: public GiantRat {
	DECLARE_SERIAL( GiantRatBrown )
public:
	GiantRatBrown() ;
	virtual ~GiantRatBrown();
	virtual PlayerType PType() { return GIANT_RAT_BROWN; }
	virtual void Serialize( CArchive &ar );
private:
	friend class CMainFrame;
};


class GolemStone: public Player {
	DECLARE_SERIAL( GolemStone )
public:
	GolemStone() ;
	virtual ~GolemStone();
	virtual PlayerType PType() { return GOLEM_STONE; }
	int Do(unsigned long int time, MapMaster *map_master);
	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];

	virtual void ModifyPlayer();
	virtual void Serialize( CArchive &ar );
private:
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};


class Human: public Player {
	DECLARE_SERIAL( Human )
public:
	Human();
	virtual ~Human() ;
	virtual PlayerType PType() { return HUMAN; }

	//virtual int AttackSound() { return PlaySound( st_BarkAttack, 3 ); }
	virtual int HitSound() { if (m_iGender == MALE ) return PlaySound( st_HitMale, 2 );
		else return PlaySound( st_HitFemale, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL );
	//virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_HitMale, st_HitMale2, st_HitFemale, st_HitFemale2, 
		st_Sword, st_Sword2, st_Sword3, st_Bow, st_Bow2, st_Bow3, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];

	virtual void Serialize( CArchive &ar );
	void GenerateRandomColor();
	virtual void SetDirection( const int &iDir );
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	CRGB m_rgbShirt, m_rgbPants, m_rgbHair;
public:
	virtual PlayerImages *GetPlayerImages();
	virtual void SetPlayerImages(PlayerImages *pPI=NULL);
	enum { NUM_NPC = 10 };
	static int m_iCnt[ 3 ], m_iTotCnt;
	int TryLoadTestImages( CString szName="", int iForced = 0 );
	virtual void SetGender( const int &iGender );
private:
	static PlayerImages *m_pPlayerImages[ 3 ];
};


class IceBrother: public Player {
	DECLARE_SERIAL( IceBrother )
public:
	IceBrother() ;
	virtual ~IceBrother();
	virtual PlayerType PType() { return ICE_BROTHER; }
	virtual int AttackSound( Weapon *pWeap = NULL );
	virtual void Serialize( CArchive &ar );
	enum { st_Teleport, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	virtual CDSound **GetSound() { return m_pSound; }
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};


class MoldYellow: public Player {
	DECLARE_SERIAL( MoldYellow )
public:
	MoldYellow() ;
	virtual ~MoldYellow();
	virtual PlayerType PType() { return MOLD_YELLOW; }
	virtual void Serialize( CArchive &ar );
	virtual void ModifyPlayer();
private:
	UINT m_iSplitEnergy, m_iSplitEnergyNeeded;
public:
	virtual void Hit(int iDamage, int iHitType=NON_MAGIC, Weapon *pWeapon = NULL, int iFamiliar=0);
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;

	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	virtual CDSound **GetSound() { return m_pSound; }
private:
	static PlayerImages *m_pPlayerImages;
};


class Scorpion: public Player {
	DECLARE_SERIAL( Scorpion )
public:
	Scorpion() ;
	virtual ~Scorpion();
	virtual PlayerType PType() { return SCORPION; }
	virtual void Serialize( CArchive &ar );
	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};


class SlimeGreen: public Player {
	DECLARE_SERIAL( SlimeGreen )
public:
	SlimeGreen() ;
	virtual ~SlimeGreen();
	virtual PlayerType PType() { return SLIME_GREEN; }
	virtual void Serialize( CArchive &ar );
	virtual void ModifyPlayer();
private:
	UINT m_iSplitEnergy, m_iSplitEnergyNeeded;
public:
	virtual void Hit(int iDamage, int iHitType=NON_MAGIC, Weapon *pWeapon = NULL, int iFamiliar=0);
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;

	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	virtual CDSound **GetSound() { return m_pSound; }
private:
	static PlayerImages *m_pPlayerImages;
};


class Snake: public Player {
	DECLARE_SERIAL( Snake )
public:
	Snake() ;
	virtual ~Snake();
	virtual PlayerType PType() { return SNAKE; }
	virtual void Serialize( CArchive &ar );

	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};

class SnakeHuge: public Player {
	DECLARE_SERIAL( SnakeHuge )
public:
	SnakeHuge() ;
	virtual ~SnakeHuge();
	virtual PlayerType PType() { return SNAKE_HUGE; }
	virtual void Serialize( CArchive &ar );

	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};

class SnowCat: public Player {
	DECLARE_SERIAL( SnowCat )
public:
	SnowCat() ;
	virtual ~SnowCat();
	virtual PlayerType PType() { return SNOWCAT; }
	virtual void Serialize( CArchive &ar );
	virtual void ModifyPlayer();

	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};
 

class SnowPuff: public Player {
	DECLARE_SERIAL( SnowPuff )
public:
	SnowPuff() ;
	virtual ~SnowPuff();
	virtual PlayerType PType() { return SNOWPUFF; }
	virtual void Serialize( CArchive &ar );
	virtual void Hit(int iDamage, int iHitType=NON_MAGIC, Weapon *pWeapon = NULL, int iFamiliar=0);
	virtual void ModifyPlayer();
	virtual void CalculateLevels();

	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return 0; }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
private:
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};

class Ug: public Player {
	DECLARE_SERIAL( Ug )
public:
	Ug() ;
	virtual ~Ug();
	virtual PlayerType PType() { return UG; }
	virtual void Serialize( CArchive &ar );
	virtual void ModifyPlayer();

	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};


class WatchSpider: public Player {
	DECLARE_SERIAL( WatchSpider )
public:
	WatchSpider() ;
	virtual ~WatchSpider();
	virtual PlayerType PType() { return WATCH_SPIDER; }
	virtual void Serialize( CArchive &ar );

	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
private:
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};

class BlackSpider: public Player {
	DECLARE_SERIAL( BlackSpider )
public:
	CRGB m_rgbColor;
	BlackSpider() ;
	virtual ~BlackSpider();
	virtual PlayerType PType() { return SPIDER_BLACK; }
	virtual void Serialize( CArchive &ar );

	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
private:
public:
	int m_iFake;
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
private:
	static PlayerImages *m_pPlayerImages;
};


#endif
