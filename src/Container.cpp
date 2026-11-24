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
#include "Objects.h"
#include "Container.h"
#include "Globals.h"
#include "Player.h"
#include "MainFrm.h"
#include "Bag.h"
#include "Inventory.h"
#include "DSound.h"
#include "Obj_hold.h"
#include "ContainerProp.h"

int Container::m_iCnt;
CDSound *Container::m_pSound[Container::st_AllSounds];
Container::Container(CString n) : Scenery( n ), m_pBag( NULL ), m_iLocked( 0 ) {
	m_iNPCInteract = 0;  // don't want NPCs screwin around with these
	m_pBag = new CBag();
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Locked] = new CDSound( "Locked.wav" );
		m_pSound[st_Unlock] = new CDSound( "Unlock.wav" );
	}
}

Container::~Container() { 
	if (m_pBag != NULL) delete m_pBag, m_pBag = NULL;
	m_iCnt--;
	if (m_iCnt==0) {
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
}

IMPLEMENT_SERIAL( Container, Scenery, VERSIONABLE_SCHEMA|3 );

void Container::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Scenery));
	Scenery::Serialize( ar );

	if (ar.IsStoring()) {
		if (m_pBag != NULL) {
			ar << 1 << m_pBag;
		} else ar << 0;
		ar << m_iLocked;
	} else {
		if (nVersion > 1) {
			int iBag;
			ar >> iBag;
			if (iBag) {
				if (m_pBag != NULL) { delete m_pBag;  m_pBag = NULL; }
				ar >> m_pBag;
			}
		}
		if (nVersion > 2) ar >> m_iLocked;
		m_iNPCInteract = 0;  // don't want NPCs screwin around with these
	}
}

CObList &Container::GetItems()
{
	app_assert( m_pBag != NULL);
	return m_pBag->Items(); 
}

int Container::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CContainerProp *pContainer = new CContainerProp();
	pContainer->m_bLocked = m_iLocked;
	pContainer->m_pContainer = this;
	propSheet.AddPage( pContainer );
	propSheet.SetActivePage( propSheet.GetPageIndex( pContainer ) );

	return 1;
}

int Container::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CContainerProp *pContainer = (CContainerProp *) propSheet.GetPage( 0 );
	m_iLocked = pContainer->m_bLocked;

	propSheet.RemovePage( 0 );
	delete pContainer;

	return 1;
}

int Container::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	if (iSignal == 3) { // jam/unjam
		m_iLocked = !m_iLocked;
		UnlockSound();
	}

	if (m_iLocked) {
		return 0;
	}

	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame->m_pInventory == NULL) return 0;
	pMainFrame->m_pInventory->SaveMode();
	pMainFrame->m_pInventory->SetPlayer( pMainFrame->m_pPlayer, 1 ); // force it to items
	pMainFrame->m_pTempInventory = new CInventory( 1 );
	pMainFrame->m_pTempInventory->SetInventory( m_pBag );

	return 1;
}


IMPLEMENT_SERIAL( Chest, Container, VERSIONABLE_SCHEMA|2 );

void Chest::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Container));
	Container::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
		if (nVersion < 2) {
			CObList Items;
			Items.Serialize( ar );
			POSITION POS = Items.GetHeadPosition();
			while (POS != NULL) {
				Object *pObject = (Object *) Items.GetNext( POS );
				m_pBag->AddItem( pObject );
			}
		}
	}
}

Chest::Chest() : Container("Chest") {
	Images = 2;
	moveable = 0;
	image = &m_DDImage;
	obstacle = &m_DDObstacle;
	CreateBitmap();
	m_pBag->m_iBagType = CBag::CHEST;
}

Image Chest::m_DDImage;
Image Chest::m_DDObstacle;
int Chest::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 52, 36 );
		m_DDImage.SetHotPoint( 26, 18 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_CHEST, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}
	Chest::m_DDObstacle.SetObstacle(1);
	Chest::m_DDObstacle.set( 52, 36, 26, 18, IDB_CHEST_OB, 1, 1);

	return 1;
}


