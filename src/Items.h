// Items.h : header file
//

#include "ListDragBox.h"

/////////////////////////////////////////////////////////////////////////////
// CItems dialog

class Object;

class CItems : public CDialog
{
// Construction
public:
	CItems(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CItems)
	enum { IDD = IDD_CHOOSE_ITEM };
	CComboBox	m_ChooseList;
	CListDragBox	m_List;
	//}}AFX_DATA
	CObList m_ChosenItems;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CItems)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CItems)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnDblclkPartlist();
	afx_msg void OnSelchangeChooseList();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
