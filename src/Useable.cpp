#include "stdafx.h"
#include "Homeland.h"

//#include <stdio.h>
#include <afx.h> 
#include "object.h"
#include "bitmap.h"
#include "useables.h"
#include "MainFrm.h"
#include "Map.h"
#include "Player.h"
#include "MapCell.h"
#include "DDEdit.h"
#include "DMouse.h"
#include "Globals.h"
#include "LightSource.h"
#include "DrawBridgeProp.h"
#include "FloorChangeProp.h"
#include "Group.h"
#include "Explosion.h"
#include "line.h"
#include "math.h"
#include "DSound.h"
#include "TalkWnd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


IMPLEMENT_SERIAL( BandAid, Useable, 1 );

void BandAid::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Useable));
	Useable::Serialize( ar );
}

BandAid::BandAid() : Useable( "Bandage" ) {
	m_iValue = 3;
	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}

int BandAid::Use( Player *pPlayer, int iVal ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->Target( 3 ); // can be used at a distance... why not
	pMainFrame->m_pUseOnTarget = this;
	pMainFrame->m_pTargetUser = pPlayer;
	CString szInfo;
	szInfo.Format( "Use Bandage on..." );
	pMainFrame->m_pInfoWnd->SetText( szInfo );
	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL) {
		pMouse->SetTempCursor( image );
	}
	return 2;
}

int BandAid::UseOn( Player *pUsing, Object *pUsedOn) {
	app_assert( pUsing != NULL && pUsedOn != NULL );

	if (pUsedOn->Type() != PLAYER) return 0;
	Player *pPlayerUsedOn = (Player *) pUsedOn;

	pUsing->RemoveItem( this );
	pPlayerUsedOn->m_iHPRem += ( 3 + ::rand()%3 );
	if (pPlayerUsedOn->m_iHPRem >= pPlayerUsedOn->m_iHPTot) 
		pPlayerUsedOn->m_iHPRem = pPlayerUsedOn->m_iHPTot;
	return 1;
}

int BandAid::CanUseOn( Object *pObject ) { 
	if (pObject->IsKindOf( RUNTIME_CLASS( Player ) ) ) {
		Player *pPlayer = (Player *) pObject;
		if (pPlayer->living > 0) return 1;
		else return 0;
	}
	return 0; 
}

Image BandAid::m_DDImage;
int BandAid::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 24, 24 );
		m_DDImage.SetHotPoint( 12, 12 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BANDAID, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( Sextant, Useable, 1 );

void Sextant::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Useable));
	Useable::Serialize( ar );
}

Sextant::Sextant() : Useable( "Sextant" ) {
	m_iValue = 400;
	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}

Image Sextant::m_DDImage;
int Sextant::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 23, 16 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SEXTANT, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

CString Sextant::GetSpecialName() {
	CString szBase = Object::GetSpecialName();
	CString szFinal = szBase;

	CPoint3D ptPos;

	if (m_pHolder == NULL) {
		CMainFrame *pMainFrame = GetMainFrame();
		if (pMainFrame==NULL) return szFinal;

		Player *pFound = NULL;
		for (int i=0; i<MAX_PCS; i++) {
			Player *pPlayer = pMainFrame->m_pWhichPlayer[ i ];
			if (pPlayer == NULL) continue;

			CObList Items;  pPlayer->GetAllItems( Items );
			POSITION POS = Items.GetHeadPosition();
			while (POS != NULL && pFound == NULL) {
				Object *pObj = (Object *) Items.GetNext( POS );
				if (pObj == this) pFound = pPlayer;
			}
		}
		if (pFound == NULL) return szFinal;

		ptPos = pFound->pos;
	} else ptPos = m_pHolder->pos;

	CPoint ptCell = GetMapMaster()->SetCell( ptPos );

	szFinal.Format( "Sextant - %d, %d", ptCell.x, ptCell.y );

	return szFinal;
}



IMPLEMENT_SERIAL( Traversable, Object, 1 );

void Traversable::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	m_Traversing.Clear();
	m_ObjectsOn.RemoveAll();

	if (ar.IsStoring()) {
	} else {
	}
}


int Traversable::WalkUpon( CPoint3D &ptNewPos, Object *pObject ) {

	if (pObject == NULL) return 1;

	if (pObject->Type() == DRAWBRIDGE) return 1;
	if (pObject->IsKindOf( RUNTIME_CLASS( Lightning ))) return 1;
	if (pObject->Type() == PLAYER) {
		Player *pPlayer = (Player *) pObject;
		if (pPlayer->PType() == DRAGON) return 1;  // dragons can't go on ships or bridges
	}


	// see if he's already on list
	if (!m_Traversing.Find( pObject->m_pHolder ) /*&& pObject != this*/) {
		MapMaster *map_master = GetMapMaster();
		CPoint ptCell = map_master->SetCell( m_pHolder->pos );
		m_Traversing.Insert( pObject->m_pHolder, ptCell.x, ptCell.y );
	}
	pObject->m_iOnObject = m_iKeyNum;

	return 1;
}

CObList &Traversable::GetObjects() { // return traversing list as ObList
	m_ObjectsOn.RemoveAll();
	POSITION POS = m_Traversing.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = (ObjectHolder *) m_Traversing.GetNext( POS );
		m_ObjectsOn.AddHead( pOH->ob );
	}

	return m_ObjectsOn;
}

