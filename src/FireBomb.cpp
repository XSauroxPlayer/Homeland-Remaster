#include "stdafx.h"
#include "Homeland.h"

#include <stdio.h>
#include <afx.h> 
#include "object.h"
#include "bitmap.h"
#include "useable.h"
#include "MainFrm.h"
#include "Map.h"
#include "Player.h"
#include "MapCell.h"
#include "Globals.h"
#include "DDEdit.h"
#include "FireBomb.h"
#include "DMouse.h"
#include "Explosion.h"


IMPLEMENT_SERIAL( FireBomb, Useable, VERSIONABLE_SCHEMA|2 );


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void FireBomb::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Useable));
	Useable::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iPlayerNum;
	} else {
		if (nVersion > 1) ar >> m_iPlayerNum;
		else m_iPlayerNum = -1;
	}
}

FireBomb::FireBomb() : Useable( "FireBomb" ), m_iInitTime( 0 ) {
	m_iValue = 1000;
	image = &m_DDImage;
	Images = 1;
	m_iPlayerNum = -1;
	CreateBitmap();
}

void Player::DropOnScreen( Object *pDroppedObject ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// check if its ok
	if (!CanRemoveItem( pDroppedObject )) return;
	

	// bulk items might get duplicated
	int iBulk = (pDroppedObject->m_iBulkNum > 1); 

	// translate into screen coordinates
	CPoint ptDrop;
	ptDrop = pos - pMainFrame->m_ptMap;
	ptDrop.x -= ptDrop.y;
	ptDrop += CPoint( pMainFrame->sw2, pMainFrame->sh2 );

	if (!pMainFrame->rcScreen.PtInRect( ptDrop )) return;
	ObjectHolder *new_oh = pMainFrame->Add( pDroppedObject, ptDrop );
	if (new_oh != NULL) { // successfully added 
		RemoveItem( pDroppedObject, new_oh->ob->m_iBulkNum );
		pDroppedObject->m_iInventoryNum = -1;
		if (iBulk && pDroppedObject->m_iBulkNum < 1) {
			// if it was a bulk item and all was transfered, delete
			// b/c it was duplicated
			delete pDroppedObject;
		}
	} else { // no room to drop it
		DDMessageBox( "No space to drop that." );
	}
}

int FireBomb::Do(unsigned long int iTime, MapMaster *pMapMaster) { 
	if (m_iInitTime == 0) m_iInitTime = iTime;
	m_iWhichImageX = (( iTime - m_iInitTime ) / 300) % 3 + 1;
	if (iTime - m_iInitTime > 3000) {
		if (m_pHolder == NULL) return -2;

		// create explosion
		Explosion *pExplosion = new Explosion();
		pExplosion->SetRadius( 200 );
		pExplosion->SetDamage( 50, 100 );
		pExplosion->SetIntensity( 100 );
		pExplosion->SetPlayerNumber( m_iPlayerNum );

		ObjectHolder *pOHNew = new ObjectHolder( m_pHolder->pos, pExplosion );
		CObList Ignore;
		Ignore.AddHead( this );
		pMapMaster->Insert( m_pHolder->pos, pOHNew, Ignore );

		if (m_pHolder != NULL) {
			int iRemove = pMapMaster->Remove( m_pHolder->pos, m_pHolder );
			app_assert( iRemove );
			delete m_pHolder;
			m_pHolder = NULL;
			return -2; // deletes this
		}

	}
	return 0; 
}

int FireBomb::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	return Use( pPlayer, iSignal );
}


int FireBomb::Use( Player *pPlayer, int iVal ) {
	CMainFrame *pMainFrame = GetMainFrame();

	if (!pMainFrame->m_bTalking && !pMainFrame->m_bTrading && 
		!pMainFrame->m_bStatusing && !pMainFrame->m_bEquiping &&
		!pMainFrame->m_bSkillsing && pPlayer!=NULL) {
		pPlayer->DropOnScreen( this );
		m_iPlayerNum = pPlayer->m_iPlayerNum;
		pMainFrame->DoObjects.AddHead( this );
	}

	return -3; // break out of group Dos
}


Image FireBomb::m_DDImage, FireBomb::m_DDInventoryImage;
int FireBomb::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = 2;
		m_DDImage.SetCells( 5, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 18, 19 );
		m_DDImage.SetHotPoint( 9, 15 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_FIRE_BOMB2, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();

		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_FIRE_BOMB, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

int FireBomb::RemoveBitmap() {
	m_DDImage--;
	m_DDInventoryImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDInventoryImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *FireBomb::GetInventoryImage() {
	//m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage;
}

