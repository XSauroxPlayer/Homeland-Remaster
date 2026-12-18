// SoftDraw.cpp : software replacement for the parts of DirectDraw the game uses.
// See SoftDraw.h.

#include "stdafx.h"
#include "SoftDraw.h"
#include "D3DPresent.h"
#include "PixelRows.h"

#include <dwmapi.h>
#include <process.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <string>
#include <vector>

#pragma comment(lib, "windowscodecs.lib")

using Microsoft::WRL::ComPtr;

namespace {

// ---------------------------------------------------------------------------
// shared state

// One lock for every surface operation and for the presenter. The game draws
// from the main thread and from timer callbacks (the intro movie).
struct CritSec {
	CRITICAL_SECTION cs;
	CritSec() { ::InitializeCriticalSection( &cs ); }
	// never deleted: the presenter may still run while statics are destroyed
};
CritSec g_lock;

struct AutoLock {
	AutoLock() { ::EnterCriticalSection( &g_lock.cs ); }
	~AutoLock() { ::LeaveCriticalSection( &g_lock.cs ); }
};

// logical display mode
DWORD g_modeWidth = 640, g_modeHeight = 480, g_modeBpp = 16;

// part of the primary the game wants shown (SoftDrawSetView), and the part
// the presenter shows now
SIZE g_viewWanted = { 640, 480 };
SIZE g_view = { 640, 480 };
// the world editor's layout (SoftDrawSetEditor)
bool g_bEditor = false;
RECT g_rcUnclipped = { 0, 0, 0, 0 };  // what GetClipCursor gives with no clip

class Surface;
Surface *g_pPrimary = NULL;     // primary of the exclusive DirectDraw object, if any
HWND g_hWnd = NULL;             // window we present into
int g_iExclusive = 0;           // DirectDraw objects holding exclusive mode

HANDLE g_hPresentThread = NULL;
HANDLE g_hDirty = NULL;         // auto-reset event: the primary changed
volatile LONG g_lStop = 0;

void MarkDirty() { if (g_hDirty != NULL) ::SetEvent( g_hDirty ); }

// HD (SoftDrawSetHD): surfaces carry twins twice their size, shown instead of
// the primary. Twins exist only while it is on.
bool g_bHD = false;
Surface *g_pAll = NULL;         // every surface the game made, for dropping their twins

// For tests: with HOMELAND_PERF=<file> in the environment, a line a second
// goes to the file: the frames the game flipped, and the milliseconds it spent
// in blits, in the twins' part of them (CopyHi) and in following its own
// pixel writes on surfaces with twins (Lock, GetDC); then the ticks of the game's
// clock and the milliseconds they took (SoftDrawPerfTick), the longest too.
struct Perf {
	LONGLONG llBlit = 0, llHi = 0, llFollow = 0, llSecond = 0, llTick = 0, llTickMax = 0;
	DWORD dwFrames = 0, dwTicks = 0;
	FILE *f = NULL;
	bool bInit = false;
} g_perf;

LONGLONG PerfNow() {
	LARGE_INTEGER t;
	::QueryPerformanceCounter( &t );
	return t.QuadPart;
}

class PerfTime {
	LONGLONG &m_ll, m_t0;
public:
	explicit PerfTime( LONGLONG &ll ) : m_ll( ll ), m_t0( PerfNow() ) {}
	~PerfTime() { m_ll += PerfNow() - m_t0; }
};

void PerfFrame() {
	if (!g_perf.bInit) {
		g_perf.bInit = true;
		char sz[MAX_PATH];
		DWORD n = ::GetEnvironmentVariableA( "HOMELAND_PERF", sz, MAX_PATH );
		if (n != 0 && n < MAX_PATH) fopen_s( &g_perf.f, sz, "w" );
		g_perf.llSecond = PerfNow();
	}
	if (g_perf.f == NULL) return;
	g_perf.dwFrames++;
	LARGE_INTEGER freq;
	::QueryPerformanceFrequency( &freq );
	const LONGLONG now = PerfNow();
	if (now - g_perf.llSecond < freq.QuadPart) return;
	const double ms = 1000.0 / freq.QuadPart;
	fprintf( g_perf.f, "frames %lu  blit %.1f  hi %.1f  follow %.1f  ticks %lu  tick %.1f  max %.1f  (ms in %.0f)\n",
		g_perf.dwFrames, g_perf.llBlit * ms, g_perf.llHi * ms, g_perf.llFollow * ms, g_perf.dwTicks,
		g_perf.llTick * ms, g_perf.llTickMax * ms, (now - g_perf.llSecond) * ms );
	fflush( g_perf.f );
	g_perf.llBlit = g_perf.llHi = g_perf.llFollow = g_perf.llTick = g_perf.llTickMax = 0;
	g_perf.dwFrames = g_perf.dwTicks = 0;
	g_perf.llSecond = now;
}

DDPIXELFORMAT PixelFormat( DWORD bpp ) {
	DDPIXELFORMAT pf;
	::ZeroMemory( &pf, sizeof(pf) );
	pf.dwSize = sizeof(pf);
	pf.dwFlags = DDPF_RGB;
	pf.dwRGBBitCount = bpp;
	if (bpp == 16) {
		pf.dwRBitMask = 0xF800; pf.dwGBitMask = 0x07E0; pf.dwBBitMask = 0x001F;
	} else {
		pf.dwRBitMask = 0xFF0000; pf.dwGBitMask = 0x00FF00; pf.dwBBitMask = 0x0000FF;
	}
	return pf;
}

inline DWORD To32( WORD p ) {
	DWORD r = (p >> 11) & 31, g = (p >> 5) & 63, b = p & 31;
	return ((r << 3 | r >> 2) << 16) | ((g << 2 | g >> 4) << 8) | (b << 3 | b >> 2);
}
inline WORD To16( DWORD p ) {
	return (WORD) (((p >> 8) & 0xF800) | ((p >> 5) & 0x07E0) | ((p >> 3) & 0x001F));
}

// An HD picture (SoftDrawSetHiSource) decoded to 8-bit RGBA, top-down. The last
// one decoded is kept: the surfaces of one sheet ask for it one after another.
struct Picture {
	std::string file;
	UINT w = 0, h = 0;
	std::vector<BYTE> rgba;
	bool bAlpha = false;  // some pixel is not opaque
};

const Picture *LoadPicture( const std::string &file ) {
	static Picture pic;
	if (pic.file == file) return pic.w != 0 ? &pic : NULL;
	pic = Picture();
	pic.file = file;
	HRESULT hrCom = ::CoInitializeEx( NULL, COINIT_APARTMENTTHREADED );
	{
		std::wstring wfile( file.size() + 1, L'\0' );
		const int n = ::MultiByteToWideChar( CP_ACP, 0, file.c_str(), -1, &wfile[0], (int) wfile.size() );
		wfile.resize( n > 0 ? n - 1 : 0 );
		ComPtr<IWICImagingFactory> factory;
		ComPtr<IWICBitmapDecoder> decoder;
		ComPtr<IWICBitmapFrameDecode> frame;
		ComPtr<IWICFormatConverter> conv;
		UINT w = 0, h = 0;
		if (!wfile.empty()
			&& SUCCEEDED( ::CoCreateInstance( CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS( &factory ) ) )
			&& SUCCEEDED( factory->CreateDecoderFromFilename( wfile.c_str(), NULL, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder ) )
			&& SUCCEEDED( decoder->GetFrame( 0, &frame ) )
			&& SUCCEEDED( factory->CreateFormatConverter( &conv ) )
			&& SUCCEEDED( conv->Initialize( frame.Get(), GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, NULL, 0, WICBitmapPaletteTypeCustom ) )
			&& SUCCEEDED( conv->GetSize( &w, &h ) ) && w > 0 && h > 0) {
			pic.rgba.resize( (size_t) w * h * 4 );
			if (SUCCEEDED( conv->CopyPixels( NULL, w * 4, (UINT) pic.rgba.size(), &pic.rgba[0] ) )) {
				pic.w = w, pic.h = h;
				for (size_t i = 3; i < pic.rgba.size() && !pic.bAlpha; i += 4) pic.bAlpha = pic.rgba[i] != 255;
			} else pic.rgba.clear();
		}
	}
	if (SUCCEEDED( hrCom )) ::CoUninitialize();
	return pic.w != 0 ? &pic : NULL;
}

// Where the logical screen lands inside the window's client area: as large as
// fits, keeping the aspect ratio, centred.
RECT ViewRect( HWND hWnd, DWORD w, DWORD h ) {
	if (g_bEditor) {
		RECT v = { 0, 0, (LONG) w, (LONG) h };
		return v;
	}
	RECT rc;
	::GetClientRect( hWnd, &rc );
	int cw = rc.right, ch = rc.bottom;
	int vw = cw, vh = (int) ((LONGLONG) cw * h / w);
	if (vh > ch) vh = ch, vw = (int) ((LONGLONG) ch * w / h);
	RECT v = { (cw - vw) / 2, (ch - vh) / 2, 0, 0 };
	v.right = v.left + vw; v.bottom = v.top + vh;
	return v;
}

// ---------------------------------------------------------------------------
// palette (only kept for the game's 8-bit code paths, never used to draw)

class Palette : public IDirectDrawPalette {
public:
	explicit Palette( const PALETTEENTRY *pEntries ) : m_lRef( 1 ) {
		::ZeroMemory( m_Entries, sizeof(m_Entries) );
		if (pEntries != NULL) ::CopyMemory( m_Entries, pEntries, sizeof(m_Entries) );
	}

