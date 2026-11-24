// CreateCharacter.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "CreateCharacter.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCreateCharacter dialog


CCreateCharacter::CCreateCharacter(CWnd* pParent /*=NULL*/)
	: CDialog(CCreateCharacter::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCreateCharacter)
	m_iBonus = 0;
	m_szDogName = _T("");
	m_iDex = 0;
	m_iInt = 0;
	m_szName = _T("");
	m_iStr = 0;
	//}}AFX_DATA_INIT
	m_iStrMin = 50;
	m_iStrMax = 60;
	m_iDexMin = 50;
	m_iDexMax = 60;
	m_iIntMin = 50;
	m_iIntMax = 60;
}


void CCreateCharacter::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCreateCharacter)
	DDX_Text(pDX, IDC_BONUS, m_iBonus);
	DDX_Text(pDX, IDC_DOG_NAME, m_szDogName);
	DDV_MaxChars(pDX, m_szDogName, 20);
	DDX_Text(pDX, IDC_DEX, m_iDex);
	DDX_Text(pDX, IDC_INT, m_iInt);
	DDX_Text(pDX, IDC_NAME, m_szName);
	DDV_MaxChars(pDX, m_szName, 20);
	DDX_Text(pDX, IDC_STR, m_iStr);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCreateCharacter, CDialog)
	//{{AFX_MSG_MAP(CCreateCharacter)
	ON_BN_CLICKED(IDC_M1, OnM1)
	ON_BN_CLICKED(IDC_M2, OnM2)
	ON_BN_CLICKED(IDC_M3, OnM3)
	ON_BN_CLICKED(IDC_P1, OnP1)
	ON_BN_CLICKED(IDC_P2, OnP2)
	ON_BN_CLICKED(IDC_P3, OnP3)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCreateCharacter message handlers


BOOL CCreateCharacter::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	UpdateButtons();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CCreateCharacter::OnM1() 
{
	UpdateData( TRUE );
	m_iStr--;
	m_iBonus++;
	UpdateData( FALSE );
	UpdateButtons();
}

void CCreateCharacter::OnM2() 
{
	UpdateData( TRUE );
	m_iDex--;
	m_iBonus++;
	UpdateData( FALSE );
	UpdateButtons();
}

void CCreateCharacter::OnM3() 
{
	UpdateData( TRUE );
	m_iInt--;
	m_iBonus++;
	UpdateData( FALSE );
	UpdateButtons();
}

void CCreateCharacter::OnP1() 
{
	UpdateData( TRUE );
	m_iStr++;
	m_iBonus--;
	UpdateData( FALSE );
	UpdateButtons();
}

void CCreateCharacter::OnP2() 
{
	UpdateData( TRUE );
	m_iDex++;
	m_iBonus--;
	UpdateData( FALSE );
	UpdateButtons();
}

void CCreateCharacter::OnP3() 
{
	UpdateData( TRUE );
	m_iInt++;
	m_iBonus--;
	UpdateData( FALSE );
	UpdateButtons();
}

void CCreateCharacter::UpdateButtons() 
{
	if (m_iStr > m_iStrMin) GetDlgItem( IDC_M1 )->EnableWindow( TRUE );
	else GetDlgItem( IDC_M1 )->EnableWindow( FALSE );
	if (m_iStr >= m_iStrMax) GetDlgItem( IDC_P1 )->EnableWindow( FALSE );
	else GetDlgItem( IDC_P1 )->EnableWindow( TRUE );

	if (m_iDex > m_iDexMin) GetDlgItem( IDC_M2 )->EnableWindow( TRUE );
	else GetDlgItem( IDC_M2 )->EnableWindow( FALSE );
	if (m_iDex >= m_iDexMax) GetDlgItem( IDC_P2 )->EnableWindow( FALSE );
	else GetDlgItem( IDC_P2 )->EnableWindow( TRUE );

	if (m_iInt > m_iIntMin) GetDlgItem( IDC_M3 )->EnableWindow( TRUE );
	else GetDlgItem( IDC_M3 )->EnableWindow( FALSE );
	if (m_iInt >= m_iIntMax) GetDlgItem( IDC_P3 )->EnableWindow( FALSE );
	else GetDlgItem( IDC_P3 )->EnableWindow( TRUE );

	if (m_iBonus <= 0) {
		GetDlgItem( IDC_P1 )->EnableWindow( FALSE );
		GetDlgItem( IDC_P2 )->EnableWindow( FALSE );
		GetDlgItem( IDC_P3 )->EnableWindow( FALSE );
	}

}
