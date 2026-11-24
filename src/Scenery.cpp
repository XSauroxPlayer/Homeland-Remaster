#include "stdafx.h"
#include "Homeland.h"

#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "object.h"
#include "bitmap.h"
#include "objects.h"
#include "DSound.h"

extern CObList scenerylist;

IMPLEMENT_SERIAL( Scenery, Object, 1 );
void Scenery::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );
}

Scenery::Scenery( CString n ) : Object( n ) {}


IMPLEMENT_SERIAL( LivePine, Scenery, 1 );
void LivePine::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

LivePine::LivePine() : Scenery("Live Pine Tree") {
	moveable = 0;
 	image =  &m_DDImage;
	Images = 1;
	CreateBitmap();
}

LivePine::~LivePine() {
	RemoveBitmap();
}

Image LivePine::m_DDImage;
Image LivePine::m_DDClearImage;

int LivePine::CreateBitmap() {
	m_DDImage++;
	m_DDClearImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = RED_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 169, 212 );
		m_DDImage.SetHotPoint( 86, 205 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_PINE_LIVE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDClearImage.SetCells( 1, 1 );
		m_DDClearImage.SetSurfaceCnt( m_iShades );
		m_DDClearImage.SetSize( 169, 212 );
		m_DDClearImage.SetHotPoint( 86, 205 );
		for (i=0; i<m_iShades; i++) {
			m_DDClearImage.SetShading( i, m_iShades );
			m_DDClearImage.SetImageID( IDB_PINE_LIVE_CLEAR, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDClearImage.DirectDrawInit();
	}

	return 1;
}

int LivePine::RemoveBitmap() {
	m_DDImage--;
	m_DDClearImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDClearImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

int LivePine::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
					   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) { 
	int iDist = GetShadeNumber( ptTrue, image->m_iTotShades );
	if (iDist < 0) {
		m_iHidden = 1;
		return 0; // don't draw
	} else m_iHidden = 0;

	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? 1 : 0 ; 
	if (iOpaque & DRAWOPAQUE) {
		m_DDImage.m_iWhichSurf = iDist;
		if (m_DDImage.put( pDDSurface, pt, rScreen, iWhichx, iWhichy, 
			iOutline ) == DDERR_SURFACELOST) {	
		}
	} else {
		m_DDClearImage.m_iWhichSurf = iDist;
		if (m_DDClearImage.put( pDDSurface, pt, rScreen, iWhichx, iWhichy, 
			iOutline ) == DDERR_SURFACELOST) {	
		}
	}

	return 0; 
}


IMPLEMENT_SERIAL( TreeWithWeb, Scenery, 1 );
void TreeWithWeb::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

TreeWithWeb::TreeWithWeb() : Scenery("TreeWithWeb") {
	moveable = 0;
 	image =  &m_DDImage;
	Images = 1;
	CreateBitmap();
}

TreeWithWeb::~TreeWithWeb() {
	RemoveBitmap();
}

Image TreeWithWeb::m_DDImage;
Image TreeWithWeb::m_DDClearImage;

int TreeWithWeb::CreateBitmap() {
	m_DDImage++;
	m_DDClearImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = RED_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 207, 224 );
		m_DDImage.SetHotPoint( 101, 212 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TREE_WITH_WEB, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDClearImage.SetCells( 1, 1 );
		m_DDClearImage.SetSurfaceCnt( m_iShades );
		m_DDClearImage.SetSize( 207, 224 );
		m_DDClearImage.SetHotPoint( 101, 212 );
		for (i=0; i<m_iShades; i++) {
			m_DDClearImage.SetShading( i, m_iShades );
			m_DDClearImage.SetImageID( IDB_TREE_WITH_WEB_CLEAR, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDClearImage.DirectDrawInit();
	}

	return 1;
}

int TreeWithWeb::RemoveBitmap() {
	m_DDImage--;
	m_DDClearImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDClearImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

int TreeWithWeb::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
					   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) { 
	int iDist = GetShadeNumber( ptTrue, image->m_iTotShades );
	if (iDist < 0) {
		m_iHidden = 1;
		return 0; // don't draw
	} else m_iHidden = 0;

	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? 1 : 0 ; 
	if (iOpaque & DRAWOPAQUE) {
		m_DDImage.m_iWhichSurf = iDist;
		if (m_DDImage.put( pDDSurface, pt, rScreen, iWhichx, iWhichy, 
			iOutline ) == DDERR_SURFACELOST) {	
		}
	} else {
		m_DDClearImage.m_iWhichSurf = iDist;
		if (m_DDClearImage.put( pDDSurface, pt, rScreen, iWhichx, iWhichy, 
			iOutline ) == DDERR_SURFACELOST) {	
		}
	}

	return 0; 
}


IMPLEMENT_SERIAL( MarkerStone, Scenery, 1 );
void MarkerStone::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

MarkerStone::MarkerStone() : Scenery("MarkerStone") {
	moveable = 0;
	obstacle = image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}

Image MarkerStone::m_DDImage;

int MarkerStone::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 29, 79 );
		m_DDImage.SetHotPoint( 13, 73 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_MARKER_STONE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-15, -10, 15, 10) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Gravestone, Scenery, VERSIONABLE_SCHEMA|2 );
void Gravestone::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iStoneType;
	} else {
		ar >> m_iStoneType;
		if (nVersion < 2) m_iStoneType = 0;
	}

	obstacle = image = &(m_DDImage[m_iStoneType]);
}

Gravestone::Gravestone() : Scenery("Gravestone") {
	moveable = 0;
	m_iStoneType = 0;
	obstacle = image = &(m_DDImage[0]);
	Images = 1;
	CreateBitmap();
}
Gravestone::~Gravestone() {
	RemoveBitmap();
}

Image Gravestone::m_DDImage[6];

void Gravestone::SetImageNum( const int &iNumx, const int &iNumy ) {
	m_iStoneType = iNumy;
	obstacle = image = &(m_DDImage[m_iStoneType]);
	Object::SetImageNum( iNumx, 0 );
}

