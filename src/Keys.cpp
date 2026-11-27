#include "stdafx.h"
#include "Homeland.h"
#include "MainFrm.h"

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
#include "KeySelection.h"
#include "Walls.h"
#include "Keys.h"
#include "MagicProperties.h"
#include "Container.h"
#include "KeyProp.h"
#include "LeverProp.h"
#include "StateMachinceProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CObList scenerylist;

IMPLEMENT_SERIAL( KeyStorage, CObject, VERSIONABLE_SCHEMA|3 );

void KeyStorage::Serialize(CArchive& ar) {
	int nVersion = 3; // storing writes the schema in IMPLEMENT_SERIAL
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	CObject::Serialize( ar );
	if (nVersion < 3) Attachments.Serialize( ar );
	
	if (ar.IsStoring()) {
		ar << m_szDesc;
		ar << m_iKeyNum;
	} else {
		ar >> m_szDesc;
		if (nVersion > 1) ar >> m_iKeyNum;
	}
}

int Key::m_iCnt;
CDSound *Key::m_pSound[Container::st_AllSounds];
Key::Key( CString n ) : Object( n ) {
	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
	m_iWeight = 6;
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Locked] = new CDSound( "Locked.wav" );
		m_pSound[st_Unlock] = new CDSound( "Unlock.wav" );
	}
}

Key::~Key() {
	m_iCnt--;
	if (m_iCnt==0) {
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
}

IMPLEMENT_SERIAL( Key, Object, VERSIONABLE_SCHEMA|2 );

void Key::Serialize(CArchive& ar) {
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
	
	if (ar.IsStoring()) {
	} else {
	}
}


int Key::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CKeyProp *pKey = new CKeyProp();
	if (m_iKeyNum < 0) m_iKeyNum = 0;
	pKey->m_KeyNum = m_iKeyNum;
	pKey->m_szName = GetSpecialName();

	propSheet.AddPage( pKey );
	propSheet.SetActivePage( propSheet.GetPageIndex( pKey ) );

	return 1;
}

int Key::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CKeyProp *pKey = (CKeyProp *) propSheet.GetPage( 0 );
	m_iKeyNum = pKey->m_KeyNum;
	special_name = pKey->m_szName;

	propSheet.RemovePage( 0 );
	delete pKey;

	return 1;
}

int Key::Use( Player *pPlayer, int iVal ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->Target( pMainFrame->paused = 1 );
	pMainFrame->m_pUseOnTarget = this;
	pMainFrame->m_pTargetUser = pPlayer;
	CString szInfo;
	szInfo.Format( "Use key on..." );
	pMainFrame->m_pInfoWnd->SetText( szInfo );
	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL) {
		pMouse->SetTempCursor( &m_DDInventoryImage );
	}
	return 2;
}

int Key::UseOn( Player *pUsing, Object *pUsedOn) {
	// try to use the key on a door
	if (pUsedOn->IsKindOf( RUNTIME_CLASS( Wall ) ) ) {
		Wall *pWall = (Wall *) pUsedOn;
		if (pWall->m_iKeyNum == m_iKeyNum) { //its a match!!!
			pWall->ReceiveSignal( 3, pUsing ); // try to unlock
		} else {
			pWall->LockedSound();
		}
	} else if (pUsedOn->IsKindOf( RUNTIME_CLASS( Chest ) ) ){
		Container *pContainer = (Container *) pUsedOn;
		if (pContainer->m_iKeyNum == m_iKeyNum) { //its a match!!!
			pContainer->ReceiveSignal( 3, pUsing ); // try to unlock
		} else {
			pContainer->LockedSound();
		}
	}

	return 0;
}

int Key::CanUseOn( Object *pObject ) { 
	if (pObject->IsKindOf( RUNTIME_CLASS( FrontDoorBrick ) ) ) return 1;
	if (pObject->IsKindOf( RUNTIME_CLASS( SideDoorBrick ) ) ) return 1;
	if (pObject->IsKindOf( RUNTIME_CLASS( Chest ) ) ) return 1;
	return 0; 
}

Image Key::m_DDImage;
Image Key::m_DDInventoryImage;
int Key::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 24, 24 );
		m_DDImage.SetHotPoint( 12, 12 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_KEY, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage++;
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_KEY, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

Image *Key::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage;
}


Lever::Lever( CString n ) : Key( n ) {
	//delete image; // from Key
	image = &m_DDImage;
	Images = 1;
	m_iState = 0;
	m_iUpSignal = m_iDownSignal = -1;
	moveable = 0;
	m_iKeyTriggerNum = -1;
	m_bJammed = FALSE;
	m_iAccumulator = m_iAccumulatorTrigger = 0;
	CreateBitmap();
}

