// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"
#include "afxwin.h"
#include "DIBitmap.h"

#include "object.h"
#include "walls.h"
#include "players.h"
#include "map.h"
#include "mapcell.h"
#include "Missile.h"
#include "Sign.h"
#include "Traps.h"
#include "DDString.h"
#include "DDListBox.h"
#include "mapcell.h"
#include "colors.h"
#include "DIBPal.h"
#include "Money.h"
#include "Globals.h"
#include "Settings.h"
#include "Container.h"
#include "Inventory.h"
#include "LightSource.h"
#include "EquipWnd.h"
#include "SetupWnd.h"
#include "SoftDraw.h"
#include "FileIO.h"
#include "Missile.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


//#define HARD_DEBUG

//-----------------------------------------------------------------
// Protected Methods
//-----------------------------------------------------------------

void DDLockError( HRESULT &hResult ) {
	int iError;
	switch (hResult) {
	case DDERR_INVALIDOBJECT:
		iError = 0;
		break;
	case DDERR_INVALIDPARAMS:
		iError = 1;
		break;
	case DDERR_OUTOFMEMORY:
		iError = 2;
		break;
	case DDERR_SURFACEBUSY:
		iError = 3;
		break;
	case DDERR_SURFACELOST:
		iError = 4;
		break;
	case DDERR_WASSTILLDRAWING:
		iError = 5;
		break;
	default:
		iError = 6;
		break;
	}
	CString szMsg;
	szMsg.Format( "Lock Error is %d", iError );
	AfxMessageBox( szMsg );
}

void DDUnlockError( HRESULT &hResult ) {
	int iError;
	switch (hResult) {
	case DDERR_GENERIC:
		iError = 0;
		break;
	case DDERR_INVALIDOBJECT:
		iError = 1;
		break;
	case DDERR_INVALIDPARAMS:
		iError = 2;
		break;
	case DDERR_INVALIDRECT:
		iError = 3;
		break;
	case DDERR_NOTLOCKED:
		iError = 4;
		break;
	case DDERR_SURFACELOST:
		iError = 5;
		break;
	default:
		iError = 6;
		break;
	}
	CString szMsg;
	szMsg.Format( "Unlock Error is %d", iError );
	AfxMessageBox( szMsg );
}

BOOL Image::SetImageID( const int &id, const int &iStart, const int &dx, const int &iSurf ) {
	//TRACE( "SetImage ID\n" );
	if (m_iNumInUse==0) return TRUE;

	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	LPDIRECTDRAW2 pDirectDraw = pMainFrame->m_pDirectDraw;
	if (pMainFrame->m_iBitsPerPixel == 16) m_bRemapPalette = 0;

	CDC dcScreen;
	dcScreen.CreateCompatibleDC(NULL);

	// look for a matching DIB
	m_pSurf[ iSurf ].m_iDIB = id;
	int iFound = -1;
	for (int i=0; i<iSurf; i++) {
		if (m_pSurf[i].m_iDIB == m_pSurf[iSurf].m_iDIB) {
			iFound = i;
			i = iSurf; // to break out
		}
	}

	if (iFound > -1) { // found a matching DIB
		m_pSurf[ iSurf ].m_iWhichDIB = m_pSurf[ iFound ].m_iWhichDIB;
	} else { // create a new DIB and add it to the array
		CDIBitmap *pDIB = new CDIBitmap();
		pDIB->SetTransColorIndex( m_iTransColor );
		int iOK = pDIB->Create( &dcScreen, m_pSurf[ iSurf ].m_iDIB, AfxGetInstanceHandle(), m_bRemapPalette ); 
		if (!iOK) iOK = pDIB->m_iMissing;
		if ( pDIB == NULL || !iOK ) {
			CString msg;
			msg.Format("Low on Resources (%d).  Close some applications and try again.", id );
			AfxMessageBox( msg );
			PostQuitMessage( 0 );
			app_assert( FALSE /* Error creating DIBitmap */ );
			return FALSE;
		}

		/*
		CDIBitmap *test[100000];
		int i;
		for (i=0; i<5000; i++) {
			test[i] = new CDIBitmap();
			test[i]->SetTransColorIndex( m_iTransColor );
			int iOK = test[i]->Create( &dcScreen, m_pSurf[ iSurf ].m_iDIB, AfxGetInstanceHandle(), m_bRemapPalette ); 
			if ( test[i] == NULL || !iOK ) {
				CString msg;
				msg.Format("Low on Resources (%d).  Close some applications and try again.", id );
			}
			if (i%5000 == 0) {
				i = i;
			}
		}
		for (i=0; i<5000; i++) {
			delete test[i];
			if (i%5000 == 0) {
				i = i;
			}
		}
		*/

		int iWhich = m_pDIB.Add( pDIB );
		m_pSurf[ iSurf ].m_iWhichDIB = iWhich;
	}

	return SetImage( iStart, dx, iSurf );
};

BOOL Image::SetImageFile( CString &szFile, const int &iStart, const int &dx, const int &iSurf, int iDelX ){
	//TRACE( "SetImage FILE\n" );
	if (m_iNumInUse==0) return TRUE;

	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	LPDIRECTDRAW2 pDirectDraw = pMainFrame->m_pDirectDraw;
	if (pMainFrame->m_iBitsPerPixel == 16) m_bRemapPalette = 0;

	CDC dcScreen;
	dcScreen.CreateCompatibleDC(NULL);

	// look for a matching DIB
	m_pSurf[ iSurf ].m_szFileName = szFile;
	m_pSurf[ iSurf ].m_iFile = 1;
	int iFound = -1;
	for (int i=0; i<iSurf; i++) {
		if (m_pSurf[i].m_szFileName == m_pSurf[iSurf].m_szFileName) {
			iFound = i;
			i = iSurf; // to break out
		}
	}

	if (iFound > -1) { // found a matching DIB
		m_pSurf[ iSurf ].m_iWhichDIB = m_pSurf[ iFound ].m_iWhichDIB;
	} else { // create a new DIB and add it to the array
		CDIBitmap *pDIB = new CDIBitmap();
		pDIB->SetTransColorIndex( m_iTransColor );
		int iOK = pDIB->Create( &dcScreen, szFile, m_bRemapPalette);
		if ( pDIB == NULL || !iOK ) {
			CString msg;
			msg.Format("Low on Resources (%s).  Close some applications and try again.", szFile );
			AfxMessageBox( msg );
			PostQuitMessage( 0 );
			app_assert( FALSE /* Error creating DIBitmap */ );
			return FALSE;
		}

		int iWhich = m_pDIB.Add( pDIB );
		m_pSurf[ iSurf ].m_iWhichDIB = iWhich;
	}

	return SetImage( iStart, dx, iSurf, iDelX );
}


BOOL Image::SetImage( const int &iStart, const int &dx, const int &iSurf, int iDelX ) {
	//TRACE( "SetImage" );

	/*
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	LPDDSURFACEVERSION pCheckSurf = pMainFrame->m_pDDSOffScreen;
	if (pCheckSurf->IsLost() == DDERR_SURFACELOST) { // restore surface and try again
		TRACE("Lost Background Surface");
		pCheckSurf->Restore();
	}
	*/
	//app_assert( m_pDIB != NULL );
	CDIBitmap *pDIB = m_pDIB[ m_pSurf[ iSurf ].m_iWhichDIB ];
	if (pDIB->m_iMissing) return 0;

	if (width == -1) {
		width = pDIB->GetWidth() / dx;
	}
	if (height == -1) {
		height = pDIB->GetHeight();
	}
	app_assert( (iStart + dx) * width * image_numx <= pDIB->GetWidth() );
	app_assert( height * image_numy <= pDIB->GetHeight() );

	int iFile = iSurf;
	for (int i=iSurf; iFile< dx+iSurf; i+=iDelX, iFile++) {
		//app_assert( iStart+i-iSurf == 0 ); // temporary
		m_pSurf[ i ].m_iStartX = iStart+iFile-iSurf;
		m_pSurf[ i ].m_szFileName = m_pSurf[ iSurf ].m_szFileName;
		m_pSurf[ i ].m_iDIB = m_pSurf[ iSurf ].m_iDIB;
		m_pSurf[ i ].m_iWhichDIB = m_pSurf[ iSurf ].m_iWhichDIB;
		m_iWhichSurf = i;

		if (MakeSurface( width*image_numx, height*image_numy ) != TRUE) {
			app_assert( FALSE /*Error creating surface*/ );
			return FALSE;
		}

		// now copy the relevant images
		/*
		HRESULT hResult;
		DDSURFACEDESC ddsdDesc;
		ddsdDesc.dwSize = sizeof(DDSURFACEDESC);

		if ((hResult=m_pSurf[ m_iWhichSurf ].m_pDDSurface->Lock( NULL, &ddsdDesc, DDLOCK_WAIT, NULL)) != DD_OK) {
			DDLockError( hResult );
			return FALSE;
		}
		m_pDIB->Blit((BYTE*)ddsdDesc.lpSurface,	ddsdDesc.lPitch, 
			(iStart+iFile-iSurf) * width, 0, width * image_numx, height*image_numy );
		if ((hResult = m_pSurf[ m_iWhichSurf ].m_pDDSurface->Unlock(NULL)) != DD_OK) {
			DDUnlockError( hResult );
			return FALSE;
		}
		*/
	}


	SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
	//TRACE(" -- Return from SetImage\n");
	return TRUE;
}

