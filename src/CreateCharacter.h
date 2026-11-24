#if !defined(AFX_CREATECHARACTER_H__D2ABA601_E70D_11D0_85FB_444553540000__INCLUDED_)
#define AFX_CREATECHARACTER_H__D2ABA601_E70D_11D0_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CreateCharacter.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCreateCharacter dialog

class CCreateCharacter : public CDialog
{
// Construction
public:
	CCreateCharacter(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CCreateCharacter)
	enum { IDD = IDD_CREATE_CHARACTER };
	int		m_iBonus;
	CString	m_szDogName;
	int		m_iDex;
	int		m_iInt;
	CString	m_szName;
	int		m_iStr;
	//}}AFX_DATA
	int m_iStrMin, m_iStrMax;
	int m_iDexMin, m_iDexMax;
	int m_iIntMin, m_iIntMax;
	void UpdateButtons();


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCreateCharacter)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CCreateCharacter)
	afx_msg void OnM1();
	afx_msg void OnM2();
	afx_msg void OnM3();
	afx_msg void OnP1();
	afx_msg void OnP2();
	afx_msg void OnP3();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CREATECHARACTER_H__D2ABA601_E70D_11D0_85FB_444553540000__INCLUDED_)
