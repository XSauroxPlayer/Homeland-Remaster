#if !defined(_XFER_)
#define _XFER_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CXfer.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// GroupOrdering dialog
#include "DirectDrawButton.h"
#include "DDialog.h"
class Image;
class Object;

class CXferWnd : public CDDialog
{
// Construction
public:
	CXferWnd(const int &iMaxNum, int iHours, Object *pObj, CWnd* pParent = NULL);   // standard constructor
	~CXferWnd();

	int m_iMaxNum, m_iNum;
	Image *m_pBackgroundImage;
	Object *m_pObj;
	CDirectDrawButton m_OK;
	CDirectDrawButton m_Cancel;
	CDirectDrawButton m_Up, m_Down;
	CPoint m_ptTopLeft;
	int m_iHours;
	void XferHours() { m_iHours = 1; }

	int DoModal();
	void DrawAmount();
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGroupOrdering)
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CGroupOrdering)
	afx_msg void OnPaint();
	afx_msg void OnOK();
	afx_msg void OnCancel();
	afx_msg void OnUp();
	afx_msg void OnDown();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(_XFER_)