int Gravestone::CreateBitmap() {
	m_DDImage[0]++;
	if (m_DDImage[0].m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage[0].SetCells( 1, 1 );
		m_DDImage[0].SetSurfaceCnt( m_iShades );
		m_DDImage[0].SetSize( 38, 50 );
		m_DDImage[0].SetHotPoint( 17, 46 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage[0].SetShading( i, m_iShades );
			m_DDImage[0].SetImageID( IDB_GRAVESTONE12, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage[0].DirectDrawInit();
		m_DDImage[0].SetObstacleRect( CRect(-15, -10, 15, 10) );
	}
	m_DDImage[1]++;
	if (m_DDImage[1].m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage[1].SetCells( 1, 1 );
		m_DDImage[1].SetSurfaceCnt( m_iShades );
		m_DDImage[1].SetSize( 48, 48 );
		m_DDImage[1].SetHotPoint( 23, 43 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage[1].SetShading( i, m_iShades );
			m_DDImage[1].SetImageID( IDB_GRAVESTONE4, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage[1].DirectDrawInit();
		m_DDImage[1].SetObstacleRect( CRect(-15, -10, 15, 10) );
	}
	m_DDImage[2]++;
	if (m_DDImage[2].m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage[2].SetCells( 1, 1 );
		m_DDImage[2].SetSurfaceCnt( m_iShades );
		m_DDImage[2].SetSize( 51, 52 );
		m_DDImage[2].SetHotPoint( 22, 48 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage[2].SetShading( i, m_iShades );
			m_DDImage[2].SetImageID( IDB_GRAVESTONE9, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage[2].DirectDrawInit();
		m_DDImage[2].SetObstacleRect( CRect(-15, -10, 15, 10) );
	}
	m_DDImage[3]++;
	if (m_DDImage[3].m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage[3].SetCells( 1, 1 );
		m_DDImage[3].SetSurfaceCnt( m_iShades );
		m_DDImage[3].SetSize( 38, 51 );
		m_DDImage[3].SetHotPoint( 17, 46 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage[3].SetShading( i, m_iShades );
			m_DDImage[3].SetImageID( IDB_GRAVESTONE11, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage[3].DirectDrawInit();
		m_DDImage[3].SetObstacleRect( CRect(-15, -10, 15, 10) );
	}
	m_DDImage[4]++;
	if (m_DDImage[4].m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage[4].SetCells( 1, 1 );
		m_DDImage[4].SetSurfaceCnt( m_iShades );
		m_DDImage[4].SetSize( 75, 65 );
		m_DDImage[4].SetHotPoint( 38, 57 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage[4].SetShading( i, m_iShades );
			m_DDImage[4].SetImageID( IDB_GRAVESTONE3, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage[4].DirectDrawInit();
		m_DDImage[4].SetObstacleRect( CRect(-15, -10, 15, 10) );
	}
	m_DDImage[5]++;
	if (m_DDImage[5].m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage[5].SetCells( 1, 1 );
		m_DDImage[5].SetSurfaceCnt( m_iShades );
		m_DDImage[5].SetSize( 44, 50 );
		m_DDImage[5].SetHotPoint( 19, 44 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage[5].SetShading( i, m_iShades );
			m_DDImage[5].SetImageID( IDB_GRAVESTONE6, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage[5].DirectDrawInit();
		m_DDImage[5].SetObstacleRect( CRect(-15, -10, 15, 10) );
	}

	return 1;
}

int Gravestone::RemoveBitmap() {
	for (int i=0; i<6; i++) (m_DDImage[i])--;
	if (m_DDImage[0].m_iNumInUse == 0) {
		for (int i=0; i<6; i++) (m_DDImage[i]).CleanupDirectDraw();
	}
	image = obstacle = NULL;
	return 1;
}


IMPLEMENT_SERIAL( RockBlue, Scenery, 1 );
void RockBlue::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

RockBlue::RockBlue() : Scenery("RockBlue") {
	moveable = 0;
	obstacle = image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}

Image RockBlue::m_DDImage;

int RockBlue::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 53, 37 );
		m_DDImage.SetHotPoint( 27, 22 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_ROCK_BLUE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-25, -15, 25, 15) );
	}

	return 1;
}


IMPLEMENT_SERIAL( RockBlue2, Scenery, 1 );
void RockBlue2::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

RockBlue2::RockBlue2() : Scenery("RockBlue2") {
	moveable = 0;
	obstacle = image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}

Image RockBlue2::m_DDImage;

int RockBlue2::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 26, 84 );
		m_DDImage.SetHotPoint( 10, 76 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_ROCK_BLUE2, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-10, -10, 10, 10) );
	}

	return 1;
}


IMPLEMENT_SERIAL( RockBlueFormation, Scenery, 1 );
void RockBlueFormation::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

RockBlueFormation::RockBlueFormation() : Scenery("RockBlueFormation") {
	moveable = 0;
	obstacle = image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}

Image RockBlueFormation::m_DDImage;

int RockBlueFormation::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = RED_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 104, 148 );
		m_DDImage.SetHotPoint( 55, 128 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_ROCK_FORMATION, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-50, -25, 50, 25) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Throne, Scenery, 1 );
void Throne::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Throne::Throne() : Scenery("Throne") {
	moveable = 0;
	obstacle = image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}

Image Throne::m_DDImage;

int Throne::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 53, 65 );
		m_DDImage.SetHotPoint( 27, 57 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_THRONE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-25, -15, 25, 15) );
	}

	return 1;
}


IMPLEMENT_SERIAL( LivePineSmall, Scenery, 1 );
void LivePineSmall::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

LivePineSmall::LivePineSmall() : Scenery("Live Pine Tree (Small)") {
	moveable = 0;
 	image =  &m_DDImage;
	Images = 1;
	CreateBitmap();
}
 
LivePineSmall::~LivePineSmall() {
	RemoveBitmap();
}

Image LivePineSmall::m_DDImage;
Image LivePineSmall::m_DDClearImage;

int LivePineSmall::CreateBitmap() {
	m_DDImage++;
	m_DDClearImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = RED_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 114, 139 );
		m_DDImage.SetHotPoint( 56, 134 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_PINE_SMALL, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDClearImage.SetCells( 1, 1 );
		m_DDClearImage.SetSurfaceCnt( m_iShades );
		m_DDClearImage.SetSize( 114, 139 );
		m_DDClearImage.SetHotPoint( 56, 134 );
		for (i=0; i<m_iShades; i++) {
			m_DDClearImage.SetShading( i, m_iShades );
			m_DDClearImage.SetImageID( IDB_PINE_SMALL_CLEAR, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDClearImage.DirectDrawInit();
	}

	return 1;
}

int LivePineSmall::RemoveBitmap() {
	m_DDImage--;
	m_DDClearImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDClearImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

int LivePineSmall::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
					   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) { 
	int iDist = GetShadeNumber( ptTrue, image->m_iTotShades );
	if (iDist < 0) {
		m_iHidden = 1;
		return 0; // don't draw
	} else m_iHidden = 0;

	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? 1 : 0 ; 
	if (iOpaque & DRAWOPAQUE) {
		m_DDImage.m_iWhichSurf = iDist;
		if (m_DDImage.put( pDDSurface, pt, rScreen, iWhichx, iWhichy, 
			iOutline ) == DDERR_SURFACELOST) {	
		}
	} else {
		m_DDClearImage.m_iWhichSurf = iDist;
		if (m_DDClearImage.put( pDDSurface, pt, rScreen, iWhichx, iWhichy, 
			iOutline ) == DDERR_SURFACELOST) {	
		}
	}

	return 0; 
}


IMPLEMENT_SERIAL( DeadPine, Scenery, 1 );
void DeadPine::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

DeadPine::DeadPine() : Scenery("Dead Pine Tree") {
	moveable = 0;
 	image =  &m_DDImage;
	Images = 1;
	CreateBitmap();
}
 
DeadPine::~DeadPine() {
	RemoveBitmap();
}

Image DeadPine::m_DDImage;
Image DeadPine::m_DDClearImage;

int DeadPine::CreateBitmap() {
	m_DDImage++;
	m_DDClearImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = RED_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 107, 223 );
		m_DDImage.SetHotPoint( 57, 218 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_PINE_DEAD, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDClearImage.SetCells( 1, 1 );
		m_DDClearImage.SetSurfaceCnt( m_iShades );
		m_DDClearImage.SetSize( 107, 223 );
		m_DDClearImage.SetHotPoint( 57, 218 );
		for (i=0; i<m_iShades; i++) {
			m_DDClearImage.SetShading( i, m_iShades );
			m_DDClearImage.SetImageID( IDB_PINE_DEAD_CLEAR, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDClearImage.DirectDrawInit();
	}

	return 1;
}

int DeadPine::RemoveBitmap() {
	m_DDImage--;
	m_DDClearImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDClearImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

int DeadPine::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
					   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) { 
	int iDist = GetShadeNumber( ptTrue, image->m_iTotShades );
	if (iDist < 0) {
		m_iHidden = 1;
		return 0; // don't draw
	} else m_iHidden = 0;

	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? 1 : 0 ; 
	if (iOpaque & DRAWOPAQUE) {
		m_DDImage.m_iWhichSurf = iDist;
		if (m_DDImage.put( pDDSurface, pt, rScreen, iWhichx, iWhichy, 
			iOutline ) == DDERR_SURFACELOST) {	
		}
	} else {
		m_DDClearImage.m_iWhichSurf = iDist;
		if (m_DDClearImage.put( pDDSurface, pt, rScreen, iWhichx, iWhichy, 
			iOutline ) == DDERR_SURFACELOST) {	
		}
	}

	return 0; 
}


IMPLEMENT_SERIAL( Shrub, Scenery, 1 );
void Shrub::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iWhich;
	} else {
		ar >> m_iWhich;
	}
 	image =  &m_DDImage[m_iWhich];
}

