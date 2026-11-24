#include <afxtempl.h>

class Interface {
public:
	CPoint cell_loc;
	int direction; // 0..3
	int type; // open, closed, locked...
	Interface() {}
	Interface( const CPoint &pt, const int &d, const int &t) {
		cell_loc = pt;  direction = d;  type = t;
	}
};

class Building;

class SuperCell { // a ROOM
public:
	SuperCell(Building *b = NULL) { bldg = b; }
	SuperCell( const CArray<CellInfo, CellInfo> &, 
		const CArray<Interface, Interface> &, Building *b );
	SuperCell( const SuperCell &sc ) { *this = sc; }
	SuperCell &operator=( const SuperCell &sc );
	Building *bldg;
	CArray<CellInfo, CellInfo> cell_list;
	CArray<Interface, Interface> interfaces;
	CalculateInterfaces();
};

#include "MapCell.h"

class Building : public Land {
   	DECLARE_SERIAL( Building );
	//int XPos, YPos;
	int current_supercell;
public:
	CArray<SuperCell, SuperCell> supercell;
	//CArray<CellInfo, CellInfo> celllist;
	Building(CString n = "Building"); 
	virtual ~Building();
	ObjectType Type() { return BUILDING; }
	virtual LandType LType() { return BUILDING_LAND; }
	void CalculateArea( MapMaster *mm );
	void AddCell( const CPoint &pos, MapMaster *mm, const int &which_supercell, 
		int image_num=MapCell::BRICK );
	virtual int Do( unsigned long time );
	virtual int In( const int &xcell, const int &ycell, MapMaster *map_master );
	void CalculateInterfaces( MapMaster *mm );
	virtual void Serialize(CArchive& ar);
};


