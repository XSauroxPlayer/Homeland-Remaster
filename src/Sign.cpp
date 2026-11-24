#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"
#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "object.h"
#include "bitmap.h"
#include "Objects.h"
#include "Sign.h"
#include "BookProp.h"
#include "TalkWnd.h"
#include "Items.h"
#include "TimeOfDay.h"
#include "DSound.h"


IMPLEMENT_SERIAL( Sign, Object, VERSIONABLE_SCHEMA|2 );

void Sign::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	if (ar.IsLoading() && nVersion < 2) {
		ar.SerializeClass(RUNTIME_CLASS(Scenery));
		ar.SerializeClass(RUNTIME_CLASS(Object));
		Object::Serialize( ar );
	} else {
		ar.SerializeClass(RUNTIME_CLASS(Object));
		Object::Serialize( ar );
	}

	//ar.SerializeClass(RUNTIME_CLASS(Scenery));
	//Scenery::Serialize( ar );
}

Sign::Sign(CString n) : Object( n ) {
	Images = 1;
	image = &m_DDImage;
	moveable = 0;
	CreateBitmap();
}

Sign::~Sign() {
	image = NULL;
}

Image Sign::m_DDImage;
int Sign::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 4, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 25, 40 );
		m_DDImage.SetHotPoint( 12, 60 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SIGN, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( Book, Scenery, VERSIONABLE_SCHEMA|9 );

void Book::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	// override for now
	m_iNPCInteract = 0;

	if (ar.IsLoading() && nVersion < 7) {
		ar.SerializeClass(RUNTIME_CLASS(Scenery));
		ar.SerializeClass(RUNTIME_CLASS(Object));
		Object::Serialize( ar );
	} else {
		ar.SerializeClass(RUNTIME_CLASS(Object));
		Object::Serialize( ar );
	}

	//int nVersion;
	//if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	//ar.SerializeClass(RUNTIME_CLASS(Scenery));
	//Scenery::Serialize( ar );

	if (ar.IsStoring()) {
		ar << MessageNodeName;
		m_Items.Serialize( ar );
		ar << moveable;
		ar << m_szMessageFileName;
		ar << m_iRandSeed;
		ar << m_szBitmapFileName;
	} else {
		if (nVersion < 2) {
			special_name = CString("Book");
		} else if (nVersion < 3) {
			CString szDummy;
			ar >> szDummy;
		} else {
			ar >> MessageNodeName;
		}
		if (nVersion > 3) {
			while (!m_Items.IsEmpty()) delete m_Items.RemoveTail();
			m_Items.Serialize( ar );
		}
		if (nVersion > 4) {
			ar >> moveable;
			if (!moveable) {
				image = &m_DDImage[!moveable];
			}
		}
		if (nVersion > 5) {
			ar >> m_szMessageFileName;
		} else m_szMessageFileName = CString("Books.smb");
		if (nVersion > 7) ar >> m_iRandSeed;
		if (nVersion > 8) ar >> m_szBitmapFileName;
		else m_szBitmapFileName = CString("Book.bmp");
		if (m_szBitmapFileName == CString("")) m_szBitmapFileName = CString("Book.bmp");
	}

	// override for now
	m_iNPCInteract = 0;
}

Book::Book(CString n) : Object( n ) {
	Images = 1;
	image = &m_DDImage[0];
	CreateBitmap();
	m_iWeight = 13;
	m_iNPCInteract = 0;
	m_iRandSeed = 1;
	m_szBitmapFileName = CString("");
}

Book::~Book() {
	RemoveBitmap();
	image = NULL;

	// clear out items
	while (!m_Items.IsEmpty()) delete m_Items.RemoveTail();
}