Shrub::Shrub(int iWhich) : Scenery("Shrub") {
	moveable = 0;
	m_iWhich = iWhich;
 	image =  &m_DDImage[m_iWhich];
	Images = 1;
	CreateBitmap();
}
 
Shrub::~Shrub() {
	RemoveBitmap();
}

Object *Shrub::Duplicate() {
	CRuntimeClass* pRuntimeClass = GetRuntimeClass();
	Object *pNewObject = (Object *) pRuntimeClass->CreateObject();

	Shrub *pShrub = (Shrub *) pNewObject;
	*pNewObject = *this;
	pShrub->m_iWhich = m_iWhich;
	pShrub->image =  &m_DDImage[m_iWhich];

	return pShrub;
}

Image Shrub::m_DDImage[5];

int Shrub::CreateBitmap() {
	for (int i=4; i>=0; i--) {
		m_DDImage[i]++;
		if (m_DDImage[i].m_iNumInUse == 1) {
			//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
			m_iShades = STD_NUM_SHADES;
			m_DDImage[i].SetCells( 1, 1 );
			m_DDImage[i].SetSurfaceCnt( m_iShades );
			int iID;
			switch( i ) {
			case 4:
				m_DDImage[i].SetSize( 23, 21 );
				m_DDImage[i].SetHotPoint( 11, 19 );
				iID = IDB_SHRUB1;
				break;
			case 1:
				m_DDImage[i].SetSize( 26, 20 );
				m_DDImage[i].SetHotPoint( 13, 17 );
				iID = IDB_SHRUB2;
				break;
			case 2:
				m_DDImage[i].SetSize( 32, 20 );
				m_DDImage[i].SetHotPoint( 16, 17 );
				iID = IDB_SHRUB3;
				break;
			case 3:
				m_DDImage[i].SetSize( 20, 16 );
				m_DDImage[i].SetHotPoint( 10, 14 );
				iID = IDB_SHRUB4;
				break;
			case 0:
				m_DDImage[i].SetSize( 51, 42 );
				m_DDImage[i].SetHotPoint( 25, 39 );
				iID = IDB_SHRUB5;
				break;
			default:
				AfxMessageBox( "Error Growing Shrub" );
				break;
			}
			for (int j=0; j<m_iShades; j++) {
				m_DDImage[i].SetShading( j, m_iShades );
				m_DDImage[i].SetImageID( iID, 0, 1, j ); 
			}
			m_DDImage[i].DirectDrawInit();
		}
	}

	return 1;
}

int Shrub::RemoveBitmap() {
	for (int i=0; i<5; i++) {
		m_DDImage[i]--;
	}
	if (m_DDImage[0].m_iNumInUse == 0) {
		for (i=0; i<5; i++) {
			m_DDImage[i].CleanupDirectDraw();
		}
	}
	image = NULL;
	return 1;
}


IMPLEMENT_SERIAL( BigMountain, Scenery, 1 );
void BigMountain::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

BigMountain::BigMountain() : Scenery("Big Mountain") {
	moveable = 0;
 	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}
     
Image BigMountain::m_DDImage;

int BigMountain::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = 1;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 271, 199 );
		m_DDImage.SetHotPoint( 112-6, 87-4 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetColorKey( 127 );  // set transparent color
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_MOUNTAIN_HL, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

IMPLEMENT_SERIAL( IceMountain, Scenery, 1 );
void IceMountain::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

IceMountain::IceMountain() : Scenery("Ice Mountain") {
	moveable = 0;
 	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}
     
Image IceMountain::m_DDImage;

int IceMountain::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = 1;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 271, 199 );
		m_DDImage.SetHotPoint( 112-6, 87-4 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetColorKey( 128 );  // set transparent color
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_MOUNTAIN_ICE, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

IMPLEMENT_SERIAL( IceMountainCave, Scenery, 1 );
void IceMountainCave::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

IceMountainCave::IceMountainCave() : Scenery("Ice Mountain Cave") {
	moveable = 0;
	Images = 2;
	image =  &m_DDImage;
	obstacle = &m_DDObstacle;
	CreateBitmap();
}

IceMountainCave::~IceMountainCave() {
	RemoveBitmap();
}
    
Image IceMountainCave::m_DDImage;
Image IceMountainCave::m_DDObstacle;
Image IceMountainCave::m_DDClearImage;
int IceMountainCave::CreateBitmap() {
	m_DDImage++;
	m_DDClearImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = 1; //STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 271, 199 );
		m_DDImage.SetHotPoint( 112-6, 87-4 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetColorKey( 128 );  // set transparent color
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_MOUNTAIN_ICE_CAVE2, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();

		m_DDClearImage.SetCells( 1, 1 );
		m_DDClearImage.SetSurfaceCnt( m_iShades );
		m_DDClearImage.SetSize( 271, 199 );
		m_DDClearImage.SetHotPoint( 112-6, 87-4 );
		for (i=0; i<m_iShades; i++) {
			m_DDClearImage.SetColorKey( 128 );  // set transparent color
			m_DDClearImage.SetShading( i, m_iShades );
			m_DDClearImage.SetImageID( IDB_MOUNTAIN_ICE_CAVE2_CLEAR, 0, 1, i ); 
		}
		m_DDClearImage.DirectDrawInit();

		m_DDObstacle.SetObstacle(1);
		m_DDObstacle.SetColorKey( 0 );  // set transparent color
		m_DDObstacle.set( 271, 199, 111, 87, IDB_MOUNTAIN_ICE_CAVE2_OB, 1, 1);
	}

	return 1;
}

int IceMountainCave::RemoveBitmap() {
	m_DDImage--;
	m_DDClearImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDClearImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

int IceMountainCave::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
					   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) { 
	int iDist = GetShadeNumber( ptTrue, image->m_iTotShades );
	if (iDist < 0) {
		m_iHidden = 1;
		return 0; // don't draw
	} else m_iHidden = 0;

	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? 1 : 0 ; 
	if (iOpaque & DRAWOPAQUE) {
		m_DDImage.m_iWhichSurf = iDist;
		if (m_DDImage.put( pDDSurface, pt, rScreen, iWhichx, iWhichy, 
			iOutline ) == DDERR_SURFACELOST) {	
		}
	} else {
		m_DDClearImage.m_iWhichSurf = iDist;
		if (m_DDClearImage.put( pDDSurface, pt, rScreen, iWhichx, iWhichy, 
			iOutline ) == DDERR_SURFACELOST) {	
		}
	}

	return 0; 
}


IMPLEMENT_SERIAL( SandMountain, Scenery, 1 );
void SandMountain::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

SandMountain::SandMountain() : Scenery("Sand Mountain") {
	moveable = 0;
 	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}
     
Image SandMountain::m_DDImage;

int SandMountain::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = 1;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 271, 199 );
		m_DDImage.SetHotPoint( 112-6, 87-4 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetColorKey( 191 );  // set transparent color
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_MOUNTAIN_SAND, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( FireMountain, Scenery, 1 );
void FireMountain::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

FireMountain::FireMountain() : Scenery("Fire Mountain") {
	moveable = 0;
 	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}
     
Image FireMountain::m_DDImage;

int FireMountain::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = 1;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 272, 199 );
		m_DDImage.SetHotPoint( 112-5, 87-4 );
		for (int i=0; i<m_iShades; i++) {
			//m_DDImage.SetColorKey( 191 );  // set transparent color
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_MOUNTAIN_FIRE, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( Rocks, Scenery, 1 );
void Rocks::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Rocks::Rocks() : Scenery("Rocks") {
	moveable = 0;
 	obstacle = image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}
     
Image Rocks::m_DDImage;

int Rocks::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 53, 47 );
		m_DDImage.SetHotPoint( 29, 29 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_ROCKS1, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-20, -15, 20, 15) );
	}

	return 1;
}

