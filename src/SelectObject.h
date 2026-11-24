// SelectObject.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSelectObject dialog

class Object;
class CSelectObject : public CDialog
{
// Construction
public:
	CSelectObject(CObList *m_pList, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSelectObject)
	enum { IDD = IDD_SELECTOBJECT };
	CListBox	m_ObjectSelect;
	//}}AFX_DATA

	CString Title;
	CObList *m_pObjectList;
	Object *m_pChosenObject;
	BOOL OnInitDialog();
	void OnOK();


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSelectObject)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSelectObject)
	afx_msg void OnDblclkObjectList();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
