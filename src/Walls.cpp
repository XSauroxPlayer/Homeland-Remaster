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
#include "bitmap.h"
#include "walls.h"
#include "DIBitmap.h"
#include "DSound.h"
#include "DDEdit.h"
#include "Globals.h"
#include "DMouse.h"
#include "Map.h"
#include "Obj_Hold.h"
#include "Player.h"
#include "WallProp.h"
#include "MagicProperties.h"
#include "Container.h"


//*******************************************************************
// Walls
//*******************************************************************

int Wall::m_iCnt;
CDSound *Wall::m_pSound[Wall::st_AllSounds];
Wall::Wall( CString n ) : Object( n ) {
	//enum { NODOOR, OPEN, CLOSED, LOCKED };
	Images = 2;
	m_iState = 0;
	moveable = 0;
	m_iLockable = -1;
	damage = -1;
	m_iMaterial = 0;
	m_iStoreNum = -1;
	m_pTransparentImage = NULL;
	m_bLocked = FALSE;
	m_iSecretDoor = 0;
	m_iLightSoluble = 0;
	m_iIllusion = 0;

	m_cWhere |= WATER_OBJECT; // walls can be placed on water ;)

	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_OpenDoor] = new CDSound( "DoorOpen.wav" );
		m_pSound[st_OpenDoor2] = new CDSound( "DoorOpen.wav" );
		m_pSound[st_OpenDoor3] = new CDSound( "DoorOpen.wav" );
		m_pSound[st_CloseDoor] = new CDSound( "DoorClose.wav" );
		m_pSound[st_CloseDoor2] = new CDSound( "DoorClose.wav" );
		m_pSound[st_CloseDoor3] = new CDSound( "DoorClose.wav" );
		m_pSound[st_Locked] = new CDSound( "Locked.wav" );
		m_pSound[st_Locked2] = new CDSound( "Locked.wav" );
		m_pSound[st_UnlockDoor] = new CDSound( "Unlock.wav" );
		m_pSound[st_UnlockDoor2] = new CDSound( "Unlock.wav" );
	}
}

Object *Wall::Duplicate() {
	CRuntimeClass* pRuntimeClass = GetRuntimeClass();
	Object *pNewObject = (Object *) pRuntimeClass->CreateObject();

	Wall *pWall = (Wall *) pNewObject;
	*pWall = *this;
	return pWall;
}

Wall::~Wall() {
	m_iCnt--;
	if (m_iCnt==0) {
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
}

Wall &Wall::operator=(const Wall &wall) {
	this->SetMaterial( wall.m_iMaterial );
	m_iState = wall.m_iState;
	m_iLockable = wall.m_iLockable;
	damage = wall.damage;
	m_iStoreNum = wall.m_iStoreNum;
	m_bLocked = wall.m_bLocked;
	m_iSecretDoor = wall.m_iSecretDoor;

	return *this;
};

int Wall::TryOpenDoor() {
	return 1;
}

int Wall::TryCloseDoor() {
	if (m_pHolder == NULL) return 0;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	CObList Ignore;
	Ignore.AddHead( this );
	ObjectHolder *pOH = 
		pMainFrame->map_master->GetCollisionPartner( this, m_pHolder->pos, Ignore, 1 );
	if (pOH != NULL) return 0;

	return 1;
}

int Wall::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CWallProp *pWall = new CWallProp();
	pWall->m_iLockable = m_iLockable;
	pWall->m_iMaterial = m_iMaterial;
	pWall->m_iIllusion = m_iIllusion;
	pWall->m_iStoreNumber = m_iStoreNum;
	pWall->m_iNoDoor = m_iState;
	pWall->m_iSecret = m_iSecretDoor;
	pWall->m_iKeyNum = m_iKeyNum;
	
	propSheet.AddPage( pWall );
	propSheet.SetActivePage( propSheet.GetPageIndex( pWall ) );

	return 1;
}

int Wall::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CWallProp *pWall = (CWallProp *) propSheet.GetPage( 0 );
	m_iLockable = pWall->m_iLockable;
	m_iMaterial = pWall->m_iMaterial;
	m_iIllusion = pWall->m_iIllusion;
	m_iStoreNum = pWall->m_iStoreNumber;
	m_iState = pWall->m_iNoDoor ;
	m_iSecretDoor = pWall->m_iSecret;
	m_iKeyNum = pWall->m_iKeyNum;
	if (m_iState == LOCKED) m_bLocked = 1;
	else m_bLocked = 0;
	UpdateState( m_iState );

	propSheet.RemovePage( 0 );
	delete pWall;

	return 1;
}

/*
int Wall::Properties() {
	if (!IsBuildMode()) return 0;

	int &wix = image->whichx;
	int &wox = obstacle->whichx;
	CWallImageSelection dlg( this ); 
	int iSaveKey = m_iKeyNum;

	//Invoke the dialog box
	if (dlg.DoModal() == IDOK) {
		if (iSaveKey != m_iKeyNum) {
			// update KeyList
			CObList &m_KeyList = GetMainFrame()->m_KeyList;
			if (iSaveKey >= 0) {
				POSITION POS = m_KeyList.GetHeadPosition();
				while (POS != NULL) {
					KeyStorage *pKeyStorage = (KeyStorage *) m_KeyList.GetNext( POS );
					if (pKeyStorage->m_iKeyNum == iSaveKey) {
						POSITION POS2 = pKeyStorage->Attachments.Find( this );
						if (POS2 != NULL) pKeyStorage->Attachments.RemoveAt( POS2 );
						POS = NULL;
					}
				}
			}

			// put in new one
			POSITION POS = m_KeyList.GetHeadPosition();
			while (POS != NULL) {
				KeyStorage *pKeyStorage = (KeyStorage *) m_KeyList.GetNext( POS );
				if (pKeyStorage->m_iKeyNum == m_iKeyNum) {
					pKeyStorage->Attachments.AddHead( this );
					POS = NULL;
				}
			}
		}
	}

	return 1;
}
*/