IMPLEMENT_SERIAL( Rocks2, Scenery, 1 );
void Rocks2::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Rocks2::Rocks2() : Scenery("Rocks2") {
	moveable = 0;
 	obstacle = image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}
     
Image Rocks2::m_DDImage;

int Rocks2::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = 4;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 45, 48 );
		m_DDImage.SetHotPoint( 20, 37 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_ROCKS2, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-20, -10, 20, 10) );
	}

	return 1;
}

IMPLEMENT_SERIAL( DarkPatch, Scenery, 1 );
void DarkPatch::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

DarkPatch::DarkPatch() : Scenery("DarkPatch") {
	moveable = 0;
 	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}
     
Image DarkPatch::m_DDImage;

int DarkPatch::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = 2;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 59, 32 );
		m_DDImage.SetHotPoint( 30, 16 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_DARKPATCH3, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

IMPLEMENT_SERIAL( Flower, Scenery, 1 );
void Flower::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Flower::Flower() : Scenery("Flower") {
	moveable = 0;
	m_iWeight = 4;
 	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}
     
Image Flower::m_DDImage;

int Flower::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = 4;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 28, 21 );
		m_DDImage.SetHotPoint( 20, 10 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_FLOWER, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

IMPLEMENT_SERIAL( Flowers, Scenery, VERSIONABLE_SCHEMA|2 );
void Flowers::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );

	if (ar.IsStoring()) {
		ar << moveable;
	} else {
		if (nVersion > 1) ar >> moveable;
	}
}

Flowers::Flowers() : Scenery("Flowers") {
	moveable = 0;
	m_iWeight = 5;
 	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}
     
Image Flowers::m_DDImage;

int Flowers::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = 4;
		m_DDImage.SetCells( 3, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 63, 33 );
		m_DDImage.SetHotPoint( 30, 16 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_FLOWERS, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( DragonScale, Scenery, 1 );
void DragonScale::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );

	m_bBulkable = TRUE;
}

DragonScale::DragonScale() : Scenery("Dragon Scale") {
	Images = 1;
	moveable = 1;
	m_iValue = 0;
	m_iWeight = 0;
	m_bBulkable = TRUE;
	m_iBulkNum = 0;
	//obstacle = &m_DDObstacle;
	CreateBitmap();
 	image = &m_DDImage;
}
  
Image DragonScale::m_DDImage;
Image DragonScale::m_DDInventoryImage;
int DragonScale::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 21, 17 );
		m_DDImage.SetHotPoint( 10, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_DRAGON_SCALE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();

		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_DRAGON_SCALE_INV, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

int DragonScale::RemoveBitmap() {
	m_DDImage--;
	m_DDInventoryImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDInventoryImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *DragonScale::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage;
}

int DragonScale::CanUseOn( Object *pObject ) { 
	if (pObject->Type() == MAGIC_ACTIVATOR ) {
		return 1;
	}
	return 0; 
}



IMPLEMENT_SERIAL( SnakeSkin, Scenery, 1 );
void SnakeSkin::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );

	m_bBulkable = TRUE;
}

SnakeSkin::SnakeSkin() : Scenery("Snake Skin") {
	moveable = 1;
	m_iValue = 1;
 	m_iWeight = 1;
	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
	m_bBulkable = TRUE;
}
  
Image SnakeSkin::m_DDImage;

int SnakeSkin::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 32, 16 );
		m_DDImage.SetHotPoint( 16, 14 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SNAKESKIN, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( Bed, Scenery, 1 );
void Bed::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Bed::Bed() : Scenery("Bed") {
	moveable = 0;
 	Images = 2;
	image = &m_DDImage;
	obstacle = &m_DDObstacle;
	CreateBitmap();
}

Image Bed::m_DDImage;
Image Bed::m_DDObstacle;
int Bed::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 91, 48 );
		m_DDImage.SetHotPoint( 47, 23 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BED, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		Bed::m_DDObstacle.SetObstacle(1);
		Bed::m_DDObstacle.set( 91, 48, 47, 23, IDB_BED_OB, 2, 1);
	}

	return 1;
}

   
IMPLEMENT_SERIAL( Table, Scenery, 1 );
void Table::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Table::Table() : Scenery("Table") {
	moveable = 0;
 	Images = 2;
	image = &m_DDImage;
	obstacle = &m_DDObstacle;
	CreateBitmap();
}
  
Image Table::m_DDImage;
Image Table::m_DDObstacle;
int Table::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 3, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 103, 63 );
		m_DDImage.SetHotPoint( 50, 42 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TABLE2, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		Table::m_DDObstacle.SetObstacle(1);
		Table::m_DDObstacle.set( 103, 63, 50, 42, IDB_TABLE_OB2, 2, 1);
	}

	return 1;
}

   
IMPLEMENT_SERIAL( TableDesk, Scenery, 1 );
void TableDesk::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

TableDesk::TableDesk() : Scenery("Desk") {
	moveable = 0;
 	Images = 2;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Image TableDesk::m_DDImage;
int TableDesk::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 100, 68 );
		m_DDImage.SetHotPoint( 53, 59 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TABLE_DESK, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-50, -10, 50, 10) );
	}

	return 1;
}

   
IMPLEMENT_SERIAL( TableDinner, Scenery, 1 );
void TableDinner::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

TableDinner::TableDinner() : Scenery("Table") {
	moveable = 0;
 	Images = 2;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Image TableDinner::m_DDImage;
int TableDinner::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 99, 72 );
		m_DDImage.SetHotPoint( 46, 56 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TABLE_DINNER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-50, -20, 50, 20) );
	}

	return 1;
}

   
IMPLEMENT_SERIAL( Bench, Scenery, 1 );
void Bench::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Bench::Bench() : Scenery("Bench") {
	moveable = 0;
 	Images = 2;
	image = &m_DDImage;
	obstacle = &m_DDObstacle;
	CreateBitmap();
}
  
Image Bench::m_DDImage;
Image Bench::m_DDObstacle;
int Bench::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 3, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 103, 63 );
		m_DDImage.SetHotPoint( 50, 42 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BENCH, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDObstacle.SetObstacle(1);
		m_DDObstacle.set( 103, 63, 50, 42, IDB_TABLE_OB2, 2, 1);
	}

	return 1;
}