Image Book::m_DDImage[2];
Image Book::m_DDInventoryImage;
int Book::CreateBitmap() {
	m_DDImage[0]++;
	m_DDImage[1]++;
	m_DDInventoryImage++;
	if (m_DDImage[0].m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage[0].SetCells( 4, 1 );
		m_DDImage[0].SetSurfaceCnt( m_iShades );
		m_DDImage[0].SetSize( 29, 18 );
		m_DDImage[0].SetHotPoint( 13, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage[0].SetShading( i, m_iShades );
			m_DDImage[0].SetImageID( IDB_BOOK, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage[0].DirectDrawInit();
		m_DDImage[1].SetCells( 1, 1 );
		m_DDImage[1].SetSurfaceCnt( m_iShades );
		m_DDImage[1].SetSize( 33, 50 );
		m_DDImage[1].SetHotPoint( 16, 45 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage[1].SetShading( i, m_iShades );
			m_DDImage[1].SetImageID( IDB_BOOK_STANDING, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage[1].DirectDrawInit();
		m_DDInventoryImage.SetCells( 4, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_BOOK1, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

int Book::RemoveBitmap() {
	m_DDImage[0]--;
	m_DDImage[1]--;
	m_DDInventoryImage--;
	if (m_DDImage[0].m_iNumInUse == 0) {
		m_DDImage[0].CleanupDirectDraw();
		m_DDImage[1].CleanupDirectDraw();
		m_DDInventoryImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Book::GetInventoryImage() {
	return &m_DDInventoryImage;
}

int Book::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CBookProp *pBook = new CBookProp();
	pBook->m_szNodeName = MessageNodeName;
	pBook->m_szFileName = m_szMessageFileName;
	pBook->m_pBook = this;
	pBook->m_bStand = !moveable;
	pBook->m_szBitmap = m_szBitmapFileName;

	propSheet.AddPage( pBook );
	propSheet.SetActivePage( propSheet.GetPageIndex( pBook ) );

	return 1;
}

int Book::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CBookProp *pBook = (CBookProp *) propSheet.GetPage( 0 );
	int iOldMoveable = moveable;
	MessageNodeName = pBook->m_szNodeName;
	moveable = !pBook->m_bStand;
	if (moveable != iOldMoveable) image = &m_DDImage[!moveable];
	m_szMessageFileName = pBook->m_szFileName;
	m_szBitmapFileName = pBook->m_szBitmap;

	propSheet.RemovePage( 0 );
	delete pBook;

	return 1;
}


int Book::Use( Player *pPlayer, int iVal ) { 
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (pMainFrame->build_mode) {
		OnProperties();
	} else {
		if (pMainFrame->m_bStatusing) {
			WPARAM wParam;
			LPARAM lParam;
			wParam = VK_ESCAPE;
			lParam = (LPARAM) 0;
			CWnd *pWnd = (CWnd *) pMainFrame->m_pStatusWnd;
			if (pWnd != NULL) 
				pWnd->PostMessage( WM_KEYDOWN, wParam, lParam );
		}
		if (pMainFrame->m_bEquiping) { // feed the ESC onward
			WPARAM wParam;
			LPARAM lParam;
			wParam = VK_ESCAPE;
			lParam = (LPARAM) 0;
			CWnd *pWnd = (CWnd *) pMainFrame->m_pEquipWnd;
			if (pWnd != NULL) 
				pWnd->PostMessage( WM_KEYDOWN, wParam, lParam );
		}
		if (pMainFrame->m_bSkillsing) { // feed the ESC onward
			WPARAM wParam;
			LPARAM lParam;
			wParam = VK_ESCAPE;
			lParam = (LPARAM) 0;
			CWnd *pWnd = (CWnd *) pMainFrame->m_pSkillsWnd;
			if (pWnd != NULL) 
				pWnd->PostMessage( WM_KEYDOWN, wParam, lParam );
		}
		CTalkWnd *pTalk = new CTalkWnd( pMainFrame->traveller, this, pMainFrame );
	}

	return 2; // don't delete when used in hand
}

IMPLEMENT_SERIAL( Whistle, Book, VERSIONABLE_SCHEMA|1 );

void Whistle::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
	m_szBitmapFileName = CString("Blank.bmp");
}

Whistle::Whistle(CString n) : Book( n ) {
	Images = 1;
	image = &m_DDImage;
	CreateBitmap();
	m_iWeight = 2;
	m_szBitmapFileName = CString("Blank.bmp");
}

Whistle::~Whistle() {
	RemoveBitmap();
	image = NULL;
}

Image Whistle::m_DDImage;
Image Whistle::m_DDInventoryImage;
int Whistle::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 27, 17 );
		m_DDImage.SetHotPoint( 13, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_WHISTLE, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage++;
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_WHISTLE, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

int Whistle::RemoveBitmap() {
	m_DDImage--;
	m_DDInventoryImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDInventoryImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Whistle::GetInventoryImage() {
	return &m_DDInventoryImage;
}


IMPLEMENT_SERIAL( Picture, Book, VERSIONABLE_SCHEMA|2 );

void Picture::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iWhichImage;
	} else {
		if (nVersion > 1) 
			ar >> m_iWhichImage;
	}

	if (MessageNodeName == "") {
		MessageNodeName = CString("PICTURE");
		m_szMessageFileName = CString("Books.smb");
	}
	image = &m_DDImage[ m_iWhichImage ];
	m_szBitmapFileName = CString("Blank.bmp");
}

Picture::Picture(CString n) : Book( n ) {
	moveable = 0;
	Images = 1;
	CreateBitmap();
	m_iWeight = 2;
	SetImage( 0 );
	m_szBitmapFileName = CString("Blank.bmp");
}

Picture::~Picture() {
	RemoveBitmap();
	image = NULL;
}

Image Picture::m_DDImage[7];
int Picture::CreateBitmap() {
	m_DDImage[0]++;
	m_DDImage[1]++;
	m_DDImage[2]++;
	m_DDImage[3]++;
	m_DDImage[4]++;
	m_DDImage[5]++;
	m_DDImage[6]++;
	if (m_DDImage[0].m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage[0].SetCells( 1, 1 );
		m_DDImage[0].m_iNoColorKey = 0;
		m_DDImage[0].SetSurfaceCnt( m_iShades );
		m_DDImage[0].SetSize( 49, 89 );
		m_DDImage[0].SetHotPoint( 28, 89 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage[0].SetShading( i, m_iShades );
			m_DDImage[0].SetImageID( IDB_PICTURE1B, 0, 1, i ); 
		}
		m_DDImage[0].DirectDrawInit();

		m_DDImage[1].SetCells( 1, 1 );
		m_DDImage[1].m_iNoColorKey = 1;
		m_DDImage[1].SetSurfaceCnt( m_iShades );
		m_DDImage[1].SetSize( 62, 44 );
		m_DDImage[1].SetHotPoint( 31, 65 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage[1].SetShading( i, m_iShades );
			m_DDImage[1].SetImageID( IDB_PICTURE1, 0, 1, i ); 
		}
		m_DDImage[1].DirectDrawInit();

		m_DDImage[2].SetCells( 1, 1 );
		m_DDImage[2].m_iNoColorKey = 1;
		m_DDImage[2].SetSurfaceCnt( m_iShades );
		m_DDImage[2].SetSize( 62, 44 );
		m_DDImage[2].SetHotPoint( 31, 65 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage[2].SetShading( i, m_iShades );
			m_DDImage[2].SetImageID( IDB_PICTURE2, 0, 1, i ); 
		}
		m_DDImage[2].DirectDrawInit();

		m_DDImage[3].SetCells( 1, 1 );
		m_DDImage[3].m_iNoColorKey = 1;
		m_DDImage[3].SetSurfaceCnt( m_iShades );
		m_DDImage[3].SetSize( 62, 44 );
		m_DDImage[3].SetHotPoint( 31, 65 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage[3].SetShading( i, m_iShades );
			m_DDImage[3].SetImageID( IDB_PIC_TOWER, 0, 1, i ); 
		}
		m_DDImage[3].DirectDrawInit();

		m_DDImage[4].SetCells( 1, 1 );
		m_DDImage[4].m_iNoColorKey = 0;
		m_DDImage[4].SetSurfaceCnt( m_iShades );
		m_DDImage[4].SetSize( 49, 89 );
		m_DDImage[4].SetHotPoint( 28, 89 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage[4].SetShading( i, m_iShades );
			m_DDImage[4].SetImageID( IDB_PICTURE2B, 0, 1, i ); 
		}
		m_DDImage[4].DirectDrawInit();

		m_DDImage[5].SetCells( 1, 1 );
		m_DDImage[5].m_iNoColorKey = 1;
		m_DDImage[5].SetSurfaceCnt( m_iShades );
		m_DDImage[5].SetSize( 41, 44 );
		m_DDImage[5].SetHotPoint( 20, 65 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage[5].SetShading( i, m_iShades );
			m_DDImage[5].SetImageID( IDB_PICTURE4, 0, 1, i ); 
		}
		m_DDImage[5].DirectDrawInit();

		m_DDImage[6].SetCells( 1, 1 );
		m_DDImage[6].m_iNoColorKey = 1;
		m_DDImage[6].SetSurfaceCnt( m_iShades );
		m_DDImage[6].SetSize( 62, 44 );
		m_DDImage[6].SetHotPoint( 31, 65 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage[6].SetShading( i, m_iShades );
			m_DDImage[6].SetImageID( IDB_PIC_DRAGON, 0, 1, i ); 
		}
		m_DDImage[6].DirectDrawInit();
	}

	return 1;
}

int Picture::RemoveBitmap() {
	for (int i=0; i<7; i++) m_DDImage[i]--;
	if (m_DDImage[0].m_iNumInUse == 0) {
		for (int i=0; i<7; i++) m_DDImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

void Picture::SetImage( const int &iWhich ) { 
	m_iWhichImage = iWhich;  
	image = &m_DDImage[ iWhich ]; 
	if (iWhich==0 || iWhich==1 && GetSpecialName()==CString("Chalkboard")) name = CString("Picture");
	if (iWhich==2 && GetSpecialName()==CString("Picture")) name = CString("Chalkboard");
}

Picture &Picture::operator=(const Picture &picture) {
	SetImage( picture.m_iWhichImage );

	return *this;
}

Object *Picture::Duplicate() {
	CRuntimeClass* pRuntimeClass = GetRuntimeClass();
	Object *pNewObject = (Object *) pRuntimeClass->CreateObject();

	Picture *pPicture = (Picture *) pNewObject;
	*pPicture = *this;
	return pPicture;
}


IMPLEMENT_SERIAL( Altar, Book, VERSIONABLE_SCHEMA|3 );
void Altar::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	if (ar.IsLoading() && nVersion < 2) {
		ar.SerializeClass(RUNTIME_CLASS(Scenery));
		ar.SerializeClass(RUNTIME_CLASS(Object));
		Object::Serialize( ar );
	} else {
		ar.SerializeClass(RUNTIME_CLASS(Book));
		Book::Serialize( ar );
	}

	if (ar.IsStoring()) {
		ar << m_iAltarType;
	} else {
		if (nVersion > 2) ar >> m_iAltarType;
	}

	SetImageNum( m_iWhichImageX, m_iAltarType );

	if (MessageNodeName == "") {
		MessageNodeName = CString("ALTAR");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

void Altar::SetImageNum( const int &iNumx, const int &iNumy ) {
	m_iAltarType = iNumy;
	if (iNumy == LOL) obstacle = image = &m_DDImageLOL;
	else if (iNumy == DEAD) obstacle = image = &m_DDImageDead;
	else if (iNumy == EGG) obstacle = image = &m_DDImageEgg;
	else if (iNumy == TREE) obstacle = image = &m_DDImageTree;
	else obstacle = image = &m_DDImageDruid;
	Object::SetImageNum( iNumx, 0 );
}

void Altar::GetImageNum( int &iNumx, int &iNumy ) {
	if (iNumx >= 0) {
		iNumx = m_iWhichImageX;
	}
	if (iNumy >= 0) {
		iNumy = m_iAltarType;
	}
}

Altar::Altar() : Book("Altar") {
	moveable = 0;
 	Images = 1;
	m_iAltarType = LOL;
	obstacle = image = &m_DDImageLOL;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}

Altar::~Altar() {
	RemoveBitmap();
}

Image Altar::m_DDImageLOL;
Image Altar::m_DDImageDead;
Image Altar::m_DDImageDruid;
Image Altar::m_DDImageEgg;
Image Altar::m_DDImageTree;
int Altar::CreateBitmap() {
	m_DDImageLOL++;
	if (m_DDImageLOL.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImageLOL.SetCells( 1, 1 );
		m_DDImageLOL.SetSurfaceCnt( m_iShades );
		m_DDImageLOL.SetSize( 32, 74 );
		m_DDImageLOL.SetHotPoint( 16, 70 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImageLOL.SetShading( i, m_iShades );
			m_DDImageLOL.SetImageID( IDB_ALTAR_LOL, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImageLOL.DirectDrawInit();
		m_DDImageLOL.SetObstacleRect( CRect( -10, -15, 10, 15) );
	}
	m_DDImageDead++;
	if (m_DDImageDead.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImageDead.SetCells( 1, 1 );
		m_DDImageDead.SetSurfaceCnt( m_iShades );
		m_DDImageDead.SetSize( 141, 114 );
		m_DDImageDead.SetHotPoint( 75, 100 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImageDead.SetShading( i, m_iShades );
			m_DDImageDead.SetImageID( IDB_ALTAR_DEAD, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImageDead.DirectDrawInit();
		m_DDImageDead.SetObstacleRect( CRect( -55, -25, 40, 25) );
	}
	m_DDImageDruid++;
	if (m_DDImageDruid.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImageDruid.SetCells( 1, 1 );
		m_DDImageDruid.SetSurfaceCnt( m_iShades );
		m_DDImageDruid.SetSize( 104, 148 );
		m_DDImageDruid.SetHotPoint( 55, 128 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImageDruid.SetShading( i, m_iShades );
			m_DDImageDruid.SetImageID( IDB_ROCK_FORMATION, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImageDruid.DirectDrawInit();
		m_DDImageDruid.SetObstacleRect( CRect(-50, -25, 50, 25) );
	}
	m_DDImageEgg++;
	if (m_DDImageEgg.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImageEgg.SetCells( 1, 1 );
		m_DDImageEgg.SetSurfaceCnt( m_iShades );
		m_DDImageEgg.SetSize( 75, 56 );
		m_DDImageEgg.SetHotPoint( 38, 40 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImageEgg.SetShading( i, m_iShades );
			m_DDImageEgg.SetImageID( IDB_DRAGONS_EGG, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImageEgg.DirectDrawInit();
		m_DDImageEgg.SetObstacleRect( CRect(-35, -16, 35, 16) );
	}
	m_DDImageTree++;
	if (m_DDImageTree.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImageTree.SetCells( 1, 1 );
		m_DDImageTree.SetSurfaceCnt( m_iShades );
		m_DDImageTree.SetSize( 219, 290 );
		m_DDImageTree.SetHotPoint( 106, 279 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImageTree.SetShading( i, m_iShades );
			m_DDImageTree.SetImageID( IDB_TREE_OAK, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImageTree.DirectDrawInit();
		m_DDImageTree.SetObstacleRect( CRect(-35, -16, 35, 16) );
	}

	return 1;
}

int Altar::RemoveBitmap() {
	m_DDImageLOL--;
	m_DDImageDead--;
	m_DDImageDruid--;
	m_DDImageEgg--;
	m_DDImageTree--;
	if (m_DDImageLOL.m_iNumInUse == 0) {
		m_DDImageLOL.CleanupDirectDraw();
		m_DDImageDead.CleanupDirectDraw();
		m_DDImageDruid.CleanupDirectDraw();
		m_DDImageEgg.CleanupDirectDraw();
		m_DDImageTree.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}


IMPLEMENT_SERIAL( Gong, Book, VERSIONABLE_SCHEMA|1 );
void Gong::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );

	obstacle = image = &m_DDImage;

	if (ar.IsStoring()) {
	} else {
	}

	if (MessageNodeName == "") {
		MessageNodeName = CString("GONG");
		m_szMessageFileName = CString("Dead.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");
}

Gong::Gong() : Book("Gong") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
Image Gong::m_DDImage;
int Gong::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 48, 71 );
		m_DDImage.SetHotPoint( 23, 69 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_GONG, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -20, -6, 20, 6) );
	}

	return 1;
}

IMPLEMENT_SERIAL( StatueBow, Book, VERSIONABLE_SCHEMA|3 );
void StatueBow::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	if (ar.IsLoading() && nVersion < 2) {
		ar.SerializeClass(RUNTIME_CLASS(Scenery));
		ar.SerializeClass(RUNTIME_CLASS(Object));
		Object::Serialize( ar );
	} else {
		ar.SerializeClass(RUNTIME_CLASS(Book));
		Book::Serialize( ar );
	}

	if (ar.IsStoring()) {
		ar << m_iStatueType;
	} else {
		if (nVersion > 2) ar >> m_iStatueType;
	}

	SetImageNum( m_iWhichImageX, m_iStatueType );

	if (MessageNodeName == "") {
		MessageNodeName = CString("STATUE");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

StatueBow::StatueBow() : Book("Statue") {
	moveable = 0;
 	Images = 1;
	image = obstacle = &m_DDImage;
	m_iStatueType = HUMAN;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}

StatueBow::~StatueBow() {
	RemoveBitmap();
}

void StatueBow::SetImageNum( const int &iNumx, const int &iNumy ) {
	m_iStatueType = iNumy;
	if (iNumy == HUMAN) obstacle = image = &m_DDImage;
	else if (iNumy == REAP) obstacle = image = &m_DDImageReap;
	else obstacle = image = &m_DDImageLOL;
	Object::SetImageNum( iNumx, 0 );
}
  
Image StatueBow::m_DDImage;
Image StatueBow::m_DDImageReap;
Image StatueBow::m_DDImageLOL;
int StatueBow::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 47, 71 );
		m_DDImage.SetHotPoint( 22, 64 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_STATUES_BOW, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -15, -15, 20, 15) );
	}
	m_DDImageReap++;
	if (m_DDImageReap.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImageReap.SetCells( 1, 1 );
		m_DDImageReap.SetSurfaceCnt( m_iShades );
		m_DDImageReap.SetSize( 60, 122 );
		m_DDImageReap.SetHotPoint( 22, 112 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImageReap.SetShading( i, m_iShades );
			m_DDImageReap.SetImageID( IDB_STATUE_REAP, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImageReap.DirectDrawInit();
		m_DDImageReap.SetObstacleRect( CRect( -15, -15, 20, 15) );
	}
	m_DDImageLOL++;
	if (m_DDImageReap.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImageLOL.SetCells( 1, 1 );
		m_DDImageLOL.SetSurfaceCnt( m_iShades );
		m_DDImageLOL.SetSize( 136, 168 );
		m_DDImageLOL.SetHotPoint( 70, 137 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImageLOL.SetShading( i, m_iShades );
			m_DDImageLOL.SetImageID( IDB_STATUE_LOL, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImageLOL.DirectDrawInit();
		m_DDImageLOL.SetObstacleRect( CRect( -80, -50, 70, 60) );
	}

	return 1;
}

int StatueBow::RemoveBitmap() {
	m_DDImage--;
	m_DDImageReap--;
	m_DDImageLOL--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDImageReap.CleanupDirectDraw();
		m_DDImageLOL.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}



IMPLEMENT_SERIAL( StatueDragon, Book, VERSIONABLE_SCHEMA|2 );
void StatueDragon::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	if (ar.IsLoading() && nVersion < 2) {
		ar.SerializeClass(RUNTIME_CLASS(Scenery));
		ar.SerializeClass(RUNTIME_CLASS(Object));
		Object::Serialize( ar );
	} else {
		ar.SerializeClass(RUNTIME_CLASS(Book));
		Book::Serialize( ar );
	}
	image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("STATUE_DRAGON");
		m_szMessageFileName = CString("Winds.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

StatueDragon::StatueDragon() : Book("Statue of Dragon") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
StatueDragon::~StatueDragon() {
	obstacle = NULL; 
}

Image StatueDragon::m_DDImage;
int StatueDragon::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 213, 181 );
		m_DDImage.SetHotPoint( 95, 160 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_DRAGON_STATUE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -75, -15, 75, 15) );
	}

	return 1;
}


IMPLEMENT_SERIAL( StatueChangeling, Book, VERSIONABLE_SCHEMA|2 );
void StatueChangeling::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	if (ar.IsLoading() && nVersion < 2) {
		ar.SerializeClass(RUNTIME_CLASS(Scenery));
		ar.SerializeClass(RUNTIME_CLASS(Object));
		Object::Serialize( ar );
	} else {
		ar.SerializeClass(RUNTIME_CLASS(Book));
		Book::Serialize( ar );
	}
	image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("STATUE_CHANGELING");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

StatueChangeling::StatueChangeling() : Book("Statue of Changeling") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
StatueChangeling::~StatueChangeling() {
	obstacle = NULL; 
}

Image StatueChangeling::m_DDImage;
int StatueChangeling::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 119, 103 );
		m_DDImage.SetHotPoint( 61, 71 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_STATUE_CHANGELING, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -60, -30, 60, 30) );
	}

	return 1;
}



IMPLEMENT_SERIAL( StatueArcher, Book, VERSIONABLE_SCHEMA|1 );
void StatueArcher::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );
	image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("STATUE");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

StatueArcher::StatueArcher() : Book("Statue") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
StatueArcher::~StatueArcher() {
	obstacle = NULL; 
}

Image StatueArcher::m_DDImage;
int StatueArcher::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 48, 144 );
		m_DDImage.SetHotPoint( 26, 135 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_STATUE_ARCHER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -20, -20, 15, 15) );
	}

	return 1;
}



IMPLEMENT_SERIAL( StatueUg, Book, VERSIONABLE_SCHEMA|1 );
void StatueUg::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );
	image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("STATUE");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

StatueUg::StatueUg() : Book("Statue") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
StatueUg::~StatueUg() {
	obstacle = NULL; 
}

Image StatueUg::m_DDImage;
int StatueUg::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 106, 100 );
		m_DDImage.SetHotPoint( 55, 85 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_STATUE_UG, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -50, -20, 50, 20) );
	}

	return 1;
}



