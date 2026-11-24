

#include "stdafx.h"
#include "Screen.h"
#include "Homeland.h"
#include "DMouse.h"
#include "Bitmap.h"
#include "Globals.h"
#include "DDString.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//#define MOUSE_DEBUG

#ifdef MOUSE_DEBUG
	extern int iDebugFileOpen;
	void debug_assert(int nLineNo, const char * pszFile, const char * pszFail, int iOK);
	#define TRACE( x) (debug_assert(__LINE__,__FILE__,x, 1))
#endif

void CDInputError::AcquireError( const HRESULT &hr ) {
	m_iAcquireTot++;
	switch( hr ) {
	case DIERR_INPUTLOST:
		TRACE("INPUTLOST\n");
		m_iAcquireInputLost++;
		break;
	case DIERR_INVALIDPARAM:
		TRACE("DIERR_INVALIDPARAM\n");
		m_iAcquireInvalidParam++;
		break;
	case S_FALSE:
		TRACE("S_FALSE\n");
		m_iAcquireFalse++;
		break;
	case DIERR_OTHERAPPHASPRIO:
		TRACE("DIERR_OTHERAPPHASPRIO\n");
		m_iAcquireOtherAppHasPrio++;
		break;
	default:
		TRACE("huh?\n");
		m_iAcquireOther++;
	}
	if (m_iAcquireTot == 20) {
		CString szError;
		szError.Format("Total Acquire Errors is 20\nINPUTLOST: %d\nINVALIDPARAM: %d\nS_FALSE: %d\nOtherAPPHASPRIO: %d\nOTHER: %d",
			m_iAcquireInputLost, m_iAcquireInvalidParam, m_iAcquireFalse, m_iAcquireOtherAppHasPrio, m_iAcquireOther);

		AfxMessageBox( szError );
	}
}

void CDInputError::AcquireClear() {
	m_iAcquireInputLost = 0;
	m_iAcquireInvalidParam = 0;
	m_iAcquireFalse = 0;
	m_iAcquireOtherAppHasPrio = 0;
	m_iAcquireOther = 0;
	m_iAcquireTot = 0;
}

void CDInputError::GetDDError( const HRESULT &hr ) {
	m_iGetDDTot++;
	switch( hr ) {
	case DIERR_INPUTLOST:
		TRACE("INPUTLOST\n");
		m_iGetDDInputLost++;
		break;
	case DIERR_INVALIDPARAM:
		TRACE("DIERR_INVALIDPARAM\n");
		m_iGetDDInvalidParam++;
		break;
	case DIERR_NOTACQUIRED:
		TRACE("DIERR_NOTACQUIRED\n");
		m_iGetDDNotAcquired++;
		break;
	case DIERR_NOTBUFFERED:
		TRACE("DIERR_NOTBUFFERED\n");
		m_iGetDDNotBuffered++;
		break;
	case DIERR_NOTINITIALIZED:
		TRACE("DIERR_NOTINITIALIZED\n");
		m_iGetDDNotInitialized++;
		break;
	case DI_BUFFEROVERFLOW:
		TRACE("DI_BUFFEROVERFLOW\n");
		//m_iGetDDBufferOverflow++;
		m_iGetDDTot--; // don't count this
		break;
	default:
		TRACE("huh?\n");
		m_iGetDDOther++;
	}
	if (m_iGetDDTot == 20) {
		CString szError;
		szError.Format("Total GetDeviceData Errors is 20\nINPUTLOST: %d\nINVALIDPARAM: %d\nNOTACQUIRED: %d\nNOTBUFFERED: %d\nNOTINITIALIZED: %d\nOTHER: %d\n",
			m_iGetDDInputLost, m_iGetDDInvalidParam, m_iGetDDNotAcquired, m_iGetDDNotBuffered, m_iGetDDNotInitialized, m_iGetDDOther);

		AfxMessageBox( szError );
	}
}

void CDInputError::GetDDClear() {
	m_iGetDDInputLost = 0;
	m_iGetDDInvalidParam = 0;
	m_iGetDDNotAcquired = 0;
	m_iGetDDNotBuffered = 0;
	m_iGetDDNotInitialized = 0;
	m_iGetDDOther = 0;
	m_iGetDDTot = 0;
}

#define OFFSCREENX 100
#define OFFSCREENY 100

