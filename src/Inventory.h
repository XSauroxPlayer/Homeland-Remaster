#if !defined(AFX_INVENTORY_H__017A66A2_8E03_11D1_85FD_444553540000__INCLUDED_)
#define AFX_INVENTORY_H__017A66A2_8E03_11D1_85FD_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Inventory.h : header file
//
class Player;
class Image;
class CBag;

/////////////////////////////////////////////////////////////////////////////
// CInventory window
#include "DDEdit.h"
#include "DDScrollBar.h"
class Object;
class CDMouse;
class Image;

class CInventory : public CWnd
{
	DECLARE_DYNAMIC( CInventory )
// Construction
public:
	CInventory( int iExtrernal=0 );
	Image *m_pBackgroundImage;
	CDirectDrawButton m_OK, m_Next;
	CDDEdit m_Desc;
	CDDScrollBar m_DescBar;

	void SetPlayer( Player *pPlayer, int iForced=0 );
	void SetInventory( CBag *pBag );
	void SetSpells( Player *pPlayer, int iSpellType=1 );
	void ClearItems();

	Player *m_pPlayer;
	int m_iWhichItem, m_iTotItems;
	CBag *m_pCurrentBag, *m_pTopLevelBag;
	Object *m_pMoveItem;
	CDMouse *m_pMouse;
	static CDSound *m_pSoundNoRoom;
	int m_iExternal;

	enum { PLAYER_ITEMS, INVENTORY_ITEMS, SPELLS };
	int m_iMode, m_iSpellType, m_iSaveMode, m_iSaveSpellType;
	int m_iSpellPage;  // remaster: more spells of a kind than slots: pages of them
	void PageSpells( int iDelta );
	Player *m_pSavePlayer;
	void SaveMode() { 
		m_iSaveMode = m_iMode;
		m_iSaveSpellType = m_iSpellType;
		m_pSavePlayer = m_pPlayer;
	}
	void RestoreMode();

	CRect m_rcItem[20];
	Object *m_pItem[20];
	CRect m_rcBag;
	void SetItems();
	void DrawItem( int iWhich );
	int CanAddItem( Object *pObj, CBag *pToBag );
	void DropOnScreen( Object *pObject );

	int m_iFocus;
	CPoint m_ptTopLeft;
	// moves the HUD's inventory ddx sideways, as the screen changes width
	void ShiftX( int ddx );
	int m_iLBClicked;

	static Image *m_pBagImages;
	static Image *m_pBack;
	static Image *m_pItemButton;
	static int MakeInventoryImages();
	static int DestroyInventoryImages();
// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInventory)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CInventory();
	virtual void OnOK();
	virtual void OnNext();
	void ClickInBag( CPoint pt );
	void ExternalMouseMove(UINT nFlags, CPoint point);

	// Generated message map functions
protected:
	//{{AFX_MSG(CInventory)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INVENTORY_H__017A66A2_8E03_11D1_85FD_444553540000__INCLUDED_)