IMPLEMENT_SERIAL( StatueSnowCat, Book, VERSIONABLE_SCHEMA|1 );
void StatueSnowCat::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );
	image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("STATUE");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

StatueSnowCat::StatueSnowCat() : Book("Statue") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
StatueSnowCat::~StatueSnowCat() {
	obstacle = NULL; 
}

Image StatueSnowCat::m_DDImage;
int StatueSnowCat::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 81, 92 );
		m_DDImage.SetHotPoint( 41, 67 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_STATUE_SNOWCAT, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -20, -30, 20, 30) );
	}

	return 1;
}


IMPLEMENT_SERIAL( StatueIceBrother, Book, VERSIONABLE_SCHEMA|1 );
void StatueIceBrother::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );
	image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("STATUE");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

StatueIceBrother::StatueIceBrother() : Book("Statue") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
StatueIceBrother::~StatueIceBrother() {
	obstacle = NULL; 
}

Image StatueIceBrother::m_DDImage;
int StatueIceBrother::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 135, 153 );
		m_DDImage.SetHotPoint( 80, 130 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_STATUE_ICE_BROTHER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -15, -30, 15, 30) );
	}

	return 1;
}


IMPLEMENT_SERIAL( StatueAxeor, Book, VERSIONABLE_SCHEMA|1 );
void StatueAxeor::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );
	image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("STATUE");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

