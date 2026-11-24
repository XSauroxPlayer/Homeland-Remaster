// EventListDialog.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "MainFrm.h"
#include "Object.h"
#include "EventListDialog.h"
#include "EventPropertyPage.h"
#include "EventPropertyPageGive.h"
#include "EventPropertyPageJoin.h"
#include "EventPropertyPageLearnSpell.h"
#include "EventPropertyPageGeneral.h"
#include "EventPropertyPageSleep.h"
#include "EventPropertySheet.h"
#include "GameEvent.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEventListDialog dialog


CEventListDialog::CEventListDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CEventListDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(CEventListDialog)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CEventListDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEventListDialog)
	DDX_Control(pDX, IDC_AVAILABLE_EVENTS, m_Events);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEventListDialog, CDialog)
	//{{AFX_MSG_MAP(CEventListDialog)
	ON_BN_CLICKED(IDC_NEW_EVENT, OnNewEvent)
	ON_BN_CLICKED(IDC_DELETE_EVENT, OnDeleteEvent)
	ON_LBN_DBLCLK(IDC_AVAILABLE_EVENTS, OnDblclkAvailableEvents)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEventListDialog message handlers

BOOL CEventListDialog::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	unsigned int access = REMOVE_ON_XFER | CANNOT_MOVE; // no moves
	m_Events.InitialEntries( &pMainFrame->m_EventList, access );
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CEventListDialog::OnNewEvent() 
{
	/*
	CGameEventDialog dlg;
	int iCnt = 0;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	POSITION pos = pMainFrame->m_EventList.GetHeadPosition();
	while (pos != NULL) {
		pMainFrame->m_EventList.GetNext( pos );
		iCnt++;
	}
	iCnt++;
	*/

	OnWizard();

	/*
	char name[80];
	sprintf(name, "Event %d", iCnt );
	dlg.m_EventDesc = CString( name );
	dlg.m_EventNum = iCnt;

	if (dlg.DoModal() == IDOK) {
		m_Events.Add( dlg.m_pEvent );
	} else if (dlg.m_pEvent != NULL) delete dlg.m_pEvent;
	*/

}

void CEventListDialog::OnDeleteEvent() 
{
	int iWhich = m_Events.GetCurSel();
	if (iWhich != LB_ERR) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		CGameEvent *pEvent = (CGameEvent *) m_Events.GetItemData( iWhich );
		m_Events.Remove( pEvent );
		delete pEvent;
		unsigned int access = REMOVE_ON_XFER | CANNOT_MOVE; // no moves
		m_Events.InitialEntries( &pMainFrame->m_EventList, access );
	}
}

void CEventListDialog::OnDblclkAvailableEvents() 
{
	int iWhich = m_Events.GetCurSel();
	if (iWhich != LB_ERR) {
		CGameEvent *pEvent = (CGameEvent *) m_Events.GetItemData( iWhich );
		/*
		CGameEventDialog dlg;
		dlg.m_pEvent = pEvent;

		if (dlg.DoModal() == IDOK) {
			m_Events.Remove( pEvent );
			delete pEvent;
			m_Events.Add( dlg.m_pEvent );
		}
		*/
		OnWizard( pEvent );

		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		unsigned int access = REMOVE_ON_XFER | CANNOT_MOVE; // no moves
		m_Events.InitialEntries( &pMainFrame->m_EventList, access );
	}
	
}

