// SelectObject.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "SelectObject.h"
#include "object.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSelectObject dialog


CSelectObject::CSelectObject(CObList *m_pList, CWnd* pParent /*=NULL*/)
	: CDialog(CSelectObject::IDD, pParent)
{
	m_pObjectList = m_pList;
	//{{AFX_DATA_INIT(CSelectObject)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CSelectObject::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSelectObject)
	DDX_Control(pDX, IDC_OBJECTLIST, m_ObjectSelect);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSelectObject, CDialog)
	//{{AFX_MSG_MAP(CSelectObject)
	ON_LBN_DBLCLK(IDC_OBJECTLIST, OnDblclkObjectList)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSelectObject message handlers

BOOL CSelectObject::OnInitDialog()
{
	SetWindowText( Title );
	CDialog::OnInitDialog();

	// add list to ListBox
	POSITION pos = m_pObjectList->GetHeadPosition();
	while ( pos != NULL ) {
		Object *pObj = (Object *) m_pObjectList->GetNext( pos );
		int which = m_ObjectSelect.AddString( pObj->GetSpecialName() );
		m_ObjectSelect.SetItemDataPtr( which, pObj );
	}

	return TRUE;
}



void CSelectObject::OnDblclkObjectList() 
{
	OnOK();
}


void CSelectObject::OnOK() {
	
	// set m_PlayerType string
	int which = m_ObjectSelect.GetCurSel();
	if (which != LB_ERR ) {
		m_pChosenObject = (Object *) m_ObjectSelect.GetItemDataPtr( which );
	} else m_pChosenObject = NULL;

	CDialog::OnOK();
}