BOOL Image::Set( int w, int h, int hx, int hy, const UINT &id, int ix, int iy ) {
	//TRACE( "Image::Set\n" );
	//if (m_iNumInUse==0) return TRUE;
	m_iNumInUse = 1;

	SetSurfaceCnt( 1 );

	// set image size and ID
	width = w;
	height = h;
	m_pSurf[0].m_iDIB = id;
	m_id = id;
	// set image hotspot and number of frames in each direction
	hotx = hx;
	hoty = hy;
	image_numx = ix;
	image_numy = iy;
	if (m_rcObstacle != NULL) delete [] m_rcObstacle, m_rcObstacle = NULL;
	m_rcObstacle = new CRect [ image_numx * image_numy ];
	for (int i=0; i<image_numx * image_numy; i++) m_rcObstacle[ i ] = CRect( 0, 0, 0, 0);
	
	return Reset();
}

BOOL Image::Reset() {
	//TRACE( "Image::Reset()\n" );
	/*
	LPDDSURFACEVERSION pCheckSurf = pMainFrame->m_pDDSOffScreen;
	if (pCheckSurf->IsLost() == DDERR_SURFACELOST) { // restore surface and try again
		TRACE("Lost Background Surface");
		pCheckSurf->Restore();
	}
	*/

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->m_iBitsPerPixel == 16) m_bRemapPalette = 0;
	if (m_iNumInUse==0) return TRUE;

	CDC dcScreen;
	dcScreen.CreateCompatibleDC(NULL);

	CDIBitmap *pDIB = NULL;
	int iNew = 1;
	if (m_pDIB.GetSize() > 0) {
		pDIB = m_pDIB[0];
		iNew = 0;
	} 
	if (m_id != 0 && iNew) {
		// load the bitmap
		int iSurf = 0;
		pDIB = new CDIBitmap();
		pDIB->SetTransColorIndex( m_iTransColor );
		int iOK = pDIB->Create( &dcScreen, m_id, AfxGetInstanceHandle(), m_bRemapPalette ); 
		if (!iOK) iOK = pDIB->m_iMissing;
		if ( pDIB == NULL || !iOK ) {
			CString msg;
			msg.Format("Low on Resources (%d).  Close some applications and try again.", m_id );
			AfxMessageBox( msg );
			PostQuitMessage( 0 );
			app_assert( FALSE /* Error creating DIBitmap */ );
			return FALSE;
		}

		int iWhich = m_pDIB.Add( pDIB );
		m_pSurf[ iSurf ].m_iWhichDIB = iWhich;
	}

	// possibly shade the image
	//if (m_iTotShades != 0) m_pDIB[ iSurf ]->RemapToPalette( m_iDelShades, m_iTotShades );

	if (iNew) {
		if (MakeSurface( width*image_numx, height*image_numy ) != TRUE) {
			app_assert( FALSE /*Error creating surface*/ );
			return FALSE;
		}
	}

	return TRUE;
}



//Must run this proc to fill the RGB16 struct with the information needed to plot a pixel
// To call this, you must have rgb16 defined as a global (unless you want to modify this) variable
RGB16 rgb16;
BOOL GetRGB16 ( LPDIRECTDRAWSURFACE pSurface)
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
	rgb16.BitMask.rgbRed = (unsigned char) ddsd.ddpfPixelFormat.dwRBitMask;
    while ( !(ddsd.ddpfPixelFormat.dwRBitMask & 1) )
    {
        ddsd.ddpfPixelFormat.dwRBitMask >>= 1;
        shiftcount++;
    }
    rgb16.depth.rgbRed = (BYTE) ddsd.ddpfPixelFormat.dwRBitMask;
    rgb16.Position.rgbRed = shiftcount;
    rgb16.Amount.rgbRed = (ddsd.ddpfPixelFormat.dwRBitMask
                                            == 0x1f) ? 3 : 2;
    rgb16.Amount2.rgbRed = (ddsd.ddpfPixelFormat.dwRBitMask
                                            == 0x1f) ? 0 : 1;
    //get green
    shiftcount = 0;
 	rgb16.BitMask.rgbGreen = (unsigned char) ddsd.ddpfPixelFormat.dwGBitMask;
    while ( !(ddsd.ddpfPixelFormat.dwGBitMask & 1) )
    {
        ddsd.ddpfPixelFormat.dwGBitMask >>= 1;
        shiftcount++;
    }
    rgb16.depth.rgbGreen =(BYTE)ddsd.ddpfPixelFormat.dwGBitMask;
    rgb16.Position.rgbGreen = shiftcount;
    rgb16.Amount.rgbGreen = (ddsd.ddpfPixelFormat.dwGBitMask
                                            == 0x1f) ? 3 : 2;
    rgb16.Amount2.rgbGreen = (ddsd.ddpfPixelFormat.dwGBitMask
                                            == 0x1f) ? 0 : 1;
    //get Blue
    shiftcount = 0;
 	rgb16.BitMask.rgbBlue = (unsigned char) ddsd.ddpfPixelFormat.dwBBitMask;
    while ( !(ddsd.ddpfPixelFormat.dwBBitMask & 1) )
    {
        ddsd.ddpfPixelFormat.dwBBitMask >>= 1;
        shiftcount++;
    }
    rgb16.depth.rgbBlue =(BYTE)ddsd.ddpfPixelFormat.dwBBitMask;
    rgb16.Position.rgbBlue = shiftcount;
    rgb16.Amount.rgbBlue = (ddsd.ddpfPixelFormat.dwBBitMask
                                            == 0x1f) ? 3 : 2;
    rgb16.Amount2.rgbBlue = (ddsd.ddpfPixelFormat.dwBBitMask
                                            == 0x1f) ? 0 : 1;

    return TRUE;
}//GetRBG16


// Must have the surface locked, pass the surface description that gets returned from the lock call
void PlotPixel(int x, int y, int r, int g, int b, DDSURFACEDESC *ddsd)
{
	WORD Pixel;
	Pixel = (r << rgb16.Position.rgbRed)|
		   (g << rgb16.Position.rgbGreen)|
		   (b << rgb16.Position.rgbBlue);
	WORD *pixels = (WORD *)ddsd->lpSurface;
	DWORD pitch = ddsd->lPitch >> 1;
	pixels[y*pitch + x] = Pixel; 
}

//int s_iRed, s_iBlue, s_iGreen;

DWORD GetColor( const int &iPalIndex, CDIBitmap *pDIB ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return 0;
	if (pDIB == NULL) pDIB = pMainFrame->m_pPaletteDIB;
	if (pDIB == NULL) return 0;
	if (pMainFrame->m_iBitsPerPixel == 8)
		return iPalIndex;
	else if (pMainFrame->m_iBitsPerPixel == 16 && pDIB->m_pbiInfo != NULL) {
		if (pDIB->GetBitCount()==8) {
			RGBQUAD &rgb = pDIB->m_pbiInfo->bmiColors[ iPalIndex ];
			WORD iRed = /*s_iRed =*/ rgb.rgbRed >> rgb16.Amount.rgbRed;  
			WORD iGreen = /*s_iGreen =*/ rgb.rgbGreen >> rgb16.Amount.rgbGreen;  
			WORD iBlue = /*s_iBlue =*/ rgb.rgbBlue >> rgb16.Amount.rgbBlue;  
			iRed &= rgb16.depth.rgbRed;
			iGreen &= rgb16.depth.rgbGreen;
			iBlue &= rgb16.depth.rgbBlue;
			/*
			CString szMsg;
			szMsg.Format( "R %d, G %d, B %d", iRed, iGreen, iBlue );
			CDDString szStr2( szMsg, CGREY );
			szStr2.DrawString( CPoint( 0, 80) );
			*/
			WORD wPixel = (WORD) ((iRed << rgb16.Position.rgbRed)|
				   (iGreen << rgb16.Position.rgbGreen)|
				   (iBlue << rgb16.Position.rgbBlue)) & 0xFFFF;
			return (DWORD) wPixel;
		} else if (pDIB->GetBitCount() == 24) {
			DWORD dwPalIndex = iPalIndex & 0x00FFFFFF;

			DWORD iBlue = dwPalIndex;  iBlue = (iBlue >> 16) & 0xFF;
			DWORD iGreen = dwPalIndex;  iGreen = (iGreen >> 8) & 0xFF;
			DWORD iRed = dwPalIndex & 0xFF;  
			iRed = iRed >> rgb16.Amount.rgbRed;  
			iGreen = iGreen >> rgb16.Amount.rgbGreen;  
			iBlue = iBlue >> rgb16.Amount.rgbBlue;  
			iRed &= rgb16.depth.rgbRed;
			iGreen &= rgb16.depth.rgbGreen;
			iBlue &= rgb16.depth.rgbBlue;
			/*
			CString szMsg;
			szMsg.Format( "R %d, G %d, B %d", iRed, iGreen, iBlue );
			CDDString szStr2( szMsg, CGREY );
			szStr2.DrawString( CPoint( 0, 80) );
			*/
			WORD wPixel = (WORD) (((iRed << rgb16.Position.rgbRed) & rgb16.BitMask.rgbRed)|
				   ((iGreen << rgb16.Position.rgbGreen)& rgb16.BitMask.rgbGreen)|
				   ((iBlue << rgb16.Position.rgbBlue)& rgb16.BitMask.rgbBlue)) & 0xFFFF;

			return (DWORD) wPixel;
		}
	}

	return 0;
}

