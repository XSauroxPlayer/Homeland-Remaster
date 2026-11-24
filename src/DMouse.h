#ifndef _DINPUT_H_
#define _DINPUT_H_

#define DIRECTINPUT_VERSION 0x0300      /* Remain DX3-compatible */
#include <dinput.h>

#define LPARAM(a,b) (DWORD(DWORD(DWORD(a) << 16) + b ))

/****************************************************************************
 *
 *      Private messages
 *
 *      WM_SYNCACQUIRE forces us to re-synchronize our acquisition
 *      with the world.
 *
 ****************************************************************************/

#define WM_SYNCACQUIRE      (WM_USER + 0)

class Image;

class CDInputError {
public:
	int m_iAcquireInputLost;
	int m_iAcquireInvalidParam;
	int m_iAcquireFalse;
	int m_iAcquireOtherAppHasPrio;
	int m_iAcquireOther;
	int m_iAcquireTot;
	void AcquireError( const HRESULT &hr );
	void AcquireClear();

	int m_iGetDDInputLost;
	int m_iGetDDInvalidParam;
	int m_iGetDDNotAcquired;
	int m_iGetDDNotBuffered;
	int m_iGetDDNotInitialized;
	int m_iGetDDBufferOverflow;
	int m_iGetDDOther;
	int m_iGetDDTot;
	void GetDDError( const HRESULT &hr );
	void GetDDClear();
};


class CDMouse {
public:
	CDMouse( Image ** );
	~CDMouse();

	CDInputError	m_Error;
	LPDIRECTINPUT          m_pdi;
	LPDIRECTINPUTDEVICE    m_pMouse;

	HANDLE                 m_hevtMouse;
	int	m_iMouseAcquired;

	BOOL       m_bActive;                   /* Am I the active window? */

	int        m_xPos, m_xLimit; 
	int        m_yPos, m_yLimit;  
	CPoint		m_ptLast;
	CRect		m_rcScreen, m_rcPlayScreen;

	int        m_dxFuzz;                    /* Leftover x-fuzz from scaling */
	int        m_dyFuzz;                    /* Leftover y-fuzz from scaling */
	int        m_iSensitivity;              /* Mouse sensitivity */

	int        m_bShowCursor;           /* Should the cursor be shown? */
	int			m_iBufferSize;
	int			m_iRClickNum;
	int			m_iHotX, m_iHotY;		/* Offsets when doing temp cursor */

	DWORD m_dwLastLeftClick, m_dwLastRightClick;
	BOOL DIInit(const HINSTANCE &hinst, const HWND &hwnd);
	void UpdateCursorPosition(int dx, int dy);
	void SyncAcquire(int iShowMouse = 0);
	void OnMouseInput();
	void Release();
	void Start();

	CRect m_rcOld, m_rcCurrent, m_rcSrc; // need to store previous image
	Image *m_pImage, **m_pMainImages;
	Image *m_pOldImage, *m_pPrimaryImage, *m_pOffscreenImage, *m_pTmp2Image;
	Image *m_pMainImage;  // for storage of main image while items get moved around
	int m_bTempCursor;
	void SetTempCursor( Image *pImage, int iHotX = 0, int iHotY = 0 );
	void SetCursor( Image *pImage );
	void UnsetTempCursor();
	void DrawOld( int iWhich = 1);
	void CopyScreen( const CRect &rcIntersect );
	void DrawToScreen();
	void DrawFlipped();
	void DrawAfterFlipped();
	int m_iFlipping;
	int m_iFlipWhenDrawn;
	int m_iDirectionalCursors;
	void CopyScreen( const CRect &rcIntersect, Image *pImageSrc );
	void DrawToScreen( Image *pImageDest );
	void JustRedrew( const CRect &rcRedrew, int iOverride=0 );
	void JustRedrew( const CRect &rcRedrew, Image *pImageSrc, int iOverride=0 );
	void SetClipRoutine( void (*routine)( CPoint & ) );
	void UnsetClipRoutine();
	void (*ClipRoutine)( CPoint & );
	int m_bClipRoutine;
	CWnd *m_pDownInWnd;

	int m_iPolling;
	int m_iMovedLast;
};



#endif