IMPLEMENT_SERIAL( BookCase, Scenery, 1 );
void BookCase::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );

	if (m_iWhichImageX==1) m_iWhichImageX = 0;
}

BookCase::BookCase() : Scenery("BookCase") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	//&m_DDObstacle;
	CreateBitmap();
}
  
Image BookCase::m_DDImage;
Image BookCase::m_DDObstacle;

int BookCase::CreateBitmap() {
	/*
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 65, 85 );
		m_DDImage.SetHotPoint( 35, 73 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BOOKCASE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		BookCase::m_DDObstacle.SetObstacle(1);
		BookCase::m_DDObstacle.set( 65, 85, 35, 73, IDB_BOOKCASE_OB, 2, 1);
	}
	*/
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 56, 78 );
		m_DDImage.SetHotPoint( 27, 74 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BOOKSHELF, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-27, -10, 27, 10) );
	}

	return 1;
}


IMPLEMENT_SERIAL( IceCrystal, Scenery, 1 );
void IceCrystal::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

IceCrystal::IceCrystal() : Scenery("IceCrystal") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
IceCrystal::~IceCrystal() {
	obstacle = NULL; 
}

Image IceCrystal::m_DDImage;

int IceCrystal::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 52, 99 );
		m_DDImage.SetHotPoint( 23, 91 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_KRYSTALLS, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 52, 99, 23, 91 );
	}

	return 1;
}


IMPLEMENT_SERIAL( Shard, Scenery, 1 );
void Shard::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Shard::Shard() : Scenery("Shard") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_iDelTime = 150;

	m_pSound[st_Shard] = new CDSound( "Shard.wav" );
}
  
int Shard::Do(unsigned long int time , MapMaster * )
{
	ShardSound();
	return 0;
}

Image Shard::m_DDImage;

int Shard::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 15, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 87, 65 );
		m_DDImage.SetHotPoint( 43, 55 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SHARD, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 87, 65, 43, 55 );
	}

	return 1;
}


IMPLEMENT_SERIAL( MagicReceiver, Scenery, 1 );
void MagicReceiver::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

CDSound *MagicReceiver::m_pSound[MagicReceiver::st_AllSounds];
int MagicReceiver::m_iCnt;
int MagicReceiver::m_pVol[MagicReceiver::st_AllSounds];
Object *MagicReceiver::m_pSoundObject[MagicReceiver::st_AllSounds];
MagicReceiver::MagicReceiver() : Scenery("Magic Receiver") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_iDelTime = 100;

	m_iCnt++;
	if (m_iCnt == 1) {
		for (int i=0; i<st_AllSounds; i++) {
			m_pSound[st_Receiver+i] = new CDSound( "Receiver.wav" );
			m_pVol[st_Receiver+i] = -10001;
			m_pSoundObject[st_Receiver+i] = NULL;
		}
	}
	m_iSoundIndex = -1;
}
  
int MagicReceiver::Do(unsigned long int time , MapMaster * )
{
	PlaySound( st_Receiver, 3, m_iSoundIndex, m_pSoundObject, m_pVol );
	return 0;
}

Image MagicReceiver::m_DDImage;

int MagicReceiver::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 8, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 120, 90 );
		m_DDImage.SetHotPoint( 54, 72 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_MAGIC_RECEIVER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 120, 90, 54, 72 );
	}

	return 1;
}


IMPLEMENT_SERIAL( Computer, Scenery, 1 );
void Computer::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Computer::Computer() : Scenery("Computer Desk") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Computer::~Computer() {
	obstacle = NULL; 
}

Image Computer::m_DDImage;

int Computer::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 77, 65 );
		m_DDImage.SetHotPoint( 38, 54 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_COMPUTER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-30, -10, 30, 10) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Harp, Scenery, 1 );
void Harp::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Harp::Harp() : Scenery("Harp") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Harp::~Harp() {
	obstacle = NULL; 
}

Image Harp::m_DDImage;

int Harp::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 29, 80 );
		m_DDImage.SetHotPoint( 8, 75 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_HARP, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-10, -10, 10, 10) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Broom, Scenery, 1 );
void Broom::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Broom::Broom() : Scenery("Broom") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Broom::~Broom() {
	obstacle = NULL; 
}

Image Broom::m_DDImage;

int Broom::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 18, 61 );
		m_DDImage.SetHotPoint( 9, 55 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BROOM, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-10, -2, 7, 2) );
	}

	return 1;
}



IMPLEMENT_SERIAL( CoatOfArms, Scenery, 1 );
void CoatOfArms::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

CoatOfArms::CoatOfArms() : Scenery("Coat of Arms") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
CoatOfArms::~CoatOfArms() {
	obstacle = NULL; 
}

Image CoatOfArms::m_DDImage;

int CoatOfArms::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 65, 38 );
		m_DDImage.SetHotPoint( 33, 65 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_COATOFARMS, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		//m_DDImage.SetObstacleRect( CRect(-10, -2, 7, 2) );
	}

	return 1;
}



IMPLEMENT_SERIAL( CoatOfArmsLong, Scenery, 1 );
void CoatOfArmsLong::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

CoatOfArmsLong::CoatOfArmsLong() : Scenery("Coat of Arms") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
CoatOfArmsLong::~CoatOfArmsLong() {
	obstacle = NULL; 
}

Image CoatOfArmsLong::m_DDImage;

int CoatOfArmsLong::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 65, 91 );
		m_DDImage.SetHotPoint( 33, 91 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_COATOFARMS_LONG, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		//m_DDImage.SetObstacleRect( CRect(-10, -2, 7, 2) );
	}

	return 1;
}



IMPLEMENT_SERIAL( CoatOfArms2, Scenery, 1 );
void CoatOfArms2::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

CoatOfArms2::CoatOfArms2() : Scenery("Coat of Arms") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
CoatOfArms2::~CoatOfArms2() {
	obstacle = NULL; 
}

Image CoatOfArms2::m_DDImage;

int CoatOfArms2::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 79, 37 );
		m_DDImage.SetHotPoint( 40, 65 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_COATOFARMS2, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		//m_DDImage.SetObstacleRect( CRect(-10, -2, 7, 2) );
	}

	return 1;
}



IMPLEMENT_SERIAL( CoatOfArmsLong2, Scenery, 1 );
void CoatOfArmsLong2::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

CoatOfArmsLong2::CoatOfArmsLong2() : Scenery("Coat of Arms") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
CoatOfArmsLong2::~CoatOfArmsLong2() {
	obstacle = NULL; 
}

Image CoatOfArmsLong2::m_DDImage;

int CoatOfArmsLong2::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 79, 107 );
		m_DDImage.SetHotPoint( 40, 107 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_COATOFARMS_LONG2, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		//m_DDImage.SetObstacleRect( CRect(-10, -2, 7, 2) );
	}

	return 1;
}




IMPLEMENT_SERIAL( Bucket, Scenery, 1 );
void Bucket::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Bucket::Bucket() : Scenery("Bucket") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Bucket::~Bucket() {
	obstacle = NULL; 
}

Image Bucket::m_DDImage;

int Bucket::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 20, 22 );
		m_DDImage.SetHotPoint( 10, 17 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BUCKET, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-7, -4, 7, 4) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Crate, Scenery, 1 );
void Crate::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Crate::Crate() : Scenery("Crate") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Crate::~Crate() {
	obstacle = NULL; 
}

