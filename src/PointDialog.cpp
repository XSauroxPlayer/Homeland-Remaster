// PointDialog.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "PointDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPointDialog dialog


CPointDialog::CPointDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CPointDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPointDialog)
	m_iX = 0;
	m_iY = 0;
	//}}AFX_DATA_INIT
}


void CPointDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPointDialog)
	DDX_Text(pDX, IDC_X, m_iX);
	DDX_Text(pDX, IDC_Y, m_iY);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPointDialog, CDialog)
	//{{AFX_MSG_MAP(CPointDialog)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPointDialog message handlers