int Traversable::DrawObjectsUpon(LPDDSURFACEVERSION pDDSurface) {
	// now go thru and draw OnObjects
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	MapMaster *map_master = pMainFrame->map_master;
	POSITION POS = m_Traversing.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = m_Traversing.GetNext( POS );

		CPoint3D p = map_master->Offset( pMainFrame->m_ptMap, pOH->pos );
		p.x = p.x - p.y;  // Due to diagonal shift
		p.y -= p.z; // height offset
		p = p + CPoint(pMainFrame->sw2+pMainFrame->ptTopLeft.x, pMainFrame->sh2+pMainFrame->ptTopLeft.y);
		Object *pObj = (*pOH)();
		if (pObj == NULL) {
			// remove it and delete it... its a fired missile thats dead
			m_Traversing.Remove( pOH );
			delete pOH;
			continue;
		}

		if (pObj->m_iHidden == -1) continue;

		// should see about pulling this object off list
		if (!pObj->OnObject()) {
			m_Traversing.Remove( pOH );
			continue;
		}
		//if (pObj->OnObject()) return;  // let object control drawing

		CPoint3D pos3D( p.x, p.y, pOH->pos.z );
		if (pos3D.z != 0 ) {
			CPoint3D p2 = pos3D;
			p2 = p2 + p2;
		}
		int iOpaque = DRAWOPAQUE;
		if (pOH == pMainFrame->m_pTargetHolder) iOpaque |= DRAWHIGHLIGHTED;
		pObj->DrawObject( pMainFrame->m_pDDSScreen, p /*pos3D*/, pMainFrame->rcScreen, 
			pOH->pos, iOpaque );
	}

	return 1; 
}


IMPLEMENT_SERIAL( DrawBridge, Traversable, VERSIONABLE_SCHEMA|2 );

void DrawBridge::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	if (ar.IsLoading() && nVersion < 2) {
		ar.SerializeClass(RUNTIME_CLASS(Object));
		Object::Serialize( ar );
		m_Traversing.Clear();
	} else {
		ar.SerializeClass(RUNTIME_CLASS(Traversable));
		Traversable::Serialize( ar );
	}

	if (ar.IsStoring()) {
		ar << m_iOpen;
		ar << m_iWE;
	} else {
		ar >> m_iOpen;
		ar >> m_iWE;
		SetDirection();
	}
	m_iWhichImageX = m_iOpen;
}

int DrawBridge::m_iCnt;
CDSound *DrawBridge::m_pSound[DrawBridge::st_AllSounds];
DrawBridge::DrawBridge( int iWE ) : Traversable( "DrawBridge" ),
	m_iZMax( 18 ), m_iOpen( 0 )
{
	moveable = 0;
 	Images = 2;
	image = NULL;
	m_iWE = iWE;
	SetDirection();
	m_cWhere |= WATER_OBJECT; // DrawBridge can be placed on water ;)
	CreateBitmap();
	m_iWhichImageX = m_iOpen;

	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_LowerBridge] = new CDSound( "BridgeDown.wav" );
		m_pSound[st_LowerBridge2] = new CDSound( "BridgeDown.wav" );
		m_pSound[st_RaiseBridge] = new CDSound( "BridgeUp.wav" );
		m_pSound[st_RaiseBridge2] = new CDSound( "BridgeUp.wav" );
	}
}

Object *DrawBridge::Duplicate() {
	DrawBridge *pDrawBridge = new DrawBridge();
	*pDrawBridge = *this;
	return pDrawBridge;
}

DrawBridge &DrawBridge::operator=(const DrawBridge &db) {
	m_iWE = db.m_iWE;
	m_iZMax = db.m_iZMax;
	m_iOpen = db.m_iOpen;
	SetDirection();
	return *this;
}

DrawBridge::~DrawBridge() {
	RemoveBitmap();
	m_iCnt--;
	if (m_iCnt==0) {
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
}

void DrawBridge::SetDirection() {
	if (m_iWE) {
		image = &m_DDImageWE;
		obstacle = &m_DDObstacleWE;
		special_name = CString("DrawBridge(WE)");
	} else {
		image = &m_DDImageNS;
		obstacle = &m_DDObstacleNS;
		special_name = CString("DrawBridge(NS)");
	} 
	m_iWhichImageX = m_iOpen;
}

int DrawBridge::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CDrawBridgeProp *pDrawBridge = new CDrawBridgeProp();
	pDrawBridge->m_iOpen = m_iOpen;

	propSheet.AddPage( pDrawBridge );
	propSheet.SetActivePage( propSheet.GetPageIndex( pDrawBridge ) );

	return 1;
}

int DrawBridge::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CDrawBridgeProp *pDrawBridge = (CDrawBridgeProp *) propSheet.GetPage( 0 );
	m_iOpen = pDrawBridge->m_iOpen;
	m_iWhichImageX = m_iOpen;

	propSheet.RemovePage( 0 );
	delete pDrawBridge;

	return 1;
}

int DrawBridge::ReceiveSignal( const int &iSignal, Player *pPlayer ) {

	// switch states
	m_iOpen = !m_iOpen;
	m_iWhichImageX = m_iOpen;

	if (m_iOpen) { // bridge is up, move stuff off middle
		RaiseBridgeSound();
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		MapMaster *map_master = pMainFrame->map_master;
		// note that items cannot be dropped in bridges (I don't think)
		// so its only players that have to be moved
		POSITION POS = m_Traversing.GetHeadPosition();
		while (POS != NULL) {
			ObjectHolder *pOH = m_Traversing.GetNext( POS );
			Object *pObj = (*pOH)();
			if (pObj->Type() != PLAYER) continue;
			Player *pPlayer = (Player *) pObj;
			CPoint3D ptStart = pOH->pos, ptEnd = pOH->pos;
			if (m_iWE) {
				int xn = ptStart.x - m_ptThisPos.x;
				if (xn > 0) ptEnd.x += 100;
				else ptEnd.x -= 100;
			} else {
				int yn = ptStart.y - m_ptThisPos.y;
				if (yn > 0) ptEnd.y += 100;
				else ptEnd.y -= 100;
			}

			// now start trying to insert
			int iDone = 0;
			CPoint3D ptNewPos = ptStart;
			while (ptNewPos != ptEnd && !iDone) {
				CObList Ignore;
				ObjectHolder *pOHInner = map_master->GetCollisionPartner( pPlayer, ptNewPos, Ignore, 0 );
				if (pOHInner != NULL) {
					Object *pObject = (*pOHInner)();
					// if you can walk on it, continue
					if (pObject->WalkUpon( ptNewPos, pPlayer )) pOHInner = NULL;
				} else {
					pPlayer->m_iOnObject = 0; // not on anything
					ptNewPos.z = 0; // probly should do this differently
				}

				if (pOHInner == NULL) {
					iDone = map_master->UpdateCell( pPlayer->pos, ptNewPos, pPlayer->m_pHolder );
				} else {
					// increment step
					if (ptNewPos.x < ptEnd.x) ptNewPos.x++;
					if (ptNewPos.x > ptEnd.x) ptNewPos.x--;
					if (ptNewPos.y < ptEnd.y) ptNewPos.y++;
					if (ptNewPos.y > ptEnd.y) ptNewPos.y--;
				}
			}
		}

	} else {
		LowerBridgeSound();
	}

	return 1;
}

