#ifndef _TRAPS_H_
#define _TRAPS_H_

#include "Object.h"

extern Object *GetTrap( const UINT &stype );

class Trap : public Object {
	DECLARE_SERIAL( Trap )
public:
	Trap(CString n="Trap") : Object( n ) {};
	virtual ~Trap() { }
	virtual ObjectType Type() { return SCENERY; }
	virtual UINT SType() { 
		if (image!=NULL) return image->m_pSurf[0].m_iDIB;
		else return 0; 
	}
	virtual void Serialize( CArchive &ar );
};

class Missile;

class MissileShooter : public Trap {
	DECLARE_SERIAL( MissileShooter )
public:
	enum { STRAIGHT, CLOSEST, RANDOM };
	Missile *m_pMissile;
	BOOL m_bActive;
	UINT m_iTimeInterval, m_iTimeLast;
	CPoint3D m_ptPos;
	int		m_iType, m_iMissileType;
	enum { NORMAL, FIRE, WATER, LIGHTNING, EARTH };
	MissileShooter();
	virtual ~MissileShooter();
	virtual int Do(unsigned long int time, MapMaster *map_master);
	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	void Activate( const BOOL &activate );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();

	//properties
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );

private:
	int m_iFireCnt;
	static Image m_DDImage;
	friend class CMainFrame;
};


class Stairs: public Trap {
	DECLARE_SERIAL( Stairs )
public:
	Stairs();
	virtual ~Stairs();
	CString m_szWorldFileName;
	CString &GetWorldName() { return m_szWorldFileName; }
	void SetWorldName( const CString &szName ) { m_szWorldFileName = szName; }
	CPoint m_ptPos;
	int m_iOnStairs;
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
		CRect &rScreen, const CPoint3D &ptTrue, int iOpaque = 0 );
	virtual void Serialize(CArchive& ar);
	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual ObjectType Type() { return STAIRS; }
	//properties
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	virtual CString GetMessage();
	int m_iUp;
private:
	static Image m_DDImageUp, m_DDImageDown;
	static Image m_DDObstacleUp, m_DDObstacleDown;
};

class Teleporter: public Stairs {
	DECLARE_SERIAL( Teleporter )
public:
	Teleporter();
	virtual ~Teleporter();
	virtual void Serialize(CArchive& ar);
	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL );
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual ObjectType Type() { return TELEPORTER; }
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );

	virtual int TeleportSound() { return PlaySound( st_Teleport, 1 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Teleport, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	static int m_iCnt;
private:
	static Image m_DDImage;
};

#endif
