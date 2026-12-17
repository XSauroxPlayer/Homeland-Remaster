#if !defined(AFX_DDSCROLLBAR_H__D377A4A1_B86B_11D1_AFD2_D46009C10000__INCLUDED_)
#define AFX_DDSCROLLBAR_H__D377A4A1_B86B_11D1_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DDScrollBar.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDDScrollBar window
class Image;
class CDDEdit;
class CDDListBox;
class CSetupWnd;

class CDDScrollBar : public CWnd
{
// Construction
public:
	CDDScrollBar();
	Image *m_pBackgroundImage, *m_pBarImage;
	int Create( CWnd *pParent, const CRect &rcWindow, Image *pBackground, 
		int iVertical=1, Image *pBar=NULL );

// Attributes
public:
	int m_iVertical, iExternalBar;
	UINT m_uiTimerID;
	CRect m_rcBar;
	int m_iBarMax, m_iBarPresent;
	int m_iHiddenMax, m_iHiddenPresent; // lines below window
	void SetBarPos();
	void Link( CDDEdit *pEdit );
	CDDEdit *m_pEdit;
	void Link( CDDListBox *pListBox );
	void Link( CSetupWnd *pSetupWnd, int iWhich ); // skrew that notify crap!
	CSetupWnd *m_pSetupWnd;  int m_iWhichSetup; enum {MUSIC, SOUND};
	CDDListBox *m_pListBox;
	void SetLevels( const int &iMax );
	void SetHiddenPresent( const int &iHP ) {
		m_iHiddenPresent = iHP;
		if (m_iHiddenPresent < 0) m_iHiddenPresent = 0;
		if (m_iHiddenPresent > m_iHiddenMax) m_iHiddenPresent = m_iHiddenMax;
	}
	void SetVal( const int &iVal ) {
		SetHiddenPresent( iVal );
		SetBarPos();
	}
	void UpdatePos();
	void Reset();
	// remaster: the mouse wheel (iNotches > 0 up) scrolls the text or list under the
	// cursor (screen point), or the only scrollable one of the window under it.
	static BOOL Wheel( const CPoint &ptScreen, int iNotches );
	int m_iBarHeight;

	int m_iDownPress;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDDScrollBar)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDDScrollBar();

	// Generated message map functions
protected:
	//{{AFX_MSG(CDDScrollBar)
	afx_msg void OnPaint();
	afx_msg void OnEnable(BOOL bEnable);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DDSCROLLBAR_H__D377A4A1_B86B_11D1_AFD2_D46009C10000__INCLUDED_)
