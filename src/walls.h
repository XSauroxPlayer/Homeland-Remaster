#ifndef _WALLS_H_
#define _WALLS_H_

// ************************* Brick Walls

// forward declarations
class MapMaster;

enum WallType { NO_WALL, FRONT, SIDE, PEG, TILE };

#include "Object.h" 

class Wall: public Object {
	DECLARE_SERIAL( Wall )
public:
	enum { NODOOR, OPEN, CLOSED, LOCKED };
	Wall(CString n = "Wall");
	int m_iState;
	int m_iLockable;
	int m_iSecretDoor;
	int m_iIllusion;
	BOOL m_bLocked; // whether its locked
	int damage;
	int m_iMaterial;
	int m_iLightSoluble;
	int m_iStoreNum;
	Image *m_pTransparentImage;
	virtual ~Wall();
	virtual ObjectType Type() { return WALL; }
	virtual UINT WType() { 
		if (image!=NULL) return image->m_pSurf[0].m_iDIB;
		else return 0; 
	}
	Wall &operator=(const Wall &wall);
	void SetImage( const int &x, const int &y );
	void SetImageX( const int &which );
	void SetImageY( const int &which );
	void SetImageXY( const int &whichx, const int &whichy );
	void UpdateState( const int &which);
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	//properties
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );

	int TryOpenDoor();
	int TryCloseDoor();
	virtual WallType GetWallType() { return NO_WALL; }
	virtual void SetMaterial( const int &iMat ) {};
	virtual void Serialize(CArchive& ar);
	virtual int ResetDirectDrawImage();
	virtual Object *Duplicate();

	virtual int OpenDoorSound() { return PlaySound( st_OpenDoor, 3 ); }
	virtual int CloseDoorSound() { return PlaySound( st_CloseDoor, 3 ); }
	virtual int LockedSound() { return PlaySound( st_Locked, 2 ); }
	virtual int UnlockSound() { return PlaySound( st_UnlockDoor, 2 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_OpenDoor, st_OpenDoor2, st_OpenDoor3, st_CloseDoor, st_CloseDoor2, st_CloseDoor3, 
		st_Locked, st_Locked2, st_UnlockDoor, st_UnlockDoor2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	static int m_iCnt;
};


class FrontWall : public Wall {
	DECLARE_SERIAL( FrontWall )
public:
	FrontWall(CString n = "Front Wall") : Wall( n ) {};
	virtual ~FrontWall() {}
	virtual WallType GetWallType() { return FRONT; }
	virtual void Serialize(CArchive& ar);
};

class SideWall : public Wall {
	DECLARE_SERIAL( SideWall )
public:
	SideWall(CString n = "Side Wall") : Wall( n ) {};
	virtual ~SideWall() {}
	virtual WallType GetWallType() { return SIDE; }
	virtual void Serialize(CArchive& ar);
};


class Peg : public Wall {
	DECLARE_SERIAL( Peg )
public:
	Peg(CString n = "Peg") : Wall( n ) {};
	virtual ~Peg() {}
	virtual WallType GetWallType() { return PEG; }
	virtual void Serialize(CArchive& ar);
};

class Tile : public Wall {
	DECLARE_SERIAL( Tile )
public:
	Tile(CString n = "Tile") : Wall( n ) {};
	virtual ~Tile() {}
	virtual WallType GetWallType() { return TILE; }
	virtual void Serialize(CArchive& ar);
};



class FrontWallBrick: public FrontWall {
	DECLARE_SERIAL( FrontWallBrick )
public:
	FrontWallBrick() ; 
	virtual ~FrontWallBrick();
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize(CArchive& ar);
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, CRect &rScreen, 
		const CPoint3D &ptTrue, int iOpaque = 0 );
private:
	static Image m_DDObstacle;
	friend class CMainFrame;
};

class SideWallBrick: public SideWall {
	DECLARE_SERIAL( SideWallBrick )
public:
	SideWallBrick() ;
	virtual ~SideWallBrick();
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize(CArchive& ar);
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, CRect &rScreen, 
		const CPoint3D &ptTrue, int iOpaque = 0 );
private:
	static Image m_DDObstacle;
	friend class CMainFrame;
};

class PegBrick: public Peg {
	DECLARE_SERIAL( PegBrick )
public:
	PegBrick() ;
	virtual ~PegBrick();
	virtual int RemoveBitmap();
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize(CArchive& ar);
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, CRect &rScreen, 
		const CPoint3D &ptTrue, int iOpaque = 0 );
	enum { SHADES = 16 };
	static Image m_DDImage[7][4];
	static Image m_DDObstacle;
	friend class CMainFrame;
private:
};

class TileBrick : public Tile {
	DECLARE_SERIAL( TileBrick )
public:
	TileBrick() ;
	virtual ~TileBrick() {}
	virtual void Serialize(CArchive& ar);
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class FrontDoorBrick: public FrontWall {
	DECLARE_SERIAL( FrontDoorBrick )
public:
	FrontDoorBrick() ; 
	virtual ~FrontDoorBrick();
	virtual void SetMaterial( const int &iMat );
	virtual void SetImageNum( const int &iNumx, const int &iNumy );
	virtual void GetImageNum( int &iNumx, int &iNumy );
	virtual void Serialize(CArchive& ar);
	virtual int ResetDirectDrawImage();
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, CRect &rScreen, 
		const CPoint3D &ptTrue, int iOpaque = 0 );
	virtual int CanInteract() { return (m_iState!=NODOOR); } // whether to highlight the item under mouse cursor
	virtual int RemoveBitmap();
private:
	static Image m_DDImage[7];
	static Image m_DDTransparentImage[7];
	static Image m_DDObstacle;
	friend class CMainFrame;
};

class SideDoorBrick: public SideWall {
	DECLARE_SERIAL( SideDoorBrick )
public:
	SideDoorBrick() ;
	virtual ~SideDoorBrick();
	virtual void SetMaterial( const int &iMat );
	virtual void SetImageNum( const int &iNumx, const int &iNumy );
	virtual void GetImageNum( int &iNumx, int &iNumy );
	virtual void Serialize(CArchive& ar);
	virtual int ResetDirectDrawImage();
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, CRect &rScreen, 
		const CPoint3D &ptTrue, int iOpaque = 0 );
	virtual int CanInteract() { return (m_iState!=NODOOR); } // whether to highlight the item under mouse cursor
	virtual int RemoveBitmap();
private:
	static Image m_DDImage[7];
	static Image m_DDTransparentImage[7];
	static Image m_DDObstacle;
	friend class CMainFrame;
};


// crops

class Crop: public Wall {
public:
   Crop() ;
   virtual ~Crop() {}
};

#endif

