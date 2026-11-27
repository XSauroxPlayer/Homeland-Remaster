#if !defined(AFX_SETUPWND_H__6E55BF41_888B_11D1_85FD_444553540000__INCLUDED_)
#define AFX_SETUPWND_H__6E55BF41_888B_11D1_85FD_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// SetupWnd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSetupWnd window
#include "DirectDrawButton.h"
#include "DDialog.h"
class Image;
class CMenuFlipWnd;
#include "DDScrollBar.h"

class CSetupWnd : public CDDialog
{
// Construction
public:
	CSetupWnd( const int &iFullScreen, const int &iSaveOn, const int &iOKOn );
	static Image *m_pBackgroundImage[9];
	enum { FULLSCREEN, REDUCED, TITLE, MUSIC, MUSICBAR, MUSICTAB, SOUND, SOUNDBAR, SOUNDTAB };
	int m_iFullScreen;
	CDirectDrawButton m_NewGame;
	CDirectDrawButton m_Load;
	CDirectDrawButton m_Save;
	CDirectDrawButton m_Options;
	CDirectDrawButton m_ViewIntro;
	CDirectDrawButton m_Credits;
	CDirectDrawButton m_Sound;
	CDirectDrawButton m_Music;
	CDirectDrawButton m_Exit;
	CDirectDrawButton m_OK;
	CDirectDrawButton m_QuickLoad;
	CDDScrollBar m_MusicBar, m_SoundBar;
	int m_iOKOn, m_iSaveOn;
	int m_iMusicLevel, m_iSoundLevel;
	//CMenuFlipWnd *m_pFlipWnd;
	int SetMusicLevel( const int &iLevel );
	int SetSoundLevel( const int &iLevel );
	void HideButtons();
	void Enable( const int &iEnable );

// Attributes
public:

// Operations
public:
	virtual int DoModal();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSetupWnd)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CSetupWnd();

	// Generated message map functions
protected:
	//{{AFX_MSG(CSetupWnd)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnNewGame();
	afx_msg void OnQuickLoad();
	afx_msg void OnLoadGame();
	afx_msg void OnSaveGame();
	afx_msg void OnViewIntro();
	afx_msg void OnCredits();
	afx_msg void OnSound();
	afx_msg void OnMusic();
	afx_msg void OnOK();
	afx_msg void OnExit();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnActivateApp(BOOL bActive, DWORD hTask);
	afx_msg void OnThruIntro();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	// the screen's resolution and scale, in the in-game window
	static CRect ScreenRowRect( int iRow );
	void StepScreen( int iResStep, int iScaleStep );
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SETUPWND_H__6E55BF41_888B_11D1_85FD_444553540000__INCLUDED_)
