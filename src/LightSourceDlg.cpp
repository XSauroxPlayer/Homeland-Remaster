// LightSourceDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "LightSourceDlg.h"

#define MCX_CheckRadioButton

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLightSourceDlg dialog


CLightSourceDlg::CLightSourceDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLightSourceDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLightSourceDlg)
	m_iLevel = 0;
	//}}AFX_DATA_INIT
	m_iLightSource = 0;
}


void CLightSourceDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLightSourceDlg)
	DDX_Text(pDX, IDC_LEVEL_AMT, m_iLevel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLightSourceDlg, CDialog)
	//{{AFX_MSG_MAP(CLightSourceDlg)
	ON_BN_CLICKED(IDC_LEVEL, OnLevel)
	ON_BN_CLICKED(IDC_SUNLIGHT, OnSunlight)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLightSourceDlg message handlers

BOOL CLightSourceDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CheckRadioButton( IDC_LEVEL, IDC_SUNLIGHT, IDC_LEVEL + m_iLightSource );
	if (m_iLightSource == 0) OnLevel(); // to set enbles
	else OnSunlight();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLightSourceDlg::OnLevel() 
{
	GetDlgItem( IDC_STATIC_LEVEL )->EnableWindow( TRUE );
	GetDlgItem( IDC_LEVEL_AMT )->EnableWindow( TRUE );
}

void CLightSourceDlg::OnSunlight() 
{
	GetDlgItem( IDC_STATIC_LEVEL )->EnableWindow( FALSE );
	GetDlgItem( IDC_LEVEL_AMT )->EnableWindow( FALSE );
}


void CLightSourceDlg::OnOK() 
{
	m_iLightSource = GetCheckedRadioButton( IDC_LEVEL, IDC_SUNLIGHT ) - IDC_LEVEL;
	
	CDialog::OnOK();
}
