//-----------------------------------------------------------------
// DIBimap Object
// C++ Header - DIBitmap.h
//-----------------------------------------------------------------

#ifndef __DIBITMAP_H__
#define __DIBITMAP_H__

//-----------------------------------------------------------------
// Inclusions
//-----------------------------------------------------------------
#include <MMSystem.h>
#include "assert.h"

//-----------------------------------------------------------------
// Forward Declarations
//-----------------------------------------------------------------
class CDIBPalette;
class Image;
class Land;

//-----------------------------------------------------------------
// CDIBitmap Class - DIB Object
//-----------------------------------------------------------------
class CDIBitmap : public CObject
{
  // Public Constructor(s)/Destructor
public:
                CDIBitmap();
                CDIBitmap(CDC* pdc, const CString& sFileName, BOOL
                  bRemapToPal = TRUE);
                CDIBitmap(CDC* pdc, UINT uiResID, HMODULE hmod =
                  AfxGetInstanceHandle(), BOOL bRemapToPal = TRUE);
  virtual       ~CDIBitmap();

  // Public Methods
public:
  BOOL          Create(CDC* pdc, const CString& sFileName, BOOL
                  bRemapToPal = TRUE);
  BOOL          Create(CDC* pdc, UINT uiResID, HMODULE hmod =
                  AfxGetInstanceHandle(), BOOL bRemapToPal = TRUE);
  BOOL			Save(const CString &sFileName );
  void          Draw(CDC* pdc, CPoint ptDest = CPoint(0, 0), BOOL
                  bInstallPalette = TRUE);
  void          Draw(CDC* pdc, CPoint ptDest, CRect rcSrc, BOOL
                  bInstallPalette = TRUE);
  void          Blit(BYTE *pDest, int nDestPitch, int x, int y,
                  int nWidth, int nHeight) const;
  BOOL          GetPaletteEntries(PALETTEENTRY vpeToBeFilled[])
                  const;
  UINT          GetTransColorIndex() const;
  void			SetTransColorIndex( int iColor = -1 );
  LONG          GetWidth() const;
  LONG          GetHeight() const;
  DWORD         GetImageSize() const;
  DWORD         GetNumColors() const;
  LONG          GetLineSize() const;
  LONG          GetBitCount() const;
  static void   CleanupPalette();
  PBITMAPINFO	GetBitmapInfo() { return m_pbiInfo; }
  static CDIBPalette* m_pPalette;
  BOOL          RemapToPalette();
  BOOL			RemapToPalette( const int &iDel, const int &iSteps );
  void          Free();
  void			FreeBitmap();

  // Protected Methods
protected:
  BOOL          InstallPalette(CDC* pdc);
  int			m_iTransColorIndex;
  int			m_iTransColorIndex24;

  // Protected Data
protected:
  HBITMAP             m_hBitmap;
  BITMAPFILEHEADER	  m_Header;
public:
  PBYTE               m_pBits;
  PBITMAPINFO         m_pbiInfo;
  int				  m_iMissing;
protected:
  LONG                m_LineSize;

  // Friend Classes
  friend class CDIBPalette;
  friend class Image;
  friend class Land;
  friend class MapMaster;
};

//-----------------------------------------------------------------
// CDIBitmap Inline Public Methods
//-----------------------------------------------------------------
inline LONG
CDIBitmap::GetWidth() const
{
  app_assert(m_pbiInfo);
  return m_pbiInfo->bmiHeader.biWidth;
}

inline LONG
CDIBitmap::GetHeight() const
{
  app_assert(m_pbiInfo);
  return m_pbiInfo->bmiHeader.biHeight;
}

inline DWORD
CDIBitmap::GetImageSize() const
{
  app_assert(m_pbiInfo);
  return m_pbiInfo->bmiHeader.biSizeImage;
}

inline DWORD
CDIBitmap::GetNumColors() const
{
  app_assert(m_pbiInfo);
  return m_pbiInfo->bmiHeader.biClrUsed;
}

inline LONG
CDIBitmap::GetBitCount() const
{
  app_assert(m_pbiInfo);
  return m_pbiInfo->bmiHeader.biBitCount;
}

inline LONG
CDIBitmap::GetLineSize() const
{
  return m_LineSize;
}

#endif
