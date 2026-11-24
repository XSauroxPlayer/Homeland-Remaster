// Store.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "Object.h"
#include "Store.h"
#include "Items.h"
#include "Useable.h"
#include "Armour.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_SERIAL( Store, Object, 1 );

void Store::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	m_ForSale.Serialize( ar );
	m_ToBuy.Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iStoreNum;
	} else {
		ar >> m_iStoreNum;
		// lets duplicate the items and put 'em in a list
		POSITION POS = m_ToBuy.GetHeadPosition();
		while (POS != NULL) {
			Object *pObj = (Object *) m_ToBuy.GetNext( POS );
			if (pObj->Type() != USEABLE) continue;
			Useable *pUse = (Useable *) pObj;
			if (pUse->UType() != ARMOUR) continue;
			Armour *pArmour = (Armour *) pUse;
			if (pArmour->m_iModified == 0) {
				int iValue = pArmour->m_iValue / 2;
				if (iValue == 0) iValue = 1;
				pArmour->SetValue( iValue );
			}
		}
	}
}

Store::~Store() {
	while ( !m_ForSale.IsEmpty() ) delete m_ForSale.RemoveTail();
	while ( !m_ToBuy.IsEmpty() ) delete m_ToBuy.RemoveTail();
}

/////////////////////////////////////////////////////////////////////////////
// CStore dialog


CStore::CStore(CWnd* pParent /*=NULL*/)
	: CDialog(CStore::IDD, pParent)
{
	//{{AFX_DATA_INIT(CStore)
	m_Name = _T("");
	m_Number = 0;
	//}}AFX_DATA_INIT
	m_iLength = 30;
}


void CStore::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStore)
	DDX_Control(pDX, IDC_TO_BUY, m_ToBuy);
	DDX_Control(pDX, IDC_FOR_SALE, m_ForSale);
	DDX_Text(pDX, IDC_STORE_NAME, m_Name);
	DDX_Text(pDX, IDC_STORE_NUMBER, m_Number);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CStore, CDialog)
	//{{AFX_MSG_MAP(CStore)
	ON_BN_CLICKED(IDC_ADD_FOR_SALE, OnAddForSale)
	ON_BN_CLICKED(IDC_ADD_TO_BUY, OnAddToBuy)
	ON_BN_CLICKED(IDC_DELETE_FOR_SALE, OnDeleteForSale)
	ON_BN_CLICKED(IDC_DELETE_TO_BUY, OnDeleteToBuy)
	ON_LBN_DBLCLK(IDC_FOR_SALE, OnDblclkForSale)
	ON_LBN_DBLCLK(IDC_TO_BUY, OnDblclkToBuy)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStore message handlers

BOOL CStore::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	UpdateEntries();
	//m_ForSale.InitialEntries( &m_pStore->m_ForSale, access );
	//m_ToBuy.InitialEntries( &m_pStore->m_ToBuy, access );

	m_Name = m_pStore->special_name;
	m_Number = m_pStore->m_iStoreNum;
	UpdateData( FALSE );

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CStore::UpdateEntries() {
	m_ForSale.ResetContent();
	POSITION pos = m_pStore->m_ForSale.GetHeadPosition();
	for (; pos!=NULL; m_pStore->m_ForSale.GetNext( pos ) ) {
		Object *pObj = (Object *) m_pStore->m_ForSale.GetAt( pos );
		CString szName = pObj->GetPriceName( m_iLength, 1.0 );
		int which = m_ForSale.AddString( szName );
		m_ForSale.SetItemDataPtr( which, pObj );
	}

	m_ToBuy.ResetContent();
	pos = m_pStore->m_ToBuy.GetHeadPosition();
	for (; pos!=NULL; m_pStore->m_ToBuy.GetNext( pos ) ) {
		Object *pObj = (Object *) m_pStore->m_ToBuy.GetAt( pos );
		CString szName = pObj->GetPriceName( m_iLength, 1.0 );
		int which = m_ToBuy.AddString( szName );
		m_ToBuy.SetItemDataPtr( which, pObj );
	}

}

