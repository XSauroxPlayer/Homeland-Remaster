#if !defined(AFX_BOOKPROP_H__AF399601_5367_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_BOOKPROP_H__AF399601_5367_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// BookProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CBookProp dialog
class Book;

class CBookProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CBookProp)

// Construction
public:
	CBookProp();
	~CBookProp();

// Dialog Data
	//{{AFX_DATA(CBookProp)
	enum { IDD = IDD_BOOK };
	CListBox	m_Items;
	CString	m_szNodeName;
	BOOL	m_bStand;
	CString	m_szFileName;
	CString	m_szBitmap;
	//}}AFX_DATA
	Book *m_pBook;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CBookProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CBookProp)
	afx_msg void OnAdd();
	afx_msg void OnDelete();
	afx_msg void OnDblclkItems();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BOOKPROP_H__AF399601_5367_11D3_AFD2_D46009C10000__INCLUDED_)
