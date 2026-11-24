#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "object.h"
#include "mapcell.h"
#include "map.h"
#include "land.h"
#include "member.h"
#include "Player.h"
#include "Group.h"

MapCell::MapCell() { 
	image = NULL; 
	land = NULL;
	roadx = roady = 0; 
	supercell = -1;

	m_bDrawn = FALSE;

	m_pFrontWall = m_pSideWall = m_pPeg = NULL;
}

MapCell::~MapCell() { 
	// do not delete image, this is a pointer to memmory allocated in the bitmaps
	// do not delete land, this is also a pointer allocated elsewhere

	// note, the entries in celllist will be deleted elsewhere
	ClearInherent();
		/*
	POSITION POS = celllist.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = celllist.GetNext( POS );
		delete (*pOH)();
		delete pOH;
	}
		*/
	celllist.Clear();
	//inherent.Delete_Entries();
	//inherent.Clear();

}

void MapCell::SetImage( CPoint &pos, const int &n, MapMaster *map_master ) {
	if ( n!=-1 ) image_num = n;
	map_master->SetImage( pos, *this );
	//width = image->m_rcSrc.Width();
	//height = image->m_rcSrc.Height();
}

void MapCell::ClearInherent() {
	// clear out old stuff
	POSITION POS = inherent.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = inherent.GetNext( POS );
		Object *pObj = (*pOH)();
		celllist.Remove( pOH );
		int iDelete = 0;
		if (pObj->moveable !=2 ) { // delete temp created inherents
			delete pObj;
			pOH->ob = NULL;
			iDelete = 1;
		}
		//if (iDelete) delete pOH;
	}
	inherent.Delete_Entries();
	inherent.Clear();
	terrain.Delete_Entries();
	terrain.Clear();
}

void MapCell::MapToLand( const CPoint &ptCell) {
	if (land == NULL) return;

	POSITION POS = celllist.GetHeadPosition();
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	while (POS != NULL) {
		ObjectHolder *pOH = celllist.GetNext( POS );
		if ( land->part.Find( pOH ) != NULL) {
			continue; // ships have a problem here
		}
		// see if its really in this is
		if (!pMainFrame->map_master->IsInCell( pOH, ptCell )) {
			continue; // its not really here
		}
		if (pOH->ob != NULL) 
			land->part.AddHead( pOH );
		else {
			pOH = pOH;
		}

		// need to remove, so that lights get removed properly
		int iRemove = pMainFrame->map_master->Remove( pOH->pos, pOH );
		//if (iRemove && pOH->ob != NULL) pOH->ob->m_pHolder = NULL;

		// lets remove players from Do lists
		if (pOH->Type() == PLAYER) {
			Player *pPlayer = (Player *) (*pOH)();
			if (!pPlayer->m_iInTempStorage) {
				if (pPlayer->m_iInGroup >= 0) {
					Group *pGroup = (Group *) pMainFrame->GroupArray.GetAt( pPlayer->m_iInGroup );
					pGroup->RemoveMember( pPlayer );
				} else if (pPlayer->m_iInGroup < 0 ) { // a random encounter
					pMainFrame->RandomEncounters->RemoveMember( pPlayer );
				}
			} else {
				if (pMainFrame->m_pGroupTempStorage != NULL) {
					pMainFrame->m_pGroupTempStorage->RemoveMember( pPlayer );
				}
			}
		}
	}
	celllist.Clear();
}

void MapCell::SetOverlay( const int &a, const int &b ) {
	roadx = a; 
	roady = b;
}

MapCellTerrain::~MapCellTerrain() {}


