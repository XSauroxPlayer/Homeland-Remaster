#include "stdafx.h"
#include "Homeland.h"

//#include <stdio.h>
#include <afx.h> 
#include "object.h"
#include "bitmap.h"
#include "Traps.h"
#include "Missile.h"
#include "MainFrm.h"
#include "Map.h"
#include "LightSource.h"
#include "Player.h"
#include "Line.h"
#include "MapCell.h"
#include "Globals.h"
#include "DSound.h"
#include "Spells.h"
#include "MissileProp.h"
#include "StairsProp.h"
#include "Group.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CObList TrapList;

Object *GetTrap( const UINT &stype ) {
	POSITION pos = TrapList.GetHeadPosition();
	for (; pos!=NULL; TrapList.GetNext( pos )) {
		Trap *pTrap = (Trap *) TrapList.GetAt( pos );
		if ( pTrap->SType() == stype ) return pTrap;
	}
	return NULL;
}


IMPLEMENT_SERIAL( Trap, Object, 1 );
void Trap::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );
}



IMPLEMENT_SERIAL( MissileShooter, Trap, 1 );

void MissileShooter::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Trap));
	Trap::Serialize( ar );

	if ( ar.IsStoring() ) {
		// need missile type
		ar << m_bActive;
		ar << m_ptPos;
		ar << m_pMissile << m_iMissileType;
		ar << m_iTimeInterval << m_iTimeLast;
		ar << m_iType;
		ar << m_iFireCnt;
	} else {
		ar >> m_bActive;
		ar >> m_ptPos;
		ar >> m_pMissile >> m_iMissileType;
		ar >> m_iTimeInterval >> m_iTimeLast;
		ar >> m_iType;
		ar >> m_iFireCnt;

		// get time right
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		m_iTimeLast = pMainFrame->m_time - m_iTimeInterval;

		Activate( m_bActive );
	}

}

MissileShooter::MissileShooter() : Trap("Missile Shooter") {
	Images = 1;
	image = &m_DDImage;
	m_pMissile = NULL;
	m_iTimeLast = 0;
	m_iTimeInterval = 500;
	m_bActive = FALSE;
	m_ptPos = CPoint(0, 0);
	m_iMissileType = NORMAL;
	m_iType = 0;
	moveable = 0; // base class variable - not moveable by player
	m_iFireCnt = 0;
	CreateBitmap();
}

MissileShooter::~MissileShooter() {
	if (m_pMissile != NULL) delete m_pMissile;
	if (GetMapMaster() == NULL) return;

	if (m_pHolder!=NULL) {
		int iRemove = GetMapMaster()->Remove( m_pHolder->pos, m_pHolder );
		if (iRemove) delete m_pHolder, m_pHolder = NULL;
		else m_pHolder->ob = NULL;
	}
	if (m_bActive) Activate( FALSE ); // pull it from the list
}
	

