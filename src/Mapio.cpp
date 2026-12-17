#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"
#include <afx.h> 
//#include <objidl.h>
#include "object.h"
#include "malloc.h"
#include "mapcell.h"
#include "map.h"
#include "land.h"
#include "member.h"
#include "Player.h"
#include "Group.h"
#include "DIBitmap.h"
#include "pevent.h"
#include "Colors.h"
#include "Useable.h"
#include "FileErrors.h"
#include "Useables.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_SERIAL( MapMaster, CObject, VERSIONABLE_SCHEMA|2);

void ClearMem() {
	//_heapmin();
	// try the FreeMem way!
	// allocate a large block, fill it, then delete it
	// first lets find a large block size
	// arbitrary value (5MB) probably needs to be tuned;
	#define MEM_NEEDED 5*1024*1024

	MEMORYSTATUS memStat;

	// determine memory status
	memStat.dwLength = sizeof MEMORYSTATUS;
	GlobalMemoryStatus (&memStat);

	// only perform clean-up if there isn't enough physical memory available
	if (memStat.dwAvailPhys < MEM_NEEDED) {
		SYSTEM_INFO   sysInfo;
		unsigned int iSize;
		BYTE*        pNew = NULL,
		*        pCurrent = NULL,
		*        pMax = NULL;

		GetSystemInfo (&sysInfo);
		// start by trying w/ half of physical memory of 30 Megs
		iSize = memStat.dwTotalPhys;
		if (iSize > 60000000) iSize = 60000000;
		while (!pNew) {
			// halve attempted size until memory is allocated successfully
			pNew = new BYTE[iSize >>= 1];
		}
		TRACE1( "Allocated %d\n", iSize ); 

		// do we really need to fill every byte?
		//ZeroMemory (pNew, iSize);
		// let's try hitting first byte of every page instead
		// this'll set the dirty bit for every page
		pMax = pNew + iSize - 1;
		pCurrent = pNew;
		while (pCurrent < pMax) {
			(*pCurrent)++;
			pCurrent += sysInfo.dwPageSize;
		}
		delete []pNew;
	}

}

void MapMaster::Serialize(CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	CObject::Serialize( ar );

	if (ar.IsStoring()) {
		// bring cell info into land
		ClearCells();
		// actually write out land
		ar << land_graph;
		// output KnownLand
		int iXSize = worldcellx / 8 + ((worldcellx%8) ? 1 : 0);
		for (int i=0; i<iXSize; i++) {
			for (int j=0; j<worldcelly; j++) {
				ar << KnownWorld[i][j];
			}
		}
	} else {
		// bring cell info into land
		ClearCells();
		//clear out loaded land
		ClearLandGraph();
		// clear light sources
		while (!m_AllLights.IsEmpty()) m_AllLights.RemoveHead();

		ClearMem();
		/*
		UINT iDone = 0, iSize = 15000000; // 15megs
		while (!iDone) {
			TRACE1( "Trying %d\n", iSize );
			BYTE *pNew = (BYTE *) malloc( iSize );
			if (pNew != NULL) {
				free( pNew );
				iSize *= 2;
				if (iSize > 30000000) iDone = 1;
			} else iDone = 1;
		}

		iDone = 0;
		iSize /= 2; // largest size
		TRACE1( "Using %d\n", iSize );
		while (!iDone) {
			BYTE *pNew = (BYTE *) malloc( iSize );
			if (pNew == NULL) {
				iSize /= 2;
				if (iSize < 1000) iDone = 1;
				TRACE1( "Shrinking %d\n", iSize );
				continue;
			}
			FillMemory( pNew, iSize, 1 );
			free( pNew );
			iDone = 1;
		}
		*/

		//IMalloc *pMalloc;
		//if (CoGetMalloc( 1, &pMalloc ) == S_OK) {
		//	pMalloc->HeapMinimize();
		//}


		ar >> land_graph;
		// world is recreated in Load()
		LandInfo *li = land_graph->land_info;
		CreateWorld( li->BoundingBox.BottomRight().x, li->BoundingBox.BottomRight().y );

		if (nVersion > 1) {
			// input KnownLand
			int iXSize = worldcellx / 8 + ((worldcellx%8) ? 1 : 0);
			for (int i=0; i<iXSize; i++) {
				for (int j=0; j<worldcelly; j++) {
					ar >> KnownWorld[i][j];
				}
			}
		}
		ResetMap();
	}
}