CDMouse::CDMouse( Image **pImage ): m_bShowCursor( 0 ), m_iSensitivity( 0 ),
	m_bActive( 0 ), m_bTempCursor( 0 ), m_pDownInWnd( NULL ), m_iMouseAcquired( 0 ),
	m_pMainImage( NULL ), m_iPolling( 0 ), m_pdi( NULL ), m_pMouse( NULL ),
	m_pOffscreenImage( NULL ), m_iFlipping( 0 ), m_iDirectionalCursors( 1 ),
	m_bClipRoutine( 0 ), ClipRoutine( NULL ), m_iRClickNum( 0 )
{

	m_pMainImages = pImage;
	m_pImage = pImage[8];
	m_dwLastLeftClick = m_dwLastRightClick = 0;

	m_xPos = 320;
	m_yPos = 100;
	m_ptLast = CPoint( m_xPos, m_yPos );
    m_dxFuzz = 0;
    m_dyFuzz = 0;
	m_xLimit = 640 - 8;
	m_yLimit = 480 - 8;
	m_rcScreen = CRect( 0, 0, g_iScreenW, g_iScreenH );
	m_rcPlayScreen = CRect( 0, 0, 531, 366 );
	m_iHotX = m_iHotY = 0;

	m_rcCurrent = CRect( m_xPos, m_yPos, m_xPos + m_pImage->width, m_yPos + m_pImage->height );
	m_rcSrc = CRect( 0, 0, m_rcCurrent.Width(), m_rcCurrent.Height() );
	m_rcOld = CRect( -1, -1, -1, -1 );

	// create storage for old
	m_pOldImage = new Image(); // could just make the default a button for now
	// this fixes the largest size for the cursor
	m_pOldImage->Set( OFFSCREENX, OFFSCREENY, 0, 0, 0, 1, 1 );

	m_pPrimaryImage = new Image();
	m_pPrimaryImage->SetSurfaceCnt( 1 );
	m_pPrimaryImage->m_pSurf[0].m_pDDSurface = GetPrimaryDDSurface( 1 );
	m_pPrimaryImage->m_iNoColorKey = 1;

	m_pOffscreenImage = new Image();
	m_pOffscreenImage->SetSurfaceCnt( 1 );
	m_pOffscreenImage->m_pSurf[0].m_pDDSurface = GetPrimaryDDSurface( -1 );
	m_pOffscreenImage->m_iNoColorKey = 1;

	m_pTmp2Image = new Image();
	m_pTmp2Image->SetSurfaceCnt( 1 );
	m_pTmp2Image->m_iNoColorKey = 1;

	m_iBufferSize = 8;

#ifdef MOUSE_DEBUG
	if (AfxMessageBox("Try to debug?", MB_YESNO | MB_DEFBUTTON2 ) == IDYES) {
		//iDebugMode = 1;
		iDebugFileOpen = 1;
	} else iDebugFileOpen = 0;
#endif

}

BOOL CDMouse::DIInit(const HINSTANCE &hinst, const HWND &hwnd) {

	/*
	// Initialize the DirectInput variables.
    HRESULT hr;

    //  Register with DirectInput and get an IDirectInput to play with.
    hr = ::DirectInputCreate(hinst, DIRECTINPUT_VERSION, &m_pdi, NULL);
    if (FAILED(hr)) {
		switch( hr ) {
		case DIERR_BETADIRECTINPUTVERSION: {
			AfxMessageBox("You have a Beta DirectInput Version");
										   }
			break;
		case DIERR_INVALIDPARAM: {
			AfxMessageBox("InvalidParam in DirectInputCreate");
								 } 
			break;
		case DIERR_OLDDIRECTINPUTVERSION: {
			AfxMessageBox("You have on Old DirectInput Version");
										  }
			break;
		case DIERR_OUTOFMEMORY: {
			AfxMessageBox("You are out of memory");
								}
			break;
		default:
			AfxMessageBox("Default DirectInput Error");
			break;
		}

        AfxMessageBox("DirectInputCreate Error");
        return FALSE;
    }

	// Obtain an interface to the system mouse device.
	//LPDIRECTINPUTDEVICE pMouse;
    hr = m_pdi->CreateDevice(GUID_SysMouse, &m_pMouse, NULL);
    if (FAILED(hr)) {
        AfxMessageBox("CreateDevice(SysMouse) Error");
        return FALSE;
    }


    //  Set the data format to "mouse format".
    hr = m_pMouse->SetDataFormat(&c_dfDIMouse);
    if (FAILED(hr)) {
        AfxMessageBox("SetDataFormat(SysMouse, dfDIMouse) Error");
        return FALSE;
    }

    //  Set the cooperativity level.
    hr = m_pMouse->SetCooperativeLevel(hwnd,
       DISCL_EXCLUSIVE | DISCL_FOREGROUND);
       //DISCL_EXCLUSIVE | DISCL_BACKGROUND);
    if (FAILED(hr)) {
        AfxMessageBox("SetCooperativeLevel(SysMouse) Error");
        return FALSE;
    }

    //  Set the buffer size to DINPUT_BUFFERSIZE elements.
    // The buffer size is a DWORD property associated with the device.
    DIPROPDWORD dipdw =
        {
            {
                sizeof(DIPROPDWORD),        // diph.dwSize
                sizeof(DIPROPHEADER),       // diph.dwHeaderSize
                0,                          // diph.dwObj
                DIPH_DEVICE,                // diph.dwHow
            },
            m_iBufferSize,              // dwData
        };
    hr = m_pMouse->SetProperty(DIPROP_BUFFERSIZE, &dipdw.diph);
    if (FAILED(hr)) {
        AfxMessageBox("Set buffer size(SysMouse) Error");
        return FALSE;
    }

    DIPROPDWORD dipdw2 =
        {
            {
                sizeof(DIPROPDWORD),        // diph.dwSize
                sizeof(DIPROPHEADER),       // diph.dwHeaderSize
                0,                          // diph.dwObj
                DIPH_DEVICE,                // diph.dwHow
            },
            0,              // dwData
        };
	hr = m_pMouse->GetProperty(DIPROP_AXISMODE, &dipdw2.diph);
	if (FAILED(hr)) {
        AfxMessageBox("Failed to retrieve axis mode");
        return FALSE;
    }
	if ( dipdw2.dwData == DIPROPAXISMODE_ABS ) {
		TRACE("Absolute Axis Mode\n");
	} else if ( dipdw2.dwData == DIPROPAXISMODE_REL ) {
		TRACE("Relative Axis Mode\n");
	} else {
		TRACE("Unknown Axis Mode\n");
	}

	*/

	m_rcOld = CRect( -1, -1, -1, -1 );
	return TRUE;
}

