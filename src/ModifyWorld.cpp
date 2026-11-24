// ModifyWorld.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "ModifyWorld.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CModifyWorld dialog


CModifyWorld::CModifyWorld(CWnd* pParent /*=NULL*/)
	: CDialog(CModifyWorld::IDD, pParent)
{
	//{{AFX_DATA_INIT(CModifyWorld)
	m_iYSize = 0;
	m_szName = _T("");
	m_iXSize = 0;
	//}}AFX_DATA_INIT
}


void CModifyWorld::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CModifyWorld)
	DDX_Control(pDX, IDC_BACKGROUND_IMAGE, m_BackgroundImage);
	DDX_Text(pDX, IDC_YSIZE, m_iYSize);
	DDX_Text(pDX, IDC_NAME, m_szName);
	DDX_Text(pDX, IDC_XSize, m_iXSize);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CModifyWorld, CDialog)
	//{{AFX_MSG_MAP(CModifyWorld)
	ON_CBN_SELCHANGE(IDC_BACKGROUND_IMAGE, OnSelchangeBackgroundImage)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CModifyWorld message handlers

void CModifyWorld::OnSelchangeBackgroundImage() 
{
	int iWhich = m_BackgroundImage.GetCurSel();
	if (iWhich != LB_ERR) m_iBackgroundImage = iWhich;
}

BOOL CModifyWorld::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_BackgroundImage.SetCurSel( m_iBackgroundImage );
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
