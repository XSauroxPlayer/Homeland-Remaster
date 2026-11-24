// PlayerPropertyPage.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "PlayerPropertyPage.h"
#include "Object.h"
#include "Obj_Hold.h"
#include "Member.h"
#include "Player.h"
#include "Magic.h"
#include "CombatPref.h"
#include "PEvent.h"
#include "PlayerMoves.h"
#include "Spells.h"
#include "Bag.h"
#include "Group.h"
#include "MainFrm.h"
#include "Keys.h" 
#include "KeyList.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNCREATE(CPlayerPropertyPageAttributes, CPropertyPage)
IMPLEMENT_DYNCREATE(CPlayerPropertyPageStats, CPropertyPage)
IMPLEMENT_DYNCREATE(CPlayerPropertyPageEquipment, CPropertyPage)
IMPLEMENT_DYNCREATE(CPlayerPropertyPageSpells, CPropertyPage)
IMPLEMENT_DYNCREATE(CPlayerPropertyPageBuild, CPropertyPage)


/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageAttributes property page

CPlayerPropertyPageAttributes::CPlayerPropertyPageAttributes() : CPropertyPage(CPlayerPropertyPageAttributes::IDD)
{
	//{{AFX_DATA_INIT(CPlayerPropertyPageAttributes)
	m_bCanNamePlayer = FALSE;
	m_iHPTot = 0;
	m_iHPRem = 0;
	m_bLiving = FALSE;
	m_szName = _T("");
	m_szType = _T("");
	m_iXPos = 0;
	m_iYPos = 0;
	m_iPlayerNum = 0;
	m_iManaTot = 0;
	m_iManaRem = 0;
	m_dAlertness = 0;
	m_bHostileByMagic = FALSE;
	m_iInactive = FALSE;
	m_bGhost = FALSE;
	m_bEthereal = FALSE;
	m_iDex = 0;
	m_iInt = 0;
	m_iStr = 0;
	m_iGender = -1;
	//}}AFX_DATA_INIT
}

CPlayerPropertyPageAttributes::~CPlayerPropertyPageAttributes()
{
}

