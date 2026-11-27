// DirectDrawButton.cpp : implementation file
//

#include "stdafx.h"
#include "Screen.h"
#include "Homeland.h"
#include "Globals.h"
#include "DirectDrawButton.h"
#include "Bitmap.h"
#include "DDString.h"
#include "DSound.h"
#include "DMouse.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int CDirectDrawButton::m_iCnt;
CDSound *CDirectDrawButton::m_pSound[CDirectDrawButton::st_AllSounds];


/////////////////////////////////////////////////////////////////////////////
// CDirectDrawButton

CDirectDrawButton::CDirectDrawButton() : m_bHighlightOnMouseMovement( FALSE ),
	m_bSoundOn( FALSE ), m_bDisplayTextOnMouseMovement( FALSE ), 
	m_iTransCol( -2 ), m_iSysMem( 0 ),
	m_pTargetSurf( NULL ), m_iNoColorKey( 0 )
{
	m_pImageOff = m_pImageOn = m_pImageHeld = m_pImageDisabled = NULL;
	m_pStringOff = m_pStringOn = m_pStringHeld = m_pStringDisabled = NULL;
	m_iWhich = 0;
	m_uiTimerID = 0;
	m_bTimer = FALSE;
	m_ptMouse = CPoint( -1, -1 );
	m_iCnt++;
	if (m_iCnt==1) {
		m_pSound[st_Select] = new CDSound( "ButtonSelected.wav" );
		m_pSound[st_Select2] = new CDSound( "ButtonSelected.wav" );
		m_pSound[st_Select3] = new CDSound( "ButtonSelected.wav" );
		m_pSound[st_Click] = new CDSound( "ButtonClicked.wav" );
		m_pSound[st_Click2] = new CDSound( "ButtonClicked.wav" );
	}
}

CDirectDrawButton::~CDirectDrawButton()
{
	m_iCnt--;
	if (m_iCnt==0) {
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}

	if (m_pStringOff != NULL) {
		delete m_pStringOff;
		m_pImageOff = NULL;
	}
	if (m_pImageOff != NULL) delete m_pImageOff;

	if (m_pStringOn != NULL) {
		delete m_pStringOn;
		m_pImageOn = NULL;
	}
	if (m_pImageOn != NULL) delete m_pImageOn;

	if (m_pStringHeld != NULL) {
		delete m_pStringHeld;
		m_pImageHeld = NULL;
	}
	if (m_pImageHeld != NULL) delete m_pImageHeld;

	if (m_pStringDisabled != NULL) {
		delete m_pStringDisabled;
		m_pImageDisabled = NULL;
	}
	if (m_pImageDisabled != NULL) delete m_pImageDisabled;

	if (m_uiTimerID != 0) KillTimer(m_uiTimerID);
}


BEGIN_MESSAGE_MAP(CDirectDrawButton, CButton)
	//{{AFX_MSG_MAP(CDirectDrawButton)
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_KILLFOCUS()
	ON_WM_ENABLE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDirectDrawButton message handlers

BOOL CDirectDrawButton::Create(LPCTSTR lpszCaptione, DWORD dwStyle,
							   const RECT& rect, CWnd* pParentWnd, UINT nID) 
{

	BOOL ret = CButton::Create(lpszCaptione, dwStyle, rect, pParentWnd, nID);

	return ret;
}

void CDirectDrawButton::SetTransparency( const int &iTrans ) {
	m_iTransCol = iTrans;
}

