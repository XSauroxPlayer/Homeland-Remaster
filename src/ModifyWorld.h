#if !defined(AFX_MODIFYWORLD_H__AF3EEF01_D115_11D0_85FB_444553540000__INCLUDED_)
#define AFX_MODIFYWORLD_H__AF3EEF01_D115_11D0_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ModifyWorld.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CModifyWorld dialog

class CModifyWorld : public CDialog
{
// Construction
public:
	CModifyWorld(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CModifyWorld)
	enum { IDD = IDD_MODIFY_WORLD };
	CComboBox	m_BackgroundImage;
	int		m_iYSize;
	CString	m_szName;
	int		m_iXSize;
	//}}AFX_DATA
	int		m_iBackgroundImage;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CModifyWorld)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CModifyWorld)
	afx_msg void OnSelchangeBackgroundImage();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MODIFYWORLD_H__AF3EEF01_D115_11D0_85FB_444553540000__INCLUDED_)