DWORD GetColor( const int &iRed, const int &iGreen, const int &iBlue ) {
	WORD wRed = iRed >> rgb16.Amount.rgbRed;
	WORD wGreen = iGreen >> rgb16.Amount.rgbGreen;
	WORD wBlue = iBlue >> rgb16.Amount.rgbBlue;
	wRed &= rgb16.depth.rgbRed;
	wGreen &= rgb16.depth.rgbGreen;
	wBlue &= rgb16.depth.rgbBlue;
	WORD wPixel = (wRed << rgb16.Position.rgbRed)|
		   (wGreen << rgb16.Position.rgbGreen)|
		   (wBlue << rgb16.Position.rgbBlue);
	return wPixel;
}

void FetchColor( DWORD dwColor, int &iRed, int &iGreen, int &iBlue ) {
	iRed = dwColor >> rgb16.Position.rgbRed;
	iRed &= rgb16.depth.rgbRed;
	iRed <<= rgb16.Amount.rgbRed;

	iGreen = dwColor >> rgb16.Position.rgbGreen;
	iGreen &= rgb16.depth.rgbGreen;
	iGreen <<= rgb16.Amount.rgbGreen;

	iBlue = dwColor >> rgb16.Position.rgbBlue;
	iBlue &= rgb16.depth.rgbBlue;
	iBlue <<= rgb16.Amount.rgbBlue;
}

void GetRGB( RGBQUAD &rgb, const WORD &w ) {
	rgb.rgbRed = ( w & (rgb16.depth.rgbRed << rgb16.Position.rgbRed)) >> rgb16.Position.rgbRed;
	rgb.rgbGreen = ( w & (rgb16.depth.rgbGreen << rgb16.Position.rgbGreen)) >> rgb16.Position.rgbGreen;
	rgb.rgbBlue = ( w & (rgb16.depth.rgbBlue << rgb16.Position.rgbBlue)) >> rgb16.Position.rgbBlue;
}

int GetRedMax() {
	return rgb16.depth.rgbRed;
}