bool CDirectDrawButton::LoadBitmaps(const int & iImageOff, const int & iImageOn, int iImageHeld, int iImageDisabled)
{
	CDC dcScreen;
	dcScreen.CreateCompatibleDC(NULL);

	// create new images
	if (m_pImageOff != NULL) delete m_pImageOff;
	m_pImageOff = new Image();
	if (m_iSysMem) m_pImageOff->UseSystemMemory();
	if (m_iTransCol != -2) m_pImageOff->SetColorKey( m_iTransCol ); // tricks it into having no transparent color
	if (m_iNoColorKey) m_pImageOff->m_iNoColorKey = 1;

	if (m_pImageOn != NULL) delete m_pImageOn;
	m_pImageOn = new Image();
	if (m_iSysMem) m_pImageOn->UseSystemMemory();
	if (m_iTransCol != -2) m_pImageOn->SetColorKey( m_iTransCol ); // tricks it into having no transparent color
	if (m_iNoColorKey) m_pImageOn->m_iNoColorKey = 1;

	if (iImageHeld > 0) {
		if (m_pImageHeld != NULL) delete m_pImageHeld;
		m_pImageHeld = new Image();
		if (m_iSysMem) m_pImageHeld->UseSystemMemory();
		if (m_iTransCol != -2) m_pImageHeld->SetColorKey( m_iTransCol ); // tricks it into having no transparent color
		if (m_iNoColorKey) m_pImageHeld->m_iNoColorKey = 1;
	}
	if (iImageDisabled > 0) {
		if (m_pImageDisabled != NULL) delete m_pImageDisabled;
		m_pImageDisabled = new Image();
		if (m_iSysMem) m_pImageDisabled->UseSystemMemory();
		if (m_iTransCol != -2) m_pImageDisabled->SetColorKey( m_iTransCol ); // tricks it into having no transparent color
		if (m_iNoColorKey) m_pImageDisabled->m_iNoColorKey = 1;
	}

	// load in the correct bitmaps
	CRect rcPos;
	GetWindowRect( rcPos );
	if (!m_pImageOff->Set( rcPos.Width(), rcPos.Height(), 0, 0, iImageOff, 1, 1) ) return FALSE;
	if (!m_pImageOn->Set( rcPos.Width(), rcPos.Height(), 0, 0, iImageOn, 1, 1) ) return FALSE;
	if (iImageHeld > 0) 
		if (!m_pImageHeld->Set( rcPos.Width(), rcPos.Height(), 0, 0, iImageHeld, 1, 1) ) return FALSE;
	if (iImageDisabled > 0) 
		if (!m_pImageDisabled->Set( rcPos.Width(), rcPos.Height(), 0, 0, iImageDisabled, 1, 1) ) return FALSE;

	// draw bitmaps onto surfaces
	if (!m_pImageOff->DirectDrawInit()) return FALSE;
	if (!m_pImageOn->DirectDrawInit()) return FALSE;
	if (iImageHeld > 0) 
		if (!m_pImageHeld->DirectDrawInit()) return FALSE;
	if (iImageDisabled > 0) 
		if (!m_pImageDisabled->DirectDrawInit()) return FALSE;

	// reset their color keys
	//DDCOLORKEY ddck;
	//ddck.dwColorSpaceLowValue = 0;
	//ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue;

	return TRUE;
}

bool CDirectDrawButton::SetBitmaps( Image *pImageOff, Image *pImageOn,
		Image *pImageHeld, Image *pImageDisabled ) {
	// create new images
	m_pImageOff = pImageOff;
	m_pImageOn = pImageOn;
	m_pImageHeld = pImageHeld;
	m_pImageDisabled = pImageDisabled;

	return TRUE;
}

void CDirectDrawButton::SetText( const CString &szText, const int &iColorOff, 
								const int &iColorOn, int iColorHeld, int iColorDisabled ) {
	// create new images
	if (m_pStringOff != NULL) delete m_pStringOff;
	m_pStringOff = new CDDString( szText, iColorOff, CBLACK );
	m_pImageOff = m_pStringOff->GetImage();
	// resize the button control
	SetWindowPos( &wndTop, 0, 0, m_pStringOff->m_iWidth, m_pImageOff->height, 
		SWP_NOMOVE | SWP_NOREDRAW );

	if (m_pStringOn != NULL) delete m_pStringOn;
	m_pStringOn = new CDDString( szText, iColorOn, CBLACK );
	m_pImageOn = m_pStringOn->GetImage();

	if (iColorHeld >= 0) {
		if (m_pStringHeld != NULL) delete m_pStringHeld;
		m_pStringHeld = new CDDString( szText, iColorHeld, CBLACK );
		m_pImageHeld = m_pStringHeld->GetImage();
	}
	if (iColorDisabled >= 0) {
		if (m_pStringDisabled != NULL) delete m_pStringDisabled;
		m_pStringDisabled = new CDDString( szText, iColorDisabled, CBLACK );
		m_pImageDisabled = m_pStringDisabled->GetImage();
	}

}

