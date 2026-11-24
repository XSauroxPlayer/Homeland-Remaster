// GroupTree.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "MainFrm.h"
#include "GroupTree.h"

#include "Object.h"
#include "Group.h"
#include "player.h"
#include "map.h"
#include "GroupName.h"
#include "players.h"
#include "Changeling.h"
#include "Dragon.h"
#include "Undead.h"
#include "Demons.h"
#include "globals.h"
#include "UnusedNumber.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGroupTree dialog


CGroupTree::CGroupTree(Group *pGroup, CWnd* pParent /*=NULL*/)
	: CDialog(CGroupTree::IDD, pParent)
{

	//m_pObjectList = m_pList;
	m_pGroup = pGroup;
	m_bControlPlayer = TRUE;
	m_bInsertIntoMap = TRUE;
	m_ptInsert = CPoint( 0, 0 );
	m_pRuntimeClass = NULL;

	//{{AFX_DATA_INIT(CGroupTree)
	m_GroupName = _T("");
	m_EncounterTime = 0;
	m_iNumberOfPlayers = 1;
	//}}AFX_DATA_INIT
}


void CGroupTree::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGroupTree)
	DDX_Control(pDX, IDC_PLAYER_TYPE, m_PlayerType);
	DDX_Control(pDX, IDC_RESET, m_Reset);
	DDX_Control(pDX, IDC_PLAYER_LINKED, m_PlayerLinked);
	DDX_Control(pDX, IDC_PLAYER_LINK, m_PlayerLink);
	DDX_Control(pDX, IDC_MODIFY, m_Modify);
	DDX_Control(pDX, IDC_GROUPTREE, m_GroupTree);
	DDX_Control(pDX, IDC_ADDGROUP, m_AddGroup);
	DDX_Text(pDX, IDC_GROUP_NAME, m_GroupName);
	DDX_Text(pDX, IDC_ENCOUNTER_TIME, m_EncounterTime);
	DDX_Text(pDX, IDC_NUMBER_OF_PLAYERS, m_iNumberOfPlayers);
	DDV_MinMaxInt(pDX, m_iNumberOfPlayers, 1, 20);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CGroupTree, CDialog)
	//{{AFX_MSG_MAP(CGroupTree)
	ON_BN_CLICKED(IDC_ADDGROUP, OnAddGroup)
	ON_BN_CLICKED(IDC_MODIFY, OnModify)
	ON_BN_CLICKED(IDC_PLAYER_LINK, OnPlayerLink)
	ON_BN_CLICKED(IDC_RESET, OnReset)
	ON_BN_CLICKED(IDC_ADD_PLAYER, OnAddPlayer)
	ON_BN_CLICKED(IDC_DELETE, OnDelete)
	ON_NOTIFY(NM_DBLCLK, IDC_GROUPTREE, OnDblclkGrouptree)
	ON_BN_CLICKED(IDC_SET_LEADER, OnSetLeader)
	ON_BN_CLICKED(IDC_CLEAR_LEADER, OnClearLeader)
	ON_NOTIFY(NM_RCLICK, IDC_GROUPTREE, OnRclickGrouptree)
	ON_BN_CLICKED(IDC_DELETE_ALL, OnDeleteAll)
	ON_CBN_SELCHANGE(IDC_PLAYER_TYPE, OnSelchangePlayerType)
	ON_EN_CHANGE(IDC_NUMBER_OF_PLAYERS, OnChangeNumberOfPlayers)
	ON_NOTIFY(TVN_SELCHANGED, IDC_GROUPTREE, OnSelchangedGrouptree)
	ON_BN_CLICKED(IDC_DELETE_RANDOM, OnDeleteRandom)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGroupTree message handlers

