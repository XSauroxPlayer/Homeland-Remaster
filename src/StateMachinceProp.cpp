// StateMachinceProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "StateMachinceProp.h"
#include "MainFrm.h"
#include "globals.h"
#include "Keys.h"
#include "AddKey.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// StateMachinceProp property page

IMPLEMENT_DYNCREATE(StateMachinceProp, CPropertyPage)

StateMachinceProp::StateMachinceProp() : CPropertyPage(StateMachinceProp::IDD)
{
	//{{AFX_DATA_INIT(StateMachinceProp)
	m_szKeyDesc = _T("");
	m_iKeyNum = 0;
	m_iResetSignal = 0;
	m_iState = 0;
	m_iState1 = 0;
	m_iState2 = 0;
	m_iState3 = 0;
	m_iState4 = 0;
	m_iState5 = 0;
	m_iResetKey = 0;
	m_szResetKeyDesc = _T("");
	//}}AFX_DATA_INIT
}

StateMachinceProp::~StateMachinceProp()
{
}

void StateMachinceProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(StateMachinceProp)
	DDX_Text(pDX, IDC_KEY_DESC, m_szKeyDesc);
	DDX_Text(pDX, IDC_KEY_NUMBER, m_iKeyNum);
	DDX_Text(pDX, IDC_RESET_SIGNAL, m_iResetSignal);
	DDX_Text(pDX, IDC_STATE, m_iState);
	DDX_Text(pDX, IDC_STATE1, m_iState1);
	DDX_Text(pDX, IDC_STATE2, m_iState2);
	DDX_Text(pDX, IDC_STATE3, m_iState3);
	DDX_Text(pDX, IDC_STATE4, m_iState4);
	DDX_Text(pDX, IDC_STATE5, m_iState5);
	DDX_Text(pDX, IDC_RESET_KEY, m_iResetKey);
	DDX_Text(pDX, IDC_RESET_KEY_DESC, m_szResetKeyDesc);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(StateMachinceProp, CPropertyPage)
	//{{AFX_MSG_MAP(StateMachinceProp)
	ON_BN_CLICKED(IDC_NEW_KEY, OnNewKey)
	ON_EN_CHANGE(IDC_KEY_NUMBER, OnChangeKeyNumber)
	ON_EN_CHANGE(IDC_RESET_KEY, OnChangeResetKey)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// StateMachinceProp message handlers

BOOL StateMachinceProp::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// grab key description
	OnChangeKeyNumber();
	OnChangeResetKey();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void StateMachinceProp::OnNewKey() 
{
	CMainFrame *pMainFrame = GetMainFrame();
	
	KeyStorage *pKeyStorage;

	pKeyStorage = new KeyStorage();
	CAddKey dlg;

	dlg.m_KeyNum = m_iKeyNum;
	dlg.DoModal();

	m_szKeyDesc = dlg.m_KeyDesc;
	pKeyStorage->m_iKeyNum = m_iKeyNum;
	pKeyStorage->m_szDesc = m_szKeyDesc;
	pMainFrame->m_KeyList.AddHead( pKeyStorage );
	UpdateData( FALSE );
	
}

void StateMachinceProp::OnChangeKeyNumber() 
{
	UpdateData( TRUE );
	if (m_iKeyNum == -1) return; // got to be zero or greater

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	
	KeyStorage *pFoundKey = NULL, *pKeyStorage;
	//CObArray &KeyArray = pMainFrame->KeyArray;
	//if ( m_iKeyNum < KeyArray.GetSize()) pFoundKey = (KeyStorage *) KeyArray[m_iKeyNum];
	POSITION POS = pMainFrame->m_KeyList.GetHeadPosition();
	while (POS != NULL) {
		KeyStorage *pKeyStorage = (KeyStorage *) pMainFrame->m_KeyList.GetNext( POS );
		if (m_iKeyNum == pKeyStorage->m_iKeyNum) {
			POS = NULL;
			pFoundKey = pKeyStorage;
		}
	}

	if (pFoundKey == NULL) { // no match
		pKeyStorage = new KeyStorage();
		CAddKey dlg;

		dlg.m_KeyNum = m_iKeyNum;
		dlg.DoModal();

		m_szKeyDesc = dlg.m_KeyDesc;
		pKeyStorage->m_iKeyNum = m_iKeyNum;
		pKeyStorage->m_szDesc = m_szKeyDesc;
		pMainFrame->m_KeyList.AddHead( pKeyStorage );
	} else { //match
		m_szKeyDesc = pFoundKey->m_szDesc;
	}
	UpdateData( FALSE );
	
}


void StateMachinceProp::OnChangeResetKey() 
{
	UpdateData( TRUE );
	if (m_iResetKey == -1) return; // got to be zero or greater

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	
	KeyStorage *pFoundKey = NULL, *pKeyStorage;
	//CObArray &KeyArray = pMainFrame->KeyArray;
	//if ( m_iKeyNum < KeyArray.GetSize()) pFoundKey = (KeyStorage *) KeyArray[m_iKeyNum];
	POSITION POS = pMainFrame->m_KeyList.GetHeadPosition();
	while (POS != NULL) {
		KeyStorage *pKeyStorage = (KeyStorage *) pMainFrame->m_KeyList.GetNext( POS );
		if (m_iResetKey == pKeyStorage->m_iKeyNum) {
			POS = NULL;
			pFoundKey = pKeyStorage;
		}
	}

	if (pFoundKey == NULL) { // no match
		pKeyStorage = new KeyStorage();
		CAddKey dlg;

		dlg.m_KeyNum = m_iResetKey;
		dlg.DoModal();

		m_szKeyDesc = dlg.m_KeyDesc;
		pKeyStorage->m_iKeyNum = m_iKeyNum;
		pKeyStorage->m_szDesc = m_szResetKeyDesc;
		pMainFrame->m_KeyList.AddHead( pKeyStorage );
	} else { //match
		m_szResetKeyDesc = pFoundKey->m_szDesc;
	}
	UpdateData( FALSE );
	
}
