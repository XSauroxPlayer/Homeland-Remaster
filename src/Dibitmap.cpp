//-----------------------------------------------------------------
// DIBitmap Object
// C++ Source - DIBitmap.cpp
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Inclusions
//-----------------------------------------------------------------
#include "stdafx.h"
#include "Homeland.h"
//-----------------------------------------------------------------
#include "DIBitmap.h"
#include "DIBPal.h"
#include "BMInfo.h"
#include "FileErrors.h"
#include "colors.h"
#include "Settings.h"

//-----------------------------------------------------------------
// MFC Debugging Support
//-----------------------------------------------------------------

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//#define DIB_DEBUG
//-----------------------------------------------------------------
// One-to-One BITMAPINFO Struct
//-----------------------------------------------------------------
struct BITMAPINFO_1TO1
{
  BITMAPINFOHEADER  bmiHeader;
  WORD              bmiColors[256];

                    BITMAPINFO_1TO1(const BITMAPINFOHEADER &bmih);
                    operator BITMAPINFO*()
                      { return (BITMAPINFO*)this; }
};

BITMAPINFO_1TO1::BITMAPINFO_1TO1(const BITMAPINFOHEADER
  &bmihToCopy)
{
  ::CopyMemory(&bmiHeader, &bmihToCopy, sizeof(BITMAPINFOHEADER));
  for (int i = 0; i < 256; i++)
    bmiColors[i] = i;
}

//-----------------------------------------------------------------
// CDIBitmap Static Member Variables
//-----------------------------------------------------------------
CDIBPalette* CDIBitmap::m_pPalette = NULL;

//-----------------------------------------------------------------
// CDIBitmap Public Constructor(s)/Destructor
//-----------------------------------------------------------------
CDIBitmap::CDIBitmap()
  : m_hBitmap(NULL), m_pbiInfo(NULL), m_pBits(NULL), m_LineSize(0), m_iTransColorIndex( -1 ), m_iMissing( 0 )
{
}

CDIBitmap::CDIBitmap(CDC* pdc, const CString &sFileName, BOOL
  bRemapToPal)
  : m_hBitmap(NULL),  m_pbiInfo(NULL), m_pBits(NULL), m_LineSize(0), m_iTransColorIndex( -1 ), m_iMissing( 0 )
{
	int ok;
	try {
		ok = Create(pdc, sFileName, bRemapToPal) ;
	}
	catch (CFileException *e) {
		FileError( e );
	}
	app_assert( ok );
}

CDIBitmap::CDIBitmap(CDC* pdc, UINT uiResID, HMODULE hmod, BOOL
  bRemapToPal)
  : m_hBitmap(NULL), m_pbiInfo(NULL), m_pBits(NULL), m_iTransColorIndex( -1 ), m_iMissing( 0 )
{
	int ok = Create(pdc, uiResID, hmod, bRemapToPal);
	//app_assert( ok );
}

static int iDIBs;

CDIBitmap::~CDIBitmap()
{
	Free();
}

