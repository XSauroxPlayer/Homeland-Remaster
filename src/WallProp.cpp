// WallProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "WallProp.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWallProp property page

IMPLEMENT_DYNCREATE(CWallProp, CPropertyPage)

CWallProp::CWallProp() : CPropertyPage(CWallProp::IDD)
{
	//{{AFX_DATA_INIT(CWallProp)
	m_iStoreNumber = 0;
	m_iIllusion = 0;
	m_iNoDoor = -1;
	//}}AFX_DATA_INIT
}

CWallProp::~CWallProp()
{
}

void CWallProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWallProp)
	DDX_Control(pDX, IDC_KEY_DESC, m_KeyList);
	DDX_Control(pDX, IDC_WALL_MATERIAL, m_WallMaterial);
	DDX_Text(pDX, IDC_STORE_NUMBER, m_iStoreNumber);
	DDX_Check(pDX, IDC_ILLUSION, m_iIllusion);
	DDX_Check(pDX, IDC_SECRET, m_iSecret);
	DDX_Radio(pDX, IDC_NODOOR, m_iNoDoor);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWallProp, CPropertyPage)
	//{{AFX_MSG_MAP(CWallProp)
	ON_CBN_SELCHANGE(IDC_WALL_MATERIAL, OnSelchangeWallMaterial)
	ON_BN_CLICKED(IDC_NEW_KEY, OnNewKey)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWallProp message handlers

BOOL CWallProp::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// figure out which controls are disabled
	if (m_iLockable < 0) {  // not ever lockable
		GetDlgItem( IDC_NODOOR )->EnableWindow( FALSE );
		GetDlgItem( IDC_OPEN )->EnableWindow( FALSE );
		GetDlgItem( IDC_CLOSED )->EnableWindow( FALSE );
		GetDlgItem( IDC_LOCKED )->EnableWindow( FALSE );
		GetDlgItem( IDC_ILLUSION )->EnableWindow( TRUE );
		GetDlgItem( IDC_SECRET )->EnableWindow( FALSE );
	} else {
		GetDlgItem( IDC_ILLUSION )->EnableWindow( FALSE );
		GetDlgItem( IDC_STORE_NUMBER )->EnableWindow( FALSE );
		GetDlgItem( IDC_SECRET )->EnableWindow( TRUE );
	}

	GetKeys();
	
	m_WallMaterial.SetCurSel( m_iMaterial );
	UpdateData( FALSE );
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

#include "Keys.h" // for keys... should make a Keys.h

void CWallProp::GetKeys() {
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
			//POS = NULL;
		}
	}

	m_KeyList.SetCurSel( iFound );
	UpdateData( FALSE );
}
	

void CWallProp::OnOK() 
{
	UpdateData( TRUE );

	int iWhich = m_KeyList.GetCurSel();
	if (iWhich != CB_ERR) {
		KeyStorage *pKey = (KeyStorage *) m_KeyList.GetItemDataPtr( iWhich );
		m_iKeyNum = pKey->m_iKeyNum;
	} else m_iKeyNum = 0;

	CDialog::OnOK();
}


void CWallProp::OnSelchangeWallMaterial() 
{
	int iWhich = m_WallMaterial.GetCurSel();
	if (iWhich != CB_ERR) {
		m_iMaterial = iWhich;
	}
}

#include "KeyList.h"

void CWallProp::OnNewKey() 
{
	CKeyList dlg;
	dlg.DoModal();
	GetKeys();
}
