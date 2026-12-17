// Map.cpp  MapMaster Implementation -- basics
//

#include "stdafx.h"
#include "Homeland.h"
#include "Line.h"

#include "MainFrm.h"
#include "object.h"
#include "mapcell.h"
#include "map.h"
#include "land.h"
#include "Useables.h" // don't really want this here, need it for drawbridge
#include "Walls.h"
#include "Player.h"
#include "LightSource.h"
#include "Dragon.h"
#include "member.h"
#include "player.h"
#include "walls.h"
#include "Caltrops.h"
#include "Missile.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int MapCell::m_Road[TOT_NUM][5][8];

void SetMapCell( const int &iType, const int &line, const int &i0, const int &i1, const int &i2, 
		const int &i3, const int &i4 ) {
	MapCell::m_Road[ iType ][ 0 ][ line ] = i0;
	MapCell::m_Road[ iType ][ 1 ][ line ] = i1;
	MapCell::m_Road[ iType ][ 2 ][ line ] = i2;
	MapCell::m_Road[ iType ][ 3 ][ line ] = i3;
	MapCell::m_Road[ iType ][ 4 ][ line ] = i4;
}



MapMaster::MapMaster( CPoint *pos, int xc, int yc) :
	m_iLightSource( LEVEL ), m_iLightLevel( 1 ), m_iLastTime( 0 ), m_iSeed( 1 ),
	m_iDelTime( 250 )
{
	width = height = 0;
	InitView(); // sets xrange and yrange

	ybot = ytop = 0;
	int i;
	for (i=0; i<6; i++) {
		Tree[i] = NULL;
		Mountain[i] = NULL;
		DarkPatch[i] = NULL;
		Rock[i] = NULL;
		pShrub[i] = NULL;
	}

	KnownWorld = NULL;
	//m_pDDSurface = NULL;
	m_pThumbnailMap = new Image();
	m_pThumbnailMap->m_iPersistent = 1;
	m_pThumbnailMap->Set( 102, 96, 0, 0, IDB_THUMBNAIL, 1, 1);

	// set 1/2 # of cells in memmory at once
	/*
	wide = 31;
	high = 28;
	*/
	wide = 51;
	high = 48;
	minx = 0, miny = 0;
	tx = ty = -10001;
	cellarray = new MapCell * [wide];
	for (i=0; i<wide; i++) cellarray[i] = new MapCell [high];
	label_cells = 0;

	if (pos != NULL) cell = SetCell( *pos );
	else cell = CPoint( 0, 0 );

	//dc_bitmap = NULL;
	land_graph = NULL;

	pCrashObject = new Object();
	pCrashHolder = new ObjectHolder( CPoint3D(0, 0, 0), pCrashObject );

	m_iBit[0] = 1;   // 00000001
	m_iBit[1] = 2;   // 00000010
	m_iBit[2] = 4;   // 00000100
	m_iBit[3] = 8;   // 00001000
	m_iBit[4] = 16;  // 00010000
	m_iBit[5] = 32;  // 00100000
	m_iBit[6] = 64;  // 01000000
	m_iBit[7] = 128; // 10000000

	for (i=0; i<MapCell::TOT_NUM; i++) {

		// initialize to zero
		for (int j=0; j<5; j++) {
			for (int k=0; k<8; k++) {
				MapCell::m_Road[i][j][k] = 0;
			}
		}
		
		// now make roads
		switch( i ) {
		case MapCell::ROAD_NSWE:
			SetMapCell( i, 0, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 1, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 2, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 3, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 4, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 5, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 6, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 7, 0, 1, 1, 1, 0 );			
			break;
		case MapCell::ROAD_NS:
			SetMapCell( i, 0, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 1, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 2, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 3, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 4, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 5, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 6, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 7, 0, 1, 1, 1, 0 );			
			break;
		case MapCell::ROAD_WE:
			SetMapCell( i, 0, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 1, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 2, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 3, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 4, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 5, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 6, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 7, 0, 0, 0, 0, 0 );			
			break;
		case MapCell::ROAD_SWE:
			SetMapCell( i, 0, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 1, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 2, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 3, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 4, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 5, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 6, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 7, 0, 1, 1, 1, 0 );			
			break;
		case MapCell::ROAD_NWE:
			SetMapCell( i, 0, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 1, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 2, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 3, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 4, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 5, 1, 1, 1, 1, 1 );			
			SetMapCell( i, 6, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 7, 0, 0, 0, 0, 0 );			
			break;
		case MapCell::ROAD_NSW:
			SetMapCell( i, 0, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 1, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 2, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 3, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 4, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 5, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 6, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 7, 0, 1, 1, 1, 0 );			
			break;
		case MapCell::ROAD_NSE:
			SetMapCell( i, 0, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 1, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 2, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 3, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 4, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 5, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 6, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 7, 0, 1, 1, 1, 0 );			
			break;
		case MapCell::ROAD_SE:
			SetMapCell( i, 0, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 1, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 2, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 3, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 4, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 5, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 6, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 7, 0, 1, 1, 1, 0 );			
			break;
		case MapCell::ROAD_NW:
			SetMapCell( i, 0, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 1, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 2, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 3, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 4, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 5, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 6, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 7, 0, 0, 0, 0, 0 );			
			break;
		case MapCell::ROAD_NE:
			SetMapCell( i, 0, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 1, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 2, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 3, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 4, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 5, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 6, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 7, 0, 0, 0, 0, 0 );			
			break;
		case MapCell::ROAD_SW:
			SetMapCell( i, 0, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 1, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 2, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 3, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 4, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 5, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 6, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 7, 0, 1, 1, 1, 0 );			
			break;
		case MapCell::ROAD_S:
			SetMapCell( i, 0, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 1, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 2, 0, 0, 1, 0, 0 );			
			SetMapCell( i, 3, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 4, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 5, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 6, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 7, 0, 1, 1, 1, 0 );			
			break;
		case MapCell::ROAD_N:
			SetMapCell( i, 0, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 1, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 2, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 3, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 4, 0, 1, 1, 1, 0 );			
			SetMapCell( i, 5, 0, 0, 1, 0, 0 );			
			SetMapCell( i, 6, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 7, 0, 0, 0, 0, 0 );			
			break;
		case MapCell::ROAD_W:
			SetMapCell( i, 0, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 1, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 2, 1, 1, 1, 0, 0 );			
			SetMapCell( i, 3, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 4, 1, 1, 1, 1, 0 );			
			SetMapCell( i, 5, 1, 1, 1, 0, 0 );			
			SetMapCell( i, 6, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 7, 0, 0, 0, 0, 0 );			
			break;
		case MapCell::ROAD_E:
			SetMapCell( i, 0, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 1, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 2, 0, 0, 1, 1, 1 );			
			SetMapCell( i, 3, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 4, 0, 1, 1, 1, 1 );			
			SetMapCell( i, 5, 0, 0, 1, 1, 1 );			
			SetMapCell( i, 6, 0, 0, 0, 0, 0 );			
			SetMapCell( i, 7, 0, 0, 0, 0, 0 );			
			break;
		default:
			break;
		}

	}

	/*
	ROAD_NSWE, 
	ROAD_NS, ROAD_WE, 
	ROAD_SWE, ROAD_NWE, ROAD_NSW, ROAD_NSE, 
	ROAD_SE, ROAD_NW, ROAD_NE, ROAD_SW, 
	ROAD_S,	ROAD_N, ROAD_E, ROAD_W, 
	*/
}

