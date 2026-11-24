// EventPropertyPageGive.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageGive dialog
class CEventPropertySheet;

class CEventPropertyPageGive : public CPropertyPage
{
	DECLARE_DYNCREATE(CEventPropertyPageGive)

// Construction
public:
	CEventPropertyPageGive();
	~CEventPropertyPageGive();

// Dialog Data
	//{{AFX_DATA(CEventPropertyPageGive)
	enum { IDD = IDD_PROPPAGE_EVENT_GIVE };
	int		m_iKeyNum;
	int		m_iPlayerNumGive;
	int		m_iPlayerNumReceive;
	//}}AFX_DATA
	CEventPropertySheet *m_pSheet;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CEventPropertyPageGive)
	public:
	virtual BOOL OnSetActive();
	virtual LRESULT OnWizardBack();
	virtual BOOL OnWizardFinish();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CEventPropertyPageGive)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
