#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"
#include "afxwin.h"
#include "DIBitmap.h"
#include "DIBPal.h"

#include "object.h"
#include "map.h"
#include "DDString.h"
#include "DDEdit.h"
#include "Globals.h"
#include "SetupWnd.h"
#include "AviSurface.h"
#include "SoftDraw.h"

//#define HARD_DEBUG

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern int iDebugMode;

//-----------------------------------------------------------------
// Protected Methods
//-----------------------------------------------------------------

#include "object.h"

extern BOOL GetRGB16 ( LPDIRECTDRAWSURFACE pSurface );
extern void InitOutlineBitmap();


void DDSurfaceCreateError( const HRESULT &hResult ) {
	switch( hResult ) {
	case DDERR_INCOMPATIBLEPRIMARY:
		AfxMessageBox("CreateSurface Error - DDERR_INCOMPATIBLEPRIMARY");
		break;
	case DDERR_INVALIDCAPS:
		AfxMessageBox("CreateSurface Error - DDERR_INVALIDCAPS");
		break;
	case DDERR_INVALIDOBJECT:
		AfxMessageBox("CreateSurface Error - DDERR_INVALIDOBJECT");
		break;
	case DDERR_INVALIDPARAMS:
		AfxMessageBox("CreateSurface Error - DDERR_INVALIDPARAMS");
		break;
	case DDERR_INVALIDPIXELFORMAT:
		AfxMessageBox("CreateSurface Error - DDERR_INVALIDPIXELFORMAT");
		break;
	case DDERR_NOALPHAHW:
		AfxMessageBox("CreateSurface Error - DDERR_NOALPHAHW");
		break;
	case DDERR_NOCOOPERATIVELEVELSET:
		AfxMessageBox("CreateSurface Error - DDERR_NOCOOPERATIVELEVELSET");
		break;
	case DDERR_NODIRECTDRAWHW:
		AfxMessageBox("CreateSurface Error - DDERR_NODIRECTDRAWHW");
		break;
	case DDERR_NOEMULATION:
		AfxMessageBox("CreateSurface Error - DDERR_NOEMULATION");
		break;
	case DDERR_NOEXCLUSIVEMODE:
		AfxMessageBox("CreateSurface Error - DDERR_NOEXCLUSIVEMODE");
		break;
	case DDERR_NOFLIPHW:
		AfxMessageBox("CreateSurface Error - DDERR_NOFLIPHW");
		break;
	case DDERR_NOMIPMAPHW:
		AfxMessageBox("CreateSurface Error - DDERR_NOMIPMAPHW");
		break;
	case DDERR_NOOVERLAYHW:
		AfxMessageBox("CreateSurface Error - DDERR_NOOVERLAYHW");
		break;
	case DDERR_NOZBUFFERHW:
		AfxMessageBox("CreateSurface Error - DDERR_NOZBUFFERHW");
		break;
	case DDERR_OUTOFMEMORY:
		AfxMessageBox("CreateSurface Error - DDERR_OUTOFMEMORY");
		break;
	case DDERR_OUTOFVIDEOMEMORY:
		AfxMessageBox("CreateSurface Error - DDERR_OUTOFVIDEOMEMORY");
		break;
	case DDERR_PRIMARYSURFACEALREADYEXISTS:
		AfxMessageBox("CreateSurface Error - DDERR_PRIMARYSURFACEALREADYEXISTS");
		break;
	case DDERR_UNSUPPORTEDMODE:
		AfxMessageBox("CreateSurface Error - DDERR_UNSUPPORTEDMODE");
		break;
	default:
		AfxMessageBox("CreateSurface Error - Unknown");
		break;
	}
}
  
void DDSurfaceConvertError( const HRESULT &hResult ) {
	switch( hResult ) {
	case E_NOINTERFACE:
		AfxMessageBox("Convert Error - E_NOINTERFACE");
		break;
	case DDERR_INVALIDOBJECT:
		AfxMessageBox("Convert Error - DDERR_INVALIDOBJECT");
		break;
	case DDERR_INVALIDPARAMS:
		AfxMessageBox("Convert Error - DDERR_INVALIDPARAMS");
		break;
	case DDERR_OUTOFMEMORY:
		AfxMessageBox("Convert Error - DDERR_OUTOFMEMORY");
		break;
	default:
		AfxMessageBox("Convert Error - Unknown");
		break;
	}
}

// Back buffer of a new flipping primary. On Windows 11 the primary can come back
// already lost (DDERR_SURFACELOST) while a display mode change is still settling,
// e.g. right after another fullscreen program exits: restore it and retry.
static HRESULT GetBackBuffer( LPDDSURFACEVERSION pPrimary, LPDDSURFACEVERSION *ppBack ) {
	DDSCAPS ddscCaps;
	ddscCaps.dwCaps = DDSCAPS_BACKBUFFER;
	HRESULT hresult = pPrimary->GetAttachedSurface( &ddscCaps, ppBack );
	for (int i = 0; i < 40 && hresult == DDERR_SURFACELOST; i++) {
		TRACE1( "Primary surface lost, retry %d\n", i );
		::Sleep( 50 );
		pPrimary->Restore();
		hresult = pPrimary->GetAttachedSurface( &ddscCaps, ppBack );
	}
	if (hresult != DD_OK) TRACE1( "GetAttachedSurface failed %08x\n", hresult );
	return hresult;
}

