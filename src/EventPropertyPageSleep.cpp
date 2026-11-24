// EventPropertyPageSleep.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "EventPropertyPageSleep.h"
#include "EventPropertySheet.h"
#include "gameevent.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageSleep property page

IMPLEMENT_DYNCREATE(CEventPropertyPageSleep, CPropertyPage)

CEventPropertyPageSleep::CEventPropertyPageSleep() : CPropertyPage(CEventPropertyPageSleep::IDD)
{
	//{{AFX_DATA_INIT(CEventPropertyPageSleep)
	m_iPlayerNum = 0;
	m_iSleepLevel = 0;
	//}}AFX_DATA_INIT
}

CEventPropertyPageSleep::~CEventPropertyPageSleep()
{
}

void CEventPropertyPageSleep::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEventPropertyPageSleep)
	DDX_Text(pDX, IDC_PLAYER_MOVE_TO, m_iPlayerNum);
	DDX_Text(pDX, IDC_SLEEP_LEVEL, m_iSleepLevel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEventPropertyPageSleep, CPropertyPage)
	//{{AFX_MSG_MAP(CEventPropertyPageSleep)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageSleep message handlers

BOOL CEventPropertyPageSleep::OnSetActive() 
{
	m_pSheet->SetWizardButtons( PSWIZB_FINISH | PSWIZB_BACK );
	
	return CPropertyPage::OnSetActive();
}

LRESULT CEventPropertyPageSleep::OnWizardBack() 
{
	return IDD_PROPPAGE_EVENT_GENERAL;
	
	return CPropertyPage::OnWizardBack();
}

BOOL CEventPropertyPageSleep::OnWizardFinish() 
{
	m_pSheet->m_iWhichPage = SLEEP_EVENT;
	UpdateData( TRUE );
	
	return CPropertyPage::OnWizardFinish();
}

