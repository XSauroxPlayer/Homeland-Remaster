// Teleport.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTeleport dialog

class CTeleport : public CDialog
{
// Construction
public:
	CTeleport(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTeleport)
	enum { IDD = IDD_TELEPORT };
	int		m_NewXCell;
	int		m_NewYCell;
	int		m_OldXCell;
	int		m_OldYCell;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTeleport)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTeleport)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
