#ifndef CHANGELING_H_
#define CHANGELING_H_
			 
#include "player.h"
#include "bitmap.h"
#include <MMSystem.h>
#include <DSound.h>

class PlayerImages;
class CDSound;
class LightSource;
class Armour;

class Changeling: public Player {
	DECLARE_SERIAL( Changeling )
public:
	Changeling() ;
	virtual ~Changeling();
	virtual PlayerType PType() { return CHANGELING; }
	virtual void Serialize( CArchive &ar );
	virtual int DeliverAttack(Player *, Weapon *w);
	virtual int SpecialEvent( unsigned long, const int &iEventNum );
	virtual int AttackSound( Weapon *pWeap = NULL ) { return PlaySound( LAUGH, 2 ); }
	virtual int DieSound() { return PlaySound( DIE, 1 ); }
	virtual int HitSound() { return PlaySound( HURT, 1 ); }
	virtual int Dead();
	virtual CString GetSpecialName();
private:
	int m_iMorphed;
	Armour *m_pShell;
	CString m_szMorphImageName;
	CString m_szMorphName;
public:
	virtual PlayerImages *GetPlayerImages();
	virtual void SetPlayerImages(PlayerImages *pPI=NULL); 
	static int m_iCnt;
private:
	enum { LAUGH, LAUGH2, HURT, HURT2, XFORM, XFORM2, DIE, ALLSOUNDS };
	static CDSound *m_pSound[ ALLSOUNDS ];
	static PlayerImages *m_pPlayerImages;
	PlayerImages *m_pVictimImage;
};

#endif CHANGELING_H_