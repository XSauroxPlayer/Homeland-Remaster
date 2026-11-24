#if !defined(AFX_MESSAGEBOX_H__017A66A1_8E03_11D1_85FD_444553540000__INCLUDED_)
#define AFX_MESSAGEBOX_H__017A66A1_8E03_11D1_85FD_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// MessageBox.h : header file
//
#include "DDialog.h"

/////////////////////////////////////////////////////////////////////////////
// CMessageBox window
#include "DDEdit.h"
#include "DirectDrawButton.h"

class CMessageBox : public CDDialog
{
// Construction
public:
	CMessageBox( const CString &szMessage, int iFlag = 0 );
	Image *m_pBackgroundImage, *m_pSavedBackground;
	CWnd *m_pWnd;
	int m_bWasDialog;

	CDirectDrawButton m_Cancel;
	CDirectDrawButton m_OK;
	CDDEdit m_Message;
	int m_iYesNo;

// Attributes
public:
	int DoModal();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMessageBox)
	protected:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMessageBox();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMessageBox)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnCancel();
	afx_msg void OnOK();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MESSAGEBOX_H__017A66A1_8E03_11D1_85FD_444553540000__INCLUDED_)
