// World.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CWorld dialog

class CWorld : public CDialog
{
// Construction
public:
	CWorld(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CWorld)
	enum { IDD = IDD_WORLD };
	CButton	m_bTrainingLoop;
	CString	m_LoopFileName;
	int		m_TimeInc;
	BOOL	m_bNoLoadPlayers;
	//}}AFX_DATA
	BOOL m_bLoop;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWorld)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CWorld)
	afx_msg void OnLoadWorld();
	afx_msg void OnSaveWorld();
	afx_msg void OnNewWorld();
	afx_msg void OnTrainingLoop();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnKillfocusTimeInc();
	afx_msg void OnClearKnownWorld();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
