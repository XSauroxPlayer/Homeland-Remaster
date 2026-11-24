#if !defined(AFX_CONTAINERPROP_H__AA1A0523_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_CONTAINERPROP_H__AA1A0523_4DF3_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ContainerProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CContainerProp dialog
class Container;

class CContainerProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CContainerProp)

// Construction
public:
	CContainerProp();
	~CContainerProp();

// Dialog Data
	//{{AFX_DATA(CContainerProp)
	enum { IDD = IDD_CHEST };
	CListBox	m_Items;
	BOOL	m_bLocked;
	BOOL	m_bRainBarrel;
	//}}AFX_DATA
	Container *m_pContainer;
	BOOL m_bBarrel;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CContainerProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CContainerProp)
	afx_msg void OnDelete();
	afx_msg void OnAdd();
	afx_msg void OnDblclkChest();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CONTAINERPROP_H__AA1A0523_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
