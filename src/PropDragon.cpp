// PropDragon.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "PropDragon.h"
#include "Globals.h"
#include "KeyList.h"
#include "MainFrm.h"
#include "Object.h"
#include "Keys.h" 
#include "Players.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPropDragon property page

IMPLEMENT_DYNCREATE(CPropDragon, CPropertyPage)

CPropDragon::CPropDragon() : CPropertyPage(CPropDragon::IDD), m_pDragon( NULL )
{
	//{{AFX_DATA_INIT(CPropDragon)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CPropDragon::~CPropDragon()
{
}

void CPropDragon::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPropDragon)
	DDX_Control(pDX, IDC_KEY_NUM, m_KeyList);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPropDragon, CPropertyPage)
	//{{AFX_MSG_MAP(CPropDragon)
	ON_BN_CLICKED(IDC_NEW_KEY, OnNewKey)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPropDragon message handlers

void CPropDragon::OnNewKey() 
{
	CKeyList dlg;
	dlg.DoModal();
	GetKeys();
}

void CPropDragon::GetKeys() {
	// set up list of key numbers
	CObList &KeyList = GetMainFrame()->m_KeyList;
	POSITION POS = KeyList.GetHeadPosition();
	int iFound = -1;
	while (POS != NULL) {
		KeyStorage *pKey = (KeyStorage *) KeyList.GetNext( POS );
		CString szKey;
		szKey.Format( "%d, %s", pKey->m_iKeyNum, pKey->m_szDesc );
		int which = m_KeyList.AddString( szKey );
		m_KeyList.SetItemDataPtr( which, pKey );
		if (pKey->m_iKeyNum == m_iTransportNum) {
			iFound = which;
			POS = NULL;
		}
	}

	m_KeyList.SetCurSel( iFound );
	UpdateData( FALSE );
}
	


BOOL CPropDragon::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	app_assert( m_pDragon != NULL );

	GetKeys();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPropDragon::OnKillActive() 
{
	UpdateData( TRUE );
	int iWhich = m_KeyList.GetCurSel();
	if (iWhich != CB_ERR) {
		KeyStorage *pKey = (KeyStorage *) m_KeyList.GetItemDataPtr( iWhich );
		m_iTransportNum = pKey->m_iKeyNum;
	} else m_iTransportNum = 0;
	
	return CPropertyPage::OnKillActive();
}
