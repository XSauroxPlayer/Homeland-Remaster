#ifndef _LAND_H_
#define _LAND_H_

class Land;
enum LandType { BASE_LAND, ELLIPTICAL_LAND, BOX_LAND };

class LandInfo: public CObject {
	DECLARE_SERIAL( LandInfo )
public:
	LandInfo();
    LandInfo( const CString &fn, Land *b = NULL );
    Land *land;
    Land * operator()() { return land; }
    int Update();
	CRect BoundingBox;
    CString filename, name;
    virtual void Serialize(CArchive& ar);
};

class MapMaster;

class LandGraph: public CObject {
	DECLARE_SERIAL( LandGraph )
public:
	LandInfo *land_info;
	CObList children;
	LandGraph( LandInfo *li=NULL) { 
		land_info = li;
	}
	void Add( LandInfo *li, MapMaster *map_master, LandGraph *pLG = NULL, int fresh=1 );
	void Remove( LandInfo *li, MapMaster *map_master );
	void DeleteEntries();
	virtual void Serialize( CArchive& ar );
};

#include "object.h"

class ObjectHolder;
class CDIBitmap;
class Group;

class RandomEncounter : public Object {
	DECLARE_SERIAL( RandomEncounter )
public:
	RandomEncounter( Group *pGroup = NULL, int iTimeInterval = 0 ) {
		m_pGroup = pGroup;
		m_iTimeInterval = iTimeInterval;
		m_iLastTime = 0;
	}
	~RandomEncounter();
	virtual CString GetSpecialName() ;
	virtual void Serialize( CArchive &ar );
	Group *m_pGroup;
	int m_iTimeInterval, m_iLastTime;
};

class CDSound;
class Land:public Object {
	DECLARE_SERIAL( Land )
public:
	CObList m_RandomEncounters; // a list of random encounters
	double m_dEncounterTimeAvg;
	int m_iEncounterTimeTot;
	unsigned long int m_iEncounterTimeNext;
	void InitRandomEncounters();
	int image_type;  // image type

	CObList part; // items lying around, trees, walls, etc.
	CPoint pTopLeft;
	CRect BoundingBox;
	LandInfo *owner;
	CDIBitmap*          m_pDIB;
	CString filename;
	int use_bitmap;
	enum { NONE, FOREST, SEWERS, VOLCANO, BLIZZARD, TOMB, STORM, MAGIC, FOREST2, ALL_LAND_TYPES };
	int m_iLandType;
	enum { SWAMP, OWL, TOAD, CARDINAL, BIRDCALL, DRIPS, DRIP, BATS, VOLCANO_SOUNDS, BUBBLE1, BUBBLE2, 
		BLIZZARD_SOUNDS, ICE_BREAK, GUST1, GUST2, TOMB_SOUNDS, MOAN, LAUGH, WHISPER, 
		STORM_SOUNDS, THUNDER, LIGHTNING1, LIGHTNING2, WOLVES, st_AllSounds };
	static CDSound *m_pSound[ st_AllSounds ];
	static int m_iNum;

	// music
	int m_iSongExploring, m_iSongCombat;

	// light
	int m_iLightSource, m_iLightLevel;

	Land(CString n = "Land"); 
	virtual ~Land();

	int SetBitmapMapping();
	int GetThumbnailValue( CDIBitmap *pDIB, int dx, int dy);
	int LoadBitmap( const CString &szFileName );
	int ImageType() { return image_type; }
	ObjectType Type() { return LAND; }
	virtual LandType LType() { return BASE_LAND; }
	virtual int Do( unsigned long time );
	int LeaveLand();
	virtual int In( const int &xcell, const int &ycell, MapMaster *map_master );
	static int BitmapImageType( int value );  // remaster: the terrain of a bitmap byte
	virtual void CalculateArea( MapMaster *mm );
	virtual void Serialize(CArchive& ar);
};


struct CellInfo {
	CPoint p;
	int type;
};

#endif
