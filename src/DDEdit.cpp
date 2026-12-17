// DDEdit.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "Globals.h"
#include "DDEdit.h"
#include "DDString.h"
#include "Translate.h"
#include "Bitmap.h"
#include "DDScrollBar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDDEdit

CDDEdit::CDDEdit( int iNumVisibleLines, int iLineLength, BOOL bWritable  ) :  
	m_bWindowCreated( FALSE ), m_iBorder( 3 ),
	m_iLastColor( CSTRINGCOLOR ), m_iLastOutline( CSTRINGOUTLINE ),
	m_pScrollBar( NULL ), m_iDrawWhileFlipping( 0 ),
	m_pTargetSurf( NULL ), m_pBack1( NULL ), m_pBack2( NULL )
{
	m_iNumVisibleLines = iNumVisibleLines;
	m_iLineLength = iLineLength;
	m_iTopVisibleLine = 0;
	m_bWritable = bWritable;
	m_pForeground = NULL;

	m_szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 

	m_arLines.SetSize( 20, 20 ); // initialize 20 lines, grow by 20
	m_iLines = 0;
	for (int i=0; i<m_arLines.GetSize(); i++) m_arLines[i] = NULL;

	m_iClear = 0;
}

void CDDEdit::SetLines( int iNumVisibleLines, int iLineLength  ) {
	app_assert( m_bWindowCreated );

	m_iNumVisibleLines = iNumVisibleLines;
	m_iLineLength = iLineLength;
	m_iTopVisibleLine = 0;

	int iWidth = iLineLength * CDDString::m_iCharWidth + 2 * m_iBorder;
	int iHeight = m_iNumVisibleLines * CDDString::m_iCharHeight + 2 * m_iBorder;
	//SetWindowPos( &wndTop, 0, 0, iWidth, iHeight, SWP_NOMOVE | SWP_NOREDRAW );

	// create image	
	CRect rcThis;
	GetClientRect( rcThis );
	if (m_pForeground != NULL) {
		delete m_pForeground;
		m_pForeground = NULL;
	}
	m_pForeground = new Image();
	m_pForeground->m_iNoColorKey = 1; 
	m_pForeground->Set( rcThis.Width(), rcThis.Height(), 0, 0, 0, 1, 1 );

}

CRect CDDEdit::GetViewRect() {
	return CRect( m_iBorder, m_iBorder, 
		m_iLineLength * CDDString::m_iCharWidth + 2 * m_iBorder,
		m_iNumVisibleLines * CDDString::m_iCharHeight + 2 * m_iBorder );
}

CDDEdit::~CDDEdit()
{
	if (m_pForeground != NULL) delete m_pForeground;
	m_pForeground = NULL;
	ClearAll();
}


BEGIN_MESSAGE_MAP(CDDEdit, CWnd)
	//{{AFX_MSG_MAP(CDDEdit)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
	ON_WM_MOUSEACTIVATE()
	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
	ON_WM_CHAR()
	ON_WM_LBUTTONDOWN()
	ON_WM_KEYUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CDDEdit message handlers

BOOL CDDEdit::Create( CWnd *pParent, CRect rcThis, UINT id, int iBorder ) {
	// if window has already been created, return having done nothing
	if(m_bWindowCreated == TRUE) return 0;

	m_iBorder = iBorder;

	// create window
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_CHILD | WS_VISIBLE, 
		rcThis, 
		/*
		rcThis.left,
		rcThis.top,
		rcThis.Width(),
		rcThis.Height(),
		*/
		pParent, id)) return FALSE;

	// chat window
	m_iNumVisibleLines = (rcThis.Height() - 2 * m_iBorder) / CDDString::m_iCharHeight;
	m_iLineLength = ( rcThis.Width() - 2 * m_iBorder) / CDDString::m_iCharWidth; // -22 for arrows
	//m_Chat.SetLines( m_iNumRows, m_iNumCols );

	// create image
	m_pForeground = new Image();
	m_pForeground->Set( rcThis.Width(), rcThis.Height(), 0, 0, 0, 1, 1 );

	// up and down buttons for list
	// the window is shown, but not activated so that the focus is not taken from the 
	// parent window
	//ShowWindow(SW_SHOWNA);

	// make sure that the window isn't created twice in the same instance
	m_bWindowCreated = TRUE;	

	return TRUE;
}

