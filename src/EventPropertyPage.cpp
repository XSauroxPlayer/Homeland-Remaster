// EventPropertyPage.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "GameEvent.h"
#include "EventPropertyPage.h"
#include "EventPropertySheet.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CEventPropertyPageAttack, CPropertyPage)
IMPLEMENT_DYNCREATE(CEventPropertyPageTalk, CPropertyPage)
IMPLEMENT_DYNCREATE(CEventPropertyPageMove, CPropertyPage)
IMPLEMENT_DYNCREATE(CEventPropertyPageDoor, CPropertyPage)


/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageAttack property page

CEventPropertyPageAttack::CEventPropertyPageAttack() : CPropertyPage(CEventPropertyPageAttack::IDD)
{
	//{{AFX_DATA_INIT(CEventPropertyPageAttack)
	m_iGroup1 = 0;
	m_iGroup2 = 0;
	//}}AFX_DATA_INIT
}

CEventPropertyPageAttack::~CEventPropertyPageAttack()
{
}

void CEventPropertyPageAttack::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEventPropertyPageAttack)
	DDX_Text(pDX, IDC_GROUP1, m_iGroup1);
	DDX_Text(pDX, IDC_GROUP2, m_iGroup2);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEventPropertyPageAttack, CPropertyPage)
	//{{AFX_MSG_MAP(CEventPropertyPageAttack)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


BOOL CEventPropertyPageAttack::OnSetActive() 
{
	m_pSheet->SetWizardButtons( PSWIZB_FINISH | PSWIZB_BACK );
	
	return CPropertyPage::OnSetActive();
}

LRESULT CEventPropertyPageAttack::OnWizardBack() 
{
	return IDD_PROPPAGE_EVENT_GENERAL;
	
	//return CPropertyPage::OnWizardBack();
}

BOOL CEventPropertyPageAttack::OnWizardFinish() 
{
	m_pSheet->m_iWhichPage = ATTACK_EVENT;
	UpdateData( TRUE );
	
	return CPropertyPage::OnWizardFinish();
}


/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageTalk property page

CEventPropertyPageTalk::CEventPropertyPageTalk() : CPropertyPage(CEventPropertyPageTalk::IDD)
{
	//{{AFX_DATA_INIT(CEventPropertyPageTalk)
	m_szNodeName = _T("");
	m_iPlayerNum = 0;
	m_bTalkNow = FALSE;
	//}}AFX_DATA_INIT
}

CEventPropertyPageTalk::~CEventPropertyPageTalk()
{
}

void CEventPropertyPageTalk::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEventPropertyPageTalk)
	DDX_Text(pDX, IDC_NODE_NAME, m_szNodeName);
	DDX_Text(pDX, IDC_PLAYER_TALK, m_iPlayerNum);
	DDX_Check(pDX, IDC_TALK_NOW, m_bTalkNow);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEventPropertyPageTalk, CPropertyPage)
	//{{AFX_MSG_MAP(CEventPropertyPageTalk)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CEventPropertyPageTalk::OnSetActive() 
{
	m_pSheet->SetWizardButtons( PSWIZB_FINISH | PSWIZB_BACK );
	
	return CPropertyPage::OnSetActive();
}

LRESULT CEventPropertyPageTalk::OnWizardBack() 
{
	return IDD_PROPPAGE_EVENT_GENERAL;
	
	//return CPropertyPage::OnWizardBack();
}

BOOL CEventPropertyPageTalk::OnWizardFinish() 
{
	m_pSheet->m_iWhichPage = TALK_EVENT;
	UpdateData( TRUE );
	
	return CPropertyPage::OnWizardFinish();
}

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageMove property page

CEventPropertyPageMove::CEventPropertyPageMove() : CPropertyPage(CEventPropertyPageMove::IDD)
{
	//{{AFX_DATA_INIT(CEventPropertyPageMove)
	m_iXCell = 0;
	m_iYCell = 0;
	m_bStay = FALSE;
	m_iPlayerNum = 0;
	m_iTeleport = FALSE;
	//}}AFX_DATA_INIT
}

CEventPropertyPageMove::~CEventPropertyPageMove()
{
}

void CEventPropertyPageMove::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEventPropertyPageMove)
	DDX_Text(pDX, IDC_CELLX, m_iXCell);
	DDX_Text(pDX, IDC_CELLY, m_iYCell);
	DDX_Check(pDX, IDC_STAY, m_bStay);
	DDX_Text(pDX, IDC_PLAYER_MOVE_TO, m_iPlayerNum);
	DDX_Check(pDX, IDC_TELEPORT, m_iTeleport);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEventPropertyPageMove, CPropertyPage)
	//{{AFX_MSG_MAP(CEventPropertyPageMove)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CEventPropertyPageMove::OnSetActive() 
{
	m_pSheet->SetWizardButtons( PSWIZB_FINISH | PSWIZB_BACK );
	UpdateData( TRUE );
	
	return CPropertyPage::OnSetActive();
}

LRESULT CEventPropertyPageMove::OnWizardBack() 
{
	return IDD_PROPPAGE_EVENT_GENERAL;
	
	//return CPropertyPage::OnWizardBack();
}

BOOL CEventPropertyPageMove::OnWizardFinish() 
{
	m_pSheet->m_iWhichPage = MOVE_TO_EVENT;
	UpdateData( TRUE );
	
	return CPropertyPage::OnWizardFinish();
}


/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageDoor property page

CEventPropertyPageDoor::CEventPropertyPageDoor() : CPropertyPage(CEventPropertyPageDoor::IDD)
{
	//{{AFX_DATA_INIT(CEventPropertyPageDoor)
	m_iDoorState = 0;
	m_iKeyNum = 0;
	//}}AFX_DATA_INIT
}

CEventPropertyPageDoor::~CEventPropertyPageDoor()
{
}

void CEventPropertyPageDoor::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEventPropertyPageDoor)
	DDX_Text(pDX, IDC_DOOR_STATE, m_iDoorState);
	DDX_Text(pDX, IDC_KEY, m_iKeyNum);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEventPropertyPageDoor, CPropertyPage)
	//{{AFX_MSG_MAP(CEventPropertyPageDoor)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CEventPropertyPageDoor::OnSetActive() 
{
	m_pSheet->SetWizardButtons( PSWIZB_FINISH | PSWIZB_BACK );
	
	return CPropertyPage::OnSetActive();
}

LRESULT CEventPropertyPageDoor::OnWizardBack() 
{
	return IDD_PROPPAGE_EVENT_GENERAL;
	
	//return CPropertyPage::OnWizardBack();
}

BOOL CEventPropertyPageDoor::OnWizardFinish() 
{
	m_pSheet->m_iWhichPage = CHANGE_DOOR_EVENT;
	UpdateData( TRUE );
	
	return CPropertyPage::OnWizardFinish();
}

