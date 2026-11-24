// PlayerPropertyPageBuild2.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "PlayerPropertyPageBuild2.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageBuild2 property page

IMPLEMENT_DYNCREATE(CPlayerPropertyPageBuild2, CPropertyPage)

CPlayerPropertyPageBuild2::CPlayerPropertyPageBuild2() : CPropertyPage(CPlayerPropertyPageBuild2::IDD)
{
	//{{AFX_DATA_INIT(CPlayerPropertyPageBuild2)
	m_szFileName = _T("");
	m_iExternal = 0;
	//}}AFX_DATA_INIT
	m_iChatImageNum = IDB_CHAT_DEFAULT;
}

CPlayerPropertyPageBuild2::~CPlayerPropertyPageBuild2()
{
}

void CPlayerPropertyPageBuild2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPlayerPropertyPageBuild2)
	DDX_Control(pDX, IDC_CHAT_NAMES, m_ChatNames);
	DDX_Text(pDX, IDC_FILENAME, m_szFileName);
	DDX_Radio(pDX, IDC_INTERNAL, m_iExternal);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPlayerPropertyPageBuild2, CPropertyPage)
	//{{AFX_MSG_MAP(CPlayerPropertyPageBuild2)
	ON_BN_CLICKED(IDC_INTERNAL, OnInternal)
	ON_BN_CLICKED(IDC_FILE, OnFile)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageBuild2 message handlers

BOOL CPlayerPropertyPageBuild2::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	int iWhich, iSet;
	iWhich = m_ChatNames.AddString("Default Image");
	m_ChatNames.SetItemData( iWhich, IDB_CHAT_DEFAULT );
	if (m_iChatImageNum == (int) m_ChatNames.GetItemData( iWhich )) iSet = iWhich;
	iWhich = m_ChatNames.AddString("Tavish");
	m_ChatNames.SetItemData( iWhich, IDB_CHAT_TAVISH );
	if (m_iChatImageNum == (int) m_ChatNames.GetItemData( iWhich )) iSet = iWhich;
	iWhich = m_ChatNames.AddString("Gharry");
	m_ChatNames.SetItemData( iWhich, IDB_CHAT_GHARRY );
	if (m_iChatImageNum == (int) m_ChatNames.GetItemData( iWhich )) iSet = iWhich;
	iWhich = m_ChatNames.AddString("Tobe");
	m_ChatNames.SetItemData( iWhich, IDB_CHAT_TOBE );
	if (m_iChatImageNum == (int) m_ChatNames.GetItemData( iWhich )) iSet = iWhich;

	m_ChatNames.SetCurSel( iSet );

	if (m_iExternal) OnFile();
	else OnInternal();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPlayerPropertyPageBuild2::OnKillActive() 
{
	UpdateData( TRUE );
	int iWhich = m_ChatNames.GetCurSel();
	if (iWhich != CB_ERR) {
		m_iChatImageNum = m_ChatNames.GetItemData( iWhich );
	}
	
	return CPropertyPage::OnKillActive();
}

void CPlayerPropertyPageBuild2::OnInternal() 
{
	GetDlgItem( IDC_CHAT_NAMES )->EnableWindow( TRUE );
	GetDlgItem( IDC_FILENAME )->EnableWindow( FALSE );
	m_szFileName = CString("");
	m_iExternal = 0;
	UpdateData( FALSE );
}

void CPlayerPropertyPageBuild2::OnFile() 
{
	GetDlgItem( IDC_CHAT_NAMES )->EnableWindow( FALSE );
	GetDlgItem( IDC_FILENAME )->EnableWindow( TRUE );
	m_iExternal = 1;
	UpdateData( FALSE );
}
