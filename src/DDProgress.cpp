// DDProgress.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "DDProgress.h"
#include "stdafx.h"
#include "Globals.h"
#include "Colors.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDDProgress

CDDProgress::CDDProgress() : m_pDDBackSurf ( NULL), m_pDDSurf ( NULL )
{
	csClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	
	Meterrectangle.SetRectEmpty(); 
	point.x = 0; // default point is upper left of client area
	point.y = 0; // default point is upper left of client area
	m_bWindowCreated = FALSE; // window not yet created - used to prevent more than one creation
	m_dwLeftColor = GetColor( 1 );
	m_dwRightColor = GetColor( 17 );
	m_iVarnum = m_iVarnumMax = -1;
}

CDDProgress::~CDDProgress()
{
}

BEGIN_MESSAGE_MAP(CDDProgress, CWnd)
	//{{AFX_MSG_MAP(CDDProgress)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CDDProgress message handlers


void CDDProgress::SetBackground( LPDDSURFACEVERSION pDDBackSurf, CRect rcBack ) {
	m_pDDBackSurf = pDDBackSurf;
	m_rcBack = rcBack;
}

int CDDProgress::DrawBar() {
	//if (m_pDDSurf == NULL) {
		m_pDDSurf = GetPrimaryDDSurface();
	//}
	
	if (m_pDDSurf == NULL) return 0;

	// the rectangles are on the screen: they follow the window when it moves
	CRect rcWindow;
	GetWindowRect( rcWindow );
	const CSize szMoved = rcWindow.TopLeft() - Meterrectangle.TopLeft();
	if (szMoved != CSize( 0, 0 )) {
		Meterrectangle.OffsetRect( szMoved );
		rightrectangle.OffsetRect( szMoved );
		if (!leftrectangle.IsRectNull()) leftrectangle.OffsetRect( szMoved );
	}

	// blit this rectangle to the screen
	DDBLTFX ddbltfx;
	ddbltfx.dwSize = sizeof(DDBLTFX);
	HRESULT hresult;

	if (m_pDDBackSurf != NULL) {
		CRect &rr = rightrectangle;
		CRect rcSrc = m_rcBack;
		rcSrc.bottom = rcSrc.top + rightrectangle.Height();
		rcSrc.left = rcSrc.right - rightrectangle.Width();
		CRect rcDest = CRect( rr.left, rr.top, 
			rr.left+rcSrc.Width(), rr.top+rcSrc.Height() );
		if ((hresult = m_pDDSurf->Blt( rcDest, m_pDDBackSurf, rcSrc, 
			DDBLT_WAIT | DDBLTFAST_NOCOLORKEY, NULL)) != DD_OK) {
			if (hresult == DDERR_SURFACELOST) {
				m_pDDSurf->Restore();
				m_pDDBackSurf->Restore();
				if ((hresult = m_pDDSurf->Blt( rcDest, m_pDDBackSurf, rcSrc, 
					DDBLT_WAIT | DDBLTFAST_NOCOLORKEY, NULL)) != DD_OK) return 0;
			}
		}
		/*
		if ((hresult = m_pDDSurf->BltFast(rr.left, rr.top,
			m_pDDBackSurf, rcSrc, DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY)) != DD_OK) {
			if (hresult == DDERR_SURFACELOST) {
				m_pDDSurf->Restore();
				m_pDDBackSurf->Restore();
				if ((hresult = m_pDDSurf->BltFast(rr.left, rr.top,	m_pDDBackSurf, 
					rcSrc, DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY)) != DD_OK) return 0;
			}
		}
		*/
	} else {
		ddbltfx.dwFillColor = m_dwRightColor;
		if ((hresult=m_pDDSurf->Blt( rightrectangle, NULL, NULL, DDBLT_WAIT |
			DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
			if (hresult == DDERR_SURFACELOST) {
				m_pDDSurf->Restore();
				if ((hresult=m_pDDSurf->Blt( rightrectangle, NULL, NULL, DDBLT_WAIT |
					DDBLT_COLORFILL, &ddbltfx)) != DD_OK) return 0;
			}
		}
	}
	ddbltfx.dwFillColor = m_dwLeftColor;
	if ((hresult=m_pDDSurf->Blt( leftrectangle, NULL, NULL, DDBLT_WAIT |
		DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			m_pDDSurf->Restore();
			if ((hresult=m_pDDSurf->Blt( leftrectangle, NULL, NULL, DDBLT_WAIT |
				DDBLT_COLORFILL, &ddbltfx)) != DD_OK) return 0;
		}
	}
	return 1;
}

int CDDProgress::SetForeColor(DWORD lcolor)
{
	m_dwLeftColor = lcolor;
	return 1;
}

int CDDProgress::SetBackColor(DWORD rcolor)
{
	m_dwRightColor = rcolor; 
	return 1;
}

void CDDProgress::SetMeterSize(int width,int height)
{
	
	// sets size of progress meter including border if any
	Meterrectangle.SetRect(0,0,width,height);
	rightrectangle = Meterrectangle;
	leftrectangle.SetRect(0,0,0,0);
}

void CDDProgress::SetMeterLocation(int x,int y)
{
	// sets upper left corner of progress meter
	point.x = x;
	point.y = y; 
}

void CDDProgress::Meter(long varnum,long maxnum, int redraw)
{
	// this member shows the meter progress and text. The meter consists of a rectangle
	// composed of a left rectangle of one color and a right rectangle of another color.
	// The left rectangle gradually increases in width, while the right rectangle 
	// gradually decreases until it's width is zero. 
		
	// if either brush failed to create or the window for the meter was not created or
	// the counter varnum is greater than the maximum rectangle width, maxnum,
	// bail out and return, having done nothing.
	
	if(m_bWindowCreated == FALSE
		|| varnum > maxnum) {
		
		return;
	}
	
	if (varnum == m_iVarnum && maxnum == m_iVarnumMax) {
		DrawBar();
		return;
	}

	m_iVarnum = varnum;
	m_iVarnumMax = maxnum;
	
	
	// sets the size of the sum of the left and right rectangle to the size of the 
	// window client area which may have changed due to window resizing by user...
	// This also updates private data Meterrectangle
	
	GetWindowRect(&Meterrectangle);
	
	// set the size of the increasing rectangle to Meterrectangle, but set width to zero
	leftrectangle = Meterrectangle;   
	
	// the decreasing rectangle starts where the increasing rectangle stops...
	if (!m_iVertical) {
		long left = (long) Meterrectangle.left;
		// set width of leftrectangle to some percentage of Meterrectangle
		if (maxnum > 0) left += ((long)Meterrectangle.Width() *  (long)varnum) /  (long)maxnum;
		else left += 0;

		leftrectangle.right = (int)left; 

		rightrectangle = Meterrectangle;
		rightrectangle.left = leftrectangle.right;
	} else { // vertical
		long iBottom = (long) Meterrectangle.bottom;
		if (maxnum > 0) iBottom -= ((long)Meterrectangle.Height() *  (long)varnum) /  (long)maxnum;
		else iBottom -= 0;

		leftrectangle.top = (int)iBottom; 

		rightrectangle = Meterrectangle;
		rightrectangle.bottom = leftrectangle.top;
	}

	// prepare to paint...
	
	DrawBar();
	
}

void CDDProgress::ClearMeter()
{
	if(m_bWindowCreated == FALSE) return;
	
	Meter(0, m_iVarnumMax, 1);
}


int CDDProgress::Create(CWnd * ptr, CRect rcWin, int fore, int back, int iVertical)
{ 
	
	// if window has already been created, return having done nothing
	if(m_bWindowCreated == TRUE) return 0;

	// set up meter parameters before creation
	SetMeterLocation(rcWin.left, rcWin.top); 
	SetMeterSize(rcWin.Width(), rcWin.Height());

	// if creation of brushes fails, decline to create meter window
	if(!SetForeColor(fore)) return 0;
	if(!SetBackColor(back)) return 0; 

	// vertical or horizontal
	m_iVertical = iVertical;

	// create the Windows window with no border - useful for placing progress meter
	// in a pane in the status bar...
	if(!CreateEx(NULL,
		csClassName,
		NULL,
		WS_CHILD,
		point.x,
		point.y,
		Meterrectangle.Width(),
		Meterrectangle.Height(),
		ptr->GetSafeHwnd(),0)) return 0;
	
	// the window is shown, but not activated so that the focus is not taken from the 
	// parent window
	ShowWindow(SW_SHOWNA);

	// Meterrectangle gets client rectangle - several pixels different from
	// the original Meterrectangle because of the window border, if any
	GetWindowRect(&Meterrectangle);
	rightrectangle = Meterrectangle;
	leftrectangle = CRect(0,0,0,0);

	// make sure that the window isn't created twice in the same instance
	m_bWindowCreated = TRUE;	

	// indicate creation success
	return 1;
}

BOOL CDDProgress::OnEraseBkgnd(CDC* pDC) 
{
	if(m_bWindowCreated == TRUE) {
		DrawBar();
	}
	
	return 0; 
	//return CWnd::OnEraseBkgnd(pDC);
}

BOOL CDDProgress::DestroyWindow() 
{
	m_bWindowCreated = FALSE;
	
	return CWnd::DestroyWindow();
}

void CDDProgress::OnPaint() 
{
	if(m_bWindowCreated == TRUE) {
		DrawBar();
	}
	ValidateRect( NULL );
}
