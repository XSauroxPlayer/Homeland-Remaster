// CGroupFormation.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "GroupOrdering.h"
#include "GroupFormation.h"
#include "Group.h"
#include "Player.h"
#include "Globals.h"
#include "MainFrm.h"
#include "DMouse.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGroupOrdering dialog


CGroupFormation::CGroupFormation(Group *pGroup, CWnd* pParent /*=NULL*/)
	: m_pBackgroundImage( NULL ), m_iLBClicked( 0 )
{
	m_pWnd = pParent;
	//{{AFX_DATA_INIT(CGroupFormation)
	//}}AFX_DATA_INIT
	m_pGroup = pGroup;
	for (int i=0; i<6; i++) m_pPlayer[i] = NULL;
	m_iCount = 0;

	// create window
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_POPUP | WS_VISIBLE,
		10 + OverlayDX(),
		10 + OverlayDY(),
		520, 
		346,
		AfxGetMainWnd()->GetSafeHwnd(),0)) return;

	m_ptCenter = CPoint( 10 + OverlayDX() + 510/2, 10 + OverlayDY() + 336/2 + 60  );
	m_ptTopLeft = CPoint( 10 + OverlayDX(), 10 + OverlayDY() );

	// OK button
	CPoint ptOK( 467, 293 );
	m_OK.UseSystemMemory();
	m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptOK.x, ptOK.y, ptOK.x+41, ptOK.y+40), this, IDC_OK ) ;
	m_OK.LoadBitmaps( IDB_NEWGAME_OK, IDB_NEWGAME_OKDOWN, 0, IDB_NEWGAME_OKINACTIVE );

	// Cancel button
	CPoint ptCancel( 12 , 294 );
	m_Cancel.UseSystemMemory();
	m_Cancel.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptCancel.x, ptCancel.y, ptCancel.x+40, ptCancel.y+39), this, IDC_CANCEL ) ;
	m_Cancel.LoadBitmaps( IDB_NEWGAME_CANCEL, IDB_NEWGAME_CANCEL_DOWN );
	m_Cancel.m_pTargetSurf = Image::m_pCommonSurf;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = this;
	hwnd_prev = pMainFrame->m_hWnd;
	pMainFrame->m_bDialog = TRUE;
}


CGroupFormation::~CGroupFormation()
{
	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage;
	m_pBackgroundImage = NULL;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = NULL;
	if (pMainFrame->m_pDialogWnd == NULL) pMainFrame->m_bDialog = FALSE;
	pMainFrame->m_iBackgroundRedrawn = 1;  // for flipping
}


BEGIN_MESSAGE_MAP(CGroupFormation, CDDialog)
	//{{AFX_MSG_MAP(CGroupFormation)
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_BN_CLICKED(IDC_CANCEL, OnCancel)
	ON_WM_MOUSEMOVE()
	ON_WM_KEYDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// GroupOrdering message handlers

