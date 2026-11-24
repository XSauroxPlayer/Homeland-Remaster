#if !defined(AFX_PLAYERPROPERTYPAGEBUILD2_H__26804D62_D3E1_11D1_AFD2_D46009C10000__INCLUDED_)
#define AFX_PLAYERPROPERTYPAGEBUILD2_H__26804D62_D3E1_11D1_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// PlayerPropertyPageBuild2.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageBuild2 dialog

class CPlayerPropertyPageBuild2 : public CPropertyPage
{
	DECLARE_DYNCREATE(CPlayerPropertyPageBuild2)

// Construction
public:
	CPlayerPropertyPageBuild2();
	~CPlayerPropertyPageBuild2();

// Dialog Data
	//{{AFX_DATA(CPlayerPropertyPageBuild2)
	enum { IDD = IDD_PROPPAGE7 };
	CComboBox	m_ChatNames;
	CString	m_szFileName;
	int		m_iExternal;
	//}}AFX_DATA
	int m_iChatImageNum;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPlayerPropertyPageBuild2)
	public:
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPlayerPropertyPageBuild2)
	virtual BOOL OnInitDialog();
	afx_msg void OnInternal();
	afx_msg void OnFile();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PLAYERPROPERTYPAGEBUILD2_H__26804D62_D3E1_11D1_AFD2_D46009C10000__INCLUDED_)
