// CaltropProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "CaltropProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCaltropProp property page

IMPLEMENT_DYNCREATE(CCaltropProp, CPropertyPage)

CCaltropProp::CCaltropProp() : CPropertyPage(CCaltropProp::IDD)
{
	//{{AFX_DATA_INIT(CCaltropProp)
	m_bPoisoned = FALSE;
	m_iKeyNum = 0;
	m_iSignal = 0;
	//}}AFX_DATA_INIT
}

CCaltropProp::~CCaltropProp()
{
}

void CCaltropProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCaltropProp)
	DDX_Check(pDX, IDC_POISONED, m_bPoisoned);
	DDX_Text(pDX, IDC_KEYNUM, m_iKeyNum);
	DDX_Text(pDX, IDC_SIGNAL, m_iSignal);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCaltropProp, CPropertyPage)
	//{{AFX_MSG_MAP(CCaltropProp)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCaltropProp message handlers