void CPlayerPropertyPageAttributes::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPlayerPropertyPageAttributes)
	DDX_Control(pDX, IDC_COMBAT_PREF, m_CombatPref);
	DDX_Check(pDX, IDC_CAN_NAME_PLAYER, m_bCanNamePlayer);
	DDX_Text(pDX, IDC_HIT_POINTS_TOT, m_iHPTot);
	DDX_Text(pDX, IDC_HITPOINTS, m_iHPRem);
	DDX_Check(pDX, IDC_LIVING, m_bLiving);
	DDX_Text(pDX, IDC_PLAYERNAME, m_szName);
	DDX_Text(pDX, IDC_PLAYERTYPE, m_szType);
	DDX_Text(pDX, IDC_XPOS, m_iXPos);
	DDX_Text(pDX, IDC_YPOS, m_iYPos);
	DDX_Text(pDX, IDC_PLAYER_NUM, m_iPlayerNum);
	DDX_Text(pDX, IDC_MANA_TOT, m_iManaTot);
	DDX_Text(pDX, IDC_MANA_REM, m_iManaRem);
	DDX_Text(pDX, IDC_ALERTNESS, m_dAlertness);
	DDV_MinMaxDouble(pDX, m_dAlertness, 0, 100.0);
	DDX_Check(pDX, IDC_HOSTILE_BY_MAGIC, m_bHostileByMagic);
	DDX_Check(pDX, IDC_INACTIVE, m_iInactive);
	DDX_Check(pDX, IDC_GHOST, m_bGhost);
	DDX_Check(pDX, IDC_ETHEREAL, m_bEthereal);
	DDX_Text(pDX, IDC_DEX, m_iDex);
	DDX_Text(pDX, IDC_INT, m_iInt);
	DDX_Text(pDX, IDC_STR, m_iStr);
	DDX_Radio(pDX, IDC_GENDER, m_iGender);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPlayerPropertyPageAttributes, CPropertyPage)
	//{{AFX_MSG_MAP(CPlayerPropertyPageAttributes)
	ON_BN_CLICKED(IDC_COMBAT_PREF, OnCombatPref)
	ON_BN_CLICKED(IDC_LIVING, OnLiving)
	ON_EN_CHANGE(IDC_HITPOINTS, OnChangeHitpoints)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CPlayerPropertyPageAttributes::OnInitDialog() 
{
	m_CombatPref.AutoLoad( IDC_COMBAT_PREF, this );

	CPropertyPage::OnInitDialog();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPlayerPropertyPageAttributes::OnCombatPref() 
{
	CCombatPref dlg;
	dlg.m_iCombatPref = m_pPlayer->m_iCombatPref;
	dlg.m_iCombatMode = m_pPlayer->m_iCombatMode;
	dlg.m_iCombatFlee = m_pPlayer->m_iCombatFlee;
	dlg.m_iCombatSpell = m_pPlayer->m_iCombatSpell;
	dlg.m_iCombatCommand = m_pPlayer->m_iCombatCommand;
	dlg.m_iCombatMethod = m_pPlayer->m_iCombatMethod;
	dlg.m_iCombatWhom = m_pPlayer->m_iCombatWhom;
	dlg.m_pPlayers = &m_pPlayer->Parent->member;
	dlg.m_pPlayer = NULL;

	if (dlg.DoModal() == IDOK) {
		m_pPlayer->m_iCombatPref = dlg.m_iCombatPref;
		m_pPlayer->m_iCombatMode = dlg.m_iCombatMode;
		m_pPlayer->m_iCombatFlee = dlg.m_iCombatFlee;
		m_pPlayer->m_iCombatSpell = dlg.m_iCombatSpell;
		m_pPlayer->m_iCombatCommand = dlg.m_iCombatCommand;
		m_pPlayer->m_iCombatMethod = dlg.m_iCombatMethod;
		m_pPlayer->m_iCombatWhom = dlg.m_iCombatWhom;
	}
}

void CPlayerPropertyPageAttributes::OnLiving() 
{
	if (m_pPlayer->living > 0) m_pPlayer->event_queue->Add();
}

void CPlayerPropertyPageAttributes::OnChangeHitpoints() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	UpdateData( TRUE );
	m_pPlayerStats->m_iHPTot = m_iHPTot;
	m_pPlayerStats->m_iHP = m_iHPRem;
	if (m_pPlayerStats->m_hWnd != NULL) 
		m_pPlayerStats->UpdateData( FALSE );
	
	// TODO: Add your control notification handler code here
	
}

/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageStats property page

CPlayerPropertyPageStats::CPlayerPropertyPageStats() : CPropertyPage(CPlayerPropertyPageStats::IDD)
{
	//{{AFX_DATA_INIT(CPlayerPropertyPageStats)
	m_dLongRange = 0;
	m_dMagic = 0;
	m_dShortRange = 0;
	m_iFightSpeed = 0;
	m_iSpeed = 0;
	m_iHPTot = 0;
	m_iHP = 0;
	m_dLevel = 0;
	//}}AFX_DATA_INIT
}

CPlayerPropertyPageStats::~CPlayerPropertyPageStats()
{
}

void CPlayerPropertyPageStats::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPlayerPropertyPageStats)
	DDX_Text(pDX, IDC_EXPERIENCE_LR, m_dLongRange);
	DDX_Text(pDX, IDC_EXPERIENCE_M, m_dMagic);
	DDX_Text(pDX, IDC_EXPERIENCE_SR, m_dShortRange);
	DDX_Text(pDX, IDC_FIGHTSPEED, m_iFightSpeed);
	DDX_Text(pDX, IDC_SPEED, m_iSpeed);
	DDX_Text(pDX, IDC_HIT_POINTS_TOT, m_iHPTot);
	DDX_Text(pDX, IDC_HITPOINTS, m_iHP);
	DDX_Text(pDX, IDC_LEVEL, m_dLevel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPlayerPropertyPageStats, CPropertyPage)
	//{{AFX_MSG_MAP(CPlayerPropertyPageStats)
	ON_BN_CLICKED(IDC_SET_LEVEL, OnSetLevel)
	ON_EN_CHANGE(IDC_HITPOINTS, OnChangeHitpoints)
	ON_EN_CHANGE(IDC_EXPERIENCE_LR, OnChangeExperienceLr)
	ON_EN_CHANGE(IDC_EXPERIENCE_M, OnChangeExperienceM)
	ON_EN_CHANGE(IDC_EXPERIENCE_SR, OnChangeExperienceSr)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