BOOL Image::DirectDrawInit() {
	//TRACE( "Image::DirectDrawInit()\n" );

	if (copy) return TRUE;

	if (m_iNumInUse==0) return TRUE;

	for (int i=0; i<m_iSurfaceCnt; i++) {

		if (m_pSurf[ i ].m_iWhichDIB == -1) continue;

		m_pSurf[i].m_szFileName;
		CDIBitmap *pDIB = m_pDIB[ m_pSurf[ i ].m_iWhichDIB ];
		if (pDIB->m_iMissing) continue;
		if (!pDIB->m_hBitmap) {
			CDC dcScreen;
			dcScreen.CreateCompatibleDC(NULL);
			int iOK;
			if (m_pSurf[ i ].m_iFile) {
				iOK = pDIB->Create( &dcScreen, m_pSurf[ i ].m_szFileName, m_bRemapPalette);
			} else {
				iOK = pDIB->Create( &dcScreen, m_pSurf[ i ].m_iDIB, AfxGetInstanceHandle(), m_bRemapPalette ); 
			}
			if (pDIB->m_iMissing) continue;
			if ( !iOK ) {
				CString msg;
				if (m_pSurf[i].m_iFile) 
					msg.Format("Low on Resources (%s).  Close some applications and try again.", m_pSurf[i].m_szFileName );
				else 
					msg.Format("Low on Resources (%d).  Close some applications and try again.", m_pSurf[ i ].m_iDIB );
				AfxMessageBox( msg );
				PostQuitMessage( 0 );
				return FALSE;
			}
		}

		// Initialize image
		DDSURFACEDESC ddsdDesc;
		ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
		ddsdDesc.dwFlags = DDSD_PIXELFORMAT;
		if (m_pSurf[ i ].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
			app_assert( FALSE );
			return FALSE;
		}

		// make sure bitmap size matches surface size
		//app_assert( pDIB->GetHeight() == height * image_numy ); 
		//TRACE3("gh %d, h %d, in %d\n", pDIB->GetHeight(), height, image_numy );
		//app_assert( pDIB->GetWidth() == width * image_numx );
		//TRACE3("gw %d, w %d, in %d\n", pDIB->GetWidth(), width, image_numy );
		//if (pDIB->GetWidth() != width * image_numx) continue;

		HRESULT hResult;

		// remap palette
		//if (m_iTotShades != 0) pDIB->RemapToPalette( i, m_iTotShades );
	
		if ((hResult=m_pSurf[ i ].m_pDDSurface->Lock( NULL, &ddsdDesc, DDLOCK_WAIT, NULL)) != DD_OK) {
			if ( hResult == DDERR_SURFACELOST ) {
				m_pSurf[ i ].m_pDDSurface->Restore();
				if ((hResult=m_pSurf[ i ].m_pDDSurface->Lock( NULL, &ddsdDesc, DDLOCK_WAIT, NULL)) != DD_OK) {
					DDLockError( hResult );
					return FALSE;
				}
			}
		}

		int nDestPitch = ddsdDesc.lPitch;
		int x = (m_pSurf[i].m_iStartX) * width;
		int y = 0;
		int nWidth = width * image_numx;
		int nHeight = height * image_numy; 

		if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
			BYTE *pDest	= (BYTE *) ddsdDesc.lpSurface;
			if (pDIB->m_pPalette && pDIB->m_pbiInfo && pDIB->m_pBits) {

				BYTE      byMap[256];

				if (m_pSurf[i].m_iLight < 100) {
					DWORD     dwColors = pDIB->GetNumColors();

					int &iTrans = pDIB->m_iTransColorIndex;

					for (int iCol = 0; iCol < (int) dwColors; iCol++) {
						RGBQUAD &rgb = pDIB->m_pbiInfo->bmiColors[iCol];
						if (iCol==iTrans) byMap[iCol] = iCol;
						else {
							int iRed = rgb.rgbRed;
							int iGreen = rgb.rgbGreen;
							int iBlue = rgb.rgbBlue;
							byMap[iCol] = pDIB->m_pPalette->GetNearestPaletteIndex(
								PALETTERGB( 
								(BYTE) ((iRed * m_pSurf[i].m_iLight) >> 6), 
								(BYTE) ((iGreen * m_pSurf[i].m_iLight) >> 6), 
								(BYTE) ((iBlue * m_pSurf[i].m_iLight) >> 6)
							)
							);
						}
						if (iCol != iTrans && byMap[iCol] == iTrans) byMap[iCol] = CBLACK; // make it dark
					}
				} else {
					for (int iCol=0; iCol < 256; iCol++) byMap[iCol] = iCol;
				}

				//*pBits = byMap[*pBits];
				const BYTE* pSource;
				int         nSourcePitch;

				if (pDIB->GetHeight() > 0)
				{
					pSource = pDIB->m_pBits + (pDIB->GetHeight() - y - 1) * pDIB->GetLineSize() + x;
					nSourcePitch = -pDIB->GetLineSize();
				}
				else
				{
					pSource = pDIB->m_pBits + y * pDIB->GetLineSize() + x;
					nSourcePitch = pDIB->GetLineSize();
				}


				for (; nHeight; --nHeight)
				{
					//::CopyMemory(pDest, pSource, nWidth);
					for (int j=0; j<nWidth; j++) {
						pDest[j] = byMap[ pSource[j] ];
					}
					pDest += nDestPitch;
					pSource += nSourcePitch;
				}

			} else {
		
				//pDIB->Blit((BYTE*)ddsdDesc.lpSurface,	ddsdDesc.lPitch, 
				//	0, 0, width*image_numx, height * image_numy);
			}
		} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
			WORD      byMap[256];

			DWORD     dwColors = pDIB->GetNumColors();
			int		  iBitCount = pDIB->GetBitCount();

			int &iTrans = pDIB->m_iTransColorIndex;

			if (iBitCount == 8) {
				for (int iCol = 0; iCol < (int) dwColors; iCol++) {
					RGBQUAD &rgb = pDIB->m_pbiInfo->bmiColors[iCol];
					if (iCol==iTrans) {
						byMap[iCol] = (WORD) GetColor( iCol, pDIB );
					} else {
						int iRed = rgb.rgbRed;  
						int iGreen = rgb.rgbGreen;  
						int iBlue = rgb.rgbBlue;  
						WORD wRed = (iRed * m_pSurf[i].m_iLight * rgb16.depth.rgbRed) >> 14;
						WORD wGreen = (iGreen * m_pSurf[i].m_iLight * rgb16.depth.rgbGreen) >> 14;
						WORD wBlue = (iBlue * m_pSurf[i].m_iLight * rgb16.depth.rgbBlue) >> 14;
						wRed &= rgb16.depth.rgbRed;
						wGreen &= rgb16.depth.rgbGreen;
						wBlue &= rgb16.depth.rgbBlue;
						byMap[iCol] = (wRed << rgb16.Position.rgbRed)|
							   (wGreen << rgb16.Position.rgbGreen)|
							   (wBlue << rgb16.Position.rgbBlue) & 0xFFFF;

						/*
							iRed = (iRed * m_pSurf[i].m_iLight * (int) rgb16.depth.rgbRed) >> 14;
							iGreen = (iGreen * m_pSurf[i].m_iLight * (int) rgb16.depth.rgbGreen) >> 14;
							iBlue = (iBlue * m_pSurf[i].m_iLight * (int) rgb16.depth.rgbBlue) >> 14;
						iRed &= rgb16.depth.rgbRed;
						iGreen &= rgb16.depth.rgbGreen;
						iBlue &= rgb16.depth.rgbBlue;
						byMap[iCol] = (WORD) ((iRed << rgb16.Position.rgbRed)|
							   (iGreen << rgb16.Position.rgbGreen)|
							   (iBlue << rgb16.Position.rgbBlue)) & 0xFFFF;
							   */
					}
				}

				const BYTE* pSource;
				int         nSourcePitch;
				nDestPitch = ddsdDesc.lPitch >> 1;
				WORD *pDest	= (WORD *) ddsdDesc.lpSurface;

				if (pDIB->GetHeight() > 0)
				{
					pSource = pDIB->m_pBits + (pDIB->GetHeight() - y - 1) * pDIB->GetLineSize() + x;
					nSourcePitch = -pDIB->GetLineSize();
				}
				else
				{
					pSource = pDIB->m_pBits + y * pDIB->GetLineSize() + x;
					nSourcePitch = pDIB->GetLineSize();
				}

				BYTE *m_pBits2 = NULL;
				if (i==0 && m_pBits == NULL) {
					m_pBits = new BYTE [ width * height / 8 + 1 ];
					ZeroMemory( m_pBits, width * height / 8 + 1 );
				}

				//int index2 = 0, index3 = 0, val = 0;
				for (; nHeight; --nHeight)
				{
					//::CopyMemory(pDest, pSource, nWidth);
					for (int j=0; j<nWidth; j++) {
						pDest[j] = byMap[ pSource[j] ];
					}
					pDest += nDestPitch;
					pSource += nSourcePitch;
				}

				nHeight = height;
				pDest	= (WORD *) ddsdDesc.lpSurface;
				if (i==0) {
					for (; nHeight; --nHeight)
					{
						//::CopyMemory(pDest, pSource, nWidth);
						for (int j=0; j<width; j++) {
							if (pDest[j] != iTrans) {
								int index = width * (height - nHeight) + j;
								m_pBits[index >> 3] |= m_Bits[ index % 8 ];
								//m_pBits[index / 8] |= m_Bits[ index % 8 ];
								//m_pBits[index / 8] |= m_Bits[ 7 - index % 8 ];
							}
							/*
							if (j < width && nHeight < height+1) {
								index2++;
								if (pDest[j] != iTrans) (m_pBits[ index3 ])++;
								if (index2 == 8) {
									//m_pBits2[ index3 ] = val;
									//val = index2 = 0;
									index2 = 0;
									index3++;
								}
								else (m_pBits[ index3 ]) <<= 1;
							}
							*/
						}
						pDest += nDestPitch;
					}
				}
				//if (index2 < 8 && m_pBits2) (m_pBits[ index3 ]) <<= (7-index2);


				/*// check test
				int iTest = 1;
				for (int ii = 0; ii< width * height / 8 + 1; ii++) {
					if (m_pBits[ii] != m_pBits2[ii]) {
						TRACE("Ooops! %d %d %d\n", ii, m_pBits[ii], m_pBits2[ii] );
					}
				}
				if (m_pBits2) delete [] m_pBits2;
				*/
			} else if (iBitCount == 24) {
				const BYTE* pSource;
				int         nSourcePitch;
				nDestPitch = ddsdDesc.lPitch >> 1;
				WORD *pDest	= (WORD *) ddsdDesc.lpSurface;

				// need top-left corner for 2nd transparency
				BYTE * pBR;

				if (pDIB->GetHeight() > 0)
				{
					pSource = pDIB->m_pBits + (pDIB->GetHeight() - y - 1) * pDIB->GetLineSize() + x * 3;
					nSourcePitch = -pDIB->GetLineSize();
					pBR = pDIB->m_pBits + y * pDIB->GetLineSize() + x * 3;
				}
				else
				{
					pSource = pDIB->m_pBits + y * pDIB->GetLineSize() + x * 3;
					nSourcePitch = pDIB->GetLineSize();
					pBR = pDIB->m_pBits + (pDIB->GetHeight() - y - 1) * pDIB->GetLineSize() + x * 3;
				}

				int iBlue = pSource[0]; 
				int iGreen = pSource[1]; 
				int iRed = pSource[2]; 
				int iColorTL = (iBlue << 16) | (iGreen << 8) | iRed;
				//iBlue = pBR[0]; 
				//iGreen = pBR[1]; 
				//iRed = pBR[2]; 
				//int iColorBR = (iBlue << 16) | (iGreen << 8) | iRed;

				if (i==0 && m_pBits == NULL) {
					m_pBits = new BYTE [ width * height / 8 + 1];
					ZeroMemory( m_pBits, width * height / 8 + 1 );
				}
				int wRed, wGreen, wBlue, index;
				int iColor24 = 0, iColor24b=0, iColor24c = 0;
				for (; nHeight; --nHeight)
				{
					//::CopyMemory(pDest, pSource, nWidth);
					for (int j=0, k=0; j<nWidth; j++, k+=3) {
						memcpy( &iBlue, pSource + k, 1);
						memcpy( &iGreen, pSource + k + 1, 1);
						memcpy( &iRed, pSource + k + 2, 1);
						//iBlue = pSource[k]; 
						//iGreen = pSource[k+1]; 
						//iRed = pSource[k+2]; 
						/*
						iColor24 = (((iBlue << 16) & 0x00FF0000)
							| ((iGreen << 8) & 0x0000FF00)
							| (iRed & 0x000000FF)) & 0x00FFFFFF;
						iColor24 = (((iBlue << 16) & 0x00FF0000)
							| ((iGreen << 8) & 0x0000FF00)
							| (iRed & 0x000000FF));
							*/
						//int *pColor24 = (int *) &(pSource[k]);
						//int iColor24 = (*pColor24 & 0xFFFFFF00) >> 8;
						/*
						memcpy( (char *) (&iColor24b) + 2, pSource + k, 1);
						memcpy( (char *) (&iColor24b) + 1, pSource + k + 1, 1);
						memcpy( (char *) (&iColor24b), pSource + k + 2, 1);
						*/
						//iColor24b &= 0x00FFFFFF;
						iColor24c = (iBlue << 16) | (iGreen << 8) | iRed;
						/*
						if (i==0 && nHeight==height && k==0) 
							if (iColor24 != iColor24b || iColor24 != iColor24c) {
								TRACE("ic24 %d, ic24b %d, ic24c %d\n", iColor24, iColor24b, iColor24c);
								BYTE *pByte = (BYTE *) &iColor24;
								TRACE("iPre %d, iBlueb %d, iGreenb %d, iRedb %d\n", pByte[0], pByte[1], pByte[2], pByte[3] );
								pByte = (BYTE *) &iColor24b;
								TRACE("iPre %d, iBlueb %d, iGreenb %d, iRedb %d\n", pByte[0], pByte[1], pByte[2], pByte[3] );
							}
							*/
						//void *memcpy( void *dest, const void *src, size_t count );
						if (!m_iNoColorKey & (iColor24c == iColorTL)) {
							pDest[j] = pDIB->m_iTransColorIndex;
						}/*
						if ((iColor24 == iColorTL | iColor24 == iColorBR) & !m_iNoColorKey) {
							pDest[j] = pDIB->m_iTransColorIndex;
						}*/ else {
							wRed = (iRed * m_pSurf[i].m_iLight * rgb16.depth.rgbRed) >> 14;
							wGreen = (iGreen * m_pSurf[i].m_iLight * rgb16.depth.rgbGreen) >> 14;
							wBlue = (iBlue * m_pSurf[i].m_iLight * rgb16.depth.rgbBlue) >> 14;
							wRed &= rgb16.depth.rgbRed;
							wGreen &= rgb16.depth.rgbGreen;
							wBlue &= rgb16.depth.rgbBlue;
							pDest[j] = (wRed << rgb16.Position.rgbRed)|
								   (wGreen << rgb16.Position.rgbGreen)|
								   (wBlue << rgb16.Position.rgbBlue);
							if (i==0 && j < width && nHeight < height) {
								index = width * (height - nHeight) + j;
								//m_pBits[index / 8] |= m_Bits[ index % 8 ];
								m_pBits[index >> 3] |= m_Bits[ index % 8 ];
							}
						} 

					}
					pDest += nDestPitch;
					pSource += nSourcePitch;
				}

				/*
				// set transparent color
				int iTransColor = pDIB->GetTransColorIndex();
				int iRed = iTransColor; iRed >> 16;  iRed &= 0xFF;  iRed = (iRed * m_pSurf[i].m_iLight * rgb16.depth.rgbRed) >> 14;
				int iGreen = iTransColor; iGreen >> 8;  iGreen &= 0xFF;  iGreen = (iGreen * m_pSurf[i].m_iLight * rgb16.depth.rgbGreen) >> 14;
				int iBlue = iTransColor & 0xFF;  iBlue = (iBlue * m_pSurf[i].m_iLight * rgb16.depth.rgbBlue) >> 14;
				iTransColor = (iRed << rgb16.Position.rgbRed)|
					   (iGreen << rgb16.Position.rgbGreen)|
					   (iBlue << rgb16.Position.rgbBlue);
				*/

			}
		} else {
			return FALSE;
		}

		if ((hResult = m_pSurf[ i ].m_pDDSurface->Unlock(NULL)) != DD_OK) {
			if ( hResult == DDERR_SURFACELOST ) {
				m_pSurf[ i ].m_pDDSurface->Restore();
				if ((hResult = m_pSurf[ i ].m_pDDSurface->Unlock(NULL)) != DD_OK) {
					DDUnlockError( hResult );
					return FALSE;
				}
			}
		}

		// remaster: the bitmap's HD picture, if there is one: <its folder>\HD\<its
		// name>.png for a file (tools/hdsprites.py makes the characters'),
		// Images\HD\res\<resource ID>.png for a resource (tools/hdui.py)
		{
			CString szHD;
			if (m_pSurf[ i ].m_iFile) {
				szHD = m_pSurf[ i ].m_szFileName;
				const int iName = szHD.ReverseFind( '\\' ) + 1, iDot = szHD.ReverseFind( '.' );
				if (iDot > iName) szHD = szHD.Left( iName ) + "HD\\" + szHD.Mid( iName, iDot - iName ) + ".png";
				else szHD.Empty();
			} else {
				szHD.Format( "%sImages\\HD\\res\\%d.png", (LPCSTR) GetGameDir(), m_pSurf[ i ].m_iDIB );
				szHD = LangFile( szHD );  // translated pictures: Lang\<language>\Images\HD\res
			}
			const bool bHD = !szHD.IsEmpty() && ::GetFileAttributes( szHD ) != INVALID_FILE_ATTRIBUTES;
			static char szLog[MAX_PATH] = { 1 };  // HOMELAND_HDLOG=<file>: every picture looked up
			if (szLog[0] == 1 && !::GetEnvironmentVariableA( "HOMELAND_HDLOG", szLog, MAX_PATH )) szLog[0] = 0;
			if (szLog[0] && i == 0) {
				FILE *pLog = NULL;
				if (fopen_s( &pLog, szLog, "a" ) == 0) {
					fprintf( pLog, "%s %s %dx%d\n", bHD ? "HD" : "--",
						m_pSurf[ i ].m_iFile ? (LPCSTR) m_pSurf[ i ].m_szFileName : (LPCSTR) szHD, width, height );
					fclose( pLog );
				}
			}
			SoftDrawSetHiSource( m_pSurf[ i ].m_pDDSurface, bHD ? (LPCSTR) szHD : NULL, 2 * x, 2 * y,
				m_pSurf[ i ].m_iLight );
		}

		/*
			const BYTE* pSource;
			int         nSourcePitch;
			nHeight = height * image_numy;

			if (pDIB->GetHeight() > 0)
			{
				pSource = pDIB->m_pBits + (pDIB->GetHeight() - y - 1) * pDIB->GetLineSize() + x;
				nSourcePitch = -pDIB->GetLineSize();
			}
			else
			{
				pSource = pDIB->m_pBits + y * pDIB->GetLineSize() + x;
				nSourcePitch = pDIB->GetLineSize();
			}

			for (; nHeight; --nHeight)
			{
				//::CopyMemory(pDest, pSource, nWidth);
				for (int j=0; j<nWidth; j++) {
					RGBQUAD &rgb = pDIB->m_pbiInfo->bmiColors[ pSource[j] ];
					int iRed = rgb.rgbRed;  iRed = (iRed * m_pSurf[i].m_iLight * rgb16.depth.rgbRed) / 25600;
					int iGreen = rgb.rgbGreen;  iGreen = (iGreen * m_pSurf[i].m_iLight * rgb16.depth.rgbGreen) / 25600;
					int iBlue = rgb.rgbBlue;  iBlue = (iBlue * m_pSurf[i].m_iLight * rgb16.depth.rgbBlue) / 25600;
					WORD Pixel;
					Pixel = (iRed << rgb16.Position.rgbRed)|
						   (iGreen << rgb16.Position.rgbGreen)|
						   (iBlue << rgb16.Position.rgbBlue);
				}
				pSource += nSourcePitch;
			}

		*/
	}

	if ( m_iPersistent ) return TRUE;

	// free up the space
	for (i=0; i<m_iSurfaceCnt; i++) {  // skip 0, b/c its used all over the place

		if (m_pSurf[ i ].m_iWhichDIB == -1) continue;

		int iWhich = m_pSurf[ i ].m_iWhichDIB;
		//if (iWhich == 0 && m_iPersistent != -1 ) continue;

		CDIBitmap *pDIB = m_pDIB[ iWhich ];
		app_assert( pDIB != NULL );

		pDIB->FreeBitmap();
	}

	return TRUE;
}