StatueAxeor::StatueAxeor() : Book("Statue") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
StatueAxeor::~StatueAxeor() {
	obstacle = NULL; 
}

Image StatueAxeor::m_DDImage;
int StatueAxeor::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 85, 146 );
		m_DDImage.SetHotPoint( 50, 138 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_STATUE_AXEOR, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -20, -20, 15, 15) );
	}

	return 1;
}



IMPLEMENT_SERIAL( StatueDancer, Book, VERSIONABLE_SCHEMA|1 );
void StatueDancer::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );
	image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("STATUE");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

StatueDancer::StatueDancer() : Book("Statue") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
StatueDancer::~StatueDancer() {
	obstacle = NULL; 
}

Image StatueDancer::m_DDImage;
int StatueDancer::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 98, 133 );
		m_DDImage.SetHotPoint( 58, 122 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_STATUE_DANCER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -20, -20, 15, 15) );
	}

	return 1;
}



IMPLEMENT_SERIAL( StatueMelcor, Book, VERSIONABLE_SCHEMA|1 );
void StatueMelcor::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );
	image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("STATUE");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

StatueMelcor::StatueMelcor() : Book("Statue") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
StatueMelcor::~StatueMelcor() {
	obstacle = NULL; 
}

Image StatueMelcor::m_DDImage;
int StatueMelcor::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 58, 79 );
		m_DDImage.SetHotPoint( 39, 73 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_STATUE_MELCOR, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -20, -20, 15, 15) );
	}

	return 1;
}