int DrawBridge::WalkUpon( CPoint3D &ptNewPos, Object *pObject ) {

	if (pObject == NULL) return 1;

	if (m_iWE) {
		int xn = m_ptThisPos.x - ptNewPos.x;

		if (xn < -106 || xn > 106) { // off left or right
			ptNewPos.z = 0;
		} else if (xn >= -106 && xn < -106 + 36) { // on slope left
			xn = xn + 106;
			ptNewPos.z = (xn * m_iZMax) / 36;
		} else if (xn <= 106 && xn > 106 - 36) { // on slope right
			xn = 106 - xn;
			ptNewPos.z = (xn * m_iZMax) / 36;
		} else { // in middle
			ptNewPos.z = m_iZMax;
		}
	} else {
		int yn = m_ptThisPos.y - ptNewPos.y;

		if (yn < -64 || yn > 64) { // off left or right
			ptNewPos.z = 0;
		} else if (yn >= -64 && yn < -64 + 20) { // on slope left
			yn = yn + 64;
			ptNewPos.z = (yn * m_iZMax) / 20;
		} else if (yn <= 64 && yn > 64 - 20) { // on slope right
			yn = 64 - yn;
			ptNewPos.z = (yn * m_iZMax) / 20;
		} else { // in middle
			ptNewPos.z = m_iZMax;
		}
	}

	if (m_iOpen && ptNewPos.z == m_iZMax) return 0; // cannot walk upon
	return Traversable::WalkUpon( ptNewPos, pObject );
}

Image DrawBridge::m_DDImageWE;
Image DrawBridge::m_DDObstacleWE;
Image DrawBridge::m_DDImageNS;
Image DrawBridge::m_DDObstacleNS;

int DrawBridge::CreateBitmap() {
	m_DDImageWE++;
	m_DDImageNS++;
	if (m_DDImageWE.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImageWE.SetCells( 2, 1 );
		m_DDImageWE.SetSurfaceCnt( m_iShades );
		m_DDImageWE.SetSize( 253, 75 );
		m_DDImageWE.SetHotPoint( 106, 69 );
		//m_DDImageWE.SetSize( 265, 72 );
		//m_DDImageWE.SetHotPoint( 106, 69 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImageWE.SetShading( i, m_iShades );
			m_DDImageWE.SetImageID( IDB_DRAWBRIDGE_WE, 0, 1, i);
		}
		m_DDImageWE.DirectDrawInit();
		m_DDImageNS.SetCells( 2, 1 );
		m_DDImageNS.SetSurfaceCnt( m_iShades );
		m_DDImageNS.SetSize( 261, 152 );
		m_DDImageNS.SetHotPoint( 135, 70 );
		for (i=0; i<m_iShades; i++) {
			m_DDImageNS.SetShading( i, m_iShades );
			m_DDImageNS.SetImageID( IDB_DRAWBRIDGE_NS, 0, 1, i);
		}
		m_DDImageNS.DirectDrawInit();
	}

	m_DDObstacleWE.SetObstacle(1);
	m_DDObstacleWE.set( 265, 72, 106, 69, IDB_BRIDGE_WE_OB, 2, 1);

	m_DDObstacleNS.SetObstacle(1);
	m_DDObstacleNS.set( 250, 131, 123, 61, IDB_BRIDGE_NS_OB, 2, 1);

	return 1;
}

int DrawBridge::RemoveBitmap() {
	m_DDImageWE--;
	m_DDImageNS--;
	if (m_DDImageWE.m_iNumInUse == 0) {
		m_DDImageWE.CleanupDirectDraw();
		m_DDImageNS.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

int Min( const int &i1, const int &i2) { if (i1 < i2) return i1; else return i2; }

int DrawBridge::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
						   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque) {
	int iDist = GetShadeNumber( ptTrue, image->m_iTotShades );
	if (m_iWE) {
		int iD2 = GetShadeNumber( CPoint3D( ptTrue.x -50, ptTrue.y -60, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x -50, ptTrue.y+00, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x +50, ptTrue.y-60, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x +50, ptTrue.y+00, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
	} else {
		int iD2 = GetShadeNumber( CPoint3D( ptTrue.x -30, ptTrue.y-50, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x -30, ptTrue.y+50, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x +10, ptTrue.y-50, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x +10, ptTrue.y+50, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
	}
	if (iDist < 0) {
		m_iHidden = 1;
		return 0; // don't draw
	} else m_iHidden = 0;

	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	//image->m_iWhichSurf = m_iOpen;
	//iWhichx = m_iOpen;

	image->m_iWhichSurf = iDist;
	int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? CBLUE : 0 ; 
	if (image->put( pDDSurface, pt, rScreen, iWhichx, iWhichy, iOutline ) == DDERR_SURFACELOST) {
	}

	DrawObjectsUpon( pDDSurface );

	return 0; 
}


int Ship::m_iCnt;
CDSound *Ship::m_pSound[Ship::st_AllSounds];
IMPLEMENT_SERIAL( Ship, Traversable, 1 );

void Ship::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Traversable));
	Traversable::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iOpen;
		ar << m_iDir;
	} else {
		ar >> m_iOpen;
		ar >> m_iDir;
		SetDirection( m_iDir );
	 	m_iNPCInteract = 0;
	}
	m_iOpen = 0;
}

Ship::Ship( int iDir ) : Traversable( "Ship" ),
	m_iZMax( 10 ), m_iOpen( 0 )
{
	//m_pMast = new Mast();
	//m_pMast->SetShip( this );

	//m_pMast->m_iOnObject = m_iKeyNum = 12345;
	//ObjectHolder *pMastHolder = new ObjectHolder( CPoint3D(5,5,0), m_pMast );
	//m_Traversing.Insert( pMastHolder, 0, 0 );
	//if (m_iKeyNum >= 0) GetMainFrame()->AddToKeys( this );

	moveable = 0;
 	m_iNPCInteract = 0;
	Images = 2;
	image = NULL;
	m_iDir = iDir;
	SetDirection( m_iDir );
	m_cWhere = WATER_OBJECT;
	CreateBitmap();
	m_ptLast = CPoint( 0, 0 );

	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Ship] = new CDSound( "Ship.wav" );
	}
}

