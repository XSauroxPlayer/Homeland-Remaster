// FloorChangeProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "FloorChangeProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFloorChangeProp property page

IMPLEMENT_DYNCREATE(CFloorChangeProp, CPropertyPage)

CFloorChangeProp::CFloorChangeProp() : CPropertyPage(CFloorChangeProp::IDD)
{
	//{{AFX_DATA_INIT(CFloorChangeProp)
	m_iFloor = 0;
	//}}AFX_DATA_INIT
}

CFloorChangeProp::~CFloorChangeProp()
{
}

void CFloorChangeProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFloorChangeProp)
	DDX_Text(pDX, IDC_FLOOR, m_iFloor);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFloorChangeProp, CPropertyPage)
	//{{AFX_MSG_MAP(CFloorChangeProp)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFloorChangeProp message handlers
