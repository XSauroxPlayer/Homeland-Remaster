#if !defined(AFX_DDIALOG_H__B11B5861_ABD8_11D1_AFD2_D46009C10000__INCLUDED_)
#define AFX_DDIALOG_H__B11B5861_ABD8_11D1_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DDialog.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDDialog window
class CDMouse;
class CDDialog : public CWnd
{
// Construction
public:
	CDDialog();
	CDMouse *m_pMouse;
	HWND	hwnd_prev;

// Attributes
public:
	virtual int DoModal();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDDialog)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDDialog();

	// Generated message map functions
protected:
	//{{AFX_MSG(CDDialog)
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DDIALOG_H__B11B5861_ABD8_11D1_AFD2_D46009C10000__INCLUDED_)