Image Crate::m_DDImage;

int Crate::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 45, 49 );
		m_DDImage.SetHotPoint( 20, 40 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_CRATE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-20, -10, 20, 10) );
	}

	return 1;
}


IMPLEMENT_SERIAL( TrainingDummy, Scenery, 1 );
void TrainingDummy::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

TrainingDummy::TrainingDummy() : Scenery("Training Dummy") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
TrainingDummy::~TrainingDummy() {
	obstacle = NULL; 
}

Image TrainingDummy::m_DDImage;

int TrainingDummy::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 36, 86 );
		m_DDImage.SetHotPoint( 24, 84 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TRAINING_DUMMY, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-7, -4, 7, 4) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Logs, Scenery, 1 );
void Logs::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Logs::Logs() : Scenery("Logs") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Logs::~Logs() {
	obstacle = NULL; 
}

Image Logs::m_DDImage;

int Logs::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 74, 37 );
		m_DDImage.SetHotPoint( 38, 24 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_LOGS, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-30, -10, 30, 10) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Logs2, Scenery, 1 );
void Logs2::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Logs2::Logs2() : Scenery("Logs") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Logs2::~Logs2() {
	obstacle = NULL; 
}

Image Logs2::m_DDImage;

int Logs2::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 65, 43 );
		m_DDImage.SetHotPoint( 35, 32 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_LOGS2, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-30, -10, 30, 10) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Well, Scenery, 1 );
void Well::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Well::Well() : Scenery("Well") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Well::~Well() {
	obstacle = NULL; 
}

Image Well::m_DDImage;

int Well::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 79, 94 );
		m_DDImage.SetHotPoint( 43, 84 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_WELL, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-30, -20, 30, 20) );
	}

	return 1;
}


IMPLEMENT_SERIAL( WaterTower, Scenery, 1 );
void WaterTower::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

WaterTower::WaterTower() : Scenery("Water Tower") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
WaterTower::~WaterTower() {
	obstacle = NULL; 
}

Image WaterTower::m_DDImage;

int WaterTower::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 69, 163 );
		m_DDImage.SetHotPoint( 34, 143 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_WATER_TOWER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-35, -25, 35, 25) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Cauldron, Scenery, 1 );
void Cauldron::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Cauldron::Cauldron() : Scenery("Cauldron") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Cauldron::~Cauldron() {
	obstacle = NULL; 
}

Image Cauldron::m_DDImage;

int Cauldron::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 40, 64 );
		m_DDImage.SetHotPoint( 20, 51 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_CAULDRON, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-20, -20, 20, 20) );
	}

	return 1;
}


IMPLEMENT_SERIAL( WeaponRackWide, Scenery, 1 );
void WeaponRackWide::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

WeaponRackWide::WeaponRackWide() : Scenery("WeaponRack") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
WeaponRackWide::~WeaponRackWide() {
	obstacle = NULL; 
}

Image WeaponRackWide::m_DDImage;

int WeaponRackWide::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 79, 70 );
		m_DDImage.SetHotPoint( 44, 58 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_WEAPONRACK_WIDE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-40, -12, 40, 12) );
	}

	return 1;
}


IMPLEMENT_SERIAL( WeaponRackLong, Scenery, 1 );
void WeaponRackLong::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

WeaponRackLong::WeaponRackLong() : Scenery("WeaponRack") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
WeaponRackLong::~WeaponRackLong() {
	obstacle = NULL; 
}

Image WeaponRackLong::m_DDImage;

int WeaponRackLong::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 72, 87 );
		m_DDImage.SetHotPoint( 36, 74 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_WEAPONRACK_LONG, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-20, -20, 20, 20) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Scales, Scenery, 1 );
void Scales::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Scales::Scales() : Scenery("Scales") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Scales::~Scales() {
	obstacle = NULL; 
}

Image Scales::m_DDImage;

int Scales::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 53, 77 );
		m_DDImage.SetHotPoint( 28, 70 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SCALES, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-20, -10, 20, 10) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Globe, Scenery, 1 );
void Globe::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Globe::Globe() : Scenery("Globe") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Globe::~Globe() {
	obstacle = NULL; 
}

Image Globe::m_DDImage;

int Globe::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 50, 66 );
		m_DDImage.SetHotPoint( 26, 57 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_GLOBE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-20, -10, 20, 10) );
	}

	return 1;
}


IMPLEMENT_SERIAL( TV, Scenery, 1 );
void TV::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

TV::TV() : Scenery("TV") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
TV::~TV() {
	obstacle = NULL; 
}

Image TV::m_DDImage;

int TV::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 46, 60 );
		m_DDImage.SetHotPoint( 22, 53 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TV, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-17, -8, 17, 8) );
	}

	return 1;
}


IMPLEMENT_SERIAL( TigerSkin, Scenery, 1 );
void TigerSkin::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

TigerSkin::TigerSkin() : Scenery("Tiger Skin") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
TigerSkin::~TigerSkin() {
	obstacle = NULL; 
}

Image TigerSkin::m_DDImage;

int TigerSkin::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 133, 88 );
		m_DDImage.SetHotPoint( 67, 83 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TANNER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-60, -10, 50, 10) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Sofa, Scenery, 1 );
void Sofa::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Sofa::Sofa() : Scenery("Sofa") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Sofa::~Sofa() {
	obstacle = NULL; 
}

Image Sofa::m_DDImage;

int Sofa::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 66, 69 );
		m_DDImage.SetHotPoint( 36, 44 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SOFA, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-17, -25, 17, 25) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Rack, Scenery, 1 );
void Rack::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Rack::Rack() : Scenery("The Rack") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Rack::~Rack() {
	obstacle = NULL; 
}

Image Rack::m_DDImage;

int Rack::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 80, 86 );
		m_DDImage.SetHotPoint( 41, 60 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_RACK, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-20, -20, 20, 20) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Star, Scenery, 1 );
void Star::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Star::Star() : Scenery("Star") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_iDelTime = 100 * (rand() % 10);
}
  
Star::~Star() {
	obstacle = NULL; 
}

Image Star::m_DDImage;

int Star::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = 1;
		m_DDImage.SetCells( 16, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 37, 35 );
		m_DDImage.SetHotPoint( 16, 16 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_STAR, 0, 1, i ); 
			//m_DDImage.SetColorKey( 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( Spiral, Scenery, 1 );
void Spiral::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Spiral::Spiral() : Scenery("Spiral") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_iDelTime = 200;
}
  
Spiral::~Spiral() {
	obstacle = NULL; 
}

Image Spiral::m_DDImage;

int Spiral::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 16, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 125, 125 );
		m_DDImage.SetHotPoint( 62, 62 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SPIRAL, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 125, 125, 62, 62 );
	}

	return 1;
}


IMPLEMENT_SERIAL( MagicActivator, Scenery, 1 );
void MagicActivator::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iOn;
	} else {
		ar >> m_iOn;
	}
	m_iValue = m_iOn;
	if (m_iOn) {
		obstacle = image = &m_DDImage;
	} else {
		obstacle = image = &m_DDImageOff;
	}
}

MagicActivator::MagicActivator() : Scenery("Activator") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImageOff;
	CreateBitmap();
	m_iDelTime = 100;
	m_iOn = 0;

	m_pSound[st_Activator] = new CDSound( "Activator.wav" );
}
  