IMPLEMENT_SERIAL( StatueSacrifice, Book, VERSIONABLE_SCHEMA|1 );
void StatueSacrifice::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );
	image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("STATUE");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

StatueSacrifice::StatueSacrifice() : Book("Statue") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
StatueSacrifice::~StatueSacrifice() {
	obstacle = NULL; 
}

Image StatueSacrifice::m_DDImage;
int StatueSacrifice::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 179, 125 );
		m_DDImage.SetHotPoint( 83, 118 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_STATUE_SACRIFICE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -90, -20, 95, 20) );
	}

	return 1;
}



IMPLEMENT_SERIAL( ComputerDesk, Book, VERSIONABLE_SCHEMA|1 );
void ComputerDesk::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );
	image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("COMPUTER");
		m_szMessageFileName = CString("Winds.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

ComputerDesk::ComputerDesk() : Book("Computer Desk") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
ComputerDesk::~ComputerDesk() {
	obstacle = NULL; 
}

Image ComputerDesk::m_DDImage;
int ComputerDesk::CreateBitmap() {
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



IMPLEMENT_SERIAL( Fountain, Book, VERSIONABLE_SCHEMA|2 );
void Fountain::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );
	image = &m_DDImage;
	obstacle = &m_DDObstacle;

	if (MessageNodeName == "") {
		MessageNodeName = CString("FOUNTAIN");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

Fountain::Fountain() : Book("Fountain") {
	moveable = 0;
 	Images = 2;
	image = &m_DDImage;
	obstacle = &m_DDObstacle;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
Image Fountain::m_DDImage;
Image Fountain::m_DDObstacle;
int Fountain::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 99, 91 );
		m_DDImage.SetHotPoint( 53, 73 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_FOUNTAIN, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDObstacle.SetObstacle(1);
		m_DDObstacle.set( 99, 91, 53, 73, IDB_FOUNTAIN_OB, 1, 1);
	}

	return 1;
}


IMPLEMENT_SERIAL( Forge, Book, VERSIONABLE_SCHEMA|2 );
void Forge::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );
	obstacle = image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("FOUNTAIN");
		m_szMessageFileName = CString("Books.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

Forge::Forge() : Book("Forge") {
	moveable = 0;
 	Images = 2;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
Image Forge::m_DDImage;
int Forge::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 69, 44 );
		m_DDImage.SetHotPoint( 31, 35 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_FORGE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 69, 44, 31, 35 );
	}

	return 1;
}