void CEventListDialog::OnWizard( CGameEvent *pEvent )
{
	// TODO: The property sheet attached to your project
	// via this function is not hooked up to any message
	// handler.  In order to actually use the property sheet,
	// you will need to associate this function with a control
	// in your project such as a menu item or tool bar button.

	CEventPropertySheet propSheet;
	if (pEvent != NULL) {
		propSheet.m_iWhichPage = pEvent->EventType();
	} else propSheet.m_iWhichPage = -1;

	CEventPropertyPageGeneral General;
	General.m_pSheet = &propSheet;
	if (pEvent != NULL) {
		General.m_szDesc = pEvent->special_name;
		General.m_iEventNum = pEvent->m_iEventNum;
		General.m_iNextEventNum = pEvent->m_iNextEventNum;
	} else {
		int iCnt = 0;
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		POSITION pos = pMainFrame->m_EventList.GetHeadPosition();
		while (pos != NULL) {
			pMainFrame->m_EventList.GetNext( pos );
			iCnt++;
		}
		iCnt++;
		char name[80];
		sprintf(name, "Event %d", iCnt );
		General.m_szDesc = CString( name );
		General.m_iEventNum = iCnt;
		General.m_iNextEventNum = -1;
	}

	CEventPropertyPageAttack Attack;
	Attack.m_pSheet = &propSheet;
	if (pEvent!= NULL && pEvent->EventType() == ATTACK_EVENT) {
		Attack.m_iGroup1 = ((CAttackEvent *) pEvent)->m_iGroup1;
		Attack.m_iGroup2 = ((CAttackEvent *) pEvent)->m_iGroup2;
	} else {
		Attack.m_iGroup1 = 0;
		Attack.m_iGroup2 = 1;
	}

	CEventPropertyPageTalk Talk;
	Talk.m_pSheet = &propSheet;
	if (pEvent!= NULL && pEvent->EventType() == TALK_EVENT) {
		Talk.m_iPlayerNum = ((CTalkEvent *) pEvent)->m_iPlayerNum;
		Talk.m_szNodeName = ((CTalkEvent *) pEvent)->m_szNodeName;
		Talk.m_bTalkNow = ((CTalkEvent *) pEvent)->m_iNow;
	} else {
		Talk.m_iPlayerNum = 0;
		Talk.m_szNodeName = CString("HELLO");
		Talk.m_bTalkNow = FALSE;
	}

	CEventPropertyPageMove Move;
	Move.m_pSheet = &propSheet;
	if (pEvent!= NULL && pEvent->EventType() == MOVE_TO_EVENT) {
		Move.m_iPlayerNum = ((CMoveToEvent *) pEvent)->m_iPlayerNum;
		Move.m_iXCell = ((CMoveToEvent *) pEvent)->m_ptCell.x;
		Move.m_iYCell = ((CMoveToEvent *) pEvent)->m_ptCell.y;
		Move.m_bStay = ((CMoveToEvent *) pEvent)->m_iStay;
		Move.m_iTeleport = ((CMoveToEvent *) pEvent)->m_iTeleport;
	} else {
		Move.m_iPlayerNum = 0;
		Move.m_iXCell = 250;
		Move.m_iYCell = 250;
		Move.m_bStay = TRUE;
		Move.m_iTeleport = 0;
	}

	CEventPropertyPageSleep Sleep;
	Sleep.m_pSheet = &propSheet;
	if (pEvent!= NULL && pEvent->EventType() == SLEEP_EVENT) {
		Sleep.m_iPlayerNum = ((CSleepEvent *) pEvent)->m_iPlayerNum;
		Sleep.m_iSleepLevel = ((CSleepEvent *) pEvent)->m_iSleepLevel;
	} else {
		Sleep.m_iPlayerNum = 0;
		Sleep.m_iSleepLevel = -1;
	}

	CEventPropertyPageDoor Door;
	Door.m_pSheet = &propSheet;
	if (pEvent!= NULL && pEvent->EventType() == CHANGE_DOOR_EVENT) {
		Door.m_iKeyNum = ((CChangeDoorEvent *) pEvent)->m_iKeyNum;
		Door.m_iDoorState = ((CChangeDoorEvent *) pEvent)->m_iSignal;
	} else {
		Door.m_iKeyNum = -1;
		Door.m_iDoorState = 0;
	}

	CEventPropertyPageGive Give;
	Give.m_pSheet = &propSheet;
	if (pEvent!= NULL && pEvent->EventType() == GIVE_EVENT) {
		Give.m_iKeyNum = ((CGiveEvent *) pEvent)->m_iKeyNum;
		Give.m_iPlayerNumGive = ((CGiveEvent *) pEvent)->m_iGivePlayerNum;
		Give.m_iPlayerNumReceive = ((CGiveEvent *) pEvent)->m_iReceivePlayerNum;
	} else {
		Give.m_iKeyNum = -1;
		Give.m_iPlayerNumGive = 0;
		Give.m_iPlayerNumReceive = 0;
	}

	CEventPropertyPageJoin Join;
	Join.m_pSheet = &propSheet;
	if (pEvent!= NULL && pEvent->EventType() == JOIN_EVENT) {
		Join.m_iPlayerNum = ((CJoinEvent *) pEvent)->m_iPlayerNum;
		Join.m_iGroupNum = ((CJoinEvent *) pEvent)->m_iGroupNum;
	} else {
		Join.m_iPlayerNum = 0;
		Join.m_iGroupNum = 0;
	}

	CEventPropertyPageLearnSpell LearnSpell;
	LearnSpell.m_pSheet = &propSheet;
	if (pEvent!= NULL && pEvent->EventType() == LEARN_SPELL_EVENT) {
		LearnSpell.m_iPlayerNum = ((CLearnSpellEvent *) pEvent)->m_iPlayerNum;
		LearnSpell.m_pSpell = ((CLearnSpellEvent *) pEvent)->m_pSpell;
	} else {
		LearnSpell.m_iPlayerNum = 0;
		LearnSpell.m_pSpell = NULL;
	}

	propSheet.AddPage(&General);
	propSheet.AddPage(&Attack);
	propSheet.AddPage(&Talk);
	propSheet.AddPage(&Move);
	propSheet.AddPage(&Door);
	propSheet.AddPage(&Give);
	propSheet.AddPage(&Join);
	propSheet.AddPage(&LearnSpell);
	propSheet.AddPage(&Sleep);

	propSheet.SetWizardMode();
	if (propSheet.DoModal() == ID_WIZFINISH) {
		CGameEvent *pNewEvent;

		switch( propSheet.m_iWhichPage ) {
		case ATTACK_EVENT: {
			pNewEvent = new CAttackEvent( General.m_szDesc, General.m_iEventNum, General.m_iNextEventNum, 
				Attack.m_iGroup1, Attack.m_iGroup2 );
			break;
						   }
		case TALK_EVENT: {
			pNewEvent = new CTalkEvent( General.m_szDesc, General.m_iEventNum, General.m_iNextEventNum, 
				Talk.m_iPlayerNum, Talk.m_szNodeName, Talk.m_bTalkNow );
			break;
						 }
		case MOVE_TO_EVENT: {
			pNewEvent = new CMoveToEvent( General.m_szDesc, General.m_iEventNum, General.m_iNextEventNum, 
				Move.m_iPlayerNum, Move.m_bStay, CPoint( Move.m_iXCell, Move.m_iYCell), Move.m_iTeleport );
			break;
							}
		case CHANGE_DOOR_EVENT: {
			pNewEvent = new CChangeDoorEvent( General.m_szDesc, General.m_iEventNum, General.m_iNextEventNum, 
				Door.m_iKeyNum, Door.m_iDoorState );
			break;
						 }
		case GIVE_EVENT: {
			pNewEvent = new CGiveEvent( General.m_szDesc, General.m_iEventNum, General.m_iNextEventNum, 
				Give.m_iKeyNum, Give.m_iPlayerNumGive, Give.m_iPlayerNumReceive );
			break;
						 }
		case JOIN_EVENT: {
			pNewEvent = new CJoinEvent( General.m_szDesc, General.m_iEventNum, General.m_iNextEventNum, 
				Join.m_iPlayerNum, Join.m_iGroupNum );
			break;
						 }
		case LEARN_SPELL_EVENT: {
			pNewEvent = new CLearnSpellEvent( General.m_szDesc, General.m_iEventNum, General.m_iNextEventNum, 
				LearnSpell.m_iPlayerNum, LearnSpell.m_pSpell );
			break;
						 }
		case SLEEP_EVENT: {
			pNewEvent = new CSleepEvent( General.m_szDesc, General.m_iEventNum, General.m_iNextEventNum, 
				Sleep.m_iPlayerNum, Sleep.m_iSleepLevel );
			break;
						 }
		default:
			pNewEvent = NULL;
		}
		if (pEvent != NULL) {
			m_Events.Remove( pEvent ); // remove old one and delete it
			delete pEvent;
		}
		if (pNewEvent != NULL) m_Events.Add( pNewEvent ); // add new one
	}

}
