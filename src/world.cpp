// World.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "World.h"
#include "MainFrm.h"
#include "Object.h"
#include "Obj_hold.h"
#include "Map.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWorld dialog


CWorld::CWorld(CWnd* pParent /*=NULL*/)
	: CDialog(CWorld::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWorld)
	m_LoopFileName = _T("");
	m_TimeInc = 0;
	m_bNoLoadPlayers = FALSE;
	//}}AFX_DATA_INIT
}


void CWorld::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWorld)
	DDX_Control(pDX, IDC_TRAINING_LOOP, m_bTrainingLoop);
	DDX_Text(pDX, IDC_LOOP_FILE_NAME, m_LoopFileName);
	DDX_Text(pDX, IDC_TIME_INC, m_TimeInc);
	DDV_MinMaxInt(pDX, m_TimeInc, 0, 20000);
	DDX_Check(pDX, IDC_NO_LOAD_PLAYERS, m_bNoLoadPlayers);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWorld, CDialog)
	//{{AFX_MSG_MAP(CWorld)
	ON_BN_CLICKED(IDC_LOAD_WORLD, OnLoadWorld)
	ON_BN_CLICKED(IDC_SAVE_WORLD, OnSaveWorld)
	ON_BN_CLICKED(IDC_NEW_WORLD, OnNewWorld)
	ON_BN_CLICKED(IDC_TRAINING_LOOP, OnTrainingLoop)
	ON_EN_KILLFOCUS(IDC_TIME_INC, OnKillfocusTimeInc)
	ON_BN_CLICKED(IDC_CLEAR_KNOWN_WORLD, OnClearKnownWorld)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBuildOptions message handlers

BOOL CWorld::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	m_bNoLoadPlayers = pMainFrame->m_bNoLoadPlayers;
	UpdateData( FALSE );

	m_bLoop = pMainFrame->m_iTrainingLoop;
	m_bTrainingLoop.SetCheck( m_bLoop );
	m_LoopFileName = pMainFrame->open_file;

	m_TimeInc = pMainFrame->m_iDelTime;
	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CWorld::OnLoadWorld() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	UpdateData( TRUE );
	pMainFrame->m_bNoLoadPlayers = m_bNoLoadPlayers;
	pMainFrame->m_bLoadOverride = !m_bNoLoadPlayers;
	pMainFrame->OnFileLoadWorld();
}

void CWorld::OnSaveWorld() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	UpdateData( TRUE );
	pMainFrame->m_bNoLoadPlayers = m_bNoLoadPlayers;
	pMainFrame->m_bLoadOverride = !m_bNoLoadPlayers;
	pMainFrame->OnFileSaveWorld();
}

void CWorld::OnNewWorld() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	UpdateData( TRUE );
	pMainFrame->m_bNoLoadPlayers = m_bNoLoadPlayers;
	pMainFrame->m_bLoadOverride = !m_bNoLoadPlayers;
	pMainFrame->OnFileNew();
}

void CWorld::OnTrainingLoop() 
{
	m_bLoop = !m_bLoop;
	m_bTrainingLoop.SetCheck( m_bLoop );
}

void CWorld::OnOK() 
{
	UpdateData( TRUE );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_iTrainingLoop = m_bLoop;

	pMainFrame->m_iDelTime = m_TimeInc;

	CDialog::OnOK();
}

void CWorld::OnKillfocusTimeInc() 
{
	UpdateData( TRUE );
	
}

void CWorld::OnClearKnownWorld() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	BYTE **KnownWorld = pMainFrame->map_master->KnownWorld;
	int worldcellx = pMainFrame->map_master->worldcellx;
	int worldcelly = pMainFrame->map_master->worldcelly;

	// input KnownLand
	int iXSize = worldcellx / 8 + ((worldcellx%8) ? 1 : 0);
	for (int i=0; i<iXSize; i++) {
		for (int j=0; j<worldcelly; j++) {
			KnownWorld[i][j] = (BYTE) 0;
		}
	}
	
	GetDlgItem( IDC_CLEAR_KNOWN_WORLD )->EnableWindow( FALSE );
}
