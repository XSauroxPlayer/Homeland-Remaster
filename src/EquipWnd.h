#if !defined(AFX_EQUIPWND_H__62E29881_121B_11D2_AFD2_D46009C10000__INCLUDED_)
#define AFX_EQUIPWND_H__62E29881_121B_11D2_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// EquipWnd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CEquipWnd window
#include "DirectDrawButton.h"
#include "DDialog.h"
#include "DDEdit.h"
#include "DDScrollBar.h"

class Player;
class Image;
class Book;
class Object;
class CBag;

class CEquipWnd : public CDDialog
{
// Construction
	DECLARE_DYNAMIC( CEquipWnd )
public:
	CEquipWnd(Player *pPlayer, CWnd* pParent);
	static Image *m_pBackgroundImage;
	static Image *m_pPlayerImage;
	CDirectDrawButton m_OK;
	static Image *m_pBox, *m_pItemDesc, *m_pChatBarImage, *m_pItemImage;
	CDDEdit m_Desc;
	CDDScrollBar m_DescBar;
	static int MakeEquipWnd();
	static int DestroyEquipWnd();

	Player *m_pPlayer;
	CBag *m_pCurrentBag;
	Object *m_pMoveItem;
	int m_iWhichItem, m_iTotItems;
	void SetPlayer( Player *pPlayer );
	CRect m_rcItem[20];
	Object *m_pItem[20];
	CRect m_rcBag;
	void SetItems();
	void DrawItem( int iWhich );
	int m_iFocus;
	CPoint m_ptTopLeft;
	int m_iLBClicked;
	int m_iPlayerType;

// Attributes
public:

// Operations
public:
	int DoModal();
	void DropOnScreen( Object *pObject );
	int CanAddItem( Object *pObj, CBag *pToBag );

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEquipWnd)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CEquipWnd();
	virtual void OnOK();

	// Generated message map functions
protected:
	//{{AFX_MSG(CEquipWnd)
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnNcMouseMove(UINT nHitTest, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EQUIPWND_H__62E29881_121B_11D2_AFD2_D46009C10000__INCLUDED_)