int Wall::ReceiveSignal( const int &iSig, Player *pPlayer ) {
	
	int iSignal = iSig;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (iSignal == 3) { // lock/unlock
		if (m_iState >= CLOSED && TryOpenDoor()) {
			m_bLocked = !m_bLocked;
			UnlockSound();
			if (!m_bLocked) {
				m_iState = OPEN;
				OpenDoorSound();
				SetImageNum( 2, -1 );
			} else 	SetImageNum( 1, -1 );
		} else if (TryCloseDoor()) {
			m_iState = CLOSED;
			SetImageNum( 1, -1 );
			CloseDoorSound();
			m_bLocked = !m_bLocked;
			UnlockSound();
		}
		return 1;
	}

	if (iSignal == 4) { //lock only
		if (m_iState != CLOSED) {
			m_iState = CLOSED;
			SetImageNum( 1, -1 );
			CloseDoorSound();
		}
		if (m_bLocked != 1) {
			m_bLocked = 1;
			UnlockSound();
		}
	}

	if (m_bLocked) {
		LockedSound();
		return 1;
	}

	// correct for old locked states
	if (m_iState == LOCKED) m_iState = CLOSED;

	if (iSignal == -1) { // switch state signal
		if (m_iState == OPEN) iSignal = CLOSED;
		if (m_iState == CLOSED) iSignal = OPEN;
	}

	if (iSignal == CLOSED && m_iState == OPEN && m_iLockable!=2 && TryCloseDoor()) {
		m_iState = CLOSED;
		CloseDoorSound();
		SetImageNum( 1, -1 );
		return 1;
	}
	if (iSignal == OPEN && m_iState == CLOSED && m_iLockable!=2 && TryOpenDoor()) {
		m_iState = OPEN;
		OpenDoorSound(); 
		SetImageNum( 2, -1 );
		return 1;
	}

	LockedSound();
	return 1;
}

void Wall::UpdateState( const int &iState ) {
	m_iState = iState;
	if (m_iLockable < 0) { // just a wall
		if (m_iState < 0 || m_iState > 1) m_iState = 0;
		SetImageY( m_iState );
	} else {
		if (m_iState == NODOOR) SetImageNum( 0, -1 );
		else if (m_iState == OPEN) SetImageNum( 2, -1 );
		else if (m_iState == CLOSED) SetImageNum( 1, -1 );
		else if (m_iState == LOCKED) SetImageNum( 1, -1 );
		else SetImageNum( 0, -1 );
	}
}

int Wall::ResetDirectDrawImage() {
	return Object::ResetDirectDrawImage();
}

void Wall::SetImage(const int &x, const int &y) {
	// sets the image randomly for WALLS (non-illusionary) (not DOORS)
	// all have three sets of images in x
	int iWhichX = 0, iWhichY = -1;
	GetImageNum( iWhichX, iWhichY );
	if (m_iLockable < 0 && iWhichX!=6 ) 
		SetImageNum( 0, -1 );
		//image->whichx = obstacle->whichx = ::rand() % 3; 
}

void Wall::SetImageX( const int &whichx ) {
	SetImageNum( whichx, -1 );
}

void Wall::SetImageY( const int &whichy ) {
	SetImageNum( -1, whichy );
}

void Wall::SetImageXY( const int &whichx, const int &whichy ) {
	SetImageNum( whichx, whichy );
}

IMPLEMENT_SERIAL( Wall, Object, VERSIONABLE_SCHEMA|10 );
 
void Wall::Serialize(CArchive& ar) {
	int nVersion = 10; // storing writes the schema in IMPLEMENT_SERIAL
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	if (nVersion > 9) {
		if (ar.IsStoring()) {
			ar << m_iKeyNum;
		} else {
			ar >> m_iKeyNum;
			if (m_iKeyNum >= 0) {
				GetMainFrame()->AddToKeys( this );
			}
		}
	} else {
		if (ar.IsLoading() && nVersion < 8) {
			ar.SerializeClass(RUNTIME_CLASS(Scenery));
			ar.SerializeClass(RUNTIME_CLASS(Object));
			Object::Serialize( ar );
		} else {
			ar.SerializeClass(RUNTIME_CLASS(Object));
			Object::Serialize( ar );
		}
	}

	//ar.SerializeClass(RUNTIME_CLASS(Scenery));
	//Scenery::Serialize( ar );
	
	if (ar.IsStoring()) {
		ar << image->whichx;
		ar << m_iState;
		ar << m_iLockable;
		ar << m_iMaterial;
		ar << m_iStoreNum;
		ar << m_bLocked;
		ar << m_iSecretDoor;
		ar << m_iIllusion;
	} else {

		int imagenumx;
		ar >> imagenumx;
		if (nVersion < 4 && m_iLockable < 0) imagenumx = 0; // walls

		SetImageNum( imagenumx, -1 );
		//image->whichx = obstacle->whichx = imagenumx;
		ar >> m_iState;
		ar >> m_iLockable;
		if (nVersion < 4 && m_iLockable >= 0) SetImageNum( -1, 0 );

		UpdateState( m_iState );
		if (nVersion > 1) {
			int m_iMat;
			ar >> m_iMat;
			if (nVersion < 9) {
				if (m_iMat == 0 || m_iMat == 2 || m_iMat == 3 || m_iMat == 5 || m_iMat == 6)
					m_iMat = 0;
			}
			SetMaterial( m_iMat );
		}
		if (nVersion > 2) {
			ar >> m_iStoreNum;
		}
		if (nVersion > 4) {
			ar >> m_bLocked;
		}
		if (nVersion > 5) {
			ar >> m_iSecretDoor;
		}
		if (nVersion > 6) {
			ar >> m_iIllusion;
		}
	}
}