int CDDEdit::AddLines( CString szLines, int iColor, int iOutline ) {
	m_szWholeString = m_szWholeString + szLines; // keeps original around
	szLines = Tr( szLines );
	m_iLastColor = iColor;
	m_iLastOutline = iOutline;

	CRect rcThis;
	GetClientRect( rcThis );
	int iTotPixelLength = rcThis.Width();

	// parse the lines and add them in
	while (szLines.GetLength() > 0) {

		// first look for a carriage return in first n characters
		int iPixelLength = 0, iLastSpace = -1, iExtraChar = 0;
		for (int i=0; i < szLines.GetLength(); i++) {
			if (szLines[i] == '\r' || szLines[i] == '\n') {
				iLastSpace = i;
				iExtraChar = 1;
				break;
			} else {
				// accumulate pixel length... mark each space as the
				// potential cutoff
				int iCharWidth = CDDString::CharSize( szLines[i] );
				if (iPixelLength + iCharWidth > iTotPixelLength) {
					// get out... iLastSpace will be the split point
					break;
				}
				iPixelLength += iCharWidth;
				if (szLines[i] == ' ') iLastSpace = i;
			}
		}
		if (i==szLines.GetLength()) iLastSpace = i;
		if (iLastSpace < 0) {
			iLastSpace = i;
		}
		// always take at least one character, else this never ends
		if (iLastSpace == 0 && !iExtraChar) iLastSpace = max( i, 1 );
		//app_assert( iLastSpace >= 0 );

		CString szLeft = szLines.Left( iLastSpace );
		szLeft.TrimLeft();
		szLeft.TrimRight();
		CDDString *pString = new CDDString( szLeft, iColor, iOutline, 1 );
		//pString->SetLetterColor( iColor );
		//pString->SetOutlineColor( iOutline );
		m_arLines.SetAtGrow( m_iLines++, pString );

		// iExtraChar knocks out the '\r', etc.
		szLines = szLines.Right( szLines.GetLength() - iLastSpace - iExtraChar ); 
		int iFoundRet = 0, iFoundChar = 0;
		for (i=0; i<szLines.GetLength() && !iFoundRet && !iFoundChar; i++) {
			if (szLines[i] == '\r' || szLines[i] == '\n') iFoundRet = 1;
			if (szLines[i] != ' ') iFoundChar = 1;
		}
		if (!iFoundRet) szLines.TrimLeft();
		szLines.TrimRight();
	}

	if (m_pScrollBar != NULL) { // adjust scroll bar
		m_pScrollBar->m_iHiddenMax = m_iLines - m_iNumVisibleLines;
		m_pScrollBar->SetBarPos();
	}

	if(m_bWindowCreated) InvalidateRect( NULL );
	return 1;
}

void CDDEdit::AddChar( UINT iChar ) {
	if (!m_bWritable) return;

	CString szTemp;
	char chr = (char) iChar;
	if (iChar == 8) { // delete
		szTemp = m_szWholeString.Left( m_szWholeString.GetLength() - 1 );
	} else if ((chr >= 'a' && chr <='z') || 
		(chr >= 'A' && chr <= 'Z') || 
		(chr >='0' && chr <= '9') || 
		(chr == ' ') ||
		(chr == '\'') ||
		(chr == '\"') ||
		(chr == ',') ||
		(chr == '.')){
		char c( iChar );
		szTemp.Format("%s%c", m_szWholeString, c );
	} else {
		// for breakpts
		szTemp = m_szWholeString;
		m_iLineLength--; // cause I'm gonna add one below
		chr = chr;
	}

	szTemp = szTemp.Left( m_iLineLength + 1 );

	// delete and redraw string
	ClearAll();
	AddLines( szTemp, m_iLastColor, m_iLastOutline );

}

void CDDEdit::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	int iExtended = ( nFlags & 0x0080 );
	int iRepeat = (nFlags & 0x4000 );

	//if (nChar == VK_ESCAPE) {
		WPARAM wParam;
		LPARAM lParam;
		wParam = nChar;
		lParam = (LPARAM) nFlags;
		CWnd *pParent = GetParent();
		if (pParent != NULL) 
			pParent->PostMessage( WM_KEYDOWN, wParam, lParam );
	//}
	//AddChar( nChar );

	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CDDEdit::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
		WPARAM wParam;
		LPARAM lParam;
		wParam = nChar;
		lParam = (LPARAM) nFlags;
		CWnd *pParent = GetParent();
		if (pParent != NULL) 
			pParent->PostMessage( WM_KEYUP, wParam, lParam );
	
	CWnd::OnKeyUp(nChar, nRepCnt, nFlags);
}

void CDDEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	AddChar( nChar );
	
	CWnd::OnChar(nChar, nRepCnt, nFlags);
}

void CDDEdit::ClearAll() {
	if (m_arLines.GetSize() == 0) return;

	for (int i=0; i<m_arLines.GetSize(); i++) {
		if (m_arLines[i] != NULL) delete m_arLines[i];
	}
	m_arLines.RemoveAll();
	m_iTopVisibleLine = 0;
	m_iLines = 0;
	m_szWholeString = CString("");
	if (m_hWnd != NULL) RedrawWindow();
}

void CDDEdit::SetBackground( Image *pBackground, CRect rcBackground ) {
	m_pBackground = pBackground;
	m_rcBack = rcBackground;
	m_iClear = 1;
}

void CDDEdit::SetImages( Image *pBack1, Image *pBack2, CRect rcBackground ) {
	m_pBack1 = pBack1, m_pBack2 = pBack2;
	m_rcBack = rcBackground;
	m_iClear = 1;
}

int CDDEdit::Draw() {
	if (m_pForeground == NULL) return 0;
	if (m_hWnd == NULL) return 0; // window hasn't been drawn yet

	if(!m_bWindowCreated) return 0;

	int iHighlight = 0;
	if ( GetFocus() == this && m_bWritable) { // if writable, highlight
		iHighlight = 1;
	}

	CRect rcThis;
	//GetWindowRect( rcThis );
	GetClientRect( rcThis );

	// fill background
	for (int i=0; i<2 && !m_iClear; i++) {
		if (i==0 && !iHighlight) continue; // skip first step if no highlight
		DDBLTFX ddbltfx;
		ddbltfx.dwSize = sizeof(DDBLTFX);
		ddbltfx.dwFillColor = (i==0 && iHighlight) ? GetColor(CRED) : GetColor(CBLACK);
		HRESULT hresult;
		CRect rcBack( rcThis );
		if (iHighlight && i==1) { // 2nd step... don't cover up the highlight
			rcBack.left += m_iBorder;
			rcBack.right -= 2 * m_iBorder - 1;
			rcBack.top += m_iBorder;
			rcBack.bottom -= 2 * m_iBorder - 1;
		}
		if ((hresult=m_pForeground->m_pSurf[0].m_pDDSurface->Blt( rcBack, NULL, NULL, DDBLT_WAIT |
			DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
			if (hresult == DDERR_SURFACELOST) {
				m_pForeground->m_pSurf[0].m_pDDSurface->Restore();
				if ((hresult=m_pForeground->m_pSurf[0].m_pDDSurface->Blt( rcBack, NULL, NULL, DDBLT_WAIT |
					DDBLT_COLORFILL, &ddbltfx)) != DD_OK) return 0;
			}
		}
	}

	if (GetFocus() == this && m_pBack1 != NULL) {
		m_pBackground = m_pBack1;
	}
	if (GetFocus() != this && m_pBack2 != NULL) {
		m_pBackground = m_pBack2;
	}

	if (m_iClear && m_pBackground != NULL) {
		CRect rcDest;
		GetClientRect( rcDest );
		CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
		int iSaveColorKey = m_pBackground->m_iNoColorKey;
		m_pBackground->m_iNoColorKey = 1;
		m_pBackground->put( m_pForeground->m_pSurf[0].m_pDDSurface, ptDest, rcDest,
			m_rcBack, 0, 0 );
		m_pBackground->m_iNoColorKey = iSaveColorKey;
	}
	// first draw background (to clear out old stuff
	// loop thru background draws and repeat pattern from top of
	// edit box (possibly hidden) to bottom (possibly hidden)
	/*
	for (int i=0; i<(m_iLines * m_iCharHeight) / m_rcBack.Height(); i++) {
		CRect rcInt, rcTemp;
		rcTemp = rcThis;
		rcTemp.top = i * m_rcBack.Height();
		rcTemp.bottom = (i+1) * m_rcBack.Height();
		if (rcInt.IntersectRect( rcThis, rcTemp )) {
			int iTopDiff = rcInt.top - rcTemp.top;
			m_pBackSurf->BltFast( m_pDDSurf, 
				m_rcBack.left, m_rcBack.top + iTopDiff, // from
				rcInt.left, rcInt.top, rcInt.right, rcInt.bottom, // to
				DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY );
		}
	}
	*/


	// now go thru and draw strings
	for (i=m_iTopVisibleLine; i< m_iTopVisibleLine+m_iNumVisibleLines && i < m_iLines; i++) {
		CDDString *pDDString = m_arLines.GetAt( i );
		//CPoint ptTL( rcThis.left, rcThis.top + (i-m_iTopVisibleLine) * CDDString::m_iCharHeight );
		CPoint ptTL( m_iBorder, (i-m_iTopVisibleLine) * CDDString::m_iCharHeight + m_iBorder );
		pDDString->DrawString( m_pForeground, ptTL, rcThis );
	}

	// now send to screen 
	CRect rcWindow;
	GetWindowRect( rcWindow );
	GetClientRect( rcThis );
	LPDDSURFACEVERSION pDDPSurf;
	if (m_pTargetSurf == NULL) pDDPSurf = GetPrimaryDDSurface();
	else pDDPSurf = m_pTargetSurf;
	CRect rcDest( rcWindow.left, rcWindow.top, 
		rcWindow.left+rcThis.Width(), rcWindow.top+rcThis.Height() );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pForeground->put( pDDPSurf, ptDest, rcDest, rcThis, 0, 0 );
	if (m_iDrawWhileFlipping) 
		m_pForeground->put( GetPrimaryDDSurface(1), ptDest, rcDest,	rcThis, 0, 0 );
	else if (m_pTargetSurf != NULL)
		m_pForeground->put( GetPrimaryDDSurface(), ptDest, rcDest,	rcThis, 0, 0 );

    JustRedrew( rcDest, 1 ); // for mouse

	return 1;
}

void CDDEdit::OnPaint() 
{
	//CPaintDC dc(this); // device context for painting
	if (m_hWnd == NULL) return; // window hasn't been drawn yet
	if (m_pForeground == NULL) return;
	
	Draw();
	ValidateRect( NULL );
	
	// Do not call CWnd::OnPaint() for painting messages
}

BOOL CDDEdit::OnEraseBkgnd(CDC* pDC) 
{
	if (m_pForeground == NULL) return 0;
	if(m_bWindowCreated == TRUE) {
		Draw();
	}
	
	return 0; 
	//return CWnd::OnEraseBkgnd(pDC);
}

int CDDEdit::OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message) 
{
	SetFocus();
	
	return CWnd::OnMouseActivate(pDesktopWnd, nHitTest, message);
}

void CDDEdit::OnSetFocus(CWnd* pOldWnd) 
{
	CWnd::OnSetFocus(pOldWnd);
	
	Draw();
	
}

void CDDEdit::OnKillFocus(CWnd* pNewWnd) 
{
	CWnd::OnKillFocus(pNewWnd);
	
	Draw();
}

int CDDEdit::SetTopIndex( int iTop ) { 
	int iOldTop = m_iTopVisibleLine;
	if (iTop + m_iNumVisibleLines > m_iLines) iTop = m_iLines - m_iNumVisibleLines;
	if (iTop < 0) iTop = 0;
	m_iTopVisibleLine = iTop;  

	if (m_pScrollBar != NULL) { // adjust scroll bar
		m_pScrollBar->SetHiddenPresent( m_iLines - ( m_iTopVisibleLine + m_iNumVisibleLines) );
		m_pScrollBar->SetBarPos();
	}

	return iOldTop; 
}

void CDDEdit::SetText( const CString &szText ) {
	if (m_szWholeString != szText) {
		ClearAll();
		m_szWholeString = szText;
		AddLines( szText, CCREAM, CBLACK );
		Draw();
	}
}

void CDDEdit::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (!m_bWritable && GetParent() != NULL) {
		// pass an lb-click up
		CRect rcWindow;
		GetWindowRect( rcWindow );
		point += rcWindow.TopLeft();
		WPARAM wParam;
		LPARAM lParam;
		wParam = nFlags;
		lParam = ( ((LPARAM) point.y) << 16) + point.x;
		GetParent()->PostMessage( WM_LBUTTONDOWN, wParam, lParam );
	}

	
	CWnd::OnLButtonDown(nFlags, point);
}

