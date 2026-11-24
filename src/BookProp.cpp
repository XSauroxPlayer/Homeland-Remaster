// BookProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "BookProp.h"
#include "object.h"
#include "Sign.h"
#include "Items.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBookProp property page

IMPLEMENT_DYNCREATE(CBookProp, CPropertyPage)

CBookProp::CBookProp() : CPropertyPage(CBookProp::IDD)
{
	//{{AFX_DATA_INIT(CBookProp)
	m_szNodeName = _T("");
	m_bStand = FALSE;
	m_szFileName = _T("");
	m_szBitmap = _T("");
	//}}AFX_DATA_INIT
}

CBookProp::~CBookProp()
{
}

void CBookProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBookProp)
	DDX_Control(pDX, IDC_ITEMS, m_Items);
	DDX_Text(pDX, IDC_NODENAME, m_szNodeName);
	DDX_Check(pDX, IDC_STAND, m_bStand);
	DDX_Text(pDX, IDC_FILENAME, m_szFileName);
	DDX_Text(pDX, IDC_BITMAP, m_szBitmap);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CBookProp, CPropertyPage)
	//{{AFX_MSG_MAP(CBookProp)
	ON_BN_CLICKED(IDC_ADD, OnAdd)
	ON_BN_CLICKED(IDC_DELETE, OnDelete)
	ON_LBN_DBLCLK(IDC_ITEMS, OnDblclkItems)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBookProp message handlers

BOOL CBookProp::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	POSITION POS = m_pBook->m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pObj = (Object *) m_pBook->m_Items.GetNext( POS );
		if (pObj != NULL) {
			CString szName = pObj->GetSpecialName();
			int which = m_Items.AddString( szName );
			m_Items.SetItemDataPtr( which, pObj );
		}
	}
	
	UpdateData( FALSE );
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CBookProp::OnAdd() 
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
				m_pBook->m_Items.AddHead( pNewObject );
			}
		}
	}
}

void CBookProp::OnDelete() 
{
	int iWhich = m_Items.GetCurSel();
	if (iWhich != LB_ERR) {
		Object *pObj = (Object *) m_Items.GetItemData( iWhich );

		//CString szName = pObj->GetPriceName( m_iLength, 1.0 );
		//int which = m_ForSale.FindString( 0, szName );
		m_Items.DeleteString( iWhich );
		// remove from original list
		POSITION pos = m_pBook->m_Items.Find( pObj );
		app_assert ( pos != NULL );
		m_pBook->m_Items.RemoveAt( pos );
		delete pObj; 
	}
}

void CBookProp::OnDblclkItems() 
{
	int iWhich = m_Items.GetCurSel();
	if (iWhich != LB_ERR) {
		Object *pObj = (Object *) m_Items.GetItemData( iWhich );
		pObj->OnProperties();
	}
}