IMPLEMENT_SERIAL( Sulpher, Book, VERSIONABLE_SCHEMA|1 );
void Sulpher::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );
	obstacle = image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("SULPHER");
		m_szMessageFileName = CString("Buolkaloch.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

Sulpher::Sulpher() : Book("Sulfur") {
	moveable = 0;
 	Images = 2;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_szBitmapFileName = CString("Blank.bmp");
}
  
Image Sulpher::m_DDImage;
int Sulpher::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 34, 43 );
		m_DDImage.SetHotPoint( 15, 35 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SULPHER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 34, 43, 15, 35 );
	}

	return 1;
}


IMPLEMENT_SERIAL( Letter, Book, VERSIONABLE_SCHEMA|1 );

void Letter::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Book));
	Book::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
	m_szBitmapFileName = CString("Blank.bmp");
}

Letter::Letter(CString n) : Book( n ) {
	Images = 1;
	image = &(Book::m_DDImage[0]);
	CreateBitmap();
	m_iWeight = 3;
	m_iWhichImageX = 3;
	m_szBitmapFileName = CString("Blank.bmp");
}

Letter::~Letter() {
	image = NULL;
}

int Letter::CreateBitmap() {
	(Book::m_DDImage[0])++;
	if (Book::m_DDImage[0].m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		Book::m_DDImage[0].SetCells( 4, 1 );
		Book::m_DDImage[0].SetSurfaceCnt( m_iShades );
		Book::m_DDImage[0].SetSize( 29, 18 );
		Book::m_DDImage[0].SetHotPoint( 13, 8 );
		for (int i=0; i<m_iShades; i++) {
			Book::m_DDImage[0].SetShading( i, m_iShades );
			Book::m_DDImage[0].SetImageID( IDB_BOOK, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		Book::m_DDImage[0].DirectDrawInit();
		Book::m_DDInventoryImage++;
		Book::m_DDInventoryImage.SetCells( 4, 1 );
		Book::m_DDInventoryImage.SetSurfaceCnt( 1 );
		Book::m_DDInventoryImage.SetSize( 36, 33 );
		Book::m_DDInventoryImage.SetHotPoint( 0, 0 );
		Book::m_DDInventoryImage.SetShading( 0, 1 );
		Book::m_DDInventoryImage.SetImageID( IDB_INV_BOOK1, 0, 1, 0 ); 
		Book::m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}



IMPLEMENT_SERIAL( Clock, Object, VERSIONABLE_SCHEMA|2 );
void Clock::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	if (ar.IsLoading() && nVersion < 2) {
		ar.SerializeClass(RUNTIME_CLASS(Scenery));
		ar.SerializeClass(RUNTIME_CLASS(Object));
		Object::Serialize( ar );
	} else {
		ar.SerializeClass(RUNTIME_CLASS(Object));
		Object::Serialize( ar );
	}

	//ar.SerializeClass(RUNTIME_CLASS(Scenery));
	//Scenery::Serialize( ar );
}

Clock::Clock() : Object("Clock") {
	moveable = 0;
 	Images = 2;
	image = &m_DDImage;
	obstacle = &m_DDObstacle;
	CreateBitmap();

	m_pSound[st_Clock] = new CDSound( "Clock.wav" );
}
  
Clock::~Clock() {
	obstacle = NULL; 
	for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;

	// remove it from Do list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	POSITION POS = pMainFrame->DoObjects.Find( this );
	if (POS != NULL) pMainFrame->DoObjects.RemoveAt( POS );
}

Image Clock::m_DDImage;
Image Clock::m_DDObstacle;
int Clock::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 33, 88 );
		m_DDImage.SetHotPoint( 17, 82 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_CLOCK, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDObstacle.SetObstacle(1);
		m_DDObstacle.set( 33, 88, 17, 82, IDB_CLOCK_OB, 1, 1);
	}

	return 1;
}

