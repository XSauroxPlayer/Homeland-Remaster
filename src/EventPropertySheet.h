// EventPropertySheet.h : header file
//
// This class defines custom modal property sheet 
// CEventPropertySheet.
 // CEventPropertySheet has been customized to include
// a preview window.
 
#ifndef __EVENTPROPERTYSHEET_H__
#define __EVENTPROPERTYSHEET_H__

#include "EventPreviewWnd.h"

/////////////////////////////////////////////////////////////////////////////
// CEventPropertySheet

class CEventPropertySheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CEventPropertySheet)

// Construction
public:
	CEventPropertySheet(CWnd* pParentWnd = NULL);

// Attributes
public:
	CEventPreviewWnd m_wndPreview;
	int	m_iWhichPage;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEventPropertySheet)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CEventPropertySheet();
		 virtual BOOL OnInitDialog();

// Generated message map functions
protected:
	//{{AFX_MSG(CEventPropertySheet)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif	// __EVENTPROPERTYSHEET_H__