Object *Ship::Duplicate() {
	Ship *pShip = new Ship();
	*pShip = *this;
	return pShip;
}

Ship &Ship::operator=(const Ship &db) {
	m_iDir = db.m_iDir;
	m_iZMax = db.m_iZMax;
	m_iOpen = db.m_iOpen;
	SetDirection( m_iDir );
	return *this;
}

Ship::~Ship() {
	RemoveBitmap();
	/*
	if ( m_pMast && m_pMast->m_pHolder && GetMapMaster() ) {
		GetMapMaster()->Remove( m_pMast->m_pHolder->pos, m_pMast->m_pHolder );
		delete m_pMast->m_pHolder, m_pMast->m_pHolder = NULL;
		delete m_pMast, m_pMast = NULL;
	} else if ( m_pMast && m_pMast->m_pHolder) {
		m_pMast->m_pHolder->ob = NULL;
		delete m_pMast, m_pMast = NULL;
	}
	*/

	m_iCnt--;
	if (m_iCnt==0) {
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}

	// remove it from Do list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	POSITION POS = pMainFrame->DoObjects.Find( this );
	if (POS != NULL) pMainFrame->DoObjects.RemoveAt( POS );

}

void Ship::SetDirection(const int &iDir) {
	m_iDir = iDir;
	switch (m_iDir) {
	case WEST:
		image = &m_DDImageW;
		obstacle = &m_DDImageObW;
		break;
	case EAST:
		image = &m_DDImageE;
		obstacle = &m_DDImageObE;
		break;
	case NORTH:
		image = &m_DDImageN;
		obstacle = &m_DDImageObN;
		break;
	case SOUTH:
		image = &m_DDImageS;
		obstacle = &m_DDImageObS;
		break;
	default:
		app_assert( FALSE );
	}
}

int Ship::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CDrawBridgeProp *pDrawBridge = new CDrawBridgeProp();
	pDrawBridge->m_iOpen = m_iOpen;

	propSheet.AddPage( pDrawBridge );
	propSheet.SetActivePage( propSheet.GetPageIndex( pDrawBridge ) );

	return 1;
}

int Ship::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CDrawBridgeProp *pDrawBridge = (CDrawBridgeProp *) propSheet.GetPage( 0 );
	m_iOpen = pDrawBridge->m_iOpen;

	propSheet.RemovePage( 0 );
	delete pDrawBridge;

	return 1;
}

