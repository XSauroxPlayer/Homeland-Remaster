// StairsProp.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "StairsProp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CStairsProp property page

IMPLEMENT_DYNCREATE(CStairsProp, CPropertyPage)

CStairsProp::CStairsProp() : CPropertyPage(CStairsProp::IDD)
{
	//{{AFX_DATA_INIT(CStairsProp)
	m_szWorldFileName = _T("");
	m_iXPos = 0;
	m_iYPos = 0;
	m_bUp = FALSE;
	//}}AFX_DATA_INIT
}

CStairsProp::~CStairsProp()
{
}

void CStairsProp::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStairsProp)
	DDX_Text(pDX, IDC_WORLD_FILE_NAME, m_szWorldFileName);
	DDX_Text(pDX, IDC_XPOS, m_iXPos);
	DDX_Text(pDX, IDC_YPOS, m_iYPos);
	DDX_Check(pDX, IDC_UP, m_bUp);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CStairsProp, CPropertyPage)
	//{{AFX_MSG_MAP(CStairsProp)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStairsProp message handlers
