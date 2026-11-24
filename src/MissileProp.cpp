// MissileProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "MissileProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMissileProp property page

IMPLEMENT_DYNCREATE(CMissileProp, CPropertyPage)

CMissileProp::CMissileProp() : CPropertyPage(CMissileProp::IDD)
{
	//{{AFX_DATA_INIT(CMissileProp)
	m_iTimeInterval = 0;
	m_bActive = FALSE;
	m_iType = -1;
	m_iMissileType = -1;
	//}}AFX_DATA_INIT
}

CMissileProp::~CMissileProp()
{
}

void CMissileProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMissileProp)
	DDX_Text(pDX, IDC_TIME_INTERVAL, m_iTimeInterval);
	DDX_Check(pDX, IDC_ACTIVE, m_bActive);
	DDX_Radio(pDX, IDC_STRAIGHT, m_iType);
	DDX_Radio(pDX, IDC_ARROW1, m_iMissileType);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMissileProp, CPropertyPage)
	//{{AFX_MSG_MAP(CMissileProp)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMissileProp message handlers