int Ship::ReceiveSignal( const int &iSignal, Player *pPlayer ) {

	if (pPlayer != NULL && pPlayer->Parent != NULL && pPlayer->Parent->m_pLeader != NULL)
		pPlayer = pPlayer->Parent->m_pLeader;

	if (pPlayer != NULL && pPlayer->m_iPlayerNum != m_iOwnedBy && m_iOwnedBy != -1 && iSignal!=3) {
		// don't own it
		DDMessageBox("This ship is not yours!");
		return 0;
	}

	if (iSignal == 2) { //special remove 
		POSITION POS = m_Traversing.GetHeadPosition();
		while (POS != NULL) {
			ObjectHolder *pOH = m_Traversing.GetNext( POS );
			Object *pObj = (*pOH)();

			pObj->m_iHidden = 0;
			if (pObj->Type() == PLAYER) {
				Player *pDriver = (Player *) pObj;
				pDriver->m_pDriving = NULL;
				pDriver->m_iDrivingNum = -1;
			}
		}
		m_Traversing.Clear();
		return 1;
	}

	// switch states
	if (iSignal == -1) {
		if (!m_iOpen && m_iKeyNum == 0x1005) {
			// 1.03z: this ship sails only with player 2446, who is asked instead
			Player *pCaptain = FindPlayer( 2446 );
			if (pCaptain == NULL) return 0;
			CMainFrame *pMainFrame = GetMainFrame();
			new CTalkWnd( pMainFrame->traveller, pCaptain, pMainFrame );
			return 0;
		}
		m_iOpen = !m_iOpen;
	} else {
		const int iWasOpen = m_iOpen;
		m_iOpen = iSignal;
		// 1.03z: saving deboards every ship; one already docked is left alone
		if (m_iOpen == iWasOpen && GetMainFrame()->m_bSaveGame) return 0;
	}
	//if (m_pMast) m_pMast->m_iWhichImageX = m_iOpen;

	if (m_iOpen) { // bridge is up, move stuff off middle

		// grab all people in group operating boat and throw 'em on
		CMainFrame *pMainFrame = GetMainFrame();
		MapMaster *map_master = pMainFrame->map_master;

		Group *pParent = pPlayer->Parent;
		app_assert( pParent != NULL);
		POSITION POS = pParent->GetHeadPosition();
		CPoint3D ptPos = m_pHolder->pos;
		while (POS != NULL) {
			Member *pMem = (Member *) pParent->GetNext( POS );
			app_assert( pMem->Type() == PLAYER);
			if (pMem->Type() != PLAYER) continue;
			Player *pPlayer1 = (Player *) pMem;
			if (pPlayer1->m_iInactive) continue;
			map_master->UpdateCell(pPlayer1->pos, ptPos, pPlayer1->m_pHolder ); //&Ignore );

			CPoint ptCellNew = map_master->SetCell( pPlayer1->m_pHolder->pos );
			if (!m_Traversing.Find( pPlayer1->m_pHolder ))
				m_Traversing.Insert( pPlayer1->m_pHolder, ptCellNew.x, ptCellNew.y );
		}

		// note that items cannot be dropped in bridges (I don't think)
		// so its only players that have to be moved
		POS = m_Traversing.GetHeadPosition();
		while (POS != NULL) {
			ObjectHolder *pOH = m_Traversing.GetNext( POS );
			Object *pObj = (*pOH)();

			//if (pObj != m_pMast) 
			pObj->m_iHidden = -1;
			if (pObj->Type() == PLAYER) { // 1.03z
				Player *pPassenger = (Player *) pObj;
				pPassenger->m_iDrivingNum = m_iKeyNum;
				pPassenger->m_iOnObject = m_iKeyNum;
			}
		}
		// set player's control over ship
		pPlayer->m_pDriving = this;
		pPlayer->m_iDrivingNum = m_iKeyNum;
	} else {
		POSITION POS = m_Traversing.GetHeadPosition();
		while (POS != NULL) {
			ObjectHolder *pOH = m_Traversing.GetNext( POS );
			Object *pObj = (*pOH)();

			pObj->m_iHidden = 0;
			if (pObj->Type() == PLAYER) {
				Player *pDriver = (Player *) pObj;
				pDriver->m_pDriving = NULL;
				pDriver->m_iDrivingNum = -1;
				pDriver->m_iOnObject = m_iKeyNum; // 1.03z: still standing on the ship
			}
		}
	}

	return 1;
}

int Ship::WalkUpon( CPoint3D &ptNewPos, Object *pObject ) {

	if (pObject == NULL) return 1;
	/*
	if (pObject->Type() == MAST && m_pMast != pObject) {
		if (m_pMast != NULL) {
			app_assert( m_pMast->m_pHolder );
			GetMapMaster()->Remove( m_pMast->m_pHolder->pos, m_pMast->m_pHolder );
			delete m_pMast->m_pHolder, m_pMast->m_pHolder = NULL;
			delete m_pMast, m_pMast = NULL;
		}
		m_pMast = (Mast *) pObject; // link 'em back up
		m_pMast->SetShip( this );
	}
	*/

	
	ptNewPos.z = m_iZMax;

	if (m_iOpen && ptNewPos.z != m_iZMax) return 0; // cannot walk upon
	return Traversable::WalkUpon( ptNewPos, pObject );
}

Image Ship::m_DDImageE;
Image Ship::m_DDImageW;
Image Ship::m_DDImageN;
Image Ship::m_DDImageS;
Image Ship::m_DDImageObE;
Image Ship::m_DDImageObW;
Image Ship::m_DDImageObN;
Image Ship::m_DDImageObS;

int Ship::CreateBitmap() {
	m_DDImageE++;
	m_DDImageW++;
	m_DDImageN++;
	m_DDImageS++;
	if (m_DDImageW.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImageE.SetCells( 1, 1 );
		m_DDImageE.SetSurfaceCnt( m_iShades );
		m_DDImageE.SetSize( 205, 135 );
		m_DDImageE.SetHotPoint( 80, 125 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImageE.SetShading( i, m_iShades );
			m_DDImageE.SetImageID( IDB_SHIPE, 0, 1, i);
		}
		m_DDImageE.DirectDrawInit();

		m_DDImageW.SetCells( 1, 1 );
		m_DDImageW.SetSurfaceCnt( m_iShades );
		m_DDImageW.SetSize( 206, 136 );
		m_DDImageW.SetHotPoint( 100, 125 );
		for (i=0; i<m_iShades; i++) {
			m_DDImageW.SetShading( i, m_iShades );
			m_DDImageW.SetImageID( IDB_SHIPW, 0, 1, i);
		}
		m_DDImageW.DirectDrawInit();

		m_DDImageN.SetCells( 1, 1 );
		m_DDImageN.SetSurfaceCnt( m_iShades );
		m_DDImageN.SetSize( 114, 148 );
		m_DDImageN.SetHotPoint( 61, 124 );
		for (i=0; i<m_iShades; i++) {
			m_DDImageN.SetShading( i, m_iShades );
			m_DDImageN.SetImageID( IDB_SHIPN, 0, 1, i);
		}
		m_DDImageN.DirectDrawInit();

		m_DDImageS.SetCells( 1, 1 );
		m_DDImageS.SetSurfaceCnt( m_iShades );
		m_DDImageS.SetSize( 113, 145 );
		m_DDImageS.SetHotPoint( 68, 120 );
		for (i=0; i<m_iShades; i++) {
			m_DDImageS.SetShading( i, m_iShades );
			m_DDImageS.SetImageID( IDB_SHIPS, 0, 1, i);
		}
		m_DDImageS.DirectDrawInit();

		m_DDImageObE.SetObstacle(1);
		m_DDImageObE.set( 170, 42, 88, 23, IDB_SHIPE_OB, 1, 1);
		m_DDImageObW.SetObstacle(1);
		m_DDImageObW.set( 167, 45, 90, 30, IDB_SHIPW_OB, 1, 1);
		m_DDImageObN.SetObstacle(1);
		m_DDImageObN.set( 124, 82, 80, 30, IDB_SHIPN_OB, 1, 1);
		m_DDImageObS.SetObstacle(1);
		m_DDImageObS.set( 100, 106, 57, 35, IDB_SHIPS_OB, 1, 1);
	}


	return 1;
}

