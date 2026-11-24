// MagicProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "MagicProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMagicProp property page

IMPLEMENT_DYNCREATE(CMagicProp, CPropertyPage)

CMagicProp::CMagicProp() : CPropertyPage(CMagicProp::IDD)
{
	//{{AFX_DATA_INIT(CMagicProp)
	m_iCharmed = 0;
	m_iConfused = 0;
	m_iEtheral = 0;
	m_iFrozen = 0;
	m_iGrounded = 0;
	m_iHaste = 0;
	m_iInvis = 0;
	m_iLevitate = 0;
	m_iLight = 0;
	m_iMindSense = 0;
	m_iMindShield = 0;
	m_iPoison = 0;
	m_iStr = 0;
	m_bMagic = FALSE;
	m_iColdDam = 0;
	m_iColdProt = 0;
	m_iFireDam = 0;
	m_iFireProt = 0;
	m_iShockDam = 0;
	m_iRegeneration = 0;
	m_szImageName = _T("");
	m_iMagicProt = 0;
	m_iDex = 0;
	m_iInt = 0;
	m_iStoned = 0;
	m_iEarthProt = 0;
	//}}AFX_DATA_INIT
}

CMagicProp::~CMagicProp()
{
}

void CMagicProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMagicProp)
	DDX_Text(pDX, IDC_CHARMED, m_iCharmed);
	DDV_MinMaxInt(pDX, m_iCharmed, -100, 100);
	DDX_Text(pDX, IDC_Confused, m_iConfused);
	DDV_MinMaxInt(pDX, m_iConfused, -100, 100);
	DDX_Text(pDX, IDC_ETHERAL, m_iEtheral);
	DDV_MinMaxInt(pDX, m_iEtheral, 0, 100);
	DDX_Text(pDX, IDC_Frozen, m_iFrozen);
	DDV_MinMaxInt(pDX, m_iFrozen, -100, 100);
	DDX_Text(pDX, IDC_GROUND, m_iGrounded);
	DDV_MinMaxInt(pDX, m_iGrounded, 0, 100);
	DDX_Text(pDX, IDC_HASTE, m_iHaste);
	DDV_MinMaxInt(pDX, m_iHaste, -100, 100);
	DDX_Text(pDX, IDC_INVIS, m_iInvis);
	DDV_MinMaxInt(pDX, m_iInvis, 0, 100);
	DDX_Text(pDX, IDC_LEVITATE, m_iLevitate);
	DDV_MinMaxInt(pDX, m_iLevitate, 0, 100);
	DDX_Text(pDX, IDC_LIGHT, m_iLight);
	DDV_MinMaxInt(pDX, m_iLight, 0, 100);
	DDX_Text(pDX, IDC_MIND_SENSE, m_iMindSense);
	DDV_MinMaxInt(pDX, m_iMindSense, 0, 100);
	DDX_Text(pDX, IDC_MIND_SHIELD, m_iMindShield);
	DDV_MinMaxInt(pDX, m_iMindShield, 0, 100);
	DDX_Text(pDX, IDC_POISON, m_iPoison);
	DDV_MinMaxInt(pDX, m_iPoison, -100, 100);
	DDX_Text(pDX, IDC_STRENGTH, m_iStr);
	DDV_MinMaxInt(pDX, m_iStr, -100, 100);
	DDX_Check(pDX, IDC_MAGIC, m_bMagic);
	DDX_Text(pDX, IDC_COLD_DAM, m_iColdDam);
	DDV_MinMaxInt(pDX, m_iColdDam, 0, 100);
	DDX_Text(pDX, IDC_COLD_PROT, m_iColdProt);
	DDV_MinMaxInt(pDX, m_iColdProt, 0, 100);
	DDX_Text(pDX, IDC_FIRE_DAM, m_iFireDam);
	DDV_MinMaxInt(pDX, m_iFireDam, 0, 100);
	DDX_Text(pDX, IDC_FIRE, m_iFireProt);
	DDV_MinMaxInt(pDX, m_iFireProt, 0, 100);
	DDX_Text(pDX, IDC_SHOCK, m_iShockDam);
	DDV_MinMaxInt(pDX, m_iShockDam, 0, 100);
	DDX_Text(pDX, IDC_REGENERATION, m_iRegeneration);
	DDV_MinMaxInt(pDX, m_iRegeneration, -100, 100);
	DDX_Text(pDX, IDC_BITMAP, m_szImageName);
	DDX_Text(pDX, IDC_MAGIC_PROT, m_iMagicProt);
	DDV_MinMaxInt(pDX, m_iMagicProt, 0, 100);
	DDX_Text(pDX, IDC_DEX, m_iDex);
	DDV_MinMaxInt(pDX, m_iDex, -100, 100);
	DDX_Text(pDX, IDC_INT, m_iInt);
	DDV_MinMaxInt(pDX, m_iInt, -100, 100);
	DDX_Text(pDX, IDC_STONED, m_iStoned);
	DDX_Text(pDX, IDC_EARTH_PROT, m_iEarthProt);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMagicProp, CPropertyPage)
	//{{AFX_MSG_MAP(CMagicProp)
	ON_BN_CLICKED(IDC_MAGIC, OnMagic)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMagicProp message handlers

void CMagicProp::OnMagic() 
{
	UpdateData( TRUE );

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->EnableWindow( m_bMagic );
		pWnd = pWnd->GetWindow( GW_HWNDNEXT );
	}

	GetDlgItem( IDC_MAGIC )->EnableWindow( TRUE );
	
}

BOOL CMagicProp::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	OnMagic(); // sets windows
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
