#ifndef _OBJECTS_H_
#define _OBJECTS_H_

/*
enum SceneryType { 
   NOSCENERY, TREE1, TREE2, TREE3, BIGROCK, PINE, PINE_BARE, TALL_PINE, 
   STONE, GLOSTONE, SMALL_MOUNTAIN, BIG_MOUNTAIN 
};
*/

#include "Object.h"

class Scenery: public Object {
	DECLARE_SERIAL( Scenery )
public:
	Scenery(CString n = "Scenery");
	virtual ~Scenery() {};
	virtual ObjectType Type() { return SCENERY; }
	virtual UINT SType() { 
		if (image!=NULL) return image->m_pSurf[0].m_iDIB;
		else return 0; 
	}
	virtual void Serialize( CArchive &ar );
};

class LivePine: public Scenery {
	DECLARE_SERIAL( LivePine )
public:
	LivePine() ;
	virtual ~LivePine();
	virtual void Serialize( CArchive &ar );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, CRect &rScreen, 
		const CPoint3D &ptTrue, int iOpaque = 0 );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
private:
	static Image m_DDImage, m_DDClearImage;
	friend class CMainFrame;
};

class TreeWithWeb: public Scenery {
	DECLARE_SERIAL( TreeWithWeb )
public:
	TreeWithWeb() ;
	virtual ~TreeWithWeb();
	virtual void Serialize( CArchive &ar );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, CRect &rScreen, 
		const CPoint3D &ptTrue, int iOpaque = 0 );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
private:
	static Image m_DDImage, m_DDClearImage;
	friend class CMainFrame;
};

class Gravestone: public Scenery {
	DECLARE_SERIAL( Gravestone )
public:
	Gravestone() ;
	virtual ~Gravestone() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	void SetImageNum( const int &iNumx, const int &iNumy );
	virtual int RemoveBitmap();
private:
	int m_iStoneType;
	static Image m_DDImage[6];
};

