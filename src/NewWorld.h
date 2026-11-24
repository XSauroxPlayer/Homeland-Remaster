// NewWorld.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CNewWorld dialog

class CNewWorld : public CDialog
{
// Construction
public:
	CNewWorld(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CNewWorld)
	enum { IDD = IDD_NEW_WORLD };
	CString	m_Path;
	BOOL	m_bNoLoadPlayers;
	CString	m_szDefaultWorldName;
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNewWorld)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CNewWorld)
	afx_msg void OnDefaultWorld();
	afx_msg void OnNewWorld();
	afx_msg void OnLoadWorld();
	afx_msg void OnKillfocusPath();
	virtual BOOL OnInitDialog();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	int CheckPath();
};
