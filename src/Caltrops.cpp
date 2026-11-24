// Caltrops.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "Caltrops.h"
#include "Globals.h"
#include "Player.h"
#include "Pevent.h"
#include "MagicProperties.h"
#include "MainFrm.h"
#include "DSound.h"
#include "Keys.h"
#include "Obj_Hold.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// Caltrops 

IMPLEMENT_SERIAL( Caltrops, Trap, 1 );
void Caltrops::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Trap));
	Trap::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iPoisoned;
	} else {
		ar >> m_iPoisoned;
	}
}

Caltrops::Caltrops() : Trap("Caltrops") {
	Images = 2;
	image =  &m_DDImage;
	obstacle = &m_DDObstacle;
	CreateBitmap();
	m_iPoisoned = 0;
	m_iNum = 0;
}

int Caltrops::WalkUpon( CPoint3D &ptNewPos, Object *pObject ) {
	if (pObject->Type() != PLAYER) return 0;

	Player *pPlayer = (Player *) pObject;
	if (pPlayer->m_pMagicProp->m_iLevitate) return 1; // no damage if levitating

	m_iNum++;
	if (m_iNum > 2) {
		m_iNum = 0;
	} else return 1;

	if (m_iPoisoned) 
		pPlayer->Hit( 10, Player::POISON_HIT );
	else 
		pPlayer->Hit( 1 );

	// slow 'em down
	//event_queue->Delay( (unsigned long) 5000 );

	pPlayer->event_queue->Add( ObjectEvent::DELAY, 0, NULL, NULL, CPoint(pPlayer->move_time*5, 0)  );

	return 1; // can walk upon
}

Image Caltrops::m_DDImage;
Image Caltrops::m_DDObstacle;
int Caltrops::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 3, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 24, 24 );
		m_DDImage.SetHotPoint( 12, 12 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_CALTROPS, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		Caltrops::m_DDObstacle.SetObstacle(1);
		Caltrops::m_DDObstacle.set( 24, 24, 12, 12, IDB_CALTROPS1, 3, 1);
	}


	return 1;
}

#include "CaltropProp.h"

int Caltrops::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CCaltropProp *pCaltrop = new CCaltropProp();
	pCaltrop->m_bPoisoned = m_iPoisoned;
	propSheet.AddPage( pCaltrop );
	propSheet.SetActivePage( propSheet.GetPageIndex( pCaltrop ) );

	return 1;
}

int Caltrops::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CCaltropProp *pCaltrop = (CCaltropProp *) propSheet.GetPage( 0 );
	m_iPoisoned = pCaltrop->m_bPoisoned;

	propSheet.RemovePage( 0 );
	delete pCaltrop;

	return 1;
}




IMPLEMENT_SERIAL( WeightTrigger, Trap, 1 );

void WeightTrigger::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Trap));
	Trap::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iTriggered << m_iKeyTriggerNum << m_iSignal;
	} else {
		ar >> m_iTriggered >> m_iKeyTriggerNum >> m_iSignal;
	}
}

WeightTrigger::WeightTrigger() : Trap("WeightTrigger") {
	Images = 2; // image is base image
	obstacle = &m_DDObstacle;
	CreateBitmap();
	m_iTriggered = 0;
	moveable = 0;

	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound = new CDSound( "UgAttack.wav" );
	}
}

WeightTrigger::~WeightTrigger() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		delete m_pSound;  m_pSound = NULL;
	}
}

CDSound *WeightTrigger::m_pSound;
int WeightTrigger::m_iCnt;

int WeightTrigger::WalkUpon( CPoint3D &ptNewPos, Object *pObject ) {
	if (pObject->Type() != PLAYER) return 1;

	Player *pPlayer = (Player *) pObject;
	// triggers should only be flung by controlling players
	if (!pPlayer->control_player) return 1;

	if (m_iTriggered) 
		return 1;
	else {
		m_iTriggered = 1;
		// if the lever has had its keynum set, find matches and do them
		if (m_iKeyTriggerNum >= 0) {
			// find KeyStorage
			CObList &KeyList = GetMainFrame()->m_KeyList;
			KeyStorage *pKeyFound = NULL;
			POSITION POS = KeyList.GetHeadPosition();
			while (POS != NULL) {
				KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
				if (pKeyStorage->m_iKeyNum == m_iKeyTriggerNum) {
					pKeyFound = pKeyStorage;
					POS = NULL;
				}
			}
			if (pKeyFound != NULL) { // found key
				CObList &Effected = pKeyFound->Attachments;
				POSITION pos = Effected.GetHeadPosition();
				while (pos != NULL) {
					Object *pEffected = (Object *) Effected.GetNext( pos );
					pEffected->ReceiveSignal( m_iSignal, NULL );
				}
			}
		}

		if (m_pHolder != NULL) {
			m_pSound->Play( m_pHolder->pos ); 
		}
	}

	return 1; // can walk upon
}

void WeightTrigger::Reset() {
	m_iTriggered = 0;
}

Image WeightTrigger::m_DDObstacle;
int WeightTrigger::CreateBitmap() {
	m_DDObstacle++;
	if (m_DDObstacle.m_iNumInUse == 1) {
		m_DDObstacle.SetObstacle(1);
		m_DDObstacle.set( 50, 50, 25, 25, IDB_CALTROPS2, 1, 1);
	}

	return 1;
}

int WeightTrigger::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
						   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque) {
	if (IsBuildMode() == 1) 
		return Object::DrawObject( pDDSurface, pt, rScreen, ptTrue, iOpaque );

	else return 0;
}

int WeightTrigger::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CCaltropProp *pCaltrop = new CCaltropProp();
	pCaltrop->m_bPoisoned = m_iTriggered;
	pCaltrop->m_iSignal = m_iSignal;
	pCaltrop->m_iKeyNum = m_iKeyTriggerNum;
	propSheet.AddPage( pCaltrop );
	propSheet.SetActivePage( propSheet.GetPageIndex( pCaltrop ) );

	return 1;
}

int WeightTrigger::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CCaltropProp *pCaltrop = (CCaltropProp *) propSheet.GetPage( 0 );
	m_iTriggered = pCaltrop->m_bPoisoned;
	m_iSignal = pCaltrop->m_iSignal;
	m_iKeyTriggerNum = pCaltrop->m_iKeyNum;

	propSheet.RemovePage( 0 );
	delete pCaltrop;

	return 1;
}