MapMaster::~MapMaster() {
	// clean up directdraw
	/*
	if (m_pDDSurface != NULL) {
		m_pDDSurface->Release();
		m_pDDSurface = NULL;
	}
	*/
	if (m_pThumbnailMap != NULL) {
		m_pThumbnailMap->CleanupDirectDraw();
		delete m_pThumbnailMap;
		m_pThumbnailMap = NULL;
	}

	delete pCrashObject;
	delete pCrashHolder;

	// delete group;
	FreeView();
	while (!loaded_land.IsEmpty() ) {
		delete loaded_land.RemoveHead();
	}
	if (land_graph != NULL) {
		land_graph->DeleteEntries();
		delete land_graph->land_info;
		delete land_graph;
	}
	//delete map_image_master;

	// go thru and remove items first
	CObList OHList;
	if (cellarray) {
		for (int iX=0; iX<wide; iX++) {
			for (int iY=0; iY<high; iY++) {
				cellarray[iX][iY].ClearInherent();
				SortedOHList &ploh = cellarray[iX][iY].celllist;
				POSITION POS = ploh.GetHeadPosition();
				while (POS != NULL) {
					ObjectHolder *pOH = ploh.GetNext( POS );
					int iRemove = Remove( pOH->pos, pOH );
					if (!iRemove) iRemove = FindAndRemove( pOH );
					if (!OHList.Find( pOH )) {
						OHList.AddHead( pOH );
					}
				}
			}
		}
	}
	while (!OHList.IsEmpty()) {
		ObjectHolder *pOH = (ObjectHolder *) OHList.RemoveHead();
		if (pOH->ob) delete (*pOH)();
		delete pOH;
	}

	if (cellarray) {
		for (int i=0; i<wide; i++) {
			delete [] cellarray[i];
		}
		delete [] cellarray;
	}

	for (int i=0; i<6; i++) {
		if (Tree[i] != NULL) Tree[i]->m_pHolder = NULL, delete Tree[i];
		if (Mountain[i] != NULL) Mountain[i]->m_pHolder = NULL, delete Mountain[i];
		if (DarkPatch[i] != NULL) DarkPatch[i]->m_pHolder = NULL, delete DarkPatch[i];
		if (Rock[i] != NULL) Rock[i]->m_pHolder = NULL, delete Rock[i];
		if (pShrub[i] != NULL) pShrub[i]->m_pHolder = NULL, delete pShrub[i];
	}

	// delete old KnownWorld
	if (KnownWorld != NULL) {
		int iXSize = worldcellx / 8 + ((worldcellx%8) ? 1 : 0);
		for (int i=0; i<iXSize; i++) delete[] KnownWorld[i];
		delete[] KnownWorld;
	}

}

// Floor division and its ceiling counterpart, right for negative numbers too.
static int FloorDiv( int a, int b ) { return (a >= 0) ? a / b : -((-a + b - 1) / b); }
static int CeilDiv( int a, int b ) { return -FloorDiv( -a, b ); }

void MapMaster::InitView( ) {
	if (width != 0) return; // its already been set somewhere
	width = g_iScreenW - 1;
	height = g_iScreenH - 1;
	cellxoff = g_iScreenW / 2;
	cellyoff = g_iScreenH / 2;

	// The 640x480 view (536x359 map) draws the rows from 3 above to 2 below
	// the central cell, each from xlo to xhi cells sideways (rows lean, so the
	// range moves with the row). A larger view adds whole rows above and below
	// and whole cells at both ends of every row.
	static const int iLo[6] = { -5, -4, -4, -3, -2, -1 };
	static const int iHi[6] = {  1,  2,  2,  3,  4,  5 };
	int sw = g_iScreenW - 104, sh = g_iScreenH - 121;
	m_iExtraX = max( 0, CeilDiv( sw - 536, 2 * CELLX ) );
	m_iExtraY = max( 0, CeilDiv( sh - 359, 2 * CELLY ) );
	m_iRowsAbove = 3 + m_iExtraY;
	m_iRowsBelow = 2 + m_iExtraY;

	int iRows = m_iRowsAbove + m_iRowsBelow + 1;
	xlo = new int [iRows];
	xhi = new int [iRows];
	int iSpan = 0, iFar = 0;
	for (int j=0; j<iRows; j++) {
		int dy = j - m_iRowsAbove;
		int d0 = min( max( dy, -3 ), 2 );
		// a row further down is drawn further left, so its cells start further right
		int iShift = (dy - d0) * CELLY;
		xlo[j] = iLo[d0+3] + FloorDiv( iShift, CELLX ) - m_iExtraX;
		xhi[j] = iHi[d0+3] + CeilDiv( iShift, CELLX ) + m_iExtraX;
		iSpan = max( iSpan, xhi[j] - xlo[j] );
		iFar = max( iFar, max( -xlo[j], xhi[j] ) );
	}
	// CellLight holds xrange*2+1 cells per row, and the cells drawn and the
	// ones kept in memory around the centre reach xrange cells sideways
	xrange = max( max( (iSpan + 1) / 2, iFar - 2 ), 3 + m_iExtraX + m_iExtraY );
	yrange = max( m_iRowsAbove, m_iRowsBelow );

	xbot = new int [ yrange * 2 + 1 ];
	xtop = new int [ yrange * 2 + 1 ];
	for (int i=0; i<yrange*2+1; i++) xbot[i] = xtop[i] = 0;
	CellLight = new cellstruct * [ xrange * 2 + 1 ];
	for (int ic=0; ic<xrange*2+1; ic++) CellLight[ic] = new cellstruct [ yrange * 2 + 1 ];
}

void MapMaster::FreeView() {
	delete [] xlo;  xlo = NULL;
	delete [] xhi;  xhi = NULL;
	delete [] xbot;  xbot = NULL;
	delete [] xtop;  xtop = NULL;
	if (CellLight != NULL) {
		for (int ic=0; ic<xrange*2+1; ic++) delete [] CellLight[ic];
		delete [] CellLight;
		CellLight = NULL;
	}
}

void MapMaster::ResizeView() {
	FreeView();
	width = 0;
	InitView();
}

bool MapMaster::ViewInMemory( const CPoint &ptCell ) const {
	int x = ptCell.x - tx, y = ptCell.y - ty;
	if (x < 0) x += worldcellx;
	if (x >= worldcellx) x -= worldcellx;
	if (y < 0) y += worldcelly;
	if (y >= worldcelly) y -= worldcelly;
	// the same margins UpdateOHList asks for before it has the cells reloaded
	return x >= xrange + 4 && x <= wide - (xrange + 6) && y >= yrange + 3 && y <= high - (yrange + 3);
}


// iterators
/*
void MapMaster::First() {
	whichx = whichy = 0;
	cellarray[0][0].celllist.First();
}
*/

POSITION MapMaster::GetHeadPosition() {
	whichx = whichy = 0;
	return cellarray[0][0].celllist.GetHeadPosition();
}

ObjectHolder *MapMaster::GetNext( POSITION &POS ) {
	POSITION POSCELL = POS;
	ObjectHolder *pOH = cellarray[whichx][whichy].celllist.GetNext( POSCELL );
	if (POSCELL == NULL) {
		whichx++;
		if (whichx == wide) {
			whichx = 0;  whichy++;
		}
		if (whichy == high) POS = NULL;
		else POS = cellarray[whichx][whichy].celllist.GetHeadPosition();
	} else POS = POSCELL;

	return pOH;
}

/*
const MapMaster &MapMaster::operator++(int x) {
	cellarray[whichx][whichy].celllist++;
	return *this;
}

int MapMaster::operator !() {
	if (!cellarray[whichx][whichy].celllist) return 1;

	while (1) {
		whichx++;
		if (whichx == wide) {
			whichx=0;  whichy++;
		}
		if (whichy == high) return 0;
		cellarray[whichx][whichy].celllist.First();
		if (!cellarray[whichx][whichy].celllist) return 1;
	}
}

ObjectHolder *MapMaster::operator () () {
   return cellarray[whichx][whichy].celllist();
}
*/

int MapMaster::In( CPoint &pos ) {
   CPoint newcell = SetCell( pos );
   whichx = newcell.x - tx;
   whichy = newcell.y - ty;
   if (whichx < 0) whichx += worldcellx;
   if (whichy < 0) whichy += worldcelly;
   if (whichx >= wide || whichy >= high) return 0;
   if (whichx < 0 || whichy < 0) return 0;
   else return 1;
}

