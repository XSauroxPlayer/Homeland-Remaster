#if !defined(AFX_DDLISTBOX_H__B95B1AC3_1F2D_11D1_85FB_444553540000__INCLUDED_)
#define AFX_DDLISTBOX_H__B95B1AC3_1F2D_11D1_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DDListBox.h : header file
//

#include "stdafx.h"
#include "DDString.h"
#include "DirectDrawButton.h"
#define DIRECTDRAW_VERSION 0x0300
#include <DDraw.h>
#include <afxtempl.h>

class CDDScrollBar;
/////////////////////////////////////////////////////////////////////////////
// CDDListBox window
class CDDLBItem {
public:
	CArray< CDDString *, CDDString *> m_pString;
	int m_iNumLines;
};

class CDDListBox : public CListBox
{
	DECLARE_DYNAMIC( CDDListBox )
// Construction
public:
	CDDListBox();

// Attributes
public:

// Operations
public:
	int m_iItemWidth;
	int m_iItemHeight;
	int m_iNumRows;
	int m_iLetterColor, m_iOutlineColor;
	int m_iTotPixLen;
	int m_iType;

	BOOL Create( DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID );
	CDDScrollBar *m_pScrollBar;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDDListBox)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	virtual int CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct);
	virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDDListBox();

	virtual int Insert( const CString &szItem, int iWhere=-1, int iColor=-1, int iOutlineColor=-1 );
	int AddString( LPCTSTR lpszItem );
	void SetBackground( Image *pBackground = NULL, CRect rcBack = CRect(0,0,0,0) );
	int DrawBackground( CRect rcDraw, CPoint ptDraw );
	void ResetContent( );
	BOOL SubclassDlgItem( UINT nID, CWnd* pParent );
	void SetBackgroundColor( int iBackgroundColor=CBLACK );
	void SetSelectColor( int iSelectColor=CBLUE );
	int GetRows();

	BOOL m_bPainting;
	int m_iValid, m_iTempValid;

	// Generated message map functions
protected:
	CArray< CDDLBItem *, CDDLBItem *> m_pDDLBItem;
	int m_iBackgroundColor, m_iSelectColor;
	//{{AFX_MSG(CDDListBox)
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnCaptureChanged(CWnd *pWnd);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG

	Image *m_pImage, *m_pBackground;
	int m_iAllowRedraw;
	int m_iLBDown, m_iLBWhich;
	CPoint m_ptMousePos, m_ptMouseLBDown;
	CRect m_rcBack;
	DECLARE_MESSAGE_MAP()
};

inline void CDDListBox::SetBackgroundColor( int iBackgroundColor ) {
	m_iBackgroundColor = iBackgroundColor; 
}

inline void CDDListBox::SetSelectColor( int iSelectColor ) {
	m_iSelectColor = iSelectColor;
}

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DDLISTBOX_H__B95B1AC3_1F2D_11D1_85FB_444553540000__INCLUDED_)
