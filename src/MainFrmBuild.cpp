// Build.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "MainFrm.h"
#include "StateButton.h"
#include "BuildWorld.h"
#include "Player.h"
#include "Map.h"
#include "MapCell.h"
#include "Land.h"
#include "Line.h"
#include "Group.h"
#include "Walls.h"
#include "DMouse.h"
#include "Globals.h"
#include "Screen.h"
#include "SoftDraw.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


void CMainFrame::ResetMode() {
	build_mode = 0;
	play_mode = 0;
	talk_mode = 0;
	trade_mode = 0;
	//attack_mode = 0;

}

// The width the editor's Controls window takes beside the map.
static const int EDITOR_PANEL_W = 200;

void CMainFrame::OnBuild() 
{
	// remaster: the developers' world editor again, in a game, with Editor=1 in Homeland.ini; F12
	// opens and closes it. The map is shown 1:1 (SoftDrawSetEditor) on a logical screen that
	// leaves room for the Controls window at its right, so the editor's Windows dialogs and the
	// map share the cursor as they did in the developers' 640x480 window.
	if (!m_bEditor || m_iGameStage != GAMEPLAY) return;
	if (m_bEditorOpen) {
		if (m_pDialog != NULL) {
			m_pDialog->DestroyWindow();
			delete m_pDialog;
			m_pDialog = NULL;
		}
		m_bEditorOpen = FALSE;
		SoftDrawSetEditor( false );
		SetScreenSize( m_szBeforeEditor.cx, m_szBeforeEditor.cy );
		SetScreenMode( GetScreenMode() );  // HD characters back, if the scale has them
		OnPlayerShowstats();
		Invalidate( FALSE );
		return;
	}
	MONITORINFO mi = { sizeof(mi) };
	::GetMonitorInfo( ::MonitorFromWindow( m_hWnd, MONITOR_DEFAULTTOPRIMARY ), &mi );
	const int w = min( (int) (mi.rcMonitor.right - mi.rcMonitor.left) - EDITOR_PANEL_W, SCREEN_MAX_W ) & ~1;
	const int h = min( (int) (mi.rcMonitor.bottom - mi.rcMonitor.top), SCREEN_MAX_H ) & ~1;
	m_szBeforeEditor = CSize( g_iScreenW, g_iScreenH );
	SoftDrawSetHD( false );
	SoftDrawSetEditor( true );
	if (!SetScreenSize( max( w, SCREEN_MIN_W ), max( h, SCREEN_MIN_H ) )) {
		SoftDrawSetEditor( false );
		SetScreenMode( GetScreenMode() );
		return;
	}
	m_bEditorOpen = TRUE;
	ResetMode();

	// get this order right... if you HidePlayerControls before setting build_mode,
	// the EraseBkgd will try to redraw the hidden controls.
	build_mode = 1; 
	if (m_pDialog != NULL) delete m_pDialog;
	HidePlayerControls();
	CBuildWorld *pBuild = new CBuildWorld();
	m_pDialog = pBuild;
	pBuild->m_pPlayer = traveller;
	pBuild->Create( CBuildWorld::IDD, this );
	// a window of its own (IDD_BUILD is a popup now), beside the map
	CPoint pt( g_iScreenW, 0 );
	ClientToScreen( &pt );
	m_pDialog->SetWindowPos( NULL, pt.x, pt.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW );

	SetFocus();
	m_pDialog->RedrawWindow();
}

void CMainFrame::OnTalk()
{
	ResetMode();
	talk_mode = 1;
	SetFocus();
}

void CMainFrame::OnTrade()
{

	ResetMode();
	trade_mode = 1;
	SetFocus();
}

