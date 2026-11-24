// OptionsSave.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "OptionsSave.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// COptionsSave dialog


COptionsSave::COptionsSave(CWnd* pParent /*=NULL*/)
	: CDialog(COptionsSave::IDD, pParent)
{
	//{{AFX_DATA_INIT(COptionsSave)
	m_szGameDesc = _T("");
	//}}AFX_DATA_INIT
}


void COptionsSave::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COptionsSave)
	DDX_Text(pDX, IDC_GAME_DESC, m_szGameDesc);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COptionsSave, CDialog)
	//{{AFX_MSG_MAP(COptionsSave)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COptionsSave message handlers
