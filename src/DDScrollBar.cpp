// DDScrollBar.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "DDString.h"
#include "DDEdit.h"
#include "DDListBox.h"
#include "DDScrollBar.h"
#include "Bitmap.h"
#include "Globals.h"
#include "SetupWnd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDDScrollBar

// every scroll bar alive, for the mouse wheel
static CList<CDDScrollBar *, CDDScrollBar *> s_Bars;

CDDScrollBar::CDDScrollBar() : m_pBackgroundImage( NULL ), m_pEdit( NULL ), m_pListBox( NULL ),
	m_pBarImage( NULL ), m_iVertical( 1 ), iExternalBar( 0 ), m_pSetupWnd( NULL )
{
	s_Bars.AddTail( this );
}

BOOL CDDScrollBar::Wheel( const CPoint &ptScreen, int iNotches ) {
	CDDScrollBar *pUnder = NULL, *pAround = NULL;
	int iAround = 0;
	for (POSITION pos = s_Bars.GetHeadPosition(); pos != NULL; ) {
		CDDScrollBar *pBar = s_Bars.GetNext( pos );
		CWnd *pText = pBar->m_pEdit != NULL ? (CWnd *) pBar->m_pEdit : (CWnd *) pBar->m_pListBox;
		if (!pBar->m_iVertical || pText == NULL || pBar->m_iHiddenMax <= 0
			|| !::IsWindow( pBar->m_hWnd ) || !pBar->IsWindowVisible()
			|| !::IsWindow( pText->m_hWnd ) || !pText->IsWindowVisible()) continue;
		CRect rcText, rcBar, rcParent;
		pText->GetWindowRect( rcText );
		pBar->GetWindowRect( rcBar );
		if (rcText.PtInRect( ptScreen ) || rcBar.PtInRect( ptScreen )) pUnder = pBar;
		CWnd *pParent = pText->GetParent();
		if (pParent != NULL) {
			pParent->GetWindowRect( rcParent );
			if (rcParent.PtInRect( ptScreen )) pAround = pBar, iAround++;
		}
	}
	CDDScrollBar *pBar = pUnder != NULL ? pUnder : (iAround == 1 ? pAround : NULL);
	if (pBar == NULL) return FALSE;
	pBar->SetHiddenPresent( pBar->m_iHiddenPresent + 3 * iNotches );  // 3 lines a notch
	pBar->UpdatePos();
	pBar->SetBarPos();
	pBar->RedrawWindow();
	return TRUE;
}

int CDDScrollBar::Create( CWnd *pParent, const CRect &rcWindow, Image *pBackground, int iVertical, Image *pBar ) {

	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_CHILD | WS_VISIBLE,
		rcWindow.left,
		rcWindow.top, //16
		rcWindow.Width(),
		rcWindow.Height(),
		pParent->m_hWnd,0)) return 0;

	m_pBackgroundImage = pBackground;
	m_iVertical = iVertical;

	// create slider image
	CRect rcWind;
	GetWindowRect( rcWind );
	if (pBar != NULL) {
		iExternalBar = 1;
		m_pBarImage = pBar;
		if (m_iVertical) m_iBarHeight = pBar->height;
		else m_iBarHeight = pBar->width;
		m_rcBar = CRect( rcWind.left, rcWind.top, rcWind.left+pBar->width, rcWind.top+pBar->height );
		if (m_iVertical)
			m_iBarMax = rcWind.Height() - m_iBarHeight;
		else 
			m_iBarMax = rcWind.Width() - m_iBarHeight;
	} else {
		m_pBarImage = new Image();
		m_pBarImage->SetColorKey( 9 );
		m_pBarImage->UseSystemMemory();
		m_pBarImage->m_iNoColorKey = 1; 
		m_pBarImage->Set( 8, 9, 0, 0, IDB_SLIDER, 8, 1 );
		m_pBarImage->DirectDrawInit();
		m_iBarHeight = 9;
		m_rcBar = CRect( rcWind.left, rcWind.top, rcWind.left+8, rcWind.top+8 );
		if (m_iVertical)
			m_iBarMax = rcWind.Height() - m_iBarHeight;
		else 
			m_iBarMax = rcWind.Width() - m_iBarHeight;
	}

	// start bar at top	
	m_iBarPresent = 0; 
	m_iHiddenMax = m_iHiddenPresent = 0;
	m_uiTimerID = SetTimer(IDT_BUTTON, 200, NULL);

	return 1;
}

