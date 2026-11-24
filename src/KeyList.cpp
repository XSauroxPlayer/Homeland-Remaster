// KeyList.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "KeyList.h"
#include "MainFrm.h"
#include "Object.h"
#include "Keys.h"
#include "AddKey.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CKeyList dialog


CKeyList::CKeyList(CWnd* pParent /*=NULL*/)
	: CDialog(CKeyList::IDD, pParent)
{
	//{{AFX_DATA_INIT(CKeyList)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CKeyList::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CKeyList)
	DDX_Control(pDX, IDC_AVAILABLE_KEYS, m_KeyList);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CKeyList, CDialog)
	//{{AFX_MSG_MAP(CKeyList)
	ON_BN_CLICKED(IDC_NEW_KEY, OnNewKey)
	ON_BN_CLICKED(IDC_DELETE_KEY, OnDeleteKey)
	ON_LBN_DBLCLK(IDC_AVAILABLE_KEYS, OnDblclkAvailableKeys)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CKeyList message handlers

BOOL CKeyList::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CObList &KeyList = pMainFrame->m_KeyList;

	POSITION POS = KeyList.GetHeadPosition();
	while (POS != NULL) {
		KeyStorage *pKey = (KeyStorage *) KeyList.GetNext( POS );
		CString szKey;
		szKey.Format( "%d, %s", pKey->m_iKeyNum, pKey->m_szDesc );
		int which = m_KeyList.AddString( szKey );
		m_KeyList.SetItemDataPtr( which, pKey );
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CKeyList::OnNewKey() 
{
	CAddKey dlg;
	dlg.DoModal();

	KeyStorage *pKey = new KeyStorage();
	pKey->m_iKeyNum = dlg.m_KeyNum;
	pKey->m_szDesc = dlg.m_KeyDesc;

	// add it to mainframe list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_KeyList.AddHead( pKey );

	// add it to screen list
	CString szKey;
	szKey.Format( "%d, %s", pKey->m_iKeyNum, pKey->m_szDesc );
	int which = m_KeyList.AddString( szKey );
	m_KeyList.SetItemDataPtr( which, pKey );
}

void CKeyList::OnDeleteKey() 
{
	int iWhich = m_KeyList.GetCurSel();
	if (iWhich != LB_ERR) {
		KeyStorage *pKey = (KeyStorage *) m_KeyList.GetItemData( iWhich );

		// remove key from listbox list
		m_KeyList.DeleteString( iWhich );

		// remove key from pMainFrame list
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		CObList &KeyList = pMainFrame->m_KeyList;
		POSITION POS = KeyList.Find( pKey );
		if (POS != NULL) KeyList.RemoveAt( POS );

		delete pKey;
	}
	
}


void CKeyList::OnDblclkAvailableKeys() 
{
	int iWhich = m_KeyList.GetCurSel();
	if (iWhich != LB_ERR) {
		KeyStorage *pKey = (KeyStorage *) m_KeyList.GetItemData( iWhich );
		CString szMsg;
		szMsg.Format("Should print a list of attachments for...\n %s \n ... but that is not yet implemented", 
			pKey->m_szDesc);
		AfxMessageBox( szMsg );
	}
}