IMPLEMENT_SERIAL( Coffin, Container, VERSIONABLE_SCHEMA|1 );

void Coffin::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Container));
	Container::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
}

Coffin::Coffin() : Container("Coffin") {
	Images = 2;
	moveable = 0;
	image = &m_DDImage;
	obstacle = &m_DDObstacle;
	CreateBitmap();
	m_pBag->m_iBagType = CBag::COFFIN;
}

Image Coffin::m_DDImage;
Image Coffin::m_DDObstacle;
int Coffin::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 97, 36 );
		m_DDImage.SetHotPoint( 45, 28 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_COFFIN, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}
	Coffin::m_DDObstacle.SetObstacle(1);
	Coffin::m_DDObstacle.set( 97, 36, 45, 28, IDB_COFFIN_OB, 1, 1);

	return 1;
}


IMPLEMENT_SERIAL( DrakeNest, Container, VERSIONABLE_SCHEMA|1 );

void DrakeNest::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Container));
	Container::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
}

DrakeNest::DrakeNest() : Container("DrakeNest") {
	Images = 1;
	moveable = 0;
	image = obstacle = &m_DDImage;
	CreateBitmap();
	m_pBag->m_iBagType = CBag::DRAKE_NEST;
}

Image DrakeNest::m_DDImage;
int DrakeNest::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 107, 62 );
		m_DDImage.SetHotPoint( 49, 27 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_DRAKE_NEST, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-25, -20, 25, 20) );
	}

	return 1;
}


IMPLEMENT_SERIAL( Barrel, Container, VERSIONABLE_SCHEMA|2 );

void Barrel::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Container));
	Container::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_bRainBarrel;
	} else {
		if (nVersion > 1) ar >> m_bRainBarrel;
		if (m_bRainBarrel) {
			special_name = CString("RainBarrel");
			m_iWhichImageX=1;
		}
	}
}

Barrel::Barrel() : Container("Barrel"), m_bRainBarrel( FALSE ) {
	Images = 2;
	moveable = 0;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_pBag->m_iBagType = CBag::BARREL;
}

Image Barrel::m_DDImage;
int Barrel::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 36, 52 );
		m_DDImage.SetHotPoint( 18, 25 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BARREL, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 36, 52, 18, 25 );
	}

	return 1;
}

int Barrel::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CContainerProp *pContainer = new CContainerProp();
	pContainer->m_bLocked = m_iLocked;
	pContainer->m_pContainer = this;
	pContainer->m_bRainBarrel = m_bRainBarrel;
	pContainer->m_bBarrel = TRUE;
	propSheet.AddPage( pContainer );
	propSheet.SetActivePage( propSheet.GetPageIndex( pContainer ) );

	return 1;
}

int Barrel::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CContainerProp *pContainer = (CContainerProp *) propSheet.GetPage( 0 );
	m_iLocked = pContainer->m_bLocked;
	m_bRainBarrel = pContainer->m_bRainBarrel;
	if (m_bRainBarrel) {
		special_name = CString("RainBarrel");
		m_iWhichImageX=1;
	} else {
		special_name = CString("Barrel");
		m_iWhichImageX=0;
	}

	propSheet.RemovePage( 0 );
	delete pContainer;

	return 1;
}


int Barrel::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	if (m_bRainBarrel) return 1;
	else return Container::ReceiveSignal( iSignal, pPlayer );
}


IMPLEMENT_SERIAL( HighBoy, Container, VERSIONABLE_SCHEMA|2 );

void HighBoy::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Container));
	Container::Serialize( ar );

}

HighBoy::HighBoy() : Container("HighBoy") {
	Images = 2;
	moveable = 0;
	obstacle = image = &m_DDImage;
	CreateBitmap();
	m_pBag->m_iBagType = CBag::BARREL;
}

Image HighBoy::m_DDImage;
int HighBoy::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 37, 74 );
		m_DDImage.SetHotPoint( 19, 67 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_HIGHBOY, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect(CRect(-18, -8, 18, 8) );
	}

	return 1;
}

