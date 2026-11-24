#if !defined(AFX_LEVERPROPP_H__AA1A052A_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_LEVERPROPP_H__AA1A052A_4DF3_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// LeverPropP.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLeverProp dialog

class CLeverProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CLeverProp)

// Construction
public:
	CLeverProp();
	~CLeverProp();

// Dialog Data
	//{{AFX_DATA(CLeverProp)
	enum { IDD = IDD_LEVER_2STATE };
	CButton	m_NewKey;
	int		m_DownState;
	CString	m_KeyDesc;
	int		m_KeyNum;
	int		m_UpState;
	BOOL	m_iJammed;
	BOOL	m_bJammedStr;
	int		m_iUp;
	int		m_iAccumulator;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CLeverProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CLeverProp)
	virtual BOOL OnInitDialog();
	afx_msg void OnNewKey();
	afx_msg void OnChangeKeyNumber();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LEVERPROPP_H__AA1A052A_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
