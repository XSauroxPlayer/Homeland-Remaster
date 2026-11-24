// LeverPropP.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "LeverProp.h"
#include "MainFrm.h"
#include "Globals.h"
#include "Object.h" // these two for Keys... need their own .h file
#include "Keys.h"
#include "AddKey.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLeverProp property page

IMPLEMENT_DYNCREATE(CLeverProp, CPropertyPage)

CLeverProp::CLeverProp() : CPropertyPage(CLeverProp::IDD)
{
	//{{AFX_DATA_INIT(CLeverProp)
	m_DownState = 0;
	m_KeyDesc = _T("");
	m_KeyNum = 0;
	m_UpState = 0;
	m_iJammed = FALSE;
	m_bJammedStr = FALSE;
	m_iUp = -1;
	m_iAccumulator = 0;
	//}}AFX_DATA_INIT
}

CLeverProp::~CLeverProp()
{
}

void CLeverProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLeverProp)
	DDX_Control(pDX, IDC_NEW_KEY, m_NewKey);
	DDX_Text(pDX, IDC_DOWN_STATE, m_DownState);
	DDX_Text(pDX, IDC_KEY_DESC, m_KeyDesc);
	DDX_Text(pDX, IDC_KEY_NUMBER, m_KeyNum);
	DDX_Text(pDX, IDC_UP_STATE, m_UpState);
	DDX_Text(pDX, IDC_ACCUMULATOR, m_iAccumulator);
	DDX_Check(pDX, IDC_JAMMED, m_iJammed);
	DDX_Check(pDX, IDC_JAMMED_STR, m_bJammedStr);
	DDX_Radio(pDX, IDC_UP, m_iUp);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLeverProp, CPropertyPage)
	//{{AFX_MSG_MAP(CLeverProp)
	ON_BN_CLICKED(IDC_NEW_KEY, OnNewKey)
	ON_EN_CHANGE(IDC_KEY_NUMBER, OnChangeKeyNumber)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLeverProp message handlers

BOOL CLeverProp::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// grab key description
	OnChangeKeyNumber();

	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CLeverProp::OnNewKey() 
{
	CMainFrame *pMainFrame = GetMainFrame();
	
	KeyStorage *pKeyStorage;

	pKeyStorage = new KeyStorage();
	CAddKey dlg;

	dlg.m_KeyNum = m_KeyNum;
	dlg.DoModal();

	m_KeyDesc = dlg.m_KeyDesc;
	pKeyStorage->m_iKeyNum = m_KeyNum;
	pKeyStorage->m_szDesc = m_KeyDesc;
	pMainFrame->m_KeyList.AddHead( pKeyStorage );
	UpdateData( FALSE );
	
}

void CLeverProp::OnChangeKeyNumber() 
{
	UpdateData( TRUE );
	if (m_KeyNum == -1) return; // got to be zero or greater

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
	} else { //match
		m_KeyDesc = pFoundKey->m_szDesc;
	}
	UpdateData( FALSE );
	
}

