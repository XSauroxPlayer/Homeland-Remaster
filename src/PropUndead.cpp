// PropUndead.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "PropUndead.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPropUndead property page

IMPLEMENT_DYNCREATE(CPropUndead, CPropertyPage)

CPropUndead::CPropUndead() : CPropertyPage(CPropUndead::IDD)
{
	//{{AFX_DATA_INIT(CPropUndead)
	m_iResistFire = 0;
	//}}AFX_DATA_INIT
}

CPropUndead::~CPropUndead()
{
}

void CPropUndead::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPropUndead)
	DDX_Text(pDX, IDC_RESIST_FIRE, m_iResistFire);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPropUndead, CPropertyPage)
	//{{AFX_MSG_MAP(CPropUndead)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPropUndead message handlers
