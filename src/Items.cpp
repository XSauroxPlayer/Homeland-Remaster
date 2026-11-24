// Items.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "Items.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CItems dialog


CItems::CItems(CWnd* pParent /*=NULL*/)
	: CDialog(CItems::IDD, pParent)
{
	//{{AFX_DATA_INIT(CItems)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CItems::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CItems)
	DDX_Control(pDX, IDC_CHOOSE_LIST, m_ChooseList);
	DDX_Control(pDX, IDC_PARTLIST, m_List);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CItems, CDialog)
	//{{AFX_MSG_MAP(CItems)
	ON_LBN_DBLCLK(IDC_PARTLIST, OnDblclkPartlist)
	ON_CBN_SELCHANGE(IDC_CHOOSE_LIST, OnSelchangeChooseList)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CItems message handlers
extern CObList weaponlist, armourlist, scenerylist, MagicList, TrapList, MiscList;


BOOL CItems::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	unsigned int access = 0x0; // no removes or additions
	m_List.InitialEntries( &weaponlist, access );

	m_ChooseList.SetCurSel( 2 );
		
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CItems::OnOK() 
{
	int iNumSel = m_List.GetSelCount();
	int *pSelNums = new int [ iNumSel ];
	m_List.GetSelItems( iNumSel, pSelNums );
	for (int i=0; i<iNumSel; i++ ) {
		int iWhich = pSelNums[ i ];
		if (iWhich != LB_ERR) 
			m_ChosenItems.AddHead( (CObject *) m_List.GetItemData( iWhich ) );
	}

	delete [] pSelNums;
	
	CDialog::OnOK();
}

void CItems::OnDblclkPartlist() 
{
	OnOK();
}

void CItems::OnSelchangeChooseList() 
{
	int iWhich = m_ChooseList.GetCurSel();
	if (iWhich != CB_ERR) {
		CObList *pList = NULL;
		switch( iWhich ) {
		case 0: 
			pList = &scenerylist;
			break;
		case 1:
			pList = &TrapList;
			break;
		case 2:
			pList = &weaponlist;
			break;
		case 3:
			pList = &armourlist;
			break;
		case 4:
			pList = &MagicList;
			break;
		case 5:
			pList = &MiscList;
			break;
		}

		if (pList != NULL) {
			// check for normal dialog control first 
			CWnd *pWndControl = GetDlgItem( IDC_PARTLIST );
			if (pWndControl != NULL) { // detach it
				pWndControl->UnsubclassWindow();
			}
				
			m_List.SubclassDlgItem( IDC_PARTLIST, this );
			unsigned int access = 0x0; // no removes or additions
			m_List.InitialEntries( pList, access );
		}
	}
	
}