int MapMaster::InsertPoint( CPoint3D &newpos, ObjectHolder *oh, 
					   CObList &Ignore, int iIgnoreTraps ) {
	// all this does now is set whichx & whichy
	if ( !In( newpos ) ) return 0;
	//if (cellarray[whichx][whichy].celllist.Find( oh )) return 1;
	ObjectHolder *pCrashHolder;
	//int iOK = 0;

	// set up some variables if it's gonna be a fight
	// usually means we're on a boat
	#define iMaxTurns 15
	//int iMaxTurns = 5;
	int iMajorTurn = 2;
	int iMinorTurn = 1;
	int i = 1;
	int iDist;

	// using this boolean is faster than doing the dereferrencing 
	//   and logical comparison each time
	bool bIsPlayer = oh->Type() == PLAYER;
	Player *pPlayer = NULL;
	CPoint3D oldPos = newpos;//oh->pos;

	int iStartOffset = 1;
	int iStepsPerSide = 1;
	int iSideCnt = -1, iSide = 0;
	int iReset = 1;
	while (pCrashHolder = GetCollisionPartner( (*oh)(), newpos, Ignore, iIgnoreTraps, 1 ) ) {
		if (pCrashHolder->Type() == TRAVERSABLE && oh->Type() != TRAVERSABLE) {
			Traversable *pTraversable = (Traversable *) (pCrashHolder->ob);
			if (!GetCollisionPartner ((*oh)(), newpos, Ignore, 0, pTraversable->m_Traversing ) ) {
				pCrashHolder->ob->WalkUpon( newpos, oh->ob );
				In( newpos ); // have to reset whichx, whichy
				break;
			}
		}
		if (bIsPlayer) {
			// gotta keep trying
			// this algorithm though not very obvious searches in an
			//    outward growing spiral of right hand turns
			if (!pPlayer) {
				// he's not going anywhere, initialize him just once
				pPlayer = (Player *) (*oh)();
				iDist = pPlayer->m_iRadius;
				if (pPlayer->PType() == DRAGON) return 0; // dragon will walk thru walls w/o this :(
				if (pPlayer->m_iHidden == -1) return 0; // riding or hiding
				//iMaxTurns = 15;
			}

			iSideCnt++;
			if (iSideCnt == iStepsPerSide-1 && !iReset) {
				iSideCnt = 0;
				iSide++;
				if (iSide == 4) iSide = 0;
				if (!iSideCnt && !iSide) iReset = 1;
			}

			if (iReset) { // first step
				newpos = oldPos + CPoint(iDist * iStartOffset, iDist * iStartOffset );
				iStepsPerSide += 2;
				iStartOffset++;
				iSideCnt = -1;
				iReset = 0;
				if (iStepsPerSide > 50) break;
			} else {
				if (iSide == 0) {
					newpos.x -= iDist;
				} else if (iSide == 1) {
					newpos.y -= iDist;
				} else if (iSide == 2) {
					newpos.x += iDist;
				} else {
					newpos.y += iDist;
				}
			}
 			oh->pos = pPlayer->pos = newpos;
			continue;
		}
		else return 0;
	/*
      if (i <= iMinorTurn) {
        if (iMinorTurn % 2) newpos.x -= iDist;
        else newpos.y += iDist;
      }
      else {
        if (iMinorTurn % 2) newpos.y -= iDist;
        else newpos.x += iDist;
      }
      if (i == iMajorTurn) {
          // give up yet?
        if (iMinorTurn++ > iMaxTurns) {
          newpos = oldPos;
          oh->pos = pPlayer->pos = newpos;
          In (newpos);
          break;
        };
        iMajorTurn = iMinorTurn << 1;
        i = 1;
      }
      else i++;
      oh->pos = pPlayer->pos = newpos;
	  */

/*	if ( pCrashHolder=GetCollisionPartner( (*oh)(), newpos, Ignore, iIgnoreTraps, 1 ) ) {
		int iOK = 0;
/*		if (pCrashHolder->Type() == TRAVERSABLE && oh->Type() == TRAVERSABLE) {
			iOK = iOK;
		}* /
		if (pCrashHolder->Type() == TRAVERSABLE && oh->Type() != TRAVERSABLE) {
			Traversable *pTraversable = (Traversable *) (pCrashHolder->ob);
			//Ignore.AddHead( pTraversable );
			if ( !GetCollisionPartner( (*oh)(), newpos, Ignore, 0, pTraversable->m_Traversing ) ) {
				iOK = 1;
				pCrashHolder->ob->WalkUpon( newpos, oh->ob );
				In( newpos ); // have to reset whichx, whichy
			}
		}
		if (!iOK) {
			if (oh->Type() == PLAYER) {
				// gotta keep trying
				newpos.x += 5;
				Player *pPlayer = (Player *) (*oh)();
				oh->pos = pPlayer->pos = newpos;
				InsertPoint( newpos, oh, Ignore, iIgnoreTraps );
//				InsertPoint( newpos, oh, Ignore, iIgnoreTraps) ;
				return 1;
			}
			return 0;
		}*/
	}
	//oh->pos = newpos;
	// remaster: a player pushed aside by the spiral above can end up in another cell, but whichx and
	// whichy still named the first one; listed there, it was skipped when its land was saved
	// (MapCell::MapToLand checks the position) and vanished from the game
	if (pPlayer != NULL && !In( newpos )) {  // pushed off the map: back where it was asked
		newpos = oldPos;
		oh->pos = pPlayer->pos = newpos;
		In( newpos );
	}
  int iCellX = whichx + tx, iCellY = whichy + ty;
  if (iCellX >= worldcellx) iCellX -= worldcellx;
  if (iCellY >= worldcelly) iCellY -= worldcelly;
	/*
	// for debug, lets check all the cells
	for (int i=0; i<wide; i++) {
		for (int j=0; j<high; j++) {
			if (cellarray[i][j].celllist.Find( oh )) {
				// eep!
				continue;
			}
		}
	}
	*/
  if (!cellarray[whichx][whichy].celllist.Find( oh ))
    cellarray[whichx][whichy].celllist.Insert( oh, iCellX, iCellY );
  return 1;
}

int MapMaster::Insert( CPoint3D &newpos, ObjectHolder *pOH, 
				  CObList &Ignore, int iIgnoreTraps ) {
	// map it back to the world
	UpdatePos( newpos );

	// get object
	Object *pObj = (*pOH)();

	if ( pObj->Images <= 1 && 
		(pObj->obstacle==NULL || (pObj->obstacle!=NULL && pObj->obstacle->obstacle!=2)) 
		&& pObj->m_iIsRemoveable != -1 ) {
		if (!InsertPoint( newpos, pOH, Ignore, iIgnoreTraps )) return 0;
		pOH->m_ptSplitBR = CPoint( whichx, whichy );
	} else {
		if (pObj->Type() == WALL) {
			CPoint3D cellpos(newpos.x, newpos.y, 0);
			UpdatePos( cellpos );
			cellpos = SetCell( CPoint(cellpos.x, cellpos.y) );
			cellpos.x *= CELLX;
			cellpos.y *= CELLY;

			Wall *pWall = (Wall *) pObj;
			WallType wt = pWall->GetWallType();
			if ( wt == FRONT) {
				newpos.x = cellpos.x + CELLXHALF;
				newpos.y = cellpos.y;
			} else if (wt == SIDE) {
				newpos.x = cellpos.x;
				newpos.y = cellpos.y + CELLYHALF;
			} else if (wt == PEG) {
				newpos.x = cellpos.x ;
				newpos.y = cellpos.y ;
			} else if (wt == TILE) {
				newpos.x = cellpos.x;
				newpos.y = cellpos.y;
				newpos.z = 45;
			}
		}

		int iInsert = 1;

		//if (pObj->GetSpecialName() == CString("BookCase")) {
			In( newpos );
			if ((whichx==29 || whichx==28) && whichy==23) {
				pObj = pObj;
			}
		//}

		if (!InsertPoint( newpos, pOH, Ignore, iIgnoreTraps )) return 0;

		// get obstacle bitmap
		Image &im = *(pObj->obstacle);
		// there are 4 corners to check
		Ignore.AddHead( pObj );
		CPoint3D ptTL = newpos + im.GetObstacleRect().TopLeft();
		int iInsert1 = InsertPoint( ptTL, pOH, Ignore, iIgnoreTraps );
		pOH->m_ptSplitTL = CPoint( whichx, whichy );
		iInsert &= iInsert1;

		CPoint3D ptBL = newpos + CPoint( im.GetObstacleRect().left, im.GetObstacleRect().bottom );
		int iInsert2 = InsertPoint( ptBL, pOH, Ignore, iIgnoreTraps );
		pOH->m_ptSplitBL = CPoint( whichx, whichy );
		iInsert &= iInsert2;

		CPoint3D ptTR = newpos + CPoint( im.GetObstacleRect().right, im.GetObstacleRect().top );
		int iInsert3 = InsertPoint( ptTR, pOH, Ignore, iIgnoreTraps );
		pOH->m_ptSplitTR = CPoint( whichx, whichy );
		iInsert &= iInsert3;

		CPoint3D ptBR = newpos + CPoint( im.GetObstacleRect().right, im.GetObstacleRect().bottom );
		int iInsert4 = InsertPoint( ptBR, pOH, Ignore, iIgnoreTraps );
		pOH->m_ptSplitBR = CPoint( whichx, whichy );
		iInsert &= iInsert4;

		if (!iInsert) {
			Remove( newpos, pOH );
			return 0; // one of them did not insert
		}

	}

	// players should have images at this point
	if (pObj->Type() == PLAYER) {
		((Player *) pObj)->TryLoadTestImages("", 1 );
	}

	// for those few objects that need to know where they are
	pOH->pos = newpos;
	In( newpos );
	(*pOH)()->AddToMap( CPoint( whichx, whichy ), newpos ); 

	// see if its a wall... if so, treat it special
	if (pObj->Type() == WALL && In( newpos )) {
		Wall *pWall = (Wall *) pObj;
		if (pWall->GetWallType() == FRONT) 
			cellarray[whichx][whichy].m_pFrontWall = pOH;
		else if (pWall->GetWallType() == SIDE) 
			cellarray[whichx][whichy].m_pSideWall = pOH;
		else if (pWall->GetWallType() == PEG) 
			cellarray[whichx][whichy].m_pPeg = pOH;
	}

	// for those object which emit light
	AddLightSource( pOH, newpos );

	// make a list of objects which NPCs can fiddle with
	Object *pObject = (*pOH)();
	if (pObject->CanInteract() && !pObject->moveable && pObject->Type() != PLAYER) {
		POSITION POS = m_Switchables.Find( pOH );
		if (POS == NULL) 
			m_Switchables.AddHead( pOH );
	}

	return 1;
}

