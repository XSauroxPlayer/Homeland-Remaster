#ifndef _USEABLES_H_
#define _USEABLES_H_

#include "Useable.h"
#include "list.h"

class BandAid : public Useable {
	DECLARE_SERIAL( BandAid )
public:
	BandAid();
	virtual ~BandAid() {};
	virtual void Serialize( CArchive &ar );
	virtual int Use( Player *pPlayer = NULL, int iVal = 1  );
	virtual int CanUseOn( Object *pObject );
	virtual int CreateBitmap();
	virtual int UseOn( Player *pUsing = NULL, Object *pUsedOn = NULL );
private:
	static Image m_DDImage;
	friend class CMainFrame;
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
}; 

class Sextant : public Useable {
	DECLARE_SERIAL( Sextant )
public:
	Sextant();
	virtual ~Sextant() {};
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual CString GetSpecialName();
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::UNUSEABLE ); 
	}
private:
	static Image m_DDImage;
}; 

class Traversable : public Object {
	DECLARE_SERIAL( Traversable )
public:
	Traversable(CString szName=CString("Traversable")) : Object( szName ) {}
	virtual ~Traversable() {}
	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL );
	virtual int DrawObjectsUpon(LPDDSURFACEVERSION pDDSurface );
	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { m_ptThisPos = ptPos; }
	virtual void Serialize( CArchive &ar );
	virtual ObjectType Type() { return TRAVERSABLE; }
	virtual ObjectType TType() { return TRAVERSABLE; }
	CPoint m_ptThisPos;
	SortedOHList m_Traversing;
	CObList &GetObjects(); // return traversing list as ObList
private:
	CObList m_ObjectsOn;
};

// gotta sneak this one in somewhere, even tho its not exactly a useable
class DrawBridge : public Traversable {
	DECLARE_SERIAL( DrawBridge )
public:
	DrawBridge(int iWE=1);
	DrawBridge &operator=(const DrawBridge &p);
	virtual Object *Duplicate();
	virtual ~DrawBridge();
	virtual void Serialize( CArchive &ar );
	virtual ObjectType TType() { return DRAWBRIDGE; }
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	//properties
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );

	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
		CRect &rScreen, const CPoint3D &ptTrue, int iOpaque = 0 );
	void SetDirection();
	int m_iWE, m_iOpen;
	virtual int CreateBitmap();
	virtual int RemoveBitmap();

	virtual int RaiseBridgeSound() { return PlaySound( st_RaiseBridge, 2 ); }
	virtual int LowerBridgeSound() { return PlaySound( st_LowerBridge, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_RaiseBridge, st_RaiseBridge2, st_LowerBridge, st_LowerBridge2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	static int m_iCnt;
private:
	int m_iZMax;
	static Image m_DDImageWE, m_DDImageNS;
	static Image m_DDObstacleWE, m_DDObstacleNS;
};

// gotta sneak this one in somewhere, even tho its not exactly a useable
class ObjectHolder;
class Mast;
class Ship : public Traversable {
	DECLARE_SERIAL( Ship )
public:
	enum { WEST, NORTH, EAST, SOUTH };
	Ship(int iDir=WEST);
	Ship &operator=(const Ship &p);
	virtual Object *Duplicate();
	virtual ~Ship();
	virtual void Serialize( CArchive &ar );
	virtual ObjectType TType() { return SHIP; }
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	//properties
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );

	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL );
	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
		CRect &rScreen, const CPoint3D &ptTrue, int iOpaque = 0 );
	void SetDirection( const int &iDir );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	int m_iDir, m_iOpen;
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	CPoint m_ptLast;
	//Mast *m_pMast;

	virtual int Do(unsigned long int, MapMaster * ) { 
		if (m_iOpen) ShipSound(); 
		else StopSound( st_Ship, 1 );
		return 0; }
	virtual int ShipSound() { return PlaySound( st_Ship, 1, 1 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Ship, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	static int m_iCnt;
private:
	int m_iZMax;
	static Image m_DDImageW, m_DDImageE, m_DDImageN, m_DDImageS;
	static Image m_DDImageObW, m_DDImageObE, m_DDImageObN, m_DDImageObS;
};

class Mast: public Object {
	DECLARE_SERIAL( Mast )
public:
	Mast( CString n="Mast" );
	virtual ~Mast();
	virtual ObjectType Type() { return MAST; }
	virtual void Serialize(CArchive& ar);
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	virtual int Properties();
	virtual int CreateBitmap();
	void SetShip( Ship *pShip );
	Ship *GetShip() { return m_pShip; }
	virtual int CanInteract() { return m_pShip!=NULL; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	Ship *m_pShip;
};


class FloorChange : public Object {
	DECLARE_SERIAL( FloorChange )
public:
	FloorChange();
	virtual ~FloorChange();
	virtual void Serialize( CArchive &ar );
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
		CRect &rScreen, const CPoint3D &ptTrue, int iOpaque = 0 );
	int m_iCurrentFloor;
	//properties
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	CPoint m_ptCell;
private:
	int m_iAddingToMap;
};

class Gas : public Object {
	DECLARE_SERIAL( Gas )
public:
	Gas();
	virtual ~Gas();
	virtual void Serialize( CArchive &ar );
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	virtual int Do(unsigned long int, MapMaster * ) ;
	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
		CRect &rScreen, const CPoint3D &ptTrue, int iOpaque = 0 );
	CPoint m_ptCell;
	int m_iOn;
	UINT tTime, tDt;
	int m_iLastExplosion;
};

class Storm : public Object {
	DECLARE_SERIAL( Storm )
public:
	Storm();
	virtual ~Storm();
	virtual void Serialize( CArchive &ar );
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	virtual int Do(unsigned long int, MapMaster * ) ;
	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
		CRect &rScreen, const CPoint3D &ptTrue, int iOpaque = 0 );
	CPoint m_ptCell;
	int m_iOn;
	UINT tTime, tDt;
};

#endif