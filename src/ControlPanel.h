#if !defined(AFX_CONTROLPANEL_H__89B93401_4F02_11D1_85FD_444553540000__INCLUDED_)
#define AFX_CONTROLPANEL_H__89B93401_4F02_11D1_85FD_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ControlPanel.h : header file
//
class Image;
class Player;
#include "DirectDrawButton.h"


/////////////////////////////////////////////////////////////////////////////
// CControlPanel window

class CControlPanel : public CWnd
{
// Construction
public:
	CControlPanel(CWnd *pParent, Player *pPlayer);
	Image *m_pBackgroundImage;
	CDSound *m_pSoundSelected;
	CDSound *m_pSoundClicked;
	Image *m_pButtons[5];
	CRect m_rcButtons[5];
	int m_iState[5];
	int m_iFocus, m_iLBFocus;
	int m_iEquip, m_iInv, m_iSpells;
	int m_iIgnoreMouse;
	int m_iWhichSpells;
	//CDDListBox	m_Options;
	//void DoModal();
	/*
	CDirectDrawButton m_Cast;
	CDirectDrawButton m_Use;
	CDirectDrawButton m_Items;
	CDirectDrawButton m_Equip;
	CDirectDrawButton m_Regroup;
	CDirectDrawButton m_Stats;
	*/

	void SetPlayer( Player *pPlayer );
	Player *m_pPlayer, *m_pTargetPlayer;

	int m_iOn;
	void TurnOn();
	void TurnOff();
	void DrawButton( const int &iWhich );
	void SetWhich( int iWhich = -1, int iWhichSpells = 0 );
// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CControlPanel)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CControlPanel();

	// Generated message map functions
protected:
	//{{AFX_MSG(CControlPanel)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnCast();
	afx_msg void OnUse();
	afx_msg void OnItems();
	afx_msg void OnEquip();
	afx_msg void OnRegroup();
	afx_msg void OnStats();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CONTROLPANEL_H__89B93401_4F02_11D1_85FD_444553540000__INCLUDED_)