//-----------------------------------------------------------------
// CDIBitmap Public Methods
//-----------------------------------------------------------------
BOOL
CDIBitmap::Create(CDC* pdc, const CString &sFileName, BOOL bRemapToPal)
{
	// Free any previous DIB info
	Free();

	// Open the DIB file
 	try {
		CFile fileDIB(sFileName, CFile::modeRead);
		if (!fileDIB) {
			app_assert( FALSE /*File not opened*/ );
			return FALSE;
		}
		//if (!fileDIB.Open(sFileName, CFile::modeRead))
			//return FALSE;

		// Read the file header
		DWORD dwBytesRead = fileDIB.Read(&m_Header, sizeof(BITMAPFILEHEADER));
		if (dwBytesRead != sizeof(BITMAPFILEHEADER) || m_Header.bfType !=	0x4D42)
			return FALSE;

		// Read and verify the DIB information
		m_pbiInfo = (PBITMAPINFO)(new BITMAPINFO_N<256>);
		if (m_pbiInfo) {
			dwBytesRead = fileDIB.Read(m_pbiInfo, sizeof (BITMAPINFOHEADER));
			if (dwBytesRead != sizeof(BITMAPINFOHEADER)) {
				Free();
				return FALSE;
			}

			// CDIBitmap only supports 8 bpp (256 color) images
			if (m_pbiInfo->bmiHeader.biBitCount == 8) {

				// CDIBitmap does not support compression methods
				app_assert(m_pbiInfo->bmiHeader.biCompression == BI_RGB);

				int nColors = m_pbiInfo->bmiHeader.biClrUsed;
				if (nColors == 0)
					nColors = m_pbiInfo->bmiHeader.biClrUsed = 256;
				m_LineSize = (m_pbiInfo->bmiHeader.biWidth + 3) & ~3;
				if (m_pbiInfo->bmiHeader.biSizeImage == 0) {
					LONG h = m_pbiInfo->bmiHeader.biHeight;
					if (h < 0L) h = -h;
					m_pbiInfo->bmiHeader.biSizeImage = m_LineSize * h;
				}
				::ZeroMemory(m_pbiInfo->bmiColors, 256 * sizeof(RGBQUAD));

				// Skip (forward or backward) to the color info, if necessary
				if (m_pbiInfo->bmiHeader.biSize != sizeof(BITMAPINFOHEADER))
					fileDIB.Seek(m_pbiInfo->bmiHeader.biSize - sizeof (BITMAPINFOHEADER), 
					CFile::current);

				// Read the color info
				fileDIB.Read(m_pbiInfo->bmiColors, nColors * sizeof(RGBQUAD));

				// Install (select and realize) our palette
				if (!InstallPalette(pdc)) return FALSE;

				// Create a BITMAPINFO struct with a one-to-one color mapping
				BITMAPINFO_1TO1 bi1To1(m_pbiInfo->bmiHeader);

				// Get an HBITMAP using CreateDIBSection and copy image bits
				m_hBitmap = ::CreateDIBSection(pdc->GetSafeHdc(), bi1To1,
					DIB_PAL_COLORS, (PVOID*)&m_pBits, 0, 0);
				if (m_hBitmap && m_pBits) {
#ifdef DIB_DEBUG
					// check static count
					iDIBs++;
					TRACE("++ DIB: %d\n", iDIBs );
#endif

					fileDIB.Seek(m_Header.bfOffBits, CFile::begin);
					fileDIB.Read(m_pBits, GetImageSize());

					SetTransColorIndex();

					if (bRemapToPal) RemapToPalette();
					fileDIB.Close();
					return TRUE;
				}
			} else if (m_pbiInfo->bmiHeader.biBitCount == 24) {
				// CDIBitmap does not support compression methods
				app_assert(m_pbiInfo->bmiHeader.biCompression == BI_RGB);

				int nColors = m_pbiInfo->bmiHeader.biClrUsed;
				if (nColors == 0)
					nColors = m_pbiInfo->bmiHeader.biClrUsed = 256;
				m_LineSize = ((m_pbiInfo->bmiHeader.biWidth*3 + 3) & ~3);
				if (m_pbiInfo->bmiHeader.biSizeImage == 0) {
					LONG h = m_pbiInfo->bmiHeader.biHeight;
					if (h < 0L) h = -h;
					m_pbiInfo->bmiHeader.biSizeImage = m_LineSize * h;
				}

				// Create a BITMAPINFO struct with a one-to-one color mapping
				BITMAPINFO_1TO1 bi1To1(m_pbiInfo->bmiHeader);

				// Get an HBITMAP using CreateDIBSection and copy image bits
				m_hBitmap = ::CreateDIBSection(pdc->GetSafeHdc(), bi1To1,
					DIB_PAL_COLORS, (PVOID*)&m_pBits, 0, 0);
				if (m_hBitmap && m_pBits) {
#ifdef DIB_DEBUG
					// check static count
					iDIBs++;
					TRACE("++ DIB: %d\n", iDIBs );
#endif

					fileDIB.Seek(m_Header.bfOffBits, CFile::begin);
					fileDIB.Read(m_pBits, GetImageSize());

					SetTransColorIndex();

					//if (bRemapToPal) RemapToPalette();
					fileDIB.Close();
					return TRUE;
				}

			}

			// Something went wrong, cleanup everything
			fileDIB.Close();
			Free();
			return FALSE;
		} else {
			AfxMessageBox( "Low on Resources.  Close some applications and try again.");
			PostQuitMessage( 0 );
		}
	}
 	catch (CFileException *e) {
		FileError( e );
	}
	return FALSE;
}
  