void MapMaster::AddLightSource( ObjectHolder *pOH, CPoint3D &pt ) {
	Object *pObject = (Object *) (*pOH)()->GetLightSource();

	if (pObject != NULL) {
		if ( !In( pt ) ) return;

		pObject->AddToMap( CPoint( whichx, whichy ), pt );
		POSITION POS = m_AllLights.Find( pOH );
		if (POS == NULL) 
			m_AllLights.AddHead( pOH );
	}
}

void MapMaster::ReSort( SortedOHList &ploh ) {
	int iCellX = whichx + tx, iCellY = whichy + ty;
	if (iCellX >= worldcellx) iCellX -= worldcellx;
	if (iCellY >= worldcelly) iCellY -= worldcelly;

	CObList pullout;
	POSITION POS = ploh.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = ploh.GetNext( POS );
		pullout.AddHead( pOH );
	}
	ploh.Clear();
	POS = pullout.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = (ObjectHolder *) ploh.GetNext( POS );
		ploh.Insert( pOH, iCellX, iCellY );
	}
}

int MapMaster::FindAndRemove( ObjectHolder *pOH ) {
	int iRemove = 0;
	for (int i=0; i<wide; i++) {
		for (int j=0; j<high; j++) {
			iRemove += cellarray[i][j].celllist.Remove( pOH );
			if (iRemove) {
				iRemove = iRemove;
			}
		}
	}

	// try land lists too
	if (!iRemove) {
		POSITION POS = loaded_land.GetHeadPosition();
		while (POS != NULL) {
			Land *pLand = (Land *) loaded_land.GetNext( POS );
			CObList &part = pLand->part;
			POSITION POS2 = part.GetHeadPosition(), POS3;
			while ((POS3=POS2) != NULL) {
				ObjectHolder *pOH2 = (ObjectHolder *) part.GetNext( POS2 );
				if (pOH2 == pOH) {
					part.RemoveAt( POS3 );
					iRemove = 1;
					//if (pOH->ob != NULL) pOH->ob->m_pHolder = NULL;
					//delete pOH->ob;
					//delete pOH;
				}
			}
		}
	}


	return iRemove;
}

int MapMaster::Remove( CPoint &oldpos, ObjectHolder *pOH ) {
	// get object
	Object *pObj = (*pOH)();
	int iRemove = 0;

	if (pObj == NULL) {
		iRemove = In( oldpos );
		if (iRemove) iRemove = cellarray[whichx][whichy].celllist.Remove( pOH );
	} else if (pObj->Images <= 1 && 
		(pObj->obstacle==NULL || (pObj->obstacle!=NULL && pObj->obstacle->obstacle!=2)) &&
		pObj->m_iIsRemoveable != -1  ) {
		iRemove = In( oldpos );
		if (iRemove) iRemove = cellarray[whichx][whichy].celllist.Remove( pOH );
		//if (iRemove) ReSort( cellarray[whichx][whichy].celllist );
	} else {
		iRemove = In( oldpos );
		if (iRemove) iRemove = cellarray[whichx][whichy].celllist.Remove( pOH );
		//if (iRemove) ReSort( cellarray[whichx][whichy].celllist );

		// get obstacle bitmap
		Image &im = *(pObj->obstacle);
		// there are 4 corners to check
		CPoint ptTL = oldpos + im.GetObstacleRect().TopLeft();
		int iRemove1 = In( ptTL );
		if (iRemove1) iRemove1 = cellarray[whichx][whichy].celllist.Remove( pOH );
		//if (iRemove1) ReSort( cellarray[whichx][whichy].celllist );
		iRemove |= iRemove1;

		CPoint ptBL = oldpos + CPoint( im.GetObstacleRect().left, im.GetObstacleRect().bottom );
		int iRemove2 = In( ptBL );
		if (iRemove2) iRemove2 = cellarray[whichx][whichy].celllist.Remove( pOH );
		//if (iRemove2) ReSort( cellarray[whichx][whichy].celllist );
		iRemove |= iRemove2;

		CPoint ptTR = oldpos + CPoint( im.GetObstacleRect().right, im.GetObstacleRect().top );
		int iRemove3 = In( ptTR );
		if (iRemove3) iRemove3 = cellarray[whichx][whichy].celllist.Remove( pOH );
		//if (iRemove3) ReSort( cellarray[whichx][whichy].celllist );
		iRemove |= iRemove3;

		CPoint ptBR = oldpos + CPoint( im.GetObstacleRect().right, im.GetObstacleRect().bottom );
		int iRemove4 = In( ptBR );
		if (iRemove4) iRemove4 = cellarray[whichx][whichy].celllist.Remove( pOH );
		//if (iRemove4) ReSort( cellarray[whichx][whichy].celllist );
		iRemove |= iRemove4;

		// clear these values
		pOH->m_ptSplitTL = CPoint( -1, -1 );
		pOH->m_ptSplitTR = CPoint( -1, -1 );
		pOH->m_ptSplitBL = CPoint( -1, -1 );
		pOH->m_ptSplitBR = CPoint( -1, -1 );
	}

	if (!iRemove) return 0; // none of them removed
	if (pObj == NULL) return 1;

	// see if its a wall... if so, treat it special
	if (pObj->Type() == WALL && In( oldpos )) {
		Wall *pWall = (Wall *) pObj;
		if (pWall->GetWallType() == FRONT) 
			cellarray[whichx][whichy].m_pFrontWall = NULL;
		else if (pWall->GetWallType() == SIDE) 
			cellarray[whichx][whichy].m_pSideWall = NULL;
		else if (pWall->GetWallType() == PEG) 
			cellarray[whichx][whichy].m_pPeg = NULL;
	}

	// for those object which emit light
	Object *pObject = (Object *) (*pOH)()->GetLightSource();
	if (pObject != NULL) {
		POSITION POS = m_AllLights.Find( pOH );
		if (POS != NULL) 
			m_AllLights.RemoveAt( POS );
	}

	// make a list of objects which NPCs can fiddle with
	pObject = (*pOH)();
	if (pObject == NULL) {
		POSITION POS = m_Switchables.Find( pOH );
		if (POS != NULL) 
			m_Switchables.RemoveAt( POS );
	} else if (pObject->CanInteract() && !pObject->moveable && pObject->Type() != PLAYER) {
		POSITION POS = m_Switchables.Find( pOH );
		if (POS != NULL) 
			m_Switchables.RemoveAt( POS );
	}

	return 1;
}

int MapMaster::IsInCell( ObjectHolder *pOH, const CPoint &ptCell) {
	// get object
	Object *pObj = (*pOH)();
	if (pObj == NULL) return 0;
	int iFound = 0;

	if ( pObj->Images <= 1 && pObj->m_iIsRemoveable != -1  ) {
		In( pOH->pos );
		iFound = (whichx == ptCell.x && whichy == ptCell.y);
	} else {
		In( pOH->pos );
		iFound |= (whichx == ptCell.x && whichy == ptCell.y);

		// get obstacle bitmap
		Image &im = *(pObj->obstacle);
		// there are 4 corners to check
		CPoint ptTL = pOH->pos + im.GetObstacleRect().TopLeft();
		In( ptTL );
		iFound |= (whichx == ptCell.x && whichy == ptCell.y);

		CPoint ptBL = pOH->pos + CPoint( im.GetObstacleRect().left, im.GetObstacleRect().bottom );
		In( ptBL );
		iFound |= (whichx == ptCell.x && whichy == ptCell.y);

		CPoint ptTR = pOH->pos + CPoint( im.GetObstacleRect().right, im.GetObstacleRect().top );
		In( ptTR );
		iFound |= (whichx == ptCell.x && whichy == ptCell.y);

		CPoint ptBR = pOH->pos + CPoint( im.GetObstacleRect().right, im.GetObstacleRect().bottom );
		In( ptBR );
		iFound |= (whichx == ptCell.x && whichy == ptCell.y);
	}

	return iFound;
}


