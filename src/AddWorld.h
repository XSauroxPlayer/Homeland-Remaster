// AddWorld.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAddWorld dialog

class CAddWorld : public CDialog
{
// Construction
public:
	CAddWorld(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CAddWorld)
	enum { IDD = IDD_ADDWORLD };
	long	m_XSize;
	long	m_YSize;
	CString	m_WorldName;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAddWorld)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CAddWorld)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
