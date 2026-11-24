#ifndef _MAPCELL_H_
#define _MAPCELL_H_

#include "obj_hold.h"
#include "bitmap.h"
#include "list.h"

#define CELLIMAGE_WIDTH 120
#define CELLIMAGE_HEIGHT 48

// MapCellTerrain is an Image used for background.  They have a set
// size and so are more simple to manipulate.
class MapCellTerrain: public Image {
public:
	MapCellTerrain(const int &p) : Image() { m_iTerrainPenalty = p; name = ""; };
	MapCellTerrain( const MapCellTerrain &mci ) : Image() { name = mci.name; }
	CString name;
	int m_iTerrainPenalty;
	virtual ~MapCellTerrain();
	void SetName(const CString &n);
};


class MapMaster;
class Land;
// the MapCell contains a ptr to the background image (contained in                                          
// MapImageMaster) and a list of items in the cell
class MapCell  {
public:
	enum ImageType { GRASS, DIRT, BRICK, WATER, WOOD, LIGHT_FOREST, 
	HEAVY_FOREST, LIGHT_MOUNTAIN, HEAVY_MOUNTAIN, SAND, ROCKY, CAVE, SPACE,
	ICE, ICE_MOUNTAIN, GRASS_ONLY, SAND_MOUNTAIN, WATER_STORM,  
	LAVA, HARD_LAVA, FIRE_MOUNTAIN, CROPS, 
	ROAD_NSWE, 
	ROAD_NS, ROAD_WE, 
	ROAD_SWE, ROAD_NWE, ROAD_NSW, ROAD_NSE, 
	ROAD_SE, ROAD_NW, ROAD_NE, ROAD_SW, 
	ROAD_S,	ROAD_N, ROAD_E, ROAD_W, 
	DROAD_NSWE, 
	DROAD_NS, DROAD_WE, 
	DROAD_SWE, DROAD_NWE, DROAD_NSW, DROAD_NSE, 
	DROAD_SE, DROAD_NW, DROAD_NE, DROAD_SW, 
	DROAD_S, DROAD_N, DROAD_E, DROAD_W, 
	TOT_NUM};

	int image_num, m_iRoadNum;
	int supercell;
	static MapCellTerrain image_array[TOT_NUM];
	MapCellTerrain *image;
	Land *land;  // pointer to which land governs this cell
	MapCell();
	~MapCell();
	SortedOHList celllist, inherent, terrain;
	void Insert( ObjectHolder *obh, const int &iCellx, const int &iCelly ) { 
		celllist.Insert( obh, iCellx, iCelly ); 
	}
	Image *GetImage() { return image; }
	void SetImage( CPoint &pos, const int &n, MapMaster *map_master );
	void SetOverlay( const int &a, const int &b );
	void ClearInherent();
	void MapToLand( const CPoint &ptCell );
	ObjectHolder * IsWallType( const int &iWallType);
	const int & WhichImage() { return image_num; }
	int width, height;
	int roadx, roady;

	int m_bDrawn; // has everything in the cell been drawn

	int m_iCellNumber; // describes the cell number as iY*world->width+iX

	ObjectHolder *m_pFrontWall, *m_pSideWall, *m_pPeg; 

	static int m_Road[TOT_NUM][5][8];
};


/*
// this contains the road images
class RoadImage: public Image {
public:
	virtual ~RoadImage();
	void set(const UINT &id);
};


// The MapImageMaster contains all the images for a given subset of
// the entire world
class MapImageMaster {
public:
	MapImageMaster();
	virtual ~MapImageMaster();
	virtual SetImage( CPoint &pos, MapCell &mc, MapMaster *map_master ) = 0;
	RoadImage *road_image;
};


// these derived classes contain specific images
class WhiteWaterImageMaster: public MapImageMaster {
public:
	WhiteWaterImageMaster( );
	virtual ~WhiteWaterImageMaster();
	virtual SetImage( CPoint &pos, MapCell &mc, MapMaster *map_master );
};
*/

#endif
