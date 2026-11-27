#include "stdafx.h"
#include "avisurface.h"
#include "Cinepak.h"
//#include "standartmacros.h"
#include "dderrmsg.h"
#include "Globals.h"
#include "MainFrm.h"
#include "Colors.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CAviSurface::CAviSurface(const char *lpszFilename,LPDIRECTDRAW2 lpDDraw,BOOL bLoop): 
	m_iInReadFrame( 0 ), m_lInCallback( 0 ), m_lpAviSurface( NULL )
{
	TRACE("CAviSurface::CAviSurface()\n");
	m_iReadFirstFrame = 0;
	AVIFileInit();  
	m_bLoop = bLoop;               
	m_lIndex = 0;
	m_lpAviSurface = 0;
	m_pasMovie = 0;
	ZeroMemory(&m_asiMovie,sizeof(m_asiMovie));
	m_lIndex = m_lFrames = 0;
	m_hicDecompressor = 0;
	m_pCinepak = NULL;
	m_lpInput=m_lpOutput = 0;
	if (AVIStreamOpenFromFile(&m_pasMovie, lpszFilename, streamtypeVIDEO, 0, OF_READ,NULL)) {
		AVIFileExit();
#ifdef _DEBUG
		afxDump << "File " << __FILE__ << " Line: " << __LINE__
			      << " unable to  open Avi-File" << lpszFilename <<"\n";
#endif
		throw "AVI-File not found";
	}
	m_dwColorKeyFlagFast = DDBLTFAST_NOCOLORKEY;
	m_dwColorKeyFlag = 0;
	if (!Init(lpDDraw))	{
		Close();
		throw "AVI Init failed";
	}
	InitializeCriticalSection(&m_csAccessBuffer);
	TRACE("Done CAviSurface::CAviSurface()\n");

}

CAviSurface::~CAviSurface()
{
	if (m_bRunning == -1) return;
	TRACE("CAviSurface::~CAviSurface()\n");
	Stop();
	m_bRunning = -1; // this is to catch some glitch on the NT
	// Stop() lets no new timer callback start; wait for one still running.
	while (m_lInCallback) ::Sleep(1);
	DeleteCriticalSection(&m_csAccessBuffer);
	Close();
	AVIFileExit();
}

int CAviSurface::IsRunning() 
{
	if (this != NULL)
		return m_bRunning == TRUE && m_lpAviSurface != NULL;
	else return 0;
}

#define DDSD_STANDARTINIT(a) ZeroMemory(&a,sizeof(a));a.dwSize=sizeof(a)

