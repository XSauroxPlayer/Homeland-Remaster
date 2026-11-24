#ifndef _USEABLE_H_
#define _USEABLE_H_

#include "list.h"

class Useable : public Object { 
	DECLARE_SERIAL( Useable )
public: 
	CObList manipulators; 
	Useable(CString name="Useable"):Object(name) { moveable = 1; }
	virtual ~Useable() {
		while (!manipulators.IsEmpty()) delete manipulators.RemoveTail();
	} 
	virtual ObjectType Type() { return USEABLE; } 
	virtual ObjectType UType() { return USEABLE; } 
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
}; 
 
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

// gotta sneak this one in somewhere, even tho its not exactly a useable
class DrawBridge : public Object {
	DECLARE_SERIAL( DrawBridge )
public:
	DrawBridge(int iWE=1);
	DrawBridge &operator=(const DrawBridge &p);
	virtual Object *Duplicate();
	virtual ~DrawBridge();
	virtual void Serialize( CArchive &ar );
	virtual ObjectType Type() { return DRAWBRIDGE; }
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	virtual int Properties();
	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
		CRect &rScreen, const CPoint3D &ptTrue, int iOpaque = 0 );
	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	void SetDirection();
	SortedOHList m_OnBridge;
	int m_iWE, m_iOpen;
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
private:
	CPoint m_ptThisPos;
	int m_iZMax;
	static Image m_DDImageWE, m_DDImageNS;
	static Image m_DDObstacleWE, m_DDObstacleNS;
	friend class CMainFrame;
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

#endif


