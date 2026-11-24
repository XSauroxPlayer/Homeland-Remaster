#if !defined(CREDITS_H_)
#define CREDITS_H_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// GroupControls.h : header file
//

class Image;
#include "DirectDrawButton.h"
#include "DDialog.h"

/////////////////////////////////////////////////////////////////////////////
// GroupOrdering dialog

class CCredits : public CDDialog
{
// Construction
public:
	CCredits(CWnd* pParent = NULL);   // standard constructor
	~CCredits();

	Image *m_pBackgroundImage, *m_pCredits, *m_pMenu;
	CDirectDrawButton m_OK;
	CWnd *m_pWnd;
	CWinThread *m_pThread;
	int m_iCount;
	UINT m_uiTimerID;

	int DoModal();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCredits)
	//}}AFX_VIRTUAL
	afx_msg void OnPaint();

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CCredits)
	afx_msg void OnOK();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown( UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(CREDITS_H_)
