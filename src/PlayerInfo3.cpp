// PlayerInfo2.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "Object.h"
#include "MainFrm.h"
#include "CombatPref.h"
#include "Group.h"
#include "Player.h"
#include "Magic.h"
#include "StateButton.h"
#include "GroupOrdering.h"
#include "TradeWnd.h"
#include "Colors.h"
#include "ControlPanel.h"
#include "Inventory.h"
#include "Bag.h"
#include "StatusWnd.h"
#include "EquipWnd.h"
#include "Globals.h"
#include "CombatButtons.h"
#include "GroupControls.h"
#include "MagicProperties.h"
#include "GroupControls.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPlayerInfo2 dialog

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers for Players

// The info panel between the portraits, which takes the extra width.
void CMainFrame::CreateInfoWnd()
{
	const int dx = ScreenDX(), dy = ScreenDY();
	CRect rcInfo( 312, 370+dy, 433+dx, 468+dy );
	m_pInfoWnd = new CDDEdit();
	m_pInfoWnd->Create(this, rcInfo, 0 );
	m_pInfoWnd->SetBackground( m_pBackgroundImage, rcInfo );
}

BOOL CMainFrame::CreatePlayerControls() 
{
    if (m_iPlayerControlsCreated) {
		// controls are already created, so lets just redraw them
		ShowPlayerControls();
		return TRUE; 
	}

	m_iPlayerControlsCreated = 1;

	// set offset vectors for player positioning
	SetBaseVectors();
	SetOffsetVectors();

	m_pPlayerIcons = new Image();
	//m_pPlayerIcons->SetColorKey( -2 );
	m_pPlayerIcons->SetCells( 1, 1 );
	m_pPlayerIcons->SetSurfaceCnt( 1 );
	m_pPlayerIcons->SetSize( 88, 11 );
	m_pPlayerIcons->SetHotPoint( 0, 0 );
	m_pPlayerIcons->m_iNumInUse = 1;
	m_pPlayerIcons->SetImageID( IDB_ICON_STATUS, 0, 1, 0 ); 
	m_pPlayerIcons->DirectDrawInit();
	// the bottom bar keeps to the bottom edge: its left half keeps to the left
	// edge, its right half to the right one
	int dx = ScreenDX(), dy = ScreenDY();
	m_ptIcons[0] = CPoint(11, 462+dy);
	m_ptIcons[1] = CPoint(112, 462+dy);
	m_ptIcons[2] = CPoint(448+dx, 462+dy);
	m_ptIcons[3] = CPoint(549+dx, 462+dy);

	for (int i=0; i<6; i++) {
		m_pPlayers[i] = new Image();
	}
	// CG: The following block was added by the ToolTips component.
	{
		// TODO: Use one of the following forms to add controls:
		// m_tooltip.AddTool(GetDlgItem(IDC_<name>), <string-table-id>);
		// m_tooltip.AddTool(GetDlgItem(IDC_<name>), "<text>");
	}



	//m_pPlayers[0]->SetColorKey( 9 );
	m_pPlayers[0]->m_iNoColorKey = 1;
	m_pPlayers[0]->SetCells( 1, 1 );
	m_pPlayers[0]->SetSurfaceCnt( 2 );
	m_pPlayers[0]->SetSize( 66, 95 );
	m_pPlayers[0]->SetHotPoint( 0, 0 );
	m_pPlayers[0]->m_iNumInUse = 1;
	m_pPlayers[0]->SetImageID( IDB_FACE2, 0, 1, 0 ); 
	m_pPlayers[0]->SetImageID( IDB_FACE2, 0, 1, 1 ); 
	m_pPlayers[0]->DirectDrawInit();
	m_rcPlayers[0] = CRect(9, 376+dy, 9+66, 376+dy+95);

	/*
	m_pPlayers[0]->Set( 28, 17, 0, 0, IDB_FACE2, 2, 1 );
	m_pPlayers[0]->DirectDrawInit();
	m_pPlayers[0]->Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect(8, 374, 8+66, 374+95), this, IDC_PLAYER1 ) ;
	m_pPlayers[0]->LoadBitmaps( IDB_FACE2, IDB_FACE2 );
	*/
	//m_pPlayers[0]->SizeToContent();

	// add combat controls
	m_CombatButtons[0] = new CCombatButtons( CPoint( 8, 374+dy) );

	/*
	m_Name1.Create( ES_AUTOHSCROLL | WS_BORDER | WS_VISIBLE | WS_CHILD, 
		CRect( 10, 97, 10+90, 97+20 ), this, IDC_NAME1 );
	m_Name1.SetFont( &m_Font, FALSE );
	*/

	CRect rcHP1( 81, 381+dy, 81+6, 381+dy+28 );
	m_HP1.Create(this,  // parent object
		rcHP1, 
		GetColor( CRED ),	 // foreground (bar)color
		GetColor( CBACKGROUNDBLACK ), // background color
		1 ); //vertical
	m_HP1.ClearMeter();
	m_HP1.SetBackground( m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcHP1);

	CRect rcMana1( 81, 423+dy, 81+6, 423+dy+28 );
	m_Mana1.Create(this, rcMana1, GetColor( CBLUE ), GetColor( CBACKGROUNDBLACK ), 1);
	m_Mana1.ClearMeter();
	m_Mana1.SetBackground( m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcMana1);


	//m_pPlayers[1]->SetColorKey( 9 );
	m_pPlayers[1]->m_iNoColorKey = 1;
	m_pPlayers[1]->SetCells( 1, 1 );
	m_pPlayers[1]->SetSurfaceCnt( 2 );
	m_pPlayers[1]->SetSize( 66, 95 );
	m_pPlayers[1]->SetHotPoint( 0, 0 );
	m_pPlayers[1]->m_iNumInUse = 1;
	m_pPlayers[1]->SetImageID( IDB_FACE2, 0, 1, 0 ); 
	m_pPlayers[1]->SetImageID( IDB_FACE2, 0, 1, 1 ); 
	m_pPlayers[1]->DirectDrawInit();
	m_rcPlayers[1] = CRect(110, 376+dy, 110+66, 376+dy+95);

	// add combat controls
	m_CombatButtons[1] = new CCombatButtons( CPoint( 109, 374+dy ) );

	CRect rcHP2( 182, 381+dy, 182+6, 381+dy+28 );
	m_HP2.Create(this,  // parent object
		rcHP2,
		GetColor( CRED ),	 // foreground (bar)color
		GetColor( CBACKGROUNDBLACK ), // background color
		1 ); //vertical
	m_HP2.ClearMeter();
	m_HP2.SetBackground( m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcHP2);

	CRect rcMana2( 182, 423+dy, 182+6, 423+dy+28 );
	m_Mana2.Create(this, rcMana2, GetColor( CBLUE ), GetColor( CBACKGROUNDBLACK ), 1);
	m_Mana2.ClearMeter();
	m_Mana2.SetBackground( m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcMana2);

	//m_pPlayers[2]->SetColorKey( 9 );
	m_pPlayers[2]->m_iNoColorKey = 1;
	m_pPlayers[2]->SetCells( 1, 1 );
	m_pPlayers[2]->SetSurfaceCnt( 2 );
	m_pPlayers[2]->SetSize( 66, 95 );
	m_pPlayers[2]->SetHotPoint( 0, 0 );
	m_pPlayers[2]->m_iNumInUse = 1;
	m_pPlayers[2]->SetImageID( IDB_FACE2, 0, 1, 0 ); 
	m_pPlayers[2]->SetImageID( IDB_FACE2, 0, 1, 1 ); 
	m_pPlayers[2]->DirectDrawInit();
	m_rcPlayers[2] = CRect(446+dx, 376+dy, 446+dx+66, 376+dy+95);

	// add combat controls
	m_CombatButtons[2] = new CCombatButtons( CPoint( 445+dx, 374+dy ) );

	CRect rcHP3( 517+dx, 381+dy, 517+dx+6, 381+dy+28 );
	m_HP3.Create(this,  // parent object
		rcHP3,  
		GetColor( CRED ),	 // foreground (bar)color
		GetColor( CBACKGROUNDBLACK ), // background color
		1 ); //vertical
	m_HP3.ClearMeter();
	m_HP3.SetBackground( m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcHP3);

	CRect rcMana3( 517+dx, 423+dy, 517+dx+6, 423+dy+28 );
	m_Mana3.Create(this, rcMana3, GetColor( CBLUE ), GetColor( CBACKGROUNDBLACK ), 1);
	m_Mana3.ClearMeter();
	m_Mana3.SetBackground( m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcMana3);

	m_pPlayers[3]->m_iNoColorKey = 1;
	m_pPlayers[3]->SetCells( 1, 1 );
	m_pPlayers[3]->SetSurfaceCnt( 2 );
	m_pPlayers[3]->SetSize( 66, 95 );
	m_pPlayers[3]->SetHotPoint( 0, 0 );
	m_pPlayers[3]->m_iNumInUse = 1;
	m_pPlayers[3]->SetImageID( IDB_FACE2, 0, 1, 0 ); 
	m_pPlayers[3]->SetImageID( IDB_FACE2, 0, 1, 1 ); 
	m_pPlayers[3]->DirectDrawInit();
	m_rcPlayers[3] = CRect(547+dx, 376+dy, 547+dx+66, 376+dy+95);


	// add combat controls
	m_CombatButtons[3] = new CCombatButtons( CPoint( 546+dx, 374+dy ) );

	CRect rcHP4( 619+dx, 381+dy, 619+dx+6, 381+dy+28 );
	m_HP4.Create(this,  // parent object
		rcHP4,
		GetColor( CRED ),	 // foreground (bar)color
		GetColor( CBACKGROUNDBLACK ), // background color
		1 ); //vertical
	m_HP4.ClearMeter();
	m_HP4.SetBackground( m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcHP4);

	CRect rcMana4( 619+dx, 423+dy, 619+dx+6, 423+dy+28 );
	m_Mana4.Create(this, rcMana4, GetColor( CBLUE ), GetColor( CBACKGROUNDBLACK ), 1);
	m_Mana4.ClearMeter();
	m_Mana4.SetBackground( m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcMana4);

/*
	m_pPlayers[4]->Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect(502, 149, 502+66, 149+95), this, IDC_PLAYER5 ) ;
	m_pPlayers[4]->LoadBitmaps( IDB_FACE2, IDB_FACE2 );
	//m_pPlayers[4]->SizeToContent();

	m_HP5.Create(this,  // parent object
		498, 203, 54, 2, 
		RGB(255,0,0),	 // foreground (bar)color
		RGB(192,192,192), // background color
		1 ); //vertical
	m_HP5.ClearMeter();

	m_Mana5.Create(this, 498, 209, 54, 2,
		RGB(0,0,255), RGB(192,192,192), 1);
	m_Mana5.ClearMeter();


	m_pPlayers[5]->Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect(570, 149, 570+52, 149+41), this, IDC_PLAYER6 ) ;
	m_pPlayers[5]->LoadBitmaps( IDB_FACE2, IDB_FACE2 );
	//m_pPlayers[5]->SizeToContent();


	m_HP6.Create(this,  // parent object
		566, 203, 54, 2, 
		RGB(255,0,0),	 // foreground (bar)color
		RGB(192,192,192), // background color
		1 ); //vertical
	m_HP6.ClearMeter();

	m_Mana6.Create(this, 566, 209, 54, 2,
		RGB(0,0,255), RGB(192,192,192), 1);
	m_Mana6.ClearMeter();
*/

	/*
	m_PrevButton.Create("<---", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_PUSHBUTTON, 
		CRect(5, 405, 5+80, 405+30), this, IDC_PREV_BUTTON ) ;
	m_PrevButton.SetFont( &m_Font, FALSE );
	m_NextButton.Create("--->", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_PUSHBUTTON, 
		CRect(90, 405, 90+80, 405+30), this, IDC_NEXT_BUTTON ) ;
	m_NextButton.SetFont( &m_Font, FALSE );
	*/


	// new stuff
	//m_ListBox.Create( LBS_NOINTEGRALHEIGHT | LBS_NOTIFY | WS_VISIBLE | WS_CHILD | LBS_OWNERDRAWVARIABLE,
	//	CRect( 8, 362, 8 + 160, 471 ), this, IDC_PARTLIST );
//		CRect( 448, 255, 448+150, 255+170 ), this, IDC_PARTLIST );
	//m_ListBox.SetFont( &m_Font, FALSE );
	//CRect rcList( 0, 0, 200, 200 );


	CreateInfoWnd();
	//m_pInfoWnd->AddLines( CString("Testing.") );


	/*
	m_ListBox.SetBackground( CDDListBox::ScrollBackground.m_pDDSurface, rcList );
	m_ListUp.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect(448+150, 255, 448+150+22, 255+22), this, IDC_LIST_UP ) ;
	m_ListUp.LoadBitmaps( IDB_LIST_UU, IDB_LIST_UD );
	m_ListDown.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect(448+150, 255+170-22, 448+150+22, 255+170), this, IDC_LIST_DOWN ) ;
	m_ListDown.LoadBitmaps( IDB_LIST_DU, IDB_LIST_DD );
	*/

	/*
	m_InUseButton.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect(508, 225, 500+1, 220+1), this, IDC_USING ) ;
	m_InUseButton.LoadBitmaps( "USINGU", "USINGD" );
	m_InUseButton.SizeToContent();

	m_SpellsInUseButton.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect(538, 225, 530+1, 220+1), this, IDC_SPELLS ) ;
	m_SpellsInUseButton.LoadBitmaps( "SPELLSU", "SPELLSD" );
	m_SpellsInUseButton.SizeToContent();

	m_CastButton.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect(568, 225, 560+1, 220+1), this, IDC_CAST ) ;
	m_CastButton.LoadBitmaps( "CASTU", "CASTD" );
	m_CastButton.SizeToContent();

	m_DetailsButton.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect(598, 225, 590+1, 220+1), this, IDC_MORE ) ;
	m_DetailsButton.LoadBitmaps( "DETAILSU", "DETAILSD" );
	m_DetailsButton.SizeToContent();

	m_GroupOrderButton.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect(448, 435, 480+1, 220+1), this, IDC_GROUP_ORDER ) ;
	m_GroupOrderButton.LoadBitmaps( "GROUP_ORDERU", "GROUP_ORDERD" );
	m_GroupOrderButton.SizeToContent();
	*/

	// CG: The following block was added by the ToolTips component.
	{
		// Create the ToolTip control.
		// now created in CMainFrame::CMainFrame()
		//m_tooltip.Create(this, TTS_ALWAYSTIP);
		//m_tooltip.Activate(TRUE);
		//m_tooltip.SetDelayTime( 300 );

		// TODO: Use one of the following forms to add controls:
		// m_tooltip.AddTool(GetDlgItem(IDC_<name>), <string-table-id>);
		// m_tooltip.AddTool(GetDlgItem(IDC_<name>), "<text>");
		//m_tooltip.AddTool(GetDlgItem(IDC_CAST), "Cast a Spell");
		//m_tooltip.AddTool(GetDlgItem(IDC_SPELLS), "Spells in Use");
		//m_tooltip.AddTool(GetDlgItem(IDC_USING), "Items in Use");
		//m_tooltip.AddTool(GetDlgItem(IDC_ITEMS), "Items Carried");
		//m_tooltip.AddTool(GetDlgItem(IDC_COMBAT_PREF), "Combat Preferences");
		//m_tooltip.AddTool(GetDlgItem(IDC_MORE), "Player Stats");
		//m_tooltip.AddTool(GetDlgItem(IDC_GROUP_ORDER), "Group Order");
	}

	return TRUE;//LinkPlayerControls();
}