BOOL CGroupTree::OnInitDialog()
{
	SetWindowText( Title );
	CDialog::OnInitDialog();

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->traveller == NULL) m_PlayerLinked.SetWindowText( CString("None") );
	else m_PlayerLinked.SetWindowText( pMainFrame->traveller->GetSpecialName() );

	m_GroupTree.Initialize( m_pGroup->member );
	m_GroupName = m_pGroup->GetSpecialName();

	
	int which, iDef;
	which = m_PlayerType.AddString( "Changeling" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Changeling ) );

	which = m_PlayerType.AddString( "ClearHound" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( ClearHound ) );

	which = m_PlayerType.AddString( "Chomper" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Chomper ) );

	which = m_PlayerType.AddString( "DarkHound" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( DarkHound ) );

	which = m_PlayerType.AddString( "DeadLord" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( DeadLord ) );

	which = m_PlayerType.AddString( "Dog" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Dog ) );

	which = m_PlayerType.AddString( "Dothraki" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Dothraki ) );

	which = m_PlayerType.AddString( "Dragon" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Dragon ) );

	which = m_PlayerType.AddString( "Drake" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Drake ) );

	which = m_PlayerType.AddString( "FireHound" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( FireHound ) );

	which = m_PlayerType.AddString( "FireSister" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( FireSister ) );

	which = m_PlayerType.AddString( "Guardian" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Guardian ) );

	which = m_PlayerType.AddString( "Giant Rat - Black" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( GiantRatGrey ) );

	which = m_PlayerType.AddString( "Giant Rat - Brown" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( GiantRatBrown ) );

	which = m_PlayerType.AddString( "Stone Golem" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( GolemStone ) );

	iDef = which = m_PlayerType.AddString( "Human" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Human ) );

	which = m_PlayerType.AddString( "IceBrother" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( IceBrother ) );

	which = m_PlayerType.AddString( "Maskim" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Maskim ) );

	which = m_PlayerType.AddString( "Yellow Mold" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( MoldYellow ) );

	which = m_PlayerType.AddString( "Mummy" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Mummy ) );

	which = m_PlayerType.AddString( "Scorpion" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Scorpion ) );

	which = m_PlayerType.AddString( "Skeleton" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Skeleton ) );

	which = m_PlayerType.AddString( "Green Slime" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( SlimeGreen ) );

	which = m_PlayerType.AddString( "Snake" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Snake ) );

	which = m_PlayerType.AddString( "Huge Snake" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( SnakeHuge ) );

	which = m_PlayerType.AddString( "SnowCat" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( SnowCat ) );

	which = m_PlayerType.AddString( "SnowPuff" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( SnowPuff ) );

	which = m_PlayerType.AddString( "Spider" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( WatchSpider ) );

	which = m_PlayerType.AddString( "Spider - Black" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( BlackSpider ) );

	which = m_PlayerType.AddString( "Ug" );
	m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Ug ) );

	//which = m_PlayerType.AddString( "Zombie" );
	//m_PlayerType.SetItemDataPtr( which, RUNTIME_CLASS( Zombie ) );

	m_PlayerType.SetCurSel( iDef );
	m_pRuntimeClass = RUNTIME_CLASS( Human );


	UpdateData( FALSE );

	if (!m_bControlPlayer) {
		GetDlgItem( IDC_STATIC_CP )->ShowWindow( SW_HIDE );
		GetDlgItem( IDC_PLAYER_LINK )->ShowWindow( SW_HIDE );
		GetDlgItem( IDC_PLAYER_LINKED )->ShowWindow( SW_HIDE );
		GetDlgItem( IDC_RESET )->ShowWindow( SW_HIDE );
		GetDlgItem( IDC_STATIC_ET )->ShowWindow( SW_SHOWNOACTIVATE );
		GetDlgItem( IDC_ENCOUNTER_TIME )->ShowWindow( SW_SHOWNOACTIVATE );
	} else {
		GetDlgItem( IDC_STATIC_CP )->ShowWindow( SW_SHOWNOACTIVATE );
		GetDlgItem( IDC_PLAYER_LINK )->ShowWindow( SW_SHOWNOACTIVATE );
		GetDlgItem( IDC_PLAYER_LINKED )->ShowWindow( SW_SHOWNOACTIVATE );
		GetDlgItem( IDC_RESET )->ShowWindow( SW_SHOWNOACTIVATE );
		GetDlgItem( IDC_STATIC_ET )->ShowWindow( SW_HIDE );
		GetDlgItem( IDC_ENCOUNTER_TIME )->ShowWindow( SW_HIDE );
	}

	return TRUE;
}

