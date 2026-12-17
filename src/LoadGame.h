#if !defined(AFX_LOADGAME_H__FF072F61_89B2_11D1_85FD_444553540000__INCLUDED_)
#define AFX_LOADGAME_H__FF072F61_89B2_11D1_85FD_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// LoadGame.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLoadGame window
#include "DDEdit.h"
#include "DirectDrawButton.h"
#include "DDialog.h"
struct saved_struct;

class CLoadGame : public CDDialog
{
// Construction
public:
	CLoadGame( CWnd *pWnd );
	Image *m_pBackgroundImage;
	Image *m_pTitle;
	Image *m_pDescTitle;
	Image *m_pBox;
	Image *m_pDescOff;
	CWnd *m_pWnd;
	CDirectDrawButton m_Game[12];  // 10 games, QuickSave, AutoSave
	CDirectDrawButton m_Game2;
	CDirectDrawButton m_Game3;
	CDirectDrawButton m_Game4;
	CDirectDrawButton m_Game5;
	CDirectDrawButton m_Game6;
	CDirectDrawButton m_Game7;
	CDirectDrawButton m_Game8;
	CDirectDrawButton m_Game9;
	CDirectDrawButton m_Game10;
	CDirectDrawButton m_Game11;
	CDirectDrawButton m_Cancel;
	CDirectDrawButton m_OK;
	CDDEdit m_Desc;
	int m_iWhichGame;
	saved_struct *m_SavedGames;
	CPoint m_ptTL;

// Attributes
public:
	int DoModal();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLoadGame)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CLoadGame();

	// Generated message map functions
protected:
	void SetDesc( const int &iWhich );
	//{{AFX_MSG(CLoadGame)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnCancel();
	afx_msg void OnOK();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnGame1();
	afx_msg void OnGame2();
	afx_msg void OnGame3();
	afx_msg void OnGame4();
	afx_msg void OnGame5();
	afx_msg void OnGame6();
	afx_msg void OnGame7();
	afx_msg void OnGame8();
	afx_msg void OnGame9();
	afx_msg void OnGame10();
	afx_msg void OnGame11();
	afx_msg void OnGame12();
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LOADGAME_H__FF072F61_89B2_11D1_85FD_444553540000__INCLUDED_)
