// EventPropertyPage.h : header file
//

#ifndef __EVENTPROPERTYPAGE_H__
#define __EVENTPROPERTYPAGE_H__

class CEventPropertySheet;

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageAttack dialog

class CEventPropertyPageAttack : public CPropertyPage
{
	DECLARE_DYNCREATE(CEventPropertyPageAttack)

// Construction
public:
	CEventPropertyPageAttack();
	~CEventPropertyPageAttack();

// Dialog Data
	//{{AFX_DATA(CEventPropertyPageAttack)
	enum { IDD = IDD_PROPPAGE_EVENT_ATTACK };
	int		m_iGroup1;
	int		m_iGroup2;
	//}}AFX_DATA
	CEventPropertySheet *m_pSheet;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CEventPropertyPageAttack)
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
	//{{AFX_MSG(CEventPropertyPageAttack)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageTalk dialog

class CEventPropertyPageTalk : public CPropertyPage
{
	DECLARE_DYNCREATE(CEventPropertyPageTalk)

// Construction
public:
	CEventPropertyPageTalk();
	~CEventPropertyPageTalk();

// Dialog Data
	//{{AFX_DATA(CEventPropertyPageTalk)
	enum { IDD = IDD_PROPPAGE_EVENT_TALK };
	CString	m_szNodeName;
	int		m_iPlayerNum;
	BOOL	m_bTalkNow;
	//}}AFX_DATA
	CEventPropertySheet *m_pSheet;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CEventPropertyPageTalk)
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
	//{{AFX_MSG(CEventPropertyPageTalk)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageMove dialog

class CEventPropertyPageMove : public CPropertyPage
{
	DECLARE_DYNCREATE(CEventPropertyPageMove)

// Construction
public:
	CEventPropertyPageMove();
	~CEventPropertyPageMove();

// Dialog Data
	//{{AFX_DATA(CEventPropertyPageMove)
	enum { IDD = IDD_PROPPAGE_EVENT_MOVE };
	int		m_iXCell;
	int		m_iYCell;
	BOOL	m_bStay;
	int		m_iPlayerNum;
	BOOL	m_iTeleport;
	//}}AFX_DATA
	CEventPropertySheet *m_pSheet;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CEventPropertyPageMove)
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
	//{{AFX_MSG(CEventPropertyPageMove)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageDoor dialog

class CEventPropertyPageDoor : public CPropertyPage
{
	DECLARE_DYNCREATE(CEventPropertyPageDoor)

// Construction
public:
	CEventPropertyPageDoor();
	~CEventPropertyPageDoor();

// Dialog Data
	//{{AFX_DATA(CEventPropertyPageDoor)
	enum { IDD = IDD_PROPPAGE_EVENT_DOOR };
	int		m_iDoorState;
	int		m_iKeyNum;
	//}}AFX_DATA
	CEventPropertySheet *m_pSheet;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CEventPropertyPageDoor)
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
	//{{AFX_MSG(CEventPropertyPageDoor)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


#endif // __EVENTPROPERTYPAGE_H__
