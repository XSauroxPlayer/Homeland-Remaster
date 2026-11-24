// NewBuilding.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "NewBuilding.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNewBuilding dialog


CNewBuilding::CNewBuilding(const int &l, const int &t, const int &w, const int &h, CWnd* pParent /*=NULL*/)
	: CDialog(CNewBuilding::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNewBuilding)
	m_BuildingName = _T("");
	m_XPos = 0;
	m_YPos = 0;
	//}}AFX_DATA_INIT
	left = l;
	top = t;
	width = w;
	height = h;
}


void CNewBuilding::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNewBuilding)
	DDX_Text(pDX, IDC_BUILDING_NAME, m_BuildingName);
	DDX_Text(pDX, IDC_XPOS, m_XPos);
	DDX_Text(pDX, IDC_YPOS, m_YPos);
	//}}AFX_DATA_MAP

	// controls for new building
	DDV_MinMaxInt(pDX, m_XPos, left, left + width);
	DDV_MinMaxInt(pDX, m_YPos, top, top + height);


}


BEGIN_MESSAGE_MAP(CNewBuilding, CDialog)
	//{{AFX_MSG_MAP(CNewBuilding)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNewBuilding message handlers
