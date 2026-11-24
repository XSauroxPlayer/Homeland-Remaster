// DrawBridgeProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "DrawBridgeProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDrawBridgeProp property page

IMPLEMENT_DYNCREATE(CDrawBridgeProp, CPropertyPage)

CDrawBridgeProp::CDrawBridgeProp() : CPropertyPage(CDrawBridgeProp::IDD)
{
	//{{AFX_DATA_INIT(CDrawBridgeProp)
	m_iOpen = FALSE;
	//}}AFX_DATA_INIT
}

CDrawBridgeProp::~CDrawBridgeProp()
{
}

void CDrawBridgeProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDrawBridgeProp)
	DDX_Check(pDX, IDC_OPEN, m_iOpen);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDrawBridgeProp, CPropertyPage)
	//{{AFX_MSG_MAP(CDrawBridgeProp)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDrawBridgeProp message handlers
