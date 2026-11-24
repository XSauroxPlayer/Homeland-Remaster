// LightSourceProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "LightSourceProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLightSourceProp dialog


IMPLEMENT_DYNCREATE(CLightSourceProp, CPropertyPage)
CLightSourceProp::CLightSourceProp() : CPropertyPage(CLightSourceProp::IDD)
{
	//{{AFX_DATA_INIT(CLightSourceProp)
	m_iType = 0;
	m_dDecayLength = 0.0;
	m_dFrequency = 0.0;
	m_iLifetime = 0;
	m_iIntensity = 0;
	m_bOn = FALSE;
	m_bUseable = FALSE;
	//}}AFX_DATA_INIT
}

CLightSourceProp::~CLightSourceProp()
{
}

void CLightSourceProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLightSourceProp)
	DDX_Text(pDX, IDC_TYPE, m_iType);
	DDX_Text(pDX, IDC_DECAY_LENGTH, m_dDecayLength);
	DDX_Text(pDX, IDC_FREQUENCY, m_dFrequency);
	DDX_Text(pDX, IDC_LIFETIME, m_iLifetime);
	DDX_Text(pDX, IDC_INTENSITY, m_iIntensity);
	DDX_Check(pDX, IDC_ON, m_bOn);
	DDX_Check(pDX, IDC_USEABLE, m_bUseable);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLightSourceProp, CPropertyPage)
	//{{AFX_MSG_MAP(CLightSourceProp)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLightSourceProp message handlers
