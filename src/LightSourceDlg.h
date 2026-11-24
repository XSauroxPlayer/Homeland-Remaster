#if !defined(AFX_LIGHTSOURCEDLG_H__D578F501_8ADB_11D1_85FD_444553540000__INCLUDED_)
#define AFX_LIGHTSOURCEDLG_H__D578F501_8ADB_11D1_85FD_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// LightSourceDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLightSourceDlg dialog

class CLightSourceDlg : public CDialog
{
// Construction
public:
	CLightSourceDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CLightSourceDlg)
	enum { IDD = IDD_LIGHT_SOURCE };
	int		m_iLevel;
	//}}AFX_DATA
	int m_iLightSource;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLightSourceDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLightSourceDlg)
	afx_msg void OnLevel();
	afx_msg void OnSunlight();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LIGHTSOURCEDLG_H__D578F501_8ADB_11D1_85FD_444553540000__INCLUDED_)
