// AddKey.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "AddKey.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAddKey dialog


CAddKey::CAddKey(CWnd* pParent /*=NULL*/)
	: CDialog(CAddKey::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAddKey)
	m_KeyDesc = _T("");
	m_KeyNum = 0;
	//}}AFX_DATA_INIT
}


void CAddKey::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAddKey)
	DDX_Text(pDX, IDC_KEY_DESC, m_KeyDesc);
	DDX_Text(pDX, IDC_KEY_NUM, m_KeyNum);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAddKey, CDialog)
	//{{AFX_MSG_MAP(CAddKey)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAddKey message handlers