	STDMETHOD(QueryInterface)( REFIID riid, LPVOID *ppv ) {
		if (riid == IID_IUnknown || riid == IID_IDirectDrawPalette) {
			*ppv = this; AddRef(); return S_OK;
		}
		*ppv = NULL; return E_NOINTERFACE;
	}
	STDMETHOD_(ULONG, AddRef)() { return ::InterlockedIncrement( &m_lRef ); }
	STDMETHOD_(ULONG, Release)() {
		ULONG l = ::InterlockedDecrement( &m_lRef );
		if (l == 0) delete this;
		return l;
	}
	STDMETHOD(GetCaps)( LPDWORD pCaps ) { *pCaps = DDPCAPS_8BIT | DDPCAPS_ALLOW256; return DD_OK; }
	STDMETHOD(GetEntries)( DWORD, DWORD dwBase, DWORD dwNum, LPPALETTEENTRY p ) {
		if (dwBase + dwNum > 256) return DDERR_INVALIDPARAMS;
		::CopyMemory( p, m_Entries + dwBase, dwNum * sizeof(PALETTEENTRY) );
		return DD_OK;
	}
	STDMETHOD(Initialize)( LPDIRECTDRAW, DWORD, LPPALETTEENTRY ) { return DDERR_ALREADYINITIALIZED; }
	STDMETHOD(SetEntries)( DWORD, DWORD dwBase, DWORD dwNum, LPPALETTEENTRY p ) {
		if (dwBase + dwNum > 256) return DDERR_INVALIDPARAMS;
		::CopyMemory( m_Entries + dwBase, p, dwNum * sizeof(PALETTEENTRY) );
		return DD_OK;
	}

private:
	LONG m_lRef;
	PALETTEENTRY m_Entries[256];
};

// ---------------------------------------------------------------------------
// surface

// DirectDraw counts references per interface, and the game relies on it: it
// releases a surface's IDirectDrawSurface2 until the count reaches zero, then
// the IDirectDrawSurface it was queried from. So each interface version is a
// separate face with its own count, and the surface dies when both are zero.
template <int N> struct SurfaceFace : IDirectDrawSurface2 {
	STDMETHOD(QueryInterface)( REFIID riid, LPVOID *ppv ) { return FaceQueryInterface( riid, ppv ); }
	STDMETHOD_(ULONG, AddRef)() { return FaceAddRef( N ); }
	STDMETHOD_(ULONG, Release)() { return FaceRelease( N ); }
	virtual HRESULT FaceQueryInterface( REFIID riid, LPVOID *ppv ) = 0;
	virtual ULONG FaceAddRef( int iFace ) = 0;
	virtual ULONG FaceRelease( int iFace ) = 0;
};
typedef SurfaceFace<1> SurfaceV1;
typedef SurfaceFace<2> SurfaceV2;

// private: QueryInterface returns the Surface itself, without a reference
const GUID IID_SoftDrawSurface = { 0x5f1b3c2e, 0x8a4d, 0x4e61, { 0x9b, 0x07, 0x3d, 0x52, 0xc4, 0x1a, 0x77, 0xe9 } };

class Surface : public SurfaceV1, public SurfaceV2 {
public:
	Surface( DWORD w, DWORD h, DWORD bpp, DWORD caps )
		: m_dwWidth( w ), m_dwHeight( h ), m_dwBpp( bpp ), m_dwCaps( caps ),
		  m_pBack( NULL ), m_pPalette( NULL ), m_hDC( NULL ), m_hDCBitmap( NULL ),
		  m_hOldBitmap( NULL ), m_pDCBits( NULL ), m_bSrcKey( false ), m_bDestKey( false ),
		  m_ppOwner( NULL ), m_pHi( NULL ), m_iHiX( 0 ), m_iHiY( 0 ), m_iHiLight( 64 ),
		  m_bHiFailed( false ), m_bSnap( false ), m_bTracked( false ), m_pNextAll( NULL ), m_pPrevAll( NULL ) {
		m_lPitch = (LONG) ((w * (bpp / 8) + 3) & ~3);
		m_pBits = (BYTE *) _aligned_malloc( (size_t) m_lPitch * h, 16 );
		if (m_pBits != NULL) ::ZeroMemory( m_pBits, (size_t) m_lPitch * h );
		m_lRef[0] = 0; m_lRef[1] = 1; m_lRef[2] = 0;
	}
	~Surface() {
		DropHi();
		if (m_bTracked) {
			if (m_pPrevAll != NULL) m_pPrevAll->m_pNextAll = m_pNextAll; else g_pAll = m_pNextAll;
			if (m_pNextAll != NULL) m_pNextAll->m_pPrevAll = m_pPrevAll;
		}
		if (g_pPrimary == this) g_pPrimary = NULL;
		if (m_ppOwner != NULL) *m_ppOwner = NULL;
		if (m_pBack != NULL) m_pBack->V1()->Release();
		if (m_pPalette != NULL) m_pPalette->Release();
		if (m_hDC != NULL) EndDC();
		_aligned_free( m_pBits );
	}
	bool IsValid() const { return m_pBits != NULL; }
	void AttachBack( Surface *pBack ) { m_pBack = pBack; }
	// a primary clears its DirectDraw object's pointer to it when it dies
	void SetOwner( Surface **ppOwner ) { m_ppOwner = ppOwner; }
	// a surface of the game (not a twin), listed for SoftDrawSetHD
	void Track() {
		m_bTracked = true;
		m_pNextAll = g_pAll;
		if (g_pAll != NULL) g_pAll->m_pPrevAll = this;
		g_pAll = this;
	}
	Surface *NextAll() const { return m_pNextAll; }
	// a new black w x h picture, for this surface and its back buffer
	bool Resize( DWORD w, DWORD h ) {
		LONG lPitch = (LONG) ((w * (m_dwBpp / 8) + 3) & ~3);
		BYTE *pBits = (BYTE *) _aligned_malloc( (size_t) lPitch * h, 16 );
		if (pBits == NULL) return false;
		::ZeroMemory( pBits, (size_t) lPitch * h );
		DropHi();
		if (m_hDC != NULL) EndDC();
		_aligned_free( m_pBits );
		m_pBits = pBits; m_lPitch = lPitch; m_dwWidth = w; m_dwHeight = h;
		return m_pBack == NULL || m_pBack->Resize( w, h );
	}

	SurfaceV1 *V1() { return this; }
	SurfaceV2 *V2() { return this; }
	static Surface *From( LPDIRECTDRAWSURFACE2 p ) {
		void *pv = NULL;
		if (p != NULL) p->QueryInterface( IID_SoftDrawSurface, &pv );
		return (Surface *) pv;
	}

	// IUnknown -----------------------------------------------------------
	HRESULT FaceQueryInterface( REFIID riid, LPVOID *ppv ) {
		if (riid == IID_SoftDrawSurface) { *ppv = this; return S_OK; }
		if (riid == IID_IUnknown || riid == IID_IDirectDrawSurface) *ppv = V1();
		else if (riid == IID_IDirectDrawSurface2) *ppv = V2();
		else { *ppv = NULL; return E_NOINTERFACE; }
		((IUnknown *) *ppv)->AddRef();
		return S_OK;
	}
	ULONG FaceAddRef( int iFace ) { return ::InterlockedIncrement( &m_lRef[iFace] ); }
	ULONG FaceRelease( int iFace ) {
		AutoLock lock;
		if (m_lRef[iFace] == 0) return 0;
		ULONG l = --m_lRef[iFace];
		if (m_lRef[1] == 0 && m_lRef[2] == 0) delete this;
		return l;
	}

