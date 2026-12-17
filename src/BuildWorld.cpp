// BuildWorld.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "BuildWorld.h"
#include "Object.h"
#include "MainFrm.h"
#include "Globals.h"
#include "map.h"
#include "MapCell.h"
#include "land.h"
#include "ModifyLand.h"
#include "World.h"
#include "Walls.h"
#include "Group.h"
#include "GroupTree.h"
#include "Player.h"
#include "StoreList.h"
#include "Teleport.h"
#include "EventListDialog.h"
#include "KeyList.h"
#include "TimeOfDayDlg.h"
#include "TimeOfDay.h"
#include "Globals.h"
#include "DMouse.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CBuildWorld dialog


CBuildWorld::CBuildWorld(CWnd* pParent /*=NULL*/)
	: CMainFrmDialog(CBuildWorld::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBuildWorld)
	m_bBuildMode = FALSE;
	//}}AFX_DATA_INIT
}


void CBuildWorld::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBuildWorld)
	DDX_Control(pDX, IDC_LIST_CHOICE, m_ListChoice);
	DDX_Control(pDX, IDC_WALL_MATERIAL, m_WallMaterial);
	DDX_Control(pDX, IDC_LABEL_CELLS, m_LabelCells);
	DDX_Control(pDX, IDC_ADD_PLAYER, m_AddPlayer);
	DDX_Control(pDX, IDC_WORLD, m_World);
	DDX_Control(pDX, IDC_NEW_LAND, m_NewLand);
	DDX_Control(pDX, IDC_PARTLIST, m_PartList);
	DDX_Check(pDX, IDC_BUILD_MODE, m_bBuildMode);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CBuildWorld, CDialog)
	//{{AFX_MSG_MAP(CBuildWorld)
	ON_BN_CLICKED(IDC_ADD_PEGS, OnAddPegs)
	ON_BN_CLICKED(IDC_ADD_PLAYER, OnAddPlayer)
	ON_BN_CLICKED(IDC_NEW_LAND, OnNewLand)
	ON_BN_CLICKED(IDC_WORLD, OnWorld)
	ON_CBN_SELCHANGE(IDC_LABEL_CELLS, OnSelchangeLabelCells)
	ON_CBN_SELCHANGE(IDC_WALL_MATERIAL, OnSelchangeWallMaterial)
	ON_BN_CLICKED(IDC_NEW_STORE, OnNewStore)
	ON_CBN_SELCHANGE(IDC_LIST_CHOICE, OnSelchangeListChoice)
	ON_BN_CLICKED(IDC_ADD_EVENT, OnAddEvent)
	ON_BN_CLICKED(IDC_TELEPORT, OnTeleport)
	ON_BN_CLICKED(IDC_PARSE_MESSAGE_FILE, OnParseMessageFile)
	ON_BN_CLICKED(IDC_KEYS, OnKeys)
	ON_BN_CLICKED(IDC_BUILD_MODE, OnBuildMode)
	ON_BN_CLICKED(IDC_TIME, OnTime)
	ON_WM_MOUSEMOVE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBuildWorld message handlers

extern CObList weaponlist, armourlist, FurnitureList, scenerylist, MagicList, TrapList, MiscList;

extern void MakeWeaponList();
extern void MakeArmourList();
extern void MakeFurnitureList();
extern void MakeSceneryList();
extern void MakeMagicList();
extern void MakeTrapList();
extern void MakeMiscList();