int MagicActivator::ReceiveSignal( const int &iSignal, Player *pPlayer ) { 
	if (iSignal != 4) return 0;

	m_iOn = !m_iOn;
	m_iValue = m_iOn;
	if (m_iOn) {
		obstacle = image = &m_DDImage;
	} else {
		obstacle = image = &m_DDImageOff;
	}
	return -1; 
}

int MagicActivator::Do(unsigned long int time , MapMaster * )
{
	if (m_iOn) ActivatorSound();
	else m_pSound[st_Activator]->Stop();
	return 0;
}

Image MagicActivator::m_DDImage;
Image MagicActivator::m_DDImageOff;
int MagicActivator::CreateBitmap() {
	m_DDImage++;
	m_DDImageOff++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 18, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 37, 75 );
		m_DDImage.SetHotPoint( 18, 70 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_MAGIC_ACTIVATOR, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 37, 75, 18, 70 );

		m_DDImageOff.SetCells( 1, 1 );
		m_DDImageOff.SetSurfaceCnt( m_iShades );
		m_DDImageOff.SetSize( 37, 75 );
		m_DDImageOff.SetHotPoint( 18, 70 );
		for (i=0; i<m_iShades; i++) {
			m_DDImageOff.SetShading( i, m_iShades );
			m_DDImageOff.SetImageID( IDB_MAGIC_ACTIVATOR_OFF, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImageOff.DirectDrawInit();
		m_DDImageOff.SetObstacle( 37, 75, 18, 70 );
	}

	return 1;
}

int MagicActivator::RemoveBitmap() {
	m_DDImage--;
	m_DDImageOff--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDImageOff.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}


IMPLEMENT_SERIAL( Rug, Scenery, 1 );
void Rug::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Rug::Rug() : Scenery("Rug - Square") {
	m_iIsRemoveable = -1; // place it beneath everything
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Rug::~Rug() {
	obstacle = NULL; 
}

Image Rug::m_DDImage;
int Rug::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 182, 73 );
		m_DDImage.SetHotPoint( 91, 36 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_RUG, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 182, 73, 91, 36 );
	}

	return 1;
}


IMPLEMENT_SERIAL( Rug2, Scenery, 1 );
void Rug2::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Rug2::Rug2() : Scenery("Rug2 - Round") {
	m_iIsRemoveable = -1; // place it beneath everything
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Rug2::~Rug2() {
	obstacle = NULL; 
}

Image Rug2::m_DDImage;
int Rug2::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 106, 69 );
		m_DDImage.SetHotPoint( 53, 35 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_RUG2, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 106, 69, 53, 35 );
	}

	return 1;
}


IMPLEMENT_SERIAL( Rug3, Scenery, 1 );
void Rug3::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Rug3::Rug3() : Scenery("Rug3 - Tiger") {
	m_iIsRemoveable = -1; // place it beneath everything
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Rug3::~Rug3() {
	obstacle = NULL; 
}

Image Rug3::m_DDImage;
int Rug3::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 143, 61 );
		m_DDImage.SetHotPoint( 77, 32 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_RUG3, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 143, 61, 77, 32 );
	}

	return 1;
}


IMPLEMENT_SERIAL( Rug4, Scenery, 1 );
void Rug4::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Rug4::Rug4() : Scenery("Rug4 - Snowcat") {
	m_iIsRemoveable = -1; // place it beneath everything
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Rug4::~Rug4() {
	obstacle = NULL; 
}

Image Rug4::m_DDImage;
int Rug4::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 143, 61 );
		m_DDImage.SetHotPoint( 77, 32 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_RUG4, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 143, 61, 77, 32 );
	}

	return 1;
}


IMPLEMENT_SERIAL( Column, Scenery, 1 );
void Column::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Column::Column() : Scenery("Column") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Column::~Column() {
	obstacle = NULL; 
}

Image Column::m_DDImage;
int Column::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 26, 57 );
		m_DDImage.SetHotPoint( 12, 49 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_COLUMN, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 26, 57, 12, 49 );
	}

	return 1;
}


IMPLEMENT_SERIAL( Target, Scenery, 1 );
void Target::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Target::Target() : Scenery("Target") {
	moveable = 0;
 	Images = 2;
	image = &m_DDImage;
	obstacle = &m_DDObstacle;
	CreateBitmap();
}
  
Image Target::m_DDImage;
Image Target::m_DDObstacle;
int Target::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 33, 42 );
		m_DDImage.SetHotPoint( 17, 39 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TARGET, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDObstacle.SetObstacle(1);
		m_DDObstacle.set( 33, 42, 17, 39, IDB_TARGET_OB, 1, 1);
	}

	return 1;
}


IMPLEMENT_SERIAL( Trash, Scenery, 1 );
void Trash::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Trash::Trash() : Scenery("Trash") {
	moveable = 1;
 	m_iWeight = 9;
	Images = 1;
	image = &m_DDImage;
	//obstacle = &m_DDObstacle;
	CreateBitmap();
}
  
Image Trash::m_DDImage;
Image Trash::m_DDObstacle;
int Trash::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 4, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 44, 25 );
		m_DDImage.SetHotPoint( 22, 18 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TRASH, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDObstacle.SetObstacle(1);
		m_DDObstacle.set( 44, 25, 22, 18, IDB_TRASH_OB, 4, 1);
	}

	return 1;
}

   

IMPLEMENT_SERIAL( SulpherChunk, Scenery, 1 );
void SulpherChunk::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

SulpherChunk::SulpherChunk() : Scenery("Chunk of Sulfur") {
	moveable = 1;
 	m_iWeight = 1;
	Images = 1;
	image = &m_DDImage;
	//obstacle = &m_DDObstacle;
	CreateBitmap();
}
  
Image SulpherChunk::m_DDImage;
int SulpherChunk::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 22, 12 );
		m_DDImage.SetHotPoint( 10, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SULPHER_CHUNK, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

   

IMPLEMENT_SERIAL( Rope, Scenery, 1 );
void Rope::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Rope::Rope() : Scenery("Rope") {
	moveable = 1;
 	m_iWeight = 13;
	Images = 1;
	image = &m_DDImage;
	//obstacle = &m_DDObstacle;
	CreateBitmap();
}
  
Image Rope::m_DDImage;
Image Rope::m_DDInventoryImage;
int Rope::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 29, 13 );
		m_DDImage.SetHotPoint( 15, 10 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_ROPE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_ROPE, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

int Rope::RemoveBitmap() {
	m_DDImage--;
	m_DDInventoryImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDInventoryImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}



IMPLEMENT_SERIAL( Net, Scenery, 1 );
void Net::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Net::Net() : Scenery("Net") {
	m_iWeight = 13;
	moveable = 1;
 	Images = 1;
	image = &m_DDImage;
	//obstacle = &m_DDObstacle;
	CreateBitmap();
}
  
Image Net::m_DDImage;
Image Net::m_DDInventoryImage;
int Net::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 35, 13 );
		m_DDImage.SetHotPoint( 17, 10 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_NET, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_NET, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

int Net::RemoveBitmap() {
	m_DDImage--;
	m_DDInventoryImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDInventoryImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

 

IMPLEMENT_SERIAL( Gem, Scenery, VERSIONABLE_SCHEMA|2 )
void Gem::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iMaterial;
	} else {
		if (nVersion > 1) ar >> m_iMaterial;
		else m_iMaterial = 0;
		CString szSaveName = special_name;
		int iValue = m_iValue;
		this->SetMaterial( m_iMaterial );
		m_iValue = iValue;
		special_name = szSaveName;
	}
}

