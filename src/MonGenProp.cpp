// MonGenProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "MonsterGenerator.h"
#include "MonGenProp.h"
#include "GroupTree.h"
#include "KeyList.h"
#include "MainFrm.h"
#include "AddKey.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMonGenProp property page

IMPLEMENT_DYNCREATE(CMonGenProp, CPropertyPage)

CMonGenProp::CMonGenProp() : CPropertyPage(CMonGenProp::IDD)
{
	//{{AFX_DATA_INIT(CMonGenProp)
	m_bResetTeleport = FALSE;
	m_iNormal = -1;
	m_iXTele = 0;
	m_iYTele = 0;
	m_iRelative = -1;
	m_dLevel = 0;
	//}}AFX_DATA_INIT
	m_pGen = NULL;
}

CMonGenProp::~CMonGenProp()
{
}

void CMonGenProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMonGenProp)
	DDX_Control(pDX, IDC_KEY_DESC, m_KeyList);
	DDX_Check(pDX, IDC_RESET_TELEPORT, m_bResetTeleport);
	DDX_Radio(pDX, IDC_NORMAL, m_iNormal);
	DDX_Text(pDX, IDC_X_TELE, m_iXTele);
	DDX_Text(pDX, IDC_Y_TELE, m_iYTele);
	DDX_Radio(pDX, IDC_RELATIVE, m_iRelative);
	DDX_Text(pDX, IDC_LEVEL, m_dLevel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMonGenProp, CPropertyPage)
	//{{AFX_MSG_MAP(CMonGenProp)
	ON_BN_CLICKED(IDC_PLAYERS, OnPlayers)
	ON_BN_CLICKED(IDC_NORMAL, OnNormal)
	ON_BN_CLICKED(IDC_RESETABLE, OnResetable)
	ON_BN_CLICKED(IDC_RESET_TELEPORT, OnResetTeleport)
	ON_BN_CLICKED(IDC_NEW_KEY, OnNewKey)
	ON_BN_CLICKED(IDC_ABSOLUTE, OnAbsolute)
	ON_BN_CLICKED(IDC_RELATIVE, OnRelative)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMonGenProp message handlers

void CMonGenProp::OnPlayers() 
{
	CGroupTree dlg( m_pGen->m_pGroup );

	dlg.m_bControlPlayer = FALSE;
	dlg.m_bInsertIntoMap = FALSE;
	dlg.DoModal();


}

void CMonGenProp::OnNormal() 
{
	UpdateData( TRUE );
	GetDlgItem( IDC_RESET_TELEPORT )->EnableWindow( FALSE );
	GetDlgItem( IDC_NEW_KEY )->EnableWindow( FALSE );
	GetDlgItem( IDC_KEY_DESC )->EnableWindow( FALSE );
	GetDlgItem( IDC_X_TELE )->EnableWindow( FALSE );
	GetDlgItem( IDC_Y_TELE )->EnableWindow( FALSE );
}

void CMonGenProp::OnResetable() 
{
	UpdateData( TRUE );
	GetDlgItem( IDC_RESET_TELEPORT )->EnableWindow( TRUE );
	GetDlgItem( IDC_NEW_KEY )->EnableWindow( TRUE );
	GetDlgItem( IDC_KEY_DESC )->EnableWindow( TRUE );
	if (m_bResetTeleport) {
		GetDlgItem( IDC_X_TELE )->EnableWindow( TRUE );
		GetDlgItem( IDC_Y_TELE )->EnableWindow( TRUE );
	} else {
		GetDlgItem( IDC_X_TELE )->EnableWindow( FALSE );
		GetDlgItem( IDC_Y_TELE )->EnableWindow( FALSE );
	}
}

void CMonGenProp::OnResetTeleport() 
{
	UpdateData( TRUE );
	if (m_bResetTeleport) {
		GetDlgItem( IDC_X_TELE )->EnableWindow( TRUE );
		GetDlgItem( IDC_Y_TELE )->EnableWindow( TRUE );
	} else {
		GetDlgItem( IDC_X_TELE )->EnableWindow( FALSE );
		GetDlgItem( IDC_Y_TELE )->EnableWindow( FALSE );
	}
}

void CMonGenProp::OnNewKey() 
{
	CKeyList dlg;
	dlg.DoModal();
}

BOOL CMonGenProp::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	if (m_iNormal==NORMAL) {
		OnNormal();
	} else if (m_iNormal==RESETABLE) {
		OnResetable();
	}

	if (m_iRelative == RELAT) {
		OnRelative();
	} else if (m_iRelative == ABSOL) {
		OnAbsolute();
	}

	// set up list of key numbers
	GetKeys();
	
	UpdateData( FALSE );

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CMonGenProp::GetKeys() {
	// set up list of key numbers
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CObList &KeyList = pMainFrame->m_KeyList;
	POSITION POS = KeyList.GetHeadPosition();
	int iFound = -1;
	while (POS != NULL) {
		KeyStorage *pKey = (KeyStorage *) KeyList.GetNext( POS );
		CString szKey;
		szKey.Format( "%d, %s", pKey->m_iKeyNum, pKey->m_szDesc );
		int which = m_KeyList.AddString( szKey );
		m_KeyList.SetItemDataPtr( which, pKey );
		if (pKey->m_iKeyNum == m_iKeyNum) {
			iFound = which;
			POS = NULL;
		}
	}

	m_KeyList.SetCurSel( iFound );
	UpdateData( FALSE );
}
	

void CMonGenProp::OnOK() 
{
	UpdateData( TRUE );

	int iWhich = m_KeyList.GetCurSel();
	if (iWhich != CB_ERR) {
		KeyStorage *pKey = (KeyStorage *) m_KeyList.GetItemDataPtr( iWhich );
		m_iKeyNum = pKey->m_iKeyNum;
	} else m_iKeyNum = 0;

	CDialog::OnOK();
}

void CMonGenProp::OnAbsolute() 
{
	GetDlgItem( IDC_LEVEL )->EnableWindow( TRUE );
}

void CMonGenProp::OnRelative() 
{
	GetDlgItem( IDC_LEVEL )->EnableWindow( FALSE );
}