int CGroupFormation::DoModal() {

	CDDialog::DoModal();

	// create background image
	m_pBackgroundImage = new Image();
	m_pBackgroundImage->UseSystemMemory();
	//m_pBackgroundImage->m_iNoColorKey = 1; 
	//m_pBackgroundImage->SetColorKey( 0 );
	m_pBackgroundImage->Set( 520, 346, 0, 0, IDB_OPTIONS, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	m_iCount = 0, m_iWhich = -1;
	POSITION POS = m_pGroup->GetHeadPosition();
	while (POS != NULL) {
		m_pPlayer[ m_iCount ] = (Player *) m_pGroup->GetNext( POS );
		int iWhich, iDir;
		CPoint ptOffset( 0, 0);
		if (pMainFrame->IsOffset( m_pPlayer[ m_iCount ], iWhich, iDir)) {
			iDir = 0; // resetting this for fixed direction to right
			ptOffset = pMainFrame->GetOffsetVector( iWhich, iDir );
		}
		m_OrigOffset[ m_iCount ] = m_Offset[ m_iCount ] = -ptOffset;
		m_iOrigDir[ m_iCount ] = m_pPlayer[ m_iCount ]->direction;
		m_pPlayer[ m_iCount ]->direction = 4;
		m_iCount++;
	}

	GetWindowRect( m_rcWindow );

	return RunModalLoop( MLF_SHOWONIDLE );

}

void ClipRoutine( CPoint &ptMouse ) {
	CPoint ptCenter( 10 + 510/2, 10 + 336/2 + 60 );
	CPoint ptRel = ptMouse - ptCenter; // point relative to center
	if (ptRel.y < -70) ptRel.y = -70;
	if (ptRel.y > 70) ptRel.y = 70;
	if (ptRel.x + ptRel.y < -70) ptRel.x = -ptRel.y - 70;
	if (ptRel.x + ptRel.y > 70) ptRel.x = -ptRel.y + 70;

	ptMouse = ptRel + ptCenter;
}

Image CGroupFormation::m_ColorImage;
void CGroupFormation::OnLButtonDown(UINT nFlags, CPoint point)
{
	point += m_ptTopLeft; // screen pos
	CPoint ptRel = point - m_ptCenter; // point relative to center
	if (!m_iLBClicked && m_iWhich == -1) return; // not over anything
	if (!m_iLBClicked) {
		m_iLBClicked = 1;
		SetCapture();
		//Image *pImage = m_pPlayer[ m_iWhich ]->m_pThisImage;
		//if (pImage == NULL) pImage = m_pPlayer[ m_iWhich ]->image;
		CPoint ptDraw = m_ptCenter + m_Offset[ m_iWhich ];
		ptDraw.x -= m_Offset[ m_iWhich ].y;

		CPoint3D pos3D( ptDraw.x, ptDraw.y, 0 );
		int iOpaque = DRAWOPAQUE;
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		int iOldOverload = pMainFrame->m_iOverloadLights;
		pMainFrame->m_iOverloadLights = 1;
		m_pPlayer[ m_iWhich ]->m_iLightLevel = 127;
		m_pPlayer[ m_iWhich ]->DrawObject( GetPrimaryDDSurface(), pos3D, m_rcWindow, 
			CPoint3D( 0, 0, 0 ), iOpaque );
		pMainFrame->m_iOverloadLights = iOldOverload;
		Image *pImage = m_pPlayer[ m_iWhich ]->m_pThisImage;
		if (pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->IsLost() == DDERR_SURFACELOST) {
			pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->Restore();
			pImage->DirectDrawInit();
		} 

		CRect rcSrc(0, 0, pImage->width, pImage->height );
		int iWidth = rcSrc.Width();
		int iHeight = rcSrc.Height();
		app_assert( iWidth <= 320 );
		app_assert( iHeight <= 300 );
		//TRACE3("SystemMem %d %d %d\n", m_ColorImage.m_iSysMem, m_iSysMem, iSysMem );

		DDSURFACEDESC ddsdDesc;
		ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
		ddsdDesc.dwFlags = DDSD_PIXELFORMAT;
		if (m_ColorImage.m_pSurf[ 0 ].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
			m_ColorImage.m_pSurf[ 0 ].m_pDDSurface->Restore();
			if (m_ColorImage.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
				app_assert( FALSE );
				return;
			}
		}

		DWORD dwBackground = m_ColorImage.m_dwBackgroundColor;
		HRESULT hResult;
		if (pImage != &m_ColorImage) {
			DDCOLORKEY ddck;
			int &iDIB = pImage->m_pSurf[ pImage->m_iWhichSurf ].m_iWhichDIB;
			if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
				if (pImage->m_pDIB.GetSize() > 0)	{
					dwBackground = ddck.dwColorSpaceHighValue = 
						ddck.dwColorSpaceLowValue = m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex();
				} else {
					ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
				}
			} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
				if (pImage->m_pDIB.GetSize() > 0)	{
					if (pImage->m_pDIB[iDIB]->GetBitCount() == 24) {
						int i = 0;
					}
					DWORD dwColor = GetColor( m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex(), 
						pImage->m_pDIB[iDIB] );
					m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = dwColor;
				} else {
					m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = pImage->m_dwBackgroundColor;
				}
			}

			if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
				if (hResult != DD_OK) {
					m_ColorImage.m_pSurf[0].m_pDDSurface->Restore();
					hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck);
				}
				if (hResult != DD_OK) {
					app_assert( FALSE );
					return;
				}
			}

			// blit image onto new memory
			CRect rcDest( 0, 0, iWidth, iHeight );

			int iSaveNoColorKey = pImage->m_iNoColorKey;
			pImage->m_iNoColorKey = 1; // for blit to new surface
			HRESULT hrOutline = pImage->put( m_ColorImage.m_pSurf[0].m_pDDSurface,
				CPoint3D(pImage->hotx,pImage->hoty,-pImage->hotz), rcDest, rcSrc, 
				0, m_ColorImage.m_iSysMem );
			//TRACE1("putting orig surface on outline surface %d\n", hrOutline );
			pImage->m_iNoColorKey = iSaveNoColorKey;
			m_ColorImage.width = pImage->width;
			m_ColorImage.height = pImage->height;
			m_ColorImage.hotx = pImage->hotx; // - pos3D.x + point.x;
			m_ColorImage.hoty = pImage->hoty; // - pos3D.y + point.y;
			m_ColorImage.hotz = 0;
		}

		GetMouse()->SetTempCursor( &m_ColorImage );
		GetMouse()->SetClipRoutine( *ClipRoutine );
	} else {
		m_iLBClicked = 0;
		ReleaseCapture();
		GetMouse()->UnsetTempCursor();
		GetMouse()->UnsetClipRoutine();
		ClipRoutine( point ); // readjust to the clipping bounds
		ptRel = point - m_ptCenter; // point relative to center		
		ptRel.x += ptRel.y;
		m_Offset[ m_iWhich ] = ptRel;
		RedrawWindow();
	}

}
void CGroupFormation::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!DMouseMove( nFlags )) return;

	int iWhich = -1; // reset so that nothing is selected
	point += m_ptTopLeft;  // screen position
	CPoint ptRel = point - m_ptCenter; // point relative to center

	if (m_iLBClicked) { // should probably limit the mouse movement
		return; // so m_iWhich doesn't get changed
	}

	for (int i=0; i<m_iCount; i++) {
		CPoint ptDraw = m_ptCenter + m_Offset[ i ];
		ptDraw.x -= m_Offset[ i ].y;
		CPoint ptOffset = point - ptDraw;
		ptOffset.x += ptOffset.y;
		CPoint3D p3D( ptOffset.x, ptOffset.y, 0);
		Object *pObj = m_pPlayer[ i ];
		if (pObj->image->IsInSquare( p3D ) && m_pPlayer[ i ]->control_player > 0)
			iWhich = i;
		/*
		if (pObj->image->in( p3D, pObj->m_iWhichImageX, pObj->m_iWhichImageY)
			&& m_pPlayer[ i ]->control_player > 0 ) { 
			// if point is on player and player is not control player
			iWhich = i;
		}*/
	}
	if (m_iWhich != iWhich) {
		m_iWhich = iWhich;
		RedrawWindow();
	}
}

