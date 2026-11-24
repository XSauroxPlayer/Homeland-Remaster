#if !defined(AFX_STATEMACHINCEPROP_H__18B5E541_D03E_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_STATEMACHINCEPROP_H__18B5E541_D03E_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// StateMachinceProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// StateMachinceProp dialog

class StateMachinceProp : public CPropertyPage
{
	DECLARE_DYNCREATE(StateMachinceProp)

// Construction
public:
	StateMachinceProp();
	~StateMachinceProp();

// Dialog Data
	//{{AFX_DATA(StateMachinceProp)
	enum { IDD = IDD_STATE_MACHINE };
	CString	m_szKeyDesc;
	int		m_iKeyNum;
	int		m_iResetSignal;
	int		m_iState;
	int		m_iState1;
	int		m_iState2;
	int		m_iState3;
	int		m_iState4;
	int		m_iState5;
	int		m_iResetKey;
	CString	m_szResetKeyDesc;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(StateMachinceProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(StateMachinceProp)
	afx_msg void OnNewKey();
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeKeyNumber();
	afx_msg void OnChangeResetKey();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STATEMACHINCEPROP_H__18B5E541_D03E_11D3_AFD2_D46009C10000__INCLUDED_)