int MapMaster::UpdateCell( CPoint3D &oldpos, const CPoint3D &newpos, ObjectHolder *oh, CObList *pIgnore ) {
	Remove( oldpos, oh );
	CPoint3D ptNew( newpos );
	UpdatePos( ptNew );
	if (pIgnore == NULL) {
		CObList Ignore;
		if ( Insert( ptNew, oh, Ignore, 1 ) ) {
			// this updates player's position through reference
			oldpos = ptNew;
			return 1;
		} else return 0;
	} else {
		if ( Insert( ptNew, oh, *pIgnore, 1 ) ) {
			// this updates player's position through reference
			oldpos = ptNew;
			return 1;
		} else return 0;
	}
}

int MapMaster::InPrevious( CPoint &pos ) {
   CPoint newcell = SetCell( pos );
   whichx = newcell.x - tx_prev;
   whichy = newcell.y - ty_prev;
   if (whichx < 0) whichx += worldcellx;
   if (whichy < 0) whichy += worldcelly;
   if (whichx >= wide || whichy >= high) return 0;
   else return 1;
}

void MapMaster::RemovePrev( CPoint &oldpos, ObjectHolder *oh ) {
   if ( InPrevious( oldpos ) ) { 
   /*
      if (!cellarray[whichx][whichy].celllist.Find( oh ) ) {
	 char msg[80];
	 sprintf(msg, "%d, %d not in w %d %d", oh->pos.x(), oh->pos.y(), whichx, whichy);
	 message( msg );
	 for (int i=0; i<wide; i++) 
	    for (int j=0; j<high; j++) 
	       if (cellarray[i][j].celllist.Find( oh )) {
		  sprintf(msg, "is in %d %d", i, j );
		  message( msg );
	       }
      }
   */
      cellarray[whichx][whichy].celllist.Remove( oh );
   }
}

int MapMaster::UpdateCellPrev( CPoint3D &pos, ObjectHolder *oh ) {
	RemovePrev( pos, oh );
	CObList Ignore;
	if ( Insert( pos, oh, Ignore ) ) {
		return 1;
	} else return 0;
}


void MapMaster::Clear() {
	for (int i=0; i<wide; i++) {
		for (int j=0; j<high; j++) {
			SortedOHList &ploh = cellarray[i][j].inherent;
			POSITION POS = ploh.GetHeadPosition();
			while (POS != NULL) {
				ObjectHolder *pOH = ploh.GetNext( POS );
				cellarray[i][j].celllist.Remove( pOH );
			}
			ploh.Delete_Entries();
			ploh.Clear();
			SortedOHList plcpy = cellarray[i][j].celllist;
			SortedOHList &ploh2 = cellarray[i][j].celllist;
			POS = plcpy.GetHeadPosition();
			while (POS != NULL) {
				ObjectHolder *pOH = plcpy.GetNext( POS );
				ObjectType ot = pOH->Type();
				ploh2.Remove( pOH );
/*
				if (ot != MEMBER && ot != GROUP && ot != PLAYER) {
					delete plcpy();
				}   
				if ( !LocalList.Find( plcpy() ) ) {
					//delete plcpy();
				}
*/
			}
		}
	}
}
   
   
void MapMaster::Remap() {
	// scan the list of cells
	for (int i=0; i<wide; i++) {
		for (int j=0; j<high; j++) {
			SortedOHList &ploh = cellarray[i][j].celllist;

			// scan celllist
			POSITION POS = ploh.GetHeadPosition();
			while (POS != NULL) {
				ObjectHolder *pOH = ploh.GetNext( POS );
				CPoint cel = SetCell( pOH->pos );
				if (cel.x!=i+tx || cel.y!=j+ty) { // object is in wrong cell
					ploh.Remove( pOH );
					cellarray[cel.x-tx][cel.y-ty].celllist.Insert( pOH, cel.x, cel.y );
				}
			} // through scanning celllist
		}
	}

	//Reset();
}

void MapMaster::Remove( ObjectHolder *oh, int amount ) {
	Object *obj = (Object *) (*oh)();

	CPoint cel = SetCell( oh->pos );
	int cx = cel.x - tx;
	int cy = cel.y - ty;
	if (cx < 0) cx += worldcellx;
	if (cx >= worldcellx) cx -= worldcellx;
	if (cy < 0) cy += worldcelly;
	if (cy >= worldcelly) cy -= worldcelly;

	SortedOHList &ploh = cellarray[cx][cy].celllist;

}
      
CPoint MapMaster::SetCell( const CPoint &p ) {
	int j = ( p.y ) / CELLY;
	int i = ( p.x ) / CELLX;
	return CPoint( i, j ) ;
}

CPoint MapMaster::CelltoMap( const CPoint &p ) {
	return CPoint( p.x * CELLX + CELLXHALF, p.y * CELLY + CELLYHALF );
}

CPoint SetCell( CPoint &p ) {
	int j = ( p.y ) / CELLY;
	int i = ( p.x ) / CELLX;
	return CPoint( i, j ) ;
}


#define REMOVE 0
#define ADD 1

void MapMaster::UpdatePos(CPoint3D &pos) {
	if (pos.x >= worldx) pos.x -= worldx;
	if (pos.x < 0) pos.x += worldx;
	if (pos.y >= worldy) pos.y -= worldy;
	if (pos.y < 0) pos.y += worldy;
}

CPoint3D &MapMaster::Offset(const CPoint3D &from, const CPoint3D &to) {
	long int &x = m_ptTemp.x = to.x - from.x;
	long int &y = m_ptTemp.y = to.y - from.y;
	m_ptTemp.z = to.z - from.z;

	if (x >= halfworldx) x -= worldx;
	if (y >= halfworldy) y -= worldy;
	if (x < -halfworldx) x += worldx;
	if (y < -halfworldy) y += worldy;
   
	return m_ptTemp;
}

CPoint3D &MapMaster::Offset(const CPoint3D &from, ObjectHolder *pOH) {
	long int &x = m_ptTemp.x = pOH->pos.x - from.x;
	long int &y = m_ptTemp.y = pOH->pos.y - from.y;
	m_ptTemp.z = pOH->pos.z - from.z;

	if (x >= halfworldx) x -= worldx;
	if (y >= halfworldy) y -= worldy;
	if (x < -halfworldx) x += worldx;
	if (y < -halfworldy) y += worldy;
   
	if (pOH->ob) {
		Image &im = *(pOH->ob->obstacle);
		CRect rc( im.GetObstacleRect() );

		if (x > 0) {
			x += rc.left;
			if (x < 0) x = 0;
		} else if (x < 0) {
			x += rc.right;
			if (x > 0) x = 0;
		}

		if (y > 0) {
			y += rc.top;
			if (y < 0) y = 0;
		} else if (y < 0) {
			y += rc.bottom;
			if (y > 0) y = 0;
		}
	}

	return m_ptTemp;

}

CPoint &MapMaster::CellOffset(const CPoint &from, const CPoint &to) {
	long int &x = m_ptTemp.x = to.x - from.x;
	long int &y = m_ptTemp.y = to.y - from.y;

	if (x >= halfworldcellx) x -= worldcellx;
	if (y >= halfworldcelly) y -= worldcelly;
	if (x < -halfworldcellx) x += worldcellx;
	if (y < -halfworldcelly) y += worldcelly;
   
	return m_ptTemp;
}

int MapMaster::WithinRange( CPoint pt1, CPoint pt2, const CRect &r1 ) {
	CPoint3D ptOffset = Offset( CPoint3D(pt1.x, pt1.y, 0), CPoint3D(pt2.x, pt2.y, 0 )) ;

	// see if its in range
	if (r1.PtInRect( ptOffset )) return 1;
	else return 0;

}

int MapMaster::WithinRangeScreen( CPoint pt1, CPoint pt2, CRect r1) {
	CPoint3D ptOffset = Offset( CPoint3D(pt1.x, pt1.y, 0), CPoint3D(pt2.x, pt2.y, 0 ) ) ;

	// for screen, map the x coordinate over
	ptOffset.x -= ptOffset.y;

	// see if its in range
	r1.NormalizeRect();
	if (r1.PtInRect( ptOffset )) return 1;
	else return 0;

}

void MapMaster::MapToWorld( CRect &rect ) {
	if (rect.left < 0) rect.left += worldcellx;
	if (rect.right > worldcellx) rect.right -= worldcellx;
	if (rect.top < 0) rect.top += worldcelly;
	if (rect.bottom > worldcelly) rect.bottom -= worldcelly;
}

void MapMaster::MapToWorld( CPoint &pt ) {
	if (pt.x < 0) pt.x += worldcellx;
	if (pt.x >= worldcellx) pt.x -= worldcellx;
	if (pt.y < 0) pt.y += worldcelly;
	if (pt.y >= worldcelly) pt.y -= worldcelly;
}