void CDMouse::Start() {
	m_bActive = TRUE;
	SyncAcquire();
}

/****************************************************************************
 *
 *      DITerm
 *
 *      Terminate our usage of DirectInput.
 *
 ****************************************************************************/

CDMouse::~CDMouse() {
    if (m_pMouse) m_pMouse->Release(), m_pMouse = NULL; // do this first so SyncAcquire won't get called
	Release();
	
	if (m_pMainImages != NULL) {
		for (int i=0; i<9; i++) delete m_pMainImages[i];
		delete [] m_pMainImages, m_pMainImages = NULL;
	}

	if (m_pOldImage != NULL) delete m_pOldImage, m_pOldImage = NULL;
	m_pPrimaryImage->m_pSurf[0].m_pDDSurface = NULL;  // so it won't get deleted
	m_pOffscreenImage->m_pSurf[0].m_pDDSurface = NULL;  // so it won't get deleted
	m_pTmp2Image->m_pSurf[0].m_pDDSurface = NULL;  // so it won't get deleted
	delete m_pPrimaryImage,	m_pPrimaryImage = NULL;
	delete m_pOffscreenImage, m_pOffscreenImage = NULL;
	delete m_pTmp2Image, m_pTmp2Image = NULL;
}

void CDMouse::Release()
{
	// unacquire mouse first
	m_iMouseAcquired = 0;
    if (m_pMouse) {
		m_bActive = 0;
		SyncAcquire();
	}

    if (m_pdi)      m_pdi   ->Release(), m_pdi    = NULL;
    if (m_pMouse)   m_pMouse->Release(), m_pMouse = NULL;

    if (m_hevtMouse) CloseHandle(m_hevtMouse), m_hevtMouse = NULL;
	m_bActive = 0;
}


void CDMouse::UpdateCursorPosition(int dx, int dy)
{

    /*
     *  Pick up any leftover fuzz from last time.  This is important
     *  when scaling down mouse motions.  Otherwise, the user can
     *  drag to the right extremely slow for the length of the table
     *  and not get anywhere.
     */
    dx += m_dxFuzz;     m_dxFuzz = 0;
    dy += m_dyFuzz;     m_dyFuzz = 0;

    switch (m_iSensitivity) {

    case 1:                             /* High sensitivity: Magnify! */
        dx *= 2;
        dy *= 2;
        break;

    case -1:                            /* Low sensitivity: Scale down */
        m_dxFuzz = dx % 2;              /* remember the fuzz for next time */
        m_dyFuzz = dy % 2;
        dx /= 2;
        dy /= 2;
        break;

    default:
    case 0:                             /* No sensitivity */
        ;                               /* No adjustments needed */
    }

    m_xPos += dx;
    m_yPos += dy;

    /* Clip the cursor to our client area */
    if (m_xPos < 8) m_xPos = 8;
    //if (m_xPos >= 640) m_xPos = 640 - 1;
    if (m_xPos >= m_xLimit) m_xPos = m_xLimit - 1;

    if (m_yPos < 8) m_yPos = 8;
    //if (m_yPos >= 480) m_yPos = 480 - 1;
    if (m_yPos >= m_yLimit) m_yPos = m_yLimit - 1;

}

/****************************************************************************
 *
 *      SyncAcquire
 *
 *      Acquire or unacquire the devices, depending on the the g_fActive
 *      flag.  This synchronizes the devices with our internal view of
 *      the world.
 *
 *      Also repaint the cursor so that it hides/shows in sync with
 *      acquisition.
 *
 ****************************************************************************/

void CDMouse::SyncAcquire( int iShowMouse )
{
    if (m_bActive) {
		m_bShowCursor = TRUE;

		int iInternalCounter = 1;
		while (iInternalCounter > 0) 
			iInternalCounter = ShowCursor( FALSE );
		TRACE("CDMouse Active\n");
	} else {
 		DrawOld();
		if (iShowMouse) {
			m_bShowCursor = FALSE;
			int iInternalCounter = 0;
			while (iInternalCounter <= 0) 
				iInternalCounter = ShowCursor( TRUE );
		} else {
			int iInternalCounter = 1;
			while (iInternalCounter > 0) 
				iInternalCounter = ShowCursor( FALSE );
		}
		TRACE("CDMouse Inactive\n");
	}
	return;
/*
    if (m_bActive) {
		if (!m_pMouse) return;
		int iInternalCounter = 1;
		while (iInternalCounter > 0) 
			iInternalCounter = ShowCursor( FALSE );
		m_iMouseAcquired = 1;
		HRESULT hr = m_pMouse->Acquire();
		if (hr != DI_OK) {
			m_Error.AcquireError( hr );
			return;
		}
		if (m_Error.m_iAcquireTot) m_Error.AcquireClear();

 		CRect rcIntersect;
		m_rcCurrent = CRect( m_xPos, m_yPos, m_xPos + m_pImage->width, m_yPos + m_pImage->height );
		rcIntersect.IntersectRect( m_rcScreen, m_rcCurrent );
 		DrawOld();
		CopyScreen( rcIntersect );
		TRACE("CDMouse Active\n");
	} else {
 		DrawOld();
		//flush the buffer
		if (m_pMouse != NULL) {
			DWORD dwItems = INFINITE; 
			m_pMouse->GetDeviceData( 
						sizeof(DIDEVICEOBJECTDATA), 
						NULL, 
						&dwItems, 
						0); 
		}
		m_iMouseAcquired = 0;
        if (m_pMouse) m_pMouse->Unacquire();
		::SetCursorPos( m_xPos, m_yPos );
		if (iShowMouse) {
			int iInternalCounter = 0;
			while (iInternalCounter <= 0) 
				iInternalCounter = ShowCursor( TRUE );
		} else {
			int iInternalCounter = 1;
			while (iInternalCounter > 0) 
				iInternalCounter = ShowCursor( FALSE );
		}
		TRACE("CDMouse Inactive\n");
	}
	*/

}