void CMainFrame::Fight( int iFight ) {
	if (traveller == NULL) return;
	if (attack_mode != iFight) {
		attack_mode = iFight;
		if (build_mode) OnPlayerShowstats();
		if (!attack_mode) {
			Group *pGrp1 = traveller->Parent;
			pGrp1->SetHostile( 0, NULL );
		} else {
			Group *pGrp1 = traveller->Parent;
			pGrp1->SetHostile( 1, NULL );
		}
	}

	if (traveller != NULL) {
		traveller->FightingInfo();
		// check for random encounters
		int i = map_master->cell.x - map_master->tx;
		int j = map_master->cell.y - map_master->ty;
		if (i < 0) i += map_master->worldcellx;
		if (i >= map_master->worldcellx) i -= map_master->worldcellx;
		if (j < 0) j += map_master->worldcelly;
		if (j >= map_master->worldcelly) j -= map_master->worldcelly;
		Land *pLand = map_master->cellarray[i][j].land;
		m_iSongCheckTime = 0;
		if (!attack_mode) InitMIDI( pLand->m_iSongExploring );
		else InitMIDI( pLand->m_iSongCombat );
	}
}


void CMainFrame::OnPlayerShowstats()
{
	ResetMode();
	/*
	if (m_pDialog != NULL) {
		delete m_pDialog;
		m_pDialog = NULL;

		CRect rcUpdate( 420, 0, 640, 480 );
		InvalidateRect( rcUpdate );
	}
	*/
	/*
	m_pDialog = new CPlayerInfo2();
	m_pDialog->m_pPlayer = traveller;
	m_pDialog->Create( CPlayerInfo2::IDD, this );
	m_pDialog->SetWindowPos( &wndBottom, 420, 0, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW );
	*/

	SetFocus();
	play_mode = 1;
	if (!m_bErase) {
		LinkPlayerControls(); // gotta relink after possibly adding players
		ShowPlayerControls();
		SetPlayer();
	}
}

void CMainFrame::OnPaused() 
{
	if (m_iTargetOverride) m_iTargetOverride = 0;
	if (m_iTargetMode) return;
	paused = !paused;	
	SetFocus();
}

void CMainFrame::Target( int iTarget ) {
	m_iTargetMode = iTarget;
	// 1.03z: leaving target mode also drops a pending "use on" and its cursor
	if (!iTarget) {
		m_pUseOnTarget = NULL;
		m_pTargetUser = NULL;
		CDMouse *pMouse = GetMouse();
		if (pMouse != NULL) pMouse->UnsetTempCursor();
	}
	//paused = (m_iTargetMode > 0);
	/*
	if ( m_iTargetMode ) {
		SetCapture(); // Capture the mouse until button up
		SetCursor( AfxGetApp()->LoadCursor( IDC_TARGET_OFF ) );
	} else {
		//ReleaseCapture();
		SetFocus();
		SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
	}
	*/
}

void CMainFrame::OnTarget() 
{
	Target( !m_iTargetMode );
}


int Player::IsInReach( MapMaster *map_master, Object *pObj, const CPoint &pos2, const int &iSqrDistCheck, int iIgnoreCounters ) {
	int iSqrDist = map_master->sqrdist( pos, pos2 ) ;
	if (iSqrDist > iSqrDistCheck) return 0;
	
	MapMaster *pMapMaster = map_master;
	CPoint ptTarget = pos2;
	if (ptTarget.x - pos.x >= pMapMaster->halfworldx) ptTarget.x -= pMapMaster->worldx;
	if (ptTarget.y - pos.y >= pMapMaster->halfworldy) ptTarget.y -= pMapMaster->worldy;
	if (ptTarget.x - pos.x < -pMapMaster->halfworldx) ptTarget.x += pMapMaster->worldx;
	if (ptTarget.y - pos.y < -pMapMaster->halfworldy) ptTarget.y += pMapMaster->worldy;

	Line line( pos, ptTarget );
	int empty_space = 1;
	int iDone = 0;
	while (!line.Done() && !iDone) {
		CPoint point = line.Iterate();
		CPoint3D p3D( point.x, point.y, 0 );
		CObList Ignore;  //Ignore.AddHead( pObj );
		ObjectHolder *pOH = map_master->GetCollisionPartner( this, p3D, Ignore );
		if ( pOH != NULL ) {
			if (pOH != pObj->m_pHolder)	empty_space = 0;
			else empty_space = 1;
			iDone = 1;
			/*
			if (iIgnoreCounters) {
				Object *pObj = (*pOH)();
				if (pObj->Type() == WALL) {
					Wall *pWall = (Wall *) pObj;
					if (pWall->m_iMaterial == 6) empty_space = 1;
				}
			} 
			*/
		}
	}
	return empty_space;
}

