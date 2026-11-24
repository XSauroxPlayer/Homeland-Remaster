// PlayerPropertySheet.h : header file
//
// This class defines custom modal property sheet 
// CPlayerPropertySheet.
 
#ifndef __PLAYERPROPERTYSHEET_H__
#define __PLAYERPROPERTYSHEET_H__

#include "PlayerPropertyPage.h"

/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertySheet

class CPlayerPropertySheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CPlayerPropertySheet)

// Construction
public:
	CPlayerPropertySheet(CWnd* pParentWnd = NULL);

// Attributes
public:
	CPlayerPropertyPageAttributes m_Page1;
	CPlayerPropertyPageStats m_Page2;
	CPlayerPropertyPageEquipment m_Page3;
	CPlayerPropertyPageSpells m_Page4;
	CPlayerPropertyPageCombat m_Page5;
	CPlayerPropertyPageBuild m_Page6;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPlayerPropertySheet)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CPlayerPropertySheet();

// Generated message map functions
protected:
	//{{AFX_MSG(CPlayerPropertySheet)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif	// __PLAYERPROPERTYSHEET_H__