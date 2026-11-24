// CDDRectTracker.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "DDRectTracker.h"
#include "Bitmap.h"
#include "Globals.h"
#include "MainFrm.h"
#include "DMouse.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


CDDRectTracker::CDDRectTracker(LPCRECT lpSrcRect, UINT nStyle, Image *pImage) : 
	CRectTracker( lpSrcRect, nStyle ), m_pOldImage( NULL )
{
	m_pImage = pImage;
	m_rcCurrent = CRect( lpSrcRect );
	m_rcSrc = CRect( 0, 0, m_rcCurrent.Width(), m_rcCurrent.Height() );

	// create storage for old
	m_pOldImage = new Image(); // could just make the default a button for now
	m_pOldImage->Set( m_rcCurrent.Width(), m_rcCurrent.Height(), 0, 0, 0, 1, 1 );

	m_pTmpImage = new Image();
	m_pTmpImage->SetSurfaceCnt( 1 );
	m_pTmpImage->m_pSurf[0].m_pDDSurface = GetPrimaryDDSurface();
	m_pTmpImage->m_iNoColorKey = 1;

	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL) {
		pMouse->DrawOld();
		pMouse->CopyScreen( pMouse->m_rcOld );
		//pMouse->m_pRectTracker = this;
		//pMouse->DrawToScreen();
	}
	//CRect rcIntersect, rcScreen( 0, 0, g_iScreenW, g_iScreenH );
	//rcIntersect.IntersectRect( rcScreen, m_rcCurrent );
	//CopyScreen( rcIntersect );
	
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pRectTracker = this;
}

CDDRectTracker::~CDDRectTracker() {
	delete m_pOldImage;
	m_pOldImage = NULL;
	m_pTmpImage->m_pSurf[0].m_pDDSurface = NULL;  // so it won't get deleted
	delete m_pTmpImage;
	m_pTmpImage = NULL;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pRectTracker = NULL;
}

void CDDRectTracker::DrawTrackerRect( LPCRECT lpRect, 
	CWnd* pWndClipTo, CDC* pDC, CWnd* pWnd ) {
	app_assert( m_pImage != NULL );

	m_rcCurrent = CRect( lpRect );

	DrawOld();
	m_rcOld = m_rcCurrent;
	CRect rcIntersect, rcScreen( 0, 0, g_iScreenW, g_iScreenH );
	rcIntersect.IntersectRect( rcScreen, m_rcCurrent );
	CopyScreen( rcIntersect );
	DrawToScreen();
}

void CDDRectTracker::DrawOld() {
	// put the old image back
	CRect rcIntersect, rcScreen( 0, 0, g_iScreenW, g_iScreenH );
	rcIntersect.IntersectRect( rcScreen, m_rcOld );
	CRect rcSrc( m_rcSrc );
	rcSrc.left += ( rcIntersect.left - m_rcOld.left );
	rcSrc.right -= ( m_rcOld.right - rcIntersect.right );
	rcSrc.top += ( rcIntersect.top - m_rcOld.top );
	rcSrc.bottom -= ( m_rcOld.bottom - rcIntersect.bottom );

	if (m_rcOld.left != -1) {
		CPoint3D ptOld( rcIntersect.left, rcIntersect.top, 0 );
		m_pOldImage->m_iNoColorKey = 1;
		m_pOldImage->put(
			GetPrimaryDDSurface(), ptOld, rcIntersect, rcSrc, 0, 0 );
	}
}

void CDDRectTracker::CopyScreen( const CRect &rcIntersect ) {
	CRect rcSrc( m_rcSrc );
	rcSrc.left += ( rcIntersect.left - m_rcCurrent.left );
	rcSrc.right -= ( m_rcCurrent.right - rcIntersect.right );
	rcSrc.top += ( rcIntersect.top - m_rcCurrent.top );
	rcSrc.bottom -= ( m_rcCurrent.bottom - rcIntersect.bottom );
	// copy the present background over to old
	m_pTmpImage->put( m_pOldImage->m_pSurf[0].m_pDDSurface, CPoint3D(rcSrc.left,rcSrc.top,0),
		rcSrc, rcIntersect, 0, m_pOldImage->m_iSysMem );

}

void CDDRectTracker::DrawToScreen() {
	// draw the bitmap to the screen 
	// clip to screen
	CRect rcIntersect, rcScreen( 0, 0, g_iScreenW, g_iScreenH ), rcSrc( m_rcSrc );
	rcIntersect.IntersectRect( rcScreen, m_rcCurrent );
	rcSrc.left += ( rcIntersect.left - m_rcCurrent.left );
	rcSrc.right -= ( m_rcCurrent.right - rcIntersect.right );
	rcSrc.top += ( rcIntersect.top - m_rcCurrent.top );
	rcSrc.bottom -= ( m_rcCurrent.bottom - rcIntersect.bottom );
	CPoint3D ptNew( rcIntersect.left+m_pImage->hotx, rcIntersect.top+m_pImage->hoty, 0);
	m_pImage->put( GetPrimaryDDSurface(), ptNew, rcIntersect, rcSrc, 0, 0 );
}

void CDDRectTracker::EndTrack() {
	app_assert( m_pOldImage != NULL );

	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL) {
		pMouse->DrawOld();
		//pMouse->m_pRectTracker = NULL;
		pMouse->CopyScreen( pMouse->m_rcOld );
		pMouse->DrawToScreen();
	}

	/*
	// copy the old background back before leaving
	CRect rcFrom( 0, 0, m_rcOld.Width(), m_rcOld.Height() );
	CPoint3D ptOld( m_rcOld.left, m_rcOld.top, 0 );
	m_pOldImage->m_iNoColorKey = 1;
	m_pOldImage->put(
		GetPrimaryDDSurface(), ptOld, m_rcOld, rcFrom, 0, 0, 0 );
		*/

}