void CGroupFormation::OnCancel() 
{
	for (int i=0; i<m_iCount; i++) {
		// restore direction
		m_pPlayer[ i ]->direction = m_iOrigDir[ i ]; 
	}

	EndModalLoop( IDCANCEL );
}

void CGroupFormation::OnOK() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	for (int i=0; i<m_iCount; i++) {
		pMainFrame->m_BaseVectors[ i ] = -m_Offset[ i ];
		// restore direction
		m_pPlayer[ i ]->direction = m_iOrigDir[ i ];
	}
	pMainFrame->SetOffsetVectors();
	
	EndModalLoop( IDOK );
}

void CGroupFormation::OnPaint() 
{
	if (m_pBackgroundImage == NULL) return;

	CRect rcThis, rcDest;
	GetWindowRect( rcDest );
	GetClientRect( rcThis );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );

	// draw the players... before JustRedrew... must keep them out from under buttons
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	int iOldOverload = pMainFrame->m_iOverloadLights;
	pMainFrame->m_iOverloadLights = 1;
	for (int i=0; i<m_iCount; i++) {
		if (m_iLBClicked) {
			if (i != m_iWhich) DrawPlayer( i );
		} else DrawPlayer( i );
	}
	pMainFrame->m_iOverloadLights = iOldOverload;

	JustRedrew( rcDest );

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	ValidateRect( NULL );
	// Do not call CWnd::OnPaint() for painting messages
}

void CGroupFormation::DrawPlayer( int iWhich ) {
	if (iWhich == -1) return;

	int iOutline = (iWhich == m_iWhich);

	CPoint ptDraw = m_ptCenter + m_Offset[ iWhich ];
	ptDraw.x -= m_Offset[ iWhich ].y;

	CPoint3D pos3D( ptDraw.x, ptDraw.y, 0 );
	int iOpaque = DRAWOPAQUE;
	if (iOutline) {
		iOpaque |= DRAWHIGHLIGHTED;
	}
	m_pPlayer[ iWhich ]->m_iLightLevel = 127;
	m_pPlayer[ iWhich ]->DrawObject( GetPrimaryDDSurface(), pos3D, m_rcWindow, 
		CPoint3D( 0, 0, 0 ), iOpaque );

}

void CGroupFormation::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar == VK_ESCAPE) {
		if (m_iLBClicked) {
			m_iLBClicked = 0;
			ReleaseCapture();
			GetMouse()->UnsetTempCursor();
			GetMouse()->UnsetClipRoutine();
		}
		OnOK();
		return;
	}
	
	CDDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}