// ****************** Brick Walls

IMPLEMENT_SERIAL( FrontWall, Wall, 1 );
void FrontWall::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Wall));
	Wall::Serialize( ar );
}
IMPLEMENT_SERIAL( SideWall, Wall, 1 );
void SideWall::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Wall));
	Wall::Serialize( ar );
}
IMPLEMENT_SERIAL( Peg, Wall, 1 );
void Peg::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Wall));
	Wall::Serialize( ar );
}
IMPLEMENT_SERIAL( Tile, Wall, 1 );
void Tile::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Wall));
	Wall::Serialize( ar );
}

// this should be global... anyone can use it
int GetShadePercentage( CPoint3D pt /*not reference*/, const CPoint3D &ptRef ) {
	// viewable screen is 402 by 346 (or so)
	// half of this is 201 by 173 for the radii
	// 201^2 ~ 40000     173^2 ~ 30000
	
	// offset from the reference... could be any light source
	pt -= ptRef;
	pt.x += pt.y; // b/c we're in screen coodinates, must offset

	// now expand elliptically... this is probly too slow
	pt.x *= pt.x;  pt.y *= pt.y;  pt.z *= pt.z;
	pt.x *= 100;  pt.y *= 100;  pt.z *= 100;
	return pt.x / 60000 + pt.y / 40000 + pt.z / 10000;
}


IMPLEMENT_SERIAL( FrontWallBrick, FrontWall, 1 );
void FrontWallBrick::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FrontWall));
	FrontWall::Serialize( ar );

	m_iWhichImageX = m_iWhichImageY = 0; // for historical reasons, we must reset this
}

FrontWallBrick::FrontWallBrick() : FrontWall("Front Wall") {
	if (!GetMainFrame()->m_bMajorLoad)
		SetMaterial( 0 );

	obstacle = &m_DDObstacle;
}

FrontWallBrick::~FrontWallBrick() {
}

void FrontWallBrick::SetMaterial( const int &iMat ) {
	m_iMaterial = iMat;
	if (m_iMaterial == 4) m_iLightSoluble = 1;
	SetImageNum( m_iWhichImageX, m_iWhichImageY );
}

int FrontWallBrick::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
					   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) { 
	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	//int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? 1 : 0 ; 
	int iOutline = 0 ; 

	{  
		// check if cell should be hidden
		CPoint3D ptTrueNew( ptTrue );
		int iDistLower = GetShadeNumber( ptTrueNew, PegBrick::SHADES ); 
		ptTrueNew.y -= 10;
		int iDistUpper = GetShadeNumber( ptTrueNew, PegBrick::SHADES ); 
		if (iDistLower < 0 && iDistUpper < 0) {
			m_iHidden = 1;
			return 0; // don't draw
		} else m_iHidden = 0;
	}
	
	for (int i=0; i<4; i++) {
		int iDx = - (32 * 4) / 2  + i * 32 + 16;
		CPoint3D ptTrueNew( ptTrue ), ptNew( pt );
		ptTrueNew.x += iDx;  ptNew.x += iDx;

		int iDist = GetShadeNumber( ptTrueNew, PegBrick::SHADES );  
		if (iDist > PegBrick::SHADES-1) iDist = PegBrick::SHADES-1;
		if (iDist < 0) iDist = PegBrick::SHADES-1;
		int iDist2 = GetShadeNumber( ptTrueNew, 2 );  
		if (iDist2 > 1) iDist2 = 1;
		if (iDist2 < 0) iDist2 = 1;

		Image *pPegImage = &PegBrick::m_DDImage[m_iMaterial][0];
		pPegImage->m_iWhichSurf = iDist;
		Image *pPegTransparentImage = &PegBrick::m_DDImage[m_iMaterial][1];
		pPegTransparentImage->m_iWhichSurf = iDist2;
		if (iOpaque & DRAWOPAQUE) {
			if (pPegImage->put( pDDSurface, ptNew, rScreen, iWhichx, iWhichy, 
				iOutline ) == DDERR_SURFACELOST) {	
			}
		} else {
			if (pPegTransparentImage->put( pDDSurface, ptNew, rScreen, iWhichx, iWhichy, 
				iOutline ) == DDERR_SURFACELOST) {	
			}
		}
	}

	return 0; 
}


IMPLEMENT_SERIAL( SideWallBrick, SideWall, 1 );
void SideWallBrick::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(SideWall));
	SideWall::Serialize( ar );

	m_iWhichImageX = m_iWhichImageY = 0; // for historical reasons, we must reset this

}

SideWallBrick::SideWallBrick() : SideWall("Side Wall") {
	if (!GetMainFrame()->m_bMajorLoad)
		SetMaterial( 0 );

	obstacle = &m_DDObstacle;
}

SideWallBrick::~SideWallBrick() {
}

void SideWallBrick::SetMaterial( const int &iMat ) {
	m_iMaterial = iMat;
	if (m_iMaterial == 4) m_iLightSoluble = 1;
	SetImageNum( m_iWhichImageX, m_iWhichImageY );
}