BOOL CAviSurface::Init(LPDIRECTDRAW2 lpDDraw)
{
	TRACE("CAviSurface::Init()\n");
	LONG lFmtLenght;
	DDSURFACEDESC ddsd;
	int ddrval;
	
	AVIStreamFormatSize(m_pasMovie,0,&lFmtLenght);
	//m_lpScrFmt = (LPBITMAPINFOHEADER)malloc(lFmtLenght);
	//m_lpb4hTargetFmt = (LPBITMAPV4HEADER)malloc(max(lFmtLenght,
	//	    sizeof(BITMAPV4HEADER)));
	m_lpScrFmt = new BITMAPINFOHEADER;;
	m_lpb4hTargetFmt = new BITMAPV4HEADER;
	ZeroMemory(m_lpb4hTargetFmt,sizeof(BITMAPV4HEADER));
	AVIStreamReadFormat(m_pasMovie,0,m_lpScrFmt,&lFmtLenght);
	m_lFrames = AVIStreamLength(m_pasMovie);
	AVIStreamInfo(m_pasMovie,&m_asiMovie,sizeof(AVISTREAMINFO));
	
	DDSD_STANDARTINIT(ddsd);
	ddsd.dwWidth = m_lpScrFmt->biWidth;
    ddsd.dwHeight  = m_lpScrFmt->biHeight;
	ddsd.dwFlags = DDSD_WIDTH|DDSD_HEIGHT|DDSD_CAPS;
    ddsd.ddsCaps.dwCaps = DDSCAPS_TEXTURE|DDSCAPS_SYSTEMMEMORY;
   
	LPDIRECTDRAWSURFACE  lpSurfAvi;
	ddrval = lpDDraw->CreateSurface(&ddsd, &lpSurfAvi, NULL);
	if (ddrval!=DD_OK) {
#ifdef _DEBUG
		afxDump << DDErrCodeToString(ddrval,__FILE__,__LINE__);
#endif
		return FALSE;
	}

	// convert to updated surface type
	ddrval = lpSurfAvi->QueryInterface( IID_IDDSurfaceVersion, (LPVOID *)&m_lpAviSurface);

	//ddrval=lpDDraw->CreateSurface(&ddsd,&m_lpAviSurface,0);
	 
	if (ddrval!=DD_OK) {
#ifdef _DEBUG
		afxDump << DDErrCodeToString(ddrval,__FILE__,__LINE__);
#endif
		return FALSE;
	}

	m_lpAviSurface->GetSurfaceDesc(&ddsd);

	memcpy(m_lpb4hTargetFmt,m_lpScrFmt,lFmtLenght);

	m_lpb4hTargetFmt->bV4Size = max(lFmtLenght,sizeof(BITMAPV4HEADER));
	m_lpb4hTargetFmt->bV4BitCount = (USHORT) ddsd.ddpfPixelFormat.dwRGBBitCount;
	int iBitCnt = m_iBitCntTgt = m_lpb4hTargetFmt->bV4BitCount;
	m_iBitCntSrc = m_lpScrFmt->biBitCount;
	// m_lpb4hTargetFmt->bV4BitCount = 24;
	m_lpb4hTargetFmt->bV4V4Compression = BI_BITFIELDS;
    if (m_lpb4hTargetFmt->bV4BitCount==24)
		 m_lpb4hTargetFmt->bV4V4Compression = BI_RGB;

    m_lpb4hTargetFmt->bV4ClrUsed = 0;
	m_lpb4hTargetFmt->bV4RedMask   = ddsd.ddpfPixelFormat.dwRBitMask;
    m_lpb4hTargetFmt->bV4GreenMask = ddsd.ddpfPixelFormat.dwGBitMask;
    m_lpb4hTargetFmt->bV4BlueMask  = ddsd.ddpfPixelFormat.dwBBitMask;
    m_lpb4hTargetFmt->bV4AlphaMask = ddsd.ddpfPixelFormat.dwRGBAlphaBitMask;
	m_lpb4hTargetFmt->bV4SizeImage = 
		   ((m_lpb4hTargetFmt->bV4Width +3)&0xFFFFFFFC) *
		     m_lpb4hTargetFmt->bV4Height *
			   (m_lpb4hTargetFmt->bV4BitCount>>3);
   
	m_lLength = m_lpScrFmt->biWidth *
		        m_lpScrFmt->biHeight *
				(m_lpScrFmt->biBitCount >> 3);

	if (m_asiMovie.dwSuggestedBufferSize)
		 m_lLength = (LONG)m_asiMovie.dwSuggestedBufferSize;
	
	/*
	typedef struct {
    DWORD        bV4Size;
    LONG         bV4Width;
    LONG         bV4Height;
    WORD         bV4Planes;
    WORD         bV4BitCount;
    DWORD        bV4V4Compression;
    DWORD        bV4SizeImage;
    LONG         bV4XPelsPerMeter;
    LONG         bV4YPelsPerMeter;
    DWORD        bV4ClrUsed;
    DWORD        bV4ClrImportant;
    DWORD        bV4RedMask;
    DWORD        bV4GreenMask;
    DWORD        bV4BlueMask;
    DWORD        bV4AlphaMask;
    DWORD        bV4CSType;
    CIEXYZTRIPLE bV4Endpoints;
    DWORD        bV4GammaRed;
    DWORD        bV4GammaGreen;
    DWORD        bV4GammaBlue;
	} BITMAPV4HEADER, FAR *LPBITMAPV4HEADER, *PBITMAPV4HEADER; 

  typedef struct tagBITMAPINFOHEADER{ // bmih 
   DWORD  biSize; 
   LONG   biWidth; 
   LONG   biHeight; 
   WORD   biPlanes; 
   WORD   biBitCount 
   DWORD  biCompression; 
   DWORD  biSizeImage; 
   LONG   biXPelsPerMeter; 
   LONG   biYPelsPerMeter; 
   DWORD  biClrUsed; 
   DWORD  biClrImportant; 
} BITMAPINFOHEADER; 
	*/

	/*
	ICINFO icInfo;
	BOOL bGetIcInfo = TRUE;
	int iNum = 0;
	while (bGetIcInfo) {
		bGetIcInfo = ICInfo( 0, iNum, &icInfo); 	
		CString szName( (LPCWSTR) &(icInfo.szName) );
		CString szDesc( (LPCWSTR) &(icInfo.szDescription) );
		TRACE2( "%s %s", szName, szDesc );
		iNum++;
	}
	*/
	
	TRACE("CAviSurface::Init() - DecompressOpen\n");
	// Windows has the VfW Cinepak codec only for 32-bit programs: decode those
	// movies (all of the game's) with our own decoder on every platform.
	if (m_lpScrFmt->biCompression == mmioFOURCC('c','v','i','d'))
		m_pCinepak = new CinepakDecoder;
	else
	m_hicDecompressor = ICDecompressOpen(ICTYPE_VIDEO,
		      m_asiMovie.fccHandler,m_lpScrFmt, 
			        (LPBITMAPINFOHEADER)m_lpb4hTargetFmt);

	TRACE1("CAviSurface::Init() - DecompressOpen Done %d\n", (m_hicDecompressor != 0));
	if (m_hicDecompressor == 0) {
		/*
		COMPVARS compvars;
		ZeroMemory( &compvars, sizeof(compvars));
		compvars.cbSize = sizeof(compvars);
		BOOL bChoose = ICCompressorChoose( ((CWnd *) GetMainFrame())->m_hWnd, ICMF_CHOOSE_ALLCOMPRESSORS, m_lpScrFmt,
			NULL, &compvars, "Choose an AVI Decompressor" );
		if (bChoose) {
			m_hicDecompressor = compvars.hic;
		}
		*/
	}

	//m_lpInput = (BYTE *)calloc(m_lLength,1);
	m_lpInput = new BYTE [ m_lLength ];
	ZeroMemory(m_lpInput,m_lLength);
	//m_lpOutput = (BYTE *)calloc(m_lpb4hTargetFmt->bV4SizeImage,1);
	m_lpOutput = new BYTE [ m_lpb4hTargetFmt->bV4SizeImage ];
	ZeroMemory(m_lpOutput,m_lpb4hTargetFmt->bV4SizeImage);
	
	if (!m_hicDecompressor && !m_pCinepak)	{
#ifdef _DEBUG
		afxDump << "File: " << __FILE__ << "Line: " << 
			__LINE__ <<": Unable to create decompressor\n";
#endif
		//return FALSE;
	}

	m_lLinePitch = m_lpb4hTargetFmt->bV4Width *
		     		   (m_lpb4hTargetFmt->bV4BitCount>>3);
	//m_lLinePitch = m_lpScrFmt->biWidth *
	//	     		   (m_lpScrFmt->biBitCount>>3);
	if (m_hicDecompressor)
		ICDecompressBegin(m_hicDecompressor,m_lpScrFmt,
		          (LPBITMAPINFOHEADER)m_lpb4hTargetFmt);
    m_dwFps = m_asiMovie.dwRate/m_asiMovie.dwScale;

#define FRAME_TO_SEC 1000
	m_iTimeTick = (FRAME_TO_SEC*m_asiMovie.dwScale + 
		              (m_asiMovie.dwRate>>1)) /m_asiMovie.dwRate;

	TRACE1("m_asiMove.dwScale %d\n", m_asiMovie.dwScale);
	TRACE1("m_asiMove.dwRate %d\n", m_asiMovie.dwRate);
	TRACE1("m_iTimeTick %d\n", m_iTimeTick);

	m_rcSrc.left= 0;
	m_rcSrc.top = 0;
	m_rcSrc.right = m_lpb4hTargetFmt->bV4Width;
	m_rcSrc.bottom = m_lpb4hTargetFmt->bV4Height;

	TRACE("CAviSurface::Init() - Done\n");

	return TRUE;
}

