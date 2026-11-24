// StoreList.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "MainFrm.h"
#include "Object.h"
#include "StoreList.h"
#include "Store.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CStoreList dialog


CStoreList::CStoreList(CWnd* pParent /*=NULL*/)
	: CDialog(CStoreList::IDD, pParent)
{
	//{{AFX_DATA_INIT(CStoreList)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CStoreList::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStoreList)
	DDX_Control(pDX, IDC_AVAILABLE_STORES, m_Stores);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CStoreList, CDialog)
	//{{AFX_MSG_MAP(CStoreList)
	ON_BN_CLICKED(IDC_NEW_STORE, OnNewStore)
	ON_BN_CLICKED(IDC_DELETE_STORE, OnDeleteStore)
	ON_LBN_DBLCLK(IDC_AVAILABLE_STORES, OnDblclkAvailableStores)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStoreList message handlers

BOOL CStoreList::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	unsigned int access = REMOVE_ON_XFER | CANNOT_MOVE; // no moves
	m_Stores.InitialEntries( &pMainFrame->m_StoreList, access );
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CStoreList::OnNewStore() 
{
	CStore dlg;
	dlg.m_pStore = new Store();
	int iCnt = 0;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	POSITION pos = pMainFrame->m_StoreList.GetHeadPosition();
	while (pos != NULL) {
		pMainFrame->m_StoreList.GetNext( pos );
		iCnt++;
	}
	char name[80];
	sprintf(name, "Store %d", iCnt );
	dlg.m_pStore->special_name = CString( name );
	dlg.m_pStore->m_iStoreNum = iCnt;

	if (dlg.DoModal() == IDOK) {
		m_Stores.Add( dlg.m_pStore );
	} else delete dlg.m_pStore;
}


void CStoreList::OnDeleteStore() 
{
	int iWhich = m_Stores.GetCurSel();
	if (iWhich != LB_ERR) {
		Store *pStore = (Store *) m_Stores.GetItemData( iWhich );
		m_Stores.Remove( pStore );
		delete pStore;
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		unsigned int access = REMOVE_ON_XFER | CANNOT_MOVE; // no moves
		m_Stores.InitialEntries( &pMainFrame->m_StoreList, access );
	}
}

void CStoreList::OnDblclkAvailableStores() 
{
	int iWhich = m_Stores.GetCurSel();
	if (iWhich != LB_ERR) {
		Store *pStore = (Store *) m_Stores.GetItemData( iWhich );
		CStore dlg;
		dlg.m_pStore = pStore;

		dlg.DoModal();

		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		unsigned int access = REMOVE_ON_XFER | CANNOT_MOVE; // no moves
		m_Stores.InitialEntries( &pMainFrame->m_StoreList, access );
	}
}
