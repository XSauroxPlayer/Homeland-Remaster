// StoreList.h : header file
//

#include "ListDragBox.h"
/////////////////////////////////////////////////////////////////////////////
// CStoreList dialog

class CStoreList : public CDialog
{
// Construction
public:
	CStoreList(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CStoreList)
	enum { IDD = IDD_STORE_LIST };
	CListDragBox	m_Stores;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStoreList)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CStoreList)
	afx_msg void OnNewStore();
	virtual BOOL OnInitDialog();
	afx_msg void OnDeleteStore();
	afx_msg void OnDblclkAvailableStores();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
