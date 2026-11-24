#if !defined(AFX_KEYPROP_H__AA1A052B_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_KEYPROP_H__AA1A052B_4DF3_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// KeyProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CKeyProp dialog

class CKeyProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CKeyProp)

// Construction
public:
	CKeyProp();
	~CKeyProp();

// Dialog Data
	//{{AFX_DATA(CKeyProp)
	enum { IDD = IDD_KEY_SELECTION };
	CButton	m_NewKey;
	CString	m_KeyDesc;
	int		m_KeyNum;
	CString	m_szName;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CKeyProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CKeyProp)
	virtual BOOL OnInitDialog();
	afx_msg void OnNewKey();
	afx_msg void OnChangeKeyNumber();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_KEYPROP_H__AA1A052B_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
