// ModifyLand.cpp : implementation file
//

#include "stdafx.h"
#include <direct.h>
#include "Homeland.h"
#include "Object.h"
#include "MainFrm.h"
#include "ModifyLand.h"
#include "MoveLand.h"
#include "map.h"
#include "Land.h"
#include "Member.h"
#include "CreateDungeon.h"
#include "ModifyWorld.h"
#include "LightSourceDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CModifyLand dialog


CModifyLand::CModifyLand(LandGraph *lg, CWnd* pParent /*=NULL*/)
	: CDialog(CModifyLand::IDD, pParent)
{
	//{{AFX_DATA_INIT(CModifyLand)
	//}}AFX_DATA_INIT
	land_graph = lg;
}


void CModifyLand::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CModifyLand)
	DDX_Control(pDX, IDC_AVAILABLELAND, m_landchoices);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CModifyLand, CDialog)
	//{{AFX_MSG_MAP(CModifyLand)
	ON_LBN_DBLCLK(IDC_AVAILABLELAND, OnDblclkAvailableland)
	ON_BN_CLICKED(IDC_DELETE_LAND, OnDeleteLand)
	ON_BN_CLICKED(IDC_ADD_FROM_FILE, OnAddFromFile)
	ON_BN_CLICKED(IDC_MOVE_LAND, OnMoveLand)
	ON_BN_CLICKED(IDC_ADD_BITMAP_LAND, OnAddBitmapLand)
	ON_BN_CLICKED(IDC_ADD_WALLS_FROM_FILE, OnAddWallsFromFile)
	ON_BN_CLICKED(IDC_CREATE_DUNGEON, OnCreateDungeon)
	ON_BN_CLICKED(IDC_LIGHT, OnLight)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CModifyLand message handlers

void GetChildren( LandGraph *lg, CModifyLand &dlg ) {

	if (lg == NULL) return;

	int which = dlg.m_landchoices.AddString( lg->land_info->name ); 
	dlg.m_landchoices.SetItemDataPtr( which, lg->land_info );
	POSITION pos = lg->children.GetHeadPosition();
	for (; pos!=NULL; lg->children.GetNext( pos ) ) {
		LandGraph *lgchild = (LandGraph *) lg->children.GetAt( pos );
		GetChildren( lgchild, dlg );
	}
}

BOOL CModifyLand::OnInitDialog()
{
	VERIFY(m_landchoices.SubclassDlgItem(IDC_AVAILABLELAND, this));

	// add items to list
	GetChildren( land_graph, *this );

	// subclass the control
	CDialog::OnInitDialog();

	return TRUE;
}

void CModifyLand::OnDblclkAvailableland() 
{
	OnMoveLand();
}

void CModifyLand::OnOK() 
{
	/*
	int selection = m_landchoices.GetCurSel();
	if (selection != LB_ERR) {
		land_info = (LandInfo *) m_landchoices.GetItemDataPtr( selection );
		CDialog::OnOK();
	}
	else AfxMessageBox( CString("Nothing Selected") );
	*/
	CDialog::OnOK();
}

void CModifyLand::OnDeleteLand() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	int selection = m_landchoices.GetCurSel();
	if (selection != LB_ERR) {
		land_info = (LandInfo *) m_landchoices.GetItemDataPtr( selection );
		land_graph->Remove( land_info, pMainFrame->map_master );
		m_landchoices.DeleteString( selection );
		pMainFrame->Load();
	}
	else AfxMessageBox( CString("Nothing Selected") );
	
}

void CModifyLand::OnMoveLand() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();


	int selection = m_landchoices.GetCurSel();
	if (selection != LB_ERR) {
		SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );
		land_info = (LandInfo *) m_landchoices.GetItemDataPtr( selection );
		CString szFileName = land_info->filename;	
		if (land_info == land_graph->land_info) {
			//AfxMessageBox( "One Man Cannot Change the World" );
			CModifyWorld dlg;
			Land *land = land_info->land;
			dlg.m_szName = land->special_name;
			dlg.m_iXSize = land->BoundingBox.right;
			dlg.m_iYSize = land->BoundingBox.bottom;
			dlg.m_iBackgroundImage = land->image_type;

			if (dlg.DoModal()==IDOK) {
				land->special_name = dlg.m_szName;
				land->BoundingBox = CRect( 0, 0, dlg.m_iXSize, dlg.m_iYSize );
				land->image_type = dlg.m_iBackgroundImage;
				pMainFrame->Load();
			}
			return;
		}


		land_graph->Remove( land_info, pMainFrame->map_master );
		pMainFrame->Load();

		CFile desc_file( szFileName, CFile::modeRead );
		CArchive ar( &desc_file, CArchive::load );
		Land *land;
		ar >> land;
		ar.Close();
		desc_file.Close();

		/*
		if (land->LType() == BASE_LAND) {
			AfxMessageBox( CString("WORLD cannot be moved") );
			return;
		}
		*/

		// move land
		CMoveLand dlg;
		dlg.m_XPos = land->pTopLeft.x;
		dlg.m_YPos = land->pTopLeft.y;
		dlg.m_Name = land->GetSpecialName();
		dlg.m_szTitle = CString("Move/Rename Land");
		dlg.m_bSetTitle = TRUE;
		dlg.m_pLand = land;
		dlg.m_iSongCombat = land->m_iSongCombat;
		dlg.m_iSongExploring = land->m_iSongExploring;
		dlg.m_iLandType = land->m_iLandType;

		int newx = dlg.m_XPos;
		int newy = dlg.m_YPos;

		if (dlg.DoModal() == IDOK) {
			newx = dlg.m_XPos;
			newy = dlg.m_YPos;
			land->special_name = dlg.m_Name;
			land->m_iSongCombat = dlg.m_iSongCombat;
			land->m_iSongExploring = dlg.m_iSongExploring;
			land->m_iLandType = dlg.m_iLandType;
		}

		land->InitRandomEncounters();


		// move items over to wherever
		//if (newx != land->pTopLeft.x && newy != land->pTopLeft.y)
		MoveLandInfo( land, newx, newy, szFileName );

		pMainFrame->Load();

	}
	else AfxMessageBox( CString("Nothing Selected") );
	
}