BOOL
CMainFrame::InitDirectDraw( int iInitObjects )
{
	TRACE("CMainFrame::InitDirectDraw\n");
	HRESULT hresult;
	if (iDebugMode) {
		AfxMessageBox("InitDirectDraw");
	}

	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );
	ASSERT(m_pDIB == NULL);

	// Create a DC compatible with the screen
	CDC dcScreen;
	dcScreen.CreateCompatibleDC(NULL);

	// set number of colors forever
	if (m_iBitsPerPixel == 0) m_iBitsPerPixel = dcScreen.GetDeviceCaps( BITSPIXEL );

	// make sure it can run in this mode
	if (screen_mode != EXCLUSIVE) {
		/*
		if (m_iBitsPerPixel != 8) {
			AfxMessageBox(CString("Must be in 256 color mode to run in a WINDOW.\n") +
				CString("Reverting to EXCLUSIVE mode.") );
			screen_mode = EXCLUSIVE;
		}
		*/
	}

	// Create the DD object
	LPDIRECTDRAW  lpDD; 
	if (SoftDrawCreate(&lpDD) != DD_OK)
	{
		MessageBox("Could not create DirectDraw object!", "DirectDraw Error");
		CleanupDirectDraw();
		return FALSE;
	}

	// Create an IDirectDraw2 interface. 
	if((hresult = lpDD->QueryInterface(IID_IDirectDraw2, (LPVOID *)&m_pDirectDraw)) != S_OK) {
		MessageBox("Could not create DD2 interface!", "DirectDraw Error");
		DDSurfaceConvertError( hresult );
		CleanupDirectDraw();
		return FALSE; 
	}
 
	// Set the cooperation level for the DD object
	if (screen_mode == EXCLUSIVE) {
		//ModifyStyle( WS_CAPTION, 0 );
		//ModifyStyle( WS_THICKFRAME, 0 );
		if (m_pDirectDraw->SetCooperativeLevel(GetSafeHwnd(),
			DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT ) != DD_OK)
		{
			MessageBox("Could not set cooperative level!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}
	} else { // windows
		if (m_pDirectDraw->SetCooperativeLevel(GetSafeHwnd(), DDSCL_NORMAL ) != DD_OK)
		{
			MessageBox("Could not set cooperative level!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}
	}

	LPDIRECTDRAWSURFACE  lpSurfPrim, lpSurfOff; 
 
	// create primary and possibly offscreen surface
	DDSURFACEDESC ddsdDesc;
	::ZeroMemory(&ddsdDesc, sizeof(ddsdDesc));
	ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
	if (screen_mode == EXCLUSIVE) {
		// Set the display mode to 800x600 256 color (8-bit)
		//if (m_pDirectDraw->SetDisplayMode(1280, 1024, 16, 0, 0) != DD_OK)
		if (m_pDirectDraw->SetDisplayMode(g_iScreenW, g_iScreenH, 16, 0, 0) != DD_OK)
		//if (m_pDirectDraw->SetDisplayMode(640, 480, 8, 0, 0) != DD_OK)
		//if (lpDD->SetDisplayMode(640, 480, 8) != DD_OK)
		{
			MessageBox("Could not set display mode to 640x480, 16-bit color!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}

		TRACE("SHOW WINDOW\n");
		ModifyStyle( WS_BORDER, 0 );
		ModifyStyle( WS_CAPTION, 0 );
		ModifyStyle( WS_THICKFRAME, 0 );
		if (screen_mode==EXCLUSIVE) 
			SetWindowPos( &wndTopMost, 0, 0, 640, 480, SWP_SHOWWINDOW );

		// Create the primary surface with 1 offscreen surface
		//ddsdDesc.dwFlags = DDSD_CAPS ;
		ddsdDesc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
		//ddsdDesc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
		ddsdDesc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP
			| DDSCAPS_COMPLEX;
		ddsdDesc.dwBackBufferCount = 1;
		ddsdDesc.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
		ddsdDesc.ddpfPixelFormat.dwFlags = DDPF_RGB;
		ddsdDesc.ddpfPixelFormat.dwRGBBitCount = 16;
		if ((hresult=m_pDirectDraw->CreateSurface(&ddsdDesc, &m_pDDSPrimaryFlip, NULL))
			!= DD_OK)
		{
			DDSurfaceCreateError( hresult );
			MessageBox("Could not create the primary surface!",
				"DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}

		// convert to updated surface type
		if((hresult = m_pDDSPrimaryFlip->QueryInterface( IID_IDDSurfaceVersion, 
			(LPVOID *)&m_pDDSPrimary)) != S_OK) {
			MessageBox("Could not convert primary surface!", "DirectDraw Error");
			DDSurfaceConvertError( hresult );
			CleanupDirectDraw();
			return FALSE;
		}

		// Get a pointer to the offscreen surface
		if (GetBackBuffer(m_pDDSPrimary, &m_pDDSOffScreen) != DD_OK)
		{
			MessageBox("Could not obtain the offscreen surface!",
			"DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}

		if (m_pDDSOffScreen->IsLost() == DDERR_SURFACELOST) {
			m_pDDSOffScreen->Restore();
			TRACE("Lost Background Surface");
		}

		lpSurfPrim = m_pDDSPrimaryFlip;

		/*
		// Create the primary surface with 1 offscreen surface
		ddsdDesc.dwFlags = DDSD_CAPS ;
		ddsdDesc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
		ddsdDesc.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
		ddsdDesc.ddpfPixelFormat.dwFlags = DDPF_PALETTEINDEXED8 | DDPF_RGB;
		ddsdDesc.ddpfPixelFormat.dwRGBBitCount = DDBD_8;
		if (m_pDirectDraw->CreateSurface(&ddsdDesc, &lpSurfPrim, NULL)
			!= DD_OK)
		{
			MessageBox("Could not create the primary surface!",
				"DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}
		*/

	} else { // windows
		// Create the primary surface only
		ddsdDesc.dwFlags = DDSD_CAPS ;
		ddsdDesc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
		if (m_pDirectDraw->CreateSurface(&ddsdDesc, &lpSurfPrim, NULL)
			!= DD_OK)
		{
			MessageBox("Could not create the primary surface!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}

		// convert to updated surface type
		if((hresult = lpSurfPrim->QueryInterface( IID_IDDSurfaceVersion, 
			(LPVOID *)&m_pDDSPrimary)) != S_OK) {
			MessageBox("Could not convert primary surface!", "DirectDraw Error");
			DDSurfaceConvertError( hresult );
			CleanupDirectDraw();
			return FALSE;
		}

		// Create and set transparency for background images  
		::ZeroMemory(&ddsdDesc, sizeof(ddsdDesc));
		ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
		ddsdDesc.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT; // 
		ddsdDesc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
		ddsdDesc.dwWidth = 640; //map_master->width;
		ddsdDesc.dwHeight = 480; //map_master->height;
		if (m_pDirectDraw->CreateSurface(&ddsdDesc,
			&lpSurfOff, NULL) != DD_OK)
		{
			MessageBox("Could not create background surface!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}

		if((hresult = lpSurfOff->QueryInterface( IID_IDDSurfaceVersion, 
			(LPVOID *)&m_pDDSOffScreen)) != S_OK) {
			MessageBox("Could not convert off screen surface!", "DirectDraw Error");
			DDSurfaceConvertError( hresult );
			CleanupDirectDraw();
			return FALSE;
		}

		if (m_pDDSOffScreen->IsLost() == DDERR_SURFACELOST) {
			m_pDDSOffScreen->Restore();
			TRACE("Lost Background Surface");
		}

	}


	ddsdDesc.dwFlags |= DDSD_PIXELFORMAT;
	if (lpSurfPrim->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
		app_assert( FALSE );
		return FALSE;
	}
	m_iBitsPerPixel = ddsdDesc.ddpfPixelFormat.dwRGBBitCount;
	if (m_iBitsPerPixel == 16) GetRGB16( lpSurfPrim );
	m_iScreenSysMem = ddsdDesc.ddsCaps.dwCaps & DDSCAPS_SYSTEMMEMORY;
	if (!m_iScreenSysMem) {
		DWORD         dwTotal; 
		DWORD         dwFree; 
		m_pDirectDraw->GetAvailableVidMem(&ddsdDesc.ddsCaps, &dwTotal, &dwFree); 
		// rough guess on whether this is enough memory
		DWORD dwSize = 2500000000; // bigger than 2 Meg, but less than 4M-already taken
		double dFree = (double) dwFree, dSize = (double) dwSize;
		TRACE2( "DirectDraw dwFree %e (iSize %e)\n", dFree, dSize );
		if (dwSize >= dwFree) { // not enough room
			m_iScreenSysMem = 1;
		}
	}
	TRACE1( "m_iScreenSysMem %d\n", m_iScreenSysMem );
	//m_iScreenSysMem = 2048;

	/*
	// set transparent color
	DDCOLORKEY ddck;
	ddck.dwColorSpaceLowValue = 0;
	ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue;
	if ((hresult=m_pDDSPrimary->SetColorKey(DDCKEY_DESTBLT, &ddck)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			m_pDDSPrimary->Restore();
			if ((hresult=m_pDDSPrimary->SetColorKey(DDCKEY_DESTBLT, &ddck)) != DD_OK) 
				return FALSE;
		}
	}
	*/

/*
	// Set background to black
	CDC *pDC = GetDC();
	pDC->SetBkColor( 0x00000000 );
*/

	// put window in screen
	//ModifyStyle( 0, WS_CAPTION );
	//ModifyStyle( 0, WS_THICKFRAME );
	TRACE("SHOW WINDOW\n");
	ModifyStyle( WS_BORDER, 0 );
	ModifyStyle( WS_CAPTION, 0 );
	ModifyStyle( WS_THICKFRAME, 0 );
	if (screen_mode==EXCLUSIVE) 
		SetWindowPos( &wndTopMost, 0, 0, 640, 480, SWP_SHOWWINDOW );
	else 
		SetWindowPos( &wndTopMost, 0, 0, 820, 480, SWP_SHOWWINDOW );

	// Load the bitmap and set transparent color
	CDC dcNewScreen;
	dcNewScreen.CreateCompatibleDC(NULL);

	// this call MUST NOT BE through Image:: -> it needs to set the palette
	TRACE("Load Background Bitmap\n");
	m_pDIB = new CDIBitmap(&dcNewScreen, IDB_BACKGROUND, AfxGetInstanceHandle(), FALSE);
	if (m_pDIB == NULL)	{
		MessageBox("Could not load bitmap to set transparent color!", "DirectDraw Error");
		CleanupDirectDraw();
		return FALSE;
	}

	if (m_pDDSOffScreen->IsLost() == DDERR_SURFACELOST) {
		m_pDDSOffScreen->Restore();
		TRACE("Lost Background Surface");
	}
	if (m_pDDSPrimary->IsLost() == DDERR_SURFACELOST) {
		m_pDDSPrimary->Restore();
		TRACE("Lost Primary Surface");
	}
	//if (screen_mode == EXCLUSIVE || m_iBitsPerPixel > 8) 
	//	m_pPaletteDIB = new CDIBitmap(&dcNewScreen, IDB_PALETTE_EXCLUSIVE, AfxGetInstanceHandle(), FALSE);
	//	else
		m_pPaletteDIB = new CDIBitmap(&dcNewScreen, IDB_PALETTE_WINDOWS, AfxGetInstanceHandle(), FALSE);
	if (m_pPaletteDIB == NULL)	{
		MessageBox("Could not load bitmap to set transparent color!", "DirectDraw Error");
		CleanupDirectDraw();
		return FALSE;
	}

 	// Create a DD palette based on the DIB's palette
	//PALETTEENTRY pePalette[256];
	TRACE("Set Palette Colors\n");
	if (m_pDDSOffScreen->IsLost() == DDERR_SURFACELOST) {
		m_pDDSOffScreen->Restore();
		TRACE("Lost Background Surface");
	}
	if (m_pDDSPrimary->IsLost() == DDERR_SURFACELOST) {
		m_pDDSPrimary->Restore();
		TRACE("Lost Primary Surface");
	}
	m_pPaletteDIB->GetPaletteEntries(m_pePalette);
	if (m_pDirectDraw->CreatePalette(DDPCAPS_8BIT | DDPCAPS_ALLOW256, m_pePalette,
	//if (m_pDirectDraw->CreatePalette(DDPCAPS_8BIT, pePalette,
		&m_pDDPalette, NULL) != DD_OK)
	{
		MessageBox("Could not create palette!",	"DirectDraw Error");
		CleanupDirectDraw();
		return FALSE;
	}
	m_pDIB->m_pPalette->SetPaletteEntries( 0, 256, m_pePalette );

	// Attach the palette to the primary surface
	HRESULT hResult;
	TRACE("Attach Palette\n");
	if (m_pDDSOffScreen->IsLost() == DDERR_SURFACELOST) {
		m_pDDSOffScreen->Restore();
		TRACE("Lost Background Surface");
	}
	if (m_pDDSPrimary->IsLost() == DDERR_SURFACELOST) {
		m_pDDSPrimary->Restore();
		TRACE("Lost Primary Surface");
	}
	if (m_iBitsPerPixel == 8) {

		if ((hResult=m_pDDSPrimary->SetPalette(m_pDDPalette)) != DD_OK) {
			// pause to give it time to try again
			if (hResult==DDERR_SURFACELOST) {
				hResult=m_pDDSPrimary->Restore();
				if (hResult != DD_OK) AfxMessageBox("Error Restoring Surface when attaching palette");
			}
			Sleep( 500 );
			if ((hResult=m_pDDSPrimary->SetPalette(m_pDDPalette)) != DD_OK) {

				CString szErrorType;
				switch (hResult) {
				case DDERR_GENERIC:
					szErrorType = CString("Generic");
					break;
				case DDERR_INVALIDOBJECT:
					szErrorType = CString("Invalid Object");
					break;
				case DDERR_INVALIDPARAMS:
					szErrorType = CString("Invalid Parameters");
					break;
				case DDERR_INVALIDSURFACETYPE:
					szErrorType = CString("Invalid Surface Type");
					break;
				case DDERR_NOEXCLUSIVEMODE:
					szErrorType = CString("No Exclusive Mode");
					break;
				case DDERR_NOPALETTEATTACHED:
					szErrorType = CString("No Palette Attached");
					break;
				case DDERR_NOPALETTEHW:
					szErrorType = CString("No Palette HW");
					break;
				case DDERR_NOT8BITCOLOR:
					szErrorType = CString("Not 8-bit Color");
					break;
				case DDERR_SURFACELOST:
					szErrorType = CString("Surface Lost");
					break;
				case DDERR_UNSUPPORTED:
					szErrorType = CString("Unsupported");
					break;
				default:
					szErrorType = CString("Unknown Error");
					break;
				}
				MessageBox("Could not attach the palette to the surface!", szErrorType);
				CleanupDirectDraw();
				return FALSE;
			}
		}
	}


	// Erase the background
	TRACE("Erase Screen\n");
	if (m_pDDSOffScreen->IsLost() == DDERR_SURFACELOST) {
		m_pDDSOffScreen->Restore();
		TRACE("Lost Background Surface");
	}
	if (m_pDDSPrimary->IsLost() == DDERR_SURFACELOST) {
		m_pDDSPrimary->Restore();
		TRACE("Lost Primary Surface");
	}
	DDBLTFX ddbltfx;
	ddbltfx.dwSize = sizeof(DDBLTFX);
	ddbltfx.dwFillColor = GetColor( CBACKGROUNDBLACK );
	if ((hresult=m_pDDSPrimary->Blt(CRect(0,0,g_iScreenW,g_iScreenH), NULL, NULL, DDBLT_WAIT |
		DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			if ((hresult=m_pDDSPrimary->Blt(CRect(0,0,g_iScreenW,g_iScreenH), NULL, NULL, DDBLT_WAIT |
				DDBLT_COLORFILL, &ddbltfx)) != DD_OK)
				MessageBox("Could not Erase the background! (nonfatal)", "DirectDraw Error");
		}
	}

	/*
	// Create MapMaster Surface  
	ddsdDesc.dwFlags = DDSD_CAPS| DDSD_WIDTH | DDSD_HEIGHT; // 
	ddsdDesc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN ;//| DDSCAPS_VIDEOMEMORY
	ddsdDesc.dwWidth = 640; //map_master->width;
	ddsdDesc.dwHeight = 480; //map_master->height;
	if (m_pDirectDraw->CreateSurface(&ddsdDesc,
		&(map_master->m_pDDSurface), NULL) != DD_OK)
	{
	    MessageBox("Could not create MapMaster-background surface!", "DirectDraw Error");
		CleanupDirectDraw();
		return FALSE;
	}
	*/

	if (iInitObjects) {
		TRACE("InitDirectDrawObjects from InitDirectDraw\n");
		if (!InitDirectDrawObjects()) {
			MessageBox("Could not Initiate DirectDraw Objects!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}
	}

	if (m_pDDSOffScreen->IsLost() == DDERR_SURFACELOST) {
		m_pDDSOffScreen->Restore();
		TRACE("Lost Background Surface");
	}
	if (m_pDDSPrimary->IsLost() == DDERR_SURFACELOST) {
		m_pDDSPrimary->Restore();
		TRACE("Lost Primary Surface");
	}

	// alphabet is needed right away
	if (!CDDString::BuildAlphabet()) {
		TRACE("Creating Alphabet\n");
		if (!InitDirectDrawObjects()) {
			MessageBox("Could not Create Alphabet!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}
	}

	// create background image for CSetupWnd
	TRACE("create background image for CSetupWnd\n");
	CSetupWnd::m_pBackgroundImage[CSetupWnd::REDUCED] = new Image();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::REDUCED]->UseSystemMemory();
	//CSetupWnd::m_pBackgroundImage[CSetupWnd::REDUCED]->m_iNoColorKey = 1; 
	//CSetupWnd::m_pBackgroundImage[CSetupWnd::REDUCED]->Set( 404, 346, 0, 0, IDB_BACKGROUND_OPTIONS, 1, 1 );
	CSetupWnd::m_pBackgroundImage[CSetupWnd::REDUCED]->Set( 520, 346, 0, 0, IDB_OPTIONS, 1, 1 );
	CSetupWnd::m_pBackgroundImage[CSetupWnd::REDUCED]->DirectDrawInit();

	CSetupWnd::m_pBackgroundImage[CSetupWnd::TITLE] = new Image();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::TITLE]->UseSystemMemory();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::TITLE]->m_iNoColorKey = 1; 
	CSetupWnd::m_pBackgroundImage[CSetupWnd::TITLE]->Set( 200, 39, 0, 0, IDB_OPTIONS_TITLE, 1, 1 );
	CSetupWnd::m_pBackgroundImage[CSetupWnd::TITLE]->DirectDrawInit();

	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSIC] = new Image();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSIC]->UseSystemMemory();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSIC]->Set( 54, 22, 0, 0, IDB_MUSIC, 1, 1 );
	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSIC]->DirectDrawInit();

	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSICBAR] = new Image();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSICBAR]->UseSystemMemory();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSICBAR]->m_iNoColorKey = 1; 
	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSICBAR]->Set( 157, 36, 0, 0, IDB_MUSIC_BAR, 1, 1 );
	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSICBAR]->DirectDrawInit();

	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSICTAB] = new Image();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSICTAB]->UseSystemMemory();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSICTAB]->Set( 18, 36, 0, 0, IDB_MUSIC_TAB, 1, 1 );
	CSetupWnd::m_pBackgroundImage[CSetupWnd::MUSICTAB]->DirectDrawInit();

	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUND] = new Image();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUND]->UseSystemMemory();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUND]->Set( 54, 22, 0, 0, IDB_SOUND, 1, 1 );
	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUND]->DirectDrawInit();

	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUNDBAR] = new Image();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUNDBAR]->UseSystemMemory();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUNDBAR]->m_iNoColorKey = 1; 
	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUNDBAR]->Set( 157, 36, 0, 0, IDB_SOUND_BAR, 1, 1 );
	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUNDBAR]->DirectDrawInit();

	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUNDTAB] = new Image();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUNDTAB]->UseSystemMemory();
	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUNDTAB]->Set( 18, 36, 0, 0, IDB_SOUND_TAB, 1, 1 );
	CSetupWnd::m_pBackgroundImage[CSetupWnd::SOUNDTAB]->DirectDrawInit();

	/*
	m_pBackgroundImage->SetColorKey( -2 );
	m_pBackgroundImage->m_iPersistent = -1;
	m_pBackgroundImage->UseSystemMemory();
	m_pBackgroundImage->Set( 640, 480, 0, 0, IDB_BACKGROUND_TITLE2, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();
	*/

	InitOutlineBitmap(); // in Bitmap.cpp --> setting up Outline

	TRACE("Done with DirectDrawInit()\n");

	return TRUE;
}

