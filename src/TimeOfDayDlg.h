#if !defined(AFX_TIMEOFDAYDLG_H__6D294261_8B9A_11D1_85FD_444553540000__INCLUDED_)
#define AFX_TIMEOFDAYDLG_H__6D294261_8B9A_11D1_85FD_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// TimeOfDayDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTimeOfDayDlg dialog

class CTimeOfDayDlg : public CDialog
{
// Construction
public:
	CTimeOfDayDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTimeOfDayDlg)
	enum { IDD = IDD_TIME_OF_DAY };
	int		m_iHour;
	int		m_iMinute;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTimeOfDayDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTimeOfDayDlg)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TIMEOFDAYDLG_H__6D294261_8B9A_11D1_85FD_444553540000__INCLUDED_)
