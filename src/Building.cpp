#include "stdafx.h"
#include "Homeland.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "object.h"
#include "obj_hold.h"
#include "bitmap.h"
#include "land.h"
#include "building.h"
#include "map.h"
#include "mapcell.h"



IMPLEMENT_SERIAL( Building, Land, VERSIONABLE_SCHEMA|2);

Building::Building(CString n) : Land( n ) { 
	current_supercell = 0;
}

Building::~Building() { }

void Building::CalculateArea( MapMaster *map_master ) { 
	Land::CalculateArea( map_master );
	/*
	BoundingBox = CRect( XPos, YPos, XPos, YPos );
	CPoint Pos( XPos, YPos );
	CRect &bb = BoundingBox;
	CPoint tl = map_master->CellOffset( Pos, bb.TopLeft() );
	CPoint br = map_master->CellOffset( Pos, bb.BottomRight() );

	// loop through supercells
	int supercell_size = supercell.GetSize();
	for (int i=0; i<supercell_size; i++) {
		CArray<CellInfo, CellInfo> &cell_list = supercell[i].cell_list;
		int cell_size = cell_list.GetSize();
		for (int j=0; j<cell_size; j++) {
			CPoint &celloffset = cell_list[j].p;
			if (celloffset.x < tl.x) tl.x = celloffset.x;
			if (celloffset.x > br.x) br.y = celloffset.x;
			if (celloffset.y < tl.y) tl.y = celloffset.y;
			if (celloffset.y > br.y) br.y = celloffset.y;
		}
	}
	*/

/*
	int size = celllist.GetSize();
	for (int i=0; i<size; i++) {
		CPoint &celloffset = celllist[i].p;
		if (celloffset.x < tl.x) tl.x = celloffset.x;
		if (celloffset.x > br.x) br.y = celloffset.x;
		if (celloffset.y < tl.y) tl.y = celloffset.y;
		if (celloffset.y > br.y) br.y = celloffset.y;
	}
*/
	/*
	tl = bb.TopLeft() + tl;
	br = bb.BottomRight() + br;
	bb = CRect( tl.x, tl.y, br.x, br.y );
	map_master->MapToWorld( BoundingBox );
	*/
}

int Building::Do( unsigned long time ) {
	return Land::Do( time );
}

void Building::AddCell( const CPoint &pos, MapMaster *map_master, 
					   const int &which_supercell, int image_num ) {
	return;
	CPoint cell = map_master->SetCell( pos );

	CPoint Pos( pTopLeft );
	CPoint celloffset = map_master->CellOffset( Pos, cell );

	// check to see if cell is already in array
	int found = -1, foundcell = -1;
	int supercell_size = supercell.GetSize();
	for (int i=0; i<supercell_size; i++) {
		CArray<CellInfo, CellInfo> &cell_list = supercell[i].cell_list;
		int cell_size = cell_list.GetSize();
		for (int j=0; j<cell_size; j++) {
			CPoint &pt = cell_list[j].p;
			if (pt == celloffset) {
				found = i;
				foundcell = j;
			}
		}
	}


/*
	int size = celllist.GetSize();
	for (int i=0; i<size; i++) {
		if (celllist[i].p == celloffset) return;
	}
*/

	// new cellinfo to add
	CellInfo cellinfo;
	cellinfo.p = celloffset;
	cellinfo.type = image_num;


	if (which_supercell+1 > supercell_size) {
		supercell.Add( SuperCell( this ) );
		current_supercell = supercell_size;
	} else current_supercell = which_supercell;
	if (found >= 0) supercell[found].cell_list.RemoveAt( foundcell );
	supercell[current_supercell].cell_list.Add( cellinfo );

	CPoint rel_cell;
	if (map_master->RelativeCell( rel_cell, cell )) {
		MapCell &mc = map_master->cellarray[rel_cell.x][rel_cell.y];
		mc.supercell = current_supercell;
	}


	// see if BoundingBox needs to be expanded
	CRect &bb = BoundingBox;
	CPoint tl = map_master->CellOffset( Pos, bb.TopLeft() );
	CPoint br = map_master->CellOffset( Pos, bb.BottomRight() );
	if (celloffset.x < tl.x) bb.left += celloffset.x;
	if (celloffset.x > br.x) bb.right += celloffset.x;
	if (celloffset.y < tl.y) bb.top += celloffset.y;
	if (celloffset.y > br.y) bb.bottom += celloffset.y;

	map_master->MapToWorld( BoundingBox );
	owner->BoundingBox = BoundingBox;

}



int Building::In( const int &xcell, const int &ycell, MapMaster *map_master ) {
	int ret = Land::In( xcell, ycell, map_master);
	return ret;
	/*
	int supercell_size = supercell.GetSize();
	for (int i=0; i<supercell_size; i++) {
		CArray<CellInfo, CellInfo> &cell_list = supercell[i].cell_list;
		int cell_size = cell_list.GetSize();
		for (int j=0; j<cell_size; j++) {
			// convert from relative cells to real cells
			CPoint RealCell = CPoint( XPos, YPos ) + cell_list[j].p;
			map_master->MapToWorld( RealCell );

			if (xcell == RealCell.x && ycell == RealCell.y) {
				current_supercell = i;
				return cell_list[j].type;
			}
		}
	}
	*/

	/*		
	int size = celllist.GetSize();
	for (int i=0; i<size; i++) {
		// convert from relative cells to real cells
		CPoint RealCell = CPoint( XPos, YPos ) + celllist[i].p;
		map_master->MapToWorld( RealCell );

		if (xcell == RealCell.x && ycell == RealCell.y) 
			return celllist[i].type;
	}
	*/
	return -1;
}

