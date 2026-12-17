#ifndef _MAP_H_
#define _MAP_H_

#include "obj_hold.h"
#include "Point3D.h"


class Image;
class Player;
class Object;
class Group;
class MapCell;
class LandGraph;
class MapImageMaster;
class SortedOHList;

// width and height of cell - heigth is diagonal
/* take one
#define CELLX 67
#define CELLXHALF 32
#define CELLY 47
#define CELLYHALF 23
*/
/* take two
#define CELLX 140
#define CELLXHALF 70
#define CELLY 100
#define CELLYHALF 50
*/
/*
#define CELLX 165
#define CELLXHALF 82
#define CELLY 104
#define CELLYHALF 52
*/
/*
#define CELLX 160
#define CELLXHALF 80
#define CELLY 96
#define CELLYHALF 48
*/
#define CELLX 160
#define CELLXHALF 80
#define CELLY 112
#define CELLYHALF 56


#define SUBCELLX 5
#define SUBCELLY 8
/*
#define SUBCELLX 11
#define SUBCELLY 6
*/

struct cellstruct {
	int subcell[SUBCELLX][SUBCELLY];
};



class MapMaster : public CObject {
	DECLARE_SERIAL( MapMaster )
	Image				*m_pThumbnailMap;
	int cellxoff, cellyoff;
	int whichx, whichy; // used to store cell for In()
	int	*xlo, *xhi;	// per drawn row: first and last cell, from the central one
	Object *Tree[6], *Mountain[6], *Rock[6], *pShrub[6], *DarkPatch[6];
public:
	CPoint cell, m_ptRelCell;
	int label_cells;

	cellstruct **CellLight;

	// map of where you've been
	BYTE **KnownWorld;
	BYTE m_iBit[8];
	BOOL CreateWorld( const int &iWorldX, const int &iWorldY );
	BOOL IsKnown( const int &x, const int &y );
	void SetKnown( const int &x, const int &y );
	void SetVisible();
	void SetThumbnailValue( int dx, int dy, int val, int iQuadrant = 4);
	static int ThumbnailColor( int iImageType );  // remaster: the minimap colour of a ground
	BOOL IsVisible( int iCellX, int iCellY, int iDx, int iDy );

	// background bitmap
	int width, height;
	// this keeps track of the currently loaded images
	virtual int SetImage( CPoint &pos, MapCell &mc);
	//MapImageMaster *map_image_master;

	MapMaster(CPoint *pos=NULL, int xc = 0, int yc = 0);
	~MapMaster();
	void InitView( /*CDC *cDC*/ );	// the view's ranges and arrays, for g_iScreenW x g_iScreenH
	void FreeView();
	void ResizeView();	// InitView again after the logical screen changed size
	// whether the cells in memory reach far enough around ptCell for the view
	// (if not, CMainFrame::Load has the cells around it loaded)
	bool ViewInMemory( const CPoint &ptCell ) const;
	int UpdateOHList(CPoint &p);
	//int Collision(Object *ob1, const CPoint3D &pos, Object *ob=NULL);
	ObjectHolder *pCrashHolder; // just a dummy to return for collisions with water or mountains
	Object *pCrashObject;
	ObjectHolder *GetCollisionPartner( Object *ob1, const CPoint3D &pos, 
		CObList &Ignore, int iIgnoreTraps = 1, int iInserting = 0);
	ObjectHolder *GetCollisionPartner(Object *ob1, const CPoint3D &pos, 
		CObList &Ignore, int iIgnoreTraps, SortedOHList &ploh);
	int CellCollision( const CPoint &pos, const CPoint &pos2, int iClosed = 0 );
	int CellCollision( int iX, int iY, const int &iDirection, const int &iLight, int iClosed = 0);
	int GetTerrainPenalty( const CPoint &pos );
	int IsWallType( const CPoint &pos, const int &iWallType) ;
	int IsSideWall( const CPoint &pos) ;
	int IsFrontWall( const CPoint &pos) ;
	CPoint SetCell( const CPoint &p );
	CPoint CelltoMap( const CPoint &p );
	void Clear();
	void Reset( const CPoint3D &pos, const UINT &iTime );  UINT m_iLastTime, m_iDelTime, m_iSeed;
	void Remove( ObjectHolder *, int amount = 1 );
	void PrintCellNumber( const int &x, const int &y, const int &i, const int &j );
	int UpdateCell( CPoint3D &oldpos, const CPoint3D &newpos, ObjectHolder *oh, CObList *pIgnore = NULL);
	int Insert( CPoint3D &newpos, ObjectHolder *oh, 
		CObList &Ignore, int iIgnoreTraps = 1 );
	int InsertPoint( CPoint3D &newpos, ObjectHolder *oh, 
				  CObList &Ignore, int iIgnoreTraps=1 );
	int IsInCell( ObjectHolder *pOH, const CPoint &ptCell );
	void AddLightSource( ObjectHolder *pOH, CPoint3D &pt );
	int Remove( CPoint &oldpos, ObjectHolder *oh );
	int FindAndRemove( ObjectHolder *oh );
	void ReSort( SortedOHList &ploh );
	int UpdateCellPrev( CPoint3D &pos, ObjectHolder *oh);
	void RemovePrev( CPoint &oldpos, ObjectHolder *oh );
	void Remap();

