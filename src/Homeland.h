// Homeland.h : main header file for the HOMELAND application
//

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#define NOMC

#include "resource.h"       // main symbols
#include "assert.h"

/////////////////////////////////////////////////////////////////////////////
// CHomelandApp:
// See Homeland.cpp for the implementation of this class
//
class CDMouse;

class CHomelandApp : public CWinApp
{
public:
	CHomelandApp();

	CDMouse *m_pMouse;
	LONG m_lOldTime;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHomelandApp)
	public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();
	virtual BOOL OnIdle(LONG lCount);
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CHomelandApp)
	afx_msg void OnAppAbout();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