void CAviSurface::Close()
{
	if (m_hicDecompressor)	{
	  ICDecompressEnd(m_hicDecompressor);
	  ICClose(m_hicDecompressor);
	}
	delete m_pCinepak;
	m_pCinepak = NULL;
	if (m_lpAviSurface)
       m_lpAviSurface->Release();
	m_lpAviSurface = NULL;
	//if (m_lpScrFmt)       free(m_lpScrFmt);
	//if (m_lpb4hTargetFmt) free(m_lpb4hTargetFmt);
	if (m_lpScrFmt)       delete m_lpScrFmt;
	if (m_lpb4hTargetFmt) delete m_lpb4hTargetFmt;
	//if (m_lpInput)        free(m_lpInput);
	//if (m_lpOutput)       free(m_lpOutput);
	if (m_lpInput)        delete [] m_lpInput;
	if (m_lpOutput)       delete [] m_lpOutput;
	AVIStreamRelease(m_pasMovie);
}

HRESULT CAviSurface::GetNextFrame()
{
	if (m_iInReadFrame) {
		TRACE("Read Frame busy with last frame\n");
		return 0;
	}
	if (m_lpAviSurface == NULL) return 0;

	if (!m_bRunning) {
		return 0;
	}
	m_lIndex++;
	if (m_lIndex==m_lFrames) {
		if (m_bLoop)
			m_lIndex = 0;
		else {
			// kill it
			Stop();
			if (m_lpAviSurface)
			   m_lpAviSurface->Release();
			m_lpAviSurface = NULL;
			return 1;
		}
	}
	ReadFrame(m_lIndex);

	GetMainFrame()->UpdateFrame();
	return 1; 
}