BOOL CPlayerPropertyPageStats::OnKillActive() 
{

	return CPropertyPage::OnKillActive();
}


void CPlayerPropertyPageBuild::OnSetPosition() 
{
	// TODO: Add your control notification handler code here
	
}

#define XP_CURVE 1.5 

void CPlayerPropertyPageStats::OnSetLevel() 
{
	UpdateData( TRUE );
	// do something with m_dLevel to set experience
	m_pPlayer->SetLevel( (int) m_dLevel );

	m_dShortRange = m_pPlayer->m_dExpShortRange;
	m_dLongRange = m_pPlayer->m_dExpLongRange;
	m_dMagic = m_pPlayer->m_dExpMagic;
	m_dLevel= m_pPlayer->m_dLevel;
	m_pPlayerAttributes->m_iHPTot = m_pPlayer->m_iHPTot;
	m_iHPTot = m_pPlayer->m_iHPTot;

	m_pPlayerAttributes->UpdateData( FALSE );
	UpdateData( FALSE );
	
}

void CPlayerPropertyPageStats::OnChangeHitpoints() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.

	UpdateData( TRUE );
	m_pPlayerAttributes->m_iHPTot = m_iHPTot;
	m_pPlayerAttributes->m_iHPRem = m_iHP;
	m_pPlayerAttributes->UpdateData( FALSE );
	
	// TODO: Add your control notification handler code here
	
}


void CPlayerPropertyPageStats::OnChangeExperienceLr() 
{
	UpdateData( TRUE );
	m_pPlayer->m_dExpShortRange = m_dShortRange;
	m_pPlayer->m_dExpLongRange = m_dLongRange;
	m_pPlayer->m_dExpMagic = m_dMagic;
	m_pPlayer->CalculateLevels();
	m_dLevel= m_pPlayer->m_dLevel;
	m_pPlayerAttributes->m_iHPTot = m_pPlayer->m_iHPTot;
	m_iHPTot = m_pPlayer->m_iHPTot;
	UpdateData( FALSE );
	m_pPlayerAttributes->UpdateData( FALSE );
}

void CPlayerPropertyPageStats::OnChangeExperienceM() 
{
	UpdateData( TRUE );
	m_pPlayer->m_dExpShortRange = m_dShortRange;
	m_pPlayer->m_dExpLongRange = m_dLongRange;
	m_pPlayer->m_dExpMagic = m_dMagic;
	m_pPlayer->CalculateLevels();
	m_dLevel= m_pPlayer->m_dLevel;
	m_pPlayerAttributes->m_iHPTot = m_pPlayer->m_iHPTot;
	m_iHPTot = m_pPlayer->m_iHPTot;
	UpdateData( FALSE );
	m_pPlayerAttributes->UpdateData( FALSE );
}

void CPlayerPropertyPageStats::OnChangeExperienceSr() 
{
	UpdateData( TRUE );
	m_pPlayer->m_dExpShortRange = m_dShortRange;
	m_pPlayer->m_dExpLongRange = m_dLongRange;
	m_pPlayer->m_dExpMagic = m_dMagic;
	m_pPlayer->CalculateLevels();
	m_dLevel= m_pPlayer->m_dLevel;
	m_pPlayerAttributes->m_iHPTot = m_pPlayer->m_iHPTot;
	m_iHPTot = m_pPlayer->m_iHPTot;
	UpdateData( FALSE );
	m_pPlayerAttributes->UpdateData( FALSE );
}

/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageEquipment property page

CPlayerPropertyPageEquipment::CPlayerPropertyPageEquipment() : CPropertyPage(CPlayerPropertyPageEquipment::IDD)
{
	//{{AFX_DATA_INIT(CPlayerPropertyPageEquipment)
	//}}AFX_DATA_INIT
}

CPlayerPropertyPageEquipment::~CPlayerPropertyPageEquipment()
{
}

