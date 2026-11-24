// KeyProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "KeyProp.h"
#include "MainFrm.h"
#include "Object.h"  // these two for Keys... need their own .h file
#include "Keys.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CKeyProp property page

IMPLEMENT_DYNCREATE(CKeyProp, CPropertyPage)

CKeyProp::CKeyProp() : CPropertyPage(CKeyProp::IDD)
{
	//{{AFX_DATA_INIT(CKeyProp)
	m_KeyDesc = _T("");
	m_KeyNum = 0;
	m_szName = _T("");
	//}}AFX_DATA_INIT
}

CKeyProp::~CKeyProp()
{
}

void CKeyProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CKeyProp)
	DDX_Control(pDX, IDC_NEW_KEY, m_NewKey);
	DDX_Text(pDX, IDC_KEY_DESC, m_KeyDesc);
	DDX_Text(pDX, IDC_KEY_NUMBER, m_KeyNum);
	DDX_Text(pDX, IDC_NAME, m_szName);
	DDV_MaxChars(pDX, m_szName, 20);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CKeyProp, CPropertyPage)
	//{{AFX_MSG_MAP(CKeyProp)
	ON_BN_CLICKED(IDC_NEW_KEY, OnNewKey)
	ON_EN_CHANGE(IDC_KEY_NUMBER, OnChangeKeyNumber)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CKeyProp message handlers

BOOL CKeyProp::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// grab key description
	UpdateData( FALSE );
	OnChangeKeyNumber();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

#include "AddKey.h"

void CKeyProp::OnNewKey() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	
	KeyStorage *pKeyStorage;

	pKeyStorage = new KeyStorage();
	CAddKey dlg;

	dlg.m_KeyNum = m_KeyNum;
	dlg.DoModal();

	m_KeyDesc = dlg.m_KeyDesc;
	pKeyStorage->m_iKeyNum = m_KeyNum;
	pKeyStorage->m_szDesc = m_KeyDesc;
	pMainFrame->m_KeyList.AddHead( pKeyStorage );
	//KeyArray.Add( pKeyStorage );
	UpdateData( FALSE );
}

void CKeyProp::OnChangeKeyNumber() 
{
	UpdateData( TRUE ); // get m_KeyNum
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	
	KeyStorage *pFoundKey = NULL, *pKeyStorage;
	//CObArray &KeyArray = pMainFrame->KeyArray;
	//if ( m_KeyNum < KeyArray.GetSize()) pFoundKey = (KeyStorage *) KeyArray[m_KeyNum];
	POSITION POS = pMainFrame->m_KeyList.GetHeadPosition();
	while (POS != NULL) {
		KeyStorage *pKeyStorage = (KeyStorage *) pMainFrame->m_KeyList.GetNext( POS );
		if (m_KeyNum == pKeyStorage->m_iKeyNum) {
			POS = NULL;
			pFoundKey = pKeyStorage;
		}
	}

	if (pFoundKey == NULL) { // no match
		pKeyStorage = new KeyStorage();
		CAddKey dlg;

		dlg.m_KeyNum = m_KeyNum;
		dlg.DoModal();

		m_KeyDesc = dlg.m_KeyDesc;
		pKeyStorage->m_iKeyNum = m_KeyNum;
		pKeyStorage->m_szDesc = m_KeyDesc;
		pMainFrame->m_KeyList.AddHead( pKeyStorage );
		//KeyArray.Add( pKeyStorage );
	} else { //match
		m_KeyDesc = pFoundKey->m_szDesc;
	}
	UpdateData( FALSE );
}
