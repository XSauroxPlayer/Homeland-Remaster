// MainFrmDialog.h : header file
//
#ifndef _MAINFRMDIALOG_H_
#define _MAINFRMDIALOG_H_

class Player;
enum { MAIN_FRAME_DIALOG, PLAYER_INFO, PLAYER_INFO2, BUILD_WORLD };

/////////////////////////////////////////////////////////////////////////////
// CMainFrmDialog dialog

class CMainFrmDialog : public CDialog
{
// Construction
public:
	CMainFrmDialog(UINT id, CWnd* pParent = NULL);   // standard constructor

	Player *m_pPlayer;
	virtual int Update( int iFlag=0 ) { return 1;}
	virtual Player *ChangePlayer() { return NULL; }
	virtual int Type() { return MAIN_FRAME_DIALOG; }

// Dialog Data
	//{{AFX_DATA(CMainFrmDialog)
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrmDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMainFrmDialog)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif