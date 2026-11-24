#if !defined(AFX_STATUSWND_H__F7ADC4A1_AD7E_11D1_AFD2_D46009C10000__INCLUDED_)
#define AFX_STATUSWND_H__F7ADC4A1_AD7E_11D1_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// StatusWnd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CStatusWnd window
class Player;
class Image;
class CDDString;
#include "DirectDrawButton.h"
#include "DDialog.h"
#include "DDEdit.h"
#include "DDScrollBar.h"

class CStatusWnd : public CDDialog
{
// Construction
public:
	CArray< CDDString *, CDDString *> m_arLines;
	int m_iLines;

	CStatusWnd(Player *pMain, CWnd* pParent);
	void SetPlayer(Player *pPlayer );
	Player *m_pPlayer;
	Image *m_pBackgroundImage, *m_pFaceImage, *m_pFrame, *m_pMagicProp;
	CDirectDrawButton m_OK;
	CPoint m_ptTL;
	CDDEdit	m_MagicProp;
	CDDScrollBar m_MagicPropBar;

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStatusWnd)
	protected:
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CStatusWnd();
	int SetStrings();
	CPoint m_ptDraw;
	int m_iColor, m_iDely;
	void PaintMagic();
	void PaintWeapons();
	void PaintExperience();
	virtual void OnOK();

	// Generated message map functions
protected:
	//{{AFX_MSG(CStatusWnd)
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnNcMouseMove(UINT nHitTest, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STATUSWND_H__F7ADC4A1_AD7E_11D1_AFD2_D46009C10000__INCLUDED_)