void Image::CleanupDirectDraw() {
	if (m_pSurf) {
		for (int i=0; i<m_iSurfaceCnt; i++) {
			if (m_pSurf[ i ].m_pDDSurface != NULL) {
				// remove it from list
				if (!m_iOutline) {
					POSITION POS = m_Images.Find( m_pSurf[ i ].m_pDDSurface );
					if (POS != NULL) m_Images.RemoveAt( POS );
				}
				if (!copy) {
					int j;
					while (	j=m_pSurf[ i ].m_pDDSurface->Release() > 0) {
						TRACE1("COUNT %d\n", j );
					}
					while (	j=m_pSurf[ i ].m_pDDSurfOrig->Release() > 0) {
						TRACE1("COUNT %d\n", j );
					}
					//m_pSurf[ i ].m_pDDSurface->Release();
				}
				m_pSurf[ i ].m_pDDSurface = NULL;
			}
		}
		delete[] m_pSurf;
		m_pSurf = NULL;
	}
	for (int i=0; i<m_pDIB.GetSize(); i++) {
		if (m_pDIB[i] != NULL) delete m_pDIB[i];
	}
	m_pDIB.RemoveAll();
	m_pSurf = NULL;
	m_iTransColor = -1;
}

BOOL Image::Restore() {
	if (m_pSurf == NULL) return TRUE;

	int iIsLost = 0;
	for (int i=0; i<m_iSurfaceCnt; i++) {
		if (m_pSurf[ i ].m_pDDSurface != NULL) {
			if (m_pSurf[ i ].m_pDDSurface->IsLost() == DD_OK) continue;

			if (m_pSurf[ i ].m_pDDSurface->Restore() != DD_OK) 
				return FALSE;
			iIsLost = 1;
		}
	}
	if (iIsLost) DirectDrawInit();
	return TRUE;
}

void Image::RestoreAll() {
	POSITION POS = m_Images.GetHeadPosition();
	int i=0;
	while (POS != NULL) {
		Image *pImg = (Image *) m_Images.GetNext( POS );
		if (pImg->Restore() != TRUE) ;//TRACE1("Error Restoring Surface %d\n", i);
		//else TRACE1("OK Restoring Surface %d\n", i );
		i++;
	}
}


MapCellTerrain MapCell::image_array[MapCell::TOT_NUM] = { 
	MapCellTerrain( 1 ), // GRASS
	MapCellTerrain( 1 ), // DIRT
	MapCellTerrain( 1 ), // BRICK
	MapCellTerrain( 1 ), // WOOD
	MapCellTerrain( 1000 ), // WATER
	MapCellTerrain( 1 ), // LIGHT_FOREST
	MapCellTerrain( 1 ), // HEAVY_FOREST
	MapCellTerrain( 1000 ), // LIGHT_MOUNTAIN
	MapCellTerrain( 1000 ), // HEAVY_MOUNTAIN
	MapCellTerrain( 1 ), // SAND
	MapCellTerrain( 1 ), // ROCKY
	MapCellTerrain( 1 ), // CAVE
	MapCellTerrain( 1 ), // GRASS_ONLY
	MapCellTerrain( 1 ), // ICE
	MapCellTerrain( 1000 ), // ICE_MOUNTAIN
	MapCellTerrain( 1000 ), // SAND_MOUNTAIN
	MapCellTerrain( 1 ), // WATER_STORM
	MapCellTerrain( 1 ), // SPACE
	MapCellTerrain( 1 ), // FIRE
	MapCellTerrain( 1000 ), // LAVA
	MapCellTerrain( 1000 ), // FIRE_MOUNTAIN
	MapCellTerrain( 1 ), // CROPS
	MapCellTerrain( 1 ), // ROAD_NSWE
	MapCellTerrain( 1 ), // ROAD_NS
	MapCellTerrain( 1 ), // ROAD_WE
	MapCellTerrain( 1 ), // ROAD_SWE
	MapCellTerrain( 1 ), // ROAD_NWE
	MapCellTerrain( 1 ), // ROAD_NSW
	MapCellTerrain( 1 ), // ROAD_NSE
	MapCellTerrain( 1 ), // ROAD_SE
	MapCellTerrain( 1 ), // ROAD_NW
	MapCellTerrain( 1 ), // ROAD_NE
	MapCellTerrain( 1 ), // ROAD_SW
	MapCellTerrain( 1 ), // ROAD_S
	MapCellTerrain( 1 ), // ROAD_N
	MapCellTerrain( 1 ), // ROAD_E
	MapCellTerrain( 1 ), // ROAD_W
	MapCellTerrain( 1 ), // DROAD_NSWE
	MapCellTerrain( 1 ), // DROAD_NS
	MapCellTerrain( 1 ), // DROAD_WE
	MapCellTerrain( 1 ), // DROAD_SWE
	MapCellTerrain( 1 ), // DROAD_NWE
	MapCellTerrain( 1 ), // DROAD_NSW
	MapCellTerrain( 1 ), // DROAD_NSE
	MapCellTerrain( 1 ), // DROAD_SE
	MapCellTerrain( 1 ), // DROAD_NW
	MapCellTerrain( 1 ), // DROAD_NE
	MapCellTerrain( 1 ), // DROAD_SW
	MapCellTerrain( 1 ), // DROAD_S
	MapCellTerrain( 1 ), // DROAD_N
	MapCellTerrain( 1 ), // DROAD_E
	MapCellTerrain( 1 ) // DROAD_W
};


