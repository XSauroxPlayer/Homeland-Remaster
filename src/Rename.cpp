// Rename.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "Rename.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CRename dialog


CRename::CRename(CWnd* pParent /*=NULL*/)
	: CDialog(CRename::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRename)
	m_szName = _T("");
	//}}AFX_DATA_INIT
}


void CRename::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRename)
	DDX_Text(pDX, IDC_NAME, m_szName);
	DDV_MaxChars(pDX, m_szName, 20);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CRename, CDialog)
	//{{AFX_MSG_MAP(CRename)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRename message handlers
