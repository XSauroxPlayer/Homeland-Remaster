// KeySelection.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CKeySelection dialog

class CKeySelection : public CDialog
{
// Construction
public:
	CKeySelection(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CKeySelection)
	enum { IDD = IDD_KEY_SELECTION };
	CEdit	m_XDesc;
	CButton	m_NewKey;
	CString	m_KeyDesc;
	int		m_KeyNum;
	int		m_ImageNumX;
	CString	m_szName;
	//}}AFX_DATA
	int xlimit;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CKeySelection)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CKeySelection)
	virtual BOOL OnInitDialog();
	afx_msg void OnNewKey();
	afx_msg void OnChangeKeyNumber();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
