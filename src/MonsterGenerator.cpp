#include "stdafx.h"
#include "Homeland.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include "MonsterGenerator.h"
#include "Group.h"
#include "Player.h"
#include "Players.h"
#include "Globals.h"
#include "Map.h" // just for CELLX, CELLY... aught to move that elsewhere
#include "MainFrm.h"
#include "DDEdit.h"
#include "DMouse.h"
#include "Bag.h"
#include "DSound.h"
#include "Var.h"
#include "Objects.h"
#include "MagicProperties.h"


IMPLEMENT_SERIAL( MonsterGenerator, Object, VERSIONABLE_SCHEMA|6 );

void MonsterGenerator::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_pGroup;
		ar << m_iType;
		ar << m_ptResetTeleport;
		ar << m_iResetKeyNum;
		ar << m_iResetTeleport;
		ar << m_iRelative << m_dLevel;
		ar << m_iWin << m_iLose;
	} else {
		ar >> m_pGroup;
		if (nVersion > 2) {
			ar >> m_iType;
			ar >> m_ptResetTeleport;
			ar >> m_iResetKeyNum;
			ar >> m_iResetTeleport;
			if (nVersion > 3) {
				ar >> m_iRelative;
				if (nVersion < 6) {
					int iLevel;
					ar >> iLevel;
					m_dLevel = iLevel;
				} else ar >> m_dLevel;
				if (nVersion > 4) {
					ar >> m_iWin >> m_iLose;
				}
			}
		}
	}
}

MonsterGenerator::MonsterGenerator(CString n) : Object( n ) {
	m_iNPCInteract = 0;
	m_pGroup = NULL;
	m_iType = NORMAL;
	m_ptResetTeleport = CPoint( 0 , 0 );
	m_iResetKeyNum = -1;
	m_iResetTeleport = 0;
	m_pNewGroup = NULL;
	m_pSound[st_Victory] = new CDSound( "MGenWin.wav" );
	m_pSound[st_Lose] = new CDSound( "MGenLose.wav" );
	m_dLevel = 1;
	m_iRelative = RELAT;
	m_iWin = m_iLose = 0;
}

MonsterGenerator::~MonsterGenerator() {
	if (m_pGroup != NULL) delete m_pGroup, m_pGroup = NULL;
	if (m_pSound[st_Victory]) delete m_pSound[st_Victory], m_pSound[st_Victory] = NULL;
	if (m_pSound[st_Lose]) delete m_pSound[st_Lose], m_pSound[st_Lose] = NULL;
}

#include "MonGenProp.h"

int MonsterGenerator::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CMonGenProp *pMonGen = new CMonGenProp();
	pMonGen->m_pGen = this;
	pMonGen->m_iNormal = m_iType;
	pMonGen->m_iKeyNum = m_iResetKeyNum;
	pMonGen->m_iXTele = m_ptResetTeleport.x;
	pMonGen->m_iYTele = m_ptResetTeleport.y;
	pMonGen->m_bResetTeleport = m_iResetTeleport;
	pMonGen->m_dLevel = m_dLevel;
	pMonGen->m_iRelative = m_iRelative;
	if (m_pGroup == NULL) m_pGroup = new Group();
	m_pGroup->m_bRandomEncounter = TRUE;

	propSheet.AddPage( pMonGen );
	propSheet.SetActivePage( propSheet.GetPageIndex( pMonGen ) );

	return 1;
}

int MonsterGenerator::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CMonGenProp *pMonGen = (CMonGenProp *) propSheet.GetPage( 0 );
	m_iType = pMonGen->m_iNormal;
	if (m_iType == RESETABLE) {
		m_iResetKeyNum = pMonGen->m_iKeyNum;
		m_ptResetTeleport = CPoint( pMonGen->m_iXTele, pMonGen->m_iYTele );
		m_iResetTeleport = pMonGen->m_bResetTeleport;
		m_dLevel = pMonGen->m_dLevel;
		m_iRelative = pMonGen->m_iRelative;
	}

	propSheet.RemovePage( 0 );
	delete pMonGen;

	return 1;
}