Image FrontWallBrick::m_DDObstacle;
Image SideWallBrick::m_DDObstacle;
Image PegBrick::m_DDImage[7][4];
Image PegBrick::m_DDObstacle;
Image TileBrick::m_DDImage;
Image FrontDoorBrick::m_DDImage[7];
Image FrontDoorBrick::m_DDTransparentImage[7];
Image FrontDoorBrick::m_DDObstacle;
Image SideDoorBrick::m_DDImage[7];
Image SideDoorBrick::m_DDTransparentImage[7];
Image SideDoorBrick::m_DDObstacle;

Image CDDString::AlphaBet;
	
void CMainFrame::InitDirectDrawVars() {
	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );

	TileBrick::m_DDImage.m_iNumInUse = 1;

	CDDString::AlphaBet.m_iNumInUse = 1;

}

void CMainFrame::DrawProgressBar( const int &iPercent, int iColor, CRect rcBar ) {
	if (m_pDDSPrimary == NULL) return;

	/*
	CRect rBorder( 120, 215, 520, 265 );
	CRect rInner( 125, 220, 515, 260 );
	double dProgress = double( 515 - 125 ) * double( iPercent ) * double( 0.01 );
	CRect rProgress( 125, 220, 125 + int(dProgress), 260 );
	*/
	CRect rInner( rcBar.left+3, rcBar.top+3, rcBar.right-3, rcBar.bottom-3 );
	double dProgress = double( rcBar.right - rcBar.left - 6 ) * double( iPercent ) * double( 0.01 );
	CRect rProgress( rcBar.left+3, rcBar.top+3, rcBar.left+3+ int(dProgress), rcBar.bottom-3 );

	// blit these three rectangles to the screen
	DDBLTFX ddbltfx;
	ddbltfx.dwSize = sizeof(DDBLTFX);

	ddbltfx.dwFillColor = GetColor( CCREAM );
	HRESULT hresult;
	if ((hresult=::GetPrimaryDDSurface()->Blt( rcBar, NULL, NULL, DDBLT_WAIT |
		DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			m_pDDSPrimary->Restore();
			if ((hresult=m_pDDSPrimary->Blt( rcBar, NULL, NULL, DDBLT_WAIT |
				DDBLT_COLORFILL, &ddbltfx)) != DD_OK) return;
		}
	}
	ddbltfx.dwFillColor = GetColor( CGREY );
	if (::GetPrimaryDDSurface()->Blt( rInner, NULL, NULL, DDBLT_WAIT |
		DDBLT_COLORFILL, &ddbltfx) != DD_OK)
		return;
	ddbltfx.dwFillColor = GetColor( iColor );
	if (::GetPrimaryDDSurface()->Blt( rProgress, NULL, NULL, DDBLT_WAIT |
		DDBLT_COLORFILL, &ddbltfx) != DD_OK)
		return;

}

BOOL Image::SetColorKey( int iColor ) {
	m_iTransColor = iColor;
	if (m_pDIB.GetSize() > 0 && m_pDIB[0] != NULL) m_pDIB[0]->SetTransColorIndex( iColor );

	return TRUE;
}

extern void SetDDBlack();
BOOL
CMainFrame::InitDirectDrawObjects()
{

	if (m_pSetupWnd != NULL) {
		if (m_pSetupWnd->GetUpdateRect( NULL )) m_pSetupWnd->RedrawWindow();
	}

	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );

	// Create a DC compatible with the screen
	CDC dcScreen;
	dcScreen.CreateCompatibleDC(NULL);

	SetDDBlack();  // set the statck background color black

#ifdef HARD_DEBUG
	AfxMessageBox("Made Thumbnail");
#endif
	//m_pBackgroundImage->SetColorKey( -2 );
	m_pBackgroundImage->m_iNoColorKey = 1;
	m_pBackgroundImage->m_iPersistent = -1;
	m_pBackgroundImage->UseSystemMemory();
	// room for the largest screen, which Options can switch to during the game
	m_pBackgroundImage->m_szMinSurface = CSize( SCREEN_MAX_W, SCREEN_MAX_H );
	if (!m_pBackgroundImage->Set( 640, 480, 0, 0, IDB_BACKGROUND, 1, 1 )) return FALSE;
	//if (!m_pPauseImage[0]->Set( 40, 40, 0, 0, IDB_PAUSE_IMAGE2, 1, 1 )) return FALSE;
	//if (!m_pPauseImage[1]->Set( 40, 40, 0, 0, IDB_PAUSE_IMAGE1, 1, 1 )) return FALSE;
	DrawProgressBar( 5, CRED ) ;

	Image &Grass = MapCell::image_array[MapCell::GRASS];
	Grass.SetSurfaceCnt( 32 );
	Grass.SetSize( 45, 14 );
	Grass.SetHotPoint( 0, 0 );
	Grass.m_iNumInUse = 1;
	Grass.m_iPersistent = -1;
	for (int i=0; i<32; i++) {
		Grass.SetShading( i, 32 );
		Grass.SetColorKey( 28 );  // set transparent color
		Grass.SetImageID( IDB_FLOOR_GRASS, 0, 1, i ); 
		DrawProgressBar( (10 - 5) * i / 32 + 5, CRED );
	}
	Grass.DirectDrawInit();

	//if (!MapCell::image_array[MapCell::GRASS].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	TRACE("COBBLE\n");
	Image &Cobble = MapCell::image_array[MapCell::BRICK];
	Cobble.SetSurfaceCnt( 32 );
	Cobble.SetSize( 45, 14 );
	Cobble.SetCells( 2, 1 );
	Cobble.SetHotPoint( 0, 0 );
	Cobble.m_iNumInUse = 1;
	Cobble.m_iPersistent = -1;
	for (i=0; i<32; i++) {
		Cobble.SetShading( i, 32 );
		Cobble.SetColorKey( 1 );  // set transparent color
		Cobble.SetImageID( IDB_FLOOR_COBBLE, 0, 1, i );
		DrawProgressBar( (15 - 10) * i / 32 + 10, CRED );
	}
	Cobble.DirectDrawInit();

	TRACE("DIRT\n");
	Image &Dirt = MapCell::image_array[MapCell::DIRT];
	Dirt.SetSurfaceCnt( 32 );
	Dirt.SetSize( 45, 14 );
	Dirt.SetHotPoint( 0, 0 );
	Dirt.m_iNumInUse = 1;
	Dirt.m_iPersistent = -1;
	for (i=0; i<32; i++) {
		Dirt.SetShading( i, 32 );
		Dirt.SetColorKey( 20 );  // set transparent color
		Dirt.SetImageID( IDB_FLOOR_DIRT, 0, 1, i );
		DrawProgressBar( (20 - 15) * i / 32 + 15, CRED );
	}
	Dirt.DirectDrawInit();

	TRACE("WOOD\n");
	Image &Wood = MapCell::image_array[MapCell::WOOD];
	Wood.SetSurfaceCnt( 32 );
	Wood.SetSize( 45, 14 );
	Wood.SetHotPoint( 0, 0 );
	Wood.m_iNumInUse = 1;
	Wood.m_iPersistent = -1;
	for (i=0; i<32; i++) {
		Wood.SetShading( i, 32 );
		Wood.SetColorKey( 0 );  // set transparent color
		Wood.SetImageID( IDB_FLOOR_WOOD, 0, 1, i );
		DrawProgressBar( (25 - 20) * i / 32 + 20, CRED );
	}
	Wood.DirectDrawInit();

	TRACE("WATER\n");
	Image &Water = MapCell::image_array[MapCell::WATER];
	Water.SetSurfaceCnt( 32 );
	Water.SetSize( 45, 14 );
	Water.SetHotPoint( 0, 0 );
	Water.m_iNumInUse = 1;
	Water.m_iPersistent = -1;
	for (i=0; i<32; i++) {
		Water.SetShading( i, 32 );
		Water.SetColorKey( 244 );  // set transparent color
		Water.SetImageID( IDB_FLOOR_WATER, 0, 1, i ); 
		DrawProgressBar( (27 - 25) * i / 32 + 27, CRED );
	}
	Water.DirectDrawInit();

	TRACE("ICE\n");
	Image &Ice = MapCell::image_array[MapCell::ICE];
	Ice.SetSurfaceCnt( 32 );
	Ice.SetSize( 45, 14 );
	Ice.SetHotPoint( 0, 0 );
	Ice.m_iNumInUse = 1;
	Ice.m_iPersistent = -1;
	for (i=0; i<32; i++) {
		Ice.SetShading( i, 32 );
		Ice.SetColorKey( 108 );  // set transparent color
		Ice.SetImageID( IDB_FLOOR_ICE, 0, 1, i ); 
		DrawProgressBar( (28 - 27) * i / 32 + 27, CRED );
	}
	Ice.DirectDrawInit();

	TRACE("SAND\n");
	Image &Sand = MapCell::image_array[MapCell::SAND];
	Sand.SetSurfaceCnt( 32 );
	Sand.SetSize( 45, 14 );
	Sand.SetHotPoint( 0, 0 );
	Sand.m_iNumInUse = 1;
	Sand.m_iPersistent = -1;
	for (i=0; i<32; i++) {
		Sand.SetShading( i, 32 );
		Sand.SetColorKey( 191 );  // set transparent color
		Sand.SetImageID( IDB_FLOOR_SAND, 0, 1, i ); 
		DrawProgressBar( (30 - 28) * i / 32 + 28, CRED );
	}
	Ice.DirectDrawInit();

	TRACE("FIRE\n");
	Image &Fire = MapCell::image_array[MapCell::LAVA];
	Fire.SetSurfaceCnt( 32 );
	Fire.SetSize( 45, 14 );
	Fire.SetHotPoint( 0, 0 );
	Fire.m_iNumInUse = 1;
	Fire.m_iPersistent = -1;
	for (i=0; i<32; i++) {
		Fire.SetShading( i, 32 );
		Fire.SetColorKey( 113 );  // set transparent color
		Fire.SetImageID( IDB_FLOOR_LAVA, 0, 1, i ); 
		DrawProgressBar( (30 - 28) * i / 32 + 28, CRED );
	}
	Fire.DirectDrawInit();

	TRACE("HARD LAVA\n");
	Image &HardLava = MapCell::image_array[MapCell::HARD_LAVA];
	HardLava.SetSurfaceCnt( 32 );
	HardLava.SetSize( 45, 14 );
	HardLava.SetHotPoint( 0, 0 );
	HardLava.m_iNumInUse = 1;
	HardLava.m_iPersistent = -1;
	for (i=0; i<32; i++) {
		HardLava.SetShading( i, 32 );
		HardLava.SetColorKey( 107 );  // set transparent color
		HardLava.SetImageID( IDB_FLOOR_LAVA_HARD, 0, 1, i ); 
		DrawProgressBar( (30 - 28) * i / 32 + 28, CRED );
	}
	HardLava.DirectDrawInit();

	TRACE("BLACK\n");
	Image &Black = MapCell::image_array[MapCell::CAVE];
	Black.SetSurfaceCnt( 1 );
	Black.SetSize( 45, 14 );
	Black.SetHotPoint( 0, 0 );
	Black.m_iNumInUse = 1;
	Black.m_iPersistent = -1;
	for (i=0; i<1; i++) {
		Black.SetShading( i, 1 );
		Black.SetColorKey( 22 );  // set transparent color
		Black.SetImageID( IDB_FLOOR_BLACK, 0, 1, i ); 
	}
	Ice.DirectDrawInit();

	TRACE("MapCell::\n");
	//if (!MapCell::image_array[MapCell::BRICK].Set( 270, 104, 1, 0, IDB_DIRT, 1, 1) ) return FALSE;
	//if (!MapCell::image_array[MapCell::WATER].Set( 270, 104, 1, 0, IDB_WATER, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::LIGHT_FOREST].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::HEAVY_FOREST].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::LIGHT_MOUNTAIN].Set( 270, 104, 1, 0, IDB_DIRT, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::HEAVY_MOUNTAIN].Set( 270, 104, 1, 0, IDB_DIRT, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROCKY].Set( 270, 104, 1, 0, IDB_DIRT, 1, 1) ) return FALSE;
	//if (!MapCell::image_array[MapCell::CAVE].Set( 270, 104, 1, 0, IDB_CAVE, 1, 1) ) return FALSE;
	//if (!MapCell::image_array[MapCell::WATER_STORM].Set( 270, 104, 1, 0, IDB_CAVE, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_NSWE].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_NS].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_WE].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_SWE].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_NWE].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_NSW].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_NSE].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_SE].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_NW].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_NE].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_SW].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_S].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_N].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_E].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;
	if (!MapCell::image_array[MapCell::ROAD_W].Set( 270, 104, 1, 0, IDB_GRASS, 1, 1) ) return FALSE;

	TRACE("Scenery\n");
	// throw the Tree images to MapMaster the First Time ONLY!!!!!
	for (i=0; i<6; i++) {
		if (map_master->Tree[i] != NULL) delete map_master->Tree[i];
		if (map_master->Mountain[i] != NULL) delete map_master->Mountain[i];
		if (map_master->DarkPatch[i] != NULL) delete map_master->DarkPatch[i];
		if (map_master->Rock[i] != NULL) delete map_master->Rock[i];
		if (map_master->pShrub[i] != NULL) delete map_master->pShrub[i];
	}
	map_master->Tree[0] = new LivePine();
	map_master->Tree[1] = new LivePineSmall();
	map_master->Tree[2] = new DeadPine();
	map_master->Tree[3] = new Shrub();
	for (i=0;i<4;i++) map_master->Tree[i]->moveable = 2; // cannot ever move background
	map_master->Mountain[0] = new BigMountain();
	map_master->Mountain[1] = new IceMountain();  
	//map_master->Mountain[1]->image->whichx = 1;
	map_master->Mountain[2] = new Rocks();  
	map_master->Mountain[3] = new Rocks2();  
	map_master->Mountain[4] = new SandMountain();  
	map_master->Mountain[5] = new FireMountain();  
	for (i=0;i<6;i++) map_master->Mountain[i]->moveable = 2; // cannot ever move background
	map_master->DarkPatch[0] = new DarkPatch();  
	map_master->DarkPatch[1] = new Flower();  
	map_master->DarkPatch[2] = new Flowers();  
	for (i=0;i<3;i++) map_master->DarkPatch[i]->moveable = 2; // cannot ever move background
	map_master->pShrub[0] = new Shrub( 4 );
	map_master->pShrub[1] = new Shrub( 1 );  
	map_master->pShrub[2] = new Shrub( 2 );  
	map_master->pShrub[3] = new Shrub( 3 );  
	map_master->pShrub[4] = new Shrub( 0 );  
	for (i=0;i<5;i++) map_master->pShrub[i]->moveable = 2; // cannot ever move background


	//if (!Dog::m_DDImage.Set( 52, 36, 26, 18, IDB_DOG_NEW, 
	//	7, 8) ) return FALSE;

	if (m_pSetupWnd != NULL) {
		if (m_pSetupWnd->GetUpdateRect( NULL )) m_pSetupWnd->RedrawWindow();
	}
	DrawProgressBar( 35, CRED ) ;


	// keep dummys of these around so that images aren't recreated every time stairs are taken
	TRACE("HumanMale...");
	m_pSavePlayers[0] = new Human();
	TRACE("Done\n");
	TRACE("HumanFemale...");
	DrawProgressBar( 60, CRED ) ;
	m_pSavePlayers[1] = new Human(); m_pSavePlayers[1]->SetGender( Player::FEMALE );
	TRACE("Done\n");
	TRACE("Dog...");
	DrawProgressBar( 70, CRED ) ;
	m_pSavePlayers[2] = new Dog();
	TRACE("Done\n");
	TRACE("FiredMissile...");
	DrawProgressBar( 70, CRED ) ;
	m_pFiredMissile = new FiredMissile();
	TRACE("Done\n");

#ifdef HARD_DEBUG
	AfxMessageBox("Made Creatures");
#endif
	DrawProgressBar( 80, CRED ) ;

	m_pPegs = new PegBrick[7];
	for (i=0; i<7; i++) {
		m_pPegs[i].SetMaterial( i );
	}

	TRACE("Walls\n");
	FrontWallBrick::m_DDObstacle.SetObstacle(1);
	FrontWallBrick::m_DDObstacle.set( 141, 95, 70, 85, IDB_FRONT_WALL_OB, 1, 2);
	DrawProgressBar( 85, CRED ) ;

	SideWallBrick::m_DDObstacle.SetObstacle(1);
	SideWallBrick::m_DDObstacle.set( 129, 180, 65, 128, IDB_SIDE_WALL_OB, 1, 2);
	DrawProgressBar( 87, CRED ) ;

	PegBrick::m_DDObstacle.SetObstacle(1);
	PegBrick::m_DDObstacle.set( 45, 95, 22, 85, IDB_PEG_OB, 1, 2);
	DrawProgressBar( 92, CRED ) ;

	FrontDoorBrick::m_DDObstacle.SetObstacle(1);
	FrontDoorBrick::m_DDObstacle.set( 141, 95, 70, 85, IDB_FRONT_DOOR_OB1, 3, 3);
	DrawProgressBar( 95, CRED ) ;

	SideDoorBrick::m_DDObstacle.SetObstacle(1);
	SideDoorBrick::m_DDObstacle.set( 129, 180, 65, 128, IDB_SIDE_DOOR_OB1, 3, 3);

	CInventory::MakeInventoryImages();
	CEquipWnd::MakeEquipWnd();
	LightSource::SetNormal();

	DrawProgressBar( 100, CRED ) ;


	if (!TileBrick::m_DDImage.Set( 130, 72, 129, 71, IDB_BRICK_TILE, 
		3, 1) ) return FALSE;
#ifdef HARD_DEBUG
	AfxMessageBox("Made Walls");
#endif

	return TRUE;
}