void
CMainFrame::CleanupDirectDraw()
{

	CDDString::DestroyAlphabet();

	for (int i=1; i<9; i++) {
		if (CSetupWnd::m_pBackgroundImage[i] != NULL)
			delete CSetupWnd::m_pBackgroundImage[i], CSetupWnd::m_pBackgroundImage[i] = NULL;
	}

	// Cleanup the primary  and offscreen surfaces
	if (m_pDDSPrimary)
	{
		m_pDDSPrimary->Release();
		m_pDDSPrimary = NULL;
	}
	if (m_pDDSOffScreen) {
		m_pDDSOffScreen->Release();
		m_pDDSOffScreen = NULL;
	}

	// Cleanup the MapMaster background surface
	/*
	if (map_master && map_master->m_pDDSurface) 
	{
		map_master->m_pDDSurface->Release();
		map_master->m_pDDSurface = NULL;
	}
	*/

	CleanupDirectDrawObjects();
	
	// Restore the display mode and cleanup the DD object
	if (m_pDirectDraw != NULL)
	{
		m_pDirectDraw->RestoreDisplayMode();
		m_pDirectDraw->Release();
		m_pDirectDraw = NULL;
	}

	//DestroyPlayerControls();
}



BOOL
CMainFrame::InitDDSurfaces( int iInitObjects )
{
	if (screen_mode == EXCLUSIVE) {
		// Erase both screen surfaces
		/*
		for (int i = 0; i < 2; i++)
		{
			// Erase the background
			DDBLTFX ddbltfx;
			ddbltfx.dwSize = sizeof(DDBLTFX);
			ddbltfx.dwFillColor = 0;
			if (m_pDDSOffScreen->Blt(NULL, NULL, NULL, DDBLT_WAIT |
				DDBLT_COLORFILL, &ddbltfx) != DD_OK)
				return FALSE;

			// Flip the surfaces
			if (m_pDDSPrimary->Flip(NULL, DDFLIP_WAIT) != DD_OK)
				return FALSE;
		}
		*/
	} else {
		// Erase primary surface
/*

		DDBLTFX ddbltfx;
		ddbltfx.dwSize = sizeof(DDBLTFX);
		ddbltfx.dwFillColor = 0;
		if (m_pDDSPrimary->Blt(NULL, NULL, NULL, DDBLT_WAIT |
			DDBLT_COLORFILL, &ddbltfx) != DD_OK)
			return FALSE;
*/
	}

	// Initialize background images
	DDSURFACEDESC ddsdDesc;
	ddsdDesc.dwSize = sizeof(DDSURFACEDESC);

	/*
	map_master->spBackground.Create( map_master->spBackground.m_pDDSurface, 1, 
		CRect( 0, 0, 640, 480 ) );
	*/

	if (iInitObjects)
		if (!InitDDSurfacesObjects()) return FALSE;

	// set this to one so that next time thru it does call InitDDSurfaceObjects
	m_iInitObjects = 1;

	// copy background to screen
	HRESULT hresult;
	if (m_pBackgroundImage != NULL && m_pDDSPrimary != NULL) {
		CRect rScreen( 0, 0, g_iScreenW, g_iScreenH );
		if ((hresult=m_pDDSPrimary->BltFast( 0, 0, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, 
			rScreen, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY )) != DD_OK) {
			if (hresult == DDERR_SURFACELOST) {
				m_pDDSPrimary->Restore();
				m_pBackgroundImage->m_pSurf[0].m_pDDSurface->Restore();
				hresult=m_pDDSPrimary->BltFast( 0, 0, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, 
					rScreen, DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY );
			}
		}
		JustRedrew( rScreen );
	}

	m_pPlayer = traveller; // needed for CreatePlayerControls
	CreatePlayerControls();
	ShowPlayerControls();
	return TRUE;
}