void CPlayerPropertyPageEquipment::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPlayerPropertyPageEquipment)
	DDX_Control(pDX, IDC_LIST_CHOICE, m_ListChoice);
	DDX_Control(pDX, IDC_ITEMS2, m_PlayerItems);
	DDX_Control(pDX, IDC_ITEMLIST, m_ItemList);
	DDX_Control(pDX, IDC_INUSE2, m_PlayerInUse);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPlayerPropertyPageEquipment, CPropertyPage)
	//{{AFX_MSG_MAP(CPlayerPropertyPageEquipment)
	ON_LBN_DBLCLK(IDC_INUSE2, OnDblclkInuse2)
	ON_LBN_DBLCLK(IDC_ITEMLIST, OnDblclkItemlist)
	ON_LBN_DBLCLK(IDC_ITEMS2, OnDblclkItems2)
	ON_LBN_SETFOCUS(IDC_INUSE2, OnSetfocusInuse2)
	ON_LBN_SETFOCUS(IDC_ITEMLIST, OnSetfocusItemlist)
	ON_LBN_SETFOCUS(IDC_ITEMS2, OnSetfocusItems2)
	ON_BN_CLICKED(IDC_DEL, OnDel)
	ON_CBN_SELCHANGE(IDC_LIST_CHOICE, OnSelchangeListChoice)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

extern CObList weaponlist, armourlist, scenerylist, MagicList, TrapList, MiscList;

extern CObList weaponlist, armourlist, MiscList, SpellList;
BOOL CPlayerPropertyPageEquipment::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	unsigned int access = 0x0; // no removes or additions
	m_ItemList.ShowWindow( SW_SHOW );
	m_ItemList.InitialEntries( &weaponlist, access );

	m_ListChoice.SetCurSel( 2 );
	
	// add player's items and those in use
	access = CAN_RECEIVE | REMOVE_ON_XFER;
	m_PlayerItems.InitialEntries( &(m_pPlayer->m_pBag->Items()), access );
	m_PlayerInUse.InitialEntries( &(m_pPlayer->Using), access );
	m_PlayerInUse.player = m_PlayerItems.player = m_pPlayer;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPlayerPropertyPageEquipment::OnDblclkInuse2() 
{
	int iWhich = m_PlayerInUse.GetCurSel();
	if (iWhich == LB_ERR) return;
	Object *pObject = (Object *) m_PlayerInUse.GetItemData( iWhich );
	int state = m_PlayerInUse.CanRemove( pObject );
	if (m_PlayerItems.CanAdd( pObject )) {
		m_PlayerInUse.Remove( pObject );
		m_PlayerItems.Add( pObject, state );
	}
}

void CPlayerPropertyPageEquipment::OnDblclkItemlist() 
{
	int iWhich = m_ItemList.GetCurSel();
	if (iWhich == LB_ERR) return;
	Object *pObject = (Object *) m_ItemList.GetItemData( iWhich );
	int state = m_ItemList.CanRemove( pObject );
	if (m_PlayerItems.CanAdd( pObject )) {
		m_ItemList.Remove( pObject );
		m_PlayerItems.Add( pObject, state );
	}
}

void CPlayerPropertyPageEquipment::OnDblclkItems2() 
{
	int iWhich = m_PlayerItems.GetCurSel();
	if (iWhich == LB_ERR) return;
	Object *pObject = (Object *) m_PlayerItems.GetItemData( iWhich );
	int state = m_PlayerItems.CanRemove( pObject );
	if (m_PlayerInUse.CanAdd( pObject )) {
		m_PlayerItems.Remove( pObject );
		m_PlayerInUse.Add( pObject, state );
	}
}

void CPlayerPropertyPageEquipment::OnSetfocusInuse2() 
{
	((CListBox *)GetDlgItem( IDC_ITEMLIST ))->SetCurSel( -1 );
	((CListBox *)GetDlgItem( IDC_ITEMS2 ))->SetCurSel( -1 );
}

void CPlayerPropertyPageEquipment::OnSetfocusItemlist() 
{
	((CListBox *)GetDlgItem( IDC_INUSE2 ))->SetCurSel( -1 );
	((CListBox *)GetDlgItem( IDC_ITEMS2 ))->SetCurSel( -1 );
}