	// drawing ------------------------------------------------------------
	STDMETHOD(Blt)( LPRECT pDest, LPDIRECTDRAWSURFACE2 pSrc, LPRECT pSrcRect, DWORD dwFlags, LPDDBLTFX pFx ) {
		AutoLock lock;
		PerfTime perf( g_perf.llBlit );
		RECT d = pDest != NULL ? *pDest : Bounds();
		if (!Inside( d )) return DDERR_INVALIDRECT;
		if (dwFlags & DDBLT_COLORFILL) {
			if (pFx == NULL) return DDERR_INVALIDPARAMS;
			Fill( d, pFx->dwFillColor );
			if (m_pHi != NULL) m_pHi->Fill( Twice( d ), pFx->dwFillColor );
			Touched();
			return DD_OK;
		}
		Surface *pS = From( pSrc );
		if (pS == NULL) return DDERR_INVALIDPARAMS;
		RECT s = pSrcRect != NULL ? *pSrcRect : pS->Bounds();
		if (!pS->Inside( s )) return DDERR_INVALIDRECT;
		const DDCOLORKEY *pKey = NULL;
		if (dwFlags & DDBLT_KEYSRCOVERRIDE) {
			if (pFx == NULL) return DDERR_INVALIDPARAMS;
			pKey = &pFx->ddckSrcColorkey;
		} else if (dwFlags & DDBLT_KEYSRC) {
			if (!pS->m_bSrcKey) return DDERR_NOCOLORKEY;
			pKey = &pS->m_SrcKey;
		}
		CopyHi( d, pS, s, pKey );
		Copy( d, pS, s, pKey );
		Touched();
		return DD_OK;
	}
	STDMETHOD(BltFast)( DWORD x, DWORD y, LPDIRECTDRAWSURFACE2 pSrc, LPRECT pSrcRect, DWORD dwTrans ) {
		AutoLock lock;
		PerfTime perf( g_perf.llBlit );
		Surface *pS = From( pSrc );
		if (pS == NULL) return DDERR_INVALIDPARAMS;
		RECT s = pSrcRect != NULL ? *pSrcRect : pS->Bounds();
		if (!pS->Inside( s )) return DDERR_INVALIDRECT;
		RECT d = { (LONG) x, (LONG) y, (LONG) x + s.right - s.left, (LONG) y + s.bottom - s.top };
		if (!Inside( d )) return DDERR_INVALIDRECT;
		const DDCOLORKEY *pKey = NULL;
		if (dwTrans & DDBLTFAST_SRCCOLORKEY) {
			if (!pS->m_bSrcKey) return DDERR_NOCOLORKEY;
			pKey = &pS->m_SrcKey;
		}
		CopyHi( d, pS, s, pKey );
		Copy( d, pS, s, pKey );
		Touched();
		return DD_OK;
	}
	STDMETHOD(Flip)( LPDIRECTDRAWSURFACE2, DWORD ) {
		AutoLock lock;
		if (m_pBack == NULL) return DDERR_NOTFLIPPABLE;
		PerfFrame();
		BYTE *p = m_pBits; m_pBits = m_pBack->m_pBits; m_pBack->m_pBits = p;
		// the twins go with their pictures: both or none
		if (m_pHi != NULL || m_pBack->m_pHi != NULL) {
			if (EnsureHi() != NULL && m_pBack->EnsureHi() != NULL) {
				Surface *pHi = m_pHi; m_pHi = m_pBack->m_pHi; m_pBack->m_pHi = pHi;
			} else {
				DropHi(); m_pBack->DropHi();
			}
		}
		Touched();
		return DD_OK;
	}
	STDMETHOD(Lock)( LPRECT pRect, LPDDSURFACEDESC pDesc, DWORD, HANDLE ) {
		AutoLock lock;
		if (pDesc == NULL) return DDERR_INVALIDPARAMS;
		Describe( pDesc );
		BYTE *p = m_pBits;
		if (pRect != NULL) {
			if (!Inside( *pRect )) return DDERR_INVALIDRECT;
			p += pRect->top * m_lPitch + pRect->left * (LONG) (m_dwBpp / 8);
		}
		// the twin follows what the game writes: see Unlock
		{
			PerfTime perf( g_perf.llFollow );
			EndSnapshot();
			if (m_pHi != NULL) TakeSnapshot( pRect != NULL ? *pRect : Bounds() );
		}
		pDesc->lpSurface = p;
		pDesc->dwFlags |= DDSD_LPSURFACE;
		return DD_OK;
	}
	STDMETHOD(Unlock)( LPVOID ) {
		AutoLock lock;
		{
			PerfTime perf( g_perf.llFollow );
			EndSnapshot();
		}
		Touched();
		return DD_OK;
	}

	// GDI access: the game's surfaces are plain memory, so a DC works on a
	// DIB section copy that is written back on ReleaseDC.
	STDMETHOD(GetDC)( HDC *phDC ) {
		AutoLock lock;
		if (m_hDC != NULL) return DDERR_DCALREADYCREATED;
		struct { BITMAPINFOHEADER h; DWORD masks[3]; } bmi;
		::ZeroMemory( &bmi, sizeof(bmi) );
		bmi.h.biSize = sizeof(BITMAPINFOHEADER);
		bmi.h.biWidth = (LONG) m_dwWidth;
		bmi.h.biHeight = -(LONG) m_dwHeight;
		bmi.h.biPlanes = 1;
		bmi.h.biBitCount = (WORD) m_dwBpp;
		bmi.h.biCompression = BI_BITFIELDS;
		DDPIXELFORMAT pf = PixelFormat( m_dwBpp );
		bmi.masks[0] = pf.dwRBitMask; bmi.masks[1] = pf.dwGBitMask; bmi.masks[2] = pf.dwBBitMask;
		m_hDCBitmap = ::CreateDIBSection( NULL, (BITMAPINFO *) &bmi, DIB_RGB_COLORS, (void **) &m_pDCBits, NULL, 0 );
		if (m_hDCBitmap == NULL) return DDERR_OUTOFMEMORY;
		::CopyMemory( m_pDCBits, m_pBits, (size_t) m_lPitch * m_dwHeight );
		m_hDC = ::CreateCompatibleDC( NULL );
		m_hOldBitmap = (HBITMAP) ::SelectObject( m_hDC, m_hDCBitmap );
		*phDC = m_hDC;
		return DD_OK;
	}
	STDMETHOD(ReleaseDC)( HDC hDC ) {
		AutoLock lock;
		if (m_hDC == NULL || hDC != m_hDC) return DDERR_INVALIDPARAMS;
		EndDC();
		Touched();
		return DD_OK;
	}

	// state ----------------------------------------------------------------
	STDMETHOD(GetAttachedSurface)( LPDDSCAPS pCaps, LPDIRECTDRAWSURFACE2 *ppSurf ) {
		if (m_pBack == NULL || (m_pBack->m_dwCaps & pCaps->dwCaps) != pCaps->dwCaps) return DDERR_NOTFOUND;
		m_pBack->V2()->AddRef();
		*ppSurf = m_pBack->V2();
		return DD_OK;
	}
	STDMETHOD(GetCaps)( LPDDSCAPS pCaps ) { pCaps->dwCaps = m_dwCaps; return DD_OK; }
	STDMETHOD(GetColorKey)( DWORD dwFlags, LPDDCOLORKEY pKey ) {
		if ((dwFlags & DDCKEY_SRCBLT) && m_bSrcKey) { *pKey = m_SrcKey; return DD_OK; }
		if ((dwFlags & DDCKEY_DESTBLT) && m_bDestKey) { *pKey = m_DestKey; return DD_OK; }
		return DDERR_NOCOLORKEY;
	}
	STDMETHOD(SetColorKey)( DWORD dwFlags, LPDDCOLORKEY pKey ) {
		AutoLock lock;
		DDCOLORKEY key = { 0, 0 };
		if (pKey != NULL) {
			key = *pKey;
			if (!(dwFlags & DDCKEY_COLORSPACE)) key.dwColorSpaceHighValue = key.dwColorSpaceLowValue;
		}
		if (dwFlags & DDCKEY_SRCBLT) m_SrcKey = key, m_bSrcKey = pKey != NULL;
		else if (dwFlags & DDCKEY_DESTBLT) m_DestKey = key, m_bDestKey = pKey != NULL;
		else return DDERR_INVALIDPARAMS;
		return DD_OK;
	}
	STDMETHOD(GetPalette)( LPDIRECTDRAWPALETTE *ppPal ) {
		if (m_pPalette == NULL) return DDERR_NOPALETTEATTACHED;
		m_pPalette->AddRef();
		*ppPal = m_pPalette;
		return DD_OK;
	}
	STDMETHOD(SetPalette)( LPDIRECTDRAWPALETTE pPal ) {
		if (pPal != NULL) pPal->AddRef();
		if (m_pPalette != NULL) m_pPalette->Release();
		m_pPalette = pPal;
		return DD_OK;
	}
	STDMETHOD(GetPixelFormat)( LPDDPIXELFORMAT pPf ) { *pPf = PixelFormat( m_dwBpp ); return DD_OK; }
	STDMETHOD(GetSurfaceDesc)( LPDDSURFACEDESC pDesc ) { Describe( pDesc ); return DD_OK; }
	STDMETHOD(IsLost)() { return DD_OK; }
	STDMETHOD(Restore)() { return DD_OK; }
	STDMETHOD(PageLock)( DWORD ) { return DD_OK; }
	STDMETHOD(PageUnlock)( DWORD ) { return DD_OK; }

