// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//
#define DIRECTDRAW_VERSION 0x0300
#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#define OEMRESOURCE // for OCR grabbing
#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows 95 Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

extern int DDMessageBox( const CString &szMsg, int iFlag );
extern int DDMessageBox( const CString &szMsg );

#define LPDDSURFACEVERSION LPDIRECTDRAWSURFACE2
#define IID_IDDSurfaceVersion IID_IDirectDrawSurface2



