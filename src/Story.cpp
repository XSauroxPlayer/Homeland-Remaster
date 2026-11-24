#include "stdafx.h"
#include "Homeland.h"
#include "MainFrm.h"
#include "Object.h"
#include "Globals.h"
#include "Story.h"
#include "GameEvent.h"
#include "Map.h"
#include "Player.h"
#include "Sign.h"
#include "TalkWnd.h"
#include "Spells.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


void BraccusFreed() {
	// deactivate old braccus
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CActivateEvent *pEvent = new CActivateEvent( "Deactivate Braccus", 0, -1, 2371, 0 );
	pEvent->m_iOn = 1;
	int iRet = pEvent->Do();
	if (iRet == -1) {
		delete pEvent; 
	} else 
		pMainFrame->m_EventList.AddHead( pEvent );

	// activate new braccus
	pEvent = new CActivateEvent( "Activate Braccus", 0, -1, 3010, 1 );
	pEvent->m_iOn = 1;
	iRet = pEvent->Do();
	if (iRet == -1) {
		delete pEvent; 
	} else 
		pMainFrame->m_EventList.AddHead( pEvent );

}

void BraccusActivated( Player *pPlayer ) {
	// special section for Braccus
	/*
	CMainFrame *pMainFrame = GetMainFrame();
	MapMaster *pMapMaster = GetMapMaster();
	app_assert( pMainFrame->traveller != NULL );
	CPoint ptCell = pMapMaster->SetCell( pMainFrame->traveller->pos );
	CPoint ptPos = pMapMaster->CelltoMap( ptCell );

	int iSuccess = pMapMaster->UpdateCell( pPlayer->pos, CPoint3D( ptPos.x, ptPos.y, 0), pPlayer->m_pHolder );
	if (!iSuccess) {
		DDMessageBox("Problems teleporting Braccus.");
	}
	*/

	// arrrggghhh!!!! Skip the teleport for now.

	pPlayer->m_iAlertedAction = Player::TALK;

}
	
void LightningHitShip( const int &iHit ) {

	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame == NULL) return;

	Book *pBook = new Book(); 
	pBook->MessageNodeName = CString("LIGHTNING");
	pBook->m_szMessageFileName = CString("Winds.smb");
	pBook->special_name = CString("Sea of Storms" );

	if (iHit==3) {
		pBook->MessageNodeName = CString("LIGHTNING_HARMLESS");
		if (pMainFrame->m_iStruckByLightning) {
			delete pBook;
			return;	
		}
		pMainFrame->m_iStruckByLightning = 1;
	}

	CTalkWnd *pTalk = new CTalkWnd( pMainFrame->traveller, pBook, pMainFrame );
	pTalk->m_iDestroyBook = 1; // to avoid a memory leak

}

int Familiar::Cast( Player *pCaster, Object *pObj ) {
	if (pObj == NULL) pObj = pCaster;
	Experience( pCaster, NULL, ANYONE );
	CMainFrame *pMainFrame = GetMainFrame();
	MapMaster *pMapMaster = GetMapMaster();

	if (pObj->Type() != PLAYER) return 2;
	Player *pTarget = (Player *) pObj;

	if (pTarget == pCaster) return 2;

	CString szNodeName("FAMILIAR_ENEMY");

	if (pTarget->m_iPlayerNum == 235) { // Dog!!!
		szNodeName = CString("FAMILIAR_DOG");
	} else if (pTarget->m_iPlayerNum == 205) { // Keegan!!!
		szNodeName = CString("FAMILIAR_KEEGAN");
	} else if (pTarget->Parent == pCaster->Parent) { // own party
		szNodeName = CString("FAMILIAR_GROUP");
	} 

	Book *pBook = new Book(); 
	pBook->MessageNodeName = szNodeName;
	pBook->m_szMessageFileName = CString("Buolkaloch.smb");
	pBook->special_name = CString("Familiar" );

	CTalkWnd *pTalk = new CTalkWnd( pMainFrame->traveller, pBook, pMainFrame );
	pTalk->m_iDestroyBook = 1;

	// don't add to list
	return 2; //Spell::Cast( pCaster, pObj );
}

void SetFamiliar( int iPlayerNum1, int iPlayerNum2 ) {

	// now find the players
	Player *pPlayer1 = (Player *) FindPlayer( iPlayerNum1 );
	if (pPlayer1 == NULL) {
		DDMessageBox("Player 1 Not Loaded in Set Familiar.");
		return;
	}
	// now find the players
	Player *pPlayer2 = (Player *) FindPlayer( iPlayerNum2 );
	if (pPlayer2 == NULL) {
		DDMessageBox("Player 2 Not Loaded in Set Familiar.");
		return;
	}

	app_assert( iPlayerNum1 != iPlayerNum2 );

	pPlayer1->m_Familiars.AddHead( iPlayerNum2 );
	pPlayer2->m_Familiars.AddHead( iPlayerNum1 );

	// make a big list of familiars
	CList<int, int> Fams;
	POSITION POS = pPlayer1->m_Familiars.GetHeadPosition();
	while (POS != NULL) {
		int iFam = pPlayer1->m_Familiars.GetNext( POS );
		if (Fams.Find( iFam ) == NULL) Fams.AddHead( iFam );
	}
	POS = pPlayer2->m_Familiars.GetHeadPosition();
	while (POS != NULL) {
		int iFam = pPlayer2->m_Familiars.GetNext( POS );
		if (Fams.Find( iFam ) == NULL) Fams.AddHead( iFam );
	}

	// now go thru list 'Fams' and add all others in 'Fams' to their personal list
	POS = Fams.GetHeadPosition();
	while (POS != NULL) {
		int iFam = Fams.GetNext( POS );
		Player *pPlayer = FindPlayer( iFam );
		if (pPlayer == NULL) continue;
		POSITION POS2 = Fams.GetHeadPosition(); 
		while (POS2 != NULL) {
			int iFam2 = Fams.GetNext( POS2 );
			if (iFam2 == iFam) continue;
			if (pPlayer->m_Familiars.Find( iFam2 ) == NULL ) pPlayer->m_Familiars.AddHead( iFam2 );
		}
	}

}
