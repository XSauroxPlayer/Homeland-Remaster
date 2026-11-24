#if !defined(AFX_TRADEWND_H__285260E1_27E0_11D1_85FB_444553540000__INCLUDED_)
#define AFX_TRADEWND_H__285260E1_27E0_11D1_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// TradeWnd.h : header file
//
class Player;
class Money;
class Store;
class Image;
class Object;
#include "DDListBox.h"
#include "DirectDrawButton.h"
#include "DDScrollBar.h"
#include "DDEdit.h"


/////////////////////////////////////////////////////////////////////////////
// CTradeWnd window

class CTradeWnd : public CWnd
{
	DECLARE_DYNAMIC( CTradeWnd )
	CDDListBox	m_PlayerItems;
	CDDListBox	m_Forsale;
	int		m_iMoney;
	CDirectDrawButton m_Buy, m_Sell, m_Done;
	CDDScrollBar m_PlayerItemsBar, m_ForsaleBar;
	Image *m_pPlayerImage;
	Image *m_pBackgroundImage;
	Image *m_pBox, *m_pItemDesc, *m_pChatBarImage, *m_pItemImage, 
		*m_pSellBarImage, *m_pBuyBarImage, *m_pBar;
	CDDEdit m_Desc;
	CDDScrollBar m_DescBar;
	CDDString m_szGold;
	Object *m_pItem;

// Construction
public:
	CTradeWnd(CWnd* pParent, Store *pStore, Player *pStoreOwner, Player *pPlayer);

// Attributes
public:
	CObList *m_pForsale, *m_pToBuy;
	Player *m_pPlayer, *m_pStoreOwner;
	void SetPlayer( Player *pPlayer, int iExternal = 0 ); 
	void SetMakingTransaction( int iSet );  
	int m_iMakingTransaction;
	Money *m_pMoney;
	int m_iNewGold;
	double m_dMarkup;
	void UpdateLists();
	void GetMoney();
	void SetMoney();
	void DrawItem();
	void UpdateDesc();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTradeWnd)
	protected:
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTradeWnd();

	// Generated message map functions
protected:
	//{{AFX_MSG(CTradeWnd)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnBuy();
	afx_msg void OnSell();
	afx_msg void OnDblclkForsale();
	afx_msg void OnDblclkPlayerItems();
	afx_msg void OnExit();
	afx_msg void OnClickForsale();
	afx_msg void OnClickPlayerItems();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TRADEWND_H__285260E1_27E0_11D1_85FB_444553540000__INCLUDED_)