int Ship::RemoveBitmap() {
	m_DDImageW--;
	m_DDImageN--;
	m_DDImageS--;
	m_DDImageE--;
	if (m_DDImageW.m_iNumInUse == 0) {
		m_DDImageW.CleanupDirectDraw();
		m_DDImageE.CleanupDirectDraw();
		m_DDImageN.CleanupDirectDraw();
		m_DDImageS.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

int Ship::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
						   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque) {
	int iDist = GetShadeNumber( ptTrue, image->m_iTotShades );
	if (m_iDir == WEST || m_iDir == EAST) {
		int iD2 = GetShadeNumber( CPoint3D( ptTrue.x-50, ptTrue.y-60, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x-50, ptTrue.y+00, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x+50, ptTrue.y-60, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x+50, ptTrue.y+00, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
	} else {
		int iD2 = GetShadeNumber( CPoint3D( ptTrue.x-30, ptTrue.y-50, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x-30, ptTrue.y+50, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x+10, ptTrue.y-50, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x+10, ptTrue.y+50, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
	}
	if (iDist < 0) {
		m_iHidden = 1;
		return 0; // don't draw
	} else m_iHidden = 0;

	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	//image->m_iWhichSurf = m_iOpen;
	//iWhichx = m_iOpen;

	image->m_iWhichSurf = iDist;
	int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? CBLUE : 0 ; 
	if (image->put( pDDSurface, pt, rScreen, iWhichx, iWhichy, iOutline ) == DDERR_SURFACELOST) {
	}

	DrawObjectsUpon( pDDSurface );

	return 0; 
}

void Ship::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	// add it to Do list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	
	if (!pMainFrame->DoObjects.Find( this )) pMainFrame->DoObjects.AddHead( this );


	Traversable::AddToMap( ptCell, ptPos );

	// move all items along with the Ship
	if (m_ptLast != ptPos) {
		CObList List;
		MapMaster *map_master = GetMapMaster();
		POSITION POS = m_Traversing.GetHeadPosition();
		while (POS != NULL) {
			ObjectHolder *pOH = (ObjectHolder *) m_Traversing.GetNext( POS );
			List.AddHead( pOH );
			map_master->Remove( pOH->pos, pOH );
		}

		m_Traversing.Clear();

		CPoint ptDiff = ptPos - m_ptLast;
		MapMaster *pMapMaster = (MapMaster *) GetMapMaster();
		if (ptDiff.x >= pMapMaster->halfworldx) ptDiff.x -= pMapMaster->worldx;
		if (ptDiff.y >= pMapMaster->halfworldy) ptDiff.y -= pMapMaster->worldy;
		if (ptDiff.x < -pMapMaster->halfworldx) ptDiff.x += pMapMaster->worldx;
		if (ptDiff.y < -pMapMaster->halfworldy) ptDiff.y += pMapMaster->worldy;

		POS = List.GetHeadPosition();
		CObList Ignore;  Ignore.AddHead( this );

        int xLoc, yLoc, deltaX, deltaY;
        if (m_iDir == NORTH) {
          xLoc = ptPos.x + 15;
          yLoc = ptPos.y + 20;
          deltaX = 15;
          deltaY = 20;
        }
        else if (m_iDir == SOUTH) {
          xLoc = ptPos.x + 5;
          yLoc = ptPos.y + 20;
          deltaX = 15;
          deltaY = 20;
        }
        else {
          xLoc = ptPos.x;
          yLoc = ptPos.y;
          deltaX = 40;
          deltaY = 10;
        }
        
        while (POS != NULL) {
			ObjectHolder *pOH = (ObjectHolder *) List.GetNext( POS );
			if (pOH->ob == this) {
				continue;
			}
			CPoint3D *ptOld = &(pOH->pos);
			if (pOH->Type() == PLAYER) {
				Player *pPlayer = (Player *) (pOH->ob);
				ptOld = &(pPlayer->pos);
			}
 			CPoint3D ptNew3D = pOH->pos + ptDiff;
            while (abs(ptNew3D.x - xLoc ) > deltaX) {
              ptNew3D.x = (ptNew3D.x + xLoc) / 2;
            }
            while (abs(ptNew3D.y - yLoc) > deltaY) {
              ptNew3D.y = (ptNew3D.y + yLoc) / 2;
            }
			CPoint ptCellNew = map_master->SetCell( ptNew3D );
			map_master->UpdateCell( *ptOld, ptNew3D, pOH ); //&Ignore );
			if (!m_Traversing.Find( pOH ))
				m_Traversing.Insert( pOH, ptCellNew.x, ptCellNew.y );
			if (pOH->Type() == PLAYER) {
				Player *pPlayer = (Player *) (pOH->ob);
				if (pPlayer->control_player < 0) {
					CMainFrame *pMainFrame = GetMainFrame();
					pMainFrame->m_ptMap = pPlayer->pos;
					if ((map_master->UpdateOHList( pMainFrame->m_ptMap )) == -3) {
						//pMainFrame->Load();
						SetLoaded( 1 );
					}
				}
			}
		}
		m_ptLast = ptPos;
	}
}


Mast::Mast( CString n ) : Object( n ) {
	image = &m_DDImage;
	Images = 1;
	moveable = 0;
	m_pShip = NULL;
	CreateBitmap();
}

Mast::~Mast() {
	//if (m_pShip != NULL) m_pShip->m_pMast = NULL;
}

IMPLEMENT_SERIAL( Mast, Object, VERSIONABLE_SCHEMA|1 );

void Mast::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );
	
	if (ar.IsStoring()) {
	} else {
	}

	//m_pMast = new Mast();
	//m_pMast->SetShip( this );

	//m_pMast->m_iOnObject = m_iKeyNum = 12345;
	//ObjectHolder *pMastHolder = new ObjectHolder( CPoint3D(5,5,0), m_pMast );
	//m_Traversing.Insert( pMastHolder, 0, 0 );
	//if (m_iKeyNum >= 0) GetMainFrame()->AddToKeys( this );

}

void Mast::SetShip( Ship *pShip ) {
	m_pShip = pShip;
	m_iOnObject = pShip->m_iKeyNum;
}

int Mast::Properties() {
	if (!IsBuildMode()) return 0;

	return 1; // no further processing
}

int Mast::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	if (m_pShip == NULL) return 0;

	m_pShip->ReceiveSignal( iSignal, pPlayer );
	m_iWhichImageX = m_pShip->m_iOpen;
	return 1;
}

Image Mast::m_DDImage;
int Mast::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 42, 81 );
		m_DDImage.SetHotPoint( 19, 73 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_MAST, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}