int CDirectDrawButton::Restore()
{
	if (m_pImageOff == NULL) return TRUE;
	if (m_pImageOn == NULL) return TRUE;
	if (!m_pImageOff->Restore()) return FALSE;
	if (!m_pImageOn->Restore()) return FALSE;
	if (m_pImageHeld != NULL) 
		if (!m_pImageHeld->Restore()) return FALSE;
	return TRUE;
}

BOOL CDirectDrawButton::OnEraseBkgnd(CDC* pDC) 
{
	return 1;
	
	//return CButton::OnEraseBkgnd(pDC);
}

void CDirectDrawButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{

	if (m_hWnd == NULL) return; // window hasn't been drawn yet
	if (!IsWindowVisible()) return;

	int iWhich;
	if (m_pImageHeld != NULL)  {// its a 3-state
		if (GetState() & 0x004) iWhich = 2;
		else iWhich = m_iWhich;
	}
	else iWhich = ( (GetState() & 0x004) || m_uiTimerID != 0 ) ? !m_iWhich : m_iWhich;

	if (m_pImageDisabled != NULL && m_iWhich == 3) iWhich = 3;

	Image *pImage = NULL;
	if (iWhich == 0) pImage = m_pImageOff;
	else if (iWhich == 1) pImage = m_pImageOn;
	else if (iWhich == 2) pImage = m_pImageHeld;
	else if (iWhich == 3) pImage = m_pImageDisabled;

	// image hasn't been created yet
	if (pImage == NULL) return;

	// get coordinates for drawing
	CRect rcThis;
	GetWindowRect( rcThis );
	CPoint pos( rcThis.left, rcThis.top);
	CRect rcSrc(0, 0, pImage->width, pImage->height );
	if (m_pStringOn != NULL) {
		rcSrc.right = m_pStringOn->m_iWidth;
	}


	// Blit the current frame to the destination surface
	LPDDSURFACEVERSION pTargetSurf;
	if (m_pTargetSurf == NULL) pTargetSurf = GetPrimaryDDSurface();
	else pTargetSurf = m_pTargetSurf;

	if (!IsFlipping()) GetMouse()->DrawOld();
	CRect rcDest = CRect( pos.x, pos.y, pos.x + rcSrc.Width(), pos.y+rcSrc.Height()  );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	pImage->put( pTargetSurf, ptDest, rcDest, rcSrc, 0, 0 );
	if (m_pTargetSurf != NULL) pImage->put( GetPrimaryDDSurface(), ptDest, rcDest, rcSrc, 0, 0 );
	CRect rcIntersect;
	rcIntersect.IntersectRect( CRect( 0, 0, g_iScreenW, g_iScreenH ), GetMouse()->m_rcCurrent );
	if (!IsFlipping()) GetMouse()->CopyScreen( rcIntersect );

	//JustRedrew( rcDest ); // for mouse redrawing
}