int SideWallBrick::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
					   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) { 
	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	//int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? 1 : 0 ; 
	int iOutline = 0 ; 

	{  
		// check if cell should be hidden
		CPoint3D ptTrueNew( ptTrue );
		int iDistLower = GetShadeNumber( ptTrueNew, PegBrick::SHADES ); 
		ptTrueNew.x -= 10;
		int iDistUpper = GetShadeNumber( ptTrueNew, PegBrick::SHADES ); 
		if (iDistLower < 0 && iDistUpper < 0) {
			m_iHidden = 1;
			return 0; // don't draw
		} else m_iHidden = 0;
	}
	
	for (int i=0; i<7; i++) {
		int iDy = - (14 * 7) / 2  + i * 14 + 7;
		CPoint3D ptTrueNew( ptTrue ), ptNew( pt );
		ptTrueNew.y += iDy;  ptNew.y += iDy;
		ptNew.x -= iDy;

		int iDist = GetShadeNumber( ptTrueNew, PegBrick::SHADES );  
		if (iDist > PegBrick::SHADES-1) iDist = PegBrick::SHADES-1;
		if (iDist < 0) iDist = PegBrick::SHADES-1;
		int iDist2 = GetShadeNumber( ptTrueNew, 2 );  
		if (iDist2 > 1) iDist2 = 1;
		if (iDist2 < 0) iDist2 = 1;

		Image *pPegImage = &PegBrick::m_DDImage[m_iMaterial][0];
		pPegImage->m_iWhichSurf = iDist;
		Image *pPegTransparentImage = &PegBrick::m_DDImage[m_iMaterial][1];
		pPegTransparentImage->m_iWhichSurf = iDist2;
		if (iOpaque & DRAWOPAQUE) {
			if (pPegImage->put( pDDSurface, ptNew, rScreen, iWhichx, iWhichy, 
				iOutline ) == DDERR_SURFACELOST) {	
			}
		} else {
			if (pPegTransparentImage->put( pDDSurface, ptNew, rScreen, iWhichx, iWhichy, 
				iOutline ) == DDERR_SURFACELOST) {	
			}
		}
	}

	return 0; 
}


IMPLEMENT_SERIAL( PegBrick, Peg, 1 );
void PegBrick::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Peg));
	Peg::Serialize( ar );
}

PegBrick::PegBrick() : Peg("Peg") {
	// set values and increment num in use
	m_iMaterial = 0;
	image = &m_DDImage[m_iMaterial][0];
	m_pTransparentImage = &m_DDImage[m_iMaterial][1];

	// increment num in use and check on draw if 1st time
	for (int j=0; j<4; j++) {
		m_DDImage[m_iMaterial][j].m_iNumInUse++;
	}
	SetMaterial( m_iMaterial );

	obstacle = &m_DDObstacle;
}

PegBrick::~PegBrick() {
	RemoveBitmap();
}

int PegBrick::RemoveBitmap() {
	// decrement num in use of old material
	for (int j=0; j<4; j++) {
		m_DDImage[m_iMaterial][j].m_iNumInUse--;
		app_assert( m_DDImage[m_iMaterial][j].m_iNumInUse >= 0 );
		if (m_DDImage[m_iMaterial][j].m_iNumInUse == 0) {
			m_DDImage[m_iMaterial][j].CleanupDirectDraw();
		}
	}

	image = NULL;
	return 1;
}

