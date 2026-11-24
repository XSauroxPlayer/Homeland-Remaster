// EventPropertyPageLearnSpell.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "EventPropertyPageLearnSpell.h"
#include "EventPropertySheet.h"
#include "GameEvent.h"
#include "Object.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageLearnSpell property page

IMPLEMENT_DYNCREATE(CEventPropertyPageLearnSpell, CPropertyPage)

CEventPropertyPageLearnSpell::CEventPropertyPageLearnSpell() : CPropertyPage(CEventPropertyPageLearnSpell::IDD)
{
	//{{AFX_DATA_INIT(CEventPropertyPageLearnSpell)
	m_iPlayerNum = 0;
	//}}AFX_DATA_INIT
	m_pSpell = NULL;
}

CEventPropertyPageLearnSpell::~CEventPropertyPageLearnSpell()
{
}

void CEventPropertyPageLearnSpell::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEventPropertyPageLearnSpell)
	DDX_Control(pDX, IDC_SPELL, m_Spell);
	DDX_Text(pDX, IDC_PLAYER_TALK, m_iPlayerNum);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEventPropertyPageLearnSpell, CPropertyPage)
	//{{AFX_MSG_MAP(CEventPropertyPageLearnSpell)
	ON_CBN_SELCHANGE(IDC_SPELL, OnSelchangeSpell)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageLearnSpell message handlers

extern CObList weaponlist, armourlist, MagicList, MiscList, SpellList;

BOOL CEventPropertyPageLearnSpell::OnSetActive() 
{
	m_pSheet->SetWizardButtons( PSWIZB_FINISH | PSWIZB_BACK );

	// add spell lists
	int iSelected = 0;
	POSITION pos = SpellList.GetHeadPosition();
	while (pos != NULL) {
		Object *pObject = (Object *) SpellList.GetNext( pos );
		if (m_pSpell == NULL) m_pSpell = pObject;
		int which = m_Spell.AddString( pObject->GetSpecialName() );
		m_Spell.SetItemDataPtr( which, pObject );
		if (pObject->GetRuntimeClass() == m_pSpell->GetRuntimeClass()) {
			iSelected = which;
		}
	}
	m_Spell.SetCurSel( iSelected );

	
	return CPropertyPage::OnSetActive();
}

LRESULT CEventPropertyPageLearnSpell::OnWizardBack() 
{
	return IDD_PROPPAGE_EVENT_GENERAL;
	
	//return CPropertyPage::OnWizardBack();
}

BOOL CEventPropertyPageLearnSpell::OnWizardFinish() 
{
	m_pSheet->m_iWhichPage = LEARN_SPELL_EVENT;
	UpdateData( TRUE );
	
	return CPropertyPage::OnWizardFinish();
}

void CEventPropertyPageLearnSpell::OnSelchangeSpell() 
{
	int iSel = m_Spell.GetCurSel();
	if (iSel == LB_ERR) return;

	Object *pNewSel = (Object *) m_Spell.GetItemDataPtr( iSel );
	m_pSpell = pNewSel;

}