	// not used by the game --------------------------------------------------
	STDMETHOD(AddAttachedSurface)( LPDIRECTDRAWSURFACE2 ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(AddOverlayDirtyRect)( LPRECT ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(BltBatch)( LPDDBLTBATCH, DWORD, DWORD ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(DeleteAttachedSurface)( DWORD, LPDIRECTDRAWSURFACE2 ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(EnumAttachedSurfaces)( LPVOID, LPDDENUMSURFACESCALLBACK ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(EnumOverlayZOrders)( DWORD, LPVOID, LPDDENUMSURFACESCALLBACK ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(GetBltStatus)( DWORD ) { return DD_OK; }
	STDMETHOD(GetClipper)( LPDIRECTDRAWCLIPPER * ) { return DDERR_NOCLIPPERATTACHED; }
	STDMETHOD(GetFlipStatus)( DWORD ) { return DD_OK; }
	STDMETHOD(GetOverlayPosition)( LPLONG, LPLONG ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(Initialize)( LPDIRECTDRAW, LPDDSURFACEDESC ) { return DDERR_ALREADYINITIALIZED; }
	STDMETHOD(SetClipper)( LPDIRECTDRAWCLIPPER ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(SetOverlayPosition)( LONG, LONG ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(UpdateOverlay)( LPRECT, LPDIRECTDRAWSURFACE2, LPRECT, DWORD, LPDDOVERLAYFX ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(UpdateOverlayDisplay)( DWORD ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(UpdateOverlayZOrder)( DWORD, LPDIRECTDRAWSURFACE2 ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(GetDDInterface)( LPVOID * ) { return DDERR_UNSUPPORTED; }

	// presenter access (under g_lock)
	DWORD Width() const { return m_dwWidth; }
	DWORD Height() const { return m_dwHeight; }
	DWORD Bpp() const { return m_dwBpp; }
	LONG Pitch() const { return m_lPitch; }
	const BYTE *Bits() const { return m_pBits; }
	const Surface *Hi() const { return m_pHi; }

	// HD ---------------------------------------------------------------------
	// A twin is the surface's picture at twice the size. The primary and its
	// back buffer get one as soon as they are drawn on, other surfaces when a
	// surface with a twin is blitted onto them; a surface with an HD picture
	// (SetHiSource) makes its twin from it when first blitted from. Then every
	// blit, fill and lock of the surface is repeated on its twin.
	void SetHiSource( const char *szFile, int x, int y, int iLight ) {
		DropHi();
		m_HiFile = szFile != NULL ? szFile : "";
		m_iHiX = x; m_iHiY = y; m_iHiLight = iLight;
		m_bHiFailed = false;
	}
	void DropHi() {
		if (m_pHi != NULL) m_pHi->V1()->Release();
		m_pHi = NULL;
		m_bSnap = false;
	}

private:
	RECT Bounds() const { RECT r = { 0, 0, (LONG) m_dwWidth, (LONG) m_dwHeight }; return r; }
	bool Inside( const RECT &r ) const {
		return r.left >= 0 && r.top >= 0 && r.left < r.right && r.top < r.bottom
			&& r.right <= (LONG) m_dwWidth && r.bottom <= (LONG) m_dwHeight;
	}
	void Touched() { if (this == g_pPrimary) MarkDirty(); }

	void Describe( LPDDSURFACEDESC pDesc ) const {
		::ZeroMemory( pDesc, sizeof(DDSURFACEDESC) );
		pDesc->dwSize = sizeof(DDSURFACEDESC);
		pDesc->dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT | DDSD_PITCH | DDSD_PIXELFORMAT;
		pDesc->dwWidth = m_dwWidth;
		pDesc->dwHeight = m_dwHeight;
		pDesc->lPitch = m_lPitch;
		pDesc->ddpfPixelFormat = PixelFormat( m_dwBpp );
		pDesc->ddsCaps.dwCaps = m_dwCaps;
		if (m_pBack != NULL) pDesc->dwFlags |= DDSD_BACKBUFFERCOUNT, pDesc->dwBackBufferCount = 1;
		if (m_bSrcKey) pDesc->dwFlags |= DDSD_CKSRCBLT, pDesc->ddckCKSrcBlt = m_SrcKey;
		if (m_bDestKey) pDesc->dwFlags |= DDSD_CKDESTBLT, pDesc->ddckCKDestBlt = m_DestKey;
	}

	void EndDC() {
		::GdiFlush();
		if (m_pHi != NULL) {
			PerfTime perf( g_perf.llFollow );
			UpdateHi( m_pBits, m_lPitch, m_pDCBits, m_lPitch, Bounds() );
		}
		::CopyMemory( m_pBits, m_pDCBits, (size_t) m_lPitch * m_dwHeight );
		::SelectObject( m_hDC, m_hOldBitmap );
		::DeleteDC( m_hDC );
		::DeleteObject( m_hDCBitmap );
		m_hDC = NULL; m_hDCBitmap = NULL; m_pDCBits = NULL;
	}

	template <class T> T *Row( LONG y ) const { return (T *) (m_pBits + y * m_lPitch); }

	DWORD Get( const BYTE *pRow, LONG x ) const {
		return m_dwBpp == 16 ? ((const WORD *) pRow)[x] : ((const DWORD *) pRow)[x];
	}
	void Set( BYTE *pRow, LONG x, DWORD p ) {
		if (m_dwBpp == 16) ((WORD *) pRow)[x] = (WORD) p;
		else ((DWORD *) pRow)[x] = p;
	}
	// pixel p of a surface of depth srcBpp, in this surface's format
	DWORD Convert( DWORD p, DWORD srcBpp ) const {
		if (m_dwBpp == 16) return srcBpp == 16 ? p : To16( p );
		return srcBpp == 32 ? p : To32( (WORD) p );
	}
	static bool Keyed( DWORD p, DWORD bpp, const DDCOLORKEY *pKey ) {
		DWORD k = bpp == 16 ? p : p & 0xFFFFFF;
		return k >= pKey->dwColorSpaceLowValue && k <= pKey->dwColorSpaceHighValue;
	}
	static RECT Twice( const RECT &r ) {
		RECT t = { 2 * r.left, 2 * r.top, 2 * r.right, 2 * r.bottom };
		return t;
	}
	bool IsScreen() const { return (m_dwCaps & (DDSCAPS_PRIMARYSURFACE | DDSCAPS_BACKBUFFER)) != 0; }

	// The twin, made from the picture (each pixel doubled) when missing.
	Surface *EnsureHi() {
		if (m_pHi == NULL) {
			Surface *pHi = new Surface( 2 * m_dwWidth, 2 * m_dwHeight, m_dwBpp, 0 );
			if (!pHi->IsValid()) { pHi->V1()->Release(); return NULL; }
			pHi->Double( pHi->Bounds(), this, Bounds(), NULL );
			m_pHi = pHi;
		}
		return m_pHi;
	}

	// The twin to blit from, made from the HD picture when there is one.
	Surface *SourceHi() {
		if (m_pHi == NULL && !m_HiFile.empty() && !m_bHiFailed) {
			m_bHiFailed = !LoadHi();
			if (m_bHiFailed) DropHi();
		}
		return m_pHi;
	}

	// The twin from the HD picture: its part at (m_iHiX, m_iHiY), lit as the
	// game lit the surface's own pixels (DirectDrawInit). With a colour key it
	// is transparent where the picture is; an opaque picture leaves that to the
	// surface's own pixels. A surface larger than its picture (the HUD
	// background, made bigger for large screens: ComposeHudBackground) has its
	// own pixels doubled outside the picture.
	bool LoadHi() {
		const Picture *pPic = LoadPicture( m_HiFile );
		const LONG w = 2 * (LONG) m_dwWidth, h = 2 * (LONG) m_dwHeight;
		if (pPic == NULL || m_iHiX < 0 || m_iHiY < 0) return false;
		const LONG wPic = min( w, (LONG) pPic->w - m_iHiX ) & ~1, hPic = min( h, (LONG) pPic->h - m_iHiY ) & ~1;
		if (wPic <= 0 || hPic <= 0) return false;
		Surface *pHi = new Surface( w, h, m_dwBpp, 0 );
		m_pHi = pHi;
		if (!pHi->IsValid()) return false;
		if (wPic < w || hPic < h) pHi->Double( pHi->Bounds(), this, Bounds(), NULL );
		const LONG l = m_iHiLight;
		for (LONG y = 0; y < hPic; y++) {
			const BYTE *pSrc = &pPic->rgba[((size_t) (m_iHiY + y) * pPic->w + m_iHiX) * 4];
			BYTE *pDst = pHi->m_pBits + y * pHi->m_lPitch;
			const BYTE *pLo = Row<BYTE>( y / 2 );
			for (LONG x = 0; x < wPic; x++, pSrc += 4) {
				DWORD p;
				if (m_bSrcKey && (pPic->bAlpha ? pSrc[3] < 128 : Keyed( Get( pLo, x / 2 ), m_dwBpp, &m_SrcKey )))
					p = m_SrcKey.dwColorSpaceLowValue;
				else {
					if (m_dwBpp == 16) {
						DWORD r = min( (pSrc[0] * l * 31) >> 14, 31L ), g = min( (pSrc[1] * l * 63) >> 14, 63L );
						DWORD b = min( (pSrc[2] * l * 31) >> 14, 31L );
						p = r << 11 | g << 5 | b;
					} else {
						p = min( (pSrc[0] * l) >> 6, 255L ) << 16 | min( (pSrc[1] * l) >> 6, 255L ) << 8
							| min( (pSrc[2] * l) >> 6, 255L );
					}
					if (m_bSrcKey && Keyed( p, m_dwBpp, &m_SrcKey )) p ^= 1;
				}
				pHi->Set( pDst, x, p );
			}
		}
		return true;
	}

	// A blit of src rect s of pS to dest rect d, on the twin: from pS's twin
	// when it has one, else from its pixels doubled. Done before the blit
	// itself, so a new twin starts from the picture the blit draws on.
	void CopyHi( const RECT &d, Surface *pS, const RECT &s, const DDCOLORKEY *pKey ) {
		if (!g_bHD) return;
		PerfTime perf( g_perf.llHi );
		Surface *pSrcHi = pS->SourceHi();
		if (m_pHi == NULL && pSrcHi == NULL && !IsScreen()) return;
		Surface *pHi = EnsureHi();
		if (pHi == NULL) return;
		if (pSrcHi != NULL) pHi->Copy( Twice( d ), pSrcHi, Twice( s ), pKey );
		else if (d.right - d.left == s.right - s.left && d.bottom - d.top == s.bottom - s.top)
			pHi->Double( Twice( d ), pS, s, pKey );
		else pHi->Copy( Twice( d ), pS, s, pKey );
	}

	// Src rect s of pS to the twice as large dest rect d, each pixel doubled,
	// skipping source pixels in the colour key range.
	void Double( const RECT &d, const Surface *pS, const RECT &s, const DDCOLORKEY *pKey ) {
		const LONG sw = s.right - s.left, sh = s.bottom - s.top;
		const LONG lBytes = 2 * sw * (LONG) (m_dwBpp / 8), lLeft = d.left * (LONG) (m_dwBpp / 8);
		for (LONG y = 0; y < sh; y++) {
			const BYTE *pSrc = pS->m_pBits + (s.top + y) * pS->m_lPitch;
			BYTE *pDst = m_pBits + (d.top + 2 * y) * m_lPitch;
			for (int r = 0; r < 2; r++, pDst += m_lPitch) {
				if (r == 1 && pKey == NULL) {
					::CopyMemory( pDst + lLeft, pDst - m_lPitch + lLeft, lBytes );
					break;
				}
				for (LONG x = 0; x < sw; x++) {
					DWORD p = pS->Get( pSrc, s.left + x );
					if (pKey && Keyed( p, pS->m_dwBpp, pKey )) continue;
					p = Convert( p, pS->m_dwBpp );
					Set( pDst, d.left + 2 * x, p );
					Set( pDst, d.left + 2 * x + 1, p );
				}
			}
		}
	}

	// Pixels the game writes itself (Lock, GetDC) reach the twin by comparing
	// the picture before and after. A changed pixel sets its 2x2 block. On the
	// screen it replaces the block; elsewhere the game is recolouring a sprite
	// (shirt colour, darkness, freezing...), so the block keeps its detail and
	// takes the change (Transfer), unless transparency is involved.
	void TakeSnapshot( const RECT &r ) {
		const LONG lBytes = (r.right - r.left) * (LONG) (m_dwBpp / 8);
		m_Snap.resize( (size_t) lBytes * (r.bottom - r.top) );
		for (LONG y = r.top; y < r.bottom; y++)
			::CopyMemory( &m_Snap[(size_t) (y - r.top) * lBytes], m_pBits + y * m_lPitch + r.left * (LONG) (m_dwBpp / 8), lBytes );
		m_SnapRect = r;
		m_bSnap = true;
	}
	void EndSnapshot() {
		if (!m_bSnap) return;
		m_bSnap = false;
		if (m_pHi == NULL) return;
		const RECT &r = m_SnapRect;
		const LONG lBytes = (r.right - r.left) * (LONG) (m_dwBpp / 8);
		UpdateHi( &m_Snap[0], lBytes, m_pBits + r.top * m_lPitch + r.left * (LONG) (m_dwBpp / 8), m_lPitch, r );
	}
	// pB and pA: rect r of the picture before and after, from its top-left pixel
	void UpdateHi( const BYTE *pB, LONG lBPitch, const BYTE *pA, LONG lAPitch, const RECT &r ) {
		const bool bRecolour = !IsScreen();
		const DDCOLORKEY *pKey = m_bSrcKey ? &m_SrcKey : NULL;
		const LONG w = r.right - r.left, h = r.bottom - r.top;
		for (LONG y = 0; y < h; y++, pB += lBPitch, pA += lAPitch) {
			for (LONG x = 0; x < w; x++) {
				const DWORD b = Get( pB, x ), a = Get( pA, x );
				if (a == b) continue;
				const bool bKeep = bRecolour && !(pKey && (Keyed( a, m_dwBpp, pKey ) || Keyed( b, m_dwBpp, pKey )));
				for (LONG i = 0; i < 4; i++) {
					BYTE *pRow = m_pHi->m_pBits + (2 * (r.top + y) + i / 2) * m_pHi->m_lPitch;
					const LONG hx = 2 * (r.left + x) + i % 2;
					const DWORD hp = m_pHi->Get( pRow, hx );
					if (!bKeep) m_pHi->Set( pRow, hx, a );
					else if (pKey == NULL || !Keyed( hp, m_dwBpp, pKey ))  // else: the twin's rounder outline
						m_pHi->Set( pRow, hx, Transfer( hp, b, a, pKey ) );
				}
			}
		}
	}
	// Twin pixel hp of a pixel that went from b to a: each channel scaled as
	// the pixel's was; channels that were near black (no ratio to go by) take
	// the new value, shaded like the twin pixel against the old one.
	DWORD Transfer( DWORD hp, DWORD b, DWORD a, const DDCOLORKEY *pKey ) const {
		if (m_dwBpp == 16) hp = To32( (WORD) hp ), b = To32( (WORD) b ), a = To32( (WORD) a );
		int H[3], B[3], A[3];
		for (int c = 0; c < 3; c++) {
			H[c] = (hp >> (16 - 8 * c)) & 255; B[c] = (b >> (16 - 8 * c)) & 255; A[c] = (a >> (16 - 8 * c)) & 255;
		}
		const int lh = 2 * H[0] + 5 * H[1] + H[2], lb = 2 * B[0] + 5 * B[1] + B[2];
		const int f = lb > 0 ? min( lh * 256 / lb, 768 ) : 256;  // 8.8 fixed point
		DWORD p = 0;
		for (int c = 0; c < 3; c++) {
			const int o = B[c] >= 24 ? H[c] * A[c] / B[c] : A[c] * f >> 8;
			p = p << 8 | (DWORD) min( o, 255 );
		}
		if (m_dwBpp == 16) p = To16( p );
		if (pKey != NULL && Keyed( p, m_dwBpp, pKey )) p ^= 1;
		return p;
	}

	void Fill( const RECT &d, DWORD dwColor ) {
		for (LONG y = d.top; y < d.bottom; y++) {
			if (m_dwBpp == 16) {
				WORD *p = Row<WORD>( y ), c = (WORD) dwColor;
				for (LONG x = d.left; x < d.right; x++) p[x] = c;
			} else {
				DWORD *p = Row<DWORD>( y );
				for (LONG x = d.left; x < d.right; x++) p[x] = dwColor;
			}
		}
	}

	// Copy src rect s of pS to dest rect d: stretched (nearest), converted
	// between 16 and 32 bit, and skipping source pixels in the colour key range.
	void Copy( const RECT &d, const Surface *pS, const RECT &s, const DDCOLORKEY *pKey ) {
		LONG dw = d.right - d.left, dh = d.bottom - d.top;
		LONG sw = s.right - s.left, sh = s.bottom - s.top;
		bool bStretch = dw != sw || dh != sh;
		// rows overlapping on the same surface: copy bottom-up when moving down
		bool bUp = pS == this && d.top > s.top;
		// the common case, floors and sprites: 16 bit, keyed, same size (PixelRows.h)
		const bool bKeyed16 = !bStretch && pKey && pS != this && pS->m_dwBpp == 16 && m_dwBpp == 16
			&& pKey->dwColorSpaceLowValue <= 0xFFFF;
		const WORD wLo = bKeyed16 ? (WORD) pKey->dwColorSpaceLowValue : 0;
		const WORD wHi = bKeyed16 ? (WORD) min( pKey->dwColorSpaceHighValue, 0xFFFFUL ) : 0;
		for (LONG i = 0; i < dh; i++) {
			LONG row = bUp ? dh - 1 - i : i;
			LONG sy = s.top + (bStretch ? row * sh / dh : row);
			const BYTE *pSrc = pS->m_pBits + sy * pS->m_lPitch;
			BYTE *pDst = m_pBits + (d.top + row) * m_lPitch;
			if (!bStretch && !pKey && pS->m_dwBpp == m_dwBpp) {
				DWORD bpp = m_dwBpp / 8;
				::MoveMemory( pDst + d.left * bpp, pSrc + s.left * bpp, dw * bpp );
				continue;
			}
			if (bKeyed16) {
				KeyedRow16( (WORD *) pDst + d.left, (const WORD *) pSrc + s.left, dw, wLo, wHi );
				continue;
			}
			for (LONG x = 0; x < dw; x++) {
				LONG sx = s.left + (bStretch ? x * sw / dw : x);
				DWORD p = pS->m_dwBpp == 16 ? ((const WORD *) pSrc)[sx] : ((const DWORD *) pSrc)[sx];
				if (pKey) {
					DWORD k = pS->m_dwBpp == 16 ? p : p & 0xFFFFFF;
					if (k >= pKey->dwColorSpaceLowValue && k <= pKey->dwColorSpaceHighValue) continue;
				}
				if (m_dwBpp == 16) ((WORD *) pDst)[d.left + x] = pS->m_dwBpp == 16 ? (WORD) p : To16( p );
				else ((DWORD *) pDst)[d.left + x] = pS->m_dwBpp == 32 ? p : To32( (WORD) p );
			}
		}
	}

	LONG m_lRef[3];                  // per face (index 1 and 2)
	DWORD m_dwWidth, m_dwHeight, m_dwBpp, m_dwCaps;
	LONG m_lPitch;
	BYTE *m_pBits;
	Surface *m_pBack;                // back buffer of a flipping primary (owned)
	LPDIRECTDRAWPALETTE m_pPalette;
	HDC m_hDC;                       // GetDC state
	HBITMAP m_hDCBitmap, m_hOldBitmap;
	BYTE *m_pDCBits;
	DDCOLORKEY m_SrcKey, m_DestKey;
	bool m_bSrcKey, m_bDestKey;
	Surface **m_ppOwner;
	Surface *m_pHi;                  // twin (owned), see SetHiSource
	std::string m_HiFile;            // HD picture, and where this surface is in it
	LONG m_iHiX, m_iHiY, m_iHiLight;
	bool m_bHiFailed;
	std::vector<BYTE> m_Snap;        // the locked rect as it was at Lock
	RECT m_SnapRect;
	bool m_bSnap;
	bool m_bTracked;                 // in the g_pAll list
	Surface *m_pNextAll, *m_pPrevAll;
};

// ---------------------------------------------------------------------------
// presenter

std::vector<BYTE> g_Frame;           // copy of the primary taken under the lock

// The game's full-page screens (menus, load, save, setup...) are popup
// windows of at least 640x480 at the top-left corner of the logical screen.
BOOL CALLBACK FindPage( HWND hWnd, LPARAM lParam ) {
	RECT rc;
	if (hWnd != g_hWnd && ::IsWindowVisible( hWnd ) && ::GetWindowRect( hWnd, &rc )
		&& rc.right - rc.left >= 640 && rc.bottom - rc.top >= 480) {
		*(BOOL *) lParam = TRUE;
		return FALSE;
	}
	return TRUE;
}

// Works out the part of the primary to show now: the one the game asked for,
// or 640x480 while a full-page screen is up.
void UpdateView() {
	HWND hWnd;
	SIZE v;
	{
		AutoLock lock;
		hWnd = g_hWnd;
		v = g_viewWanted;
	}
	BOOL bPage = FALSE;
	if (hWnd != NULL && (v.cx != 640 || v.cy != 480))
		::EnumThreadWindows( ::GetWindowThreadProcessId( hWnd, NULL ), FindPage, (LPARAM) &bPage );
	if (bPage) v.cx = 640, v.cy = 480;
	AutoLock lock;
	g_view = v;
}

// For tests: with HOMELAND_FRAMEDUMP=<prefix> in the environment, the frame
// shown is also saved as <prefix>_<seconds since the first dump>.bmp, once a
// second, so a test can look at the game whatever the desktop is doing.
static void DumpFrame( const void *pInfo, DWORD dwInfo, const std::vector<BYTE> &Bits ) {
	static char szPrefix[MAX_PATH] = { 0 };
	static int iState = 0;  // 0 not checked yet, 1 off, 2 on
	static DWORD dwStart = 0, dwLast = 0;
	if (iState == 0) {
		DWORD n = ::GetEnvironmentVariableA( "HOMELAND_FRAMEDUMP", szPrefix, MAX_PATH );
		iState = (n > 0 && n < MAX_PATH) ? 2 : 1;
		dwStart = ::GetTickCount();
	}
	if (iState != 2 || Bits.empty()) return;
	DWORD dwNow = ::GetTickCount();
	if (dwLast != 0 && dwNow - dwLast < 1000) return;
	dwLast = dwNow;

	char szName[MAX_PATH + 16];
	sprintf_s( szName, "%s_%03u.bmp", szPrefix, (dwNow - dwStart) / 1000 );
	FILE *f = NULL;
	if (fopen_s( &f, szName, "wb" ) != 0 || f == NULL) return;
	BITMAPFILEHEADER bf = { 0 };
	bf.bfType = 0x4D42;  // "BM"
	bf.bfOffBits = sizeof(bf) + dwInfo;
	bf.bfSize = bf.bfOffBits + (DWORD) Bits.size();
	fwrite( &bf, sizeof(bf), 1, f );
	fwrite( pInfo, dwInfo, 1, f );
	fwrite( &Bits[0], Bits.size(), 1, f );
	fclose( f );
}

// Shows the primary in the game window; true when Direct3D did it (it also
// waits for the display then).
bool Present() {
	DWORD w, h, bpp;
	LONG pitch;
	HWND hWnd;
	{
		AutoLock lock;
		hWnd = g_hWnd;
		if (g_pPrimary == NULL || hWnd == NULL) return false;
		w = min( (DWORD) g_view.cx, g_pPrimary->Width() );
		h = min( (DWORD) g_view.cy, g_pPrimary->Height() );
		const Surface *pShow = g_pPrimary;
		if (g_bHD && g_pPrimary->Hi() != NULL) pShow = g_pPrimary->Hi(), w *= 2, h *= 2;
		bpp = pShow->Bpp(); pitch = pShow->Pitch();
		g_Frame.assign( pShow->Bits(), pShow->Bits() + (size_t) pitch * h );
	}

	struct { BITMAPINFOHEADER h; DWORD masks[3]; } bmi;
	::ZeroMemory( &bmi, sizeof(bmi) );
	bmi.h.biSize = sizeof(BITMAPINFOHEADER);
	bmi.h.biWidth = (LONG) (pitch / (LONG) (bpp / 8));
	bmi.h.biHeight = -(LONG) h;
	bmi.h.biPlanes = 1;
	bmi.h.biBitCount = (WORD) bpp;
	bmi.h.biCompression = BI_BITFIELDS;
	DDPIXELFORMAT pf = PixelFormat( bpp );
	bmi.masks[0] = pf.dwRBitMask; bmi.masks[1] = pf.dwGBitMask; bmi.masks[2] = pf.dwBBitMask;
	DumpFrame( &bmi, sizeof(bmi), g_Frame );

	if (!::IsWindowVisible( hWnd ) || ::IsIconic( hWnd )) return false;

	RECT rcClient, v = ViewRect( hWnd, w, h );
	if (D3DPresent::Show( hWnd, &g_Frame[0], pitch, w, h, bpp, v )) return true;
	::GetClientRect( hWnd, &rcClient );
	// no DCX_CLIPCHILDREN: the game's child windows are drawn by the game itself
	HDC hDC = ::GetDCEx( hWnd, NULL, DCX_CACHE | DCX_CLIPSIBLINGS );
	if (hDC == NULL) return false;
	::PatBlt( hDC, 0, 0, rcClient.right, v.top, BLACKNESS );
	::PatBlt( hDC, 0, v.bottom, rcClient.right, rcClient.bottom - v.bottom, BLACKNESS );
	::PatBlt( hDC, 0, v.top, v.left, v.bottom - v.top, BLACKNESS );
	::PatBlt( hDC, v.right, v.top, rcClient.right - v.right, v.bottom - v.top, BLACKNESS );
	::SetStretchBltMode( hDC, COLORONCOLOR );
	::StretchDIBits( hDC, v.left, v.top, v.right - v.left, v.bottom - v.top, 0, 0, w, h,
		&g_Frame[0], (BITMAPINFO *) &bmi, DIB_RGB_COLORS, SRCCOPY );
	::ReleaseDC( hWnd, hDC );
	return false;
}

// The game's buttons and dialogs are real windows placed in logical screen
// coordinates, and the game reads the cursor with GetCursorPos. Keeping the
// real cursor inside the top-left logical rectangle of the screen lets Windows
// route clicks and capture as it did when the display mode was 640x480; the
// game draws its own cursor, scaled with the rest of the screen. Windows drops
// the clip on every activation change, so it is applied again whenever one of
// our windows is in front.
void ClipCursorToScreen() {
	HWND hWnd;
	RECT rc;
	{
		AutoLock lock;
		hWnd = g_hWnd;
		rc.left = 0; rc.top = 0;
		rc.right = min( (DWORD) g_view.cx, g_modeWidth );
		rc.bottom = min( (DWORD) g_view.cy, g_modeHeight );
	}
	DWORD dwPid = 0;
	::GetWindowThreadProcessId( ::GetForegroundWindow(), &dwPid );
	if (hWnd == NULL || dwPid != ::GetCurrentProcessId() || ::IsIconic( hWnd )) return;
	if (g_bEditor) {
		// the cursor goes to the editor's windows too, and the screen is shown 1:1
		RECT rcClip;
		if (::GetClipCursor( &rcClip ) && !::EqualRect( &rcClip, &g_rcUnclipped )) ::ClipCursor( NULL );
		return;
	}
	::MapWindowPoints( hWnd, NULL, (LPPOINT) &rc, 2 );
	RECT rcClip;
	if (!::GetClipCursor( &rcClip ) || !::EqualRect( &rc, &rcClip )) ::ClipCursor( &rc );
}

unsigned __stdcall PresentThread( void * ) {
	bool bD3D = false;  // Direct3D paces the frames itself
	while (!g_lStop) {
		// redraw when the primary changed, and now and then anyway in case
		// Windows painted over the window
		::WaitForSingleObject( g_hDirty, 100 );
		if (g_lStop) break;
		UpdateView();
		ClipCursorToScreen();
		if (!bD3D) ::DwmFlush();
		bD3D = Present();
	}
	D3DPresent::Shutdown();
	::ClipCursor( NULL );
	return 0;
}

// The game window covers its monitor whatever size the game asks for.
WNDPROC g_pOldWndProc = NULL;

LRESULT CALLBACK FrameWndProc( HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam ) {
	if (msg == WM_WINDOWPOSCHANGING && hWnd == g_hWnd && !(::GetWindowLong( hWnd, GWL_STYLE ) & WS_MINIMIZE)) {
		WINDOWPOS *pPos = (WINDOWPOS *) lParam;
		MONITORINFO mi = { sizeof(mi) };
		::GetMonitorInfo( ::MonitorFromWindow( hWnd, MONITOR_DEFAULTTOPRIMARY ), &mi );
		pPos->x = mi.rcMonitor.left; pPos->y = mi.rcMonitor.top;
		pPos->cx = mi.rcMonitor.right - mi.rcMonitor.left;
		pPos->cy = mi.rcMonitor.bottom - mi.rcMonitor.top;
		pPos->flags &= ~(SWP_NOMOVE | SWP_NOSIZE);
	}
	LRESULT lResult = ::CallWindowProc( g_pOldWndProc, hWnd, msg, wParam, lParam );
	if (msg == WM_PAINT || msg == WM_ERASEBKGND || msg == WM_SIZE) MarkDirty();
	return lResult;
}

void StartPresenting( HWND hWnd ) {
	AutoLock lock;
	g_iExclusive++;
	if (g_hWnd != hWnd) {
		g_hWnd = hWnd;
		if (g_pOldWndProc == NULL)
			g_pOldWndProc = (WNDPROC) ::SetWindowLongPtr( hWnd, GWLP_WNDPROC, (LONG_PTR) FrameWndProc );
	}
	if (g_hPresentThread == NULL) {
		g_lStop = 0;
		if (g_hDirty == NULL) g_hDirty = ::CreateEvent( NULL, FALSE, FALSE, NULL );
		g_hPresentThread = (HANDLE) _beginthreadex( NULL, 0, PresentThread, NULL, 0, NULL );
	}
}

void StopPresenting() {
	HANDLE hThread = NULL;
	{
		AutoLock lock;
		if (--g_iExclusive > 0) return;
		hThread = g_hPresentThread;
		g_hPresentThread = NULL;
		g_lStop = 1;
	}
	if (hThread != NULL) {
		::SetEvent( g_hDirty );
		::WaitForSingleObject( hThread, INFINITE );
		::CloseHandle( hThread );
	}
}

// ---------------------------------------------------------------------------
// DirectDraw object: one object behind both the v1 and the v2 interface

class DirectDraw : public IDirectDraw, public IDirectDraw2 {
public:
	DirectDraw() : m_lRef( 1 ), m_bExclusive( false ), m_pPrimary( NULL ) {}
	~DirectDraw() {
		if (m_bExclusive) SetCooperativeLevel( NULL, DDSCL_NORMAL );
		// the game may keep a primary alive after its DirectDraw object
		AutoLock lock;
		if (m_pPrimary != NULL) m_pPrimary->SetOwner( NULL );
	}

	STDMETHOD(QueryInterface)( REFIID riid, LPVOID *ppv ) {
		if (riid == IID_IUnknown || riid == IID_IDirectDraw) *ppv = static_cast<IDirectDraw *>( this );
		else if (riid == IID_IDirectDraw2) *ppv = static_cast<IDirectDraw2 *>( this );
		else { *ppv = NULL; return E_NOINTERFACE; }
		AddRef();
		return S_OK;
	}
	STDMETHOD_(ULONG, AddRef)() { return ::InterlockedIncrement( &m_lRef ); }
	STDMETHOD_(ULONG, Release)() {
		ULONG l = ::InterlockedDecrement( &m_lRef );
		if (l == 0) delete this;
		return l;
	}

	STDMETHOD(CreatePalette)( DWORD, LPPALETTEENTRY pEntries, LPDIRECTDRAWPALETTE *ppPal, IUnknown * ) {
		*ppPal = new Palette( pEntries );
		return DD_OK;
	}
	STDMETHOD(CreateSurface)( LPDDSURFACEDESC pDesc, LPDIRECTDRAWSURFACE *ppSurf, IUnknown * ) {
		AutoLock lock;
		*ppSurf = NULL;
		DWORD caps = (pDesc->dwFlags & DDSD_CAPS) ? pDesc->ddsCaps.dwCaps : 0;
		if (!(caps & DDSCAPS_SYSTEMMEMORY)) caps |= DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM;
		Surface *pSurf;
		if (caps & DDSCAPS_PRIMARYSURFACE) {
			if (m_pPrimary != NULL) return DDERR_PRIMARYSURFACEALREADYEXISTS;
			bool bFlip = (caps & DDSCAPS_FLIP) && (pDesc->dwFlags & DDSD_BACKBUFFERCOUNT)
				&& pDesc->dwBackBufferCount > 0;
			if (bFlip) caps |= DDSCAPS_FRONTBUFFER;
			pSurf = new Surface( g_modeWidth, g_modeHeight, g_modeBpp, caps | DDSCAPS_VISIBLE );
			if (bFlip) {
				DWORD backCaps = (caps & ~(DDSCAPS_PRIMARYSURFACE | DDSCAPS_FRONTBUFFER)) | DDSCAPS_BACKBUFFER;
				Surface *pBack = new Surface( g_modeWidth, g_modeHeight, g_modeBpp, backCaps );
				if (!pBack->IsValid()) { pBack->V1()->Release(); pSurf->V1()->Release(); return DDERR_OUTOFMEMORY; }
				pBack->Track();
				pSurf->AttachBack( pBack );
			}
		} else {
			if ((pDesc->dwFlags & (DDSD_WIDTH | DDSD_HEIGHT)) != (DDSD_WIDTH | DDSD_HEIGHT)
				|| pDesc->dwWidth == 0 || pDesc->dwHeight == 0) return DDERR_INVALIDPARAMS;
			DWORD bpp = g_modeBpp;
			if (pDesc->dwFlags & DDSD_PIXELFORMAT) {
				bpp = pDesc->ddpfPixelFormat.dwRGBBitCount;
				if (bpp != 16 && bpp != 32) return DDERR_INVALIDPIXELFORMAT;
			}
			pSurf = new Surface( pDesc->dwWidth, pDesc->dwHeight, bpp, caps );
		}
		if (!pSurf->IsValid()) { pSurf->V1()->Release(); return DDERR_OUTOFMEMORY; }
		pSurf->Track();
		if (caps & DDSCAPS_PRIMARYSURFACE) {
			m_pPrimary = pSurf;
			pSurf->SetOwner( &m_pPrimary );
			if (m_bExclusive) g_pPrimary = pSurf;
		}
		*ppSurf = (LPDIRECTDRAWSURFACE) pSurf->V1();
		return DD_OK;
	}
	STDMETHOD(SetCooperativeLevel)( HWND hWnd, DWORD dwFlags ) {
		// When the game switches colour depth for the movie it keeps two
		// DirectDraw objects, each with its own primary: show the primary of
		// the one that took exclusive mode last.
		bool bExclusive = (dwFlags & DDSCL_EXCLUSIVE) != 0;
		if (bExclusive && !m_bExclusive) {
			StartPresenting( hWnd );
			AutoLock lock;
			g_pPrimary = m_pPrimary;
		} else if (!bExclusive && m_bExclusive) {
			{
				AutoLock lock;
				if (g_pPrimary == m_pPrimary) g_pPrimary = NULL;
			}
			StopPresenting();
		}
		m_bExclusive = bExclusive;
		MarkDirty();
		return DD_OK;
	}
	STDMETHOD(SetDisplayMode)( DWORD w, DWORD h, DWORD bpp ) {
		if (bpp != 16 && bpp != 32) return DDERR_INVALIDMODE;
		AutoLock lock;
		g_modeWidth = w; g_modeHeight = h; g_modeBpp = bpp;
		return DD_OK;
	}
	STDMETHOD(SetDisplayMode)( DWORD w, DWORD h, DWORD bpp, DWORD, DWORD ) { return SetDisplayMode( w, h, bpp ); }
	STDMETHOD(RestoreDisplayMode)() { return DD_OK; }
	STDMETHOD(GetDisplayMode)( LPDDSURFACEDESC pDesc ) {
		::ZeroMemory( pDesc, sizeof(DDSURFACEDESC) );
		pDesc->dwSize = sizeof(DDSURFACEDESC);
		pDesc->dwFlags = DDSD_WIDTH | DDSD_HEIGHT | DDSD_PIXELFORMAT;
		pDesc->dwWidth = g_modeWidth; pDesc->dwHeight = g_modeHeight;
		pDesc->ddpfPixelFormat = PixelFormat( g_modeBpp );
		return DD_OK;
	}
	STDMETHOD(GetAvailableVidMem)( LPDDSCAPS, LPDWORD pTotal, LPDWORD pFree ) {
		// plenty: the game then keeps its surfaces in "video" memory
		if (pTotal) *pTotal = 0xC0000000;
		if (pFree) *pFree = 0xC0000000;
		return DD_OK;
	}
	STDMETHOD(WaitForVerticalBlank)( DWORD, HANDLE ) { ::DwmFlush(); return DD_OK; }
	STDMETHOD(GetCaps)( LPDDCAPS pDriver, LPDDCAPS pHel ) {
		if (pDriver) { DWORD s = pDriver->dwSize; ::ZeroMemory( pDriver, s ); pDriver->dwSize = s; }
		if (pHel) { DWORD s = pHel->dwSize; ::ZeroMemory( pHel, s ); pHel->dwSize = s; }
		return DD_OK;
	}

	// not used by the game
	STDMETHOD(Compact)() { return DD_OK; }
	STDMETHOD(CreateClipper)( DWORD, LPDIRECTDRAWCLIPPER *, IUnknown * ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(DuplicateSurface)( LPDIRECTDRAWSURFACE, LPDIRECTDRAWSURFACE * ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(EnumDisplayModes)( DWORD, LPDDSURFACEDESC, LPVOID, LPDDENUMMODESCALLBACK ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(EnumSurfaces)( DWORD, LPDDSURFACEDESC, LPVOID, LPDDENUMSURFACESCALLBACK ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(FlipToGDISurface)() { return DD_OK; }
	STDMETHOD(GetFourCCCodes)( LPDWORD pNum, LPDWORD ) { *pNum = 0; return DD_OK; }
	STDMETHOD(GetGDISurface)( LPDIRECTDRAWSURFACE * ) { return DDERR_NOTFOUND; }
	STDMETHOD(GetMonitorFrequency)( LPDWORD pFreq ) { *pFreq = 60; return DD_OK; }
	STDMETHOD(GetScanLine)( LPDWORD ) { return DDERR_UNSUPPORTED; }
	STDMETHOD(GetVerticalBlankStatus)( LPBOOL pb ) { *pb = FALSE; return DD_OK; }
	STDMETHOD(Initialize)( GUID * ) { return DDERR_ALREADYINITIALIZED; }

private:
	LONG m_lRef;
	bool m_bExclusive;
	Surface *m_pPrimary;
};

} // namespace

// ---------------------------------------------------------------------------

HRESULT SoftDrawCreate( LPDIRECTDRAW *ppDD ) {
	*ppDD = static_cast<IDirectDraw *>( new DirectDraw );
	return DD_OK;
}

SIZE SoftDrawGetView() {
	UpdateView();
	AutoLock lock;
	return g_view;
}

void SoftDrawPerfTick( LONGLONG llStart ) {
	if (g_perf.f == NULL) return;
	AutoLock lock;
	const LONGLONG ll = PerfNow() - llStart;
	g_perf.llTick += ll;
	g_perf.llTickMax = max( g_perf.llTickMax, ll );
	g_perf.dwTicks++;
}

void SoftDrawSetEditor( bool bOn ) {
	AutoLock lock;
	if (g_bEditor == bOn) return;
	g_bEditor = bOn;
	if (bOn) {
		::ClipCursor( NULL );
		::GetClipCursor( &g_rcUnclipped );
	}
	MarkDirty();
}

void SoftDrawSetView( int w, int h ) {
	AutoLock lock;
	if (g_viewWanted.cx == w && g_viewWanted.cy == h) return;
	g_viewWanted.cx = w; g_viewWanted.cy = h;
	MarkDirty();
}

void SoftDrawSetHD( bool bOn ) {
	AutoLock lock;
	if (g_bHD == bOn) return;
	g_bHD = bOn;
	for (Surface *p = g_pAll; p != NULL; p = p->NextAll()) p->DropHi();
	MarkDirty();
}

void SoftDrawSetHiSource( LPDIRECTDRAWSURFACE2 pSurf, const char *szFile, int x, int y, int iLight ) {
	AutoLock lock;
	Surface *p = Surface::From( pSurf );
	if (p != NULL) p->SetHiSource( szFile, x, y, iLight );
}

bool SoftDrawSetMode( int w, int h ) {
	AutoLock lock;
	if (g_pPrimary != NULL && !g_pPrimary->Resize( w, h )) return false;
	g_modeWidth = w; g_modeHeight = h;
	MarkDirty();
	return true;
}