void PegBrick::SetMaterial( const int &iMat ) {
	// decrement num in use of old material
	for (int j=0; j<4; j++) {
		m_DDImage[m_iMaterial][j].m_iNumInUse--;
		app_assert( m_DDImage[m_iMaterial][j].m_iNumInUse >= 0 );
	}

	m_iMaterial = iMat;
	// increment num in use and check on draw if 1st time
	for (j=0; j<4; j++) {
		Image &PegImage = m_DDImage[m_iMaterial][j];
		if ( ++(PegImage.m_iNumInUse) == 1 ) {
			PegImage.SetSize( 45, 95 );
			PegImage.SetHotPoint( 22, 85 );
			switch (m_iMaterial) {
			case 1:
				int i;
				switch( j ) {
				case 0:
					PegImage.SetSurfaceCnt( SHADES );
					PegImage.SetShading( 0, SHADES );
					for (i=0; i<SHADES; i++)
						PegImage.SetImageID( IDB_PEG_STONE, 0, 1, i ); 
					break;
				case 1:
					PegImage.SetSurfaceCnt( 2 );
					PegImage.SetShading( 0, 2 );
					for (i=0; i<2; i++)
						PegImage.SetImageID( IDB_PEG_STONE_CLEAR, 0, 1, i ); 
					break;
				case 2:
					PegImage.SetSurfaceCnt( SHADES );
					PegImage.SetShading( 0, SHADES );
					for (i=0; i<SHADES; i++)
						PegImage.SetImageID( IDB_PEG_STONE_TOP, 0, 1, i ); 
					break;
				case 3:
					PegImage.SetSurfaceCnt( 2 );
					PegImage.SetShading( 0, 2 );
					for (i=0; i<2; i++)
						PegImage.SetImageID( IDB_PEG_STONE_TOP_CLEAR, 0, 1, i ); 
					break;
				}
				break;
			case 0:
			case 2:
			case 3:
				switch( j ) {
				case 0:
					PegImage.SetSurfaceCnt( SHADES );
					PegImage.SetShading( 0, SHADES );
					for (i=0; i<SHADES; i++)
						PegImage.SetImageID( IDB_PEG_WOOD, 0, 1, i ); 
					break;
				case 1:
					PegImage.SetSurfaceCnt( 2 );
					PegImage.SetShading( 0, 2 );
					for (i=0; i<2; i++)
						PegImage.SetImageID( IDB_PEG_WOOD_CLEAR, 0, 1, i ); 
					break;
				case 2:
					PegImage.SetSurfaceCnt( SHADES );
					PegImage.SetShading( 0, SHADES );
					for (i=0; i<SHADES; i++)
						PegImage.SetImageID( IDB_PEG_WOOD_TOP, 0, 1, i ); 
					break;
				case 3:
					PegImage.SetSurfaceCnt( 2 );
					PegImage.SetShading( 0, 2 );
					for (i=0; i<2; i++)
						PegImage.SetImageID( IDB_PEG_WOOD_TOP_CLEAR, 0, 1, i ); 
					break;
				}
				break;
			case 4:
				m_iLightSoluble = 1;

				switch( j ) {
				case 0:
					PegImage.SetSurfaceCnt( SHADES );
					PegImage.SetShading( 0, SHADES );
					for (i=0; i<SHADES; i++)
						PegImage.SetImageID( IDB_PEG_BAR, 0, 1, i ); 
					break;
				case 1:
					PegImage.SetSurfaceCnt( 2 );
					PegImage.SetShading( 0, 2 );
					for (i=0; i<2; i++)
						PegImage.SetImageID( IDB_PEG_BAR_CLEAR, 0, 1, i ); 
					break;
				case 2:
					PegImage.SetSurfaceCnt( SHADES );
					PegImage.SetShading( 0, SHADES );
					for (i=0; i<SHADES; i++)
						PegImage.SetImageID( IDB_PEG_BAR, 0, 1, i ); 
					break;
				case 3:
					PegImage.SetSurfaceCnt( 2 );
					PegImage.SetShading( 0, 2 );
					for (i=0; i<2; i++)
						PegImage.SetImageID( IDB_PEG_BAR_CLEAR, 0, 1, i ); 
					break;
				}
				break;
			case 5:
				m_iLightSoluble = 1;

				switch( j ) {
				case 0:
					PegImage.SetSurfaceCnt( SHADES );
					PegImage.SetShading( 0, SHADES );
					for (i=0; i<SHADES; i++)
						PegImage.SetImageID( IDB_PEG_ICE, 0, 1, i ); 
					break;
				case 1:
					PegImage.SetSurfaceCnt( 2 );
					PegImage.SetShading( 0, 2 );
					for (i=0; i<2; i++)
						PegImage.SetImageID( IDB_PEG_ICE_CLEAR, 0, 1, i ); 
					break;
				case 2:
					PegImage.SetSurfaceCnt( SHADES );
					PegImage.SetShading( 0, SHADES );
					for (i=0; i<SHADES; i++)
						PegImage.SetImageID( IDB_PEG_ICE_TOP, 0, 1, i ); 
					break;
				case 3:
					PegImage.SetSurfaceCnt( 2 );
					PegImage.SetShading( 0, 2 );
					for (i=0; i<2; i++)
						PegImage.SetImageID( IDB_PEG_ICE_TOP_CLEAR, 0, 1, i ); 
					break;
				}
				break;
			case 6:
				m_iLightSoluble = 1;

				switch( j ) {
				case 0:
					PegImage.SetSurfaceCnt( SHADES );
					PegImage.SetShading( 0, SHADES );
					for (i=0; i<SHADES; i++)
						PegImage.SetImageID( IDB_PEG_WHITE, 0, 1, i ); 
					break;
				case 1:
					PegImage.SetSurfaceCnt( 2 );
					PegImage.SetShading( 0, 2 );
					for (i=0; i<2; i++)
						PegImage.SetImageID( IDB_PEG_WHITE_CLEAR, 0, 1, i ); 
					break;
				case 2:
					PegImage.SetSurfaceCnt( SHADES );
					PegImage.SetShading( 0, SHADES );
					for (i=0; i<SHADES; i++)
						PegImage.SetImageID( IDB_PEG_WHITE_TOP, 0, 1, i ); 
					break;
				case 3:
					PegImage.SetSurfaceCnt( 2 );
					PegImage.SetShading( 0, 2 );
					for (i=0; i<2; i++)
						PegImage.SetImageID( IDB_PEG_WHITE_TOP_CLEAR, 0, 1, i ); 
					break;
				}
				break;
			}
			PegImage.DirectDrawInit();
		}
	}

	image = &m_DDImage[m_iMaterial][0];
	m_pTransparentImage = &m_DDImage[m_iMaterial][1];
	SetImageNum( m_iWhichImageX, m_iWhichImageY );
}

int PegBrick::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
					   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) { 
	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	//int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? 1 : 0 ; 

	{  
		// check if cell should be hidden
		CPoint3D ptTrueNew( ptTrue );
		int iDist1 = GetShadeNumber( ptTrueNew, PegBrick::SHADES ); 
		ptTrueNew.x -= 10;
		int iDist2 = GetShadeNumber( ptTrueNew, PegBrick::SHADES ); 
		ptTrueNew.y -= 10;
		int iDist3 = GetShadeNumber( ptTrueNew, PegBrick::SHADES ); 
		ptTrueNew.x += 10;
		int iDist4 = GetShadeNumber( ptTrueNew, PegBrick::SHADES ); 
		if (iDist1 < 0 && iDist2 < 0 && iDist3 < 0 && iDist4 < 0) {
			m_iHidden = 1;
			return 0; // don't draw
		} else m_iHidden = 0;
	}

	CPoint3D ptNew = ptTrue;
	int iDist = GetShadeNumber( ptNew, SHADES );  
	if (iDist > SHADES-1) iDist = SHADES-1;
	if (iDist < 0) iDist = SHADES-1;
	int iDist2 = GetShadeNumber( ptNew, 2 );  
	if (iDist2 > 1) iDist2 = 1;
	if (iDist2 < 0) iDist2 = 1;

	Image *pPegImage = &PegBrick::m_DDImage[m_iMaterial][0];
	pPegImage->m_iWhichSurf = iDist;
	Image *pPegTransparentImage = &PegBrick::m_DDImage[m_iMaterial][1];
	pPegTransparentImage->m_iWhichSurf = iDist2;

	int iOutline = 0 ; 
	if (iOpaque & DRAWOPAQUE) {
		if (pPegImage->put( pDDSurface, pt, rScreen, iWhichx, iWhichy, 
			iOutline ) == DDERR_SURFACELOST) {	
		}
	} else {
		if (pPegTransparentImage->put( pDDSurface, pt, rScreen, iWhichx, iWhichy, 
			iOutline ) == DDERR_SURFACELOST) {	
		}
	}
	return 0; 
}