//-----------------------------------------------------------------
// CDIBitmap Public Methods
//-----------------------------------------------------------------
BOOL
CDIBitmap::Save(const CString &sFileName )
{
	// Open the DIB file
 	try {
		CFile fileDIB(sFileName, CFile::modeWrite);
		if (!fileDIB) {
			app_assert( FALSE /*File not opened*/ );
			return FALSE;
		}
		//if (!fileDIB.Open(sFileName, CFile::modeRead))
			//return FALSE;

		// Write the file header
		m_Header.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD);
		fileDIB.Write(&m_Header, sizeof(BITMAPFILEHEADER));
		if (m_Header.bfType != 0x4D42)
			return FALSE;

		// Read and verify the DIB information
		if (m_pbiInfo) {
			m_pbiInfo->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);

			fileDIB.Write(m_pbiInfo, sizeof(BITMAPINFOHEADER));

			// CDIBitmap only supports 8 bpp (256 color) images
			app_assert(m_pbiInfo->bmiHeader.biBitCount == 8);

			// CDIBitmap does not support compression methods
			app_assert(m_pbiInfo->bmiHeader.biCompression == BI_RGB);

			// Write the color info
			fileDIB.Write(m_pbiInfo->bmiColors, 256 * sizeof(RGBQUAD));

			if (m_hBitmap && m_pBits) {
				//fileDIB.Seek(m_Header.bfOffBits, CFile::begin);
				fileDIB.Write(m_pBits, GetImageSize());

				fileDIB.Close();
				return TRUE;
			}

			// Something went wrong, cleanup everything
			fileDIB.Close();
			Free();
			return FALSE;
		}
	}
 	catch (CFileException *e) {
		FileError( e );
	}
	return FALSE;
}
  