HRESULT CAviSurface::BlitTo(int x,int y,LPDIRECTDRAWSURFACE2 lpddsTarget)
{ 
	HRESULT ddrval;
	if ((ddrval = DrawBuffer(lpddsTarget))!=DD_OK)
		return ddrval;
	//ddrval = lpddsTarget->BltFast(x,y,m_lpAviSurface,&m_rcSrc,
	//	                     m_dwColorKeyFlagFast|DDBLTFAST_WAIT);
	if (ddrval!=DD_OK) {
#ifdef _DEBUG
		afxDump << DDErrCodeToString(ddrval,__FILE__,__LINE__);
#endif
	}
	return ddrval;
}


HRESULT CAviSurface::StretchBlitTo(RECT *rcTarget,LPDIRECTDRAWSURFACE2 lpddsTarget)
{
	HRESULT ddrval;
	if ((ddrval = DrawBuffer(lpddsTarget))!=DD_OK)
		return ddrval;
    return  lpddsTarget->Blt(rcTarget,m_lpAviSurface,&m_rcSrc,
		      m_dwColorKeyFlag|DDBLT_WAIT,NULL);
}

void CALLBACK GetFrameTimeProc(UINT, UINT, DWORD_PTR dwAviSurface, DWORD_PTR, DWORD_PTR)
{
	CAviSurface *pAvi = (CAviSurface *)dwAviSurface;
	InterlockedIncrement(&pAvi->m_lInCallback);
	pAvi->GetNextFrame();
	InterlockedDecrement(&pAvi->m_lInCallback);
}

BOOL CAviSurface::Start()
{
	m_iTimerID = timeSetEvent(m_iTimeTick,5,GetFrameTimeProc, (DWORD_PTR)this,TIME_PERIODIC|TIME_KILL_SYNCHRONOUS);
	m_bRunning = (m_iTimerID!=0);
	CAviSurface::ReadFrame(0);
	return m_bRunning;
}

BOOL CAviSurface::Stop()
{
	m_bRunning=FALSE;
	timeKillEvent(m_iTimerID);
	return TRUE;
}

extern RGB16 rgb32;

