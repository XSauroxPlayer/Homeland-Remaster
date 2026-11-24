#ifndef _DEMONS_H_
#define _DEMONS_H_
			 
#include "player.h"
#include "bitmap.h"
#include "RGB.h"
#include <MMSystem.h>
#include <DSound.h>

class PlayerImages;
class CDSound;
class LightSource;


class Demon: public Player {
	DECLARE_SERIAL( Demon )
public:
	Demon() ;
	virtual ~Demon();
	virtual PlayerType PType() { return DEMON; }
	virtual void Serialize( CArchive &ar );
	virtual int CombatDefaultDo(unsigned long, MapMaster *map_master);
	virtual int SpecialEvent( unsigned long, const int &iEventNum );
	virtual int GetDodgeFoe() { return 1; }
	virtual void ModifyPlayer();
	virtual int SummonSound() { return PlaySound( st_Cast, 3 ); }
	virtual int SpellSound() { return PlaySound( st_Cast, 3 ); }
	virtual CDSound **GetSound() { return m_pSound; }
protected:
	enum { st_Cast, st_Cast2, st_Cast3, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	int m_iMakingExplosion;
	int m_iBlinking;
	int m_iNumSummoned;
private:
	static int m_iCnt;
};


class FireSister: public Demon {
	DECLARE_SERIAL( FireSister )
public:
	FireSister() ;
	virtual ~FireSister();
	virtual PlayerType PType() { return FIRE_SISTER; }
	virtual void Serialize( CArchive &ar );
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
	virtual CDSound **GetSound() { return m_pSound; }
	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
private:
	enum { st_Attack, st_Attack2, st_Hit ,st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	static PlayerImages *m_pPlayerImages;
};


class Guardian: public Demon {
	DECLARE_SERIAL( Guardian )
public:
	Guardian() ;
	virtual ~Guardian();
	virtual PlayerType PType() { return GUARDIAN; }
	virtual void Serialize( CArchive &ar );
	virtual int CombatDefaultDo(unsigned long, MapMaster *map_master);
	virtual int GetDodgeFoe() { return 2; }
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
	virtual CDSound **GetSound() { return m_pSound; }
	virtual int DieSound() { return PlaySound( st_Die, 1 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 1 ); }
	virtual int SummonSound() { return PlaySound( st_Summon, 2 ); }
private:
	enum { st_Attack, st_Hit ,st_Hit2, st_Die, st_Summon, st_Summon2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	static PlayerImages *m_pPlayerImages;
	int m_iSetLevel;
};


class Maskim: public Demon {
	DECLARE_SERIAL( Maskim )
public:
	Maskim() ;
	virtual ~Maskim();
	virtual PlayerType PType() { return MASKIM; }
	virtual void Serialize( CArchive &ar );
	virtual void Hit(int iDamage, int iHitType=NON_MAGIC, Weapon *pWeapon = NULL, int iFamiliar=0);
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	virtual int CombatDefaultDo(unsigned long, MapMaster *map_master);
	static int m_iCnt;
	virtual int GetDodgeFoe() { return 2; }
	virtual int SummonSound() { return PlaySound( st_Summon, 2 ); }
	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_Summon, st_Summon2, st_AllSounds }; // SOUNDS
	virtual CDSound **GetSound() { return m_pSound; }
private:
	static CDSound *m_pSound[st_AllSounds];
	static PlayerImages *m_pPlayerImages;
	int m_iSetLevel;
};

#endif