BOOL
CMainFrame::RestoreDDSurfaces()
{
	if (screen_mode == EXCLUSIVE) {
		//ModifyStyle( WS_CAPTION, 0 );
		//ModifyStyle( WS_THICKFRAME, 0 );
		/*
		if (m_pDirectDraw->SetCooperativeLevel(GetSafeHwnd(),
			DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT ) != DD_OK)
		{
			MessageBox("Could not set cooperative level!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}
		if (m_pDirectDraw->SetDisplayMode(1152, 864, 8, 0, 0) != DD_OK)
		//if (m_pDirectDraw->SetDisplayMode(640, 480, 8, 0, 0) != DD_OK)
		//if (lpDD->SetDisplayMode(640, 480, 8) != DD_OK)
		{
			MessageBox("Could not set display mode to 640x480 256 color!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}
		*/
	}

	// Restore the surfaces
	if (DD_OK != m_pDDSPrimary->Restore())
		return FALSE;
	if (DD_OK != m_pDDSOffScreen->Restore())
		return FALSE;

	// Restore background images
	//if (DD_OK != map_master->m_pDDSurface->Restore()) return FALSE;

	//if (!RestoreDDSurfacesObjects()) return FALSE;

	// Create a DD palette based on the DIB's palette
	PALETTEENTRY pePalette[256];
	m_pDIB->GetPaletteEntries(pePalette);
	LPDIRECTDRAWPALETTE pDDPalette;
	if (m_pDirectDraw->CreatePalette(DDPCAPS_8BIT | DDPCAPS_ALLOW256, pePalette,
		&pDDPalette, NULL) != DD_OK)
	{
		MessageBox("Could not create palette!",
			"DirectDraw Error");
		CleanupDirectDraw();
		return FALSE;
	}

	// Attach the palette to the primary surface
	if (m_iBitsPerPixel == 8 && m_pDDSPrimary->SetPalette(pDDPalette) != DD_OK)
	{
		MessageBox("Could not attach the palette to the surface!",
			"DirectDraw Error");
		CleanupDirectDraw();
		return FALSE;
	}

	Image::RestoreAll();

	// Re-initialize the surfaces
	//return InitDDSurfaces( 0 );
	return 1;
}