CString Clock::GetSpecialName() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	CString szDesc( "Clock: " );

	szDesc += pMainFrame->m_pTimeOfDay->m_szTimeOfDay;
	return szDesc;
}

void Clock::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	// add it to Do list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	
	if (!pMainFrame->DoObjects.Find( this )) pMainFrame->DoObjects.AddHead( this );
}



IMPLEMENT_SERIAL( Hourglass, Object, VERSIONABLE_SCHEMA|1 );
void Hourglass::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );
}

Hourglass::Hourglass() : Object("Magic Timepiece") {
	moveable = 1;
 	Images = 1;
	image = &m_DDImage;
	CreateBitmap();
}
  
Image Hourglass::m_DDImage;
Image Hourglass::m_DDInventoryImage;
int Hourglass::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 15, 15 );
		m_DDImage.SetHotPoint( 7, 12 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_HOURGLASS2, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_HOURGLASS, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

int Hourglass::RemoveBitmap() {
	m_DDImage--;
	m_DDInventoryImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDInventoryImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

CString Hourglass::GetSpecialName() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	CString szDesc( "Magic Timepiece: " );

	szDesc += pMainFrame->m_pTimeOfDay->m_szTimeOfDay;
	return szDesc;
}



IMPLEMENT_SERIAL( Void, Book, VERSIONABLE_SCHEMA|2 );

void Void::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	if (ar.IsLoading() && nVersion < 2) {
		ar.SerializeClass(RUNTIME_CLASS(Scenery));
		ar.SerializeClass(RUNTIME_CLASS(Object));
		Object::Serialize( ar );
	} else {
		ar.SerializeClass(RUNTIME_CLASS(Book));
		Book::Serialize( ar );
	}
	image = &m_DDImage;

	if (MessageNodeName == "") {
		MessageNodeName = CString("VOID");
		m_szMessageFileName = CString("Winds.smb");
	}
	m_szBitmapFileName = CString("Blank.bmp");

}

