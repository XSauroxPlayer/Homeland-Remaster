#if !defined(AFX_KEYLIST_H__E8F0C8A3_CC63_11D0_94BC_0000C0E4E6F9__INCLUDED_)
#define AFX_KEYLIST_H__E8F0C8A3_CC63_11D0_94BC_0000C0E4E6F9__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// KeyList.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CKeyList dialog

class CKeyList : public CDialog
{
// Construction
public:
	CKeyList(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CKeyList)
	enum { IDD = IDD_KEY_LIST };
	CListBox	m_KeyList;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CKeyList)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CKeyList)
	afx_msg void OnNewKey();
	afx_msg void OnDeleteKey();
	virtual BOOL OnInitDialog();
	afx_msg void OnDblclkAvailableKeys();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_KEYLIST_H__E8F0C8A3_CC63_11D0_94BC_0000C0E4E6F9__INCLUDED_)