BOOL
CDIBitmap::Create(CDC* pdc, UINT uiResID, HMODULE hmod, BOOL bRemapToPal)
{
	// remaster: a picture with words has its translation in Lang\<language>\res\<ID>.bmp
	// (tools/langimg.py), a BMP of the same depth as the resource
	{
		CString szRes;
		szRes.Format( "%sres\\%u.bmp", (LPCSTR) GetGameDir(), uiResID );
		const CString szLang = LangFile( szRes );
		if (szLang != szRes && Create( pdc, szLang, bRemapToPal )) return TRUE;
	}

	// Free any previous DIB info
	Free();

	// Find the DIB resource
	HRSRC hresInfo = ::FindResource(hmod, MAKEINTRESOURCE(uiResID), RT_BITMAP);
	if (!hresInfo) {
		m_iMissing = 1;
		return FALSE;
	}

	// Load the DIB resource
	HGLOBAL hmemBitmap = ::LoadResource(hmod, hresInfo);
	if (!hmemBitmap)
	{
		::FreeResource(hmemBitmap);
		return FALSE;
	}

	// Lock the resource and read info
	PBYTE pBitmapImage = (PBYTE)::LockResource(hmemBitmap);
	if (!pBitmapImage)
	{
		::FreeResource(hmemBitmap);
		return FALSE;
	}

	// Copy and verify the DIB information
	PBITMAPINFO pbiInfo = (PBITMAPINFO)pBitmapImage;

	m_pbiInfo = (PBITMAPINFO)(new BITMAPINFO_N<256>);
	if (m_pbiInfo) {
		::ZeroMemory(m_pbiInfo, sizeof(BITMAPINFO_N<256>));
		::CopyMemory(&m_pbiInfo->bmiHeader, &pbiInfo->bmiHeader, sizeof(m_pbiInfo->bmiHeader));

		// CDIBitmap only supports 8 bpp (256 color) images
		if (m_pbiInfo->bmiHeader.biBitCount == 8) {

			app_assert(pbiInfo->bmiHeader.biCompression == BI_RGB);

			int nColors = pbiInfo->bmiHeader.biClrUsed;
			if (nColors == 0) nColors = 256;
			m_pbiInfo->bmiHeader.biClrUsed = nColors;
			m_LineSize = (m_pbiInfo->bmiHeader.biWidth + 3) & ~3;
			if (m_pbiInfo->bmiHeader.biSizeImage == 0)
			{
				LONG  h = m_pbiInfo->bmiHeader.biHeight;
				if (h < 0L)
				h = -h;
				m_pbiInfo->bmiHeader.biSizeImage = m_LineSize * h;
			}

			// Copy the color info
			::CopyMemory(m_pbiInfo->bmiColors, (LPSTR)pbiInfo +
			pbiInfo->bmiHeader.biSize, nColors * sizeof(RGBQUAD));

			// Install (select and realize) our palette
			if (!InstallPalette(pdc)) {
				::FreeResource(hmemBitmap);
				return FALSE;
			}

			// Create a BITMAPINFO struct with a one-to-one color mapping
			BITMAPINFO_1TO1 bi1To1(m_pbiInfo->bmiHeader);

			// Get an HBITMAP using CreateDIBSection and copy image bits
			m_hBitmap = ::CreateDIBSection(pdc->GetSafeHdc(), bi1To1, DIB_PAL_COLORS, (PVOID*)&m_pBits, 0, 0);
			if (m_hBitmap && m_pBits) {
#ifdef DIB_DEBUG
				// check static count
				iDIBs++;
				TRACE("++ DIB: %d\n", iDIBs );
#endif

				const PBYTE pBits = pBitmapImage + pbiInfo->bmiHeader.biSize
						  + nColors * sizeof(RGBQUAD);
				::CopyMemory(m_pBits, pBits, GetImageSize());

				SetTransColorIndex();

				if (bRemapToPal) RemapToPalette();
				// (Unlock and) free resource
				UnlockResource(hmemBitmap);
				::FreeResource(hmemBitmap);
				return TRUE;
			}
		} else if (m_pbiInfo->bmiHeader.biBitCount == 24) {
			// CDIBitmap does not support compression methods
			app_assert(m_pbiInfo->bmiHeader.biCompression == BI_RGB);

			m_LineSize = ((m_pbiInfo->bmiHeader.biWidth*3 + 3) & ~3);
			if (m_pbiInfo->bmiHeader.biSizeImage == 0) {
				LONG h = m_pbiInfo->bmiHeader.biHeight;
				if (h < 0L) h = -h;
				m_pbiInfo->bmiHeader.biSizeImage = m_LineSize * h;
			}

			// Create a BITMAPINFO struct with a one-to-one color mapping
			BITMAPINFO_1TO1 bi1To1(m_pbiInfo->bmiHeader);

			// Get an HBITMAP using CreateDIBSection and copy image bits
			m_hBitmap = ::CreateDIBSection(pdc->GetSafeHdc(), bi1To1,
				DIB_PAL_COLORS, (PVOID*)&m_pBits, 0, 0);
			if (m_hBitmap && m_pBits) {
				// check static count
#ifdef DIB_DEBUG
				iDIBs++;
				TRACE("++ DIB: %d\n", iDIBs );
#endif

				const PBYTE pBits = pBitmapImage + pbiInfo->bmiHeader.biSize
						  + 0 * sizeof(RGBQUAD);
				::CopyMemory(m_pBits, pBits, GetImageSize());

				SetTransColorIndex();

				//if (bRemapToPal) RemapToPalette();
				UnlockResource(hmemBitmap);
				::FreeResource(hmemBitmap);
				return TRUE;
			}
		}
	} else {
		AfxMessageBox( "Low on Resources.  Close some applications and try again.");
		PostQuitMessage( 0 );
	}

	// Something went wrong, cleanup everything
	Free();
	if (pBitmapImage) UnlockResource(hmemBitmap);
	if (hmemBitmap) ::FreeResource(hmemBitmap);
	return FALSE;
}

