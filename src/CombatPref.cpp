// CombatPref.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "CombatPref.h"
#include "CombatDefs.h"
#include "Object.h"

#define MCX_CheckRadioButton

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CCombatPref dialog


CCombatPref::CCombatPref(CWnd* pParent /*=NULL*/)
	: CDialog(CCombatPref::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCombatPref)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_iCombatPref = 0;
	m_iCombatMode = 0;
	m_iCombatFlee = 0;
	m_iCombatSpell = 0;
	m_iCombatCommand = 0;
	m_iCombatWhom = 0;
}


void CCombatPref::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCombatPref)
	DDX_Control(pDX, IDC_WHICH_PLAYER, m_WhichPlayer);
	DDX_Control(pDX, IDC_WHOM_EVADE, m_Whom);
	DDX_Control(pDX, IDC_PROTECT, m_Protect);
	DDX_Control(pDX, IDC_FLEE, m_Flee);
	DDX_Control(pDX, IDC_WEAKEST, m_Weakest);
	DDX_Control(pDX, IDC_EVADE, m_Evade);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCombatPref, CDialog)
	//{{AFX_MSG_MAP(CCombatPref)
	ON_BN_CLICKED(IDC_CLOSE_COMBAT, OnCloseCombat)
	ON_BN_CLICKED(IDC_EVADE, OnEvade)
	ON_BN_CLICKED(IDC_NEARSEST_OTHER, OnNearsestOther)
	ON_BN_CLICKED(IDC_ANYONE, OnAnyone)
	ON_BN_CLICKED(IDC_NEAREST, OnNearest)
	ON_BN_CLICKED(IDC_RANDOM, OnRandom)
	ON_BN_CLICKED(IDC_STRONGEST, OnStrongest)
	ON_BN_CLICKED(IDC_WEAKEST, OnWeakest)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCombatPref message handlers

BOOL CCombatPref::OnInitDialog() 
{
	CDialog::OnInitDialog();
	

	// these options are not working yet
	GetDlgItem( IDC_FLEE )->EnableWindow( FALSE );
	GetDlgItem( IDC_PROTECT )->EnableWindow( FALSE );
	GetDlgItem( IDC_ATTACK )->EnableWindow( FALSE );
	GetDlgItem( IDC_BALANCE )->EnableWindow( FALSE );

	CheckRadioButton( IDC_EVADE, IDC_CLOSE_COMBAT, IDC_EVADE + m_iCombatPref );
	CheckRadioButton( IDC_WEAKEST, IDC_RANDOM, IDC_WEAKEST + m_iCombatMode );
	CheckRadioButton( IDC_PROTECT, IDC_BALANCE, IDC_PROTECT + m_iCombatSpell );
	CheckRadioButton( IDC_WHOM_EVADE, IDC_ANYONE, IDC_WHOM_EVADE + m_iCombatWhom );
	CheckRadioButton( IDC_DEFENSIVE, IDC_BERSERKER, IDC_DEFENSIVE + m_iCombatMethod );
	m_Flee.SetCheck( m_iCombatFlee );
	GetDlgItem( IDC_NEARSEST_OTHER )->EnableWindow( FALSE );
	m_WhichPlayer.EnableWindow( m_iCombatMode == NEAREST_OTHER );

	/*
	// initialize drop-down combo for defend another
	POSITION pos = m_pPlayers->GetHeadPosition();
	int iSaveOld = 0;
	while (pos != NULL) {
		Object *pObject = (Object *) m_pPlayers->GetNext( pos );
		int iWhich;
		iWhich = m_WhichPlayer.AddString( pObject->GetSpecialName() );
		if (m_pPlayer == pObject) iSaveOld = iWhich;
		m_WhichPlayer.SetItemDataPtr( iWhich, pObject );
	}
	m_WhichPlayer.SetCurSel( iSaveOld );
	*/

	if (m_iCombatPref == EVADE_ATTACK) OnEvade();

	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CCombatPref::OnOK() 
{
	m_iCombatPref = GetCheckedRadioButton( IDC_EVADE, IDC_CLOSE_COMBAT ) - IDC_EVADE;
	m_iCombatMode = GetCheckedRadioButton( IDC_WEAKEST, IDC_RANDOM ) - IDC_WEAKEST;
	m_iCombatSpell = GetCheckedRadioButton( IDC_PROTECT, IDC_BALANCE ) - IDC_PROTECT;
	m_iCombatWhom = GetCheckedRadioButton( IDC_WHOM_EVADE, IDC_ANYONE ) - IDC_WHOM_EVADE;
	m_iCombatMethod = GetCheckedRadioButton( IDC_DEFENSIVE, IDC_BERSERKER ) - IDC_DEFENSIVE;
	m_iCombatFlee = m_Flee.GetCheck();

	//m_pPlayer = (CObject *) m_WhichPlayer.GetItemDataPtr( m_WhichPlayer.GetCurSel() );

	CDialog::OnOK();
}

void CCombatPref::OnCloseCombat() 
{
	GetDlgItem( IDC_DEFENSIVE )->EnableWindow( TRUE );
	GetDlgItem( IDC_NORMAL )->EnableWindow( TRUE );
	GetDlgItem( IDC_BERSERKER )->EnableWindow( TRUE );
}

void CCombatPref::OnEvade() 
{
	GetDlgItem( IDC_DEFENSIVE )->EnableWindow( FALSE );
	GetDlgItem( IDC_NORMAL )->EnableWindow( FALSE );
	GetDlgItem( IDC_BERSERKER )->EnableWindow( FALSE );
}

void CCombatPref::OnNearsestOther() 
{
	m_WhichPlayer.EnableWindow( TRUE );
}

void CCombatPref::OnAnyone() 
{
	m_WhichPlayer.EnableWindow( FALSE );
}

void CCombatPref::OnNearest() 
{
	m_WhichPlayer.EnableWindow( FALSE );
}

void CCombatPref::OnRandom() 
{
	m_WhichPlayer.EnableWindow( FALSE );
}

void CCombatPref::OnStrongest() 
{
	m_WhichPlayer.EnableWindow( FALSE );
}

void CCombatPref::OnWeakest() 
{
	m_WhichPlayer.EnableWindow( FALSE );
}