void Building::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Land));
	Land::Serialize( ar );

	if (ar.IsStoring()) {
		/*
		ar <<  XPos <<  YPos;
		*/

		// output array
		int supercell_size = supercell.GetSize();
		ar << supercell_size;
		for (int i=0; i<supercell_size; i++) {
			CArray<CellInfo, CellInfo> &cell_list = supercell[i].cell_list;
			int cell_size = cell_list.GetSize();
			ar << cell_size;
			for (int j=0; j<cell_size; j++) {
				ar << cell_list[j].p << cell_list[j].type;
			}
			CArray<Interface, Interface > &interfaces = supercell[i].interfaces;
			int interface_size = interfaces.GetSize();
			ar << interface_size;
			for (j=0; j<interface_size; j++) {
				ar << interfaces[j].cell_loc << interfaces[j].direction 
					<< interfaces[j].type ;
			}
		}
/*
		int size = celllist.GetSize();
		ar << size ;
		for (int i=0; i<size; i++) {
			ar << celllist[i].p << celllist[i].type;
		}
*/
	} else {
		if (nVersion == 1) {  //garbage now
			int XPos, YPos;
			ar >> XPos >> YPos;
		}

		// read in array
		int supercell_size;
		ar >> supercell_size;
		for (int i=0; i<supercell_size; i++) {
			CArray<CellInfo, CellInfo> cell_list;
			int cell_size;
			ar >> cell_size;
			for (int j=0; j<cell_size; j++) {
				CellInfo cellinfo;
				ar >> cellinfo.p >> cellinfo.type ;
				cell_list.Add( cellinfo );
			}
			int interface_size;
			ar >> interface_size;
			CArray<Interface, Interface > interfaces;
			for (j=0; j<interface_size; j++) {
				Interface inter;
				ar >> inter.cell_loc >> inter.direction >> inter.type;
				interfaces.Add( inter );
			}
			supercell.Add( SuperCell( cell_list, interfaces, this ) );
		}
/*

		// read in array
		int size ;
		ar >> size;
		for (int i=0; i<size; i++) {
			CellInfo cellinfo;
			ar >> cellinfo.p >> cellinfo.type ;
			celllist.Add( cellinfo );
		}
*/
	}
}

#include "bitmap.h"
#include "walls.h"

void Building::CalculateInterfaces(MapMaster *mm) {
	// clear out interface list
	int supercell_size = supercell.GetSize();
	for (int i=0; i<supercell_size; i++) supercell[i].interfaces.RemoveAll();

	// store MapMaster info
	CPoint map_master_cell = mm->cell;
	// reset cells so that the parts go back to the building
	mm->ClearCells();

	// iterate through parts, looking for doors
	POSITION pos = part.GetHeadPosition();
	while (pos != NULL) {
		ObjectHolder *oh = (ObjectHolder *) part.GetNext( pos );
		if (oh->Type() == WALL) {
			Wall *wall = (Wall *) (*oh)();
			if (wall->state < 0) continue; // this leaves only doors
			WallType wt = wall->GetWallType();
			// FRONT walls belong to the cells in front of them
			// SIDE walls belong to the cells to the right
			// PEGS don't matter here
			CPoint cell1, cell2;
			cell1 = mm->SetCell( oh->pos );
			if ( wt == FRONT) {
				cell2 = cell1 + CPoint( 0, -1 );
			} else if (wt == SIDE) {
				cell2 = cell1 + CPoint( -1, 0 );
			} else continue;

			// at this point, we have two cells, one on each side of the door
			// we figure out which SuperCells these cells are in, and add the interface
			CPoint base_cell = pTopLeft;
			int supercell_size = supercell.GetSize();
			for (i=0; i<supercell_size; i++) {
				CArray<CellInfo, CellInfo> &cell_list = supercell[i].cell_list;
				int cell_size = cell_list.GetSize();
				for (int j=0; j<cell_size; j++) {
					CPoint this_cell = CPoint( pTopLeft ) + cell_list[j].p;
					mm->MapToWorld( this_cell );

					// compare this_cell to cell1 and cell2
					if (this_cell == cell1) {
						if (wt == FRONT) {
							supercell[i].interfaces.Add( Interface( cell1, 0, wall->state ) );
						} else if (wt == SIDE) {
							supercell[i].interfaces.Add( Interface( cell1, 3, wall->state ) );
						}
					} else if (this_cell == cell2) {
						if (wt == FRONT) {
							supercell[i].interfaces.Add( Interface( cell2, 2, wall->state ) );
						} else if (wt == SIDE) {
							supercell[i].interfaces.Add( Interface( cell2, 1, wall->state ) );
						}
					}
				}
			}
		}
	}
}
	
SuperCell &SuperCell::operator=( const SuperCell &sc) {
	int cell_size = sc.cell_list.GetSize();
	for (int i=0; i<cell_size; i++) {
		cell_list.Add( sc.cell_list[i] );
	}
	int int_size = sc.interfaces.GetSize();
	for (i=0; i<int_size; i++) {
		interfaces.Add( sc.interfaces[i] );
	}
	bldg = sc.bldg;

	return *this;
}

SuperCell::SuperCell( const CArray<CellInfo, CellInfo> &cl, 
					 const CArray<Interface, Interface> &inter, Building *b=NULL) {
	int cell_size = cl.GetSize();
	for (int i=0; i<cell_size; i++) {
		cell_list.Add( cl[i] );
	}
	int int_size = inter.GetSize();
	for (i=0; i<int_size; i++) {
		interfaces.Add( inter[i] );
	}
	bldg = b;

	for (i=0; i<cell_size; i++) {
		CPoint pt = cl[i].p;
		CPoint pt2 = cell_list[i].p;
		CPoint pt3 = pt + pt2;
	}
}