void CMainFrame::SetBaseVectors() {
	if (m_bBaseVectorsSet) return;

	// aligned as going to the left
	m_BaseVectors[0] = m_OtherBaseVectors[0] = CPoint( 0, 0 );
	m_BaseVectors[1] = m_OtherBaseVectors[1] = CPoint( 25, 25 );
	m_BaseVectors[2] = m_OtherBaseVectors[2] = CPoint( 25, -25);
	m_BaseVectors[3] = m_OtherBaseVectors[3] = CPoint( 40, 0 );
	m_BaseVectors[4] = m_OtherBaseVectors[4] = CPoint( 55, 40 );
	m_BaseVectors[5] = m_OtherBaseVectors[5] = CPoint( 55, -40 );
	m_bBaseVectorsSet = TRUE;
}

void TurnRight( CPoint &moveto ) {
	CPoint temp = moveto;
	moveto = CPoint( -temp.y, temp.x );
}

void CMainFrame::SetOffsetVectors() {
	//if (traveller == NULL) return;

	// find out which position traveller is in
	int iWhich, i, j;
	for (i=0; i<6; i++) if (traveller == m_pWhichPlayer[i]) iWhich = i;

	// initialize vectors
	CPoint Offset;
	if (traveller == NULL) Offset = CPoint( 0, 0 ); 
	else Offset = m_BaseVectors[iWhich];

	// subtract off this offset;
	for (i=0; i<6; i++) 
		m_BaseVectors[i] -= Offset;

	// set of offsets
	for (i=0; i<6; i++) {
		for (j=0; j<4; j++) {
			m_OffsetVectors[j][i] = m_BaseVectors[i];
			TurnRight( m_BaseVectors[i] );
			m_OtherOffsetVectors[j][i] = m_BaseVectors[i];
			TurnRight( m_OtherBaseVectors[i] );
		}
	}

}

static int iFlagMainPlayer;
BOOL CMainFrame::IsOffset( Player *pPlayer, int &iWhichRet, int &iDir ) {
	iFlagMainPlayer = 0;
	int iWhich = -1;
	for (int i=0; i<6; i++) if (pPlayer == m_pWhichPlayer[i]) iWhich = i;

	if (iWhich > -1) { // its one of the main party
		if (traveller == NULL) return FALSE;
		// it is in a pattern
		iWhichRet = iWhich;
		iDir = traveller->direction / 2;
		iFlagMainPlayer = 1;
		return TRUE;
	}

	if (pPlayer->Parent != NULL && pPlayer->Parent->m_pLeader != NULL) {
		if (pPlayer == pPlayer->Parent->m_pLeader) {
			iWhichRet = 0;
			iDir = pPlayer->direction / 2;
			return TRUE;
		}

		POSITION POS = pPlayer->Parent->GetHeadPosition();
		iWhich = 1;
		while (POS != NULL) {
			Member *pMem = (Member *) pPlayer->Parent->GetNext( POS );
			if (pMem->Type() != PLAYER) continue;
			if (pMem == pPlayer->Parent->m_pLeader) {
				iWhich--;
			} else if (pMem == pPlayer) break;
			iWhich++;
		}
		if (iWhich > 5) return FALSE; // too many players in party

		iWhichRet = iWhich;
		iDir = pPlayer->Parent->m_pLeader->direction / 2;
		return TRUE;
	}
	
	return FALSE;
}


CPoint CMainFrame::GetOffsetVector( const int &iWhich, const int &iDir ) { 
	if (iFlagMainPlayer) return m_OffsetVectors[iDir][iWhich]; 
	else return m_OtherOffsetVectors[iDir][iWhich];
}

Player *CMainFrame::GetPlayer( const int &iPlayerNum ) {
	if (iPlayerNum >=0 && iPlayerNum<6) return m_pWhichPlayer[iPlayerNum];
	else return NULL;
}

int CMainFrame::GetPlayerNum( Player *pPlayer ) {
	for (int i=0; i<6; i++) if (pPlayer == m_pWhichPlayer[i]) return i;
	return -1;
}
