#if !defined(AFX_NEWGAME_H__9E635A61_892D_11D1_85FD_444553540000__INCLUDED_)
#define AFX_NEWGAME_H__9E635A61_892D_11D1_85FD_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// NewGame.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CNewGame window
#include "DDEdit.h"
#include "DDListBox.h"
#include "DirectDrawButton.h"
#include "DDialog.h"
class CSetupWnd;

class CNewGame : public CDDialog
{
// Construction
public:
	CNewGame( CSetupWnd *pSetupWnd );
	Image *m_pBackgroundImage;
	Image *m_pStone;
	enum { NAME, ATT_TEXT, ATT_WIN, BONUS, BAR, DOG, NAMEBOX_ON, NAMEBOX_OFF, DOGBOX_ON, DOGBOX_OFF, ALL_IMAGES };
	Image *m_pText[ALL_IMAGES];

	CDDEdit m_Name;
	CDirectDrawButton m_PlusStr;
	CDirectDrawButton m_PlusDex;
	CDirectDrawButton m_PlusInt;
	CDirectDrawButton m_MinusStr;
	CDirectDrawButton m_MinusDex;
	CDirectDrawButton m_MinusInt;
	CDDEdit m_NameDog;
	CDirectDrawButton m_OK;
	CDirectDrawButton m_Cancel;
	CSetupWnd *m_pSetupWnd;
	BOOL m_bInitWindow;
	int m_iLeft, m_iMiddle, m_iRight;
	
	int m_iStr, m_iDex, m_iInt;
	int m_iStrMin, m_iDexMin, m_iIntMin;
	int m_iBonus;
	int m_iFirst;
	int m_iDone;
	int m_iFocus;
	CPoint m_ptTL;

// Attributes
public:
	int DoModal();
	void UpdateButtons();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNewGame)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CNewGame();

	// Generated message map functions
protected:
	//{{AFX_MSG(CNewGame)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnOK();
	afx_msg void OnCancel();
	afx_msg void OnPlusStr();
	afx_msg void OnPlusDex();
	afx_msg void OnPlusInt();
	afx_msg void OnMinusStr();
	afx_msg void OnMinusDex();
	afx_msg void OnMinusInt();
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NEWGAME_H__9E635A61_892D_11D1_85FD_444553540000__INCLUDED_)