BOOL CMainFrame::LinkPlayerControls() {

	// initialize face entries to darkness
	for (int i = 0; i < MAX_PCS; i++) {
		m_iFace[i][0] = IDB_FACE2;
		m_iFace[i][1] = IDB_FACE2;
		m_iFace[i][2] = IDB_FACE2;
		m_pWhichPlayer[i] = NULL;
	}

	if (m_pPlayer == NULL) return FALSE;
	Group *pGrp = traveller/*m_pPlayer*/->Parent;
	if (pGrp == NULL) return FALSE;
	POSITION pos = pGrp->GetHeadPosition();

    // loop through all of the 'players' in this here
  i = 0;
  while (pos != NULL) {
	Member *pMem = (Member *) pGrp->GetNext( pos );
      // this variable is introduced for readability and 
      //   decreased pointer arithmatic
    Player * pPlayer;
	if (pMem->Type() == PLAYER) {
	  pPlayer = m_pWhichPlayer[i] = (Player *) pMem;
	  if (pPlayer == traveller) {
        pPlayer->control_player = -(i + 1);
      }
      else {
        pPlayer->control_player = i + 1;
      }
        // not quite sure what this is, but it only happens to the first player
      if (!i) {
         SetPlayer( NULL, 1 );
      }
	  m_CombatButtons[i]->SetPlayer( pPlayer );
      int iHPRem = pPlayer->m_iHPRem,
          iHPTot = pPlayer->m_iHPTot,
          iRemMana, iTotMana;

	  if (pPlayer->magic != NULL) {
	    iRemMana = pPlayer->magic->m_iRemMana;
	    iTotMana = pPlayer->magic->m_iTotMana;
	  }
      else {
        iRemMana = 0;
        iTotMana = 1;
      }
      m_hpBar[i]->Meter( iHPRem, iHPTot );
      m_manaBar[i]->Meter( iRemMana, iTotMana  );

      m_iFace[i][0] = pPlayer->m_iFaceBitmapOff;
      m_iFace[i][1] = pPlayer->m_iFaceBitmapOn;

      i++;
    }
  }
    // if less than 4 players blank the remaining slots out here
  for ( ;i < MAX_PCS; i++) {
    m_hpBar[i]->Meter( 0, 1 );
    m_manaBar[i]->Meter( 0, 1 );

  }

	for (i=0; i < MAX_PCS; i++) {
		if (m_pPlayer == m_pWhichPlayer[i]) m_iWhichPlayer = i;
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
	
void CMainFrame::DestroyPlayerControls() 
{
	// CG: The following block was added by the ToolTips component.
	{
		// TODO: Use one of the following forms to add controls:
		// m_tooltip.DelTool(GetDlgItem(IDC_<name>), <string-table-id>);
		// m_tooltip.DelTool(GetDlgItem(IDC_<name>), "<text>");
		//m_tooltip.DelTool(GetDlgItem(ID_OPTIONS));
		//m_tooltip.DelTool(GetDlgItem(ID_TALK));
		//m_tooltip.DelTool(GetDlgItem(ID_PAUSED));
		//m_tooltip.DelTool(GetDlgItem(ID_TRADE));
		//m_tooltip.DelTool(GetDlgItem(ID_TARGET));
		//m_tooltip.DelTool(GetDlgItem(ID_FIGHT));

		//m_tooltip.DelTool(GetDlgItem(IDC_CAST));
		//m_tooltip.DelTool(GetDlgItem(IDC_SPELLS));
		//m_tooltip.DelTool(GetDlgItem(IDC_USING));
		//m_tooltip.DelTool(GetDlgItem(IDC_ITEMS));
		//m_tooltip.DelTool(GetDlgItem(IDC_COMBAT_PREF));
		//m_tooltip.DelTool(GetDlgItem(IDC_MORE));
		//m_tooltip.DelTool(GetDlgItem(IDC_GROUP_ORDER));
	}

	m_pPlayer = NULL;
    for (int i=0; i < MAX_PCS;i++) {
  	  m_hpBar[i]->DestroyWindow();
	  m_manaBar[i]->DestroyWindow();
    }

/*
	//m_pPlayers[0]->DestroyWindow();
	//m_Name1.DestroyWindow();
	m_HP1.DestroyWindow();
	m_Mana1.DestroyWindow();

	//m_pPlayers[1]->DestroyWindow();
	//m_Name2.DestroyWindow();
	m_HP2.DestroyWindow();
	m_Mana2.DestroyWindow();

	//m_pPlayers[2]->DestroyWindow();
	//m_Name3.DestroyWindow();
	m_HP3.DestroyWindow();
	m_Mana3.DestroyWindow();

	//m_pPlayers[3]->DestroyWindow();
	//m_Name4.DestroyWindow();
	m_HP4.DestroyWindow();
	m_Mana4.DestroyWindow();

*/
	/*
	m_pPlayers[4]->DestroyWindow();
	//m_Name5.DestroyWindow();
	m_HP5.DestroyWindow();
	m_Mana5.DestroyWindow();


	m_pPlayers[5]->DestroyWindow();
	//m_Name6.DestroyWindow();
	m_HP6.DestroyWindow();
	m_Mana6.DestroyWindow();
	*/


	/*
	m_PrevButton.Create("<---", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_PUSHBUTTON, 
		CRect(5, 405, 5+80, 405+30), this, IDC_PREV_BUTTON ) ;
	m_PrevButton.SetFont( &m_Font, FALSE );
	m_NextButton.Create("--->", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_PUSHBUTTON, 
		CRect(90, 405, 90+80, 405+30), this, IDC_NEXT_BUTTON ) ;
	m_NextButton.SetFont( &m_Font, FALSE );
	*/


	// new stuff
	//GetDlgItem( IDC_PARTLIST )->DestroyWindow();
	m_CombatPref.DestroyWindow();
	m_ItemsButton.DestroyWindow();
	m_InUseButton.DestroyWindow();
	m_SpellsInUseButton.DestroyWindow();
	m_CastButton.DestroyWindow();
	m_DetailsButton.DestroyWindow();
	m_GroupOrderButton.DestroyWindow();
}

void CMainFrame::HidePlayerControls() 
{

    for (int i=0; i < MAX_PCS;i++) {
  	  m_hpBar[i]->EnableWindow( FALSE );
	  m_manaBar[i]->EnableWindow( FALSE );
    }
/*
	//m_pPlayers[0]->EnableWindow( FALSE );
	m_HP1.EnableWindow( FALSE );
	m_Mana1.EnableWindow( FALSE );

	//m_pPlayers[1]->EnableWindow( FALSE );
	m_HP2.EnableWindow( FALSE );
	m_Mana2.EnableWindow( FALSE );

	//m_pPlayers[2]->EnableWindow( FALSE );
	m_HP3.EnableWindow( FALSE );
	m_Mana3.EnableWindow( FALSE );

	//m_pPlayers[3]->EnableWindow( FALSE );
	m_HP4.EnableWindow( FALSE );
	m_Mana4.EnableWindow( FALSE );

*/
	/*
	m_pPlayers[4]->EnableWindow( FALSE );
	m_HP5.EnableWindow( FALSE );
	m_Mana5.EnableWindow( FALSE );

	m_pPlayers[5]->EnableWindow( FALSE );
	m_HP6.EnableWindow( FALSE );
	m_Mana6.EnableWindow( FALSE );
	*/


	// new stuff
	//GetDlgItem( IDC_PARTLIST )->EnableWindow( FALSE );
	//m_CombatPref.EnableWindow( FALSE );
	//m_ItemsButton.EnableWindow( FALSE );
	//m_InUseButton.EnableWindow( FALSE );
	//m_SpellsInUseButton.EnableWindow( FALSE );
	//m_CastButton.EnableWindow( FALSE );
	//m_DetailsButton.EnableWindow( FALSE );
	//m_GroupOrderButton.EnableWindow( FALSE );
}

void CMainFrame::ShowPlayerControls() 
{
	// initiate directdraw surfaces
	// initialize face entries to darkness
	for (int i = 0; i < MAX_PCS; i++) {
		m_iFace[i][0] = IDB_FACE2;
		m_iFace[i][1] = IDB_FACE2;
		m_iFace[i][2] = IDB_FACE2;
	}

	LinkPlayerControls(); // to reset faces

	for (i=0; i<MAX_PCS; i++) {
		if (m_pPlayers[i] != NULL) delete m_pPlayers[i], m_pPlayers[i] = NULL;
		m_pPlayers[i] = new Image();
		//m_pPlayers[i]->SetColorKey( 9 );
		m_pPlayers[i]->m_iNoColorKey = 1;
		m_pPlayers[i]->SetCells( 1, 1 );
		m_pPlayers[i]->SetSurfaceCnt( 2 );
		m_pPlayers[i]->SetSize( 66, 95 );
		m_pPlayers[i]->SetHotPoint( 0, 0 );
		m_pPlayers[i]->m_iNumInUse = 1;
		m_pPlayers[i]->SetImageID( m_iFace[i][0], 0, 1, 0 ); 
		m_pPlayers[i]->SetImageID( m_iFace[i][1], 0, 1, 1 ); 
		m_pPlayers[i]->DirectDrawInit();

        m_hpBar[i]->EnableWindow( TRUE );
        m_manaBar[i]->EnableWindow( TRUE );
		
        if (i==m_iWhichPlayer) DrawFace( i, 1 );
		else DrawFace( i, 0 );
	}
/*
	m_HP1.EnableWindow( TRUE );
	m_Mana1.EnableWindow( TRUE );

	m_HP2.EnableWindow( TRUE );
	m_Mana2.EnableWindow( TRUE );

	m_HP3.EnableWindow( TRUE );
	m_Mana3.EnableWindow( TRUE );

	m_HP4.EnableWindow( TRUE );
	m_Mana4.EnableWindow( TRUE );
*/
	m_iBackgroundRedrawn = 1;

	/*
	m_pPlayers[4]->EnableWindow( TRUE );
	m_pPlayers[4]->Invalidate( FALSE );
	m_HP5.EnableWindow( TRUE );
	m_Mana5.EnableWindow( TRUE );

	m_pPlayers[5]->EnableWindow( TRUE );
	m_pPlayers[5]->Invalidate( FALSE );
	m_HP6.EnableWindow( TRUE );
	m_Mana6.EnableWindow( TRUE );
	*/


	// new stuff
	//GetDlgItem( IDC_PARTLIST )->EnableWindow( TRUE );
	//GetDlgItem( IDC_PARTLIST )->Invalidate( FALSE );
	//GetDlgItem( IDC_PARTLIST )->RedrawWindow();
	//m_CombatPref.EnableWindow( TRUE );
	//m_CombatPref.Invalidate( FALSE );
	//m_ItemsButton.EnableWindow( TRUE );
	//m_ItemsButton.Invalidate( FALSE );
	//m_InUseButton.EnableWindow( TRUE );
	//m_InUseButton.Invalidate( FALSE );
	//m_SpellsInUseButton.EnableWindow( TRUE );
	//m_SpellsInUseButton.Invalidate( FALSE );
	//m_CastButton.EnableWindow( TRUE );
	//m_CastButton.Invalidate( FALSE );
	//m_DetailsButton.EnableWindow( TRUE );
	//m_DetailsButton.Invalidate( FALSE );
	//m_GroupOrderButton.EnableWindow( TRUE );
	//m_GroupOrderButton.Invalidate( FALSE );
}


int CMainFrame::UpdatePlayerControls( int iFlag ) {
	if (iFlag) Invalidate( FALSE );
	CString szText, szText2;

	DDBLTFX ddbltfx;
	ddbltfx.dwSize = sizeof(DDBLTFX);
	HRESULT hresult;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
    int iInvul = pMainFrame->m_iInvulnerable;
    unsigned int uColor;
    Player *pPlayer;
    int iPNum = 0;
    
  for (iPNum = 0; iPNum < MAX_PCS; iPNum++) {
	if ((pPlayer = m_pWhichPlayer[iPNum]) != NULL) {
      if (pPlayer->m_pMagicProp->m_iPoison > 0) {
        uColor = CGREEN;
      }
      else if (iInvul) {
        uColor = CGREY;
      }
      else {
        uColor = CRED;
      }

      m_hpBar[iPNum]->SetForeColor (GetColor (uColor));
	  m_hpBar[iPNum]->Meter( pPlayer->m_iHPRem, pPlayer->m_iHPTot );

	  int iRemMana=0, iTotMana=1;
	  if (pPlayer->magic != NULL) {
	    iRemMana = pPlayer->magic->m_iRemMana;
		iTotMana = pPlayer->magic->m_iTotMana;
	  }
	  m_manaBar[iPNum]->Meter( iRemMana, iTotMana );
        // if not setting text, this stuff is unneccessary
/*
      szText.Format( "%s\nHP: %d/%d", pPlayer->GetSpecialName(),
		  pPlayer->m_iHPRem, pPlayer->m_iHPTot );
	  szText2.Format( "\nAlertness: %d", pPlayer->m_iAlertness/10 );
	  szText = szText + szText2;
	  if (pPlayer->m_bMagic) {
		szText2.Format( "\nMANA: %d/%d", pPlayer->magic->m_iRemMana, 
			pPlayer->magic->m_iTotMana );
		szText += szText2;
	  }
*/
		//m_pPlayers[0]->SetText( szText );
	  DrawFace( iPNum, m_pPlayers[iPNum]->m_iWhichSurf );
	  m_CombatButtons[iPNum]->Draw();

		// draw icons
      int dx = ScreenDX(), dy = ScreenDY();
      CRect rcCombat[MAX_PCS] = { CRect(  81, 414+dy, 81+5, 414+dy+5  ),
                                  CRect( 182, 414+dy, 182+5, 414+dy+5 ),
                                  CRect( 518+dx, 414+dy, 518+dx+5, 414+dy+5 ),
                                  CRect( 619+dx, 414+dy, 619+dx+5, 414+dy+5 ) };
      CPoint3D ptDraw = CPoint3D( m_ptIcons[iPNum].x, m_ptIcons[iPNum].y, 0 );
	  CRect rcDraw( ptDraw.x, ptDraw.y, ptDraw.x+88, ptDraw.y+11 );
	  m_pBackgroundImage->putNoClip( ::GetPrimaryDDSurface(), ptDraw, rcDraw, 0, 1 );
	  int iSrc;
      for (int i=0; i<6; i++) {
		CRect rcDraw( ptDraw.x, ptDraw.y, ptDraw.x+11, ptDraw.y+11 );
		iSrc = 7;
        static CRect rect[8] = { CRect(  0, 0, 11, 11 ),
                                 CRect( 11, 0, 22, 11 ),
                                 CRect( 22, 0, 33, 11 ),
                                 CRect( 33, 0, 44, 11 ),
                                 CRect( 44, 0, 55, 11 ),
                                 CRect( 55, 0, 66, 11 ),
                                 CRect( 66, 0, 77, 11 ),
                                 CRect( 77, 0, 88, 11 ) };
        switch (i) {
        case 0:
          if (pPlayer->m_pMagicProp->m_iFireProt > 0)	iSrc = 0;
          break;
        case 1:
		  if (pPlayer->m_pMagicProp->m_iGrounded > 0) iSrc = 1;
          break;
        case 2:
		  if (pPlayer->m_pMagicProp->m_iStr > 0) iSrc = 2;
          else if (pPlayer->m_pMagicProp->m_iStr < 0) iSrc = 3;
          break;
        case 3:
		  if (pPlayer->m_pMagicProp->m_iShockDamage > 0) iSrc = 4;
          break;
        case 4:
		  if (pPlayer->m_pMagicProp->m_iLevitate > 0) iSrc = 5;
          break;
        case 5:
          if (pPlayer->m_pMagicProp->m_iDamageAbs > 0)	iSrc = 6;
          break;
		default:
          iSrc = 7;
        }

		m_pPlayerIcons->putNoClip( ::GetPrimaryDDSurface(), ptDraw, rect[iSrc], 0, 1 );
        ptDraw.x += 11;
	  }
	  CRect rcIcon( m_ptIcons[i].x, m_ptIcons[i].y, m_ptIcons[i].x+66, m_ptIcons[i].y+11);
		//JustRedrew( rcIcon, 1 ); // for mouse

        // determine the color of the attack rectangle
        //     the lack of breaks and inverted order are intentional
      switch (iPNum) {
      case 3:
          // no conditions are needed here, only player 4 can get here 
          //    by definition, its defender == m_pWhichPlayer[3]->defender 
        uColor = CYELLOW;
      case 2:
        if (pPlayer->defender == m_pWhichPlayer[2]->defender) {
          uColor = CGREEN;
        }
      case 1:
        if (pPlayer->defender == m_pWhichPlayer[1]->defender) {
          uColor = CBLUE;
        }
      case 0:
        if (pPlayer->defender == m_pWhichPlayer[0]->defender) {
          uColor = CRED;
        }
      }
	  ddbltfx.dwFillColor = GetColor( uColor );

      // blit this rectangle to the screen
	  if (!pPlayer->hostile) ddbltfx.dwFillColor = GetColor( CGREY );
	  if ((hresult=m_pDDSPrimary->Blt( rcCombat[iPNum], NULL, NULL, DDBLT_WAIT |
	      DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			m_pDDSPrimary->Restore();
		  if ((hresult=m_pDDSPrimary->Blt( rcCombat[iPNum], NULL, NULL, DDBLT_WAIT |
		      DDBLT_COLORFILL, &ddbltfx)) != DD_OK) return 0;
		}
	  }
		JustRedrew( rcCombat[iPNum], 1 ); // for mouse
	}
  }


	return 1;
}

void CMainFrame::DrawFace( const int &iWhich, const int &iValue ) {
	m_pPlayers[iWhich]->m_iWhichSurf = iValue;
	CPoint3D ptDraw( m_rcPlayers[iWhich].left, m_rcPlayers[iWhich].top, 0);
	CRect rcDraw( 0, 0, 66, 84);
	//if (iValue == 1) rcDraw.OffsetRect( 66, 0 );
	m_pPlayers[iWhich]->putNoClip(::GetPrimaryDDSurface(), ptDraw, rcDraw, 0, 0);

	/*
	switch( iWhich ) {
	case 0: // player 1
		m_pPlayers[0]->LoadBitmaps( m_iFace[iWhich][iValue], m_iFace[iWhich][iValue] );
		m_pPlayers[0]->Invalidate( FALSE );
		break;
	case 1: // player 2
		m_pPlayers[1]->LoadBitmaps( m_iFace[iWhich][iValue], m_iFace[iWhich][iValue] );
		m_pPlayers[1]->Invalidate( FALSE );
		break;
	case 2: // player 3
		m_pPlayers[2]->LoadBitmaps( m_iFace[iWhich][iValue], m_iFace[iWhich][iValue] );
		m_pPlayers[2]->Invalidate( FALSE );
		break;
	case 3: // player 4
		m_pPlayers[3]->LoadBitmaps( m_iFace[iWhich][iValue], m_iFace[iWhich][iValue] );
		m_pPlayers[3]->Invalidate( FALSE );
		break;
	case 4: // player 5
		//m_pPlayers[4]->LoadBitmaps( m_iFace[iWhich][iValue], m_iFace[iWhich][iValue] );
		//m_pPlayers[4]->Invalidate( FALSE );
		break;
	case 5: // player 6
		//m_pPlayers[5]->LoadBitmaps( m_iFace[iWhich][iValue], m_iFace[iWhich][iValue] );
		//m_pPlayers[5]->Invalidate( FALSE );
		break;
	}
	*/
}
		
void CMainFrame::OnPlayer( int iWhich) {
  if (m_iWhichPlayer==iWhich) return;  // already set

  if (m_pWhichPlayer[iWhich] != NULL) {
	  // undo old drawing
    DrawFace( m_iWhichPlayer, 0 );
    m_CombatButtons[m_iWhichPlayer]->Draw();

	// draw new drawing
    m_iWhichPlayer = iWhich;
    DrawFace( m_iWhichPlayer, 1 );
    m_CombatButtons[iWhich]->Draw();
    m_pPlayer->m_bSelected = false; //clear the old
    m_pPlayer = m_pWhichPlayer[iWhich];
    m_pPlayer->m_bSelected = true;  //set the new
    SetPlayer();
  }
}

void CMainFrame::OnPlayer1 () {
  OnPlayer (0);
}

void CMainFrame::OnPlayer2 () {
  OnPlayer (1);
}

void CMainFrame::OnPlayer3 () {
  OnPlayer (2);
}

void CMainFrame::OnPlayer4() {
  OnPlayer (3);
}

void CMainFrame::OnPlayer5() {
  return;
}

void CMainFrame::OnPlayer6() {
  return;
}

void CMainFrame::OnNextButton() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (m_pWhichPlayer[0] != NULL) m_pPlayerChange = m_pWhichPlayer[0];
	pMainFrame->m_iPlayerChange = 1;
}

void CMainFrame::OnPrevButton() 
{
	// TODO: Add your control notification handler code here
	
}

int CMainFrame::SetPlayer( Player *pPlayer, int iForced ) {

	if (pPlayer != NULL) { // set new player selected
		int iControl = abs (pPlayer->control_player);
        app_assert( iControl );
        OnPlayer (iControl - 1);
		/*switch( iControl ) {
		case 1:
			OnPlayer1();
			break;
		case 2:
			OnPlayer2();
			break;
		case 3:
			OnPlayer3();
			break;
		case 4:
			OnPlayer4();
			break;
		case 5:
			OnPlayer5();
			break;
		case 6:
			OnPlayer6();
			break;
		}*/
	} 

	if (m_bMajorLoad || m_bMajorSave) return 0; // don't update while saving/loading

	if (m_pPlayer == NULL) return 0;

	if (m_pInventory != NULL) {
		m_pInventory->SetPlayer( m_pPlayer, iForced );
	}

	//m_Name.SetWindowText( m_pPlayer->GetSpecialName() );
	//m_Name.Invalidate( FALSE );

	switch( m_iWhichList ) {
	case ITEMS:
		OnItems();
		break;
	case IN_USE:
		break;
	case SPELLS_KNOWN:
		OnCast();
		break;
	case SPELLS_CAST:
		if (pPlayer != NULL) OnSpells(); // don't reset the list on gaining exp
		break;
	case MORE:
		OnMore();
		break;
	default:
		OnItems();
		break;
	}

	/*
	m_HP.Meter( m_pPlayer->m_iHPRem, m_pPlayer->m_iHPTot );

	int iRemMana=0, iTotMana=0;
	if (m_pPlayer->magic != NULL) {
		iRemMana = m_pPlayer->magic->m_iRemMana;
		iTotMana = m_pPlayer->magic->m_iTotMana;
	} else m_Mana.ClearMeter();
	m_Mana.Meter( iRemMana, iTotMana );
	*/

	if ( m_pTradeWnd != NULL) {
		m_pTradeWnd->SetPlayer( m_pPlayer, 1 );
	}
	if ( m_pStatusWnd != NULL) {
		m_pStatusWnd->SetPlayer( m_pPlayer );
	}
	if ( m_pSkillsWnd != NULL) {
		m_pSkillsWnd->SetPlayer( m_pPlayer );
	}
	if ( m_pEquipWnd != NULL) {
		m_pEquipWnd->SetPlayer( m_pPlayer );
	}
	if (m_pControlPanel != NULL) {
		m_pControlPanel->SetPlayer( m_pPlayer );
	}
	return 1;
}

void CMainFrame::OnCast() 
{
	if (m_pPlayer == NULL) return;

	// label it
	//m_Which.SetWindowText( "Spells Available" );
	//m_Which.Invalidate( FALSE );

	m_iWhichList = SPELLS_KNOWN;

	// check for normal dialog control first 
	/*
	CWnd *pWndControl = GetDlgItem( IDC_PARTLIST );
	if (pWndControl != NULL) { // detach it
		pWndControl->UnsubclassWindow();
	}
		
	unsigned int access = CANNOT_MOVE;
	m_SpellsKnown.SubclassDlgItem( IDC_PARTLIST, this );
	m_SpellsKnown.ResetContent();
	m_SpellsKnown.Invalidate( FALSE );
	if (m_pPlayer->magic == NULL) return;
	m_SpellsKnown.InitialEntries( &(m_pPlayer->magic->m_SpellsKnown), access );
	CRect rcList( 0, 0, 200, 200 );
	*/
	//m_SpellsKnown.SetBackground( CDDListBox::ScrollBackground.m_pDDSurface, rcList );

}

void CMainFrame::OnSpells( int iWhich ) 
{
	if (m_pPlayer == NULL) return;
	if (m_pPlayer->magic == NULL) {
		if (m_pControlPanel != NULL) m_pControlPanel->SetWhich( 3 );
		else OnItems();
		return;
	}

	// label it
	//m_Which.SetWindowText( "Spells In Use" );
	//m_Which.Invalidate( FALSE );

	m_iWhichList = SPELLS_CAST;
	if (m_pInventory == NULL) m_pInventory = new CInventory();
	m_pInventory->m_iMode = CInventory::SPELLS;
	m_pInventory->SetSpells( m_pPlayer, iWhich );
	m_pInventory->RedrawWindow();

	// check for normal dialog control first 
	/*
	CWnd *pWndControl = GetDlgItem( IDC_PARTLIST );
	if (pWndControl != NULL) { // detach it
		pWndControl->UnsubclassWindow();
	}
		
	unsigned int access = CANNOT_MOVE;
	m_SpellsInUse.SubclassDlgItem( IDC_PARTLIST, this );
	m_SpellsInUse.ResetContent();
	m_SpellsInUse.Invalidate( FALSE );
	if (m_pPlayer->magic == NULL) return;
	m_SpellsInUse.InitialEntries( &(m_pPlayer->magic->m_SpellsInUse), access );
	CRect rcList( 0, 0, 200, 200 );
	*/
	//m_SpellsInUse.SetBackground( CDDListBox::ScrollBackground.m_pDDSurface, rcList );

}

void CMainFrame::OnItems( int iForced ) 
{
	if (m_pPlayer == NULL) return;

	m_iWhichList = ITEMS;
	/*
	// check for normal dialog control first 
	CWnd *pWndControl = GetDlgItem( IDC_PARTLIST );
	if (pWndControl != NULL) { // detach it
		pWndControl->UnsubclassWindow();
	}
		
	unsigned int access = CAN_RECEIVE |	REMOVE_ON_XFER;
	m_Items.SubclassDlgItem( IDC_PARTLIST, this );
	m_Items.InitialEntries( &(m_pPlayer->Item), access );
	m_Items.player = m_pPlayer;
	CRect rcList( 0, 0, 200, 200 );
	*/

	if (m_pInventory == NULL) m_pInventory = new CInventory();
	m_pInventory->m_iMode = CInventory::PLAYER_ITEMS;
	m_pInventory->SetPlayer( m_pPlayer, iForced );
	m_pInventory->RedrawWindow();

	//m_Items.SetBackground( CDDListBox::ScrollBackground.m_pDDSurface, rcList );

	// label it
	//m_Which.SetWindowText( "Items Carried" );
	//m_Which.Invalidate( FALSE );
}

Player *CMainFrame::ChangePlayer() {
	if (m_pPlayer == NULL) return NULL;
	POSITION pos;
	Group *pGroup = m_pPlayer->Parent;
	pos = pGroup->member.Find( m_pPlayer );
	if (pos != NULL) pGroup->GetNext( pos );
	else return NULL; //pos = pGroup->GetHeadPosition();
	int done = 0;
	while (!done) {
		if (pos == NULL) return NULL; 
		Member *pMember = pGroup->GetNext( pos );
		if (pMember->Type() == PLAYER) {
			m_pPlayer = (Player *) pMember;
			done = 1;
		}
	}

	SetPlayer();

	return m_pPlayer;
}


void CMainFrame::OnCombatPref() 
{
	CCombatPref dlg;
	dlg.m_iCombatPref = m_pPlayer->m_iCombatPref;
	dlg.m_iCombatMode = m_pPlayer->m_iCombatMode;
	dlg.m_iCombatFlee = m_pPlayer->m_iCombatFlee;
	dlg.m_iCombatSpell = m_pPlayer->m_iCombatSpell;
	dlg.m_iCombatCommand = m_pPlayer->m_iCombatCommand;
	dlg.m_iCombatMethod = m_pPlayer->m_iCombatMethod;
	dlg.m_iCombatWhom = m_pPlayer->m_iCombatWhom;
	dlg.m_pPlayers = &m_pPlayer->Parent->member;
	dlg.m_pPlayer = NULL;

	if (dlg.DoModal() == IDOK) {
		m_pPlayer->m_iCombatPref = dlg.m_iCombatPref;
		m_pPlayer->m_iCombatMode = dlg.m_iCombatMode;
		m_pPlayer->m_iCombatFlee = dlg.m_iCombatFlee;
		m_pPlayer->m_iCombatSpell = dlg.m_iCombatSpell;
		m_pPlayer->m_iCombatCommand = dlg.m_iCombatCommand;
		m_pPlayer->m_iCombatMethod = dlg.m_iCombatMethod;
		m_pPlayer->m_iCombatWhom = dlg.m_iCombatWhom;
	}

}

CString CreateEntry( CString &szString1, CString &szString2 ) {
	int iLen = 14;
	CString szString = szString1;
	for (int i = szString1.GetLength(); i< iLen - szString2.GetLength(); i++) {
		szString += CString(" ");
	}
	szString = szString.Left( iLen - szString2.GetLength() );
	szString += szString2;
	return szString;
}


void CMainFrame::OnMore() 
{
	if (m_pPlayer == NULL) return;
	if (m_pStatusWnd != NULL) {
		m_pStatusWnd->m_pPlayer = m_pPlayer;
		m_pStatusWnd->RedrawWindow();
	} else {
		m_pStatusWnd = new CStatusWnd( m_pPlayer, this );
	}

	return;
}

void CMainFrame::OnGroupOrder() 
{
	if (m_pPlayer == NULL) return;
	if (m_pSkillsWnd != NULL) {
		m_pSkillsWnd->m_pPlayer = m_pPlayer;
		m_pSkillsWnd->RedrawWindow();
	} else {
		m_pSkillsWnd = new CGroupControls( m_pPlayer, this );
	}

	return;

	/*
	if (traveller == NULL) return;
	CGroupControls dlg( this );
	dlg.DoModal();

	ShowPlayerControls(); // gotta re-show them too
	*/
}