/****************************************************************************
 *
 *      Scrawl_OnKeyDown
 *
 *      See if it's one of our accelerators.
 *
 ****************************************************************************/

/*
void Scrawl_OnKeyDown(HWND hwnd, UINT vk, BOOL fDown, int cRepeat, UINT flags)
{
    switch (vk) {
    case '1':
    case '2':
    case '3':
        PostMessage(hwnd, WM_SYSCOMMAND, IDC_SENSITIVITY_NORMAL +
                                         vk - '2', 0);
        break;

    case VK_DELETE:
        PostMessage(hwnd, WM_SYSCOMMAND, IDC_CLEAR, 0);
        break;

    case VK_F1:
        PostMessage(hwnd, WM_SYSCOMMAND, IDC_ABOUT, 0);
        break;

    }
}
*/

/****************************************************************************
 *
 *      Scrawl_OnMouseInput
 *
 *      The mouse moved while nothing was happening.  Walk the event list
 *      and update the mouse position for each event.  If we see a button
 *      event, then stop pulling events and leave the elements in the
 *      input buffer for the drawing handler to pull.
 *
 *
 ****************************************************************************/
#define UP 0
#define UPRIGHT 1
#define RIGHT 2
#define DOWNRIGHT 3
#define DOWN 4
#define DOWNLEFT 5
#define LEFT 6
#define UPLEFT 7

double dabs( const double &d ) { if (d > 0.0) return d;  else return -d; }