#define FADE_STEPS 50 

BOOL
CMainFrame::FadeIn( Image *pImage, const int &iMSec, int iX, int iY ) {

 	// Create a DD palette based on the DIB's palette
	LPDIRECTDRAWPALETTE pDDPalette;
	int i, j;
	m_pDDSPrimary->GetPalette( &pDDPalette );

 	// Create a DD palette based on the DIB's palette
	PALETTEENTRY peBasePalette[256], pePalette[256];
	pImage->m_pDIB[0]->GetPaletteEntries( peBasePalette );

	// loop thru different palettes
	for (i=0; i<FADE_STEPS; i++) {
		for (j=0; j<256; j++) {
			if (j==242) {
				j = 242;
			}
			int iColor = (int) peBasePalette[j].peRed;
			iColor *= (i+1);
			iColor /= FADE_STEPS;
			pePalette[j].peRed = (BYTE) iColor;
			iColor = (int) peBasePalette[j].peGreen;
			iColor *= (i+1);
			iColor /= FADE_STEPS;
			pePalette[j].peGreen = (BYTE) iColor;
			iColor = (int) peBasePalette[j].peBlue;
			iColor *= (i+1);
			iColor /= FADE_STEPS;
			pePalette[j].peBlue = (BYTE) iColor;
			pePalette[j].peFlags = peBasePalette[j].peFlags;
		}

		if (pDDPalette != NULL)
			pDDPalette->SetEntries( 0, 0, 256, pePalette );

		if (i==0) {
			HRESULT hresult = m_pDDSPrimary->BltFast(iX, iY,
				pImage->m_pSurf[0].m_pDDSurface, CRect(0,0,640,480), 
				DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY);
		}
		if (!Sleep( iMSec / FADE_STEPS )) return FALSE;
	}

	return TRUE;
}