BOOL CBuildWorld::OnInitDialog() 
{
	m_NewLand.AutoLoad( IDC_NEW_LAND, this );
	m_World.AutoLoad( IDC_WORLD, this );
	m_AddPlayer.AutoLoad( IDC_ADD_PLAYER, this );

	CDialog::OnInitDialog();
	
	unsigned int access = 0x0; // no removes or additions
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CRect rcList;
	m_PartList.ShowWindow( SW_SHOW );
	m_PartList.GetWindowRect( rcList );
	int iSaveLoad = pMainFrame->m_bMajorLoad;
	pMainFrame->m_bMajorLoad = 0;
	MakeSceneryList();
	pMainFrame->m_bMajorLoad = iSaveLoad;

	m_PartList.InitialEntries( &scenerylist, access );
	rcList = CRect( 0, 0, 200, 200 );
	//m_PartList.SetBackground( CDDListBox::ScrollBackground.m_pDDSurface, rcList );

	m_LabelCells.SetCurSel( GetMapMaster()->label_cells );
	// remaster: the Build Mode box shows the mode the editor opens in
	m_bBuildMode = pMainFrame->build_mode != 0;
	UpdateData( FALSE );
	m_ListChoice.SetCurSel( 0 );
	m_WallMaterial.SetCurSel( 0 );
		
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CBuildWorld::OnAddPegs() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// must center around position first
	pMainFrame->Load();
	MapMaster *map_master = pMainFrame->map_master;

	int iWhich = m_WallMaterial.GetCurSel();
	if (iWhich == CB_ERR) { // really shouldn't be able to get here
		AfxMessageBox( "Which Image is Selected???" );
		return; 
	}

	for (int j=map_master->ybot; j<=map_master->ytop; j++) {
		// get bottom and top in x direction
		int xi = j - map_master->ybot;
		for (int i=map_master->xbot[xi]; i<=map_master->xtop[xi]; i++) {
			ObjectHolder *pOH = NULL;
			if ( (pOH=map_master->cellarray[i][j].IsWallType( SIDE )) != NULL ) {
				int iWhich = m_WallMaterial.GetCurSel();
				if (iWhich != CB_ERR) {
					Wall *pWall = (Wall *) pOH->ob;
					pWall->SetMaterial( iWhich );
				}
				// put one on in this cell and cell below
				Peg *pPeg = new PegBrick();
				pPeg->SetMaterial( iWhich );
				CPoint p = pOH->pos;
				if ( pMainFrame->AddBuildingPiece( pPeg, p ) == NULL) delete pPeg;
				pPeg = new PegBrick();
				pPeg->SetMaterial( iWhich );
				p += CPoint( 0, CELLY );
				if ( pMainFrame->AddBuildingPiece( pPeg, p ) == NULL) delete pPeg;
			}
			if ((pOH=map_master->cellarray[i][j].IsWallType( FRONT )) != NULL ) {
				int iWhich = m_WallMaterial.GetCurSel();
				if (iWhich != CB_ERR) {
					Wall *pWall = (Wall *) pOH->ob;
					pWall->SetMaterial( iWhich );
				}
				Peg *pPeg = new PegBrick();
				pPeg->SetMaterial( iWhich );
				CPoint p = pOH->pos;
				if ( pMainFrame->AddBuildingPiece( pPeg, p ) == NULL) delete pPeg;
				pPeg = new PegBrick();
				pPeg->SetMaterial( iWhich );
				p += CPoint( CELLX, 0 );
				if ( pMainFrame->AddBuildingPiece( pPeg, p ) == NULL) delete pPeg;
			}
			if ((pOH=map_master->cellarray[i][j].IsWallType( PEG )) != NULL ) {
				int iWhich = m_WallMaterial.GetCurSel();
				if (iWhich != CB_ERR) {
					Wall *pWall = (Wall *) pOH->ob;
					pWall->SetMaterial( iWhich );
				}
			}
		}
	}
	
}

void CBuildWorld::OnAddPlayer() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CGroupTree dlg( pMainFrame->AllGroups );
	dlg.m_ptInsert = pMainFrame->m_ptMap;
	//dlg.Title = CString( "Select Player" );

	//Invoke the dialog box
	if (dlg.DoModal() == IDOK) {
	} 

}

void CBuildWorld::OnNewLand() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CModifyLand dlg( pMainFrame->map_master->land_graph );

	dlg.DoModal();
}

void CBuildWorld::OnWorld() 
{
	CWorld dlg;

	dlg.DoModal();

}

void CBuildWorld::OnSelchangeLabelCells() 
{
	int iWhich = m_LabelCells.GetCurSel();
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	
	if (iWhich != CB_ERR) pMainFrame->map_master->label_cells = iWhich;
}

void CBuildWorld::OnSelchangeWallMaterial() 
{
	int iWhich = m_WallMaterial.GetCurSel();
	if (iWhich != CB_ERR) {
		POSITION pos = scenerylist.GetHeadPosition();
		while (pos != NULL) {
			Object *pObj = (Object *) scenerylist.GetNext( pos );
			if (pObj->Type() == WALL) {
				Wall *pWall = (Wall *) pObj;
				pWall->SetMaterial( iWhich );
			}
		}
	}
}