void MapMaster::ConstructCRects( const CRect &r01, const CRect &r02,
								CRect *r1, CRect *r2 ){
	// see if r2 lies inside r1... because of world flipping-over,
	// each rect has to be converted into four rects, and all rects
	// compared.
	int i, a;
	for (i=0; i<4; i++) {
		r1[i] = r01;
		r2[i] = r02;
	}
	if (r01.left > r01.right) {
		r1[0].left -= worldcellx;
		r1[1].left -= worldcellx;
		r1[2].right += worldcellx;
		r1[3].right += worldcellx;
	} 
	if (r01.top > r01.bottom) {
		r1[0].top -= worldcelly;
		r1[1].bottom += worldcelly;
		r1[2].top -= worldcelly;
		r1[3].bottom += worldcelly;
	}
	if (r02.left > r02.right) {
		r2[0].left -= worldcellx;
		r2[1].left -= worldcellx;
		r2[2].right += worldcellx;
		r2[3].right += worldcellx;
	} 
	if (r02.top > r02.bottom) {
		r2[0].top -= worldcelly;
		r2[1].bottom += worldcelly;
		r2[2].top -= worldcelly;
		r2[3].bottom += worldcelly;
	}

	// swap top and bottom
	for (i=0; i<4; i++) {
		a=r1[i].top;  r1[i].top = r1[i].bottom;  r1[i].bottom = a;
		a=r2[i].top;  r2[i].top = r2[i].bottom;  r2[i].bottom = a;
	}
}

int MapMaster::In( const CRect &r01, const CRect &r02 ) {
	// see if r2 is in r1
	CRect r1[4], r2[4];
	ConstructCRects( r01, r02, r1, r2 );
	for (int i=0; i<4; i++) {
		r1[i].NormalizeRect();
		r2[i].NormalizeRect();
	}

	// now, do any of the r2's lie in any of the r1's
	int in = 0;
	for (i=0; i<4; i++) {
		for (int j=0; j<4; j++) {
			if (r1[i].PtInRect( r2[j].TopLeft() ) && 
				r1[i].PtInRect( r2[j].BottomRight() ) ) in = 1;
		}
	}

	return in;
}

int MapMaster::Intersect( const CRect &r01, const CRect &r02 ) {
	CRect r1[4], r2[4];
	ConstructCRects( r01, r02, r1, r2 );

	// now, do any of the r2's lie in any of the r1's
	int intersect = 0;
	for (int i=0; i<4; i++) {
		for (int j=0; j<4; j++) {
			int sub_i = 1;
			if (r1[i].bottom > r2[j].top) sub_i = 0;
			if (r1[i].top < r2[j].bottom) sub_i = 0;
			if (r1[i].left > r2[j].right) sub_i = 0;
			if (r1[i].right < r2[j].left) sub_i = 0;
			if (sub_i) intersect = 1;
			//if (r1[i].IntersectRect( &r1[i], &r2[i] ) ) intersect = 1;
		}
	}

	return intersect;
}


long int MapMaster::sqrdist(const CPoint &from, const CPoint &to) {
	long int x = to.x - from.x;
	long int y = to.y - from.y;

	if (x >= halfworldx) x -= worldx;
	if (y >= halfworldy) y -= worldy;
	if (x < -halfworldx) x += worldx;
	if (y < -halfworldy) y += worldy;
   
	return x*x + y*y;
}

long int MapMaster::sqrdist_visual(const CPoint &from, const CPoint &to) {
	long int x = to.x - from.x;
	long int y = to.y - from.y;

	if (x >= halfworldx) x -= worldx;
	if (y >= halfworldy) y -= worldy;
	if (x < -halfworldx) x += worldx;
	if (y < -halfworldy) y += worldy;
   
	return x*x + (y*y)/2;
}


int GroupCheck( Group &g, Player *pl, CPoint &pos) {
	int collide = 0;
	/*
	for (g.First(); !g; g++) {
		if (g()->Type() == PLAYER) {
			Player *pl2 = (Player *) g();
			//if (pl2 != pl) 
			//   if (sqrdist( pos, pl2->pos ) < 9) collide++;
		} else if (g()->Type() == GROUP) {
			Group *gr2 = (Group *) g();
			collide += GroupCheck( *gr2, pl, pos );
		}
	}
	*/
	return collide;
}

int MapMaster::RelativeCell( CPoint &newpt, const CPoint &inpt ) {
	newpt = CPoint( inpt.x - tx, inpt.y - ty );
	if (newpt.x < 0) newpt.x += worldcellx;
	if (newpt.x >= worldcellx) newpt.x -= worldcellx;
	if (newpt.y < 0) newpt.y += worldcelly;
	if (newpt.y >= worldcelly) newpt.y -= worldcelly;
	if (newpt.x < 0 || newpt.x >= wide || newpt.y < 0 || newpt.y >=high) return 0;
	return 1;
}

int MapMaster::IsFrontWall( const CPoint &pos ) {
	return IsWallType( pos, FRONT );
}

int MapMaster::IsSideWall( const CPoint &pos ) {
	return IsWallType( pos, SIDE );
}

int MapMaster::IsWallType( const CPoint &pos, const int &iWallType) {
	CPoint p = pos;
	CPoint c = SetCell( pos );
	if (!RelativeCell( c, c )) return 0;

	return (cellarray[c.x][c.y].IsWallType( iWallType ) == NULL) ? 0 : 1;
}

ObjectHolder * MapCell::IsWallType( const int &iWallType) {

	SortedOHList &ploh = celllist;

	switch( iWallType ) {
	case FRONT:
		return m_pFrontWall;
	case SIDE:
		return m_pSideWall;
	case PEG:
		return m_pPeg;
	}

	return NULL;
	
	/*
	POSITION POS = ploh.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *oh = ploh.GetNext( POS );
		if (oh->Type() == WALL ) {
			Wall *wall = (Wall *) (*oh)();
			if (wall->GetWallType() == iWallType) return oh;
		}
	}
	*/
	
	return NULL;
}

/*
int MapMaster::Collision(Object *ob1, const CPoint3D &pos, Object *ob_excluded) {
	CPoint3D newpos = pos;
	UpdatePos( newpos );
	CPoint c = SetCell( CPoint(newpos.x, newpos.y) );

	if (!RelativeCell( c, c )) return 1;
	int cx = c.x;
	int cy = c.y;

	// can't walk on water
	if (cellarray[cx][cy].WhichImage() == MapCell::WATER && !(ob1->m_cWhere & WATER_OBJECT) )
		return 1;

	if (cellarray[cx][cy].WhichImage() == MapCell::HEAVY_MOUNTAIN) return 1;  

	int collide = 0;
	int xlo = (cx-1 < 0) ? 0 : cx-1;
	if (xlo >= wide) return 2;
	int xhi = (cx+1 > wide-1) ? wide-1 : cx+1;
	if (xhi < 0) return 2;
	int ylo = (cy-1 < 0) ? 0 : cy-1;
	if (ylo >= high) return 2;
	int yhi = (cy+1 > high-1) ? high-1 : cy+1;
	if (yhi < 0) return 2;
	for (int i=xlo; i<=xhi; i++) {
		for (int j=ylo; j<=yhi; j++) {
			// just look 1 extra in each direction
			SortedOHList &ploh = cellarray[i][j].celllist;
   
			for (ploh.First(); !ploh; ploh++) {
				ObjectHolder *oh = ploh();
				if (oh->pos.z != pos.z) continue;
				if ( (*oh)()->Images > 1 ) {
					CPoint offset = Offset( oh->pos, pos );
					CPoint3D p3D( offset.x, offset.y, oh->pos.z - pos.z);
					// let them pass thru index number 1
					int index = (*oh)()->obstacle->in( p3D );
					if (index > 2) collide |= index;
					if (index == 2 && ob1 != NULL && ob1->Type() == PLAYER) {
						// Player walking on Caltrop
						Player *pPlayer = (Player *) ob1;
						pPlayer->Hit( 1 );
					}
				} else if ( oh->Type() == PLAYER ) {
					Player *pl2 = (Player *) (*oh)();
					if ((pl2 != ob1) && (pl2 != ob_excluded)) { 
						if (ob1 != NULL && ob1->Type() == PLAYER) {
							Player *pl1 = (Player *) ob1;
							int iDistSqr = ( pl1->m_iRadius + pl2->m_iRadius );
							iDistSqr *= iDistSqr;
							if (sqrdist( pos, pl2->pos ) < iDistSqr) collide++;
						}
					}
				}
				if (collide) return collide;
			}
*/

/* Note... don't have to check inherent seperately, b/c they are moved
   into the cellist when loaded

			// got to check the inherent squares too
			SortedOHList &ploh2 = cellarray[i][j].inherent;
   
			for (ploh2.First(); !ploh2; ploh2++) {
				if ((*ploh2())()->image->obstacle)
				collide |= (*ploh2())()->image->in( ploh2()->pos,
				int(pos.x()), int(pos.y()), 0, 1);
			}
*/
/*
		}
	}

	return collide;
}
*/