	// mapping comparisons
	CRect ViewBox;
	int worldx, worldy, halfworldx, halfworldy;
	int worldcellx, worldcelly, halfworldcellx, halfworldcelly;
	CPoint3D m_ptTemp;
	CPoint3D &Offset(const CPoint3D &from, const CPoint3D &to); // to is offset from
	CPoint3D &Offset(const CPoint3D &from, ObjectHolder *pOH); // to is offset from
	CPoint &CellOffset( const CPoint &from, const CPoint &to ); // same for cells
	CPoint &SetXY( const CPoint &abs_pos, const CPoint &Cell );
	void SetXY( CPoint3D &pos, int &x, int &y );
	int In( CPoint &pos );
	int InPrevious( CPoint &pos );
	void MapToWorld( CRect &rect );
	void MapToWorld( CPoint &pt );
	int tx, ty, minx, miny;
	int tx_prev, ty_prev;
	int In( const CRect &r01, const CRect &r02 );
	int Intersect( const CRect &r01, const CRect &r02 );
	void ConstructCRects( const CRect &r01, const CRect &r02,
								CRect *r1, CRect *r2 );
	int WithinRange( CPoint pt1, CPoint pt2, const CRect &r1 );
	int WithinRangeScreen( CPoint pt1, CPoint pt2, CRect r1=CRect(-210, -150, 210, 150));

	// routines for going through cells
	int *xtop, *xbot, ytop, ybot;
	int xrange, yrange;
	// drawn rows above and below the central cell's row, and how many rows and
	// columns are added on each side to the 640x480 view
	int m_iRowsAbove, m_iRowsBelow, m_iExtraX, m_iExtraY;
	MapCell **cellarray;
	//void First();
	//const MapMaster &operator++(int x);
	//int operator ! ();
	//ObjectHolder * operator () ();
	POSITION GetHeadPosition();
	ObjectHolder *GetNext( POSITION &POS );



	// i/o routines
	CString thisfile;
	CString *fname;
	int wide, high;
	long int sqrdist( const CPoint &p1, const CPoint &p2 );
	long int sqrdist_visual( const CPoint &p1, const CPoint &p2 );

	void UpdatePos( CPoint3D &pos );
	void ResetMap();
	int Load(int xc, int yc);
	void Serialize( CArchive &ar );
	CObList loaded_land;

	// hold land graph (or mapping)
	LandGraph *land_graph;
	enum { FIRST_PASS, SECOND_PASS };
	void MapLand( LandGraph *lg, const int &intersect, const int &iPass );
	int RelativeCell( CPoint &newpt, const CPoint &inpt );
	void ClearCells();
	void ClearLandGraph();

	// switchable items
	CObList m_Switchables;

	// light sources
	CObList m_AllLights;
	int m_iLightSource; // sunlight, general lighting
	enum { LEVEL, SUNLIGHT };
	int m_iLightLevel; // level of general lighting
	int DistanceFromLight( const CPoint3D &pt );
	int Update( const unsigned long int &iTime, const int &iTimeOfDay );

	// walls
	ObjectHolder *LeftWall( const int &iX, const int &iY );
	ObjectHolder *TopWall( const int &iX, const int &iY );
	ObjectHolder *RightWall( const int &iX, const int &iY );
	ObjectHolder *BottomWall( const int &iX, const int &iY );

};

#endif