HRESULT CAviSurface::DrawBuffer(LPDIRECTDRAWSURFACE2 lpddsTarget)
{
	if (!m_iReadFirstFrame) return 0;

	DDSURFACEDESC ddsd;
	HRESULT ddrval;
	ddsd.dwSize = sizeof(ddsd);
	/*
	TRACE3("Blue Pos %d, depth %d, Amt %d\n", rgb16.Position.rgbBlue, rgb16.depth.rgbBlue, rgb16.Amount.rgbBlue );
	TRACE3("Red Pos %d, depth %d, Amt %d\n", rgb16.Position.rgbRed, rgb16.depth.rgbRed, rgb16.Amount.rgbRed );
	TRACE3("Green Pos %d, depth %d, Amt %d\n", rgb16.Position.rgbGreen, rgb16.depth.rgbGreen, rgb16.Amount.rgbGreen );
	*/
	
	ddrval = lpddsTarget->Lock(NULL, &ddsd, DDLOCK_WAIT, NULL);
	/*
	if (ddrval == DD_OK) {
		ddrval = lpddsTarget->Unlock(NULL);
				int nSrcPitch = m_lLinePitch >> 1;
				LPWORD lpbSRC = (LPWORD) m_lpOutput +  nSrcPitch * (m_lpb4hTargetFmt->bV4Height-1); 
				//LPWORD lpDest =(LPWORD)ddsd.lpSurface;
				int nDestPitch = ddsd.lPitch >> 1;
				for(int y=0; y<(int)m_lpb4hTargetFmt->bV4Height;y++ ) {
					//memcpy(lpDest, lpbSRC, m_lLinePitch);
					for (int j=0, k=0; j < nDestPitch; j++, k++) {
						WORD iColor = lpbSRC[k];
						WORD iBlue = iColor;  iBlue = iBlue >> 0;  iBlue &= 31;
						WORD iGreen = iColor;  iGreen = iGreen >> 5;  iGreen &= 31;
						WORD iRed = iColor;  iRed = iRed >> 10;  iRed &= 31;
						iRed = iRed << 3;  
						iGreen = iGreen << 3;  
						iBlue = iBlue << 3;  
						iRed = iRed >> rgb16.Amount.rgbRed;  
						iGreen = iGreen >> rgb16.Amount.rgbGreen;  
						iBlue = iBlue >> rgb16.Amount.rgbBlue;  
						WORD Dest = (WORD) ((iRed << rgb16.Position.rgbRed)|
						   (iGreen << rgb16.Position.rgbGreen)|
						   (iBlue << rgb16.Position.rgbBlue));
						//lpDest[j] = iColor;
					}
					//lpDest += nDestPitch;
					lpbSRC -= nSrcPitch;
				}
		return 0;
	}
	*/

	if( ddrval == DD_OK ) {
		EnterCriticalSection(&m_csAccessBuffer);
		if (m_iBitCntTgt == 32) {
			LPBYTE lpbSRC = m_lpOutput +  m_lLinePitch * (m_lpb4hTargetFmt->bV4Height-1); 
			LPDWORD lpDest =(LPDWORD)ddsd.lpSurface;
			int nDestPitch = ddsd.lPitch >> 2;
			for(int y=0; y<(int)m_lpb4hTargetFmt->bV4Height;y++ ) {
				//memcpy(lpDest, lpbSRC, m_lLinePitch);
				for (int j=0, k=0; j < nDestPitch; j++, k+=3) {
					DWORD iBlue = lpbSRC[k]; 
					DWORD iGreen = lpbSRC[k+1];//lpbSRC[k+1]; 
					DWORD iRed = lpbSRC[k+2];//lpbSRC[k+2]; 
					lpDest[j] = (iBlue << rgb32.Position.rgbBlue) | 
						(iGreen << rgb32.Position.rgbGreen) | 
						(iRed << rgb32.Position.rgbRed) ;
				}
				lpDest += nDestPitch;
				lpbSRC -= m_lLinePitch;
			}
		} else {
			if (m_iBitCntSrc == 16 || 1) {
				LPBYTE lpSource = m_lpOutput + m_lLinePitch * (m_lpb4hTargetFmt->bV4Height - 1);
				LPBYTE lpDest = (LPBYTE) ddsd.lpSurface;

				for(int i = 0; i < (int) m_lpb4hTargetFmt->bV4Height; i++)
				{
					memcpy(lpDest, lpSource, m_lLinePitch);
					lpDest += ddsd.lPitch;
					lpSource -= m_lLinePitch;
				}
/*
				int nSrcPitch = m_lLinePitch >> 1;
				LPWORD lpbSRC = (LPWORD) m_lpOutput +  nSrcPitch * (m_lpb4hTargetFmt->bV4Height-1); 
				LPWORD lpDest =(LPWORD)ddsd.lpSurface;
				int nDestPitch = ddsd.lPitch >> 1;
				for(int y=0; y<(int)m_lpb4hTargetFmt->bV4Height;y++ ) {
					//memcpy(lpDest, lpbSRC, m_lLinePitch);
					for (int j=0, k=0; j < nDestPitch; j++, k++) {
						WORD iColor = lpbSRC[k];
						WORD iBlue = iColor;  iBlue = iBlue >> 0;  iBlue &= 31;
						WORD iGreen = iColor;  iGreen = iGreen >> 5;  iGreen &= 31;
						WORD iRed = iColor;  iRed = iRed >> 10;  iRed &= 31;
						iRed = iRed << 3;  
						iGreen = iGreen << 3;  
						iBlue = iBlue << 3;  
						iRed = iRed >> rgb16.Amount.rgbRed;  
						iGreen = iGreen >> rgb16.Amount.rgbGreen;  
						iBlue = iBlue >> rgb16.Amount.rgbBlue;  
						lpDest[j] = (WORD) ((iRed << rgb16.Position.rgbRed)|
						   (iGreen << rgb16.Position.rgbGreen)|
						   (iBlue << rgb16.Position.rgbBlue));
						//lpDest[j] = iColor;
					}
					lpDest += nDestPitch;
					lpbSRC -= nSrcPitch;
				}
				*/
			} /*else {
				LPBYTE lpbSRC = m_lpOutput +  m_lLinePitch * (m_lpb4hTargetFmt->bV4Height-1); 
				LPWORD lpDest =(LPWORD)ddsd.lpSurface;
				int nDestPitch = ddsd.lPitch >> 1;
				for(int y=0; y<(int)m_lpb4hTargetFmt->bV4Height;y++ ) {
					//memcpy(lpDest, lpbSRC, m_lLinePitch);
					for (int j=0, k=0; j < nDestPitch; j++, k+=3) {
						DWORD iBlue = lpbSRC[k]; 
						DWORD iGreen = lpbSRC[k+1];//lpbSRC[k+1]; 
						DWORD iRed = lpbSRC[k+2];//lpbSRC[k+2]; 
						iRed = iRed >> rgb16.Amount.rgbRed;  
						iGreen = iGreen >> rgb16.Amount.rgbGreen;  
						iBlue = iBlue >> rgb16.Amount.rgbBlue;  
						lpDest[j] = (WORD) ((iRed << rgb16.Position.rgbRed)|
						   (iGreen << rgb16.Position.rgbGreen)|
						   (iBlue << rgb16.Position.rgbBlue));
					}
					lpDest += nDestPitch;
					lpbSRC -= m_lLinePitch;
				}
			}*/
		}
		ddrval = lpddsTarget->Unlock(NULL);
		LeaveCriticalSection(&m_csAccessBuffer);
	}

 	return ddrval;
}