void
CMainFrame::CleanupDirectDrawObjects()
{
	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );

	// Cleanup the images
	if (map_master && map_master->m_pThumbnailMap) {
		map_master->m_pThumbnailMap->CleanupDirectDraw();
		map_master->m_pThumbnailMap = NULL;
	}
	m_pBackgroundImage->CleanupDirectDraw();

	// Cleanup the MapCell images
	for (int i=0; i<MapCell::TOT_NUM; i++) {
		MapCell::image_array[i].CleanupDirectDraw();
	}


	Object::m_DDImage.CleanupDirectDraw();

	Bed::m_DDImage.CleanupDirectDraw();
	BigMountain::m_DDImage.CleanupDirectDraw();
	BookCase::m_DDImage.CleanupDirectDraw();
	Book::m_DDImage[0].CleanupDirectDraw();
	Book::m_DDImage[1].CleanupDirectDraw();
	Chest::m_DDImage.CleanupDirectDraw();
	DeadPine::m_DDImage.CleanupDirectDraw();
	DeadPine::m_DDClearImage.CleanupDirectDraw();
	Gem::m_DDImage.CleanupDirectDraw();
	//Gold::m_DDImage.CleanupDirectDraw();
	Money::m_DDImage.CleanupDirectDraw();
	LivePine::m_DDImage.CleanupDirectDraw();
	LivePine::m_DDClearImage.CleanupDirectDraw();
	LivePineSmall::m_DDImage.CleanupDirectDraw();
	LivePineSmall::m_DDClearImage.CleanupDirectDraw();
	for (i=0; i<5; i++) {
		Shrub::m_DDImage[i].CleanupDirectDraw();
	}
	Sign::m_DDImage.CleanupDirectDraw();
	SnakeSkin::m_DDImage.CleanupDirectDraw();
	Table::m_DDImage.CleanupDirectDraw();
	Trash::m_DDImage.CleanupDirectDraw();

	MissileShooter::m_DDImage.CleanupDirectDraw();

	Missile::m_DDImage.CleanupDirectDraw();
	MagicMissile::m_DDImage.CleanupDirectDraw();


	for (i=0; i<7; i++) {
		for (int j=0; j<4; j++) 
			PegBrick::m_DDImage[i][j].CleanupDirectDraw();
		FrontDoorBrick::m_DDImage[i].CleanupDirectDraw();
		FrontDoorBrick::m_DDTransparentImage[i].CleanupDirectDraw();
		SideDoorBrick::m_DDImage[i].CleanupDirectDraw();
		SideDoorBrick::m_DDTransparentImage[i].CleanupDirectDraw();
	}
	TileBrick::m_DDImage.CleanupDirectDraw();
	Stairs::m_DDImage.CleanupDirectDraw();
	CDDString::AlphaBet.CleanupDirectDraw();

}