void CPlayerPropertyPageEquipment::OnSetfocusItems2() 
{
	((CListBox *)GetDlgItem( IDC_INUSE2 ))->SetCurSel( -1 );
	((CListBox *)GetDlgItem( IDC_ITEMLIST ))->SetCurSel( -1 );
}

void CPlayerPropertyPageEquipment::OnDel() 
{
	int iWhich = m_PlayerItems.GetCurSel();
	if (iWhich != LB_ERR) {
		Object *pObject = (Object *) m_PlayerItems.GetItemData( iWhich );
		m_PlayerItems.Remove( pObject );
	}

	iWhich = m_PlayerInUse.GetCurSel();
	if (iWhich != LB_ERR) {
		Object *pObject = (Object *) m_PlayerInUse.GetItemData( iWhich );
		m_PlayerInUse.Remove( pObject );
	}
}

void CPlayerPropertyPageEquipment::OnSelchangeListChoice() 
{
	int iWhich = m_ListChoice.GetCurSel();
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
			CWnd *pWndControl = GetDlgItem( IDC_ITEMLIST );
			if (pWndControl != NULL) { // detach it
				pWndControl->UnsubclassWindow();
			}
				
			m_ItemList.SubclassDlgItem( IDC_ITEMLIST, this );
			unsigned int access = 0x0; // no removes or additions
			m_ItemList.InitialEntries( pList, access );
		}
	}
	
}
/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageSpells property page

CPlayerPropertyPageSpells::CPlayerPropertyPageSpells() : CPropertyPage(CPlayerPropertyPageSpells::IDD)
{
	//{{AFX_DATA_INIT(CPlayerPropertyPageSpells)
	m_fAir = 0.0f;
	m_fEarth = 0.0f;
	m_fFire = 0.0f;
	m_fWater = 0.0f;
	//}}AFX_DATA_INIT
}

CPlayerPropertyPageSpells::~CPlayerPropertyPageSpells()
{
}

void CPlayerPropertyPageSpells::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPlayerPropertyPageSpells)
	DDX_Control(pDX, IDC_SPELLS_KNOWN, m_SpellsKnown);
	DDX_Control(pDX, IDC_SPELLS_AVAILABLE, m_SpellsAvailable);
	DDX_Text(pDX, IDC_AIR, m_fAir);
	DDX_Text(pDX, IDC_EARTH, m_fEarth);
	DDX_Text(pDX, IDC_FIRE, m_fFire);
	DDX_Text(pDX, IDC_WATER, m_fWater);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPlayerPropertyPageSpells, CPropertyPage)
	//{{AFX_MSG_MAP(CPlayerPropertyPageSpells)
	ON_BN_CLICKED(IDC_DELETE, OnDelete)
	ON_LBN_DBLCLK(IDC_SPELLS_AVAILABLE, OnDblclkSpellsAvailable)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


BOOL CPlayerPropertyPageSpells::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// add spell lists
	unsigned int access = 0x0; // no removes or additions
	m_SpellsAvailable.InitialEntries( &SpellList, access );

	access = CAN_RECEIVE | REMOVE_ON_XFER; // removes and additions
	m_SpellsKnown.InitialEntries( &(m_pPlayer->magic->m_SpellsKnown), access );

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPlayerPropertyPageSpells::OnDelete() 
{
	int iWhich = m_SpellsKnown.GetCurSel();
	if ( iWhich != LB_ERR ) {
		Object *pObj = (Object *) m_SpellsKnown.GetItemData( iWhich );
		if (m_SpellsKnown.CanRemove( pObj )) m_SpellsKnown.Remove( pObj );

		// remove it from spell list
		POSITION pos = m_pPlayer->magic->m_SpellsKnown.GetHeadPosition();
		while ( pos != NULL ) {
			POSITION pos2 = pos;
			Object *pObj2 = (Object *) m_pPlayer->magic->m_SpellsKnown.GetNext( pos );
			if (pObj2 == pObj) m_pPlayer->magic->m_SpellsKnown.RemoveAt( pos2 );
		}

		// remove it from CanEverUse list
		pos = m_pPlayer->CanEverUse.GetHeadPosition();
		while ( pos != NULL) {
			POSITION pos2 = pos;
			Object *pObj2 = (Object *) m_pPlayer->CanEverUse.GetNext( pos );
			if (pObj2 == pObj) m_pPlayer->CanEverUse.RemoveAt( pos2 );
		}

		delete pObj;
	}
}