void
CDIBitmap::Draw(CDC* pdc, CPoint ptDest, BOOL bInstallPal)
{
  // Create a rectangle for the whole DIB and draw
  CRect rcDIB(0, 0, GetWidth(), GetHeight());
  Draw(pdc, ptDest, rcDIB, bInstallPal);
}

void
CDIBitmap::Draw(CDC* pdc, CPoint ptDest, CRect rcSrc, BOOL
  bInstallPal)
{
  if (m_hBitmap)
  {
    // Create a memory DC
    CDC dcMem;
    dcMem.CreateCompatibleDC(pdc);

    // Install the palette
    if (bInstallPal)
      InstallPalette(pdc);

    // Select the DIB into the DC
    HBITMAP hbmOld = (HBITMAP)dcMem.SelectObject(m_hBitmap);

    // Draw and cleanup
    pdc->BitBlt(ptDest.x, ptDest.y, rcSrc.Width(), rcSrc.Height(),
      &dcMem, rcSrc.left, rcSrc.top, SRCCOPY);
    dcMem.SelectObject(hbmOld);
  }
}

void
CDIBitmap::Blit(BYTE *pDest, int nDestPitch, int x, int y, int
  nWidth, int nHeight) const
{
  const BYTE* pSource;
  int         nSourcePitch;
  
  if (GetHeight() > 0)
  {
    pSource = m_pBits + (GetHeight() - y - 1) * GetLineSize() + x;
    nSourcePitch = -GetLineSize();
  }
  else
  {
    pSource = m_pBits + y * GetLineSize() + x;
    nSourcePitch = GetLineSize();
  }

  for (; nHeight; --nHeight)
  {
    ::CopyMemory(pDest, pSource, nWidth);
    pDest += nDestPitch;
    pSource += nSourcePitch;
  }
}

BOOL
CDIBitmap::GetPaletteEntries(PALETTEENTRY vpeToBeFilled[]) const
{
  // Get the number of colors
  DWORD dwColors = GetNumColors();
  if (0 == dwColors)
    return FALSE;

  // Get a pointer to the the DIB's color table
  const RGBQUAD* vRGB = m_pbiInfo->bmiColors;
  for (DWORD i = 0; i < dwColors; i++)
  {
    vpeToBeFilled[i].peRed = vRGB[i].rgbRed;
    vpeToBeFilled[i].peGreen = vRGB[i].rgbGreen;
    vpeToBeFilled[i].peBlue = vRGB[i].rgbBlue;
    vpeToBeFilled[i].peFlags = 0;
  }

  return TRUE;
}

UINT
CDIBitmap::GetTransColorIndex() const
{
	if (GetBitCount() == 24) 
		return m_iTransColorIndex24;

	return m_iTransColorIndex;
}