HRESULT CAviSurface::ReadFrame(LONG iFrame)
{
	if (m_iInReadFrame) {
		TRACE("Read Frame busy with last frame\n");
		return 0;
	}

	m_iInReadFrame = 1;
	if (!m_bRunning) 
		return 0;
	if (iFrame<m_lFrames) {
	  LONG lBytes = 0;
	  int err = AVIStreamRead(m_pasMovie, iFrame, 1, m_lpInput, m_lLength, &lBytes, NULL);
	  if (err) {
		  if (err == AVIERR_BUFFERTOOSMALL) {
			  AfxMessageBox("Buffer Too Small");
		  } else if (err == AVIERR_MEMORY ) {
			  AfxMessageBox("Memory");
		  } else if (err == AVIERR_FILEREAD) {
			  AfxMessageBox("FileRead");
		  }
	  }
	  EnterCriticalSection(&m_csAccessBuffer);	
	  if (m_pCinepak) {
		  m_pCinepak->Decode(m_lpInput, err ? 0 : lBytes, m_lpScrFmt->biWidth, m_lpScrFmt->biHeight);
		  m_pCinepak->Convert(m_lpOutput, *m_lpb4hTargetFmt);
	  } else if (m_hicDecompressor) {
		  DWORD dwErr = ICDecompress(m_hicDecompressor, 0, m_lpScrFmt, m_lpInput, 
			  (LPBITMAPINFOHEADER)m_lpb4hTargetFmt, m_lpOutput);
		  if (dwErr != ICERR_OK) {
			  dwErr = dwErr;
		  }
	  }
	  else
		  memcpy(m_lpOutput,m_lpInput, m_lLength );
	  LeaveCriticalSection(&m_csAccessBuffer);
	}
	m_iReadFirstFrame = 1;
	m_iInReadFrame = 0;
	return DD_OK;
}

