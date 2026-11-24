// NewBuilding.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CNewBuilding dialog

class CNewBuilding : public CDialog
{
// Construction
public:
	CNewBuilding(const int &l, const int &t, const int &w, const int &h, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CNewBuilding)
	enum { IDD = IDD_NEW_BUILDING };
	CString	m_BuildingName;
	int		m_XPos;
	int		m_YPos;
	//}}AFX_DATA

	int top, left, width, height; // allowable cells for new building


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNewBuilding)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CNewBuilding)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
