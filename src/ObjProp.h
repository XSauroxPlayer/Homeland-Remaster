#if !defined(AFX_OBJPROP_H__18A626C1_4D79_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_OBJPROP_H__18A626C1_4D79_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ObjProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CObjProp dialog

class Object;

class CObjProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CObjProp)

// Construction
public:
	CObjProp();
	~CObjProp();

// Dialog Data
	//{{AFX_DATA(CObjProp)
	enum { IDD = IDD_OBJECT };
	CString	m_szName;
	int		m_iKeyNum;
	CString	m_szSpecialName;
	int		m_iValue;
	int		m_iXNum;
	int		m_iYNum;
	CString	m_szKeyDesc;
	int		m_iBulkNum;
	BOOL	m_iInteract;
	BOOL	m_iMoveable;
	int		m_iOwnedBy;
	CString	m_szOwnedBy;
	//}}AFX_DATA
	Object *m_pObject;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CObjProp)
	public:
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CObjProp)
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeKeyNum();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OBJPROP_H__18A626C1_4D79_11D3_AFD2_D46009C10000__INCLUDED_)
