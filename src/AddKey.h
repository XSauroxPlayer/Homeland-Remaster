// AddKey.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAddKey dialog

class CAddKey : public CDialog
{
// Construction
public:
	CAddKey(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CAddKey)
	enum { IDD = IDD_MODIFY_KEY };
	CString	m_KeyDesc;
	int		m_KeyNum;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAddKey)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CAddKey)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