void MapMaster::ClearLandGraph() {
	while (!loaded_land.IsEmpty() ) {
		Land *land = (Land *) loaded_land.RemoveHead();
		// clear out connection to landinfo
		land->owner->land = NULL;
		delete land;
	}

	// clear out land_info summaries
	if (land_graph!=NULL) {
		land_graph->DeleteEntries();
		if (land_graph->land_info != NULL) delete land_graph->land_info;
		delete land_graph;
		land_graph = NULL;
	}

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
					Remove( pOH->pos, pOH );
					if (!OHList.Find( pOH )) {
						OHList.AddHead( pOH );
					}
				}
			}
		}
	}
	while (!OHList.IsEmpty()) {
		ObjectHolder *pOH = (ObjectHolder *) OHList.RemoveHead();
		delete (*pOH)();
		delete pOH;
	}

	/*
	if (cellarray) {
		for (int i=0; i<wide; i++) {
			delete [] cellarray[i];
		}
		delete [] cellarray;
	}

	cellarray = new MapCell * [wide];
	for (int i=0; i<wide; i++) cellarray[i] = new MapCell [high];
	*/
}


BOOL MapMaster::CreateWorld( const int &iWorldX, const int &iWorldY) {
	// delete old KnownWorld
	if (KnownWorld != NULL) {
		int iXSize = worldcellx / 8 + ((worldcellx%8) ? 1 : 0);
		for (int i=0; i<iXSize; i++) delete[] KnownWorld[i];
		delete[] KnownWorld;
	}

	worldcellx = iWorldX;
	worldcelly = iWorldY;

	halfworldcellx = worldcellx / 2;
	halfworldcelly = worldcelly / 2;
	worldx = worldcellx * CELLX;
	worldy = worldcelly * CELLY;
	halfworldx = worldx / 2;
	halfworldy = worldy / 2;

	// allocate space for new KnownWorld
	int iXSize = worldcellx / 8 + ((worldcellx%8) ? 1 : 0);
	KnownWorld = new BYTE * [ iXSize ];
	for (int i=0; i<iXSize; i++) {
		KnownWorld[i] = new BYTE [ worldcelly ];
		for (int j=0; j<worldcelly; j++) KnownWorld[i][j] = (BYTE) 0;
	}

	return TRUE;
}

BOOL MapMaster::IsKnown( const int &x, const int &y) {
  try {
    return KnownWorld[x/8][y] & m_iBit[ x%8 ];
  }
  catch (...) {
    return false;
  }
}

void MapMaster::SetKnown( const int &x, const int &y) {
	KnownWorld[x/8][y] |= m_iBit[ x%8 ];
}

BOOL MapMaster::IsVisible( int iCellX, int iCellY, int iDx, int iDy ) {
	int iAbsDx = (iDx < 0) ? -iDx : iDx;
	int iAbsDy = (iDy < 0) ? -iDy : iDy;

	// try to manuever from center (cell) to current cell
	if (iAbsDx > iAbsDy) {
		if (iDx > 0) { // look east
			if (!CellCollision( iCellX, iCellY, 0, 1 )) {
				if (iDx > 1) return IsVisible( iCellX+1, iCellY, iDx-1, iDy );
				else return TRUE;
			} else return FALSE;
		} else { // look west
			if (!CellCollision( iCellX, iCellY, 2, 1 )) {
				if (iDx < -1) return IsVisible( iCellX-1, iCellY, iDx+1, iDy );
				else return TRUE;
			} else return FALSE;
		}
	} else if (iAbsDx == iAbsDy) {
		if (iDx > 0) { // east
			if (IsVisible( iCellX, iCellY, 1, 0)) {
				int ok = IsVisible( iCellX+1, iCellY, iDx-1, iDy );
				if (ok) return TRUE; // else try N-S direction
			}
		} else if (iDx == 0) return TRUE; // we're there
		else { // west
			if (IsVisible( iCellX, iCellY, -1, 0)) {
				int ok = IsVisible( iCellX-1, iCellY, iDx+1, iDy );
				if (ok) return TRUE; // else try N-S direction
			}
		}

		// now try N-S if unsuccessful W-E
		if (iDy > 0) { // south
			if (IsVisible( iCellX, iCellY, 0, 1)) { 
				// already tried W-E, so just return this value
				return IsVisible( iCellX, iCellY+1, iDx, iDy-1);
			}
		} else {
			if (IsVisible( iCellX, iCellY, 0, -1)) { 
				// already tried W-E, so just return this value
				return IsVisible( iCellX, iCellY-1, iDx, iDy+1);
			}
		}

	} else {
		if (iDy > 0) { // look south
			if (!CellCollision( iCellX, iCellY, 1, 1 )) {
				if (iDy > 1) return IsVisible( iCellX, iCellY+1, iDx, iDy-1 );
				else return TRUE;
			} else return FALSE;
		} else { // look north
			if (!CellCollision( iCellX, iCellY, 3, 1 )) {
				if (iDy < -1) return IsVisible( iCellX, iCellY-1, iDx, iDy+1 );
				else return TRUE;
			} else return FALSE;
		}
	}

	return FALSE;
}

