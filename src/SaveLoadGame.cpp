// SaveLoadGame.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "SaveLoadGame.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSaveLoadGame dialog


CSaveLoadGame::CSaveLoadGame(const int &s, const int &ws, saved_struct sg[10], CWnd* pParent /*=NULL*/)
	: CDialog(CSaveLoadGame::IDD, pParent)
{
	save = s;
	if (save) Title = CString("Save Game");
	else Title = CString("Load Game");
	saved_games = sg;
	selected = ws;
	//{{AFX_DATA_INIT(CSaveLoadGame)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CSaveLoadGame::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSaveLoadGame)
	DDX_Control(pDX, IDC_EDIT1, m_Description);
	DDX_Control(pDX, IDC_GAME9, m_Game9);
	DDX_Control(pDX, IDC_GAME8, m_Game8);
	DDX_Control(pDX, IDC_GAME7, m_Game7);
	DDX_Control(pDX, IDC_GAME6, m_Game6);
	DDX_Control(pDX, IDC_GAME5, m_Game5);
	DDX_Control(pDX, IDC_GAME4, m_Game4);
	DDX_Control(pDX, IDC_GAME3, m_Game3);
	DDX_Control(pDX, IDC_GAME2, m_Game2);
	DDX_Control(pDX, IDC_GAME10, m_Game10);
	DDX_Control(pDX, IDC_GAME1, m_Game1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSaveLoadGame, CDialog)
	//{{AFX_MSG_MAP(CSaveLoadGame)
	ON_BN_CLICKED(IDC_GAME1, OnGame1)
	ON_BN_CLICKED(IDC_GAME10, OnGame10)
	ON_BN_CLICKED(IDC_GAME2, OnGame2)
	ON_BN_CLICKED(IDC_GAME3, OnGame3)
	ON_BN_CLICKED(IDC_GAME4, OnGame4)
	ON_BN_CLICKED(IDC_GAME5, OnGame5)
	ON_BN_CLICKED(IDC_GAME6, OnGame6)
	ON_BN_CLICKED(IDC_GAME7, OnGame7)
	ON_BN_CLICKED(IDC_GAME8, OnGame8)
	ON_BN_CLICKED(IDC_GAME9, OnGame9)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSaveLoadGame message handlers

BOOL CSaveLoadGame::OnInitDialog()
{
	SetWindowText( Title );
	BOOL ret = CDialog::OnInitDialog();
	m_Description.SetReadOnly( TRUE );

	SetGame( selected );
	
	return ret;
}

void CSaveLoadGame::SetGame( const int &which ) {
	if (selected > -1 ) saved_games[ selected ].saved = 0;
	for (int i=0; i<10; i++) {
		if ( i == which ) saved_games[ which ].saved = 1;
		else saved_games[i].saved = 0;
	}
	m_Description.SetWindowText( saved_games[ which ].description );
	selected = which;
	if (save) m_Description.SetReadOnly( FALSE );
	SetChecks();
}

void CSaveLoadGame::SetChecks() {
	m_Game1.SetCheck( saved_games[0].saved );
	m_Game2.SetCheck( saved_games[1].saved );
	m_Game3.SetCheck( saved_games[2].saved );
	m_Game4.SetCheck( saved_games[3].saved );
	m_Game5.SetCheck( saved_games[4].saved );
	m_Game6.SetCheck( saved_games[5].saved );
	m_Game7.SetCheck( saved_games[6].saved );
	m_Game8.SetCheck( saved_games[7].saved );
	m_Game9.SetCheck( saved_games[8].saved );
	m_Game10.SetCheck( saved_games[9].saved );
}

void CSaveLoadGame::OnOK() 
{
	m_Description.GetWindowText( m_SavedDescription );	
	CDialog::OnOK();
}

void CSaveLoadGame::OnGame1() 
{
	SetGame( 0 );
}

void CSaveLoadGame::OnGame2() 
{
	SetGame( 1 );
}

void CSaveLoadGame::OnGame3() 
{
	SetGame( 2 );
}

void CSaveLoadGame::OnGame4() 
{
	SetGame( 3 );
}

void CSaveLoadGame::OnGame5() 
{
	SetGame( 4 );
}

void CSaveLoadGame::OnGame6() 
{
	SetGame( 5 );
}

void CSaveLoadGame::OnGame7() 
{
	SetGame( 6 );
}

void CSaveLoadGame::OnGame8() 
{
	SetGame( 7 );
}

void CSaveLoadGame::OnGame9() 
{
	SetGame( 8 );
}

void CSaveLoadGame::OnGame10() 
{
	SetGame( 9 );
}

