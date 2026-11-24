// HumanColor.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "HumanColor.h"
#include "randlist.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHumanColor property page

IMPLEMENT_DYNCREATE(CHumanColor, CPropertyPage)

CHumanColor::CHumanColor() : CPropertyPage(CHumanColor::IDD)
{
	//{{AFX_DATA_INIT(CHumanColor)
	m_iHairBlue = 0;
	m_iHairGreen = 0;
	m_iHairRed = 0;
	m_iPantsBlue = 0;
	m_iPantsGreen = 0;
	m_iPantsRed = 0;
	m_iShirtBlue = 0;
	m_iShirtGreen = 0;
	m_iShirtRed = 0;
	//}}AFX_DATA_INIT
}

CHumanColor::~CHumanColor()
{
}

void CHumanColor::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHumanColor)
	DDX_Text(pDX, IDC_HAIR_BLUE, m_iHairBlue);
	DDX_Text(pDX, IDC_HAIR_GREEN, m_iHairGreen);
	DDX_Text(pDX, IDC_HAIR_RED, m_iHairRed);
	DDX_Text(pDX, IDC_PANTS_BLUE, m_iPantsBlue);
	DDX_Text(pDX, IDC_PANTS_GREEN, m_iPantsGreen);
	DDX_Text(pDX, IDC_PANTS_RED, m_iPantsRed);
	DDX_Text(pDX, IDC_SHIRT_BLUE, m_iShirtBlue);
	DDX_Text(pDX, IDC_SHIRT_GREEN, m_iShirtGreen);
	DDX_Text(pDX, IDC_SHIRT_RED, m_iShirtRed);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHumanColor, CPropertyPage)
	//{{AFX_MSG_MAP(CHumanColor)
	ON_BN_CLICKED(IDC_HAIR_BLACK, OnHairBlack)
	ON_BN_CLICKED(IDC_HAIR_BLOND, OnHairBlond)
	ON_BN_CLICKED(IDC_HAIR_BROWN, OnHairBrown)
	ON_BN_CLICKED(IDC_PANTS_BLACK, OnPantsBlack)
	ON_BN_CLICKED(IDC_PANTS_BROWN, OnPantsBrown)
	ON_BN_CLICKED(IDC_HAIR_COLOR_RED, OnHairRed)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHumanColor message handlers

void CHumanColor::OnHairBlack() 
{
	CRand rand;
	rand.Seed( );
	UpdateData( TRUE );
	m_iHairRed = rand.Eval( 4 );
	m_iHairGreen = rand.Eval( 4 );
	m_iHairBlue = rand.Eval( 4 );
	// black
	m_iHairRed -= 16;
	m_iHairGreen -= 16;
	m_iHairBlue -= 16;
	UpdateData( FALSE );
}

void CHumanColor::OnHairBlond() 
{
	CRand rand;
	rand.Seed( );
	UpdateData( TRUE );
	m_iHairRed = rand.Eval( 4 );
	m_iHairGreen = rand.Eval( 4 );
	m_iHairBlue = rand.Eval( 4 );
	// blond
	m_iHairRed -= 0;
	m_iHairGreen -= 0;
	m_iHairBlue -= 7;
	UpdateData( FALSE );
}

void CHumanColor::OnHairBrown() 
{
	CRand rand;
	rand.Seed( );
	UpdateData( TRUE );
	m_iHairRed = rand.Eval( 4 );
	m_iHairGreen = rand.Eval( 4 );
	m_iHairBlue = rand.Eval( 4 );

	// brown
	m_iHairRed -= 10;
	m_iHairGreen -= 10;
	m_iHairBlue -= 10;
	UpdateData( FALSE );
}

void CHumanColor::OnHairRed() 
{
	CRand rand;
	rand.Seed( );
	UpdateData( TRUE );
	m_iHairRed = rand.Eval( 4 );
	m_iHairGreen = rand.Eval( 4 );
	m_iHairBlue = rand.Eval( 4 );
	// red
	m_iHairRed -= 0;
	m_iHairGreen -= 11;
	m_iHairBlue -= 11;
	UpdateData( FALSE );
}

void CHumanColor::OnPantsBlack() 
{
	CRand rand;
	rand.Seed( );
	UpdateData( TRUE );
	m_iPantsRed = -5 + rand.Eval( 5 );
	m_iPantsGreen = -5 + rand.Eval( 5 );
	m_iPantsBlue = -5 + rand.Eval( 5 );
	UpdateData( FALSE );
}

void CHumanColor::OnPantsBrown() 
{
	CRand rand;
	rand.Seed( );
	UpdateData( TRUE );
	m_iPantsRed = -3 + rand.Eval( 5 );
	m_iPantsGreen = -3 + rand.Eval( 5 );
	m_iPantsBlue = -3 + rand.Eval( 5 );
	UpdateData( FALSE );
}