HRESULT CAviSurface::SetColorKey(DWORD dwColorKey)
{
	DDCOLORKEY ddck;
	ddck.dwColorSpaceLowValue = dwColorKey;
	ddck.dwColorSpaceHighValue = dwColorKey;
	m_dwColorKeyFlagFast = DDBLTFAST_SRCCOLORKEY;
	m_dwColorKeyFlag = DDBLT_KEYSRC;
	return m_lpAviSurface->SetColorKey(DDCKEY_SRCBLT,&ddck);
}

CAviSurfaceWithSound::CAviSurfaceWithSound(const char *lpszFilename,
			      LPDIRECTDRAW2 lpDDraw,LPDIRECTSOUND lpDS,BOOL bLoop)
		:CAviSurface(lpszFilename,lpDDraw,bLoop)
{
	ZeroMemory(&m_pasSound,sizeof(m_pasSound));

	m_lpSoundScrFmt = 0;
	m_lpdsbTon =0;
	
	if (AVIStreamOpenFromFile(&m_pasSound,lpszFilename,streamtypeAUDIO,
		0,OF_READ,NULL)) {
	    AVIFileExit();
#ifdef _DEBUG
		afxDump << "File " << __FILE__ << "Line: " << __LINE__
			      << " Unable to open Soundstream in Avi-File" << 
				    lpszFilename << "\n";
#endif
		throw "Soundstream in AVI-File not found";
	}
	m_iSoundFramesAhead = 0;

	if (!InitSound(lpDS)) {
		throw "InitSound failed for AVI-File";
	}
}

CAviSurfaceWithSound::~CAviSurfaceWithSound() 
{
	CloseSound();
}

// The sound is the clock. GetFrameSound keeps the streaming buffer half a second
// ahead of the play cursor, and GetNextFrame shows the frame the sound has reached.
// The April code wrote one frame's worth of sound per timer tick, sized from the
// integer frame rate: for Intro.avi (23.976 fps, 8-bit stereo) each chunk had an
// odd byte count, which swapped the stereo channels every other frame, and the
// 42 ms timer drifted from both the sound and the video.
HRESULT CAviSurfaceWithSound::GetFrameSound()
{
	DWORD dwPlay, dwWrite;
	HRESULT dsrval = m_lpdsbTon->GetCurrentPosition( &dwPlay, &dwWrite );
	if (dsrval != DS_OK)
		return dsrval;
	m_llPlayed += (dwPlay + m_dwBufferBytes - m_dwLastPlay) % m_dwBufferBytes;
	m_dwLastPlay = dwPlay;

	const DWORD dwAlign = m_lpSoundScrFmt->nBlockAlign;
	if (m_llWritten < m_llPlayed) {
		// Underrun: skip the sound that was missed, so it stays in step with the video.
		m_lSoundRead += (LONG)((m_llPlayed - m_llWritten) / dwAlign);
		m_llWritten = m_llPlayed;
	}
	LONGLONG llFill = m_dwBufferBytes / 2 - (m_llWritten - m_llPlayed);
	llFill -= llFill % dwAlign;
	if (llFill <= 0)
		return DS_OK;
	const DWORD dwFill = (DWORD)llFill;

	BYTE *pData[2];
	DWORD dwSize[2];
	dsrval = m_lpdsbTon->Lock( (DWORD)(m_llWritten % m_dwBufferBytes), dwFill,
		(LPVOID *)&pData[0], &dwSize[0], (LPVOID *)&pData[1], &dwSize[1], 0 );
	if (dsrval != DS_OK)
		return dsrval;
	const BYTE silence = m_lpSoundScrFmt->wBitsPerSample == 8 ? 0x80 : 0;
	for (int i = 0; i < 2; i++) {
		if (pData[i] == NULL)
			continue;
		LONG lBytes = 0;
		if (AVIStreamRead( m_pasSound, m_lSoundRead, dwSize[i] / dwAlign, pData[i], dwSize[i], &lBytes, NULL ) != 0)
			lBytes = 0;
		memset( pData[i] + lBytes, silence, dwSize[i] - lBytes );   // past the end of the stream
		m_lSoundRead += dwSize[i] / dwAlign;
	}
	m_llWritten += dwFill;
	return m_lpdsbTon->Unlock( pData[0], dwSize[0], pData[1], dwSize[1] );
}

void CAviSurfaceWithSound::RewindSound()
{
	m_lpdsbTon->SetCurrentPosition( 0 );
	m_dwLastPlay = 0;
	m_llPlayed = m_llWritten = 0;
	m_lSoundRead = AVIStreamStart( m_pasSound );
	GetFrameSound();
}

