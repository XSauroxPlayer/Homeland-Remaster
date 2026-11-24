// EventPropertyPageGeneral.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "EventPropertyPageGeneral.h"
#include "EventPropertySheet.h"
#define MCX_CheckRadioButton

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageGeneral property page

IMPLEMENT_DYNCREATE(CEventPropertyPageGeneral, CPropertyPage)


CEventPropertyPageGeneral::CEventPropertyPageGeneral() : CPropertyPage(CEventPropertyPageGeneral::IDD)
{
	//{{AFX_DATA_INIT(CEventPropertyPageGeneral)
	m_szDesc = _T("");
	m_iEventNum = 0;
	m_iNextEventNum = 0;
	//}}AFX_DATA_INIT
}

CEventPropertyPageGeneral::~CEventPropertyPageGeneral()
{
}

void CEventPropertyPageGeneral::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEventPropertyPageGeneral)
	DDX_Text(pDX, IDC_EVENT_DESCRIPTION2, m_szDesc);
	DDX_Text(pDX, IDC_EVENT_NUMBER, m_iEventNum);
	DDX_Text(pDX, IDC_NEXT_EVENT_NUMBER2, m_iNextEventNum);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEventPropertyPageGeneral, CPropertyPage)
	//{{AFX_MSG_MAP(CEventPropertyPageGeneral)
	ON_BN_CLICKED(IDC_ATTACK_EVENT, OnAttackEvent)
	ON_BN_CLICKED(IDC_DOOR, OnDoor)
	ON_BN_CLICKED(IDC_GIVE_ITEM, OnGiveItem)
	ON_BN_CLICKED(IDC_JOIN_GROUP, OnJoinGroup)
	ON_BN_CLICKED(IDC_MOVE_TO, OnMoveTo)
	ON_BN_CLICKED(IDC_TALK, OnTalk)
	ON_BN_CLICKED(IDC_TEACH_SPELL, OnTeachSpell)
	ON_BN_CLICKED(IDC_SLEEP, OnSleep)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageGeneral message handlers

BOOL CEventPropertyPageGeneral::OnSetActive() 
{
	//GetDlgItem( IDC_JOIN_GROUP )->EnableWindow( FALSE );
	//GetDlgItem( IDC_TEACH_SPELL )->EnableWindow( FALSE );

	if (m_pSheet->m_iWhichPage >= 0) CheckRadioButton( IDC_GIVE_ITEM, IDC_SLEEP, 
		IDC_GIVE_ITEM + m_pSheet->m_iWhichPage - 1 );
	if (m_pSheet->m_iWhichPage < 0) m_pSheet->SetWizardButtons( !PSWIZB_NEXT );
	else m_pSheet->SetWizardButtons( PSWIZB_NEXT );

	return CPropertyPage::OnSetActive();
}

void CEventPropertyPageGeneral::OnAttackEvent() 
{
	m_pSheet->SetWizardButtons( PSWIZB_NEXT );
}

void CEventPropertyPageGeneral::OnDoor() 
{
	m_pSheet->SetWizardButtons( PSWIZB_NEXT );
}

void CEventPropertyPageGeneral::OnGiveItem() 
{
	m_pSheet->SetWizardButtons( PSWIZB_NEXT );
}

void CEventPropertyPageGeneral::OnJoinGroup() 
{
	m_pSheet->SetWizardButtons( PSWIZB_NEXT );
}

void CEventPropertyPageGeneral::OnMoveTo() 
{
	m_pSheet->SetWizardButtons( PSWIZB_NEXT );
}

void CEventPropertyPageGeneral::OnTalk() 
{
	m_pSheet->SetWizardButtons( PSWIZB_NEXT );
}

void CEventPropertyPageGeneral::OnTeachSpell() 
{
	m_pSheet->SetWizardButtons( PSWIZB_NEXT );
}

void CEventPropertyPageGeneral::OnSleep() 
{
	m_pSheet->SetWizardButtons( PSWIZB_NEXT );
}

LRESULT CEventPropertyPageGeneral::OnWizardNext() 
{
	// Jump to the relevant page
	int iEventType = GetCheckedRadioButton( IDC_GIVE_ITEM, IDC_SLEEP );
	if (iEventType == IDC_ATTACK_EVENT) return IDD_PROPPAGE_EVENT_ATTACK;
	else if (iEventType == IDC_DOOR) return IDD_PROPPAGE_EVENT_DOOR;
	else if (iEventType == IDC_MOVE_TO) return IDD_PROPPAGE_EVENT_MOVE;
	else if (iEventType == IDC_TALK) return IDD_PROPPAGE_EVENT_TALK;
	else if (iEventType == IDC_GIVE_ITEM) return IDD_PROPPAGE_EVENT_GIVE;
	else if (iEventType == IDC_JOIN_GROUP) return IDD_PROPPAGE_EVENT_JOIN;
	else if (iEventType == IDC_TEACH_SPELL) return IDD_PROPPAGE_EVENT_LEARN_SPELL;
	else if (iEventType == IDC_SLEEP) return IDD_PROPPAGE_EVENT_SLEEP;

	return CPropertyPage::OnWizardNext();
}