void 
CDIBitmap::SetTransColorIndex( int iColor )
{
	if (iColor == -1 && m_iTransColorIndex == -1) {
		if (m_pBits != NULL) {
			if (GetBitCount() == 8)
				m_iTransColorIndex = *m_pBits;
			else if (GetBitCount() == 24) {
				int b1 = (int) m_pBits[2], b2 = (int) m_pBits[1], b3 = (int) m_pBits[0];
				m_iTransColorIndex = m_iTransColorIndex24 = 
					((( b3 << 16 ) & 0x00FF0000) | ((b2 << 8 ) & 0x0000FF00) | b1) & 0x00FFFFFF;
				DWORD iBlue = m_iTransColorIndex24; 
				iBlue = (iBlue >> 16) & 0xFF;
				DWORD iGreen = m_iTransColorIndex24; 
				iGreen = (iGreen >> 8) & 0xFF;
				DWORD iRed = m_iTransColorIndex24 & 0xFF;  
				iRed = iRed >> rgb16.Amount.rgbRed;  
				iGreen = iGreen >> rgb16.Amount.rgbGreen;  
				iBlue = iBlue >> rgb16.Amount.rgbBlue;  
				iRed &= rgb16.depth.rgbRed;
				iGreen &= rgb16.depth.rgbGreen;
				iBlue &= rgb16.depth.rgbBlue;
				m_iTransColorIndex = (((iRed << rgb16.Position.rgbRed) & rgb16.BitMask.rgbRed)|
					   ((iGreen << rgb16.Position.rgbGreen)& rgb16.BitMask.rgbGreen)|
					   ((iBlue << rgb16.Position.rgbBlue)& rgb16.BitMask.rgbBlue)) & 0xFFFF;
			}
		}
	}
	else if (iColor != -1) {
		if (m_pbiInfo != NULL && GetBitCount() == 24) {
			if (iColor == m_iTransColorIndex24) {
				int b1 = (int) m_pBits[2], b2 = (int) m_pBits[1], b3 = (int) m_pBits[0];
				m_iTransColorIndex = m_iTransColorIndex24 = 
					((( b3 << 16 ) & 0x00FF0000) | ((b2 << 8 ) & 0x0000FF00) | b1) & 0x00FFFFFF;
				DWORD iBlue = m_iTransColorIndex24;  iBlue = (iBlue >> 16) & 0xFF;
				DWORD iGreen = m_iTransColorIndex24;  iGreen = (iGreen >> 8) & 0xFF;
				DWORD iRed = m_iTransColorIndex24 & 0xFF;  
				iRed = iRed >> rgb16.Amount.rgbRed;  
				iGreen = iGreen >> rgb16.Amount.rgbGreen;  
				iBlue = iBlue >> rgb16.Amount.rgbBlue;  
				iRed &= rgb16.depth.rgbRed;
				iGreen &= rgb16.depth.rgbGreen;
				iBlue &= rgb16.depth.rgbBlue;
				m_iTransColorIndex = (((iRed << rgb16.Position.rgbRed) & rgb16.BitMask.rgbRed)|
					   ((iGreen << rgb16.Position.rgbGreen)& rgb16.BitMask.rgbGreen)|
					   ((iBlue << rgb16.Position.rgbBlue)& rgb16.BitMask.rgbBlue)) & 0xFFFF;
			} else {
				m_iTransColorIndex = iColor;
				/*
				CString msg;
				msg.Format( "TCI3 %d, %d", m_iTransColorIndex, m_iTransColorIndex24 );
				DDMessageBox( msg );
				*/
			}
		} else {
			m_iTransColorIndex = iColor;
			m_iTransColorIndex24 = 0x00FF0000; // blue
		}
	}
}

void
CDIBitmap::CleanupPalette()
{
  if (m_pPalette)
  {
    delete m_pPalette;
    m_pPalette = NULL;
  }
}

//-----------------------------------------------------------------
// CDIBitmap Protected Methods
//-----------------------------------------------------------------
void
CDIBitmap::Free()
{
  if (m_hBitmap)
  {
#ifdef DIB_DEBUG
	// check static count
	iDIBs--;
	TRACE("-- DIB: %d\n", iDIBs );
#endif

    DeleteObject(m_hBitmap);
    m_hBitmap = NULL;
    m_pBits = NULL;
  }

  if (m_pbiInfo)
  {
    delete (BITMAPINFO_N<256>*)m_pbiInfo;
    m_pbiInfo = NULL;
  }
}

void
CDIBitmap::FreeBitmap()
{
  if (m_hBitmap)
  {
#ifdef DIB_DEBUG
	// check static count
	iDIBs--;
	TRACE("-- DIB: %d\n", iDIBs );
#endif

    DeleteObject(m_hBitmap);
    m_hBitmap = NULL;
    m_pBits = NULL;
  }
}

BOOL
CDIBitmap::InstallPalette(CDC* pdc)
{
  app_assert(m_pbiInfo);
  app_assert(pdc);
  if (m_pbiInfo && pdc)
  {
    if (NULL == m_pPalette)
    {
      m_pPalette = new CDIBPalette(*this);
      if (!m_pPalette->MakeIdentity())
        return FALSE;
    }
    if (m_pPalette)
    {
      //pdc->SelectPalette(m_pPalette, FALSE);
      //pdc->RealizePalette();
      return TRUE;
    }
  }

  return FALSE;
}