void CDMouse::OnMouseInput()
{
	if (!m_bActive) return;
	if (!m_bShowCursor) return;

	{
	CPoint ptNew;
	::GetCursorPos( &ptNew );
	// clip it
    if (ptNew.x < 8) ptNew.x = 8;
    if (ptNew.x >= m_xLimit) ptNew.x = m_xLimit - 1;

    if (ptNew.y < 8) ptNew.y = 8;
    if (ptNew.y >= m_yLimit) ptNew.y = m_yLimit - 1;

	if (m_bClipRoutine)
		(*ClipRoutine)( ptNew );

	if (ptNew != m_ptLast || m_iRClickNum) {

		if (m_iRClickNum) {
			m_iRClickNum = m_iRClickNum;
		}
		if (!m_bTempCursor) {
			/*
			int new_direction;
			if (  0  && m_rcPlayScreen.PtInRect( ptNew ) && m_iDirectionalCursors) {

				double dX = ptNew.x - 266, dY = ptNew.y - 183;
				if (dX > 0.0) dX *= dX;
				else dX *= - dX;
				if (dY > 0.0) dY *= dY;
				else dY *= - dY;
				double dSqr = dabs(dX) + dabs(dY);
				dX /= dSqr;  
				dY /= dSqr;

				if ( dabs(dY) > 0.75) {
					if (dY < 0.0) { // up on screen
						new_direction = UP;
					} else { // down on screen
						new_direction = DOWN;
					}
				} else if ( dabs(dY) > 0.25) {
					if (dY < 0.0) { // up on screen
						if (dX > 0.0) { // up-right on screen
							new_direction = UPRIGHT;
						} else { // up-left on screen
							new_direction = UPLEFT;
						}
					} else { // down on screen
						if (dX > 0.0) { // down-right on screen
							new_direction = DOWNRIGHT;
						} else { // down-left on screen
							new_direction = DOWNLEFT;
						}
					}
				} else { // left and right on screen
					if (dX > 0.0) { // right on screen
						new_direction = RIGHT;
					} else { // left on screen
						new_direction = LEFT;
					}
				}
			} else new_direction = 8;

			SetCursor( m_pMainImages[ new_direction ] );
			*/
		}

		m_ptLast = ptNew;
		::SetCursorPos( ptNew.x, ptNew.y );
		//if (ptNew.x == m_xPos && ptNew.y == m_yPos && m_iFlipping) return;
		//iFirst = 0;
		DrawOld();
		m_xPos = ptNew.x, m_yPos = ptNew.y;
	//if (iMoved) {

#ifdef MOUSE_DEBUG
  		CPoint ptScreen( m_xPos, m_yPos );
		//::SetCursorPos( m_xPos, m_yPos );  // for the NT
		CWnd *pWnd = AfxGetMainWnd()->WindowFromPoint( ptScreen );
		CRect rcWnd;  pWnd->GetWindowRect( rcWnd );
		CPoint ptRel = CPoint( m_xPos, m_yPos ) - rcWnd.TopLeft();
		CString szMoveTo;
		szMoveTo.Format( "Posting MoveTo %d %d\n", ptRel.x, ptRel.y );
		TRACE( szMoveTo );
#endif
		//pWnd->PostMessage( WM_MOUSEMOVE, MK_CONTROL, LPARAM( ptRel.y, ptRel.x ) );
		m_rcCurrent = CRect( 
			m_xPos - m_pImage->hotx - m_iHotX, 
			m_yPos - m_pImage->hoty - m_iHotY, 
			m_xPos + m_pImage->width - m_pImage->hotx - m_iHotX, 
			m_yPos + m_pImage->height - m_pImage->hoty - m_iHotY );

		// Invalidate the new cursor so it will be drawn 
		CRect rcIntersect;
		rcIntersect.IntersectRect( m_rcScreen, m_rcCurrent );
		CopyScreen( rcIntersect );

		if (m_iRClickNum && !m_bTempCursor) {
			m_iRClickNum++;
			if (m_iRClickNum > 6) m_iRClickNum = 0;
		}

		return;
	}
	}
	if (!m_bActive) return;
	if (!m_iMouseAcquired) return;
	if (m_iPolling) return; // so multiple threads don't call it 
	m_iPolling = 1; 

	int iFirst = 1;
	int iMoved = 0;

    // Attempt to read one data element.  Continue as long as
    // device data is available.
    BOOL fDone = 0;
    while (!fDone) {
        DIDEVICEOBJECTDATA od;

        DWORD dwElements = 1;

        HRESULT hr = m_pMouse->GetDeviceData(
                             sizeof(DIDEVICEOBJECTDATA), &od,
                             &dwElements, 0);

		if (hr == DIERR_INPUTLOST) {
            /*
             *  We had acquisition, but lost it.  Try to reacquire it.
             *
             *  WARNING!  DO NOT ATTEMPT TO REACQUIRE IF YOU GET
             *  DIERR_NOTACQUIRED!  Otherwise, you're extremely likely
             *  to get caught in an infinite loop:  The acquire will fail,
             *  and you'll get another DIERR_NOTACQUIRED so you'll
             *  try to aquire again, and that'll fail, etc.
             */
			TRACE("INPUT LOST\n");
            SyncAcquire();
            break;
        }

		if (hr == DIERR_NOTACQUIRED) {
			TRACE("NOT ACQUIRED\n");
			SyncAcquire();
			break;
		}

  		if (hr != DI_OK && hr != DI_BUFFEROVERFLOW) {
			m_Error.GetDDError( hr );
			break;
		}
		if (m_Error.m_iGetDDTot) m_Error.GetDDClear();

       // Unable to read data or no data available 
        //if (FAILED(hr) || dwElements == 0) {
		if (dwElements == 0) {
            break;
        }
		/*
		if (iFirst) {
			// put the old image back
			DrawOld();
			iFirst = 0;
		}
		*/

        // Look at the element to see what happened
		/*
		CWnd *pWnd = AfxGetMainWnd();
		if (pWnd->GetFocus() != NULL) pWnd = pWnd->GetFocus();
		*/
		CPoint ptDraw( 10, 460 );
        switch (od.dwOfs) {

        // DIMOFS_X: Mouse horizontal motion
			/*
        case DIMOFS_X: {
			UpdateCursorPosition(od.dwData, 0); 
			iMoved = 1;
#ifdef MOUSE_DEBUG
			CString szMsg;
			szMsg.Format( "Move X %d", od.dwData );
			TRACE( szMsg );
			//CDDString szDD( szMsg );
			//szDD.m_pStringImage->m_iNoColorKey = 1;
			//szDD.DrawString( ptDraw );
#endif
			//pWnd->PostMessage( WM_MOUSEMOVE, 0, LPARAM( ptRel.y, ptRel.x ) );
					   }
			break;


        // DIMOFS_Y: Mouse vertical motion
        case DIMOFS_Y: {
			UpdateCursorPosition(0, od.dwData); 
			iMoved = 1;
#ifdef MOUSE_DEBUG
			CString szMsg;
			szMsg.Format( "Move Y %d", od.dwData );
			TRACE( szMsg );
			//CDDString szDD( szMsg );
			//szDD.m_pStringImage->m_iNoColorKey = 1;
			//szDD.DrawString( ptDraw );
#endif
			//pWnd->PostMessage( WM_MOUSEMOVE, 0, LPARAM( ptRel.y, ptRel.x ) );
					   }
			break;

        // DIMOFS_BUTTON0: Button 0 pressed or released 
		*/
        case DIMOFS_BUTTON0: {

  			CPoint ptScreen( m_xPos, m_yPos );
			CWnd *pWnd = AfxGetMainWnd()->WindowFromPoint( ptScreen );
			CRect rcWnd;  pWnd->GetWindowRect( rcWnd );
			CPoint ptRel = CPoint( m_xPos, m_yPos ) - rcWnd.TopLeft();

			if (od.dwData & 0x80) { /* Button pressed */
                fDone = 1;
				// post a message
				if (od.dwTimeStamp - m_dwLastLeftClick <= 500) { // double-click
					pWnd->PostMessage( WM_LBUTTONDBLCLK, 0, LPARAM( ptRel.y, ptRel.x ) );
				} else 
					pWnd->PostMessage( WM_LBUTTONDOWN, 0, LPARAM( ptRel.y, ptRel.x ) );
 				m_dwLastLeftClick = od.dwTimeStamp;
#ifdef MOUSE_DEBUG
				CString szMsg;
				szMsg.Format( "Left Button Down" );
				TRACE( szMsg );
				//CDDString szDD( szMsg );
				//szDD.m_pStringImage->m_iNoColorKey = 1;
				//szDD.DrawString( ptDraw );
 #endif
			} else {
				if (m_pDownInWnd != NULL) {
					m_pDownInWnd->PostMessage( WM_LBUTTONUP, 0, LPARAM( ptRel.y, ptRel.x ) );
					m_pDownInWnd = NULL;
				} else {
					pWnd->PostMessage( WM_LBUTTONUP, 0, LPARAM( ptRel.y, ptRel.x ) );
				}	
				fDone = 1;
#ifdef MOUSE_DEBUG
				CString szMsg;
				szMsg.Format( "Left Button Up" );
				TRACE( szMsg );
				//CDDString szDD( szMsg );
				//szDD.m_pStringImage->m_iNoColorKey = 1;
				//szDD.DrawString( ptDraw );
#endif
			}
							 }
            break;

        // DIMOFS_BUTTON1: Button 1 pressed or released 
        case DIMOFS_BUTTON1: {
  			CPoint ptScreen( m_xPos, m_yPos );
			CWnd *pWnd = AfxGetMainWnd()->WindowFromPoint( ptScreen );
			CRect rcWnd;  pWnd->GetWindowRect( rcWnd );
			CPoint ptRel = CPoint( m_xPos, m_yPos ) - rcWnd.TopLeft();

            if (od.dwData & 0x80) {  // Button pressed
                fDone = 1;
				if (od.dwTimeStamp - m_dwLastRightClick <= 500) { // double-click
					pWnd->PostMessage( WM_RBUTTONDBLCLK, 0, LPARAM( ptRel.y, ptRel.x ) );
				} else 
 					pWnd->PostMessage( WM_RBUTTONDOWN, 0, LPARAM( ptRel.y, ptRel.x ) );
				m_dwLastRightClick = od.dwTimeStamp;
#ifdef MOUSE_DEBUG
				CString szMsg;
				szMsg.Format( "Right Button Down" );
				TRACE( szMsg );
				//CDDString szDD( szMsg );
				//szDD.m_pStringImage->m_iNoColorKey = 1;
				//szDD.DrawString( ptDraw );
#endif
           } else {
				fDone = 1;
				pWnd->PostMessage( WM_RBUTTONUP, 0, LPARAM( ptRel.y, ptRel.x ) );
#ifdef MOUSE_DEBUG
				CString szMsg;
				szMsg.Format( "Right Button Up" );
				TRACE( szMsg );
				//CDDString szDD( szMsg );
				//szDD.m_pStringImage->m_iNoColorKey = 1;
				//szDD.DrawString( ptDraw );
#endif
			}
							 }
        }

    }

#ifdef MOUSE_DEBUG
	TRACE("Ate the buffer\n");
#endif
	CPoint ptNew;
	::GetCursorPos( &ptNew );
	// clip it
    if (ptNew.x < 8) ptNew.x = 8;
    if (ptNew.x >= m_xLimit) ptNew.x = m_xLimit - 1;

    if (ptNew.y < 8) ptNew.y = 8;
    if (ptNew.y >= m_yLimit) ptNew.y = m_yLimit - 1;

	if (ptNew != m_ptLast) {
		m_ptLast = ptNew;
		iFirst = 0;
		DrawOld();
		m_xPos = ptNew.x, m_yPos = ptNew.y;
	//if (iMoved) {
  		CPoint ptScreen( m_xPos, m_yPos );
		//::SetCursorPos( m_xPos, m_yPos );  // for the NT
		CWnd *pWnd = AfxGetMainWnd()->WindowFromPoint( ptScreen );
		CRect rcWnd;  pWnd->GetWindowRect( rcWnd );
		CPoint ptRel = CPoint( m_xPos, m_yPos ) - rcWnd.TopLeft();

#ifdef MOUSE_DEBUG
		CString szMoveTo;
		szMoveTo.Format( "Posting MoveTo %d %d\n", ptRel.x, ptRel.y );
		TRACE( szMoveTo );
#endif
		pWnd->PostMessage( WM_MOUSEMOVE, MK_CONTROL, LPARAM( ptRel.y, ptRel.x ) );
	}

	m_rcCurrent = CRect( m_xPos, m_yPos, m_xPos + m_pImage->width, m_yPos + m_pImage->height );

	if (!iFirst) {
		// Invalidate the new cursor so it will be drawn 
		CRect rcIntersect;
		rcIntersect.IntersectRect( m_rcScreen, m_rcCurrent );
		CopyScreen( rcIntersect );
	}

	m_iPolling = 0; 

}

