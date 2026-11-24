// TimeOfDayDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "TimeOfDayDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTimeOfDayDlg dialog


CTimeOfDayDlg::CTimeOfDayDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTimeOfDayDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTimeOfDayDlg)
	m_iHour = 0;
	m_iMinute = 0;
	//}}AFX_DATA_INIT
}


void CTimeOfDayDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTimeOfDayDlg)
	DDX_Text(pDX, IDC_HOUR, m_iHour);
	DDV_MinMaxInt(pDX, m_iHour, 0, 23);
	DDX_Text(pDX, IDC_MINUTE, m_iMinute);
	DDV_MinMaxInt(pDX, m_iMinute, 0, 55);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTimeOfDayDlg, CDialog)
	//{{AFX_MSG_MAP(CTimeOfDayDlg)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTimeOfDayDlg message handlers
