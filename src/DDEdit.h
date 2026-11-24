#if !defined(AFX_DDEDIT_H__49AC3EA1_2317_11D1_85FB_444553540000__INCLUDED_)
#define AFX_DDEDIT_H__49AC3EA1_2317_11D1_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DDEdit.h : header file
//
#include <afxtempl.h>
#define DIRECTDRAW_VERSION 0x0300
#include <DDraw.h>
#include "Colors.h"
#include "DirectDrawButton.h"

/////////////////////////////////////////////////////////////////////////////
// CDDEdit window

class CDDString;
class CDDScrollBar;

class CDDEdit : public CWnd
{
// Construction
public:
	CDDEdit( int iNumVisibleLines = 21, int iLineLength = 48, BOOL bWritable = FALSE);

// Attributes
public:

	CArray< CDDString *, CDDString *> m_arLines;
	int m_iLines;
	int m_iLineLength;
	int m_iTopVisibleLine;
	int m_iNumVisibleLines;
	CRect GetViewRect();
	CRect m_rcBack;
	Image *m_pBackground, *m_pForeground;
	Image *m_pBack1, *m_pBack2;
	void SetLines( int iNumVisibleLines, int iLineLength  ) ;
	int GetTopIndex() { return m_iTopVisibleLine; }
	int GetNumLines() { return m_iLines; }
	int GetNumVisibleLines() { return m_iNumVisibleLines; }
	int SetTopIndex( int iTop );
	void SetImages( Image *pBack1, Image *pBack2, CRect rcBackground );
	void ClearAll();

	BOOL Create( CWnd *pParent, CRect rcThis, UINT id, int iBorder=3 );

	CDDScrollBar *m_pScrollBar;

	void AddChar( UINT iChar );
	void SetWritable( BOOL bWritable ) { m_bWritable = bWritable; }
	BOOL IsWritable() { return m_bWritable; }
protected:
	BOOL m_bWritable;
	CString m_szWholeString;
	CString m_szClassName;
	BOOL m_bWindowCreated;
	int m_iBorder;
	
// Operations
public:
	CString GetString() { return m_szWholeString; }
	int AddLines( CString szLines, int iColor=CSTRINGCOLOR, int iOutline=CSTRINGOUTLINE );
	void SetText( const CString &szText );
	int m_iLastColor, m_iLastOutline;
	int m_iClear;
	int m_iDrawWhileFlipping;
	int Draw();
	void SetBackground( Image *pBackground, CRect rcBackground );
	LPDDSURFACEVERSION m_pTargetSurf;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDDEdit)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDDEdit();

	// Generated message map functions
protected:
	//{{AFX_MSG(CDDEdit)
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg int OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DDEDIT_H__49AC3EA1_2317_11D1_85FB_444553540000__INCLUDED_)
