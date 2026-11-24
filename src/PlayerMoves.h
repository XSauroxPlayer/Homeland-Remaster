#if !defined(AFX_PLAYERMOVES_H__4A83A4B1_CD2E_11D0_94BD_0000C0E4E6F9__INCLUDED_)
#define AFX_PLAYERMOVES_H__4A83A4B1_CD2E_11D0_94BD_0000C0E4E6F9__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// PlayerMoves.h : header file
//

class Player;
/////////////////////////////////////////////////////////////////////////////
// CPlayerMoves dialog

class CPlayerMoves : public CDialog
{
// Construction
public:
	CPlayerMoves(Player *pPlayer, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPlayerMoves)
	enum { IDD = IDD_PLAYER_MOVES_LIST };
	CListBox	m_MoveList;
	//}}AFX_DATA
	Player *m_pPlayer;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPlayerMoves)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPlayerMoves)
	afx_msg void OnNewMove();
	afx_msg void OnDeleteMove();
	afx_msg void OnDblclkAvailableMoves();
	virtual BOOL OnInitDialog();
	afx_msg void OnRandom();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PLAYERMOVES_H__4A83A4B1_CD2E_11D0_94BD_0000C0E4E6F9__INCLUDED_)