ObjectHolder * MapMaster::GetCollisionPartner(Object *ob1, const CPoint3D &pos, 
											  CObList &Ignore, int iIgnoreTraps, int iInserting) {
	CPoint3D newpos = pos;
	UpdatePos( newpos );
	CPoint c = SetCell( newpos );

	if (!RelativeCell( c, c )) return pCrashHolder;
	long &cx = c.x;
	long &cy = c.y;
	MapCell &cell = cellarray[cx][cy];

	Player *pPlayer = NULL;

	if (ob1 != NULL && ob1->Type() == PLAYER) 
		pPlayer = (Player *) ob1;

	if (pPlayer && pPlayer->m_iHidden == -1) return NULL; // riding or hiding

	Dragon *pDragon = NULL;
	if (pPlayer != NULL && 
		pPlayer->m_pDriving && 
		pPlayer->m_pDriving->Type() == PLAYER) 
		pDragon = (Dragon *) pPlayer->m_pDriving;

	if (pPlayer != NULL && 
		pPlayer->PType() == DRAGON) 
		pDragon = (Dragon *) pPlayer;

	// can't walk on water
	int iOnWater = 0;
	const int &iWhichImage = cell.WhichImage();
	int iWaterImage = ( iWhichImage == MapCell::WATER || iWhichImage == MapCell::LAVA );
	if (ob1!=NULL && iWaterImage && !((ob1->m_cWhere & WATER_OBJECT) | (iIgnoreTraps & WATER_OBJECT)) )
		iOnWater = 1;

	if (!iWaterImage && ob1!=NULL && ob1->m_cWhere == WATER_OBJECT) return pCrashHolder;
	
	int iWall = ( ob1!= NULL && ob1->Type() == WALL) ? 1 : 0;

	if ((iWhichImage == MapCell::HEAVY_MOUNTAIN || 
		iWhichImage == MapCell::LIGHT_MOUNTAIN ||
		iWhichImage == MapCell::ICE_MOUNTAIN ||
		iWhichImage == MapCell::SAND_MOUNTAIN ||
		iWhichImage == MapCell::FIRE_MOUNTAIN) && !iWall) 
		return pCrashHolder; 
	
	if (iWhichImage == MapCell::CAVE && pPlayer != NULL) return pCrashHolder; 
	//if (iWhichImage == MapCell::LAVA && pPlayer != NULL) return pCrashHolder; 
	if (iWhichImage == MapCell::SPACE && pPlayer != NULL) return pCrashHolder;  

	// can go anywhere... except thru mountains... this is the dragon
	if (pPlayer != NULL && (pPlayer->m_cWhere == ANYWHERE_OBJECT)) return NULL;

	ObjectHolder *pWalkable = NULL;
	SortedOHList &ploh = cellarray[cx][cy].celllist;
	POSITION POS = ploh.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = ploh.GetNext( POS );
		Object *pObj = (*pOH)();
		if (Ignore.Find( pObj )) continue;
		int collide = 0;

		if ( pObj->Images > 1 ) {
			// its an obstacle
			CPoint offset = Offset( pOH->pos, pos );
			CPoint3D p3D( offset.x, offset.y, 0);
			int iWhichX = pObj->m_iWhichImageX;
			int iWhichY = pObj->m_iWhichImageY;

			if (pOH->Type() == WALL) {
				Wall *pWall = (Wall *) (*pOH)();
				if (pWall->m_iIllusion) continue;
				if (pWall->m_iLockable >= 0 && pDragon) {
					iWhichX = 1;
				}
			}
#ifdef _DEBUG
			if (pOH->ob->IsKindOf( RUNTIME_CLASS( Caltrops ))) {
				pOH = pOH;
			}
#endif
			int index = (*pOH)()->obstacle->in( p3D, iWhichX, iWhichY );
			if (index == 3) {
				if (ob1!=NULL && ob1->m_cWhere != MISSILE_OBJECT) collide |= index;
			} else if (index == 2) { // walkable traps like caltrops and stairs
				if (pOH->Type() == TRAVERSABLE) {
#ifdef _DEBUG
					if (ob1 != NULL && ob1->Type() == TRAVERSABLE) {
						collide = collide;
					}
#endif
					if (iInserting) collide = 1;
				}
				if (iIgnoreTraps != LAND_OBJECT) {
					pWalkable = pOH;
				}
				iOnWater = 0; // bridges go over water
			} else collide |= index;
		} else if ( pOH->Type() == PLAYER ) {
			Player *pl2 = (Player *) (*pOH)();
			if (pl2->m_iHidden == -1) continue; // riding or hiding
			if (pl2->living < 1) continue; // dead carcasses don't block the way
			if (pl2 != ob1) { 
				if (ob1 != NULL && ob1->Type() == PLAYER) {
					Player *pl1 = (Player *) ob1;
					int iDistSqr = ( pl1->m_iRadius + pl2->m_iRadius );
					if (pl1->defender == pl2) iDistSqr *= 2; // combat don't have to be that close to defender
					if (pl1->control_player || pl2->control_player) iDistSqr = 1; // main players can get REAL close, but its not fair to trap enemy by walking on them
					iDistSqr *= iDistSqr;
					app_assert( pOH->pos == pl2->pos );
					if (sqrdist_visual( pos, pl2->pos ) < iDistSqr) collide++;
				} else { // could be a missile
					int iDistSqr = pl2->m_iRadius;
					iDistSqr *= iDistSqr * 2;  // easier for a missile to hit
					// target should get wider raius
					if (ob1 != NULL && ob1->Type() == FIRED_MISSILE) {
						FiredMissile *pFiredMissile = (FiredMissile *) ob1;
						if (pFiredMissile->m_iTargetNum == pl2->m_iPlayerNum) iDistSqr *= 15;
					}
					app_assert( pOH->pos == pl2->pos );
					if (sqrdist_visual( pos, pl2->pos ) < iDistSqr) collide++;
				}
			}
		} else if (pObj->Images == 1 && (*pOH)()->obstacle->obstacle==2) {
			CPoint offset = Offset( pOH->pos, pos );
			CPoint3D p3D( offset.x, offset.y, 0);

			collide |= (*pOH)()->obstacle->in( p3D, pObj->m_iWhichImageX, pObj->m_iWhichImageY );
		}
		if (collide && pPlayer != NULL && pPlayer->IsKindOf( RUNTIME_CLASS( Dragon ))) {
			collide = collide;
		}
		if (collide) return pOH;
	}

	// see if driving a ship
	if (pPlayer != NULL) {
		if (pPlayer->m_pDriving) {
			if (pPlayer->m_pDriving->Type() == TRAVERSABLE) { //ship
				Ship *pShip = (Ship *) pPlayer->m_pDriving;
				ObjectHolder *pOHShip = pShip->m_pHolder;

				Remove( pOHShip->pos, pOHShip );
				CObList &Ignore = pShip->GetObjects();
				CPoint3D ptShipPos( pos );
				ptShipPos -= (pPlayer->pos - pOHShip->pos);  ptShipPos.z = 0;
				CPoint3D ptShipOld = pOHShip->pos;
				int iSuccess = Insert( ptShipPos, pOHShip, Ignore );
				if (iSuccess) {
					Remove( ptShipPos, pOHShip );
				}
				// put it back
				Insert( ptShipOld, pOHShip, Ignore );

				if (!iSuccess) return pCrashHolder;
				else iOnWater = 0;
			} else if (pPlayer->m_pDriving->Type() == PLAYER) { //dragon
				/*
				Dragon *pDragon = (Dragon *) pPlayer->m_pDriving;
				ObjectHolder *pOHDragon = pDragon->m_pHolder;

				Remove( pOHDragon->pos, pOHDragon );
				CObList &Ignore = pDragon->m_pTraversable->GetObjects();

				CPoint3D ptDragonPos = pos - (pPlayer->pos - pOHDragon->pos);  ptDragonPos.z = 0;
				CPoint3D ptDragonOld = pOHDragon->pos;
				pDragon->pos = ptDragonPos;
				int iSuccess = Insert( ptDragonPos, pOHDragon, Ignore );
				if (iSuccess) {
					Remove( ptDragonPos, pOHDragon );
				}
				// put it back
				pDragon->pos = ptDragonOld;
				Insert( ptDragonOld, pOHDragon, Ignore );

				if (!iSuccess) return pCrashHolder;
				else iOnWater = 0;
				*/
			}
		}
	}
	// no other collision partners were found
	if (iOnWater) {
		if (ob1 != NULL) {
			if (ob1->Type() == FIRED_MISSILE) return NULL;
			if (ob1->Type() == USEABLE) {
				Useable *pUse = (Useable *) ob1;
				if (pUse->UType() == WEAPON) {
					Weapon *pWeap = (Weapon *) ob1;
					if (pWeap->WType() == MISSILE) return NULL;
				}
			}
		}
		return pCrashHolder;
	}

	return pWalkable;
}

