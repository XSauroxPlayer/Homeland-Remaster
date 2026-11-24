// Store.h : header file
//

class Store : public Object {
	DECLARE_SERIAL( Store )
public:
	CObList m_ForSale, m_ToBuy;
	int m_iStoreNum;
	~Store();
	virtual void Serialize( CArchive &ar );
};


/////////////////////////////////////////////////////////////////////////////
// CStore dialog

class CStore : public CDialog
{
// Construction
public:
	CStore(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CStore)
	enum { IDD = IDD_STORE };
	CListBox	m_ToBuy;
	CListBox	m_ForSale;
	CString	m_Name;
	int		m_Number;
	//}}AFX_DATA
	Store *m_pStore;
	void UpdateEntries();
	int	m_iLength;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStore)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CStore)
	afx_msg void OnAddForSale();
	afx_msg void OnAddToBuy();
	virtual BOOL OnInitDialog();
	afx_msg void OnDeleteForSale();
	afx_msg void OnDeleteToBuy();
	virtual void OnOK();
	afx_msg void OnDblclkForSale();
	afx_msg void OnDblclkToBuy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
/////////////////////////////////////////////////////////////////////////////
// CPrice dialog

class CPrice : public CDialog
{
// Construction
public:
	CPrice(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPrice)
	enum { IDD = IDD_PRICE };
	int		m_Price;
	int		m_Nominal;
	CString	m_Name;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPrice)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPrice)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
