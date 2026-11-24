#if !defined(AFX_CREATEDUNGEON_H__676EB801_C71E_11D0_85FB_444553540000__INCLUDED_)
#define AFX_CREATEDUNGEON_H__676EB801_C71E_11D0_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CreateDungeon.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCreateDungeon dialog

class CCreateDungeon : public CDialog
{
// Construction
public:
	CCreateDungeon(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CCreateDungeon)
	enum { IDD = IDD_CREATE_DUNGEON };
	CString	m_szName;
	int		m_iXSize;
	int		m_iYSize;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCreateDungeon)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CCreateDungeon)
	afx_msg void OnBuildDungeon();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CREATEDUNGEON_H__676EB801_C71E_11D0_85FB_444553540000__INCLUDED_)
