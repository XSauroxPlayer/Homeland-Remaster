#if !defined(_GROUP_FORMATION_H_)
#define _GROUP_FORMATION_H_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CGroupFormation.h : header file
//

class Group;
class Player;
class Image;
#include "DirectDrawButton.h"
#include "DDialog.h"
#include "Bitmap.h"
 
/////////////////////////////////////////////////////////////////////////////
// GroupOrdering dialog

class CGroupFormation : public CDDialog
{
// Construction
public:
	CGroupFormation(Group *pGroup, CWnd* pParent = NULL);   // standard constructor
	~CGroupFormation();
	CWnd *m_pWnd;

	Player *m_pPlayer[6];
	Group *m_pGroup;
	int m_iCount, m_iWhich;
	CPoint m_Offset[6];
	CPoint m_OrigOffset[6];
	int m_iOrigDir[6];
	CPoint m_ptTopLeft;
	int m_iLBClicked;
	CRect m_rcWindow;
	Image *m_pBackgroundImage;
	CDirectDrawButton m_OK;
	CDirectDrawButton m_Cancel;
	static Image m_ColorImage;

	int DoModal();

	CPoint m_ptCenter;
	void DrawPlayer( int iWhich );

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGroupFormation)
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CGroupFormation)
	afx_msg void OnPaint();
	afx_msg void OnOK();
	afx_msg void OnCancel();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(_GROUP_FORMATION_H_)