void InsertPlayers( CObList &List ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	POSITION POS = List.GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = (Member *) List.GetNext( POS );
		if (pMem->Type() == PLAYER) {
			Player *pPlayer = (Player *) pMem;
			CPoint3D oldpos = pPlayer->pos;
			if (pPlayer->m_pHolder == NULL) {
				ObjectHolder *pHolder = new ObjectHolder( pPlayer->pos, pPlayer );
				pPlayer->m_pHolder = pHolder;
			} else pPlayer->m_pHolder->pos = pPlayer->pos;
			pMainFrame->map_master->UpdateCell( oldpos, pPlayer->m_pHolder->pos, pPlayer->m_pHolder );
		} else { // its a group
			InsertPlayers( ((Group *) pMem)->member );
		}
	}
}

void CGroupTree::OnOK() {
	UpdateData( TRUE );

	// Insert Players into map_master list
	if (m_bInsertIntoMap) InsertPlayers( m_pGroup->member );

	m_pGroup->special_name = m_GroupName;

	CDialog::OnOK();
}


void CGroupTree::OnAddGroup() 
{
	// which group to expand in
	Group *pGroup = m_pGroup;
	Object *m_pObj = (Object *) m_GroupTree.m_pChosenObject;
	if ( m_pObj != NULL ) {
		if (m_pObj->Type() == GROUP) {
			pGroup = (Group *) m_pObj;
		}
	}

	// create Group and add it to AllGroups
	Group *pNewGroup = new Group();
	pNewGroup->m_bRandomEncounter = pGroup->m_bRandomEncounter;
	if (!pNewGroup->m_bRandomEncounter) pNewGroup->AddToGroupArray();
	GetMainFrame()->AllGroups->AddMember( pNewGroup );

	m_GroupTree.AddGroup( pNewGroup, pGroup );

	// reinitialize list
	m_GroupTree.DeleteAllItems();
	m_GroupTree.Initialize( m_pGroup->member );
}

void CGroupTree::OnDblclkGrouptree(NMHDR* pNMHDR, LRESULT* pResult) 
{
	OnModify();
	
	*pResult = 0;
}


void CGroupTree::OnSetLeader() 
{
	Object *m_pObj = (Object *) m_GroupTree.m_pChosenObject;
	if ( m_pObj != NULL && m_pObj->Type() == PLAYER ) {
		// modify player
		Player *pPlayer = (Player *) m_pObj;
		pPlayer->Parent->m_pLeader = pPlayer;
		pPlayer->Parent->m_iLeader = pPlayer->m_iPlayerNum;		
		m_GroupTree.DeleteAllItems();
		m_GroupTree.Initialize( m_pGroup->member );
	} 
}

void CGroupTree::OnClearLeader() 
{
	Object *m_pObj = (Object *) m_GroupTree.m_pChosenObject;
	if ( m_pObj != NULL && m_pObj->Type() == PLAYER ) {
		// modify player
		Player *pPlayer = (Player *) m_pObj;
		pPlayer->Parent->m_pLeader = NULL;
		pPlayer->Parent->m_iLeader = -1;
		m_GroupTree.DeleteAllItems();
		m_GroupTree.Initialize( m_pGroup->member );
	} else if (m_pObj != NULL && m_pObj->Type() == GROUP ) {
		// modify group name
		Group *pGroup = (Group *) m_pObj;
		pGroup->m_pLeader = NULL;
		pGroup->m_iLeader = -1;
		// reinitialize list
		m_GroupTree.DeleteAllItems();
		m_GroupTree.Initialize( m_pGroup->member );
	} else AfxMessageBox( CString("Cannot Modify this Entry") );
}

void CGroupTree::OnRclickGrouptree(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (m_GroupTree.m_pChosenObject != NULL) OnSetLeader();
	
	*pResult = 0;
}

