// EditTransparent.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "EditTransparent.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEditTransparent

CEditTransparent::CEditTransparent()
{
}

CEditTransparent::~CEditTransparent()
{
}


BEGIN_MESSAGE_MAP(CEditTransparent, CEdit)
	//{{AFX_MSG_MAP(CEditTransparent)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEditTransparent message handlers

void CEditTransparent::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	//dc.SetBkMode( TRANSPARENT );
	//dc.SetBkColor( 0x00000000);

	
	// Do not call CEdit::OnPaint() for painting messages
}