void CBuildWorld::OnNewStore() 
{
	CStoreList dlg;

	dlg.DoModal();
	
}

void CBuildWorld::OnSelchangeListChoice() 
{
	int iWhich = m_ListChoice.GetCurSel();
	if (iWhich != CB_ERR) {
		CObList *pList = NULL;
		if (iWhich == 0) GetDlgItem( IDC_WALL_MATERIAL )->EnableWindow( TRUE );
		else GetDlgItem( IDC_WALL_MATERIAL )->EnableWindow( FALSE );
		switch( iWhich ) {

		case 0: 
			MakeSceneryList();
			pList = &scenerylist;
			break;
		case 1:
			MakeTrapList();
			pList = &TrapList;
			break;
		case 2:
			MakeWeaponList();
			pList = &weaponlist;
			break;
		case 3:
			MakeArmourList();
			pList = &armourlist;
			break;
		case 4:
			MakeMagicList();
			pList = &MagicList;
			break;
		case 5:
			MakeMiscList();
			pList = &MiscList;
			break;
		case 6:
			MakeFurnitureList();
			pList = &FurnitureList;
			break;
		}

		if (pList != NULL) {
			// check for normal dialog control first 
			CWnd *pWndControl = GetDlgItem( IDC_PARTLIST );
			if (pWndControl != NULL) { // detach it
				pWndControl->UnsubclassWindow();
			}
				
			m_PartList.SubclassDlgItem( IDC_PARTLIST, this );
			unsigned int access = 0x0; // no removes or additions
			m_PartList.InitialEntries( pList, access );
		}
	}
	
}


void CBuildWorld::OnAddEvent() 
{
	CEventListDialog dlg;
	dlg.DoModal();
	/*
	CPropertySheet propsheet;
	CEventAttack pageFirst; // derived from CPropertyPage

	propsheet.AddPage(&pageFirst);

	if (propsheet.DoModal() == IDOK)
	{
	}
	*/
}

void CBuildWorld::OnTeleport() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->traveller!=NULL) {
		AfxMessageBox("Cannot be linked to Player for now.");
		return;
	}

	CTeleport dlg;
	dlg.m_OldXCell = pMainFrame->map_master->cell.x;
	dlg.m_OldYCell = pMainFrame->map_master->cell.y;

	if (dlg.DoModal() == IDOK) {
		CPoint ptNew( dlg.m_NewXCell*CELLX+CELLXHALF, dlg.m_NewYCell*CELLY+CELLYHALF );
		pMainFrame->m_ptMap = ptNew;
		pMainFrame->Load();
	}
}

void CBuildWorld::OnParseMessageFile() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->ParseMessageFile();	
}

void CBuildWorld::OnKeys() 
{
	CKeyList dlg;
	dlg.DoModal();
}

void CBuildWorld::OnBuildMode() 
{
	UpdateData( TRUE );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->build_mode = m_bBuildMode;
}

void CBuildWorld::OnTime() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CTimeOfDayDlg dlg;
	dlg.m_iHour = pMainFrame->m_pTimeOfDay->m_iHour;
	dlg.m_iMinute = pMainFrame->m_pTimeOfDay->m_iMinute;
	if (dlg.DoModal() == IDOK) {
		pMainFrame->m_pTimeOfDay->m_iHour = dlg.m_iHour;
		dlg.m_iMinute = (dlg.m_iMinute / 5) * 5;
		pMainFrame->m_pTimeOfDay->m_iMinute = dlg.m_iMinute;
		pMainFrame->m_pTimeOfDay->MakeString();
	}
		
}

// remaster: F12 closes the editor from its own window too
BOOL CBuildWorld::PreTranslateMessage( MSG *pMsg )
{
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_F12) {
		AfxGetMainWnd()->PostMessage( WM_COMMAND, ID_BUILD );
		return TRUE;
	}
	return CMainFrmDialog::PreTranslateMessage( pMsg );
}

void CBuildWorld::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (GetMouse()->m_bActive) {
		GetMouse()->m_bActive = 0;
		GetMouse()->SyncAcquire( 1 );
		TRACE( "Normal Mouse\n" );
	}
	
	else CDialog::OnMouseMove(nFlags, point);
}