IMPLEMENT_SERIAL( FrontDoorBrick, FrontWall, 1 );
void FrontDoorBrick::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(FrontWall));
	FrontWall::Serialize( ar );
}

FrontDoorBrick::FrontDoorBrick() : FrontWall("Front Door") {
	// increment num in use and check on draw if 1st time
	m_DDImage[0].m_iNumInUse++;
	m_DDTransparentImage[0].m_iNumInUse++;
	m_iMaterial = 0;
	if (!GetMainFrame()->m_bMajorLoad)
		SetMaterial( 0 );

	obstacle = &m_DDObstacle;
	m_iLockable = 0;
}

FrontDoorBrick::~FrontDoorBrick() {
	RemoveBitmap();
}

int FrontDoorBrick::RemoveBitmap() {
	// decrement num in use of old material
	m_DDImage[m_iMaterial].m_iNumInUse--;
	m_DDTransparentImage[m_iMaterial].m_iNumInUse--;
	app_assert( m_DDImage[m_iMaterial].m_iNumInUse >= 0 );
	app_assert( m_DDTransparentImage[m_iMaterial].m_iNumInUse >= 0 );
	if (m_DDImage[m_iMaterial].m_iNumInUse == 0) {
		m_DDImage[m_iMaterial].CleanupDirectDraw();
	}
	if (m_DDTransparentImage[m_iMaterial].m_iNumInUse == 0) {
		m_DDTransparentImage[m_iMaterial].CleanupDirectDraw();
	}

	image = NULL;
	return 1;
}

void FrontDoorBrick::SetMaterial( const int &iMat ) {
	// decrement num in use of old material
	m_DDImage[m_iMaterial].m_iNumInUse--;
	m_DDTransparentImage[m_iMaterial].m_iNumInUse--;
	app_assert( m_DDImage[m_iMaterial].m_iNumInUse >= 0 );
	app_assert( m_DDTransparentImage[m_iMaterial].m_iNumInUse >= 0 );

	//set material
	m_iMaterial = iMat;
	if (m_iMaterial == 4) m_iLightSoluble = 1;
	//delete image;
	// increment num in use and check on draw if 1st time
	m_DDImage[m_iMaterial].m_iNumInUse++;
	if ( m_DDImage[m_iMaterial].m_iNumInUse == 1 ) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage[m_iMaterial].SetCells( 2, 1 );
		m_DDImage[m_iMaterial].SetSurfaceCnt( m_iShades );
		m_DDImage[m_iMaterial].SetSize( 134, 66 );
		m_DDImage[m_iMaterial].SetHotPoint( 74, 56 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage[m_iMaterial].SetShading( i, m_iShades );
			m_DDImage[m_iMaterial].SetImageID( IDB_FRONT_DOOR, 0, 1, i ); 
		}
		m_DDImage[m_iMaterial].DirectDrawInit();
	}
	m_DDTransparentImage[m_iMaterial].m_iNumInUse++;
	if ( m_DDTransparentImage[m_iMaterial].m_iNumInUse == 1 ) {
		m_DDTransparentImage[m_iMaterial].SetCells( 2, 1 );
		m_DDTransparentImage[m_iMaterial].SetSurfaceCnt( m_iShades );
		m_DDTransparentImage[m_iMaterial].SetSize( 134, 66 );
		m_DDTransparentImage[m_iMaterial].SetHotPoint( 74, 56 );
		for (int i=0; i<m_iShades; i++) {
			m_DDTransparentImage[m_iMaterial].SetShading( i, m_iShades );
			m_DDTransparentImage[m_iMaterial].SetImageID( IDB_FRONT_DOOR, 0, 1, i ); 
		}
		m_DDTransparentImage[m_iMaterial].DirectDrawInit();
	}

	SetImageNum( m_iWhichImageX, m_iWhichImageY );
}

void FrontDoorBrick::SetImageNum( const int &iNumx, const int &iNumy ) {
	if (iNumx >= 0) {
		m_iWhichImageX = iNumx;
		//image->whichx = iNumx;
	}
	if (iNumy >= 0) {
		m_iWhichImageY = iNumy;
		image = &m_DDImage[ m_iMaterial ];
		m_pTransparentImage = &m_DDTransparentImage[ m_iMaterial ];
	}
}

void FrontDoorBrick::GetImageNum( int &iNumx, int &iNumy ) {
	Object::GetImageNum( iNumx, iNumy );
}

int FrontDoorBrick::ResetDirectDrawImage() {
	return Object::ResetDirectDrawImage();
}