void CDMouse::DrawOld( int iWhich ) {
	if (!m_bShowCursor) return;
	// put the old image back
	int iSameSurf = GetFlipSurf() == m_iFlipWhenDrawn;
	if (!iSameSurf) return;
	//return;

	CRect rcIntersect;
	rcIntersect.IntersectRect( m_rcScreen, m_rcOld );
	CRect rcSrc( m_rcSrc );
	rcSrc.right -= rcSrc.left;
	rcSrc.left -= rcSrc.left;
	rcSrc.bottom -= rcSrc.top;
	rcSrc.top -= rcSrc.top;

	rcSrc.left += ( rcIntersect.left - m_rcOld.left );
	rcSrc.right -= ( m_rcOld.right - rcIntersect.right );
	rcSrc.top += ( rcIntersect.top - m_rcOld.top );
	rcSrc.bottom -= ( m_rcOld.bottom - rcIntersect.bottom );

	if (m_rcOld.left != -1) {
		CPoint3D ptOld( rcIntersect.left, rcIntersect.top, 0 );
		m_pOldImage->m_iNoColorKey = 1;
		m_pOldImage->put(
			GetPrimaryDDSurface( iWhich ), ptOld, rcIntersect, rcSrc, 0, m_iScreenSysMem );
	}
}