int MonsterGenerator::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	if (m_pGroup == NULL) return 0;

	if (m_pNewGroup != NULL && m_iType == RESETABLE) return 0;

	if (m_iType == RESETABLE) GetMainFrame()->m_pMonGen = this;

	// get player level
	double dLevel = pPlayer->GetLevel();
	double dNewLevel;
	if (m_iRelative == RELAT) {
		dNewLevel = dLevel - 3 + ::rand() % 7;
	} else {
		dNewLevel = m_dLevel;
	}
	if (dNewLevel < 1) dNewLevel = 1;
	int iNumNewMonsters = 1;
	switch ( (int) (dLevel - dNewLevel)) {
	case 3: iNumNewMonsters = 4;break;
	case 2: iNumNewMonsters = 3;break;
	case 1: iNumNewMonsters = 2;break;
	default:
		break;
	}

	// generate a monster
	int iWhich = ::rand() % m_pGroup->GetCount();

	POSITION POS = m_pGroup->GetHeadPosition();
	for (int i=0; i<iWhich; i++) m_pGroup->GetNext( POS );

	Player *pSrcPlayer = (Player *) m_pGroup->GetAt( POS );
	m_pNewGroup = new Group();

	int iStartCorner = ::rand() % 4;
	for (i=0; i<iNumNewMonsters; i++) {
		Player *pNewPlayer = (Player *) pSrcPlayer->Duplicate();
		int iWhichCorner = iStartCorner + i; 
		if (iWhichCorner > 3) iWhichCorner -= 4;
		switch( iWhichCorner ) {
		case 0:
			pNewPlayer->pos = CPoint( -CELLX, -CELLY );
			break;
		case 1:
			pNewPlayer->pos = CPoint( +CELLX, -CELLY );
			break;
		case 2:
			pNewPlayer->pos = CPoint( -CELLX, +CELLY );
			break;
		case 3:
			pNewPlayer->pos = CPoint( +CELLX, +CELLY );
			break;
		}
		app_assert( pNewPlayer->IsKindOf( pSrcPlayer->GetRuntimeClass() ) );
		pNewPlayer->m_bRandomEncounter = 1;
		pNewPlayer->SetLevel( (int) dNewLevel );
		pNewPlayer->m_iHPRem = pNewPlayer->m_iHPTot; // recharge
		pNewPlayer->m_iAlertedAction = Player::ATTACK;
		m_pNewGroup->AddMember( pNewPlayer );
	}

	//*pPlayer = *pFirstPlayer;
	//if (m_bInsertIntoMap) pPlayer->AddToPlayerArray();

	CPoint ptAdd( pPlayer->pos );
	if (m_pHolder != NULL) ptAdd = m_pHolder->pos;

	m_pNewGroup->AddToMap( ptAdd, 1);

	// lock door
	CMainFrame *pMainFrame = GetMainFrame();
	int iSignal2 = 3; // lock door
	if (m_iResetKeyNum >= 0) {
		// find KeyStorage
		CObList &KeyList = pMainFrame->m_KeyList;
		KeyStorage *pKeyFound = NULL;
		POSITION POS = KeyList.GetHeadPosition();
		while (POS != NULL) {
			KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
			if (pKeyStorage->m_iKeyNum == m_iResetKeyNum) {
				pKeyFound = pKeyStorage;
				POS = NULL;
			}
		}
		if (pKeyFound != NULL) { // found key
			CObList &Effected = pKeyFound->Attachments;
			POSITION pos = Effected.GetHeadPosition();
			while (pos != NULL) {
				Object *pEffected = (Object *) Effected.GetNext( pos );
				pEffected->ReceiveSignal( iSignal2, NULL );
			}

			// should move this sound to be local
			//if (m_pHolder != NULL) 
			//	pMainFrame->m_pSound[7]->Play( m_pHolder->pos ); 
		}
	}

	if (m_iType != RESETABLE) m_pNewGroup = NULL;

	return -3; // break out of group Dos
}

int MonsterGenerator::PlayerDie( Group *pGrp ) {
	Reset( pGrp );

	return 0;
}

void MonsterGenerator::Update( Group *pGrp ) {
	int iGroupLiving = m_pNewGroup->GetCount();
	POSITION POS = m_pNewGroup->GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = m_pNewGroup->GetNext( POS );
		if (pMem->Type() == PLAYER) {
			Player *pPlayer = (Player *) pMem;
			if (!pPlayer->living) iGroupLiving--;
		}
	}

	if (!iGroupLiving) Reset( pGrp );
}

void MonsterGenerator::Reset( Group *pGrp ) {
	int iVictory = 1;
	POSITION POS = pGrp->GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = pGrp->GetNext( POS );
		if (pMem->Type() == PLAYER) {
			Player *pPlayer = (Player *) pMem;
			if (!pPlayer->living) {
				pPlayer->living = 1;
				pPlayer->m_iHPRem = 1;
				// convert bag type
				if (pPlayer->PType() == HUMAN)
					pPlayer->m_pBag->m_iBagType = CBag::BACKPACK;
				else if (pPlayer->PType() == DOG)
					pPlayer->m_pBag->m_iBagType = CBag::DOGPACK;
				iVictory = 0;
			}
			if (pPlayer->m_pMagicProp->m_iPoison) pPlayer->m_pMagicProp->m_iPoison = 0;
			if (pPlayer->m_iPoison) pPlayer->m_iPoison = 0;
		}
	}

	if (iVictory) {
		m_iWin++;
		m_pSound[st_Victory]->Play();
	} else {
		m_iLose++;
		m_pSound[st_Lose]->Play();
	}

	// get rid of generated group
	delete m_pNewGroup, m_pNewGroup = NULL;

	if (m_iRelative == ABSOL) {
		// yah!  you won
		SetVar( "BuolkaTest", m_iWin, EQUALS, NULL);
	}
	CMainFrame *pMainFrame = GetMainFrame();
	if (m_iType == RESETABLE) pMainFrame->m_pMonGen = NULL;
	else return;

	// teleport back out
	if (m_iResetTeleport) {
		CPoint ptCell = GetMapMaster()->SetCell( m_pHolder->pos );
		CPoint ptNew = ptCell + m_ptResetTeleport;
		GetMainFrame()->Teleport( ptNew );
	}

}