void CGroupTree::OnModify() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	Object *pObj = (Object *) m_GroupTree.m_pChosenObject;
	if ( pObj != NULL && pObj->Type() == PLAYER ) {
		// modify player
		Player *pPlayer = (Player *) pObj;

		CPoint3D oldpos = pPlayer->pos;  // need to save this to update map later
		int iOldPlayerNum = pPlayer->m_iPlayerNum;
		int iOK = pPlayer->OnProperties();
		if (iOldPlayerNum != pPlayer->m_iPlayerNum) {
			// reinitialize list
			m_GroupTree.Reset( m_pGroup->member );
			//m_GroupTree.DeleteAllItems();
			//m_GroupTree.Initialize( m_pGroup->member );
		}

		if (iOK && pPlayer->m_pHolder != NULL) {
			pPlayer->m_pHolder->pos = pPlayer->pos;
			pMainFrame->map_master->UpdateCell( oldpos, pPlayer->m_pHolder->pos, pPlayer->m_pHolder );
		} 
	} else if (pObj != NULL && pObj->Type() == GROUP ) {
		// modify group name
		Group *pGroup = (Group *) pObj;
		CGroupName dlg;
		dlg.m_Name = pGroup->GetSpecialName();
		dlg.m_GroupNum = pGroup->m_iGroupNum;
		if (dlg.DoModal() == IDOK) {
			pGroup->special_name = dlg.m_Name;
			// reinitialize list
			m_GroupTree.Reset( m_pGroup->member );
			//m_GroupTree.DeleteAllItems();
			//m_GroupTree.Initialize( m_pGroup->member );
		}
	} else AfxMessageBox( CString("Cannot Modify this Entry") );

}

void CGroupTree::OnPlayerLink() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (pMainFrame->traveller != NULL) {
		Group *pGroup = pMainFrame->traveller->Parent;
		POSITION POS = pGroup->GetHeadPosition();
		while (POS != NULL) {
			Member *pMem = (Member *) pGroup->GetNext( POS );
			if (pMem->Type() == PLAYER) {
				Player *pPlayer = (Player *) pMem;
				pPlayer->control_player = 0;
			}
		}
		//pMainFrame->traveller->control_player = 0;
	}
	Object *pObj = (Object *) m_GroupTree.m_pChosenObject;
	if ( pObj != NULL && pObj->Type() == PLAYER ) {
		Player *player = (Player *) pObj;
		pMainFrame->traveller = player;
		player->control_player = -1;
		player->actively_searching = 1;
		pMainFrame->m_ptMap = player->pos;
		pMainFrame->Load(); // reset background map
	} else {
		AfxMessageBox( CString("Selection not recognized.") );
		pMainFrame->traveller = NULL;
	}
	
	if (pMainFrame->traveller == NULL) m_PlayerLinked.SetWindowText( CString("None") );
	else m_PlayerLinked.SetWindowText( pMainFrame->traveller->GetSpecialName() );
	
}

void CGroupTree::OnReset() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (pMainFrame->traveller == NULL) return;
	Group *pGroup = pMainFrame->traveller->Parent;
	POSITION POS = pGroup->GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = (Member *) pGroup->GetNext( POS );
		if (pMem->Type() == PLAYER) {
			Player *pPlayer = (Player *) pMem;
			pPlayer->control_player = 0;
		}
	}
	//pMainFrame->traveller->control_player = 0;
	pMainFrame->traveller->actively_searching = 0;
	pMainFrame->traveller = NULL;
	m_PlayerLinked.SetWindowText( CString("None") );
	
}

