// WeaponProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "WeaponProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWeaponProp property page

IMPLEMENT_DYNCREATE(CWeaponProp, CPropertyPage)

CWeaponProp::CWeaponProp() : CPropertyPage(CWeaponProp::IDD)
{
	//{{AFX_DATA_INIT(CWeaponProp)
	m_iDamBase = 0;
	m_iDamRange = 0;
	m_iSpeed = 0;
	m_iStun = 0;
	m_iToHit = 0;
	//}}AFX_DATA_INIT
}

CWeaponProp::~CWeaponProp()
{
}

void CWeaponProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWeaponProp)
	DDX_Text(pDX, IDC_DAM_BASE, m_iDamBase);
	DDX_Text(pDX, IDC_DAM_RANGE, m_iDamRange);
	DDX_Text(pDX, IDC_SPEED, m_iSpeed);
	DDX_Text(pDX, IDC_STUN, m_iStun);
	DDX_Text(pDX, IDC_TO_HIT, m_iToHit);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWeaponProp, CPropertyPage)
	//{{AFX_MSG_MAP(CWeaponProp)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWeaponProp message handlers

