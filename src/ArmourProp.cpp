// ArmourProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "ArmourProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CArmourProp property page

IMPLEMENT_DYNCREATE(CArmourProp, CPropertyPage)

CArmourProp::CArmourProp() : CPropertyPage(CArmourProp::IDD)
{
	//{{AFX_DATA_INIT(CArmourProp)
	m_iAbsorb = 0;
	m_iSpeed = 0;
	//}}AFX_DATA_INIT
}

CArmourProp::~CArmourProp()
{
}

void CArmourProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CArmourProp)
	DDX_Text(pDX, IDC_ABSORB, m_iAbsorb);
	DDV_MinMaxInt(pDX, m_iAbsorb, 0, 100);
	DDX_Text(pDX, IDC_SPEED, m_iSpeed);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CArmourProp, CPropertyPage)
	//{{AFX_MSG_MAP(CArmourProp)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CArmourProp message handlers
