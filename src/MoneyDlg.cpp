// MoneyDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "MoneyDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMoneyDlg dialog


CMoneyDlg::CMoneyDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMoneyDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMoneyDlg)
	m_iCopper = 0;
	m_iGold = 0;
	m_iSilver = 0;
	//}}AFX_DATA_INIT
}


void CMoneyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMoneyDlg)
	DDX_Text(pDX, IDC_COPPER, m_iCopper);
	DDX_Text(pDX, IDC_GOLD, m_iGold);
	DDX_Text(pDX, IDC_SILVER, m_iSilver);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMoneyDlg, CDialog)
	//{{AFX_MSG_MAP(CMoneyDlg)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMoneyDlg message handlers
