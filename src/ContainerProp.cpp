// ContainerProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "ContainerProp.h"
#include "Container.h"
#include "Items.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CContainerProp property page

IMPLEMENT_DYNCREATE(CContainerProp, CPropertyPage)

CContainerProp::CContainerProp() : CPropertyPage(CContainerProp::IDD), m_bBarrel( FALSE )
{
	//{{AFX_DATA_INIT(CContainerProp)
	m_bLocked = FALSE;
	m_bRainBarrel = FALSE;
	//}}AFX_DATA_INIT
}

CContainerProp::~CContainerProp()
{
}

void CContainerProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CContainerProp)
	DDX_Control(pDX, IDC_CHEST, m_Items);
	DDX_Check(pDX, IDC_LOCKED, m_bLocked);
	DDX_Check(pDX, IDC_RAIN, m_bRainBarrel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CContainerProp, CPropertyPage)
	//{{AFX_MSG_MAP(CContainerProp)
	ON_BN_CLICKED(IDC_DELETE, OnDelete)
	ON_BN_CLICKED(IDC_ADD, OnAdd)
	ON_LBN_DBLCLK(IDC_CHEST, OnDblclkChest)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CContainerProp message handlers

BOOL CContainerProp::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	POSITION POS = m_pContainer->GetItems().GetHeadPosition();
	while (POS != NULL) {
		Object *pObj = (Object *) m_pContainer->GetItems().GetNext( POS );
		if (pObj != NULL) {
			CString szName = pObj->GetSpecialName();
			int which = m_Items.AddString( szName );
			m_Items.SetItemDataPtr( which, pObj );
		}
	}

	if (!m_bBarrel) GetDlgItem( IDC_RAIN )->EnableWindow( FALSE );
	
	UpdateData( FALSE );
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CContainerProp::OnAdd() 
{
	CItems dlg;

	if (dlg.DoModal()==IDOK) {
		POSITION POS = dlg.m_ChosenItems.GetHeadPosition();
		while (POS != NULL) {
			Object *pObj = (Object *) dlg.m_ChosenItems.GetNext( POS );
			if (pObj != NULL) {
				Object* pNewObject = pObj->Duplicate();
				CString szName = pNewObject->GetSpecialName();
				int which = m_Items.AddString( szName );
				m_Items.SetItemDataPtr( which, pNewObject );
				m_pContainer->GetItems().AddHead( pNewObject );
			}
		}
	}
}

void CContainerProp::OnDelete() 
{
	int iWhich = m_Items.GetCurSel();
	if (iWhich != LB_ERR) {
		Object *pObj = (Object *) m_Items.GetItemData( iWhich );

		//CString szName = pObj->GetPriceName( m_iLength, 1.0 );
		//int which = m_ForSale.FindString( 0, szName );
		m_Items.DeleteString( iWhich );
		// remove from original list
		POSITION pos = m_pContainer->GetItems().Find( pObj );
		app_assert ( pos != NULL );
		m_pContainer->GetItems().RemoveAt( pos );
		delete pObj; 
	}
}

void CContainerProp::OnDblclkChest() 
{
	int iWhich = m_Items.GetCurSel();
	if (iWhich != LB_ERR) {
		Object *pObj = (Object *) m_Items.GetItemData( iWhich );
		pObj->Properties();
	}
}

