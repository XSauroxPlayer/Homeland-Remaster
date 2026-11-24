// LeverPropP.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "LeverPropP.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLeverProp property page

IMPLEMENT_DYNCREATE(CLeverProp, CPropertyPage)

CLeverProp::CLeverProp() : CPropertyPage(CLeverProp::IDD)
{
	//{{AFX_DATA_INIT(CLeverProp)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CLeverProp::~CLeverProp()
{
}

void CLeverProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLeverProp)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLeverProp, CPropertyPage)
	//{{AFX_MSG_MAP(CLeverProp)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLeverProp message handlers