int MissileShooter::Do(	unsigned long int time, MapMaster *map_master) {	
	if (time > m_iTimeLast + m_iTimeInterval ) {
		m_iTimeLast = time;

		// put FiredMissile in DoObjects for updating position
		CPoint ptTarget( m_ptPos );
		int iFoundTarget = 0;
		Player *pTargetPlayer = NULL;
		UINT dT = 10;

		if (m_iType == 0) { // straight
			iFoundTarget = 1;
			switch( m_iWhichImageX ) {
			case 0:
				ptTarget.y += 1000;
				break;
			case 1:
				ptTarget.x += 1000;
				break;
			case 2:
				ptTarget.y -= 1000;
				break;
			case 3:
				ptTarget.x -= 1000;
				break;
			default:
				app_assert( NULL );
			}
		} else { // at player
			CObList PlayersInReach;
			MapMaster *map_master = GetMapMaster();
			if (map_master == NULL) return 0;

			// go thru nearby cells
			CPoint3D pt = m_ptPos;
			map_master->UpdatePos( pt );
			CPoint c = map_master->SetCell( pt );

			if (!map_master->RelativeCell( c, c )) return 0;
			for (int cx = c.x-2; cx <= c.x+2; cx++) {
				for (int cy = c.y-2; cy <= c.y+2; cy++) {
					if (cx < 0 || cy < 0) continue;
					if (cx >= map_master->wide || cy >= map_master->high) continue;

					// search this cell for players
					MapCell &cell = map_master->cellarray[cx][cy];

					SortedOHList &ploh = map_master->cellarray[cx][cy].celllist;
					POSITION POS = ploh.GetHeadPosition();
					while (POS != NULL) {
						ObjectHolder *pOH = (ObjectHolder *) ploh.GetNext( POS );
						if (pOH->Type() != PLAYER) continue;

						Player *pPlayer = (Player *) (*pOH)();

						// make sure there's no obstructions
						MapMaster *pMapMaster = (MapMaster *) GetMapMaster();
						CPoint ptTarget = pPlayer->pos;
						if (ptTarget.x - m_ptPos.x >= pMapMaster->halfworldx) ptTarget.x -= pMapMaster->worldx;
						if (ptTarget.y - m_ptPos.y >= pMapMaster->halfworldy) ptTarget.y -= pMapMaster->worldy;
						if (ptTarget.x - m_ptPos.x < -pMapMaster->halfworldx) ptTarget.x += pMapMaster->worldx;
						if (ptTarget.y - m_ptPos.y < -pMapMaster->halfworldy) ptTarget.y += pMapMaster->worldy;

						Line line( m_ptPos, ptTarget );
						int empty_space = 1, iDone = 0;
						CObList Ignore;  Ignore.AddHead( this );  //Ignore.AddHead( defender );
						while (!line.Done() && !iDone) {
							CPoint point = line.Iterate();
							CPoint3D p3D(point.x, point.y, 0);
							ObjectHolder *pCollide = NULL;
							if ( pCollide = map_master->GetCollisionPartner( NULL, p3D, Ignore, 1 ) )  {
								if (pCollide->Type() == USEABLE) continue;
								iDone = 1; // reached something
								if (pCollide->ob != pPlayer) empty_space = 0; // its not the defender
							}
						}
						if (!empty_space) continue;
					
						PlayersInReach.AddHead( pPlayer );	
					}
				}
			}

			if (m_iType == 1) { // closest player
				POSITION POS = PlayersInReach.GetHeadPosition();
				int iMinDist = 1000000;
				while (POS != NULL) {
					Player *pPlayer = (Player *) PlayersInReach.GetNext( POS );
					int iDist = map_master->sqrdist( pPlayer->pos, m_ptPos );
					if (iDist < iMinDist) {
						iMinDist = iDist;
						ptTarget = pPlayer->pos;
						iFoundTarget = 1;
						pTargetPlayer = pPlayer;
					}
				}
			} else if (PlayersInReach.GetCount() > 0) { // random player 
				POSITION POS = PlayersInReach.GetHeadPosition();
				int iCount = PlayersInReach.GetCount();
				int iWhich = ::rand()%iCount;
				iCount = 0;
				while (POS != NULL) {
					Player *pPlayer = (Player *) PlayersInReach.GetNext( POS );
					if (iCount == iWhich) {
						ptTarget = pPlayer->pos;
						iFoundTarget = 1;
						POS = NULL;
						pTargetPlayer = pPlayer;
					}
				}
			}
		}

		if (!iFoundTarget) return 0; // no target found

		Missile *pMissile = NULL;
		LightSource *pLight = NULL;

		// pick type of Missile
		switch( m_iMissileType ) {
		case FIRE:
			pLight = new LightSource();
			pLight->m_iIntensity = 50;
			pMissile = new MagicMissile( 1, NULL, NULL, 10, Player::FIRE_HIT, pLight );
			dT = 10;
			break;
		case LIGHTNING:
			pLight = new LightSource();
			pLight->m_iIntensity = 20;
			pMissile = new MagicMissile( 2, NULL, NULL, 10, Player::AIR_HIT, pLight );
			dT = 6;
			break;
		case WATER:
			pLight = new LightSource();
			pLight->m_iIntensity = 20;
			pMissile = new MagicMissile( 3, NULL, NULL, 10, Player::WATER_HIT, pLight );
			dT = 10;
			break;
		case NORMAL:
		default:
			pMissile = new Missile( this, NULL );
		}

		// put ObjectHolder in map for drawing
		ObjectHolder *pOH = new ObjectHolder( m_ptPos, pMissile );
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		int iTargetPlayer = -1;
		if (pTargetPlayer != NULL) iTargetPlayer = pTargetPlayer->m_iPlayerNum;
		FiredMissile *pFired = new FiredMissile( pMissile, -1, iTargetPlayer, m_ptPos, ptTarget, 
			time, dT, pOH );
		CObList Ignore;
		pMainFrame->map_master->Insert( pOH->pos, pOH, Ignore );

		// add it to DoObjects
		if (!pMainFrame->DoObjects.Find( pFired )) 
			pMainFrame->DoObjects.AddHead( pFired );
	}

	if (m_iFireCnt > 0) {
		m_iFireCnt--;
		if (m_iFireCnt == 0) {
			Activate( 0 );
		}
	}

	return 1;
}
	
