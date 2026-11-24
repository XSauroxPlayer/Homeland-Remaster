#if !defined(AFX_TALKWND_H__3E17BBE1_271E_11D1_85FB_444553540000__INCLUDED_)
#define AFX_TALKWND_H__3E17BBE1_271E_11D1_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// TalkWnd.h : header file
//
#include "Message.h"
#include "DDEdit.h"
#include "DDListBox.h"
#include "DirectDrawButton.h"
#include "DDScrollBar.h"
class Player;
class Image;
class Book;
class Object;

/////////////////////////////////////////////////////////////////////////////
// CTalkWnd window

class CTalkWnd : public CWnd
{
// Construction
public:
	CTalkWnd(Player *pMain, Object *pOther, CWnd* pParent);

// Attributes
public:
	CDDEdit m_Chat;
	CDDListBox	m_Responses;
	CDDScrollBar m_ChatBar, m_ResponsesBar;
	CMessageNode m_Message, *m_pCurrentMessage;
	CString m_szFirstNode, m_szNewNodeName;
	int	m_iStoreNum;
	Player *m_pMainPlayer, *m_pOtherPlayer;
	Book *m_pBook;
	Image *m_pBackgroundImage, *m_pChatBarImage, *m_pResponsesBarImage;
	Image *m_pPlayerImage, *m_pBar;
	CDirectDrawButton m_Trade;
	int m_iTopLine;
	int m_iCtrlDown;
	int m_iDestroyBook;

	CString m_szLoadWorld;
	CPoint m_ptLoadWorld;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTalkWnd)
	protected:
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTalkWnd();

	// Generated message map functions
protected:
	//{{AFX_MSG(CTalkWnd)
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSelchangeResponses();
	afx_msg void OnTrade();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	virtual void OnCancel();
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	void UpdateMessages();
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TALKWND_H__3E17BBE1_271E_11D1_85FB_444553540000__INCLUDED_)