void CModifyLand::OnAddBitmapLand() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	
	CMoveLand dlg;
	dlg.m_XPos = pMainFrame->map_master->cell.x;
	dlg.m_YPos = pMainFrame->map_master->cell.y;
	dlg.m_szTitle = CString("Bitmap-Land Name and Position");
	dlg.m_bSetTitle = TRUE;
	dlg.m_iLandType = Land::NONE;

	//Invoke the dialog box
	if (dlg.DoModal() == IDOK) {

		// try to save data
		CString ext = _T("lnd");
		CString name = dlg.m_Name;
		CString szFilter = CString("Land Files (*.lnd) | *.lnd;*.lnd ||");

		CFileDialog save_dlg(FALSE, ext, name, 
			OFN_HIDEREADONLY | OFN_LONGNAMES | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST, 
			szFilter, NULL );
		if (save_dlg.DoModal() == IDOK) {

			// get land info
			Land *land = new Land();
			land->special_name = dlg.m_Name;
			land->pTopLeft.x = dlg.m_XPos;
			land->pTopLeft.y = dlg.m_YPos;
			land->m_iLandType = dlg.m_iLandType;
			if ( land->SetBitmapMapping() ) {
				land->CalculateArea( pMainFrame->map_master );
				CString filename = save_dlg.GetFileName();

				pMainFrame->AddLand( land, filename );
				m_landchoices.ResetContent();
				GetChildren( land_graph, *this );
			} else {
				AfxMessageBox( "Add Bitmapped Land Cancelled" );
				delete land;
			}
		} else {
			AfxMessageBox( "Add Bitmapped Land Cancelled" );
		}
	}
	
}

extern void CopyAFile( const CString &from, const CString &to );

void CModifyLand::MoveLandInfo( Land *land, const int &newx, const int &newy,
							   CString &szFileName ) {
	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (newx != land->pTopLeft.x || newy != land->pTopLeft.y) {
		// move items over to wherever
		MapMaster *map_master = pMainFrame->map_master;
		CPoint offset = map_master->CellOffset( 
			land->pTopLeft,
			CPoint( newx, newy) );
		land->pTopLeft = CPoint( newx, newy );
		CObList &part = land->part;
		POSITION pos = part.GetHeadPosition();
		while (pos != NULL) {
			ObjectHolder *oh = (ObjectHolder *) part.GetNext( pos );
			oh->pos = oh->pos + CPoint( CELLX * offset.x, CELLY * offset.y );
			if (oh->pos.x < 0 ) oh->pos.x += map_master->worldx;
			if (oh->pos.x > map_master->worldx) oh->pos.x -= map_master->worldx;
			if (oh->pos.y < 0 ) oh->pos.y += map_master->worldy;
			if (oh->pos.y > map_master->worldy) oh->pos.y -= map_master->worldy;
			ObjectType ot = oh->Type();
			if (ot == MEMBER || ot == GROUP || ot == PLAYER) {
				Member *m = (Member *) (*oh)();
				m->pos = oh->pos;
			} 
 		}
	}

	land->CalculateArea( pMainFrame->map_master );
	pMainFrame->AddLand( land, szFileName );

	m_landchoices.ResetContent();
	GetChildren( land_graph, *this );
	SetCursor( LoadCursor( NULL, IDC_ARROW ) );
}

