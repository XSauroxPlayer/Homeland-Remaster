// DungeonMap.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "DungeonMap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDungeonMap dialog


CDungeonMap::CDungeonMap(CWnd* pParent /*=NULL*/)
	: CDialog(CDungeonMap::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDungeonMap)
	m_szDungeonMap = _T("");
	//}}AFX_DATA_INIT
}


void CDungeonMap::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDungeonMap)
	DDX_Text(pDX, IDC_EDIT_MAP, m_szDungeonMap);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDungeonMap, CDialog)
	//{{AFX_MSG_MAP(CDungeonMap)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDungeonMap message handlers
