// ObjProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "ObjProp.h"
#include "Object.h"
#include "MainFrm.h"
#include "Keys.h" 
#include "AddKey.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CObjProp property page

IMPLEMENT_DYNCREATE(CObjProp, CPropertyPage)

CObjProp::CObjProp() : CPropertyPage(CObjProp::IDD)
{
	//{{AFX_DATA_INIT(CObjProp)
	m_szName = _T("");
	m_iKeyNum = 0;
	m_szSpecialName = _T("");
	m_iValue = 0;
	m_iXNum = 0;
	m_iYNum = 0;
	m_szKeyDesc = _T("");
	m_iBulkNum = 0;
	m_iInteract = FALSE;
	m_iMoveable = FALSE;
	m_iOwnedBy = 0;
	m_szOwnedBy = _T("");
	//}}AFX_DATA_INIT
}

CObjProp::~CObjProp()
{
}

void CObjProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CObjProp)
	DDX_Text(pDX, IDC_CLASS_NAME, m_szName);
	DDX_Text(pDX, IDC_KEY_NUM, m_iKeyNum);
	DDX_Text(pDX, IDC_SPECIAL_NAME, m_szSpecialName);
	DDX_Text(pDX, IDC_VALUE, m_iValue);
	DDX_Text(pDX, IDC_XIMAGE, m_iXNum);
	DDX_Text(pDX, IDC_YIMAGE, m_iYNum);
	DDX_Text(pDX, IDC_KEY_DESC, m_szKeyDesc);
	DDX_Text(pDX, IDC_BULK_NUM, m_iBulkNum);
	DDV_MinMaxInt(pDX, m_iBulkNum, 1, 1000000);
	DDX_Check(pDX, IDC_INTERACT, m_iInteract);
	DDX_Check(pDX, IDC_MOVE, m_iMoveable);
	DDX_Text(pDX, IDC_OWNDED_BY, m_iOwnedBy);
	DDX_Text(pDX, IDC_OWNED_BY_NAME, m_szOwnedBy);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CObjProp, CPropertyPage)
	//{{AFX_MSG_MAP(CObjProp)
	ON_EN_CHANGE(IDC_KEY_NUM, OnChangeKeyNum)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CObjProp message handlers

BOOL CObjProp::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CString szX, szY;
	szX.Format("0..%d", m_pObject->image->image_numx-1);
	szY.Format("0..%d", m_pObject->image->image_numy-1);

	GetDlgItem( IDC_STATIC_IMAGENUMX )->SetWindowText( szX );
	GetDlgItem( IDC_STATIC_IMAGENUMY )->SetWindowText( szY );

	GetDlgItem( IDOK )->EnableWindow( FALSE );
	GetDlgItem( IDCANCEL )->EnableWindow( FALSE );

	m_iXNum = m_iYNum = 0;
	m_pObject->GetImageNum( m_iXNum, m_iYNum );

	OnChangeKeyNum();

	UpdateData( FALSE );
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CObjProp::OnChangeKeyNum() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	// first remove from old one
	if (m_iKeyNum != -1) {
		pMainFrame->RemoveFromKeys( m_pObject );
	}

	UpdateData( TRUE ); // get m_KeyNum
	
	if (m_iKeyNum == -1) return;

	KeyStorage *pFoundKey = NULL, *pKeyStorage;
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
		//KeyArray.Add( pKeyStorage );
	} else { //match
		m_szKeyDesc = pFoundKey->m_szDesc;
	}
	UpdateData( FALSE );

}