IMPLEMENT_SERIAL( FloorChange, Object, 1 );

void FloorChange::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iCurrentFloor;
		// don't save m_ptCell -- it'll be set when added to map
	} else {
		ar >> m_iCurrentFloor;
	}
}

FloorChange::FloorChange( ) : Object( "FloorChange" ),
	m_iCurrentFloor( MapCell::WATER ), m_iAddingToMap( 0 )
{
	m_ptCell = CPoint( -1, -1 );
	moveable = 0;
	m_cWhere |= WATER_OBJECT; // DrawBridge can be placed on water ;)
}

FloorChange::~FloorChange() {}

void FloorChange::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	m_ptCell = ptCell; 
	m_iAddingToMap = 1;
	ReceiveSignal( m_iCurrentFloor );
	m_iAddingToMap = 0;
}

int FloorChange::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CFloorChangeProp *pFloorChange = new CFloorChangeProp();
	pFloorChange->m_iFloor = m_iCurrentFloor;

	propSheet.AddPage( pFloorChange );
	propSheet.SetActivePage( propSheet.GetPageIndex( pFloorChange ) );

	return 1;
}

int FloorChange::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CFloorChangeProp *pFloorChange = (CFloorChangeProp *) propSheet.GetPage( 0 );
	m_iCurrentFloor = pFloorChange->m_iFloor;
	ReceiveSignal( m_iCurrentFloor, NULL );

	propSheet.RemovePage( 0 );
	delete pFloorChange;

	return 1;
}

int FloorChange::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	// overall objective is to change the material type of the floor

	// first grab map_master
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	MapMaster *pMapMaster = (MapMaster *) pMainFrame->map_master;

	int x = pMapMaster->tx + m_ptCell.x, y = pMapMaster->ty + m_ptCell.y;
	if (x >= pMapMaster->worldcellx) x -= pMapMaster->worldcellx;
	if (y >= pMapMaster->worldcelly) y -= pMapMaster->worldcelly;
	if (m_ptCell.x != -1 && m_ptCell.y != -1) { // not on the screen
		MapCell &mc = pMapMaster->cellarray[m_ptCell.x][m_ptCell.y];
		mc.ClearInherent();
		CPoint ptPos = CPoint(x, y); //GetCellPos( CPoint(x, y) );

		mc.image_num = mc.m_iRoadNum = iSignal;
		mc.SetImage( ptPos, iSignal, pMapMaster ); 
		//pMapMaster->cellarray[m_ptCell.x][m_ptCell.y].image = &MapCell::image_array[ iSignal ];
	}
	m_iCurrentFloor = iSignal;

	return 1;
}

int FloorChange::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
						   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (pMainFrame->build_mode == 1) 
		return Object::DrawObject( pDDSurface, pt, rScreen, ptTrue, iOpaque );

	else return 0;
}


IMPLEMENT_SERIAL( Gas, Object, 1 );

void Gas::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iOn;
		ar << tTime << tDt;
	} else {
		ar >> m_iOn;
		ar >> tTime >> tDt;
		tTime = 0; // oops

		// add it to Do list
		ReceiveSignal( m_iOn );
	}
}

Gas::Gas( ) : Object( "Gas" ),
	m_iOn( 1 )
{
	moveable = 0;
	m_cWhere |= WATER_OBJECT; // DrawBridge can be placed on water ;)
	tTime = 0;
	tDt = 200;
	m_iLastExplosion = 0;
}

Gas::~Gas() {
	ReceiveSignal( 0 );
}

void Gas::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	m_ptCell = ptCell; 
	ReceiveSignal( m_iOn );
}

int Gas::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	m_iOn = iSignal;

	if (m_iOn) {
		// add it to Do list
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (pMainFrame == NULL) return 0;
		
		if (!pMainFrame->DoObjects.Find( this )) pMainFrame->DoObjects.AddHead( this );
	} else {
		// remove it from Do list
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (pMainFrame == NULL) return 0;
		POSITION POS = pMainFrame->DoObjects.Find( this );
		if (POS != NULL) pMainFrame->DoObjects.RemoveAt( POS );

		// remove it from the map
		if (m_pHolder != NULL) {
			int iRemove = pMainFrame->map_master->Remove( m_pHolder->pos, m_pHolder );
			if (iRemove) delete m_pHolder, m_pHolder = NULL;
			else m_pHolder->ob = NULL;
		}
	}
	return 1;
}

int Gas::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
						   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (pMainFrame->build_mode == 1) 
		return Object::DrawObject( pDDSurface, pt, rScreen, ptTrue, iOpaque );

	else return 0;
}