ObjectHolder * MapMaster::GetCollisionPartner(Object *ob1, const CPoint3D &pos, 
											  CObList &Ignore, int iIgnoreTraps, SortedOHList &ploh) {

	ObjectHolder *pWalkable = NULL;
	POSITION POS = ploh.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = ploh.GetNext( POS );
		Object *pObj = (*pOH)();
		if (Ignore.Find( pObj )) continue;
		int collide = 0;

		if ( pObj->Images > 1 ) {
			// its an obstacle
			CPoint offset = Offset( pOH->pos, pos );
			CPoint3D p3D( offset.x, offset.y, 0);

			if (pOH->Type() == WALL) {
				Wall *pWall = (Wall *) (*pOH)();
				if (pWall->m_iIllusion) continue;
			}
			if (pOH->ob->IsKindOf( RUNTIME_CLASS( Caltrops ))) {
				pOH = pOH;
			}
			int index = (*pOH)()->obstacle->in( p3D, pObj->m_iWhichImageX, pObj->m_iWhichImageY );
			if (index == 3) {
				if (ob1!=NULL && ob1->m_cWhere != MISSILE_OBJECT) collide |= index;
			} else if (index == 2) { // walkable traps like caltrops and stairs
				if (iIgnoreTraps != LAND_OBJECT) pWalkable = pOH;
			} else collide |= index;
		} else if ( pOH->Type() == PLAYER ) {
			Player *pl2 = (Player *) (*pOH)();
			if (pl2->living < 1) continue; // dead carcasses don't block the way
			if (pl2 != ob1) { 
				if (ob1 != NULL && ob1->Type() == PLAYER) {
					Player *pl1 = (Player *) ob1;
					int iDistSqr = ( pl1->m_iRadius + pl2->m_iRadius );
					if (pl1->defender == pl2) iDistSqr *= 2; // combat don't have to be that close to defender
					if (pl1->control_player || pl2->control_player) iDistSqr = 1; // main players can get REAL close, but its not fair to trap enemy by walking on them
					iDistSqr *= iDistSqr;
					app_assert( pOH->pos == pl2->pos );
					if (sqrdist_visual( pos, pl2->pos ) < iDistSqr) collide++;
				} else { // could be a missile
					int iDistSqr = pl2->m_iRadius;
					iDistSqr *= iDistSqr * 2;  // easier for a missile to hit
					app_assert( pOH->pos == pl2->pos );
					if (sqrdist_visual( pos, pl2->pos ) < iDistSqr) collide++;
				}
			}
		}
		if (collide) return pOH;
	}

	return pWalkable;
}

int MapMaster::CellCollision(const CPoint &cell, const CPoint &ptCellFrom, int iClosed) {
	CPoint newcell = cell, pMapped;
	if (!RelativeCell( pMapped, newcell ) ) { // gets cell relative to top left
		// not in loaded reagion
		return 1;
	}
	CPoint oldcell = ptCellFrom, pMappedFrom;
	if (!RelativeCell( pMappedFrom, oldcell ) ) { // gets cell relative to top left
		// not in loaded reagion
		return 1;
	}

	MapCell &mcCell = cellarray[pMapped.x][pMapped.y];
	const int &iWhichImage = mcCell.WhichImage();

	if (iClosed==2 /*on ship*/) {
		if (iWhichImage == MapCell::WATER) return 0;
		else return 1;
	}

	if (iWhichImage == MapCell::HEAVY_MOUNTAIN 
		|| iWhichImage == MapCell::LIGHT_MOUNTAIN 
		|| iWhichImage == MapCell::ICE_MOUNTAIN 
		|| iWhichImage == MapCell::CAVE 
		|| iWhichImage == MapCell::SPACE 
		|| iWhichImage == MapCell::LAVA 
		|| iWhichImage == MapCell::SAND_MOUNTAIN 
		|| iWhichImage == MapCell::FIRE_MOUNTAIN 
		|| iWhichImage == MapCell::ROCKY ) 
		return 1;

	// lets see if there's a wall or closed door or locked door between the two
	int iDirection;
	if (pMapped.x > pMappedFrom.x) iDirection = 0; // going RIGHT
    else if (pMapped.x < pMappedFrom.x) iDirection = 2; // going LEFT
	else if (pMapped.y > pMappedFrom.y) iDirection = 1; //going DOWN
	else iDirection = 3; // going UP

	if (iWhichImage == MapCell::WATER && iClosed!=3 /*on dragon*/) {
		// need to check if there's a bridge ... what about ships... should make this part of Traversable
		int iFoundBridge = 0;
		SortedOHList &ploh = mcCell.celllist;
		POSITION POS = ploh.GetHeadPosition();
		while (POS != NULL) {
			ObjectHolder *pOH = ploh.GetNext( POS );
			Object *pObj = (*pOH)();
			if ( pObj->IsKindOf( RUNTIME_CLASS( DrawBridge ) ) ) {
				DrawBridge *pDrawBridge = (DrawBridge *) pObj;
				if ((iDirection == 0 || iDirection == 2) && 
					(pDrawBridge->m_iWE == 1 && !pDrawBridge->m_iOpen))
					iFoundBridge = 1;
				if ((iDirection == 1 || iDirection == 3) && 
					(pDrawBridge->m_iWE == 0 && !pDrawBridge->m_iOpen))
					iFoundBridge = 1;
			}
		}

		if (!iFoundBridge) return 1; 
	}

	return CellCollision( pMappedFrom.x, pMappedFrom.y, iDirection, 0, iClosed );
}

int MapMaster::CellCollision( int iX, int iY, const int &iDirection, const int &iLight, int iClosed) {

	ObjectHolder *pOH = NULL;
	if (iX >= wide) return 1;
	if (iY >= high) return 1;
	int &image_num = cellarray[iX][iY].image_num;
		if (iLight && 
			(image_num == MapCell::LIGHT_MOUNTAIN || 
			image_num == MapCell::HEAVY_MOUNTAIN || 
			image_num == MapCell::ICE_MOUNTAIN || 
			image_num == MapCell::CAVE || 
			(image_num == MapCell::LAVA && !iLight) || 
			(image_num == MapCell::SPACE && !iLight) || 
			image_num == MapCell::SAND_MOUNTAIN ||
			image_num == MapCell::FIRE_MOUNTAIN)) return 1; 
	switch (iDirection) {
	case 0: // going RIGHT
		if (iX+1 >= wide) return 1;
		pOH = cellarray[iX+1][iY].IsWallType( SIDE ) ;
		break;
	case 1: // going DOWN
		if (iY+1 >= high) return 1;
		pOH = cellarray[iX][iY+1].IsWallType( FRONT ) ;
		break;
	case 2: // going LEFT
		pOH = cellarray[iX][iY].IsWallType( SIDE ) ;
		break;
	case 3: // going UP
		pOH = cellarray[iX][iY].IsWallType( FRONT ) ;
		break;
	}


	if (pOH == NULL) return 0;
	Wall *pWall = (Wall *) (*pOH)();
	if (pWall->m_iLightSoluble && iLight) return 0; // light can pass thru, but people can't
	if (pWall->m_iIllusion  && !iLight) return 0; // its an illusionary wall... probly those who know can pass thru... light cannot
	if (pWall->m_iLockable < 0) return 1; // its a wall
	if (pWall->m_iState == Wall::NODOOR 
		|| pWall->m_iState == Wall::OPEN 
		/*|| pWall->m_iState == Wall::CLOSED*/) return 0; // its open
	if (pWall->m_iState == Wall::CLOSED && iClosed && !pWall->m_bLocked) return 0;
	else return 1; // its closed and/or locked
}

int MapMaster::GetTerrainPenalty(const CPoint &cell) {
	CPoint newcell = cell, pMapped;
	if (!RelativeCell( pMapped, newcell ) ) { // gets cell relative to top left
		// not in loaded reagion
		return 1;
	}

	return 1;
	/*
	int iTerrainPenalty = 1;
	int iTerrain = cellarray[pMapped.x][pMapped.y].image_num;
	switch( iTerrain ) {
	case MapCell::WATER:
	case MapCell::LIGHTMOUNTAIN:
	case MapCell::HEAVYMOUNTAIN:
		iTerrainPenalty = 1000;
	}

	if (iTerrain == MapCell::WATER) {
		// check if there's a bridge over the water
	}

	return iTerrainPenalty;  
	*/
}

