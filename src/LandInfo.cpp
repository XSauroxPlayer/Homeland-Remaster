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
#include "obj_hold.h"
#include "land.h"
#include "map.h"


IMPLEMENT_SERIAL( LandInfo, CObject, 1);

LandInfo::LandInfo() {
	land = NULL;
}

LandInfo::LandInfo( const CString &fn, Land *l ) {
	filename = fn;
	land = l;
	Update();
}

int LandInfo::Update() {
	if (land == NULL) return 0;
	BoundingBox = land->BoundingBox;
	name = land->GetSpecialName();
   	CWaitCursor wait_cursor;

	// write out land information
	CFile f;
	CFileException e;
	if (!f.Open( filename, CFile::modeCreate | CFile::modeWrite, &e ) ) {
		#ifdef _DEBUG
			afxDump << "Unable to open file " << filename << " " << e.m_cause << "\n";
			exit( 1 );
		#endif
	}

	CArchive fins( &f, CArchive::store );
	fins << land;
	fins.Close();
	f.Close();

	return 1;
}

void LandInfo::Serialize( CArchive &ar ) {
	CObject::Serialize( ar );
	
	if (ar.IsStoring()) {
		Update();
		ar << BoundingBox;
		ar << filename << name;
	} else {
		ar >> BoundingBox;
		ar >> filename >> name;
	}
}


IMPLEMENT_SERIAL( LandGraph, CObject, 1);

void LandGraph::Serialize( CArchive &ar ) {
	CObject::Serialize( ar );
	children.Serialize( ar );

	if (ar.IsStoring()) {
		ar << land_info;
	} else {
		ar >> land_info;
	}
}
		

#define NOT_FRESH 0

void LandGraph::Add( LandInfo *li, MapMaster *map_master, LandGraph *pLG, int fresh ) {
	// quick check to make sure this LangGraph has a land_info
	if (land_info == NULL && fresh) {
		land_info = li;
		return;
	}

	// see if its a member of any of the children
	POSITION pos = children.GetHeadPosition();
	while (pos != NULL) {
		LandGraph *lg_child = (LandGraph *) children.GetNext( pos );
		LandInfo *li_child = lg_child->land_info;
		if (map_master->In( li_child->BoundingBox, li->BoundingBox)) {
			// found a child that the new BoudingBox is in
			lg_child->Add( li, map_master, pLG, fresh );

			return;
		}
	}

	// not a child, add a new one
	if (pLG == NULL) pLG = new LandGraph( li );
	children.AddHead( pLG );
	
	if (fresh) {  // remove silblings, then add them back in
		LandGraph temp;  // going to temp. move some land graphs here
		POSITION pos2;
		pos = children.GetHeadPosition();
		while ((pos2 = pos)!=NULL) {
			LandGraph *lg_child = (LandGraph *) children.GetNext( pos );
			LandInfo *li_child = lg_child->land_info;
			if (li_child != li) {
				temp.Add( li_child, map_master, lg_child, NOT_FRESH );
				children.RemoveAt( pos2 );
			}
		}
		// now put them back in
		pos = temp.children.GetHeadPosition();
		while ((pos2 = pos)!=NULL) {
			LandGraph *lg_child = (LandGraph *) temp.children.GetNext( pos );
			LandInfo *li_child = lg_child->land_info;
			Add( li_child, map_master, lg_child, NOT_FRESH );
			temp.children.RemoveAt( pos2 );
		}
	}
	
}

void LandGraph::Remove( LandInfo *li, MapMaster *map_master ) {
	// note, world always gets ignored b/c its at the highest level.

	// see if its a member of any of the children
	POSITION pos = children.GetHeadPosition();
	for (; pos!=NULL; children.GetNext( pos ) ) {
		LandGraph *lg_child = (LandGraph *) children.GetAt( pos );
		LandInfo *li_child = lg_child->land_info;
		if (li_child == li) {
			// remove it from the list
			children.RemoveAt( pos );

			// pass all of its children on to new parents
			pos = lg_child->children.GetHeadPosition();
			for ( ; pos != NULL; lg_child->children.GetNext( pos ) ) {
				LandGraph *lg_grandchild = (LandGraph *) lg_child->children.GetAt( pos );
				LandInfo *li_grandchild = lg_grandchild->land_info;
				Add( li_grandchild, map_master, lg_grandchild );
			}
			
			// get rid of it and get out
			POSITION pos2 = map_master->loaded_land.Find( li->land );
			if (pos2!=NULL) map_master->loaded_land.RemoveAt( pos2 );

			map_master->ClearCells();
			delete li->land;
			delete li;
			delete lg_child;
			return;
		}
		if (map_master->In( li_child->BoundingBox, li->BoundingBox)) {
			// found a child that the new BoudingBox is in
			lg_child->Remove( li, map_master );

			return;
		}

	}

}
		

void LandGraph::DeleteEntries() {
	POSITION pos = children.GetHeadPosition();
	while (!children.IsEmpty()) {
		LandGraph *lg = (LandGraph *) children.RemoveHead();
		lg->DeleteEntries();
		delete lg->land_info;
		delete lg;
	}

}
		