void MapMaster::SetVisible() {
	// get current cellarray position
	CPoint ptCell = cell;
	if (ptCell.x < tx) ptCell.x += worldcellx;
	if (ptCell.y < ty) ptCell.y += worldcelly;
	int iX2 = ptCell.x - tx, iY2 = ptCell.y - ty;

	for (int iY = cell.y - 2; iY <= cell.y + 2; iY++) {
		for (int iX = cell.x - 2; iX <= cell.x + 2; iX++) {
			// get offsets
			int iDx = iX - cell.x, iDy = iY - cell.y;

			// make sure iX, iY are on the map
			CPoint ptCellXY( iX, iY );
			MapToWorld( ptCellXY );

			// try to manuever from center (cell) to current cell
			if (IsVisible( iX2, iY2, iDx, iDy )) {
				SetKnown( ptCellXY.x, ptCellXY.y );
				SetThumbnailValue( iX2+iDx, iY2+iDy, -1 );
			}
		}
	}
}

// The minimap's colour of a kind of ground (remaster: shared with the world map, RemasterMap.cpp).
int MapMaster::ThumbnailColor( int iImageType ) {
	int val;
	switch (iImageType) {
	case MapCell::GRASS:
	case MapCell::CROPS:
	case MapCell::GRASS_ONLY:
		val = CLIGHTGREEN;
		break;
	case MapCell::LIGHT_FOREST:
		val = CGREEN;
		break;
	case MapCell::HEAVY_FOREST:
		val = CDARKGREEN;
		break;
	case MapCell::DIRT:
		val = CGREY;
		break;
	case MapCell::WOOD:
		val = CBROWN;
		break;
	case MapCell::BRICK:
		val = CGREY;
		break;
	case MapCell::WATER:
		val = CBLUE;
		break;
	case MapCell::WATER_STORM:
		val = CDARKBLUE;
		break;
	case MapCell::HEAVY_MOUNTAIN:
		val = CBROWN;
		break;
	case MapCell::ROCKY:
		val = CBROWN;
		break;
	case MapCell::CAVE:
	case MapCell::SPACE:
		val = CBLACK;
		break;
	case MapCell::ICE:
		val = CCREAM;
		break;
	case MapCell::ICE_MOUNTAIN:
		val = CLIGHTGREY;
		break;
	case MapCell::SAND:
		val = CSAND;
		break;
	case MapCell::SAND_MOUNTAIN:
		val = CSANDMOUNTAIN;
		break;
	case MapCell::FIRE_MOUNTAIN:
		val = CBROWN;
		break;
	case MapCell::LAVA:
		val = CRED;
		break;
	case MapCell::HARD_LAVA:
		val = CDARKRED;
		break;
	default:  // road
		val = CGREY;
		break;
	}
	return val;
}