void CPlayerPropertyPageSpells::OnDblclkSpellsAvailable() 
{
	int iWhich = m_SpellsAvailable.GetCurSel();
	if (iWhich == LB_ERR) return;
	Object *pObject = (Object *) m_SpellsAvailable.GetItemData( iWhich );
	int state = m_SpellsAvailable.CanRemove( pObject );
	Spell *pSpell = (Spell *) pObject->Duplicate();
	if (m_SpellsKnown.CanAdd( (Object *) pSpell )) {
		m_SpellsKnown.Add( (Object *) pSpell, state );
	} else {
		delete pSpell;
	}
}

BOOL CPlayerPropertyPageSpells::OnKillActive() 
{
	if (!m_pPlayer->magic->m_SpellsKnown.IsEmpty() || m_fFire > 0.0 || m_fEarth > 0.0 || m_fAir > 0.0 || m_fWater > 0.0)
		m_pPlayer->CalculateLevels();
	UpdateData( TRUE );
	
	return CPropertyPage::OnKillActive();
}


/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageBuild property page

CPlayerPropertyPageBuild::CPlayerPropertyPageBuild() : CPropertyPage(CPlayerPropertyPageBuild::IDD)
{
	//{{AFX_DATA_INIT(CPlayerPropertyPageBuild)
	m_szActionDesc = _T("");
	m_iActionNum = 0;
	m_szNodeName = _T("");
	m_iStoreNum = 0;
	m_bAttackRandoms = FALSE;
	m_iDefendX = 0;
	m_iDefendY = 0;
	m_szDeathNode = _T("");
	m_szFileName = _T("");
	m_bStayInPlace = FALSE;
	m_iStayX = 0;
	m_iStayY = 0;
	m_iDeathKey = 0;
	m_szDeathKeyDesc = _T("");
	m_iDeathKeyVal = 0;
	//}}AFX_DATA_INIT
}

CPlayerPropertyPageBuild::~CPlayerPropertyPageBuild()
{
}

void CPlayerPropertyPageBuild::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPlayerPropertyPageBuild)
	DDX_Control(pDX, IDC_NO_ACTION, m_NoAction);
	DDX_Text(pDX, IDC_ACTION_DESCRIPTION, m_szActionDesc);
	DDX_Text(pDX, IDC_ACTION_NUMBER, m_iActionNum);
	DDX_Text(pDX, IDC_MESSAGENODENAME, m_szNodeName);
	DDX_Text(pDX, IDC_STORE_NUMBER, m_iStoreNum);
	DDX_Check(pDX, IDC_ATTACK_RANDOMS, m_bAttackRandoms);
	DDX_Text(pDX, IDC_DEFENDX, m_iDefendX);
	DDX_Text(pDX, IDC_DEFENDY, m_iDefendY);
	DDX_Text(pDX, IDC_DEATHNODENAME, m_szDeathNode);
	DDX_Text(pDX, IDC_MESSAGEFILENAME, m_szFileName);
	DDX_Check(pDX, IDC_STAY_IN_PLACE, m_bStayInPlace);
	DDX_Text(pDX, IDC_STAYX, m_iStayX);
	DDX_Text(pDX, IDC_STAYY, m_iStayY);
	DDX_Text(pDX, IDC_DEATH_KEY, m_iDeathKey);
	DDX_Text(pDX, IDC_DEATH_KEY_DESC, m_szDeathKeyDesc);
	DDX_Text(pDX, IDC_DEATH_VAL, m_iDeathKeyVal);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPlayerPropertyPageBuild, CPropertyPage)
	//{{AFX_MSG_MAP(CPlayerPropertyPageBuild)
	ON_BN_CLICKED(IDC_ATTACK_ACTION, OnAttackAction)
	ON_BN_CLICKED(IDC_NO_ACTION, OnNoAction)
	ON_BN_CLICKED(IDC_NONSTANDARD_ACTION, OnNonstandardAction)
	ON_BN_CLICKED(IDC_TALK_ACTION, OnTalkAction)
	ON_BN_CLICKED(IDC_ADD_ACTION, OnAddAction)
	ON_BN_CLICKED(IDC_SET_POSITION, OnSetPosition)
	ON_BN_CLICKED(IDC_PLAYER_MOVES, OnPlayerMoves)
	ON_EN_CHANGE(IDC_DEATH_KEY, OnChangeDeathKey)
	ON_BN_CLICKED(IDC_DEATH_KEY_NEW, OnDeathKeyNew)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BOOL CPlayerPropertyPageBuild::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	CheckRadioButton( IDC_NO_ACTION, IDC_NONSTANDARD_ACTION, IDC_NO_ACTION + m_iAlertedAction );

	UpdateButtons();
	UpdateData( FALSE );
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPlayerPropertyPageBuild::OnAddAction() 
{
	AfxMessageBox("Not yet implemented");
}

