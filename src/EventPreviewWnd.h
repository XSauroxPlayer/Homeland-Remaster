// EventPreviewWnd.h : header file
//
// This file contains the preview window used by the 
// CEventPropertySheet property sheet.

/////////////////////////////////////////////////////////////////////////////
// CEventPreviewWnd window

#ifndef __EVENTPREVIEWWND_H__
#define __EVENTPREVIEWWND_H__

class CEventPreviewWnd : public CWnd
{
// Construction
public:
	CEventPreviewWnd();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEventPreviewWnd)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CEventPreviewWnd();

	// Generated message map functions
protected:
	//{{AFX_MSG(CEventPreviewWnd)
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif		// __EVENTPREVIEWWND_H__