int Lever::ChangeState( const int &s ) {
	m_iState = s;
	this->SetImageNum( s, -1 );
	return 1;
}

IMPLEMENT_SERIAL( Lever, Key, VERSIONABLE_SCHEMA|5 );

void Lever::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Key));
	Key::Serialize( ar );
	
	if (ar.IsStoring()) {
		ar << m_iState;
		ar << m_iUpSignal;
		ar << m_iDownSignal;
		ar << m_iKeyTriggerNum;
		ar << m_bJammed;
		ar << m_iAccumulator << m_iAccumulatorTrigger;
	} else {
		ar >> m_iState;
		ar >> m_iUpSignal;
		ar >> m_iDownSignal;
		if (nVersion < 4) {
			if (m_iUpSignal == -1) m_iUpSignal = -2;
			if (m_iDownSignal == -1) m_iDownSignal = -2;
		}
		if (nVersion < 2) {
			m_iKeyTriggerNum = m_iKeyNum;
			m_iKeyNum = -1;
		} else {
			ar >> m_iKeyTriggerNum;
			ar >> m_bJammed;
		}
		if (nVersion > 4) {
			ar >> m_iAccumulator >> m_iAccumulatorTrigger;
		}
	}
}


int Lever::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CLeverProp *pLever = new CLeverProp();
	if (m_iKeyNum < 0) m_iKeyNum = 0;
	pLever->m_KeyNum = m_iKeyTriggerNum;
	pLever->m_iUp = m_iState;
	pLever->m_UpState = m_iUpSignal;
	pLever->m_DownState = m_iDownSignal;
	pLever->m_iAccumulator = m_iAccumulatorTrigger;
	if (m_bJammed==1) {
		pLever->m_iJammed = 1;
		pLever->m_bJammedStr = 0;
	}
	else if (m_bJammed==2) {
		pLever->m_iJammed = 0;
		pLever->m_bJammedStr = 1;
	} else {
		pLever->m_iJammed = 0;
		pLever->m_bJammedStr = 0;
	}

	propSheet.AddPage( pLever );
	propSheet.SetActivePage( propSheet.GetPageIndex( pLever ) );

	return 1;
}

int Lever::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CLeverProp *pLever = (CLeverProp *) propSheet.GetPage( 0 );
	m_iKeyTriggerNum = pLever->m_KeyNum;
	m_iUpSignal = pLever->m_UpState;
	m_iDownSignal = pLever->m_DownState;
	m_iState = pLever->m_iUp;
	m_bJammed = pLever->m_iJammed;
	m_iAccumulatorTrigger = pLever->m_iAccumulator;
	if (pLever->m_bJammedStr) m_bJammed = 2;
	ChangeState( m_iState );

	propSheet.RemovePage( 0 );
	delete pLever;

	return 1;
}

int Lever::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	if (iSignal == 3) { // jam/unjam
		m_bJammed = !m_bJammed;
		return 1;
	}

	if (m_iAccumulatorTrigger != 0) {
		if (iSignal == 0) m_iAccumulator--;
		if (iSignal == 1) m_iAccumulator++;
		if (iSignal != -1 || m_iAccumulator != m_iAccumulatorTrigger) return 1;
		else m_iState = !iSignal; // need to insure it flips
	}

	// unrecognized signal
	if (iSignal != UP && iSignal != DOWN && iSignal != FLIP && iSignal != -1) return 0;

	if (iSignal == DOWN && m_iState == DOWN) return 0;
	if (iSignal == UP && m_iState == UP) return 0;

	if (pPlayer != NULL && pPlayer->living <= 0) return 0;
	if (pPlayer != NULL && pPlayer->control_player == 0) return 0;

	CMainFrame *pMainFrame = GetMainFrame();

	if (m_bJammed == 1 || (m_bJammed && pPlayer == NULL)) {
		LockedSound();
		return 0;
	}

	if (m_bJammed == 2 && pPlayer != NULL && !pPlayer->m_pMagicProp->m_iStr) {
		LockedSound();
		return 0;
	}

	// find if lever is going up or down, and get signal
	int iSignal2;
	if (m_iState==DOWN) iSignal2 = m_iUpSignal;
	else iSignal2 = m_iDownSignal;

	// grab the main frame key list

	// if the lever has had its keynum set, find matches and do them
	ChangeState( !m_iState );
	Signal( m_iKeyTriggerNum, iSignal2, pPlayer );
	UnlockSound();

	return 1;
}

