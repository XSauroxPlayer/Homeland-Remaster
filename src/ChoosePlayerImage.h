#if !defined(AFX_CHOOSEPLAYERIMAGE_H__FFEFFCC1_98DC_11D1_85FD_444553540000__INCLUDED_)
#define AFX_CHOOSEPLAYERIMAGE_H__FFEFFCC1_98DC_11D1_85FD_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ChoosePlayerImage.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CChoosePlayerImage window
#include "DirectDrawButton.h"
class Image;
class CNewGame;

class CChoosePlayerImage : public CWnd
{
// Construction
public:
	CChoosePlayerImage( CNewGame *pNewGameWnd );
	Image *m_pBackgroundImage;
	Image *m_pPlayer[2];
	CDirectDrawButton m_OK;
	CDirectDrawButton m_Cancel;
	CNewGame *m_pNewGameWnd;
	BOOL m_bInitWindow;

// Attributes
public:

// Operations
public:
	int DoModal();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CChoosePlayerImage)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CChoosePlayerImage();

	// Generated message map functions
protected:
	//{{AFX_MSG(CChoosePlayerImage)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnOK();
	afx_msg void OnCancel();
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CHOOSEPLAYERIMAGE_H__FFEFFCC1_98DC_11D1_85FD_444553540000__INCLUDED_)