void MissileShooter::Activate( const BOOL &activate ) {	
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	m_bActive = activate;
	if (activate) {
		if (!pMainFrame->DoObjects.Find( this )) pMainFrame->DoObjects.AddHead( this );
	} else {
		POSITION pos = pMainFrame->DoObjects.Find( this );
		if (pos != NULL) pMainFrame->DoObjects.RemoveAt( pos );
	}
}
		
void MissileShooter::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	m_ptPos = ptPos;
	Activate( m_bActive ); // need to reactivate
}

int MissileShooter::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CMissileProp *pMissile = new CMissileProp();
	pMissile->m_iTimeInterval = m_iTimeInterval;
	pMissile->m_bActive = m_bActive;
	pMissile->m_iType = m_iType;
	pMissile->m_iMissileType = m_iMissileType;
	propSheet.AddPage( pMissile );
	propSheet.SetActivePage( propSheet.GetPageIndex( pMissile ) );

	return 1;
}

int MissileShooter::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CMissileProp *pMissile = (CMissileProp *) propSheet.GetPage( 0 );
	m_iTimeInterval = pMissile->m_iTimeInterval;
	m_bActive = pMissile->m_bActive;
	m_iType = pMissile->m_iType;
	m_iMissileType = pMissile->m_iMissileType;
	Activate( m_bActive );
	propSheet.RemovePage( 0 );
	delete pMissile;

	return 1;
}



int MissileShooter::ReceiveSignal( const int &iSignal, Player *pPlayer ) {

	if (iSignal == 1 || iSignal == 0) {
		Activate( iSignal );
		return 1;
	}

	if (iSignal == 2) {
		// fire once
		m_iFireCnt = iSignal - 1;
		Activate( 1 );
		return 1;
	}

	return 0;
}

Image MissileShooter::m_DDImage;
int MissileShooter::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 4, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 32, 32 );
		m_DDImage.SetHotPoint( 16, 16, 20 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_MISSILE_SHOOTER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}



IMPLEMENT_SERIAL( Stairs, Trap, VERSIONABLE_SCHEMA|2 );

void Stairs::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Trap));
	Trap::Serialize( ar );

	if ( ar.IsStoring() ) {
		ar << m_szWorldFileName;
		ar << m_ptPos;
		ar << m_iUp;
	} else {
		ar >> m_szWorldFileName;
		ar >> m_ptPos;
		if (nVersion > 1) ar >> m_iUp;
		if (m_iUp) {
			image =  &m_DDImageUp;
			obstacle = &m_DDObstacleUp;
		} else {
			image =  &m_DDImageDown;
			obstacle = &m_DDObstacleDown;
		}

	}

}

Stairs::Stairs() : Trap("Stairs") {
	moveable = 0;
	Images = 2;
	image =  &m_DDImageDown;
	obstacle = &m_DDObstacleDown;
	m_szWorldFileName = CString("World.hld");
	m_ptPos = CPoint(0,0);
	m_iUp = 0;

	m_iOnStairs = 0;
	CreateBitmap();
}

Stairs::~Stairs() {
	RemoveBitmap();
}