HRESULT CAviSurfaceWithSound::ReadFrame(LONG iFrame)
{
	if (iFrame - m_iSoundFramesAhead < 0)
		return 0;
	return CAviSurface::ReadFrame(iFrame - m_iSoundFramesAhead);
}

HRESULT CAviSurfaceWithSound::GetNextFrame()
{
	if (m_iInReadFrame) {
		TRACE("Read Frame busy with last frame\n");
		return 0;
	}
	if (m_lpAviSurface == NULL) return 0;

	if (!m_bRunning) {
		return 0;
	}
	GetFrameSound();
	LONG lFrame = (LONG)(m_llPlayed * m_asiMovie.dwRate /
		((LONGLONG)m_lpSoundScrFmt->nAvgBytesPerSec * m_asiMovie.dwScale));
	if (lFrame <= m_lIndex)
		return 1;   // the sound has not reached the next frame yet
	if (lFrame >= m_lFrames) {
		timeKillEvent(m_iTimerID);
		m_lpdsbTon->Stop();

		if (m_bLoop) {
		  m_lIndex = 0;
		  RewindSound();
		  m_lpdsbTon->Play(0,0,DSBPLAY_LOOPING);
		  m_iTimerID = timeSetEvent(m_iTimeTick,5,GetFrameTimeProc,
			                                 (DWORD_PTR)this,TIME_PERIODIC|TIME_KILL_SYNCHRONOUS);
		  ReadFrame(m_lIndex);
		  GetMainFrame()->UpdateFrame();
		  return 1;
		}
		// kill it
		if (m_lpAviSurface) m_lpAviSurface->Release();
		m_lpAviSurface = NULL;
		return 1;
	}
	// Decode every frame up to the one to show: the codec's frames are deltas.
	while (m_lIndex < lFrame)
		ReadFrame(++m_lIndex);

	GetMainFrame()->UpdateFrame();
	return 1;
}

BOOL CAviSurfaceWithSound::InitSound(LPDIRECTSOUND lpDS)
{
	LONG lFmtLenght;
	DSBUFFERDESC dsbd;

	AVIStreamFormatSize(m_pasSound,0,&lFmtLenght);
	m_lpSoundScrFmt = (WAVEFORMATEX *)new BYTE [ max( lFmtLenght, (LONG)sizeof(WAVEFORMATEX) ) ]();

	AVIStreamReadFormat(m_pasSound,0,m_lpSoundScrFmt,&lFmtLenght);

	AVIStreamInfo(m_pasSound,&m_asiSound,sizeof(AVISTREAMINFO));

	// One second of sound, in whole sample frames.
	m_dwBufferBytes = m_lpSoundScrFmt->nAvgBytesPerSec;
	m_dwBufferBytes -= m_dwBufferBytes % m_lpSoundScrFmt->nBlockAlign;

	dsbd.dwSize = sizeof(dsbd);
	dsbd.dwFlags = DSBCAPS_GETCURRENTPOSITION2;
	dsbd.dwBufferBytes = m_dwBufferBytes;
	dsbd.dwReserved = 0;
	dsbd.lpwfxFormat = m_lpSoundScrFmt;
	m_lpdsbTon = 0;
	if (lpDS->CreateSoundBuffer(&dsbd,&m_lpdsbTon,NULL)!=DS_OK) {
		CloseSound();
		return FALSE;
	}
	return TRUE;
}

void CAviSurfaceWithSound::CloseSound()
{
	if (m_lpdsbTon)
	   m_lpdsbTon->Release();
	m_lpdsbTon = NULL;
	delete [] (BYTE *)m_lpSoundScrFmt;
	m_lpSoundScrFmt = NULL;
	if (m_pasSound)
		AVIStreamRelease( m_pasSound );
	m_pasSound = NULL;
}

BOOL CAviSurfaceWithSound::Start()
{
	RewindSound();
	if (!CAviSurface::Start())
		return FALSE;
	m_iSoundFramesAhead = m_asiSound.dwInitialFrames/m_asiSound.dwScale;
	return (m_lpdsbTon->Play(0,0,DSBPLAY_LOOPING)==DS_OK);
}

BOOL CAviSurfaceWithSound::Stop()
{
	m_lpdsbTon->Stop();
	return CAviSurface::Stop();
}

