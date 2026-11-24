#if !defined(AFX_MENUFLIPWND_H__97239881_15FC_11D2_AFD2_D46009C10000__INCLUDED_)
#define AFX_MENUFLIPWND_H__97239881_15FC_11D2_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// MenuFlipWnd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMenuFlipWnd window
#include "Bitmap.h"
#include "DDialog.h"

class CMenuFlipWnd : public CDDialog
{
// Construction
public:
	CMenuFlipWnd( CWnd *pParent );
	UINT m_uiTimerID;
	int m_iCount;
	CWnd *m_pWnd;
	int m_iMode;

// Attributes
public:

// Operations
public:
	static Image m_DDImage[26];
	virtual int DoModal();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMenuFlipWnd)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMenuFlipWnd();
	afx_msg void OnPaint();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMenuFlipWnd)

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MENUFLIPWND_H__97239881_15FC_11D2_AFD2_D46009C10000__INCLUDED_)
