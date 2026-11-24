// MoveLand.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "Object.h"
#include "MoveLand.h"
#include "Land.h"
#include "Member.h"
#include "Group.h"
#include "GroupTree.h"
#include "Map.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMoveLand dialog


CMoveLand::CMoveLand(CWnd* pParent /*=NULL*/)
	: CDialog(CMoveLand::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMoveLand)
	m_YPos = 0;
	m_XPos = 0;
	m_iLandType = -1;
	//}}AFX_DATA_INIT
	m_bSetTitle = FALSE;
	m_bSetName = TRUE;
	m_Name = CString("");
	m_pLand = NULL;
}


void CMoveLand::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMoveLand)
	DDX_Control(pDX, IDC_SONG_COMBAT, m_CSongCombat);
	DDX_Control(pDX, IDC_SONG_EXPLORING, m_CSongExploring);
	DDX_Control(pDX, IDC_LIST_ENCOUNTER, m_ListEncounters);
	DDX_Control(pDX, IDC_NAME, m_NameControl);
	DDX_Text(pDX, IDC_YPOS, m_YPos);
	DDX_Text(pDX, IDC_XPOS, m_XPos);
	DDX_Radio(pDX, IDC_NONE, m_iLandType);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMoveLand, CDialog)
	//{{AFX_MSG_MAP(CMoveLand)
	ON_BN_CLICKED(IDC_ADD_ENCOUNTER, OnAddEncounter)
	ON_BN_CLICKED(IDC_DELETE_ENCOUNTER, OnDeleteEncounter)
	ON_LBN_DBLCLK(IDC_LIST_ENCOUNTER, OnDblclkListEncounter)
	ON_CBN_SELCHANGE(IDC_SONG_COMBAT, OnSelchangeSongCombat)
	ON_CBN_SELCHANGE(IDC_SONG_EXPLORING, OnSelchangeSongExploring)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMoveLand message handlers

BOOL CMoveLand::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	if (m_bSetTitle) SetWindowText( m_szTitle );
	if (!m_bSetName) m_NameControl.EnableWindow( FALSE );
	else m_NameControl.SetWindowText( m_Name );
		
	m_CSongCombat.SetCurSel( m_iSongCombat );
	m_CSongExploring.SetCurSel( m_iSongExploring );

	if (m_pLand != NULL) {
		GetDlgItem( IDC_ADD_ENCOUNTER )->EnableWindow( TRUE );
		GetDlgItem( IDC_DELETE_ENCOUNTER )->EnableWindow( TRUE );
		GetDlgItem( IDC_LIST_ENCOUNTER )->EnableWindow( TRUE );
		GetDlgItem( IDC_STATIC_RE )->EnableWindow( TRUE );
		unsigned int access = REMOVE_ON_XFER | CANNOT_MOVE; // no moves
		m_ListEncounters.InitialEntries( &m_pLand->m_RandomEncounters, access );
		GetDlgItem( IDC_SONG_COMBAT )->EnableWindow( TRUE );
		GetDlgItem( IDC_SONG_EXPLORING )->EnableWindow( TRUE );
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CMoveLand::OnOK() {
	if (m_bSetName) m_NameControl.GetWindowText( m_Name );

	CDialog::OnOK();
}

void CMoveLand::OnAddEncounter() 
{
	Group *pGroup = new Group();
	RandomEncounter *pRandEnctr = new RandomEncounter( pGroup, 0);
	pGroup->m_bRandomEncounter = TRUE;
	CGroupTree dlg( pGroup );

	dlg.m_bControlPlayer = FALSE;
	dlg.m_bInsertIntoMap = FALSE;
	dlg.DoModal();
	pRandEnctr->m_iTimeInterval = dlg.m_EncounterTime ;

	m_ListEncounters.Add( pRandEnctr );

}

void CMoveLand::OnDeleteEncounter() 
{
	int iWhich = m_ListEncounters.GetCurSel();
	if (iWhich != LB_ERR) {
		RandomEncounter *pRandEnctr = (RandomEncounter *) m_ListEncounters.GetItemData( iWhich );
		m_ListEncounters.Remove( pRandEnctr );
		delete pRandEnctr;
		unsigned int access = REMOVE_ON_XFER | CANNOT_MOVE; // no moves
		m_ListEncounters.InitialEntries( &m_pLand->m_RandomEncounters, access );
	}
}

void CMoveLand::OnDblclkListEncounter() 
{
	int iWhich = m_ListEncounters.GetCurSel();
	if (iWhich != LB_ERR) {
		RandomEncounter *pRandEnctr = (RandomEncounter *) m_ListEncounters.GetItemData( iWhich );
		CGroupTree dlg( pRandEnctr->m_pGroup );

		dlg.m_bControlPlayer = FALSE;
		dlg.m_bInsertIntoMap = FALSE;
		dlg.m_EncounterTime = pRandEnctr->m_iTimeInterval ;
		dlg.DoModal();
		pRandEnctr->m_iTimeInterval = dlg.m_EncounterTime ;
		unsigned int access = REMOVE_ON_XFER | CANNOT_MOVE; // no moves
		m_ListEncounters.InitialEntries( &m_pLand->m_RandomEncounters, access );
	}
}

void CMoveLand::OnSelchangeSongCombat() 
{
	int iWhich = m_CSongCombat.GetCurSel();
	if (iWhich != LB_ERR) m_iSongCombat = iWhich;
}

void CMoveLand::OnSelchangeSongExploring() 
{
	int iWhich = m_CSongExploring.GetCurSel();
	if (iWhich != LB_ERR) m_iSongExploring = iWhich;
}
