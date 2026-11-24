// StateButton.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "StateButton.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CStateButton

CStateButton::CStateButton( BOOL not_disabled, CPoint &pt, CWnd *pParentWnd, UINT nID,
						   UINT bm1, UINT bm2, UINT bm3, UINT bm4)
{
	DWORD dwStyle = WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON;
	if (!not_disabled) dwStyle |= WS_DISABLED;
	Create("", dwStyle, CRect(pt.x, pt.y, pt.x-1, pt.y-1), pParentWnd/*AfxGetMainWnd()*/, nID) ;
	LoadBitmaps( bm1, bm2 ); //, bm3, bm4 );
	SizeToContent();
	Set( 0 );
}

CStateButton::~CStateButton()
{
}


BEGIN_MESSAGE_MAP(CStateButton, CButton)
	//{{AFX_MSG_MAP(CStateButton)
	ON_WM_LBUTTONUP()
	ON_WM_KILLFOCUS()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStateButton message handlers

void CStateButton::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// any time you release, you should lose focus
	CRect rcButton;
	GetClientRect( rcButton );

	if (point.x < 0 || point.x > rcButton.Width() || point.y < 0 || point.y > rcButton.Height())
		GetParent()->SetFocus();

	CButton::OnLButtonUp(nFlags, point);

}


void CStateButton::OnKillFocus(CWnd* pNewWnd) 
{
	//CButton::OnKillFocus(pNewWnd);
	
	SetCheck( m_iSaveState );
	
}
