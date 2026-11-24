// GroupName.h : header file
//

#include "GroupTreeCtrl.h"

class Player;

/////////////////////////////////////////////////////////////////////////////
// CGroupName dialog

class CGroupName : public CDialog
{
// Construction
public:
	CGroupName(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CGroupName)
	enum { IDD = IDD_GROUP_NAME };
	CString	m_Name;
	int		m_GroupNum;
	//}}AFX_DATA



// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGroupName)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CGroupName)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
