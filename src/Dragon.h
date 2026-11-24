#ifndef _DRAGON_H_
#define _DRAGON_H_
			 
#include "player.h"
#include "bitmap.h"
#include "RGB.h"
#include <MMSystem.h>
#include <DSound.h>

class PlayerImages;
class CDSound;
class LightSource;

class Traversable; // lets try to make the dragon double as a transport :) (and they said it couldn't be done)
class Dragon: public Player {
	DECLARE_SERIAL( Dragon )
public:
	Dragon() ;
	virtual ~Dragon();
	virtual PlayerType PType() { return DRAGON; }
	virtual void Serialize( CArchive &ar );

	static int m_iCnt[ 2 ];
	int TryLoadTestImages( CString szName="", int iForced = 0 );
	virtual void SetGender( const int &iGender );
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	Traversable *m_pTraversable;
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	virtual int MoveDo(unsigned long, CPoint, MapMaster *map_master, int iNumCalls=0);
	int SetPath( CPoint ptTarget, MapMaster *map_master, unsigned long true_time, int &iMoveFast, Object *pIgnore = NULL, int iForce = 0 );
	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	void ModifyPlayer();
	int m_iOpen;
	CPoint m_ptLast;

	virtual int UpdateMovement( int iChangeType = 0, int iMovementType = Player::stNormal );
	virtual int WingSound() { return PlaySound( st_Wing, 2 ); }
	enum { st_Wing, st_Wing2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	virtual CDSound **GetSound() { return m_pSound; }
public:
	virtual PlayerImages *GetPlayerImages() { return m_pPlayerImages[m_iGender]; } 
	virtual void SetPlayerImages(PlayerImages *pPI=NULL) { 	if (pPI != NULL) m_pPlayerImages[m_iGender] = pPI; }
 
private:
	static PlayerImages *m_pPlayerImages[2];
};

#endif