// The HUD art (IDB_BACKGROUND) is drawn for 640x480. On a larger logical
// screen the background surface is W x H or more (see m_szMinSurface): its 640x480
// corner holds the art as loaded, and this spreads it out so the HUD keeps
// to the screen's edges - borders and stone strips are repeated to fill the
// gaps and the middle, where the map goes, is left black. Call it again
// whenever the art is reloaded into the surface.
void
CMainFrame::ComposeHudBackground()
{
	const int dx = ScreenDX(), dy = ScreenDY();
	if (dx == 0 && dy == 0) return;

	LPDDSURFACEVERSION pBack = m_pBackgroundImage->m_pSurf[0].m_pDDSurface;
	if (pBack == NULL) return;

	// copy the art aside, since the pieces are taken from where they go
	DDSURFACEDESC ddsd;
	::ZeroMemory( &ddsd, sizeof(ddsd) );
	ddsd.dwSize = sizeof(ddsd);
	ddsd.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
	ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
	ddsd.dwWidth = 640;
	ddsd.dwHeight = 480;
	LPDIRECTDRAWSURFACE pOrig = NULL;
	LPDDSURFACEVERSION pArt = NULL;
	if (GetDD()->CreateSurface( &ddsd, &pOrig, NULL ) != DD_OK) return;
	if (pOrig->QueryInterface( IID_IDDSurfaceVersion, (LPVOID *) &pArt ) != S_OK) {
		pOrig->Release();
		return;
	}
	const DWORD dwFast = DDBLTFAST_NOCOLORKEY | DDBLTFAST_WAIT;
	CRect rcAll( 0, 0, 640, 480 );
	pArt->BltFast( 0, 0, pBack, &rcAll, dwFast );

	DDBLTFX fx;
	::ZeroMemory( &fx, sizeof(fx) );
	fx.dwSize = sizeof(fx);
	fx.dwFillColor = 0;
	pBack->Blt( NULL, NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx );

	// the art's rect l,t,r,b drawn with its corner at x,y
	auto put = [&]( int x, int y, int l, int t, int r, int b ) {
		CRect rc( l, t, r, b );
		pBack->BltFast( x, y, pArt, &rc, dwFast );
	};
	// the art's rect repeated across [x0,x1) at height y, or down [y0,y1) at x
	auto tileX = [&]( int x0, int x1, int y, int l, int t, int r, int b ) {
		for (int x = x0; x < x1; x += r - l) put( x, y, l, t, l + min( r - l, x1 - x ), b );
	};
	auto tileY = [&]( int y0, int y1, int x, int l, int t, int r, int b ) {
		for (int y = y0; y < y1; y += b - t) put( x, y, l, t, r, t + min( b - t, y1 - y ) );
	};

	// top and left borders of the map view
	put( 0, 0, 0, 0, 539, 3 );
	tileX( 539, 539 + dx, 0, 3, 0, 539, 3 );
	put( 0, 0, 0, 0, 3, 362 );
	tileY( 362, 362 + dy, 0, 0, 3, 3, 362 );

	// right column: inventory at the top, buttons at the bottom, granite between.
	// The art has granite only in thin strips, and repeating one shows as stripes,
	// so the gap gets the column's dark left edge and then 4x4 tiles taken at
	// random from the clean granite left of the inventory (x 541-546, y 5-354).
	// A local generator with a fixed seed keeps it the same on every compose and
	// leaves the game's rand() alone.
	put( 539 + dx, 0, 539, 0, 640, 259 );
	tileY( 259, 259 + dy, 539 + dx, 539, 5, 540, 355 );
	unsigned int seed = 12345;
	auto next = [&seed]( int n ) { seed = seed * 1103515245 + 12345; return (int) ((seed >> 16) % n); };
	for (int y = 259; y < 259 + dy; y += 4) {
		for (int x = 540; x < 640; x += 4) {
			const int l = 541 + next( 3 ), t = 5 + next( 346 );
			put( x + dx, y, l, t, l + min( 4, 640 - x ), t + min( 4, 259 + dy - y ) );
		}
	}
	put( 539 + dx, 259 + dy, 539, 259, 640, 362 );

	// bottom row: the players' panels at the ends, the info panel stretched between
	put( 0, 362 + dy, 0, 362, 320, 480 );
	tileX( 320, 320 + dx, 362 + dy, 240, 362, 400, 480 );
	put( 320 + dx, 362 + dy, 320, 362, 640, 480 );

	pArt->Release();
	pOrig->Release();
}

BOOL
CMainFrame::InitDDSurfacesObjects()
{
	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );

	DrawProgressBar( 10, CBLUE ) ;
	if (!map_master->m_pThumbnailMap->DirectDrawInit()) return FALSE;
	if (!m_pBackgroundImage->DirectDrawInit()) return FALSE;
	ComposeHudBackground();

	for (int i=0; i<MapCell::TOT_NUM; i++) {
		//if (i != MapCell::DIRT && i != MapCell::GRASS && i != MapCell::WATER )
			if ( !MapCell::image_array[i].DirectDrawInit() ) return FALSE;
	}

	for (i=0; i<7; i++) {
		for (int j=0; j<4; j++) 
			if (!PegBrick::m_DDImage[i][j].DirectDrawInit()) return FALSE;
		DrawProgressBar( 10+90/8*(i+1), CBLUE ) ;
	}
	if (!TileBrick::m_DDImage.DirectDrawInit()) return FALSE;
	if (!CDDString::AlphaBet.DirectDrawInit()) return FALSE;

	DrawProgressBar( 100, CBLUE ) ;
	SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );

	return TRUE;
}

BOOL
CMainFrame::RestoreDDSurfacesObjects()
{
	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );

	if (!map_master->m_pThumbnailMap->Restore()) return FALSE;
	if (!m_pBackgroundImage->Restore()) return FALSE;
	for (int i=0; i<MapCell::TOT_NUM; i++) 
		if (DD_OK != MapCell::image_array[i].m_pSurf[0].m_pDDSurface->Restore()) return FALSE;


	SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
	return TRUE;
}


void CMainFrame::RestartDirectDraw() {
	RestoreDDSurfaces();
	TRACE("RestoreDirectDraw\n");
}