Image Lever::m_DDImage;
int Lever::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 32, 33 );
		m_DDImage.SetHotPoint( 16, 25 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_LEVER_2STATE, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}



StateMachine::StateMachine( CString n ) : Key( n ) {
	m_iState = 0;
	moveable = 0;
	m_iResetting = 0;
	m_iKeyTriggerNum = -1;
	m_iResetKey = -1;
	m_iResetSignal = 0; // reset for levers
	for (int i=0; i<MAX_SIGNAL; i++) m_iNextSignal[i] = 0;
}

IMPLEMENT_SERIAL( StateMachine, Key, VERSIONABLE_SCHEMA|1 );

void StateMachine::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Key));
	Key::Serialize( ar );
	
	if (ar.IsStoring()) {
		ar << m_iState;
		ar << m_iKeyTriggerNum;
		ar << m_iResetKey;
		ar << m_iResetSignal;
		for (int i=0; i<MAX_SIGNAL; i++) ar << m_iNextSignal[i];
	} else {
		ar >> m_iState;
		ar >> m_iKeyTriggerNum;
		ar >> m_iResetKey;
		ar >> m_iResetSignal;
		for (int i=0; i<MAX_SIGNAL; i++) ar >> m_iNextSignal[i];
	}
}


int StateMachine::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	StateMachinceProp *pSM = new StateMachinceProp();
	if (m_iKeyNum < 0) m_iKeyNum = 0;
	pSM->m_iKeyNum = m_iKeyTriggerNum;
	pSM->m_iState = m_iState;
	pSM->m_iResetKey = m_iResetKey;
	pSM->m_iResetSignal = m_iResetSignal;
	pSM->m_iState1 = m_iNextSignal[0];
	pSM->m_iState2 = m_iNextSignal[1];
	pSM->m_iState3 = m_iNextSignal[2];
	pSM->m_iState4 = m_iNextSignal[3];
	pSM->m_iState5 = m_iNextSignal[4];

	propSheet.AddPage( pSM );
	propSheet.SetActivePage( propSheet.GetPageIndex( pSM ) );

	return 1;
}

int StateMachine::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	StateMachinceProp *pSM = (StateMachinceProp *) propSheet.GetPage( 0 );
	m_iKeyTriggerNum = pSM->m_iKeyNum;
	m_iState = pSM->m_iState;
	m_iResetKey = pSM->m_iResetKey;
	m_iResetSignal = pSM->m_iResetSignal;
	m_iNextSignal[0] = pSM->m_iState1;
	m_iNextSignal[1] = pSM->m_iState2;
	m_iNextSignal[2] = pSM->m_iState3;
	m_iNextSignal[3] = pSM->m_iState4;
	m_iNextSignal[4] = pSM->m_iState5;
	//m_iResetKey = m_iKeyNum;

	propSheet.RemovePage( 0 );
	delete pSM;

	return 1;
}

int StateMachine::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	if (m_iResetting) return 0;

	if (iSignal != m_iNextSignal[m_iState]) { // reset
		m_iResetting = 1;
		Signal( m_iResetKey, m_iResetSignal, pPlayer );
		m_iResetting = 0;
		m_iState = 0;
	} else { // advance one
		m_iState++;
		if (m_iNextSignal[m_iState] == -1) { // done, reset as well
			Signal( m_iKeyTriggerNum, 1, pPlayer );
			m_iResetting = 1;
			Signal( m_iResetKey, m_iResetSignal, pPlayer );
			m_iResetting = 0;
			m_iState = 0;
		}
	}

	return 1;
}





void Signal( const int &iKeyNum, const int &iSignal, Player *pPlayer ) {

	// if the lever has had its keynum set, find matches and do them
	if (iKeyNum >= 0) {
		// find KeyStorage
		CObList &KeyList = GetMainFrame()->m_KeyList;
		KeyStorage *pKeyFound = NULL;
		POSITION POS = KeyList.GetHeadPosition();
		while (POS != NULL) {
			KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
			if (pKeyStorage->m_iKeyNum == iKeyNum) {
				pKeyFound = pKeyStorage;
				POS = NULL;
			}
		}
		if (pKeyFound != NULL) { // found key
			CObList &Effected = pKeyFound->Attachments;
			POSITION pos = Effected.GetHeadPosition();
			while (pos != NULL) {
				Object *pEffected = (Object *) Effected.GetNext( pos );
				pEffected->ReceiveSignal( iSignal, pPlayer );
			}
		}
	}
}
