// Globals.cpp grab some control stuff from MainFrame, so everything doesn't have to
// have include "MainFrm.h"
//

#include "stdafx.h"
#include "afxwin.h"
#include "Homeland.h"

#include "MainFrm.h"
#include "Object.h"
#include "Member.h"
#include "Player.h"
#include "DMouse.h"
#include "DDEdit.h"
#include "Globals.h"
#include "Group.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


int m_iScreenSysMem;

// get the primary direct draw surface from mainframe
LPDDSURFACEVERSION GetPrimaryDDSurface(int iPrim) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (iPrim==1) return pMainFrame->m_pDDSPrimary;
	else if (iPrim==-1) return pMainFrame->m_pDDSOffScreen;
	if (pMainFrame->screen_mode == EXCLUSIVE && !pMainFrame->m_bErase && !pMainFrame->m_bDialog /*&& !pMainFrame->m_bOpenContainer*/ ) {
		GetMouse()->m_iFlipping = 1;
		if (pMainFrame->m_bTalking) GetMouse()->m_iDirectionalCursors = 0;
		else GetMouse()->m_iDirectionalCursors = 1;
		return pMainFrame->m_pDDSOffScreen;
	}
	else {
		GetMouse()->m_iFlipping = 0;
		GetMouse()->m_iDirectionalCursors = 0;
		return pMainFrame->m_pDDSPrimary;
	}
}

int GetFlipSurf() { 
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	return pMainFrame->m_iFlip;
}

int IsFlipping() {
	return GetMouse()->m_iFlipping;
}

// get the direct draw from mainframe
LPDIRECTDRAW2 GetDD() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	return pMainFrame->GetDD();
}

// get MapMaster from MainFrm
class MapMaster;
MapMaster *GetMapMaster() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return NULL;
	return pMainFrame->map_master;
}

// get MainFrm
CMainFrame *GetMainFrame() { 
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	return pMainFrame;
}

int IsBuildMode() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	return pMainFrame->build_mode;
}

// set MainFrame Player
void SetPlayer() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->SetPlayer();
}

// get MainFrame player array
CObArray &GetPlayerArray() { 
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	return pMainFrame->PlayerArray; 
}

// this is used in the global FindPlayer below
Player *FindPlayer( Group *pGroup, const int &iNum ) {
	CObList &List = pGroup->member;
	POSITION POS = List.GetHeadPosition();
	while (POS != NULL) {
		Member *pMember = (Member *) List.GetNext( POS );
		if (pMember->Type() == GROUP) {
			Group *pGrp = (Group *) pMember;
			Player *pPlayer = FindPlayer( pGrp, iNum );
			if (pPlayer != NULL) return pPlayer;
		} else {
			Player *pPlayer = (Player *) pMember;
			if (pPlayer->m_iPlayerNum == iNum) return pPlayer;
		}
	}
	return NULL;
}

// FindPlayer
Player *FindPlayer( const int &iPlayerNum ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return NULL; // already destroyed

	Player *pPlayer = NULL;
	if (iPlayerNum < 0) {
		pPlayer = FindPlayer( pMainFrame->RandomEncounters, iPlayerNum );
	}
	else if ( (int) iPlayerNum < pMainFrame->PlayerArray.GetSize()) {
		pPlayer = (Player *) pMainFrame->PlayerArray.GetAt( iPlayerNum );
	}

	return pPlayer;
}

CDMouse *GetMouse() {
	return ((CHomelandApp *) AfxGetApp())->m_pMouse;
}

int DMouseMove( const UINT &nFlags ) {
	return 1;
	if (GetMouse() != NULL) {
		if (( !(nFlags & MK_CONTROL) && GetMouse()->m_bActive)) return 0; // to recognize dinpute device
		else return 1;
	}
	return 0;
}

CDDEdit *GetInfoWnd() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	return pMainFrame->m_pInfoWnd;
}

int DisplayInfoText( const CString &sz ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pInfoWnd->SetText( sz );
	return 1;
}

UINT GetTime() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	return pMainFrame->m_time;
}

static int iHasLoaded;
int HasLoaded() {
	return iHasLoaded;
}

int SetLoaded( const int &iVal) {
	int iOldVal = iHasLoaded;
	iHasLoaded = iVal;
	return iOldVal;
}

