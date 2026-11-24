#if !defined(AFX_CGROUPORDERING_H__5EBF2BA1_DDCF_11D0_85FB_444553540000__INCLUDED_)
#define AFX_CGROUPORDERING_H__5EBF2BA1_DDCF_11D0_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// GroupOrdering.h : header file
//

class Group;
class Player;
class Image;
#include "DirectDrawButton.h"
#include "DDialog.h"

/////////////////////////////////////////////////////////////////////////////
// GroupOrdering dialog

class CGroupOrdering : public CDDialog
{
// Construction
public:
	CGroupOrdering(Group *pGroup, CWnd* pParent = NULL);   // standard constructor
	~CGroupOrdering();

	CRect m_rcName[6];
	int m_iEnabled[6];
	Player *m_pPlayer[6], *m_pOrigPlayer[6];
	Group *m_pGroup;
	int m_iCount, m_iWhich;
	Image *m_pBackgroundImage;
	CDirectDrawButton m_OK;
	CDirectDrawButton m_Cancel;
	CPoint m_ptTopLeft;
	void DrawNames();
	CWnd *m_pWnd;

	int DoModal();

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
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnClear();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CGROUPORDERING_H__5EBF2BA1_DDCF_11D0_85FB_444553540000__INCLUDED_)
