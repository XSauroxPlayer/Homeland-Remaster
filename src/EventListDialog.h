// EventListDialog.h : header file
//

#include "ListDragBox.h"
class CGameEvent;

/////////////////////////////////////////////////////////////////////////////
// CEventListDialog dialog

class CEventListDialog : public CDialog
{
// Construction
public:
	CEventListDialog(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CEventListDialog)
	enum { IDD = IDD_EVENT_LIST };
	CListDragBox	m_Events;
	//}}AFX_DATA
	void OnWizard( CGameEvent *pEvent = NULL );


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEventListDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CEventListDialog)
	virtual BOOL OnInitDialog();
	afx_msg void OnNewEvent();
	afx_msg void OnDeleteEvent();
	afx_msg void OnDblclkAvailableEvents();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