int Stairs::WalkUpon( CPoint3D &ptNewPos, Object *pObject ) {
	if (pObject->Type() != PLAYER) return 0;

	Player *pPlayer = (Player *) pObject;
	if (m_iUp) return 0;

	if (pPlayer->control_player < 0) {
		//CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		//if (!m_iOnStairs && !pMainFrame->m_pSaveStairs && DDMessageBox("Do you want to take the stairs?", MB_YESNO) == IDYES) {
		//	pMainFrame->SaveStairs( this );
		//} else {
			if (pPlayer->Parent != NULL && pPlayer->Parent->m_pLeader != NULL 
				&& pPlayer->Parent->m_pLeader->m_pDriving != NULL) return 0;
			m_iOnStairs = 1;
		//}
		return 1;
	} 

	return 1; // can walk upon
}

Image Stairs::m_DDImageDown, Stairs::m_DDImageUp;
Image Stairs::m_DDObstacleDown, Stairs::m_DDObstacleUp;
int Stairs::CreateBitmap() {
	m_DDImageDown++;
	m_DDImageUp++;
	if (m_DDImageDown.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImageDown.SetCells( 1, 1 );
		m_DDImageDown.SetSurfaceCnt( m_iShades );
		m_DDImageDown.SetSize( 72, 36 );
		m_DDImageDown.SetHotPoint( 36, 14 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImageDown.SetShading( i, m_iShades );
			m_DDImageDown.SetImageID( IDB_STAIRS_DOWN, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImageDown.DirectDrawInit();

		m_DDImageUp.SetCells( 1, 1 );
		m_DDImageUp.SetSurfaceCnt( m_iShades );
		m_DDImageUp.SetSize( 85, 123 );
		m_DDImageUp.SetHotPoint( 41, 117 );
		for (i=0; i<m_iShades; i++) {
			m_DDImageUp.SetShading( i, m_iShades );
			m_DDImageUp.SetImageID( IDB_STAIRS_UP, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImageUp.DirectDrawInit();

		m_DDObstacleDown.SetObstacle(1);
		m_DDObstacleDown.set( 92, 86, 41, 44, IDB_STAIRS_OB_DOWN, 1, 1);
		m_DDObstacleUp.SetObstacle(1);
		m_DDObstacleUp.set( 92, 86, 41, 44, IDB_STAIRS_OB_UP, 1, 1);
	}

	return 1;
}

int Stairs::RemoveBitmap() {
	m_DDImageUp--;
	m_DDImageDown--;
	if (m_DDImageUp.m_iNumInUse == 0) {
		m_DDImageUp.CleanupDirectDraw();
		m_DDImageDown.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

extern int Min( const int &i1, const int &i2) ;

int Stairs::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
						   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque) {
	int iDist = GetShadeNumber( ptTrue, image->m_iTotShades );
	int iD2 = GetShadeNumber( CPoint3D( ptTrue.x - 20, ptTrue.y-10, ptTrue.z), image->m_iTotShades );
	if (iD2 > 0) iDist = Min( iDist, iD2 );
	iD2 = GetShadeNumber( CPoint3D( ptTrue.x - 20, ptTrue.y+10, ptTrue.z), image->m_iTotShades );
	if (iD2 > 0) iDist = Min( iDist, iD2 );
	iD2 = GetShadeNumber( CPoint3D( ptTrue.x+20, ptTrue.y-10, ptTrue.z), image->m_iTotShades );
	if (iD2 > 0) iDist = Min( iDist, iD2 );
	iD2 = GetShadeNumber( CPoint3D( ptTrue.x+20, ptTrue.y+10, ptTrue.z), image->m_iTotShades );
	if (iD2 > 0) iDist = Min( iDist, iD2 );
	if (iDist < 0) {
		m_iHidden = 1;
		return 0; // don't draw
	} else m_iHidden = 0;

	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	//image->m_iWhichSurf = m_iOpen;

	image->m_iWhichSurf = iDist;
	int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? CBLUE : 0 ; 
	if (image->put( pDDSurface, pt, rScreen, iWhichx, iWhichy, iOutline ) == DDERR_SURFACELOST) {
	}

	return 0; 
}

int Stairs::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CStairsProp *pStairs = new CStairsProp();
	pStairs->m_szWorldFileName = GetWorldName();
	pStairs->m_iXPos = m_ptPos.x;
	pStairs->m_iYPos = m_ptPos.y;
	pStairs->m_bUp = m_iUp;

	propSheet.AddPage( pStairs );
	propSheet.SetActivePage( propSheet.GetPageIndex( pStairs ) );

	return 1;
}

int Stairs::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CStairsProp *pStairs = (CStairsProp *) propSheet.GetPage( 0 );
	SetWorldName( pStairs->m_szWorldFileName );
	m_ptPos.x = pStairs->m_iXPos;
	m_ptPos.y = pStairs->m_iYPos;
	m_iUp = pStairs->m_bUp;
	if (m_iUp) {
		image =  &m_DDImageUp;
		obstacle = &m_DDObstacleUp;
	} else {
		image =  &m_DDImageDown;
		obstacle = &m_DDObstacleDown;
	}

	propSheet.RemovePage( 0 );
	delete pStairs;

	return 1;
}


CString Stairs::GetMessage() {
	return CString("Do you want to take the stairs?");
}



IMPLEMENT_SERIAL( Teleporter, Stairs, VERSIONABLE_SCHEMA|1 );

int Teleporter::m_iCnt;
CDSound *Teleporter::m_pSound[Teleporter::st_AllSounds];
void Teleporter::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Stairs));
	Stairs::Serialize( ar );

	obstacle = image = &m_DDImage; //have to reset it, cause stairs did
}

