#if !defined(AFX_OPTIONSSAVE_H__B6E79221_0F68_11D1_85FB_444553540000__INCLUDED_)
#define AFX_OPTIONSSAVE_H__B6E79221_0F68_11D1_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// OptionsSave.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// COptionsSave dialog

class COptionsSave : public CDialog
{
// Construction
public:
	COptionsSave(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(COptionsSave)
	enum { IDD = IDD_OPTIONS_SAVE };
	CString	m_szGameDesc;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(COptionsSave)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(COptionsSave)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OPTIONSSAVE_H__B6E79221_0F68_11D1_85FB_444553540000__INCLUDED_)