void CDMouse::CopyScreen( const CRect &rcIntersect ) {
	if (!m_bShowCursor) return;
	// get new position
	m_rcOld = m_rcCurrent;

	CRect rcSrc( m_rcSrc );
	rcSrc.right -= rcSrc.left;
	rcSrc.left -= rcSrc.left;
	rcSrc.bottom -= rcSrc.top;
	rcSrc.top -= rcSrc.top;

	rcSrc.left += ( rcIntersect.left - m_rcCurrent.left );
	rcSrc.right -= ( m_rcCurrent.right - rcIntersect.right );
	rcSrc.top += ( rcIntersect.top - m_rcCurrent.top );
	rcSrc.bottom -= ( m_rcCurrent.bottom - rcIntersect.bottom );
	// copy the present background over to old
	m_pPrimaryImage->put( m_pOldImage->m_pSurf[0].m_pDDSurface, CPoint3D(rcSrc.left,rcSrc.top,0),
		rcSrc, rcIntersect, 0, m_pOldImage->m_iSysMem );

	DrawToScreen();
}

void CDMouse::DrawToScreen() {
	if (!m_bShowCursor) return;
	// draw the bitmap to the screen 
	// clip to screen
	CRect rcIntersect, rcSrc( m_rcSrc );
	rcIntersect.IntersectRect( m_rcScreen, m_rcCurrent );
	rcSrc.left += ( rcIntersect.left - m_rcCurrent.left );
	rcSrc.right -= ( m_rcCurrent.right - rcIntersect.right );
	rcSrc.top += ( rcIntersect.top - m_rcCurrent.top );
	rcSrc.bottom -= ( m_rcCurrent.bottom - rcIntersect.bottom );
	rcSrc.left += m_iRClickNum*m_pImage->width;
	rcSrc.right += m_iRClickNum*m_pImage->width;
	CPoint3D ptNew( rcIntersect.left+m_pImage->hotx, 
		rcIntersect.top+m_pImage->hoty, 0);
	m_pImage->put( GetPrimaryDDSurface( 1 ), ptNew, rcIntersect, rcSrc, 0, m_iScreenSysMem );
	m_iFlipWhenDrawn = GetFlipSurf();
}

void CDMouse::DrawFlipped() {
	CRect rcIntersect;
	rcIntersect.IntersectRect( m_rcScreen, m_rcCurrent );
	CopyScreen( rcIntersect, m_pOffscreenImage );
	m_iFlipWhenDrawn = !m_iFlipWhenDrawn;
}

void CDMouse::DrawAfterFlipped() {
	DrawOld( 0 );
}

void CDMouse::CopyScreen( const CRect &rcIntersect, Image *pImage ) {
	if (!m_bShowCursor) return;
	// get new position
	m_rcOld = m_rcCurrent;

	CRect rcSrc( m_rcSrc );
	rcSrc.right -= rcSrc.left;
	rcSrc.left -= rcSrc.left;
	rcSrc.bottom -= rcSrc.top;
	rcSrc.top -= rcSrc.top;

	rcSrc.left += ( rcIntersect.left - m_rcCurrent.left );
	rcSrc.right -= ( m_rcCurrent.right - rcIntersect.right );
	rcSrc.top += ( rcIntersect.top - m_rcCurrent.top );
	rcSrc.bottom -= ( m_rcCurrent.bottom - rcIntersect.bottom );
	CPoint3D ptDraw( rcSrc.left, rcSrc.top, 0 );
	// copy the present background over to old
	HRESULT hresult = pImage->put( m_pOldImage->m_pSurf[0].m_pDDSurface, ptDraw,
		rcSrc, rcIntersect, 0, m_pOldImage->m_iSysMem );
	//TRACE1("CopyScreen HRESULT %d\n", hresult);

	if (hresult != DD_OK) {
		pImage->Restore();
	}

	DrawToScreen( pImage );
}

void CDMouse::DrawToScreen( Image *pImage ) {
	// draw the bitmap to the screen 
	// clip to screen
	if (!m_bShowCursor) return;

	CRect rcIntersect, rcSrc( m_rcSrc );
	rcIntersect.IntersectRect( m_rcScreen, m_rcCurrent );
	rcSrc.left += ( rcIntersect.left - m_rcCurrent.left );
	rcSrc.right -= ( m_rcCurrent.right - rcIntersect.right );
	rcSrc.top += ( rcIntersect.top - m_rcCurrent.top );
	rcSrc.bottom -= ( m_rcCurrent.bottom - rcIntersect.bottom );
	rcSrc.left += m_iRClickNum*m_pImage->width;
	rcSrc.right += m_iRClickNum*m_pImage->width;
	CPoint3D ptNew( rcIntersect.left+m_pImage->hotx, 
		rcIntersect.top+m_pImage->hoty, 0);
	//CPoint3D ptNew( rcIntersect.left, rcIntersect.top, 0);
	HRESULT hresult = m_pImage->put( pImage->m_pSurf[0].m_pDDSurface, ptNew, rcIntersect, rcSrc, 0, m_iScreenSysMem );
	//TRACE1("DrawToScreen HRESULT %d\n", hresult );
	m_iFlipWhenDrawn = GetFlipSurf();
}