BOOL
CMainFrame::FadeOut( Image *pImage, const int &iMSec ) {
 	// Create a DD palette based on the DIB's palette
	PALETTEENTRY peBasePalette[256], pePalette[256];
	pImage->m_pDIB[0]->GetPaletteEntries( peBasePalette );

 	// Create a DD palette based on the DIB's palette
	LPDIRECTDRAWPALETTE pDDPalette;
	int i, j;
	m_pDDSPrimary->GetPalette( &pDDPalette );

	// loop thru different palettes
	for (i=0; i<FADE_STEPS; i++) {
		for (j=0; j<256; j++) {
			int iColor = (int) peBasePalette[j].peRed;
			iColor *= (FADE_STEPS-i-1);
			iColor /= FADE_STEPS;
			pePalette[j].peRed = (BYTE) iColor;
			iColor = (int) peBasePalette[j].peGreen;
			iColor *= (FADE_STEPS-i-1);
			iColor /= FADE_STEPS;
			pePalette[j].peGreen = (BYTE) iColor;
			iColor = (int) peBasePalette[j].peBlue;
			iColor *= (FADE_STEPS-i-1);
			iColor /= FADE_STEPS;
			pePalette[j].peBlue = (BYTE) iColor;
			pePalette[j].peFlags = peBasePalette[j].peFlags;
		}

		if (pDDPalette != NULL)
			pDDPalette->SetEntries( 0, 0, 256, pePalette );

		if (!Sleep( iMSec / FADE_STEPS )) return FALSE;
	}

	// Erase the background
	//EraseBackground();

	return TRUE;
}