Gem::Gem( int iMat ) { 
 	image = &m_DDImage;
	Images = 1;
	SetMaterial( iMat );
	CreateBitmap();
}

Object *Gem::Duplicate() {
	CRuntimeClass* pRuntimeClass = GetRuntimeClass();
	Object *pNewObject = (Object *) pRuntimeClass->CreateObject();

	Gem *pGem = (Gem *) pNewObject;
	*pGem = *this;
	return pGem;
}

void Gem::SetMaterial( const int &iMat) {
	m_iMaterial = iMat;
	SetImageNum( iMat, -1 );

	switch( m_iMaterial ) {
	case SMALL_RUBY:
		m_iValue = 50;
		m_iWeight = 5;
		special_name = CString( "Small Ruby" );
		break;
	case LARGE_RUBY:
		m_iValue = 100;
		m_iWeight = 10;
		special_name = CString( "Large Ruby" );
		break;
	case SMALL_EMERALD:
		m_iValue = 100;
		m_iWeight = 5;
		special_name = CString( "Small Emerald" );
		break;
	case LARGE_EMERALD:
		m_iValue = 200;
		m_iWeight = 10;
		special_name = CString( "Large Emerald" );
		break;
	case SMALL_SAPPHIRE:
		m_iValue = 250;
		m_iWeight = 5;
		special_name = CString( "Small Sapphire" );
		break;
	case LARGE_SAPPHIRE:
		m_iValue = 500;
		m_iWeight = 10;
		special_name = CString( "Large Sapphire" );
		break;
	case SMALL_DIAMOND:
		m_iValue = 1000;
		m_iWeight = 5;
		special_name = CString( "Small Diamond" );
		break;
	case LARGE_DIAMOND:
		m_iValue = 2000;
		m_iWeight = 10;
		special_name = CString( "Large Diamond" );
		break;
	default:
		m_iValue = 50;
		m_iWeight = 5;
		special_name = CString( "Small Ruby" );
	}

}

Gem &Gem::operator=(const Gem &gem) {
	SetMaterial( gem.m_iMaterial );
	m_iValue = gem.m_iValue;
	return *this;
}

Image Gem::m_DDImage;
int Gem::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 9, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 16 );
		m_DDImage.SetHotPoint( 8, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_GEM, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( BlueStone, Scenery, 1 );
void BlueStone::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

BlueStone::BlueStone() : Scenery("BlueStone") {
	m_iWeight = 5;
	moveable = 1;
 	Images = 1;
	image = &m_DDImage;
	//obstacle = &m_DDObstacle;
	CreateBitmap();
}
  
Image BlueStone::m_DDImage;
Image BlueStone::m_DDInventoryImage;
int BlueStone::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 18, 16 );
		m_DDImage.SetHotPoint( 9, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BLUESTONE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_BLUESTONE, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

int BlueStone::RemoveBitmap() {
	m_DDImage--;
	m_DDInventoryImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDInventoryImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}


IMPLEMENT_SERIAL( StoneOfNight, Scenery, 1 );
void StoneOfNight::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

StoneOfNight::StoneOfNight() : Scenery("Stone of Night") {
	m_iWeight = 5;
	moveable = 1;
 	Images = 1;
	image = &m_DDImage;
	//obstacle = &m_DDObstacle;
	CreateBitmap();
}
  
Image StoneOfNight::m_DDImage;
Image StoneOfNight::m_DDInventoryImage;
int StoneOfNight::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 18, 16 );
		m_DDImage.SetHotPoint( 9, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_STONEOFNIGHT, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_STONEOFNIGHT, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

int StoneOfNight::RemoveBitmap() {
	m_DDImage--;
	m_DDInventoryImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDInventoryImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}


IMPLEMENT_SERIAL( WineCask, Scenery, 1 );
void WineCask::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

WineCask::WineCask() : Scenery("Winecask") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Image WineCask::m_DDImage;
int WineCask::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 76, 89 );
		m_DDImage.SetHotPoint( 36, 82 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_WINECASK, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -24, -3, 28, 4) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Anvil, Scenery, 1 );
void Anvil::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Anvil::Anvil() : Scenery("Anvil") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Image Anvil::m_DDImage;
int Anvil::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 43, 49 );
		m_DDImage.SetHotPoint( 21, 43 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_ANVIL, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -15, -15, 15, 15) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Bones, Scenery, 1 );
void Bones::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Bones::Bones() : Scenery("Bones") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Image Bones::m_DDImage;
int Bones::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 30, 21 );
		m_DDImage.SetHotPoint( 16, 16 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BONES, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -3, -3, 3, 3) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Bones2, Scenery, 1 );
void Bones2::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );
}

Bones2::Bones2() : Scenery("Bones") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
}
  
Image Bones2::m_DDImage;
int Bones2::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 62, 26 );
		m_DDImage.SetHotPoint( 22, 11 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BONES2, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -30, -15, 30, 15) );
	}

	return 1;
}


IMPLEMENT_SERIAL( DisplayCase, Scenery, 1 );

void DisplayCase::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iCaseType;
	} else {
		ar >> m_iCaseType;
	}

	SetImageNum( m_iWhichImageX, m_iCaseType );
}

void DisplayCase::SetImageNum( const int &iNumx, const int &iNumy ) {
	m_iCaseType = iNumy;
	if (iNumy == 0) obstacle = image = &m_DDImageLong;
	else obstacle = image = &m_DDImageWide;
	Object::SetImageNum( iNumx, 0 );
}

DisplayCase::DisplayCase() : Scenery("Display Case") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImageLong;
	m_iCaseType = 0;
	CreateBitmap();
}

Object *DisplayCase::Duplicate() {
	DisplayCase *pCase = (DisplayCase *) Object::Duplicate();
	pCase->m_iCaseType = m_iCaseType;
	pCase->SetImageNum( m_iWhichImageX, m_iCaseType );

	return pCase;
}
  
Image DisplayCase::m_DDImageLong;
Image DisplayCase::m_DDImageWide;
int DisplayCase::CreateBitmap() {
	m_DDImageLong++;
	if (m_DDImageLong.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImageLong.SetCells( 1, 1 );
		m_DDImageLong.SetSurfaceCnt( m_iShades );
		m_DDImageLong.SetSize( 86, 91 );
		m_DDImageLong.SetHotPoint( 50, 66 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImageLong.SetShading( i, m_iShades );
			m_DDImageLong.SetImageID( IDB_DISPLAY_CASE_LONG, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImageLong.DirectDrawInit();
		m_DDImageLong.SetObstacleRect( CRect( -20, -20, 20, 20) );
	}
	m_DDImageWide++;
	if (m_DDImageWide.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImageWide.SetCells( 1, 1 );
		m_DDImageWide.SetSurfaceCnt( m_iShades );
		m_DDImageWide.SetSize( 92, 68 );
		m_DDImageWide.SetHotPoint( 50, 56 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImageWide.SetShading( i, m_iShades );
			m_DDImageWide.SetImageID( IDB_DISPLAY_CASE_WIDE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImageWide.DirectDrawInit();
		m_DDImageWide.SetObstacleRect( CRect( -45, -20, 30, 20) );
	}

	return 1;
}


int DisplayCase::RemoveBitmap() {
	m_DDImageLong--;
	m_DDImageWide--;
	if (m_DDImageLong.m_iNumInUse == 0) {
		m_DDImageLong.CleanupDirectDraw();
		m_DDImageWide.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}



