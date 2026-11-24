#ifndef _MISSILE_H_
#define _MISSILE_H_

#include "Line.h"
#include "useable.h"
#include "weapon.h"

class ObjectHolder;
class LightSource;

class FiredMissile : public Object {
	DECLARE_SERIAL( FiredMissile )
public:
	FiredMissile();
	FiredMissile( Missile *pMis, int iCasterNum, int iTargetNum, const CPoint &start, const CPoint &end, 
		const UINT &stime, UINT dt = 10, ObjectHolder *pHolder = NULL );
	virtual ~FiredMissile();
	virtual ObjectType Type() { return FIRED_MISSILE; }
	virtual int Do(unsigned long int, MapMaster * ) ;
	virtual void Hit( ObjectHolder *pOH );
	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	CPoint ptStart, ptEnd;
	int tTime, tStartTime, tDt;
	Line lPath;
	Missile *m_pMissile;
	int m_iCasterNum, m_iTargetNum;
	CPoint3D pos;
	virtual void Serialize(CArchive& ar);

	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Arrow=0, st_Fire=20, st_Lightning=30, st_Cold=40, st_AllSounds=50 }; // SOUNDS
	static int m_pVol[st_AllSounds];
	static CDSound *m_pSound[st_AllSounds];
	static Object *m_pSoundObject[st_AllSounds];
	static int m_iCnt;
	virtual int StopPlaying() { return m_iSoundIndex = -1;}
	static void StopPlayingAll();
	static void ReleaseAll();
	int m_iSoundIndex;
};

#endif