void CStore::OnAddForSale() 
{
	CItems dlg;

	if (dlg.DoModal()==IDOK) {
		POSITION POS = dlg.m_ChosenItems.GetHeadPosition();
		while (POS != NULL) {
			Object *pObj = (Object *) dlg.m_ChosenItems.GetNext( POS );
			if (pObj != NULL) {
				Object* pNewObject = pObj->Duplicate();
				CString szName = pNewObject->GetPriceName( m_iLength, 1.0 );
				int which = m_ForSale.AddString( szName );
				m_ForSale.SetItemDataPtr( which, pNewObject );
				m_pStore->m_ForSale.AddHead( pNewObject );
			}
		}
	}
}

void CStore::OnAddToBuy() 
{
	CItems dlg;

	if (dlg.DoModal()==IDOK) {
		POSITION POS = dlg.m_ChosenItems.GetHeadPosition();
		while (POS != NULL) {
			Object *pObj = (Object *) dlg.m_ChosenItems.GetNext( POS );
			if (pObj != NULL) {
				Object* pNewObject = pObj->Duplicate();
				CString szName = pNewObject->GetPriceName( m_iLength, 1.0 );
				int which = m_ToBuy.AddString( szName );
				m_ToBuy.SetItemDataPtr( which, pNewObject );
				m_pStore->m_ToBuy.AddHead( pNewObject );
			}
		}
	}
}


void CStore::OnDeleteForSale() 
{
	int iWhich = m_ForSale.GetCurSel();
	if (iWhich != LB_ERR) {
		Object *pObj = (Object *) m_ForSale.GetItemData( iWhich );

		//CString szName = pObj->GetPriceName( m_iLength, 1.0 );
		//int which = m_ForSale.FindString( 0, szName );
		m_ForSale.DeleteString( iWhich );
		// remove from original list
		POSITION pos = m_pStore->m_ForSale.Find( pObj );
		app_assert ( pos != NULL );
		m_pStore->m_ForSale.RemoveAt( pos );
		delete pObj; 
	}
}

void CStore::OnDeleteToBuy() 
{
	int iWhich = m_ToBuy.GetCurSel();
	if (iWhich != LB_ERR) {
		Object *pObj = (Object *) m_ToBuy.GetItemData( iWhich );

		m_ToBuy.DeleteString( iWhich );
		// remove from original list
		POSITION pos = m_pStore->m_ToBuy.Find( pObj );
		app_assert( pos != NULL );
		m_pStore->m_ToBuy.RemoveAt( pos );
		delete pObj; 
	}
}

void CStore::OnOK() 
{
	UpdateData( TRUE );
	m_pStore->special_name = m_Name;
	m_pStore->m_iStoreNum = m_Number;
	
	CDialog::OnOK();
}

void CStore::OnDblclkForSale() 
{
	int iWhich = m_ForSale.GetCurSel();
	if (iWhich == LB_ERR) return;

	Object *pObj = (Object *) m_ForSale.GetItemData( iWhich );
	CPrice dlg;
	dlg.m_Name = pObj->GetSpecialName();
	dlg.m_Nominal = dlg.m_Price = pObj->GetValue();

	if (dlg.DoModal() == IDOK) {
		pObj->SetValue( dlg.m_Price );
	}
	UpdateEntries();
}

void CStore::OnDblclkToBuy() 
{
	int iWhich = m_ToBuy.GetCurSel();
	if (iWhich == LB_ERR) return;

	Object *pObj = (Object *) m_ToBuy.GetItemData( iWhich );
	CPrice dlg;
	dlg.m_Name = pObj->GetSpecialName();
	dlg.m_Nominal = dlg.m_Price = pObj->GetValue();

	if (dlg.DoModal() == IDOK) {
		pObj->SetValue( dlg.m_Price );
	}
	UpdateEntries();
}

/////////////////////////////////////////////////////////////////////////////
// CPrice dialog


CPrice::CPrice(CWnd* pParent /*=NULL*/)
	: CDialog(CPrice::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPrice)
	m_Price = 0;
	m_Nominal = 0;
	m_Name = _T("");
	//}}AFX_DATA_INIT
}


void CPrice::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPrice)
	DDX_Text(pDX, IDC_PRICE, m_Price);
	DDX_Text(pDX, IDC_NOMINAL, m_Nominal);
	DDX_Text(pDX, IDC_NAME, m_Name);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPrice, CDialog)
	//{{AFX_MSG_MAP(CPrice)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPrice message handlers