Void::Void() : Book("Void") {
	moveable = 0;
 	Images = 1;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_iDelTime = 100;

	m_pSound[st_Void] = new CDSound( "Void.wav" );
	m_szBitmapFileName = CString("Blank.bmp");
}
  
Void::~Void() {
	obstacle = NULL;
	for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	
	// remove it from Do list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	POSITION POS = pMainFrame->DoObjects.Find( this );
	if (POS != NULL) pMainFrame->DoObjects.RemoveAt( POS );
}

void Void::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	// add it to Do list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	
	if (!pMainFrame->DoObjects.Find( this )) pMainFrame->DoObjects.AddHead( this );
}

int Void::Do(unsigned long int time , MapMaster * )
{
	VoidSound();
	return 0;
}

Shard::~Shard() {
	obstacle = NULL; 
	for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;

	// remove it from Do list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	POSITION POS = pMainFrame->DoObjects.Find( this );
	if (POS != NULL) pMainFrame->DoObjects.RemoveAt( POS );
}

void Shard::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	// add it to Do list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	
	if (!pMainFrame->DoObjects.Find( this )) pMainFrame->DoObjects.AddHead( this );
}

MagicActivator::~MagicActivator() {
	RemoveBitmap();
	obstacle = NULL; 
	for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;

	// remove it from Do list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	POSITION POS = pMainFrame->DoObjects.Find( this );
	if (POS != NULL) pMainFrame->DoObjects.RemoveAt( POS );
}

void MagicActivator::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	// add it to Do list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	
	if (!pMainFrame->DoObjects.Find( this )) pMainFrame->DoObjects.AddHead( this );
}

MagicReceiver::~MagicReceiver() {
	obstacle = NULL; 
	m_iCnt--;
	if (m_iCnt == 0) {
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	} else {
		if (m_iSoundIndex >= 0)	{
			CDSound **pSound = GetSound();
			m_pVol[	m_iSoundIndex ] = -10001;
			pSound[m_iSoundIndex]->Stop();
			m_pSoundObject[m_iSoundIndex] = NULL;
		}
	}


	// remove it from Do list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	POSITION POS = pMainFrame->DoObjects.Find( this );
	if (POS != NULL) pMainFrame->DoObjects.RemoveAt( POS );
}

void MagicReceiver::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	// add it to Do list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	
	if (!pMainFrame->DoObjects.Find( this )) pMainFrame->DoObjects.AddHead( this );
}

Image Void::m_DDImage;
int Void::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 18, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 50, 89 );
		m_DDImage.SetHotPoint( 22, 84 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_VOID, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -20, -5, 20, 5 ) );
	}

	return 1;
}