void MapMaster::SetThumbnailValue( int dx, int dy, int val, int iQuadrant) {

	// if unexplored, darken this value
	CPoint ptCell( tx + dx, ty + dy );
	MapToWorld( ptCell );
	if (!IsKnown( ptCell.x, ptCell.y )) val = 0;

	app_assert( dx >= 0 && dx < wide && dy >=0 && dy < high );

	if (val < 0 ) { // get value from cell
		val = ThumbnailColor( cellarray[dx][dy].m_iRoadNum );
	}

	dx *= 2;
	dy *= 2;
	CDIBitmap *pDIB = m_pThumbnailMap->m_pDIB[0];

	switch (iQuadrant) {
	case 0: {
		pDIB->m_pBits[ (pDIB->GetHeight() - dy - 1)*pDIB->GetLineSize() + dx] = val;
		break;
			}
	case 1: {
		pDIB->m_pBits[ (pDIB->GetHeight() - dy - 1)*pDIB->GetLineSize() + dx+1] = val;
		break;
			}
	case 2: {
		pDIB->m_pBits[ (pDIB->GetHeight() - (dy+1) - 1)*pDIB->GetLineSize() + dx] = val;
		break;
			}
	case 3: {
		pDIB->m_pBits[ (pDIB->GetHeight() - (dy+1) - 1)*pDIB->GetLineSize() + dx+1] = val;
		break;
			}
	default: {
		pDIB->m_pBits[ (pDIB->GetHeight() - dy - 1)*pDIB->GetLineSize() + dx] = val;
		pDIB->m_pBits[ (pDIB->GetHeight() - dy - 1)*pDIB->GetLineSize() + dx+1] = val;
		pDIB->m_pBits[ (pDIB->GetHeight() - (dy+1) - 1)*pDIB->GetLineSize() + dx] = val;
		pDIB->m_pBits[ (pDIB->GetHeight() - (dy+1) - 1)*pDIB->GetLineSize() + dx+1] = val;
			 }
	}

}



void MapMaster::ResetMap() {
	tx_prev = tx;
	ty_prev = ty;
	tx = cell.x - wide/2;
	ty = cell.y - high/2; 
	if (tx < 0) tx += worldcellx;
	if (ty < 0) ty += worldcelly;
}

CPoint GetCellPos( CPoint &cell, int i=0 ) {
   if (i == 0) return CPoint( cell.x * CELLX, cell.y * CELLY );
   else return CPoint( cell.x * CELLX + CELLXHALF, cell.y * CELLY + CELLYHALF);
}

void MapMaster::ClearCells() {
	// reset these cells
	for (int i=0; i<wide; i++) {
		for (int j=0; j<high; j++) {
			MapCell &mc = cellarray[i][j];
			// deboard ships
			POSITION POS = mc.celllist.GetHeadPosition();
			while (POS != NULL) {
				ObjectHolder *pOH = (ObjectHolder *) mc.celllist.GetNext( POS );
				if (pOH->Type() != TRAVERSABLE) continue;
				Traversable *pTraversable = (Traversable *) (*pOH)();
				CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
				if (pTraversable->TType() == SHIP && pMainFrame->m_bSaveGame) {
					Ship *pShip = (Ship *) pOH->ob;
					pShip->ReceiveSignal( 0, NULL );
				}
			}
		}
	}

	for (i=0; i<wide; i++) {
		for (int j=0; j<high; j++) {
			MapCell &mc = cellarray[i][j];
			mc.ClearInherent();
			// deboard ships
			mc.MapToLand( CPoint( i, j ) );
			mc.image = NULL;
		}
	}
}

static CObList Ships; // need this for a bug fix
static CObList ShipsOHDel;

