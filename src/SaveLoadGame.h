// SaveLoadGame.h : header file
//

#ifndef _SAVELOADGAME_H_
#define _SAVELOADGAME_H_

/////////////////////////////////////////////////////////////////////////////
// CSaveLoadGame dialog

class CSaveLoadGame : public CDialog
{
// Construction
public:
	CSaveLoadGame(const int &s, const int &ws, saved_struct sg[10], CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSaveLoadGame)
	enum { IDD = IDD_SAVELOADGAME };
	CEdit	m_Description;
	CButton	m_Game9;
	CButton	m_Game8;
	CButton	m_Game7;
	CButton	m_Game6;
	CButton	m_Game5;
	CButton	m_Game4;
	CButton	m_Game3;
	CButton	m_Game2;
	CButton	m_Game10;
	CButton	m_Game1;
	//}}AFX_DATA

	int save;
	CString Title;
	saved_struct *saved_games;
	int selected;
	BOOL OnInitDialog();
	CString m_SavedDescription;
	void SetGame( const int &which );
	void SetChecks();
	void OnOK();




// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSaveLoadGame)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSaveLoadGame)
	afx_msg void OnGame1();
	afx_msg void OnGame10();
	afx_msg void OnGame2();
	afx_msg void OnGame3();
	afx_msg void OnGame4();
	afx_msg void OnGame5();
	afx_msg void OnGame6();
	afx_msg void OnGame7();
	afx_msg void OnGame8();
	afx_msg void OnGame9();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif