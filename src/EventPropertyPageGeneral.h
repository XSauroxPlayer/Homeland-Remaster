// EventPropertyPageGeneral.h : header file
//

class CEventPropertySheet;

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageGeneral dialog

class CEventPropertyPageGeneral : public CPropertyPage
{
	DECLARE_DYNCREATE(CEventPropertyPageGeneral)

// Construction
public:
	CEventPropertyPageGeneral();
	~CEventPropertyPageGeneral();

// Dialog Data
	//{{AFX_DATA(CEventPropertyPageGeneral)
	enum { IDD = IDD_PROPPAGE_EVENT_GENERAL };
	CString	m_szDesc;
	int		m_iEventNum;
	int		m_iNextEventNum;
	//}}AFX_DATA
	CEventPropertySheet *m_pSheet;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CEventPropertyPageGeneral)
	public:
	virtual BOOL OnSetActive();
	virtual LRESULT OnWizardNext();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CEventPropertyPageGeneral)
	afx_msg void OnAttackEvent();
	afx_msg void OnDoor();
	afx_msg void OnGiveItem();
	afx_msg void OnJoinGroup();
	afx_msg void OnMoveTo();
	afx_msg void OnTalk();
	afx_msg void OnTeachSpell();
	afx_msg void OnSleep();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};