HRESULT CMainFrame::EraseBackground() {
	// Erase the background
	DDBLTFX ddbltfx;
	ddbltfx.dwSize = sizeof(DDBLTFX);
	HRESULT hresult;
	ddbltfx.dwFillColor = GetColor( CBACKGROUNDBLACK );
	if ((hresult=m_pDDSPrimary->Blt(CRect(0,0,g_iScreenW,g_iScreenH), NULL, NULL, DDBLT_WAIT |
		DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			if ((hresult=m_pDDSPrimary->Blt(CRect(0,0,g_iScreenW,g_iScreenH), NULL, NULL, DDBLT_WAIT |
				DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {	
				MessageBox("Could not Erase the background! (nonfatal)", "DirectDraw Error");
			}
		}
	}

	return hresult;
}

int CMainFrame::Sleep( DWORD msec ) {
	// break down msec into 50 msec intervals
	DWORD msec_small = (DWORD) 10;
	int iNumMsec = msec / msec_small ;

	for (int i=0; i<iNumMsec; i++) {
		MSG Msg;
		if (PeekMessage( &Msg, GetSafeHwnd(), WM_KEYFIRST, WM_KEYLAST, PM_NOREMOVE )) {
			if (Msg.message == WM_KEYDOWN && 
				(Msg.wParam == WPARAM( ' ' ) || Msg.wParam == WPARAM( VK_ESCAPE ))) {
				// key was hit - return unseccessful
				return 0;
			}
		}
		::Sleep( msec_small );
	}

	// successful
	return 1;
}

RGB16 rgb32;
BOOL GetRGB32( LPDIRECTDRAWSURFACE pSurface )
{
    DDSURFACEDESC   ddsd;
    BYTE shiftcount;
    //get a surface despriction
    ddsd.dwSize = sizeof( ddsd );
	ddsd.dwFlags = DDSD_PIXELFORMAT;
    if (pSurface->GetSurfaceDesc ( &ddsd ) != DD_OK )
        return FALSE;
    //get red
    shiftcount = 0;
    while ( !(ddsd.ddpfPixelFormat.dwRBitMask & 1) )
    {
        ddsd.ddpfPixelFormat.dwRBitMask >>= 1;
        shiftcount++;
    }
    rgb32.depth.rgbRed = (BYTE) ddsd.ddpfPixelFormat.dwRBitMask;
    rgb32.Position.rgbRed = shiftcount;
    rgb32.Amount.rgbRed = (ddsd.ddpfPixelFormat.dwRBitMask
                                            == 0x1f) ? 3 : 2;
    rgb32.Amount2.rgbRed = (ddsd.ddpfPixelFormat.dwRBitMask
                                            == 0x1f) ? 0 : 1;
    //get green
    shiftcount = 0;
    while ( !(ddsd.ddpfPixelFormat.dwGBitMask & 1) )
    {
        ddsd.ddpfPixelFormat.dwGBitMask >>= 1;
        shiftcount++;
    }
    rgb32.depth.rgbGreen =(BYTE)ddsd.ddpfPixelFormat.dwGBitMask;
    rgb32.Position.rgbGreen = shiftcount;
    rgb32.Amount.rgbGreen = (ddsd.ddpfPixelFormat.dwGBitMask
                                            == 0x1f) ? 3 : 2;
    rgb32.Amount2.rgbGreen = (ddsd.ddpfPixelFormat.dwGBitMask
                                            == 0x1f) ? 0 : 1;
    //get Blue
    shiftcount = 0;
    while ( !(ddsd.ddpfPixelFormat.dwBBitMask & 1) )
    {
        ddsd.ddpfPixelFormat.dwBBitMask >>= 1;
        shiftcount++;
    }
    rgb32.depth.rgbBlue =(BYTE)ddsd.ddpfPixelFormat.dwBBitMask;
    rgb32.Position.rgbBlue = shiftcount;
    rgb32.Amount.rgbBlue = (ddsd.ddpfPixelFormat.dwBBitMask
                                            == 0x1f) ? 3 : 2;
    rgb32.Amount2.rgbBlue = (ddsd.ddpfPixelFormat.dwBBitMask
                                            == 0x1f) ? 0 : 1;
    return TRUE;
}//GetRBG16

LPDIRECTDRAW			lpDDTemp;
LPDIRECTDRAW2			lpDD2Temp;
LPDDSURFACEVERSION		m_pDD2SPrimaryTemp;
LPDIRECTDRAWSURFACE		m_pDDSPrimaryTemp;
LPDDSURFACEVERSION		m_pDDSOffScreenTemp;

int CMainFrame::SetScreenColor( const int &iBitCnt ) {

	if (screen_mode != EXCLUSIVE) return 0;

	// change screen mode
	if (iBitCnt==32) {
		// Set the cooperation level for the old DD object
		if (m_pDirectDraw->SetCooperativeLevel(GetSafeHwnd(), DDSCL_NORMAL) != DD_OK)
			//DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT ) != DD_OK)
		{
			MessageBox("Could not set cooperative level!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}

		m_pDD2SPrimaryTemp = m_pDDSPrimary;
		m_pDDSPrimaryTemp = m_pDDSPrimaryFlip;
		m_pDDSOffScreenTemp = m_pDDSOffScreen;
		lpDD2Temp = m_pDirectDraw;

		HRESULT hresult;
		if (SoftDrawCreate(&lpDDTemp) != DD_OK)
		{
			MessageBox("Could not create DirectDraw object!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}

		// Create an IDirectDraw2 interface. 
		if((hresult = lpDDTemp->QueryInterface(IID_IDirectDraw2, (LPVOID *)&m_pDirectDraw)) != S_OK) {
			MessageBox("Could not create DD2 interface!", "DirectDraw Error");
			DDSurfaceConvertError( hresult );
			CleanupDirectDraw();
			return FALSE; 
		}
 
		// Set the cooperation level for the DD object
		if (m_pDirectDraw->SetCooperativeLevel(GetSafeHwnd(),
			DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT ) != DD_OK)
		{
			MessageBox("Could not set cooperative level!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}

		TRACE("SetDisplayMode\n");
		if (m_pDirectDraw->SetDisplayMode(640, 480, iBitCnt, 0, 0) != DD_OK)
		{
			TRACE1("Could not set display mode to 640x480, %d-bit color!", iBitCnt);
			if (m_pDirectDraw->SetDisplayMode(640, 480, (iBitCnt==32) ? 16 : 32, 0, 0) != DD_OK)
			{
				//return FALSE;
			}
		}

		/*
		TRACE("SHOW WINDOW\n");
		ModifyStyle( WS_BORDER, 0 );
		ModifyStyle( WS_CAPTION, 0 );
		ModifyStyle( WS_THICKFRAME, 0 );
		if (screen_mode==EXCLUSIVE) 
			SetWindowPos( &wndTopMost, 0, 0, 640, 480, SWP_SHOWWINDOW );
		*/

		// Create the primary surface with 1 offscreen surface
		//ddsdDesc.dwFlags = DDSD_CAPS ;
		DDSURFACEDESC ddsdDesc;
		::ZeroMemory(&ddsdDesc, sizeof(ddsdDesc));
		ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
		ddsdDesc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
		//ddsdDesc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
		ddsdDesc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP
			| DDSCAPS_COMPLEX;
		ddsdDesc.dwBackBufferCount = 1;
		ddsdDesc.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
		ddsdDesc.ddpfPixelFormat.dwFlags = DDPF_RGB;
		ddsdDesc.ddpfPixelFormat.dwRGBBitCount = iBitCnt;
		TRACE("Create Primary Surface\n");
		//HRESULT hresult;
		if ((hresult=m_pDirectDraw->CreateSurface(&ddsdDesc, &m_pDDSPrimaryFlip, NULL))
			!= DD_OK)
		{
			if (lpDD2Temp->SetCooperativeLevel(GetSafeHwnd(),
				DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT ) != DD_OK)
			{
				MessageBox("Could not set cooperative level!", "DirectDraw Error");
				CleanupDirectDraw();
				return FALSE;
			}
			if (m_pDirectDraw->SetDisplayMode(640, 480, iBitCnt, 0, 0) != DD_OK)
			{
				MessageBox("Could not set display mode to 640x480, 16-bit color!", "DirectDraw Error");
				CleanupDirectDraw();
				return FALSE;
			}
			if ((hresult=m_pDirectDraw->CreateSurface(&ddsdDesc, &m_pDDSPrimaryFlip, NULL))	!= DD_OK) {
				DDSurfaceCreateError( hresult );
				MessageBox("Could not create the primary surface!",
					"DirectDraw Error");
				CleanupDirectDraw();
				return FALSE;
			}
		}

		// convert to updated surface type
		if((hresult = m_pDDSPrimaryFlip->QueryInterface( IID_IDDSurfaceVersion, 
			(LPVOID *)&m_pDDSPrimary)) != S_OK) {
			MessageBox("Could not convert primary surface!", "DirectDraw Error");
			DDSurfaceConvertError( hresult );
			CleanupDirectDraw();
			return FALSE;
		}

		// Get a pointer to the offscreen surface
		TRACE("GetAttachedSurface\n");
		if (GetBackBuffer(m_pDDSPrimary, &m_pDDSOffScreen) != DD_OK)
		{
			MessageBox("Could not obtain the offscreen surface!",
			"DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}

		if (m_pDDSOffScreen->IsLost() == DDERR_SURFACELOST) {
			m_pDDSOffScreen->Restore();
			TRACE("Lost Background Surface");
		}
		TRACE("Done Setting BitCnt\n");

		GetRGB32( m_pDDSPrimaryFlip );
		//lpSurfPrim = m_pDDSPrimaryFlip;
	} else if (iBitCnt==16) {

		// Set the cooperation level for the old DD object
		if (m_pDirectDraw->SetCooperativeLevel(GetSafeHwnd(), DDSCL_NORMAL) != DD_OK)
			//DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT ) != DD_OK)
		{
			MessageBox("Could not set cooperative level!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}

		m_pDDSPrimary->Release();
		m_pDDSOffScreen->Release();
		m_pDirectDraw->Release();

		m_pDirectDraw = lpDD2Temp;
		m_pDDSPrimary = m_pDD2SPrimaryTemp;
		m_pDDSPrimaryFlip = m_pDDSPrimaryTemp;
		m_pDDSOffScreen = m_pDDSOffScreenTemp;

		// Set the cooperation level for the DD object
		if (m_pDirectDraw->SetCooperativeLevel(GetSafeHwnd(),
			DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT ) != DD_OK)
		{
			MessageBox("Could not set cooperative level!", "DirectDraw Error");
			CleanupDirectDraw();
			return FALSE;
		}

		TRACE("SetDisplayMode\n");
		if (m_pDirectDraw->SetDisplayMode(g_iScreenW, g_iScreenH, iBitCnt, 0, 0) != DD_OK)
		{
			TRACE1("Could not set display mode to 640x480, %d-bit color!", iBitCnt);
			if (lpDD2Temp->SetDisplayMode(g_iScreenW, g_iScreenH, (iBitCnt==32) ? 16 : 32, 0, 0) != DD_OK)
			{
				//return FALSE;
			}
		}

	}


	return TRUE;
}

