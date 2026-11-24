// EventPropertyPageGive.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "EventPropertyPageGive.h"
#include "EventPropertySheet.h"
#include "GameEvent.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageGive property page

IMPLEMENT_DYNCREATE(CEventPropertyPageGive, CPropertyPage)

CEventPropertyPageGive::CEventPropertyPageGive() : CPropertyPage(CEventPropertyPageGive::IDD)
{
	//{{AFX_DATA_INIT(CEventPropertyPageGive)
	m_iKeyNum = 0;
	m_iPlayerNumGive = 0;
	m_iPlayerNumReceive = 0;
	//}}AFX_DATA_INIT
}

CEventPropertyPageGive::~CEventPropertyPageGive()
{
}

void CEventPropertyPageGive::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEventPropertyPageGive)
	DDX_Text(pDX, IDC_ITEM_NUMBER, m_iKeyNum);
	DDX_Text(pDX, IDC_PLAYER_GIVE, m_iPlayerNumGive);
	DDX_Text(pDX, IDC_PLAYER_RECEIVE, m_iPlayerNumReceive);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEventPropertyPageGive, CPropertyPage)
	//{{AFX_MSG_MAP(CEventPropertyPageGive)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageGive message handlers

BOOL CEventPropertyPageGive::OnSetActive() 
{
	m_pSheet->SetWizardButtons( PSWIZB_FINISH | PSWIZB_BACK );
	
	return CPropertyPage::OnSetActive();
}

LRESULT CEventPropertyPageGive::OnWizardBack() 
{
	return IDD_PROPPAGE_EVENT_GENERAL;
	
	//return CPropertyPage::OnWizardBack();
}

BOOL CEventPropertyPageGive::OnWizardFinish() 
{
	m_pSheet->m_iWhichPage = GIVE_EVENT;
	UpdateData( TRUE );
	
	return CPropertyPage::OnWizardFinish();
}
