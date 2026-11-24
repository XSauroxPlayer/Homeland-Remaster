// PlayerPropertySheet.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "PlayerPropertySheet.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertySheet

IMPLEMENT_DYNAMIC(CPlayerPropertySheet, CPropertySheet)

CPlayerPropertySheet::CPlayerPropertySheet(CWnd* pWndParent)
	 : CPropertySheet(IDS_PROPSHT_CAPTION, pWndParent)
{
}

CPlayerPropertySheet::~CPlayerPropertySheet()
{
}


BEGIN_MESSAGE_MAP(CPlayerPropertySheet, CPropertySheet)
	//{{AFX_MSG_MAP(CPlayerPropertySheet)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertySheet message handlers