int Gas::Do(unsigned long int time , MapMaster * )
{
	if (time - tTime < tDt) return 0;
	m_iLastExplosion -= ( time - tTime );
	tTime = time;
	if (m_iLastExplosion > 0) return 0;
	m_iLastExplosion = 0;

	CPoint3D ptGas = m_pHolder->pos;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// get lights
	CObList &Lights = pMainFrame->map_master->m_AllLights;
	POSITION POS = Lights.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = (ObjectHolder *) Lights.GetNext( POS );
		LightSource *pLightSource = pOH->ob->GetLightSource();
		if (!pLightSource->m_iBurning) continue;  // if it doesn't burn, it can't explode
		if (!pLightSource->m_iOn) continue;  // if it doesn't burn, it can't explode

		// see if its in range
		CPoint3D ptLight = pOH->pos;
		CPoint ptDist = ptGas - ptLight;
		double dDist = sqrt( ptDist.x * ptDist.x + ptDist.y * ptDist.y );

		int iOverlap = 1;
		int &r1 = pLightSource->m_iMinRad;
		int &r2 = pLightSource->m_iMaxRad;
		int r3 = int (dDist) - 100;
		int r4 = int (dDist) + 100;
		if (r3 > r2 || r4 < r1) iOverlap = 0;

		if (!iOverlap) continue;

		// now see if path is clear
		int iPathClear = 1;
		// first see if path is clear
		MapMaster *pMapMaster = (MapMaster *) GetMapMaster();
		CPoint ptTarget = ptGas;
		if (ptTarget.x - ptLight.x >= pMapMaster->halfworldx) ptTarget.x -= pMapMaster->worldx;
		if (ptTarget.y - ptLight.y >= pMapMaster->halfworldy) ptTarget.y -= pMapMaster->worldy;
		if (ptTarget.x - ptLight.x < -pMapMaster->halfworldx) ptTarget.x += pMapMaster->worldx;
		if (ptTarget.y - ptLight.y < -pMapMaster->halfworldy) ptTarget.y += pMapMaster->worldy;

		Line line( ptLight, ptTarget );
		CObList Ignore;  
		Ignore.AddHead( (*pOH)() );
		while (!line.Done()) {
			CPoint point = line.Iterate();
			CPoint3D p3D(point.x, point.y, 0);
			if ( pMainFrame->map_master->GetCollisionPartner( this, p3D, Ignore, 1) ) { 
				iPathClear = 0;
				break;
			}
		}
		if (!iPathClear) continue;

		// looks like its in range and path is clear... BOOM!
		m_iLastExplosion = 4000;
		Explosion *pExplosion = new Explosion();
		ObjectHolder *pOHNew = new ObjectHolder( ptGas, pExplosion );
		Ignore.AddHead( this );
		pMainFrame->map_master->Insert( ptGas, pOHNew, Ignore );
		POS = NULL; // break out
	}

	return 0;
}
 

IMPLEMENT_SERIAL( Storm, Object, 1 );

void Storm::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iOn;
		ar << tTime << tDt;
	} else {
		ar >> m_iOn;
		ar >> tTime >> tDt;
		tTime = 0; // oops

		// add it to Do list
		ReceiveSignal( m_iOn );
	}
}

Storm::Storm( ) : Object( "Storm" ),
	m_iOn( 1 )
{
	moveable = 0;
	m_cWhere |= WATER_OBJECT; // DrawBridge can be placed on water ;)
	tTime = 0;
	tDt = 1000;
}

Storm::~Storm() {
	ReceiveSignal( 0 );
}

void Storm::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	m_ptCell = ptCell; 
	ReceiveSignal( m_iOn );
}

int Storm::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	m_iOn = iSignal;

	if (m_iOn) {
		// add it to Do list
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (pMainFrame == NULL) return 0;
		
		if (!pMainFrame->DoObjects.Find( this )) pMainFrame->DoObjects.AddHead( this );
	} else {
		// remove it from Do list
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (pMainFrame == NULL) return 0;
		POSITION POS = pMainFrame->DoObjects.Find( this );
		if (POS != NULL) pMainFrame->DoObjects.RemoveAt( POS );

		// remove it from the map
		if (m_pHolder != NULL) {
			int iRemove = pMainFrame->map_master->Remove( m_pHolder->pos, m_pHolder );
			if (iRemove) delete m_pHolder, m_pHolder = NULL;
			else m_pHolder->ob = NULL;
		}
	}
	return 1;
}

int Storm::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
						   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (pMainFrame->build_mode == 1) 
		return Object::DrawObject( pDDSurface, pt, rScreen, ptTrue, iOpaque );

	else return 0;
}

int Storm::Do(unsigned long int time , MapMaster * )
{
	if (time < tTime) return 0;
	tTime = time + 100 * (:: rand() % 10) + 1000;
	if (::rand() % 4) return 0; // 1 in four chance of lightning
	CPoint &ptCenter = GetMapMaster()->cell;
	if (m_ptCell.x < ptCenter.x - 3) return 0;
	if (m_ptCell.x > ptCenter.x + 3) return 0;
	if (m_ptCell.y < ptCenter.y - 3) return 0;
	if (m_ptCell.y > ptCenter.y + 3) return 0;

	CPoint3D ptLightning = m_pHolder->pos;
	ptLightning += CPoint3D( -CELLX / 2 + ::rand() % CELLX, -CELLY/2 + ::rand() % CELLY, 0);

	Lightning *pLightning = new Lightning();
	ObjectHolder *pOHNew = new ObjectHolder( ptLightning, pLightning );
	CObList Ignore;
	Ignore.AddHead( this );
	if (!GetMapMaster()->Insert( ptLightning, pOHNew, Ignore )) {
		pLightning->m_pHolder = NULL;
		delete pLightning;
		delete pOHNew;
	}

	return 0;
}
 
