#if !defined(AFX_MONEYDLG_H__65D9D581_8A2A_11D2_AFD2_D46009C10000__INCLUDED_)
#define AFX_MONEYDLG_H__65D9D581_8A2A_11D2_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// MoneyDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMoneyDlg dialog

class CMoneyDlg : public CDialog
{
// Construction
public:
	CMoneyDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CMoneyDlg)
	enum { IDD = IDD_MONEY };
	int		m_iCopper;
	int		m_iGold;
	int		m_iSilver;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMoneyDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMoneyDlg)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MONEYDLG_H__65D9D581_8A2A_11D2_AFD2_D46009C10000__INCLUDED_)
