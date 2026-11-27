#if !defined(AFX_DIRECTDRAWBUTTON_H__858B1F61_BB41_11D0_85FB_444553540000__INCLUDED_)
#define AFX_DIRECTDRAWBUTTON_H__858B1F61_BB41_11D0_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DirectDrawButton.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDirectDrawButton window
#define DIRECTDRAW_VERSION 0x0300
#include <DDraw.h>
#include "DSound.h"
class Image;
class CDDString;

class CDirectDrawButton : public CButton
{
// Construction
public:
	CDirectDrawButton();
	CRect m_rcScreen;

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDirectDrawButton)
	public:
	virtual BOOL Create(LPCTSTR lpszCaption, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
	//}}AFX_VIRTUAL
	BOOL m_bHighlightOnMouseMovement;
	BOOL m_bDisplayTextOnMouseMovement;
	void SetText( const CString &sz ) { m_szText = sz;  m_bDisplayTextOnMouseMovement = TRUE; }
	CString m_szText;
	Image *m_pImageOff, *m_pImageOn, *m_pImageHeld, *m_pImageDisabled;
	int m_iImageOff, m_iImageOn, m_iImageHeld, m_iImageDisabled, m_iWhich;
	void Set( const int &iWhich ) ;
	UINT m_uiTimerID;
	BOOL m_bTimer;
	CPoint m_ptMouse;
	int m_iSysMem;  // DDSurf in system memory
	void UseSystemMemory() { m_iSysMem = 1; }
	void UseVideoMemory() { m_iSysMem = 0; }
	void UseTimer( BOOL bTimer ) { m_bTimer = bTimer; }

// Implementation
public:
	int Restore();
	void SetTransparency( const int &iTrans );
	int m_iTransCol;
	int m_iNoColorKey;
	bool LoadBitmaps( const int &iImageOff, const int &iImageOn, 
		int iImageHeld = 0, int iImageDisabled = 0);
	bool SetBitmaps( Image *pImageOff, Image *pImageOn,
		Image *pImageHeld = NULL, Image *pImageDisabled = NULL );
	void SetText( const CString &szText, const int &iColorOff, 
		const int &iColorOn, int iColorHeld = -1, int iColorDisabled = -1 );
	CDDString *m_pStringOff, *m_pStringOn, *m_pStringHeld, *m_pStringDisabled;
	virtual ~CDirectDrawButton();
	void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	LPDDSURFACEVERSION m_pTargetSurf;

	// sounds
	static int m_iCnt;
	BOOL m_bSoundOn;
	void SoundOn() { m_bSoundOn = TRUE; }
	void SoundOff() { m_bSoundOn = FALSE; }

	virtual int SelectSound() { return PlaySound( m_pSound, st_Select, 3 ); }
	virtual int ClickSound() { return PlaySound( m_pSound, st_Click, 2 ); }
	enum { st_Select, st_Select2, st_Select3, st_Click, st_Click2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];

	// Generated message map functions
protected:
	//{{AFX_MSG(CDirectDrawButton)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnEnable(BOOL bEnable);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIRECTDRAWBUTTON_H__858B1F61_BB41_11D0_85FB_444553540000__INCLUDED_)
