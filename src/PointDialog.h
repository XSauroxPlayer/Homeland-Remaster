#if !defined(AFX_POINTDIALOG_H__4A83A4B4_CD2E_11D0_94BD_0000C0E4E6F9__INCLUDED_)
#define AFX_POINTDIALOG_H__4A83A4B4_CD2E_11D0_94BD_0000C0E4E6F9__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// PointDialog.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPointDialog dialog

class CPointDialog : public CDialog
{
// Construction
public:
	CPointDialog(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPointDialog)
	enum { IDD = IDD_POINT };
	int		m_iX;
	int		m_iY;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPointDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPointDialog)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POINTDIALOG_H__4A83A4B4_CD2E_11D0_94BD_0000C0E4E6F9__INCLUDED_)