Teleporter::Teleporter() : Stairs() {
	moveable = 0;
	Images = 1;
	obstacle = image = &m_DDImage;
	special_name = name = CString("Teleporter");

	CreateBitmap();
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Teleport] = new CDSound( "Teleport.wav" );
	}
}

Teleporter::~Teleporter() {
	RemoveBitmap();
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
}

int Teleporter::WalkUpon( CPoint3D &ptNewPos, Object *pObject ) {
	if (pObject->Type() != PLAYER) return 0;
	if (!m_iUp) return 0; // up means ON

	Player *pPlayer = (Player *) pObject;

	if (pPlayer->control_player < 0) {
		if (pPlayer->Parent != NULL && pPlayer->Parent->m_pLeader != NULL 
			&& pPlayer->Parent->m_pLeader->m_pDriving != NULL) return 0;

		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		pMainFrame->SaveStairs( this );
		TeleportSound();
		return 1;
	} 

	return 1; // can walk upon
}

int Teleporter::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	if (pPlayer == NULL) return 0;

	if (!m_iUp) return 0; // up means ON
	if (pPlayer->control_player) {
		if (pPlayer->Parent != NULL && pPlayer->Parent->m_pLeader != NULL 
			&& pPlayer->Parent->m_pLeader->m_pDriving != NULL) return 0;

		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		pMainFrame->SaveStairs( this );
		TeleportSound();
		return 1;
	} 

	return 1; // can walk upon

}

Image Teleporter::m_DDImage;
int Teleporter::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 85, 66 );
		m_DDImage.SetHotPoint( 40, 30 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TELEPORTER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect(-30, -20, 30, 20) );
	}

	return 1;
}

int Teleporter::RemoveBitmap() {
	m_DDImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

int Teleporter::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CStairsProp *pStairs = new CStairsProp();
	pStairs->m_szWorldFileName = GetWorldName();
	pStairs->m_iXPos = m_ptPos.x;
	pStairs->m_iYPos = m_ptPos.y;
	pStairs->m_bUp = m_iUp;

	propSheet.AddPage( pStairs );
	propSheet.SetActivePage( propSheet.GetPageIndex( pStairs ) );

	return 1;
}

int Teleporter::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CStairsProp *pStairs = (CStairsProp *) propSheet.GetPage( 0 );
	SetWorldName( pStairs->m_szWorldFileName );
	m_ptPos.x = pStairs->m_iXPos;
	m_ptPos.y = pStairs->m_iYPos;
	m_iUp = pStairs->m_bUp;  // up means on for teleporter

	propSheet.RemovePage( 0 );
	delete pStairs;

	return 1;
}