void CDDScrollBar::SetLevels( const int &iMax ) {
	m_iHiddenMax = iMax;
}

void CDDScrollBar::Link( CDDEdit *pEdit ) {
	m_pEdit = pEdit;
	m_pEdit->m_pScrollBar = this;
}

void CDDScrollBar::Link( CDDListBox *pListBox ) {
	m_pListBox = pListBox;
	m_pListBox->m_pScrollBar = this;
}

void CDDScrollBar::Link( CSetupWnd *pSetupWnd, int iWhich ) {
	m_pSetupWnd = pSetupWnd;
	m_iWhichSetup = iWhich;
}

CDDScrollBar::~CDDScrollBar()
{
	POSITION pos = s_Bars.Find( this );
	if (pos != NULL) s_Bars.RemoveAt( pos );
	if (::IsWindow(m_hWnd)) KillTimer(m_uiTimerID);
	if (m_pBarImage != NULL && !iExternalBar) delete m_pBarImage, m_pBarImage = NULL;
}


BEGIN_MESSAGE_MAP(CDDScrollBar, CWnd)
	//{{AFX_MSG_MAP(CDDScrollBar)
	ON_WM_PAINT()
	ON_WM_ENABLE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_TIMER()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CDDScrollBar message handlers

void CDDScrollBar::OnPaint() 
{
	if (m_pBackgroundImage == NULL) return;

	CRect rcWindow, rcClient;
	GetWindowRect( rcWindow );
	GetClientRect( rcClient );

	CPoint3D ptDest( rcWindow.left, rcWindow.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcWindow,
		rcClient, 0, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(1), ptDest, rcWindow,
		rcClient, 0, 0 );

	if (m_iHiddenMax > 0) {
		// the knob is on the screen: it follows the window, which moves with its parent
		const CSize szBar = m_rcBar.Size();
		m_rcBar = CRect( rcWindow.TopLeft(), szBar );
		if (m_iVertical) m_rcBar.OffsetRect( 0, m_iBarPresent );
		else m_rcBar.OffsetRect( m_iBarPresent, 0 );
		ptDest = CPoint3D( m_rcBar.left, m_rcBar.top, 0 );
		m_pBarImage->put( GetPrimaryDDSurface(), ptDest, m_rcBar,
			m_pBarImage->whichx, 0 );
		m_pBarImage->put( GetPrimaryDDSurface(1), ptDest, m_rcBar,
			m_pBarImage->whichx, 0 );
	}

	JustRedrew( rcWindow, 1 );

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	ValidateRect( NULL );
}

void CDDScrollBar::OnEnable(BOOL bEnable) 
{
	CWnd::OnEnable(bEnable);
	
	// TODO: Add your message handler code here
	
}

void CDDScrollBar::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_iHiddenMax <= 0) return;

	CRect rcWindow;
	GetWindowRect( rcWindow );
	point += rcWindow.TopLeft();
	if (m_rcBar.PtInRect( point )) {
		SetCapture();
		if (m_iVertical)
			m_iDownPress = point.y - m_rcBar.top;
		else 
			m_iDownPress = point.x - m_rcBar.left;
	} else if (point.y < m_rcBar.top) {
		SetHiddenPresent( m_iHiddenPresent + 1 );
		UpdatePos();
	} else if (point.y > m_rcBar.bottom) {
		SetHiddenPresent( m_iHiddenPresent - 1 );
		UpdatePos();
	}
	
	CWnd::OnLButtonDown(nFlags, point);
}

void CDDScrollBar::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (GetCapture() == this) {
		ReleaseCapture();
		SetBarPos();
	}
	
	CWnd::OnLButtonUp(nFlags, point);
}

void CDDScrollBar::Reset() {
	m_iHiddenPresent = m_iHiddenMax;
}