void CDMouse::JustRedrew( const CRect &rcRedrew, int iOverride ) {
	if (m_iFlipping && !iOverride) return;

	CRect rcIntersect;
	if ( rcIntersect.IntersectRect(rcRedrew, m_rcCurrent)) {
		CopyScreen( rcIntersect );
	}
}

void CDMouse::JustRedrew( const CRect &rcRedrew, Image *pImage, int iOverride ) {
	if (m_iFlipping && !iOverride) return;

	CRect rcIntersect;
	if ( rcIntersect.IntersectRect(rcRedrew, m_rcCurrent)) {
		CopyScreen( rcIntersect, pImage );
	}
}

void JustRedrew( const CRect &rcRedrew, int iOverride ) {
	CDMouse *pMouse = GetMouse();
	if (pMouse == NULL) return;

	pMouse->JustRedrew( rcRedrew, iOverride );
}

void CDMouse::SetTempCursor( Image *pImage, int iHotX, int iHotY ) {
	//TRACE("SetTempCursor()\n");
	if (m_pMainImage == NULL) m_pMainImage = m_pImage;
	m_iHotX = iHotX;  m_iHotY = iHotY;
	m_bTempCursor = 1;

	int iNewImage = 0;
	if (m_pImage != pImage) iNewImage = 1;
	if (iNewImage) {
		m_iRClickNum = 0;
		DrawOld();
		m_pImage = pImage;
		if (m_pImage->width > m_pOldImage->width || m_pImage->height > m_pOldImage->height) {
			delete m_pOldImage;
			// create storage for old
			m_pOldImage = new Image(); // could just make the default a button for now
			// this fixes the largest size for the cursor
			int iWidth = OFFSCREENX;
			int iHeight = OFFSCREENY;
			if (m_pImage->width > iWidth) iWidth = m_pImage->width;
			if (m_pImage->height > iHeight) iHeight = m_pImage->height;
			m_pOldImage->Set( iWidth, iHeight, 0, 0, 0, 1, 1 );
		}
		m_rcSrc = CRect( m_pImage->whichx*m_pImage->width, m_pImage->whichy*m_pImage->height, 
			(m_pImage->whichx+1)*m_pImage->width, (m_pImage->whichy+1)*m_pImage->height );
		m_rcCurrent = CRect( 
			m_xPos - m_pImage->hotx - m_iHotX, 
			m_yPos - m_pImage->hoty - m_iHotY, 
			m_xPos + m_pImage->width - m_pImage->hotx - m_iHotX, 
			m_yPos + m_pImage->height - m_pImage->hoty - m_iHotY );
		CRect rcIntersect;
		rcIntersect.IntersectRect( m_rcScreen, m_rcCurrent );
		CopyScreen( rcIntersect );
	}
}

void CDMouse::UnsetTempCursor() {
	if (m_pMainImage == NULL) return;
	DrawOld();
	m_pImage = m_pMainImage;
	m_iRClickNum= 1;
	m_pMainImage = NULL;
	m_bTempCursor = 0;
	m_iHotX = m_iHotY = 0;
	m_rcSrc = CRect( m_pImage->whichx*m_pImage->width, m_pImage->whichy*m_pImage->height, 
		(m_pImage->whichx+1)*m_pImage->width, (m_pImage->whichy+1)*m_pImage->height );
	m_rcCurrent = CRect( m_xPos - m_pImage->hotx, m_yPos - m_pImage->hoty, 
		m_xPos + m_pImage->width - m_pImage->hotx, m_yPos + m_pImage->height - m_pImage->hoty );
	CRect rcIntersect;
	rcIntersect.IntersectRect( m_rcScreen, m_rcCurrent );
	CopyScreen( rcIntersect );
}

void CDMouse::SetCursor( Image *pImage ) {

	int iNewImage = 0;
	if (m_pImage != pImage) iNewImage = 1;
	if (iNewImage) {
		DrawOld();
		m_pImage = pImage;
		m_rcSrc = CRect( 0, 0, pImage->width, pImage->height );
		m_rcCurrent = CRect( m_xPos - m_pImage->hotx, m_yPos - m_pImage->hoty, 
			m_xPos + m_pImage->width - m_pImage->hotx, m_yPos + m_pImage->height - m_pImage->hoty );
		CRect rcIntersect;
		rcIntersect.IntersectRect( m_rcScreen, m_rcCurrent );
		CopyScreen( rcIntersect );
	}
}

void CDMouse::SetClipRoutine( void (*routine)( CPoint & ) ) {
	ClipRoutine = routine;
	m_bClipRoutine = 1;
}

void CDMouse::UnsetClipRoutine() {
	ClipRoutine = NULL;
	m_bClipRoutine = 0;
}