void CPlayerPropertyPageBuild::UpdateButtons() {
	m_iAlertedAction = GetCheckedRadioButton( IDC_NO_ACTION, IDC_NONSTANDARD_ACTION ) - IDC_NO_ACTION;

	if (m_iAlertedAction != 3) { // NONSTANDARD
		GetDlgItem( IDC_ACTION_NUMBER )->EnableWindow( FALSE );
		GetDlgItem( IDC_ACTION_DESCRIPTION )->EnableWindow( FALSE );
		GetDlgItem( IDC_ADD_ACTION )->EnableWindow( FALSE );
	} else {
		GetDlgItem( IDC_ACTION_NUMBER )->EnableWindow( TRUE );
		GetDlgItem( IDC_ACTION_DESCRIPTION )->EnableWindow( TRUE );
		GetDlgItem( IDC_ADD_ACTION )->EnableWindow( TRUE );
	}
}

void CPlayerPropertyPageBuild::OnAttackAction() 
{
	UpdateButtons();
}

void CPlayerPropertyPageBuild::OnNoAction() 
{
	UpdateButtons();
}

void CPlayerPropertyPageBuild::OnNonstandardAction() 
{
	UpdateButtons();
}

void CPlayerPropertyPageBuild::OnTalkAction() 
{
	UpdateButtons();
}

void CPlayerPropertyPageBuild::OnPlayerMoves() 
{
	CPlayerMoves dlg( m_pPlayer );
	dlg.DoModal();	
}

void CPlayerPropertyPageBuild::OnChangeDeathKey() 
{
	UpdateData( TRUE );
	GetKeys();
}

void CPlayerPropertyPageBuild::OnDeathKeyNew() 
{
	CKeyList dlg;
	dlg.DoModal();
	GetKeys();
}

void CPlayerPropertyPageBuild::GetKeys() {
	// set up list of key numbers
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CObList &KeyList = pMainFrame->m_KeyList;
	POSITION POS = KeyList.GetHeadPosition();
	int iFound = 0;
	while (POS != NULL) {
		KeyStorage *pKey = (KeyStorage *) KeyList.GetNext( POS );
		if (pKey->m_iKeyNum == m_iDeathKey) {
			m_szDeathKeyDesc = pKey->m_szDesc;
			POS = NULL;
			iFound = 1;
		}
	}
	if (!iFound) m_szDeathKeyDesc = CString("");

	UpdateData( FALSE );
}

/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageCombat property page

IMPLEMENT_DYNCREATE(CPlayerPropertyPageCombat, CPropertyPage)

CPlayerPropertyPageCombat::CPlayerPropertyPageCombat() : CPropertyPage(CPlayerPropertyPageCombat::IDD)
{
	//{{AFX_DATA_INIT(CPlayerPropertyPageCombat)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CPlayerPropertyPageCombat::~CPlayerPropertyPageCombat()
{
}

void CPlayerPropertyPageCombat::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPlayerPropertyPageCombat)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPlayerPropertyPageCombat, CPropertyPage)
	//{{AFX_MSG_MAP(CPlayerPropertyPageCombat)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageCombat message handlers