int FrontDoorBrick::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
					   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) { 
	// check if its a secret door
	int iSecretClosed = (m_iSecretDoor && m_iState != OPEN) ;

	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	//int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? 1 : 0 ; 

	int iOutline = 0 ; 

	{  
		// check if cell should be hidden
		CPoint3D ptTrueNew( ptTrue );
		int iDistLower = GetShadeNumber( ptTrueNew, PegBrick::SHADES ); 
		ptTrueNew.y -= 10;
		int iDistUpper = GetShadeNumber( ptTrueNew, PegBrick::SHADES ); 
		if (iDistLower < 0 && iDistUpper < 0) {
			m_iHidden = 1;
			return 0; // don't draw
		} else m_iHidden = 0;
	}
	
	for (int i=0; i<4; i++) {
		int iDx = - (32 * 4) / 2  + i * 32 + 16;
		CPoint3D ptTrueNew( ptTrue ), ptNew( pt );
		ptTrueNew.x += iDx;  ptNew.x += iDx;

		int iDist = GetShadeNumber( ptTrueNew, PegBrick::SHADES );  
		if (iDist > PegBrick::SHADES-1) iDist = PegBrick::SHADES-1;
		if (iDist < 0) iDist = PegBrick::SHADES-1;
		int iDist2 = GetShadeNumber( ptTrueNew, 2 );  
		if (iDist2 > 1) iDist2 = 1;
		if (iDist2 < 0) iDist2 = 1;

		int iTop = ((i==1 || i==2) && !iSecretClosed) ? 2 : 0;
		Image *pPegImage = &PegBrick::m_DDImage[m_iMaterial][iTop];
		pPegImage->m_iWhichSurf = iDist;
		iTop = ((i==1 || i==2) && !iSecretClosed) ? 3 : 1;
		Image *pPegTransparentImage = &PegBrick::m_DDImage[m_iMaterial][iTop];
		pPegTransparentImage->m_iWhichSurf = iDist2;
		if (iOpaque & DRAWOPAQUE) {
			if (pPegImage->put( pDDSurface, ptNew, rScreen, 0, 0, 
				iOutline ) == DDERR_SURFACELOST) {	
			}
		} else {
			if (pPegTransparentImage->put( pDDSurface, ptNew, rScreen, 0, 0, 
				iOutline ) == DDERR_SURFACELOST) {	
			}
		}
	}

	if ((m_iState == OPEN || m_iState == CLOSED || m_iState == LOCKED) && !m_iSecretDoor) {
		int iDist = GetShadeNumber( ptTrue, image->m_iTotShades );
		if (iDist < 0) {
			// check other cell
			CPoint3D ptTrueNew( ptTrue );
			ptTrueNew.y -= 10;
			iDist = GetShadeNumber( ptTrueNew, 1 ); 
			if (iDist < 0) {
				m_iHidden = 1;
				return 0; // don't draw
			} else m_iHidden = 0;
		}

		int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? CBLUE : 0 ; 
		if (iOpaque & DRAWOPAQUE) {
			image->m_iWhichSurf = iDist;
			if (image->put( pDDSurface, pt, rScreen, iWhichx-1, iWhichy, 
				iOutline ) == DDERR_SURFACELOST) {	
			}
		} else {
			m_pTransparentImage->m_iWhichSurf = iDist;
			if (m_pTransparentImage->put( pDDSurface, pt, rScreen, iWhichx-1, iWhichy, 
				iOutline ) == DDERR_SURFACELOST) {	
			}
		}
	} else if (m_iSecretDoor) m_iHidden = 1;

	return 0; 
}


IMPLEMENT_SERIAL( SideDoorBrick, SideWall, 1 );
void SideDoorBrick::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(SideWall));
	SideWall::Serialize( ar );
}

SideDoorBrick::SideDoorBrick() : SideWall("Side Door") {
	// increment num in use and check on draw if 1st time
	m_DDImage[0].m_iNumInUse++;
	m_DDTransparentImage[0].m_iNumInUse++;
	m_iMaterial = 0;
	if (!GetMainFrame()->m_bMajorLoad)
		SetMaterial( 0 );

	obstacle = &m_DDObstacle;
	m_iLockable = 0;
}

SideDoorBrick::~SideDoorBrick() {
	RemoveBitmap();
}

int SideDoorBrick::RemoveBitmap() {
	// decrement num in use of old material
	m_DDImage[m_iMaterial].m_iNumInUse--;
	m_DDTransparentImage[m_iMaterial].m_iNumInUse--;
	app_assert( m_DDImage[m_iMaterial].m_iNumInUse >= 0 );
	app_assert( m_DDTransparentImage[m_iMaterial].m_iNumInUse >= 0 );

	image = NULL;
	return 1;
}

void SideDoorBrick::SetMaterial( const int &iMat ) {
	// decrement num in use of old material
	m_DDImage[m_iMaterial].m_iNumInUse--;
	m_DDTransparentImage[m_iMaterial].m_iNumInUse--;
	app_assert( m_DDImage[m_iMaterial].m_iNumInUse >= 0 );
	app_assert( m_DDTransparentImage[m_iMaterial].m_iNumInUse >= 0 );

	//set material
	m_iMaterial = iMat;
	if (m_iMaterial == 4) m_iLightSoluble = 1;
	//delete image;
	// increment num in use and check on draw if 1st time
	m_DDImage[m_iMaterial].m_iNumInUse++;
	if ( m_DDImage[m_iMaterial].m_iNumInUse == 1 ) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage[m_iMaterial].SetCells( 2, 1 );
		m_DDImage[m_iMaterial].SetSurfaceCnt( m_iShades );
		m_DDImage[m_iMaterial].SetSize( 82, 152 );
		m_DDImage[m_iMaterial].SetHotPoint( 26, 105 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage[m_iMaterial].SetShading( i, m_iShades );
			m_DDImage[m_iMaterial].SetImageID( IDB_SIDE_DOOR, 0, 1, i ); 
		}
		m_DDImage[m_iMaterial].DirectDrawInit();
	}
	m_DDTransparentImage[m_iMaterial].m_iNumInUse++;
	if ( m_DDTransparentImage[m_iMaterial].m_iNumInUse == 1 ) {
		m_DDTransparentImage[m_iMaterial].SetCells( 2, 1 );
		m_DDTransparentImage[m_iMaterial].SetSurfaceCnt( m_iShades );
		m_DDTransparentImage[m_iMaterial].SetSize( 82, 152 );
		m_DDTransparentImage[m_iMaterial].SetHotPoint( 26, 105 );
		for (int i=0; i<m_iShades; i++) {
			m_DDTransparentImage[m_iMaterial].SetShading( i, m_iShades );
			m_DDTransparentImage[m_iMaterial].SetImageID( IDB_SIDE_DOOR, 0, 1, i ); 
		}
		m_DDTransparentImage[m_iMaterial].DirectDrawInit();
	}

	SetImageNum( m_iWhichImageX, m_iWhichImageY );
}

