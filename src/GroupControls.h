#if !defined(GROUP_CONTROLS_H_)
#define GROUP_CONTROLS_H_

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
class Player;

class CGroupControls : public CDDialog
{
// Construction
public:
	CGroupControls(Player *pPlayer, CWnd* pParent = NULL);   // standard constructor
	~CGroupControls();

	Image *m_pBackgroundImage, *m_pMainSkills, *m_pMagicSkills;
	Player *m_pPlayer;
	CDirectDrawButton m_OK;
	CDirectDrawButton m_Reorder;
	CDirectDrawButton m_Formation;
	CPoint m_ptTL;
	CPoint m_ptDraw;
	int m_iColor;
	int m_iDely;

	void SetPlayer( Player *pPlayer );
	void PaintMagic();
	void PaintExperience();
	afx_msg void OnOK();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGroupControls)
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CGroupControls)
	afx_msg void OnPaint();
	afx_msg void OnReorder();
	afx_msg void OnFormation();
	afx_msg void OnCancel();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(GROUP_CONTROLS_H_)