class MarkerStone: public Scenery {
	DECLARE_SERIAL( MarkerStone )
public:
	MarkerStone() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class RockBlue: public Scenery {
	DECLARE_SERIAL( RockBlue )
public:
	RockBlue() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class RockBlue2: public Scenery {
	DECLARE_SERIAL( RockBlue2 )
public:
	RockBlue2() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class RockBlueFormation: public Scenery {
	DECLARE_SERIAL( RockBlueFormation )
public:
	RockBlueFormation() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Throne: public Scenery {
	DECLARE_SERIAL( Throne )
public:
	Throne() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class LivePineSmall: public Scenery {
	DECLARE_SERIAL( LivePineSmall )
public:
	LivePineSmall() ;
	virtual ~LivePineSmall();
	virtual void Serialize( CArchive &ar );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, CRect &rScreen, 
		const CPoint3D &ptTrue, int iOpaque = 0 );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
private:
	static Image m_DDImage, m_DDClearImage;
	friend class CMainFrame;
};

class DeadPine: public Scenery {
	DECLARE_SERIAL( DeadPine )
public:
	DeadPine() ;
	virtual ~DeadPine();
	virtual void Serialize( CArchive &ar );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, CRect &rScreen, 
		const CPoint3D &ptTrue, int iOpaque = 0 );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
private:
	static Image m_DDImage, m_DDClearImage;
	friend class CMainFrame;
};

class Shrub: public Scenery {
public:
	DECLARE_SERIAL( Shrub )
public:
	Shrub( int iWhich = 0) ;
	virtual ~Shrub();
	int m_iWhich;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual Object *Duplicate();
private:
	static Image m_DDImage[5];
	friend class CMainFrame;
};


class BigMountain: public Scenery {
	DECLARE_SERIAL( BigMountain )
public:
	BigMountain() ;
	virtual ~BigMountain() { }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class IceMountain: public Scenery {
	DECLARE_SERIAL( IceMountain )
public:
	IceMountain() ;
	virtual ~IceMountain() { }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class IceMountainCave: public Scenery {
	DECLARE_SERIAL( IceMountainCave )
public:
	IceMountainCave() ;
	virtual ~IceMountainCave();
	virtual void Serialize( CArchive &ar );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, CRect &rScreen, 
		const CPoint3D &ptTrue, int iOpaque = 0 );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
private:
	static Image m_DDImage, m_DDObstacle, m_DDClearImage;
	friend class CMainFrame;
};

class SandMountain: public Scenery {
	DECLARE_SERIAL( SandMountain )
public:
	SandMountain() ;
	virtual ~SandMountain() { }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class FireMountain: public Scenery {
	DECLARE_SERIAL( FireMountain )
public:
	FireMountain() ;
	virtual ~FireMountain() { }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Rocks: public Scenery {
	DECLARE_SERIAL( Rocks )
public:
	Rocks() ;
	virtual ~Rocks() { }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Rocks2: public Scenery {
	DECLARE_SERIAL( Rocks2 )
public:
	Rocks2() ;
	virtual ~Rocks2() { }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class DarkPatch: public Scenery {
	DECLARE_SERIAL( DarkPatch )
public:
	DarkPatch() ;
	virtual ~DarkPatch() { }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Flower: public Scenery {
	DECLARE_SERIAL( Flower )
public:
	Flower() ;
	virtual ~Flower() { }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Flowers: public Scenery {
	DECLARE_SERIAL( Flowers )
public:
	Flowers() ;
	virtual ~Flowers() { }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return moveable; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class GloStone: public Scenery {
public:
   int active, which;
   GloStone() ; 
   virtual ~GloStone() {}
   virtual int Do(unsigned long int time);
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
};


class SnakeSkin: public Scenery {
	DECLARE_SERIAL( SnakeSkin )
public:
	SnakeSkin() ;
	virtual ~SnakeSkin() { }
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};


class DragonScale: public Scenery {
	DECLARE_SERIAL( DragonScale )
public:
	DragonScale() ;
	virtual ~DragonScale() { }
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual int GetWeight() { return m_iWeight * m_iBulkNum; }
	virtual int Use( Player *pPlayer = NULL, int iVal = 1  );
	virtual int CanUseOn( Object *pObject );
	virtual int UseOn( Player *pUsing = NULL, Object *pUsedOn = NULL );
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
	virtual Image *GetInventoryImage();
private:
	static Image m_DDImage, m_DDInventoryImage;
};


class Bed: public Scenery {
	DECLARE_SERIAL( Bed )
public:
	Bed() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int Use( Player *pPlayer = NULL, int iVal = 1  );
	virtual int CanInteract() { return (m_iWhichImageX == 0); } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	static Image m_DDObstacle;
	friend class CMainFrame;
};


class Table: public Scenery {
	DECLARE_SERIAL( Table )
public:
	Table() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	static Image m_DDObstacle;
	friend class CMainFrame;
};

class TableDesk: public Scenery {
	DECLARE_SERIAL( TableDesk )
public:
	TableDesk() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class TableDinner: public Scenery {
	DECLARE_SERIAL( TableDinner )
public:
	TableDinner() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};


class Bench: public Scenery {
	DECLARE_SERIAL( Bench )
public:
	Bench() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	static Image m_DDObstacle;
	friend class CMainFrame;
};


class BookCase: public Scenery {
	DECLARE_SERIAL( BookCase )
public:
	BookCase() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	static Image m_DDObstacle;
	friend class CMainFrame;
};


class IceCrystal: public Scenery {
	DECLARE_SERIAL( IceCrystal )
public:
	IceCrystal() ;
	~IceCrystal() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual void Hit(int iDamage, int iHitType=NON_MAGIC, Weapon *pWeapon = NULL);
private:
	static Image m_DDImage;
	friend class CMainFrame;
};


class Shard: public Scenery {
	DECLARE_SERIAL( Shard )
public:
	Shard() ;
	~Shard() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor

	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	virtual int Do(unsigned long int, MapMaster * ) ;
	virtual int ShardSound( Weapon *pWeap = NULL ) { return PlaySound( st_Shard, 1, 1 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Shard, st_AllSounds }; // SOUNDS
	CDSound *m_pSound[st_AllSounds];
private:
	static Image m_DDImage;
	friend class CMainFrame;
};


class MagicReceiver: public Scenery {
	DECLARE_SERIAL( MagicReceiver )
public:
	MagicReceiver() ;
	~MagicReceiver() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor

	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	virtual int Do(unsigned long int, MapMaster * ) ;

	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Receiver, st_AllSounds=3 }; // SOUNDS
	static int m_pVol[st_AllSounds];
	static CDSound *m_pSound[st_AllSounds];
	static Object *m_pSoundObject[st_AllSounds];
	static int m_iCnt;
	virtual int StopPlaying() { return m_iSoundIndex = -1;}
	int m_iSoundIndex;
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Computer: public Scenery {
	DECLARE_SERIAL( Computer )
public:
	Computer() ;
	~Computer() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Harp: public Scenery {
	DECLARE_SERIAL( Harp )
public:
	Harp() ;
	~Harp() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class Bucket: public Scenery {
	DECLARE_SERIAL( Bucket )
public:
	Bucket() ;
	~Bucket() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class Crate: public Scenery {
	DECLARE_SERIAL( Crate )
public:
	Crate() ;
	~Crate() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class TrainingDummy: public Scenery {
	DECLARE_SERIAL( TrainingDummy )
public:
	TrainingDummy() ;
	~TrainingDummy() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class Broom: public Scenery {
	DECLARE_SERIAL( Broom )
public:
	Broom() ;
	~Broom() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class CoatOfArms: public Scenery {
	DECLARE_SERIAL( CoatOfArms )
public:
	CoatOfArms() ;
	~CoatOfArms() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class CoatOfArmsLong: public Scenery {
	DECLARE_SERIAL( CoatOfArmsLong )
public:
	CoatOfArmsLong() ;
	~CoatOfArmsLong() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class CoatOfArms2: public Scenery {
	DECLARE_SERIAL( CoatOfArms2 )
public:
	CoatOfArms2() ;
	~CoatOfArms2() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class CoatOfArmsLong2: public Scenery {
	DECLARE_SERIAL( CoatOfArmsLong2 )
public:
	CoatOfArmsLong2() ;
	~CoatOfArmsLong2() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class Cauldron: public Scenery {
	DECLARE_SERIAL( Cauldron )
public:
	Cauldron() ;
	~Cauldron() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class WeaponRackWide: public Scenery {
	DECLARE_SERIAL( WeaponRackWide )
public:
	WeaponRackWide() ;
	~WeaponRackWide() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class WeaponRackLong: public Scenery {
	DECLARE_SERIAL( WeaponRackLong )
public:
	WeaponRackLong() ;
	~WeaponRackLong() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class Logs: public Scenery {
	DECLARE_SERIAL( Logs )
public:
	Logs() ;
	~Logs() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class Logs2: public Scenery {
	DECLARE_SERIAL( Logs2 )
public:
	Logs2() ;
	~Logs2() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class Well: public Scenery {
	DECLARE_SERIAL( Well )
public:
	Well() ;
	~Well() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class WaterTower: public Scenery {
	DECLARE_SERIAL( WaterTower )
public:
	WaterTower() ;
	~WaterTower() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class Scales: public Scenery {
	DECLARE_SERIAL( Scales )
public:
	Scales() ;
	~Scales() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class Globe: public Scenery {
	DECLARE_SERIAL( Globe )
public:
	Globe() ;
	~Globe() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class TV: public Scenery {
	DECLARE_SERIAL( TV )
public:
	TV() ;
	~TV() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class TigerSkin: public Scenery {
	DECLARE_SERIAL( TigerSkin )
public:
	TigerSkin() ;
	~TigerSkin() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Sofa: public Scenery {
	DECLARE_SERIAL( Sofa )
public:
	Sofa() ;
	~Sofa() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Rack: public Scenery {
	DECLARE_SERIAL( Rack )
public:
	Rack() ;
	~Rack() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Star: public Scenery {
	DECLARE_SERIAL( Star )
public:
	Star() ;
	~Star() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 0; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Spiral: public Scenery {
	DECLARE_SERIAL( Spiral )
public:
	Spiral() ;
	~Spiral() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};


class MagicActivator: public Scenery {
	DECLARE_SERIAL( MagicActivator )
public:
	MagicActivator() ;
	virtual ~MagicActivator() ;
	virtual ObjectType Type() { return MAGIC_ACTIVATOR; }
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL );
	int m_iOn;

	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	virtual int Do(unsigned long int, MapMaster * ) ;
	virtual int ActivatorSound( Weapon *pWeap = NULL ) { return PlaySound( st_Activator, 1, 1 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Activator, st_AllSounds }; // SOUNDS
	CDSound *m_pSound[st_AllSounds];
private:
	static Image m_DDImage, m_DDImageOff;
	friend class CMainFrame;
};


class Rug: public Scenery {
	DECLARE_SERIAL( Rug )
public:
	Rug() ;
	~Rug();
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 0; } // whether to highlight the item under mouse cursor
	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL ) { return 1; }
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Rug2: public Scenery {
	DECLARE_SERIAL( Rug2 )
public:
	Rug2() ;
	~Rug2();
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 0; } // whether to highlight the item under mouse cursor
	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL ) { return 1; }
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Rug3: public Scenery {
	DECLARE_SERIAL( Rug3 )
public:
	Rug3() ;
	~Rug3();
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 0; } // whether to highlight the item under mouse cursor
	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL ) { return 1; }
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Rug4: public Scenery {
	DECLARE_SERIAL( Rug4 )
public:
	Rug4() ;
	~Rug4();
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 0; } // whether to highlight the item under mouse cursor
	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL ) { return 1; }
private:
	static Image m_DDImage;
	friend class CMainFrame;
};


class Column: public Scenery {
	DECLARE_SERIAL( Column )
public:
	Column() ;
	~Column();
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 0; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};


class Target: public Scenery {
	DECLARE_SERIAL( Target )
public:
	Target() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	static Image m_DDObstacle;
	friend class CMainFrame;
};


class Trash: public Scenery {
	DECLARE_SERIAL( Trash )
public:
	Trash() ;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	static Image m_DDObstacle;
	friend class CMainFrame;
};

class SulpherChunk: public Scenery {
	DECLARE_SERIAL( SulpherChunk )
public:
	SulpherChunk() ;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Rope: public Scenery {
	DECLARE_SERIAL( Rope )
public:
	Rope() ;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual Image *GetInventoryImage() { return &m_DDInventoryImage; }
private:
	static Image m_DDImage, m_DDInventoryImage;
};


class Net: public Scenery {
	DECLARE_SERIAL( Net )
public:
	Net() ;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual Image *GetInventoryImage() { return &m_DDInventoryImage; }
private:
	static Image m_DDImage, m_DDInventoryImage;
};


class BlueStone: public Scenery {
	DECLARE_SERIAL( BlueStone )
public:
	BlueStone() ;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual Image *GetInventoryImage() { return &m_DDInventoryImage; }
private:
	static Image m_DDImage, m_DDInventoryImage;
};

class StoneOfNight: public Scenery {
	DECLARE_SERIAL( StoneOfNight )
public:
	StoneOfNight() ;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual Image *GetInventoryImage() { return &m_DDInventoryImage; }
private:
	static Image m_DDImage, m_DDInventoryImage;
};


class Gem: public Scenery {
	DECLARE_SERIAL( Gem )
public:
	Gem( int iMat=0 ) ;
	Gem &operator=(const Gem &gem);
	virtual ~Gem() { }
	enum {SMALL_RUBY, LARGE_RUBY, SMALL_EMERALD, LARGE_EMERALD, 
		SMALL_SAPPHIRE, LARGE_SAPPHIRE, SMALL_DIAMOND, LARGE_DIAMOND, ALL_GEMS };
	int m_iMaterial;
	void SetMaterial( const int &iMat );
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual Object *Duplicate();
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};


class WineCask: public Scenery {
	DECLARE_SERIAL( WineCask )
public:
	WineCask() ;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Bones: public Scenery {
	DECLARE_SERIAL( Bones )
public:
	Bones() ;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Bones2: public Scenery {
	DECLARE_SERIAL( Bones2 )
public:
	Bones2() ;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Anvil: public Scenery {
	DECLARE_SERIAL( Anvil )
public:
	Anvil() ;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class DisplayCase: public Scenery {
	DECLARE_SERIAL( DisplayCase )
public:
	DisplayCase() ;
	virtual ~DisplayCase() { RemoveBitmap();}
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual void SetImageNum( const int &iNumx, const int &iNumy );
	virtual int RemoveBitmap();
	virtual Object *Duplicate();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	int m_iCaseType;
	static Image m_DDImageLong, m_DDImageWide;
};



#endif