int MonsterGenerator::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
						   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque) {
	if (IsBuildMode()) 
		return Object::DrawObject( pDDSurface, pt, rScreen, ptTrue, iOpaque );

	else return 0;
}



IMPLEMENT_SERIAL( Token, Object, 1 );

void Token::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	m_bBulkable = TRUE;
}

Token::Token(CString szName) : Object( szName ) {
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

// MONEY ... replace gold

Image Token::m_DDImage;
Image Token::m_DDInventoryImage;

int Token::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 10, 10 );
		m_DDImage.SetHotPoint( 5, 5 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TOKEN, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage++;
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_TOKEN, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

Image *Token::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage;
}

int Token::Use( Player *pPlayer, int iVal ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	pMainFrame->Target( pMainFrame->paused = 1 ); // can be used at a distance... why not
	pMainFrame->m_pUseOnTarget = this;
	pMainFrame->m_pTargetUser = pPlayer;
	CString szInfo;
	szInfo.Format( "Use Token on..." );
	pMainFrame->m_pInfoWnd->SetText( szInfo );
	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL) {
		image->whichx = m_iWhichImageX;
		image->whichy = m_iWhichImageY;
		pMouse->SetTempCursor( &m_DDInventoryImage );
	}
	return 2;
}

int Token::CanUseOn( Object *pObject ) { 
	if (pObject->Type() == TOKEN_TAKER ) {
		return 1;
	}
	return 0; 
}

int Token::UseOn( Player *pUsing, Object *pUsedOn) {
	app_assert( pUsing != NULL && pUsedOn != NULL );

	if (pUsedOn->Type() != TOKEN_TAKER) return 0;
	TokenTaker *pTaker = (TokenTaker *) pUsedOn;
	pUsedOn->ReceiveSignal( 4 );
	int iNumLeft = m_iBulkNum;
	pUsing->RemoveItem( this, 1 );

	// unpause it
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->paused = 0;

	if (iNumLeft > 1) return 0;
	//	((CWnd *) pMainFrame->m_pInventory)->RedrawWindow(); // this'll redraw it

	return 1;
}



IMPLEMENT_SERIAL( TokenTaker, Lever, 1 );

void TokenTaker::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Lever));
	Lever::Serialize( ar );

	m_bBulkable = FALSE;
	m_iBulkNum = 1; // must reset b/c of a mistake
}

TokenTaker::TokenTaker(CString szName) : Lever( szName ) {
	Images = 1;
	moveable = 0;
	m_iValue = 0;
	m_iWeight = 100;
	//obstacle = &m_DDObstacle;
	CreateBitmap();
 	image = &m_DDImage;
}

// MONEY ... replace gold

Image TokenTaker::m_DDImage;

int TokenTaker::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 48 );
		m_DDImage.SetHotPoint( 7, 44 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TOKEN_TAKER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

int TokenTaker::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	if (iSignal == 4) { 
		return Lever::ReceiveSignal( Lever::FLIP );
	}

	return 0;
}

int DragonScale::UseOn( Player *pUsing, Object *pUsedOn) {
	app_assert( pUsing != NULL && pUsedOn != NULL );

	if (pUsedOn->Type() != MAGIC_ACTIVATOR) return 0;

	MagicActivator *pMA = (MagicActivator *) pUsedOn;
	pUsedOn->ReceiveSignal( 4 );
	int iNumLeft = m_iBulkNum;
	pUsing->RemoveItem( this, 1 );

	// unpause it
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->paused = 0;

	if (iNumLeft > 1) return 0;
	//	((CWnd *) pMainFrame->m_pInventory)->RedrawWindow(); // this'll redraw it

	return 1;
}

int DragonScale::Use( Player *pPlayer, int iVal ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	pMainFrame->Target( pMainFrame->paused = 1 ); // can be used at a distance... why not
	pMainFrame->m_pUseOnTarget = this;
	pMainFrame->m_pTargetUser = pPlayer;
	CString szInfo;
	szInfo.Format( "Use Dragon Scale on..." );
	pMainFrame->m_pInfoWnd->SetText( szInfo );
	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL) {
		image->whichx = m_iWhichImageX;
		image->whichy = m_iWhichImageY;
		pMouse->SetTempCursor( &m_DDInventoryImage );
	}
	return 2;
}