void SideDoorBrick::SetImageNum( const int &iNumx, const int &iNumy ) {
	if (iNumx >= 0) {
		m_iWhichImageX = iNumx;
		//image->whichx = iNumx;
	}
	if (iNumy >= 0) {
		m_iWhichImageY = iNumy;
		image = &m_DDImage[ m_iMaterial ];
		m_pTransparentImage = &m_DDTransparentImage[ m_iMaterial ];
	}
}

void SideDoorBrick::GetImageNum( int &iNumx, int &iNumy ) {
	Object::GetImageNum( iNumx, iNumy );
}

int SideDoorBrick::ResetDirectDrawImage() {
	return Object::ResetDirectDrawImage();
}

template< class T > void MinMax( T& a, T& b, T& c )
{
	if (b < a) b = a;
	if (b > c) b = c;
}
  
/*
int Object::GetShade( const int &iPercent ) {
	int iNumShades = m_iNumShades - 1;
	int iShade = iNumShades - ( iNumShades * iPercent ) / 100 ; 
	MinMax( 0, iShade, iNumShades );
	return iShade;
}
*/

int SideDoorBrick::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
					   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) { 
	// check if its a secret door
	int iSecretClosed = (m_iSecretDoor && m_iState != OPEN) ;

	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	//int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? 1 : 0 ; 
	int iOutline = 0 ; 

	{  
		// check if cell should be hidden
		CPoint3D ptTrueNew( ptTrue );
		int iDistLower = GetShadeNumber( ptTrueNew, PegBrick::SHADES ); 
		ptTrueNew.x -= 10;
		int iDistUpper = GetShadeNumber( ptTrueNew, PegBrick::SHADES ); 
		if (iDistLower < 0 && iDistUpper < 0) {
			m_iHidden = 1;
			return 0; // don't draw
		} else m_iHidden = 0;

	}

	for (int i=0; i<7; i++) {
		int iDy = - (14 * 7) / 2  + i * 14 + 7;
		CPoint3D ptTrueNew( ptTrue ), ptNew( pt );
		ptTrueNew.y += iDy;  ptNew.y += iDy;
		ptNew.x -= iDy;

		int iDist = GetShadeNumber( ptTrueNew, PegBrick::SHADES );  
		if (iDist > PegBrick::SHADES-1) iDist = PegBrick::SHADES-1;
		if (iDist < 0) iDist = PegBrick::SHADES-1;
		int iDist2 = GetShadeNumber( ptTrueNew, 2 );  
		if (iDist2 > 1) iDist2 = 1;
		if (iDist2 < 0) iDist2 = 1;

		int iTop = (i>1 && i<5 && !iSecretClosed) ? 2 : 0;
		Image *pPegImage = &PegBrick::m_DDImage[m_iMaterial][iTop];
		pPegImage->m_iWhichSurf = iDist;
		iTop = (i>1 && i<5 && !iSecretClosed) ? 3 : 1;
		Image *pPegTransparentImage = &PegBrick::m_DDImage[m_iMaterial][iTop];
		pPegTransparentImage->m_iWhichSurf = iDist2;
		if (iOpaque & DRAWOPAQUE) {
			if (pPegImage->put( pDDSurface, ptNew, rScreen, 0, 0, 
				iOutline ) == DDERR_SURFACELOST) {	
			}
		} else {
			if (pPegTransparentImage->put( pDDSurface, ptNew, rScreen, 0, 0, 
				iOutline ) == DDERR_SURFACELOST) {	
			}
		}
	}

	if ((m_iState == OPEN || m_iState == CLOSED || m_iState == LOCKED) && !m_iSecretDoor) {
		int iDist = GetShadeNumber( ptTrue, image->m_iTotShades );
		if (iDist < 0) {
			// check other cell
			CPoint3D ptTrueNew( ptTrue );
			ptTrueNew.x -= 10;
			iDist = GetShadeNumber( ptTrueNew, 1 ); 
			if (iDist < 0) {
				m_iHidden = 1;
				return 0; // don't draw
			} else m_iHidden = 0;
		}

		int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? CBLUE : 0 ; 
		if (iOpaque & DRAWOPAQUE) {
			image->m_iWhichSurf = iDist;
			if (image->put( pDDSurface, pt, rScreen, iWhichx-1, iWhichy, 
				iOutline ) == DDERR_SURFACELOST) {	
			}
		} else {
			m_pTransparentImage->m_iWhichSurf = iDist;
			if (m_pTransparentImage->put( pDDSurface, pt, rScreen, iWhichx-1, iWhichy, 
				iOutline ) == DDERR_SURFACELOST) {	
			}
		}
	} else if (m_iSecretDoor) m_iHidden = 1;

	return 0; 
}


IMPLEMENT_SERIAL( TileBrick, Tile, 1 );

void TileBrick::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Tile));
	Tile::Serialize( ar );
}

TileBrick::TileBrick() : Tile("Tile - Brick") { 
	// note that tile is walked on so there's no need for obstacle
	obstacle = image = &m_DDImage;
	Images = 1;
}