void CGroupTree::OnAddPlayer() 
{
	// modify player
	if (m_pRuntimeClass == NULL) {
		AfxMessageBox( "Select Player Type" );
		return;
	}

	// which group to expand in
	Group *pGroup = m_pGroup;
	Object *m_pObj = (Object *) m_GroupTree.m_pChosenObject;
	if ( m_pObj != NULL ) {
		if (m_pObj->Type() == GROUP) {
			pGroup = (Group *) m_pObj;
		}
	}

	Player *pFirstPlayer = (Player *) m_pRuntimeClass->CreateObject();
	app_assert( pFirstPlayer->IsKindOf( m_pRuntimeClass ) );

	pFirstPlayer->pos = m_ptInsert;

	int iOK = pFirstPlayer->OnProperties();
	if (!iOK) delete pFirstPlayer;
	else { // add to MainFrame List
		if (m_bInsertIntoMap) pFirstPlayer->AddToPlayerArray( pFirstPlayer->m_iPlayerNum );
		pFirstPlayer->m_bRandomEncounter = m_pGroup->m_bRandomEncounter;
		pGroup->AddMember( pFirstPlayer );

		for (int i=1; i<m_iNumberOfPlayers; i++) {
			Player *pPlayer = (Player *) m_pRuntimeClass->CreateObject();
			app_assert( pPlayer->IsKindOf( m_pRuntimeClass ) );
			*pPlayer = *pFirstPlayer;
			if (m_bInsertIntoMap) pPlayer->AddToPlayerArray();
			pPlayer->m_bRandomEncounter = m_pGroup->m_bRandomEncounter;
			pGroup->AddMember( pPlayer );
		}
	}

	// reinitialize list
	m_GroupTree.DeleteAllItems();
	m_GroupTree.Initialize( m_pGroup->member );
}

void CGroupTree::OnDelete() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	Object *m_pObj = (Object *) m_GroupTree.m_pChosenObject;
	if ( m_pObj != NULL ) {
		// delete group or player
		if (m_pObj->Type() == PLAYER) {
			Player *pPlayer = (Player *) m_pObj;
			if (pPlayer->m_pHolder != NULL) {
				pMainFrame->map_master->Remove( pPlayer->m_pHolder->pos, pPlayer->m_pHolder );
				delete pPlayer->m_pHolder;
			}
		}
		m_pGroup->RemoveMember( (Member *) m_pObj );
		// if its a group, we should be careful about children... later
		delete m_pObj;
		m_GroupTree.m_pChosenObject = NULL;
	} 

	// reinitialize list
	m_GroupTree.DeleteAllItems();
	m_GroupTree.Initialize( m_pGroup->member );

	
}


void CGroupTree::OnDeleteAll() 
{
	if ( AfxMessageBox( "Sure you want to delete all Groups?", MB_YESNO ) == IDNO ) return;

	// shouldn't have to do this first part, but if we got here, its probably due
	// to some software error making life difficult
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	int iGroupSize = pMainFrame->GroupArray.GetSize();
	for (int i=1; i<iGroupSize; i++) {
		Group *pGroup = (Group *) pMainFrame->GroupArray[i];
		if (pGroup != NULL) {
			delete pGroup;
		}
	}

	pMainFrame->AllGroups->Delete_Entries();
	pMainFrame->traveller = NULL;

	if (iGroupSize > 1) pMainFrame->GroupArray.RemoveAt( 1, iGroupSize - 1);

	// reinitialize list
	m_GroupTree.DeleteAllItems();
	m_GroupTree.Initialize( m_pGroup->member );
}

void CGroupTree::OnSelchangePlayerType() 
{
	// set m_PlayerType string
	int which = m_PlayerType.GetCurSel();
	if (which != LB_ERR ) {
		m_pRuntimeClass = (CRuntimeClass *) m_PlayerType.GetItemDataPtr( which );
	} else m_pRuntimeClass = NULL;
}


void CGroupTree::OnChangeNumberOfPlayers() 
{
	UpdateData( TRUE );
}

void CGroupTree::OnSelchangedGrouptree(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	
	*pResult = 0;
}


void CGroupTree::OnDeleteRandom() 
{
	if ( AfxMessageBox( "Sure you want to delete Randoms?", MB_YESNO ) == IDNO ) return;

	// shouldn't have to do this first part, but if we got here, its probably due
	// to some software error making life difficult
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	pMainFrame->RandomEncounters->Delete_Entries();
	if (pMainFrame->m_pRandomPlayerNums!= NULL) delete pMainFrame->m_pRandomPlayerNums;
	pMainFrame->m_pRandomPlayerNums = new UnusedNumbers( 1000, -1, FALSE ); // generate random encounter numbers

	// reinitialize list
	m_GroupTree.DeleteAllItems();
	m_GroupTree.Initialize( m_pGroup->member );
}