int MapMaster::Load(int xc, int yc) {

	ClearCells();
	while (!Ships.IsEmpty()) Ships.RemoveHead();

	// try clearing mem if there's not enough
	//ClearMem();

	tx_prev = tx;
	ty_prev = ty;
	tx = xc - wide/2;
	ty = yc - high/2; 
	if (tx < 0) tx += worldcellx;
	if (ty < 0) ty += worldcelly;

	int r = tx + wide;
	int b = ty + high;
	if (r > worldcellx) r-= worldcellx;
	if (b > worldcelly) b-= worldcelly;
	ViewBox = CRect( tx, ty, r, b );

	CDIBitmap *pDIB = m_pThumbnailMap->m_pDIB[0];
	int iHeight = (int) pDIB->GetHeight();
	int iLineSize = (int) pDIB->GetLineSize();
	for (int i=0; i<wide; i++) {
		for (int j=0; j<high; j++) {
			int dx = i*2, dy = j*2;
			int iVal = 4; // ocean
			pDIB->m_pBits[ (iHeight - dy - 1) * iLineSize + dx] = iVal;
			pDIB->m_pBits[ (iHeight - dy - 1) * iLineSize + dx + 1] = iVal;
			pDIB->m_pBits[ (iHeight - (dy+1) - 1) * iLineSize + dx] = iVal;
			pDIB->m_pBits[ (iHeight - (dy+1) - 1) * iLineSize + dx + 1] = iVal;
		}
	}
	// now check for changes in the geography
	MapLand( land_graph, 1, FIRST_PASS );
	MapLand( land_graph, 1, SECOND_PASS );
	//Reset( &GetCellPos( CPoint(xc, yc) ) );

	// get rid of players images if player not on the local map
	CObList PlayerList;
	for (i=0; i<wide; i++) {
		for (int j=0; j<high; j++) {
			MapCell &mc = cellarray[i][j];
			// deboard ships
			POSITION POS = mc.celllist.GetHeadPosition();
			while (POS != NULL) {
				ObjectHolder *pOH = (ObjectHolder *) mc.celllist.GetNext( POS );
				if (pOH->Type() == PLAYER) {
					Player *pPlayer1 = (Player *) pOH->ob;
					int iFound = 0;
					POSITION POS2 = PlayerList.GetHeadPosition();
					while (POS2 != NULL) {
						Player *pPlayer2 = (Player *) PlayerList.GetNext( POS2 );
						if (pPlayer1->PType() == pPlayer2->PType() && 
							pPlayer2->m_iGender == pPlayer1->m_iGender) iFound = 1;
					}
					if (!iFound) PlayerList.AddHead( pPlayer1 );
				}
			}
		}
	}
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	int iSize = pMainFrame->PlayerArray.GetSize();
	for (i=0; i<iSize; i++) {
		if (pMainFrame->PlayerArray[i] != NULL) {
			Player *pPlayer1 = (Player *) pMainFrame->PlayerArray[i];
			if (pPlayer1->PType() == DOG || pPlayer1->PType() == HUMAN) continue;

			// go thru PlayerList and see if there is a matching type
			POSITION POS = PlayerList.GetHeadPosition();
			int iFound = 0;
			while (POS != NULL) {
				Player *pPlayer2 = (Player *) PlayerList.GetNext( POS );
				if (pPlayer2->PType() == pPlayer1->PType() && pPlayer2->m_iGender == pPlayer1->m_iGender) iFound = 1;
			}
			if (!iFound) {
				pPlayer1->ClearImages();
			}
		}
	}
	CObList Randoms;
	pMainFrame->RandomEncounters->GetPlayers( Randoms );
	POSITION POS = Randoms.GetHeadPosition();
	while (POS != NULL) {
		Player *pPlayer1 = (Player *) Randoms.GetNext( POS );
		if (pPlayer1->PType() == DOG || pPlayer1->PType() == HUMAN) continue;

		// go thru PlayerList and see if there is a matching type
		POSITION POS = PlayerList.GetHeadPosition();
		int iFound = 0;
		while (POS != NULL) {
			Player *pPlayer2 = (Player *) PlayerList.GetNext( POS );
			if (pPlayer2->PType() == pPlayer1->PType() && pPlayer2->m_iGender == pPlayer1->m_iGender) iFound = 1;
		}
		if (!iFound) {
			pPlayer1->ClearImages();
		}
	}


	return 1;
}
   