void CDDScrollBar::SetBarPos() {
	if (m_iHiddenMax <= 0) {
		RedrawWindow();
		return;
	}

	if (m_iHiddenPresent < 0) m_iHiddenPresent = 0; // I *think* this is ok
	if (m_iVertical) 
		m_iBarPresent = m_iBarMax - ( m_iHiddenPresent * m_iBarMax ) / m_iHiddenMax;
	else 
		m_iBarPresent = ( m_iHiddenPresent * m_iBarMax ) / m_iHiddenMax;

	CRect rcWindow;
	GetWindowRect( rcWindow );
	if (m_iVertical) {
		m_rcBar.top = rcWindow.top + m_iBarPresent;
		m_rcBar.bottom = m_rcBar.top + m_iBarHeight;
	} else {
		m_rcBar.left = rcWindow.left + m_iBarPresent;
		m_rcBar.right = m_rcBar.left + m_iBarHeight;
	}
	RedrawWindow();
}

void CDDScrollBar::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (GetCapture() != this) return;

	if (m_iVertical) 
		m_iBarPresent = point.y - m_iDownPress;
	else 
		m_iBarPresent = point.x - m_iDownPress;
	if (m_iBarPresent < 0) m_iBarPresent = 0;
	if (m_iBarPresent >= m_iBarMax) m_iBarPresent = m_iBarMax-1;

	if (m_iVertical)
		SetHiddenPresent( ( m_iHiddenMax * m_iBarMax - m_iHiddenMax * m_iBarPresent) / m_iBarMax );
	else
		SetHiddenPresent( ( m_iHiddenMax * (m_iBarPresent +1)) / m_iBarMax );
	UpdatePos();

	CWnd::OnMouseMove(nFlags, point);
}

void CDDScrollBar::UpdatePos() {
	if (m_pEdit != NULL) {
		int iTopIndex = m_pEdit->m_iLines - 
			( m_iHiddenPresent + m_pEdit->m_iNumVisibleLines );
		m_pEdit->SetTopIndex( iTopIndex );
		m_pEdit->RedrawWindow();
	} else if (m_pListBox != NULL) {
		int iTopIndex = m_pListBox->GetRows() - 
			( m_iHiddenPresent + m_pListBox->m_iNumRows );
		m_pListBox->SetTopIndex( iTopIndex );
		m_pListBox->RedrawWindow();
		SetBarPos();
	} else {
		if (m_pSetupWnd != NULL) {
			if (m_iWhichSetup == MUSIC) {
				m_iHiddenPresent = m_pSetupWnd->SetMusicLevel( m_iHiddenPresent );
			}
			else {
				m_iHiddenPresent = m_pSetupWnd->SetSoundLevel( m_iHiddenPresent );
			}
		}

		CRect rcWindow;
		GetWindowRect( rcWindow );
		if (m_iVertical) {
			m_rcBar.top = rcWindow.top + m_iBarPresent;
			m_rcBar.bottom = m_rcBar.top + m_iBarHeight;
		} else {
			m_rcBar.left = rcWindow.left + m_iBarPresent;
			m_rcBar.right = m_rcBar.left + m_iBarHeight;
		}

		RedrawWindow();
	}
}

void CDDScrollBar::OnTimer(UINT_PTR nIDEvent) 
{
	if (m_pBarImage == NULL) return;
	if (nIDEvent != m_uiTimerID) return;

	m_pBarImage->whichx++;
	if (m_pBarImage->whichx >= m_pBarImage->image_numx) m_pBarImage->whichx = 0;

	if (m_iHiddenMax > 0) {
		CPoint3D ptDest = CPoint3D( m_rcBar.left, m_rcBar.top, 0 );
		m_pBarImage->put( GetPrimaryDDSurface(), ptDest, m_rcBar,
			m_pBarImage->whichx, 0 );
		m_pBarImage->put( GetPrimaryDDSurface(1), ptDest, m_rcBar,
			m_pBarImage->whichx, 0 );
		
		CRect rcBlock = CRect( 0, 0, 8, 9 );
		rcBlock.OffsetRect( ptDest );
		JustRedrew( rcBlock, 1 );
	}

}

