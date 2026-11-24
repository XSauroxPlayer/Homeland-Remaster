// EventPropertyPageJoin.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "EventPropertyPageJoin.h"
#include "EventPropertySheet.h"
#include "GameEvent.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageJoin property page

IMPLEMENT_DYNCREATE(CEventPropertyPageJoin, CPropertyPage)

CEventPropertyPageJoin::CEventPropertyPageJoin() : CPropertyPage(CEventPropertyPageJoin::IDD)
{
	//{{AFX_DATA_INIT(CEventPropertyPageJoin)
	m_iGroupNum = 0;
	m_iPlayerNum = 0;
	//}}AFX_DATA_INIT
}

CEventPropertyPageJoin::~CEventPropertyPageJoin()
{
}

void CEventPropertyPageJoin::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEventPropertyPageJoin)
	DDX_Text(pDX, IDC_GROUP_NUM, m_iGroupNum);
	DDX_Text(pDX, IDC_PLAYER_NUM, m_iPlayerNum);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEventPropertyPageJoin, CPropertyPage)
	//{{AFX_MSG_MAP(CEventPropertyPageJoin)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageJoin message handlers

BOOL CEventPropertyPageJoin::OnSetActive() 
{
	m_pSheet->SetWizardButtons( PSWIZB_FINISH | PSWIZB_BACK );
	
	return CPropertyPage::OnSetActive();
}

LRESULT CEventPropertyPageJoin::OnWizardBack() 
{
	return IDD_PROPPAGE_EVENT_GENERAL;
	
	//return CPropertyPage::OnWizardBack();
}

BOOL CEventPropertyPageJoin::OnWizardFinish() 
{
	m_pSheet->m_iWhichPage = JOIN_EVENT;
	UpdateData( TRUE );
	
	return CPropertyPage::OnWizardFinish();
}