void CModifyLand::OnAddFromFile() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	CMoveLand dlg;
	dlg.m_XPos = pMainFrame->map_master->cell.x;
	dlg.m_YPos = pMainFrame->map_master->cell.y;
	dlg.m_iLandType = Land::NONE;

	//Invoke the dialog box
	if (dlg.DoModal() == IDOK) {
		int newx = dlg.m_XPos;
		int newy = dlg.m_YPos;
		chdir( pMainFrame->base_dir + pMainFrame->GetDirectory( 0 ) );

		CString filename = CString( "" );
		CString ext = _T("lnd");
		CString szFilter = CString("Land Files (*.lnd) | *.lnd;*.lnd ||");

		CFileDialog load_dlg(TRUE, ext, filename, 
			OFN_HIDEREADONLY | OFN_LONGNAMES | OFN_PATHMUSTEXIST, 
			szFilter, NULL );
		if (load_dlg.DoModal() == IDOK) {
			filename = load_dlg.GetFileName();

			// copy that file over to temp directory
			CString fullfilename = load_dlg.GetPathName();
			//fullfilename = fullfilename.Left( fullfilename.GetLength() - filename.GetLength() );
			CopyAFile( fullfilename, pMainFrame->base_dir + pMainFrame->temp_dir + filename);

			CFile desc_file( filename, CFile::modeRead );
			CArchive ar( &desc_file, CArchive::load );
			Land *land;
			ar >> land;
			land->m_iLandType = dlg.m_iLandType;
			ar.Close();
			desc_file.Close();

			// move items over to wherever
			MoveLandInfo( land, newx, newy, filename );
		} else {
			AfxMessageBox( "Load Cancelled" );
		}
	}

	chdir( pMainFrame->base_dir + pMainFrame->temp_dir );

}


void CModifyLand::OnAddWallsFromFile() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	
	CMoveLand dlg;
	dlg.m_XPos = pMainFrame->map_master->cell.x;
	dlg.m_YPos = pMainFrame->map_master->cell.y;
	dlg.m_bSetTitle = TRUE;
	dlg.m_szTitle = CString("Add Walls from File");
	dlg.m_bSetName = FALSE;
	dlg.m_iLandType = Land::NONE;

	//Invoke the dialog box
	if (dlg.DoModal() == IDOK) {
		int newx = dlg.m_XPos;
		int newy = dlg.m_YPos;

		chdir( pMainFrame->base_dir + pMainFrame->GetDirectory( 0 ) );

		CString filename = CString( "" );
		CString ext = _T("lnd");
		CString szFilter = CString("Land Files (*.lnd) | *.lnd;*.lnd ||");

		CFileDialog load_dlg(TRUE, ext, filename, 
			OFN_HIDEREADONLY | OFN_LONGNAMES | OFN_PATHMUSTEXIST, 
			szFilter, NULL );
		if (load_dlg.DoModal() == IDOK) {
			filename = load_dlg.GetFileName();

			// copy that file over to temp directory
			CString fullfilename = load_dlg.GetPathName();
			//fullfilename = fullfilename.Left( fullfilename.GetLength() - filename.GetLength() );
			CopyAFile( fullfilename, pMainFrame->base_dir + pMainFrame->temp_dir + filename);

			CFile desc_file( filename, CFile::modeRead );
			CArchive ar( &desc_file, CArchive::load );
			Land *land;
			ar >> land;
			land->m_iLandType = dlg.m_iLandType;
			ar.Close();
			desc_file.Close();

			// move items over to wherever
			MapMaster *map_master = pMainFrame->map_master;
			CPoint offset = map_master->CellOffset( 
				land->pTopLeft,
				CPoint( newx, newy) );
			CObList &part = land->part;
			POSITION pos2, pos = part.GetHeadPosition();
			while ((pos2=pos) != NULL) {
				ObjectHolder *oh = (ObjectHolder *) part.GetNext( pos );
				oh->pos = oh->pos + CPoint( CELLX * offset.x, CELLY * offset.y );
				if (oh->pos.x < 0 ) oh->pos.x += map_master->worldx;
				if (oh->pos.x > map_master->worldx) oh->pos.x -= map_master->worldx;
				if (oh->pos.y < 0 ) oh->pos.y += map_master->worldy;
				if (oh->pos.y > map_master->worldy) oh->pos.y -= map_master->worldy;
				CObList Ignore;
				int sucessful_add = pMainFrame->map_master->Insert( oh->pos, oh, Ignore );
				if (sucessful_add) {
					part.RemoveAt( pos2 );
				} 
			}

			// now delete it
			delete land;
		} else {
			AfxMessageBox( "Load Cancelled" );
		}
	}

	chdir( pMainFrame->base_dir + pMainFrame->temp_dir );

	
}

void CModifyLand::OnCreateDungeon() 
{
	CCreateDungeon dlg;
	dlg.m_iXSize = 200;
	dlg.m_iYSize = 100;
	dlg.m_szName = CString("Dungeon");

	dlg.DoModal();  // dlg takes care of generating and saving dungeon
	
}

void CModifyLand::OnLight() 
{
	CLightSourceDlg dlg;

	int iSel = m_landchoices.GetCurSel();
	if (iSel == LB_ERR) {
		AfxMessageBox("No Land Selected");
		return;
	}

	LandInfo *pLandInfo = (LandInfo *) m_landchoices.GetItemDataPtr( iSel );
	Land *pLand = pLandInfo->land;
	if (pLand == NULL) {
		DDMessageBox("Land not loaded... get nearer.");
		return;
	}
	dlg.m_iLightSource = pLand->m_iLightSource;
	dlg.m_iLevel = pLand->m_iLightLevel;

	if (dlg.DoModal() == IDOK) {
		pLand->m_iLightSource = dlg.m_iLightSource;
		pLand->m_iLightLevel = dlg.m_iLevel;
	}
	
}