void CDirectDrawButton::OnTimer(UINT_PTR nIDEvent) 
{
	CRect rcThis;
	GetClientRect( rcThis );
	if (nIDEvent == m_uiTimerID /*&& (GetState() & 0x004)*/ && m_bTimer && 
		rcThis.PtInRect( m_ptMouse ) )
	{
		if (!IsWindowVisible()) {
			//its invisible, so it'll keep going forever unless I kill it.
			if (m_uiTimerID != 0) {
				KillTimer(m_uiTimerID);
				m_uiTimerID = 0;
			}
			::ReleaseCapture();
		}
		WPARAM wParam;
		LPARAM lParam;
/*
WM_COMMAND 
wNotifyCode = HIWORD(wParam); // notification code 
wID = LOWORD(wParam);         // item, control, or accelerator identifier 
hwndCtl = (HWND) lParam;      // handle of control 
*/
		wParam = BN_CLICKED;
		wParam = (wParam << 16);
		wParam += (WORD) GetDlgCtrlID();
		lParam = (LPARAM) m_hWnd;
		GetParent()->PostMessage( WM_COMMAND, wParam, lParam );
	}
}

void CDirectDrawButton::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_iWhich == 3) return; // disabled

	// timer button
	if (m_bTimer) {
		SetCapture();
		if (m_uiTimerID != 0) KillTimer( m_uiTimerID );
		m_uiTimerID = SetTimer(IDT_BUTTON, 100, NULL);
		m_ptMouse = point;
	}
	
	if (m_bSoundOn && m_iWhich != 1) SelectSound();
	CButton::OnLButtonDown(nFlags, point);
}

void CDirectDrawButton::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (m_iWhich == 3) return; // disabled

	if (m_bTimer) {
		if (m_uiTimerID != 0) {
			KillTimer(m_uiTimerID);
			m_uiTimerID = 0;
		}
		::ReleaseCapture();
		SetState( 0 );
		DrawItem( NULL );
	}
	
	CRect rcThis;
	GetClientRect( rcThis );
	if (rcThis.PtInRect( point )) {
		if (m_bSoundOn) ClickSound();
		if (m_pImageHeld != NULL) { // its a 3-image
			m_iWhich = !m_iWhich;
			if (m_bTimer) {
				CButton::OnLButtonUp(nFlags, point);
				DrawItem( NULL );
			} else {
				CButton::OnLButtonUp(nFlags, point);
			}
			return;
		} else {
			// send a message (the timer may have skrewed this up
			if (m_bTimer) {
				WPARAM wParam;
				LPARAM lParam;
				wParam = BN_CLICKED;
				wParam = (wParam << 16);
				wParam += (WORD) GetDlgCtrlID();
				lParam = (LPARAM) m_hWnd;
				CWnd *pParent = GetParent();
				if (pParent != NULL) 
					pParent->PostMessage( WM_COMMAND, wParam, lParam );
			}
		}
	}

	CButton::OnLButtonUp(nFlags, point);
}

void CDirectDrawButton::Set( const int &iWhich ) {
	if (m_iWhich == iWhich) return;
	m_iWhich = iWhich;
	DrawItem( NULL );
}

void CDirectDrawButton::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (!DMouseMove( nFlags )) return;

	if (m_iWhich == 3) return; // disabled

	if (m_bHighlightOnMouseMovement) {
		if (m_bSoundOn && m_iWhich != 1) SelectSound();
		Set( 1 );
		SetFocus();
	}
	
	if (m_bDisplayTextOnMouseMovement) {
		DisplayInfoText( m_szText );
		SetFocus();
	}

	if (GetCapture() == this) {
		m_ptMouse = point;
	}
	
	CButton::OnMouseMove(nFlags, point);
}

void CDirectDrawButton::OnKillFocus(CWnd* pNewWnd) 
{
	CButton::OnKillFocus(pNewWnd);
	
	if (m_bHighlightOnMouseMovement) {
		Set( 0 );
	}
	if (m_bDisplayTextOnMouseMovement) {
		DisplayInfoText( "" );
	}
}

void CDirectDrawButton::OnEnable(BOOL bEnable) 
{
	CButton::OnEnable(bEnable);
	
	if (!bEnable) {
		Set( 3 );
	} else {
		Set( 0 );
	}
	
}