BOOL
CDIBitmap::RemapToPalette()
{
  if (m_pPalette && m_pbiInfo && m_pBits)
  {
    BYTE      byMap[256];
    DWORD     dwColors = GetNumColors();
    int    i;

	int &iTrans = m_iTransColorIndex;
	// top 5 colors will are palette-chaning colors (water/fire)
	// leave these alone.
	app_assert( m_pPalette != NULL );

    for (i = 0; i < (int) dwColors; i++)
    {
      RGBQUAD &rgb = m_pbiInfo->bmiColors[i];
	  //if (i == 244 && rgb.rgbGreen ==0  && rgb.rgbRed == 255 && rgb.rgbBlue == 0)
	//	  byMap[i] = (BYTE) i;
	  //else if (i==245 && rgb.rgbGreen ==255 && rgb.rgbRed == 0 && rgb.rgbBlue == 0)
	//	  byMap[i] = (BYTE) i;
      //else
	  {
		  if (i == iTrans) byMap[i] = i;
		  else byMap[i] = m_pPalette->GetNearestPaletteIndex(
			PALETTERGB(rgb.rgbRed, rgb.rgbGreen, rgb.rgbBlue));
		  if (i != iTrans && byMap[i] == iTrans) byMap[i] = CBLACK; // make it dark
	  }
	  //if (byMap[i] >= 240 && byMap[i] <= 245) byMap[i] = CBLACK; // remap blanks to zero
    }

    PBYTE pBits = m_pBits;
	int iSize = (int) GetImageSize();
    for (i = 0; i < iSize; i++, pBits++)
      *pBits = byMap[*pBits];
    return TRUE;
  }

  return FALSE;
}

BOOL
CDIBitmap::RemapToPalette( const int &iDel, const int &iSteps )
{
  if (m_pPalette && m_pbiInfo && m_pBits)
  {
    BYTE      byMap[256];
    DWORD     dwColors = GetNumColors();
    int    i;

	int &iTrans = m_iTransColorIndex;

	// top 5 colors will are palette-chaning colors (water/fire)
	// leave these alone.
	app_assert( m_pPalette != NULL );

    for (i = 0; i < (int) dwColors; i++)
    {
	  RGBQUAD &rgb = m_pbiInfo->bmiColors[i];
	  //if (i == 244 && rgb.rgbGreen ==0  && rgb.rgbRed == 255 && rgb.rgbBlue == 0)
	//	  byMap[i] = (BYTE) i;
	  //else if (i==245 && rgb.rgbGreen ==255 && rgb.rgbRed == 0 && rgb.rgbBlue == 0)
	//	  byMap[i] = (BYTE) i;
      //else 
	  {
		  if (i==iTrans) byMap[i] = i;
		  else {
			  if (i==140) {
				  i = 140;
			  }
			  int iRed = rgb.rgbRed;
			  int iGreen = rgb.rgbGreen;
			  int iBlue = rgb.rgbBlue;
			  byMap[i] = m_pPalette->GetNearestPaletteIndex(
					PALETTERGB( 
						(BYTE) ((iRed * (iSteps - iDel)) / iSteps), 
						(BYTE) ((iGreen * (iSteps - iDel)) / iSteps), 
						(BYTE) ((iBlue * (iSteps - iDel)) / iSteps)
					)
				);
		  }
		  if (i != iTrans && byMap[i] == iTrans) byMap[i] = CBLACK; // make it dark
	  }
	  //if (byMap[i] >= 240 && byMap[i] <= 245) byMap[i] = CBLACK; // remap blanks to zero
    }

    PBYTE pBits = m_pBits;
	int iSize = (int) GetImageSize();
    for (i = 0; i < iSize; i++, pBits++)
      *pBits = byMap[*pBits];
    return TRUE;
  }

  return FALSE;
}
