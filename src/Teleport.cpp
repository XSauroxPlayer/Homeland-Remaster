// Teleport.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "Teleport.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTeleport dialog


CTeleport::CTeleport(CWnd* pParent /*=NULL*/)
	: CDialog(CTeleport::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTeleport)
	m_NewXCell = 0;
	m_NewYCell = 0;
	m_OldXCell = 0;
	m_OldYCell = 0;
	//}}AFX_DATA_INIT
}


void CTeleport::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTeleport)
	DDX_Text(pDX, IDC_NEWXCELL, m_NewXCell);
	DDX_Text(pDX, IDC_NEWYCELL, m_NewYCell);
	DDX_Text(pDX, IDC_OLDXCELL, m_OldXCell);
	DDX_Text(pDX, IDC_OLDYCELL, m_OldYCell);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTeleport, CDialog)
	//{{AFX_MSG_MAP(CTeleport)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTeleport message handlers
