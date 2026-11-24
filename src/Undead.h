#ifndef _UNDEAD_H_
#define _UNDEAD_H_
			 
#include "player.h"
#include "bitmap.h"
#include "RGB.h"
#include <MMSystem.h>
#include <DSound.h>

class PlayerImages;
class CDSound;
class LightSource;


class Undead: public Player {
	DECLARE_SERIAL( Undead )
	int m_iHPDeadRegenPercent, m_iHPSaveRegenPercent;
public:
	Undead() ;
	virtual ~Undead();
	virtual PlayerType PType() { return UNDEAD; }
	virtual void Serialize( CArchive &ar );
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	void ModifyPlayer();
	int Do(unsigned long int time, MapMaster *map_master);
	void SetResistFire( const int &iRF) { m_iResistFire = iRF; }
protected:
	int m_iResistFire;
};



class Skeleton: public Undead {
	DECLARE_SERIAL( Skeleton )
public:
	Skeleton() ;
	virtual ~Skeleton();
	virtual PlayerType PType() { return SKELETON; }
	virtual void Serialize( CArchive &ar );
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	virtual int CombatDefaultDo(unsigned long true_time, MapMaster *map_master);
	static int m_iCnt;

	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	virtual CDSound **GetSound() { return m_pSound; }
private:
	static PlayerImages *m_pPlayerImages;
	int m_iSetLevel;
};

class Mummy: public Undead {
	DECLARE_SERIAL( Mummy )
public:
	Mummy() ;
	virtual ~Mummy();
	virtual PlayerType PType() { return MUMMY; }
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

class DeadLord: public Undead {
	DECLARE_SERIAL( DeadLord )
public:
	DeadLord() ;
	virtual ~DeadLord();
	virtual PlayerType PType() { return DEADLORD; }
	virtual void Serialize( CArchive &ar );
	virtual int CombatDefaultDo(unsigned long, MapMaster *map_master);
	void ModifyPlayer();
	virtual void ActivateTarget();
	virtual int SpecialEvent( unsigned long, const int &iEventNum );
	virtual int DieSound() { return PlaySound( st_Die, 2 ); }
	virtual int HitSound() { return PlaySound( st_Hit, 2 ); }
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( st_Attack, 2 ); }
	virtual int CastSound() { return PlaySound( st_Raise, 3 ); }
	virtual CDSound **GetSound() { return m_pSound; }
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages; }
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { if (pPI != NULL) m_pPlayerImages = pPI; };
	static int m_iCnt;
	enum { st_Attack, st_Attack2, st_Hit, st_Hit2, st_Die, st_Die2, st_Raise, st_Raise2, st_Raise3, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
private:
	static PlayerImages *m_pPlayerImages;
};

#endif
