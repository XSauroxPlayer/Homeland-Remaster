// NewWorld.cpp : implementation file
//

#include "stdafx.h"
#include <direct.h>
#include "Homeland.h"
#include "NewWorld.h"
#include "MainFrm.h"
#include "Globals.h"
#include "DMouse.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNewWorld dialog


CNewWorld::CNewWorld(CWnd* pParent /*=NULL*/)
	: CDialog(CNewWorld::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNewWorld)
	m_Path = _T("");
	m_bNoLoadPlayers = FALSE;
	m_szDefaultWorldName = _T("");
	//}}AFX_DATA_INIT
}


void CNewWorld::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNewWorld)
	DDX_Text(pDX, IDC_PATH, m_Path);
	DDX_Check(pDX, IDC_BUILD_MODE, m_bNoLoadPlayers);
	DDX_Text(pDX, IDC_DEFAULT_WORLD_NAME, m_szDefaultWorldName);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNewWorld, CDialog)
	//{{AFX_MSG_MAP(CNewWorld)
	ON_BN_CLICKED(IDC_DEFAULT_WORLD, OnDefaultWorld)
	ON_BN_CLICKED(IDC_NEW_WORLD, OnNewWorld)
	ON_BN_CLICKED(IDC_LOAD_WORLD, OnLoadWorld)
	ON_EN_KILLFOCUS(IDC_PATH, OnKillfocusPath)
	ON_WM_MOUSEMOVE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNewWorld message handlers

extern void PrintProps();

BOOL CNewWorld::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	SetDefID( IDC_DEFAULT_WORLD );
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	m_szDefaultWorldName = pMainFrame->open_file;
	UpdateData( FALSE );
	
	//PrintProps();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CNewWorld::OnDefaultWorld() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (!CheckPath()) return;
	pMainFrame->OnFileLoadGame( -1 );
	pMainFrame->SetPlayer( NULL );

	OnOK();
}

void CNewWorld::OnNewWorld() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (!CheckPath()) return;
	if (pMainFrame->OnFileNew() == IDOK) OnOK();
}

void CNewWorld::OnLoadWorld() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (!CheckPath()) return;
	if (pMainFrame->OnFileLoadWorld() == IDOK) OnOK();
}

int CNewWorld::CheckPath()
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	UpdateData( TRUE );

	int iLength = m_Path.GetLength();
	if ( chdir( m_Path ) == -1) {
		AfxMessageBox( "Invalid Path" );
		return 0;
	}

	CString strSection       = "SOFTWARE\\DragonLore\\Homeland";
	CString strStringItem    = "Path";
 
	HKEY hkey;
	RegOpenKeyEx( HKEY_LOCAL_MACHINE, strSection, 0, KEY_WRITE, &hkey );

	unsigned long vnum = m_Path.GetLength()+1;
	unsigned char *path = (unsigned char *) LPCTSTR( m_Path );
	RegSetValueEx( hkey, strStringItem, 0, REG_SZ, path, vnum );
	RegCloseKey( hkey );

	pMainFrame->base_dir = m_Path; // + CString( "\\" );;
	return 1;
}


void CNewWorld::OnKillfocusPath() 
{
	//CheckPath();
}


void CNewWorld::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (GetMouse()->m_bActive) {
		GetMouse()->m_bActive = 0;
		GetMouse()->SyncAcquire( 1 );
		TRACE( "Normal Mouse\n" );
	}
	
	else CDialog::OnMouseMove(nFlags, point);
}