void MapMaster::MapLand( LandGraph *lg, const int &intersect, const int &iPass ) {
	
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	//TRACE("MapMaster::MapLand\n");
	// go through children, if its in any, feed it to the next
	CObList &child = lg->children;
	POSITION pos, pos2;
	for (pos=child.GetHeadPosition(); pos!=NULL; ) {
		LandGraph *child_graph = (LandGraph *) child.GetNext( pos );
		LandInfo *li = (LandInfo *) child_graph->land_info;
		int child_intersect = Intersect( li->BoundingBox, ViewBox ); 
		if (child_intersect) {
			// they overlap, pass on to child
			MapLand( child_graph, 1, iPass );
		} else { // they don't overlap
			if (li->land != NULL) { // this needs to be cleared out
				pos2 = loaded_land.Find( li->land );
				loaded_land.RemoveAt( pos2 );

				li->Update();

				// delete it
				delete li->land;
				li->land = NULL;
				// pass on to children
				MapLand( child_graph, 0, iPass );
			}
		}
	}

	if (!intersect) return;

	// now check for land specifics for land_info
	LandInfo *land_info = lg->land_info;
	if (land_info->land == NULL) { // load it
		CString LandFilename = land_info->filename;
		Land *land = NULL;

		try {
			CFile f( LandFilename, CFile::modeRead );

/*Player *playerArray[MAX_PCS],
       **temp = (*(CMainFrame *) AfxGetMainWnd()).m_pWhichPlayer;
int i;
for (i = 0; i < MAX_PCS; i++) {
  playerArray[i] = temp[i];
}
*/
			CArchive ar( &f, CArchive::load );
			ar >> land;
			land->CalculateArea( this );
			if (land->use_bitmap) land_info->BoundingBox = land->BoundingBox;
			app_assert( land != NULL );
			ar.Close();
			f.Close();
		}
 		catch (CFileException *e) {
			FileError( e );
		}
/*for (i = 0; i < MAX_PCS; i++) {
  temp[i] = playerArray[i];
}
*/
		/*
		delete land, land = NULL;

		{
		CArchive ar( &f, CArchive::load );
		ar >> land;
		land->CalculateArea( this );
		app_assert( land != NULL );
		ar.Close();
		f.Close();
		}
		*/

		loaded_land.AddHead( land );
		land_info->land = land;
		land->owner = land_info;
	}

	if (iPass == FIRST_PASS) {
		int iSample[MapCell::ROAD_NSWE];
		// initialize overlapping cells
		for (int i=0; i<wide; i++) {
			for (int j=0; j<high; j++) {
				if (cellarray[i][j].image != NULL) continue; // already been set
					// by one of the children

				int x = tx + i, y = ty + j;
				if (x >= worldcellx) x -= worldcellx;
				if (y >= worldcelly) y -= worldcelly;
				cellarray[i][j].m_iCellNumber = y * worldcellx + x;
				int image_num = land_info->land->In( x, y, this );  // returns -1 if not in
				if ( image_num < 0 ) continue;
				cellarray[i][j].m_iRoadNum = image_num;
				if ( image_num == MapCell::WATER_STORM) image_num = MapCell::WATER;
				if ( image_num >= MapCell::ROAD_NSWE) {
					for (int i2=0; i2<MapCell::ROAD_NSWE; i2++) 
						iSample[i2] = 0;
					for (int x2=x-1; x2<=x+1; x2++) {
						int x3 = x2;
						if (x3 >= worldcellx) x3 -= worldcellx;
						if (x3 < 0) x3 += worldcellx;
						for (int y2=y-1; y2<=y+1; y2++) {
							int y3 = y2;
							if (y3 >= worldcelly) y3 -= worldcelly;
							if (y3 < 0) y3 += worldcelly;
							int iImageNum2 = land_info->land->In( x3, y3, this ); 
							if (iImageNum2 > -1 && iImageNum2 < MapCell::ROAD_NSWE &&
								iImageNum2 != MapCell::WOOD && 
								iImageNum2 != MapCell::BRICK &&
								iImageNum2 != MapCell::WATER)
								iSample[iImageNum2]++;
						}
					}
					int iWhichMax = -1, iMax = 0;
					for (i2=0; i2<MapCell::ROAD_NSWE; i2++) {
						if (iSample[i2] > iMax) {
							iMax = iSample[i2];
							iWhichMax = i2;
						}
					}
					if (iWhichMax > -1) image_num = iWhichMax;
					else {
						if (j-1>=0 && cellarray[i][j-1].m_iRoadNum >= MapCell::ROAD_NSWE)
							image_num = cellarray[i][j-1].image_num;
						else if (i-1>=0 && cellarray[i-1][j].m_iRoadNum >= MapCell::ROAD_NSWE)
							image_num = cellarray[i-1][j].image_num;
					}
				}
				CPoint m_pos = CPoint(x, y); //GetCellPos( CPoint(x, y) );
				cellarray[i][j].SetImage( m_pos, image_num, this ); 
				cellarray[i][j].land = land_info->land;
				SetThumbnailValue( i, j, -1 );
			}
		}
	}

	// move land parts over to map cell
	CObList &part = land_info->land->part;
	pos = part.GetHeadPosition();
	CObList PlayerList;
	
	if (iPass == FIRST_PASS) {
		// first add bridges and ships, as other objects CAN BE ON THEM
		while ((pos2=pos) != NULL) {
			ObjectHolder *pOH = (ObjectHolder *) part.GetNext( pos );
			app_assert( pOH != NULL );
			CObList Ignore;
			if (pOH->ob == NULL) {
				part.RemoveAt( pos2 );
				delete pOH;
				continue;
			}
			if (pOH->Type() == MAST) { // old buggy method must be undone
				part.RemoveAt( pos2 );
				delete pOH->ob;
				delete pOH;
				continue;
			}
			/*
			POSITION DOOB = pMainFrame->DoObjects.Find( pOH->ob );
			if (DOOB != NULL) {
				pMainFrame->DoObjects.RemoveAt( DOOB );
				part.RemoveAt( pos2 );
				pOH->ob->m_pHolder = NULL; // clear out connection
				delete pOH->ob;
				delete pOH;
				continue;
			}*/
			if (pOH->ob->IsKindOf( RUNTIME_CLASS( Storm ) )) { // old buggy method must be undone
				part.RemoveAt( pos2 );
				delete pOH->ob;
				delete pOH;
				continue;
			}
			if (pOH->Type() != TRAVERSABLE) continue;
			//if (pOH->Type() == SHIP) {
			//	pOH = pOH;
			//}
			Traversable *pTraversable = (Traversable *) (*pOH)();
			if (pTraversable->TType() == SHIP) {
				POSITION POS3 = Ships.GetHeadPosition();
				int iDuplicate = 0;
				while (POS3 != NULL) {
					Object *pShip = (Object *) Ships.GetNext( POS3 );
					if (pShip->GetSpecialName() == pOH->ob->GetSpecialName() &&
						pShip->m_iKeyNum == pOH->ob->m_iKeyNum) { // they're duplicates
						iDuplicate = 1;
						part.RemoveAt( pos2 );
						if (!ShipsOHDel.Find( pOH )) ShipsOHDel.AddHead( pOH );
					}
				}
				if (iDuplicate) continue;
			}

			int sucessful_add = Insert( pOH->pos, pOH, Ignore );
			if (sucessful_add) {
				part.RemoveAt( pos2 );
				Ships.AddHead( pOH->ob );
			} 
		}

		// skrewy looking bug fix... this is so it can load old buggy files 
		/*while (!ShipsOHDel.IsEmpty()) {
			ObjectHolder *pOH = (ObjectHolder *) ShipsOHDel.RemoveHead();
			//delete pOH->ob;
			//delete pOH;
		}*/
	}

	else if (iPass == SECOND_PASS) {
		pos = part.GetHeadPosition();
		while ((pos2=pos) != NULL) {
			ObjectHolder *pOH = (ObjectHolder *) part.GetNext( pos );
			app_assert( pOH != NULL );
			if (pOH->ob == NULL) { // shouldn't be here
				part.RemoveAt( pos2 );
				delete pOH;
				continue;
			}
			CObList Ignore;
			if (pOH->Type() == PLAYER) {
				// pull players out until last
				PlayerList.AddHead( pOH );
				continue;
			}
			int sucessful_add = Insert( pOH->pos, pOH, Ignore );
			if (sucessful_add) {
				part.RemoveAt( pos2 );
			} 
		}

		// now add in players... players can be ON TOP OF objects, so they should be added last.
		POSITION POS = PlayerList.GetHeadPosition(), POS2;
		while (POS != NULL) {
			ObjectHolder *pOH = (ObjectHolder *) PlayerList.GetNext( POS );
			Player *pPlayer = (Player *) (*pOH)();
			POS2 = part.Find( pOH );
			app_assert( pOH != NULL );
			CObList Ignore;

			if (pPlayer->m_iPlayerNum == 3010) { // special for story... Braccus
				pPlayer->m_iPlayerNum = pPlayer->m_iPlayerNum;
			}

			ObjectHolder *pOHCollide = GetCollisionPartner( pPlayer, pOH->pos, Ignore, 0 );
			if (pOHCollide != NULL) {
				Object *pObject = (*pOHCollide)();
				if (pObject != NULL) pObject->WalkUpon( pOH->pos, pPlayer );
			} 

			int sucessful_add = Insert( pOH->pos, pOH, Ignore );
			int iAddPlayer = 0;
			if (sucessful_add) {
				part.RemoveAt( POS2 );

				// lets put players in Do lists
				if (pOH->Type() == PLAYER) {
					iAddPlayer = 1;
				}
			} else {
				// lets delete dead players and add skrewed-up overlapping players
				if (pOH->Type() == PLAYER) {
					//CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
					if (pPlayer->living < 1 && pPlayer->m_bRandomEncounter) {
						part.RemoveAt( POS2 );
						delete pPlayer->m_pHolder, pPlayer->m_pHolder = NULL;
						pOH = NULL;
						if (pPlayer->Parent != NULL) pPlayer->Parent->RemoveMember( pPlayer );
						delete pPlayer;
					} else if (pPlayer->living > 0 && In( pOH->pos )) {
						part.RemoveAt( POS2 );
						iAddPlayer = 1;
					} else {
						// remove event from players which cannot be added
						while (!pPlayer->event_queue->Empty()) pPlayer->event_queue->Get();
						pPlayer->event_queue->Add( ObjectEvent(ObjectEvent::NONE) );
					}
				}
			}
			if (iAddPlayer) {
				if (!pPlayer->m_iInTempStorage) {
					if (!pPlayer->m_bRandomEncounter) pPlayer->AddToPlayerArray( pPlayer->m_iPlayerNum );
					if (pPlayer->m_iInGroup >= 0) {
						if (pPlayer->m_iInGroup >= pMainFrame->GroupArray.GetSize()) {
							DDMessageBox( "Error:  A Player is being loaded into a nonexistant Group!" );
							Group *pGroup = new Group();
							pGroup->m_bRandomEncounter = FALSE;
							while ( pMainFrame->GroupArray.GetSize() - 1 <  pPlayer->m_iInGroup ) pMainFrame->GroupArray.Add( NULL );
							pMainFrame->GroupArray.SetAtGrow( pPlayer->m_iInGroup, pGroup );
							pMainFrame->AllGroups->AddMember( pGroup );
							pGroup->m_iGroupNum = pPlayer->m_iInGroup;
							pGroup->AddMember( pPlayer );
						} else {
							Group *pGroup = (Group *) pMainFrame->GroupArray.GetAt( pPlayer->m_iInGroup );
							if (pGroup == NULL) {
								DDMessageBox( "Error:  A Player is being loaded into a nonexistant Group!" );
								pGroup = new Group();
								pGroup->m_bRandomEncounter = FALSE;
								while ( pMainFrame->GroupArray.GetSize() - 1 <  pPlayer->m_iInGroup ) pMainFrame->GroupArray.Add( NULL );
								pMainFrame->GroupArray.SetAtGrow( pPlayer->m_iInGroup, pGroup );
								pMainFrame->AllGroups->AddMember( pGroup );
								pGroup->m_iGroupNum = pPlayer->m_iInGroup;
							}
							pGroup->AddMember( pPlayer );
						}
					} else if (pPlayer->m_iInGroup < 0 ) { // a random encounter
						pMainFrame->RandomEncounters->AddMember( pPlayer );
					}
				} else { // termporary storage
					if (pMainFrame->m_pGroupTempStorage == NULL) {
						pMainFrame->m_pGroupTempStorage = new Group();
						pMainFrame->m_pGroupTempStorage->m_bRandomEncounter = 1; 
					}
					if (!pMainFrame->m_pGroupTempStorage->Find( pPlayer ))
						pMainFrame->m_pGroupTempStorage->AddMember( pPlayer );
				}
				pPlayer->m_pLand = NULL; // its loaded into map... so land isn't needed
			} else if (pOH!=NULL && pOH->Type() == PLAYER) {
				CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
				// still add to player array so that "Events" can happen... must be in same land
				Player *pPlayer = (Player *) (*pOH)();
				pPlayer->m_pLand = land_info->land;
				if (!pPlayer->m_iInTempStorage) {
					if (!pPlayer->m_bRandomEncounter) pPlayer->AddToPlayerArray( pPlayer->m_iPlayerNum );
				} else {
					if (pMainFrame->m_pGroupTempStorage == NULL) {
						pMainFrame->m_pGroupTempStorage = new Group();
						pMainFrame->m_pGroupTempStorage->m_bRandomEncounter = 1; 
					}
					if (!pMainFrame->m_pGroupTempStorage->Find( pPlayer ))
						pMainFrame->m_pGroupTempStorage->AddMember( pPlayer );
				}
			}
		}
	}

}
