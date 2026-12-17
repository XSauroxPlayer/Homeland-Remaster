// Bitmap.cpp : Defines the Image function
//

#include "stdafx.h"
#include "Homeland.h"
#include "DIBitmap.h"
#include "Globals.h"
#include "MainFrm.h"
#include "DMouse.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "object.h"
#include "bitmap.h"

CPtrList Image::m_Images;

static Image m_Outline;
Image Image::m_Common;

void InitOutlineBitmap() {
	m_Outline.Set( 320, 300, 0, 0, 0, 1, 1 );
	Image::m_Common.Set( 640, 480, 0, 0, 0, 1, 1 );
	Image::m_pCommonSurf = Image::m_Common.m_pSurf[0].m_pDDSurface;
	Image::m_Bits[0] = 1;
	Image::m_Bits[1] = 2;
	Image::m_Bits[2] = 4;
	Image::m_Bits[3] = 8;
	Image::m_Bits[4] = 16;
	Image::m_Bits[5] = 32;
	Image::m_Bits[6] = 64;
	Image::m_Bits[7] = 128;
}

Image *Image::GetCommon() {
	return &m_Common;
}

SurfInfo::SurfInfo() {
	m_iFile = m_iDIB = 0;
	m_iWhichDIB = -1;
	m_pDDSurface = NULL;
	m_iStartX = m_iStartY = 0;
	m_iLight = m_iRed = m_iBlue = m_iGreen = 64;
}

SurfInfo::~SurfInfo() {
	if (m_pDDSurface != NULL) {
		int i;
		while (	i=m_pDDSurface->Release() > 0) {
			TRACE1("COUNT %d\n", i );
		}
		while (	i=m_pDDSurfOrig->Release() > 0) {
			TRACE1("COUNT %d\n", i );
		}
		//delete m_pDDSurface;
		m_pDDSurface = NULL;
	}
}

BYTE Image::m_Bits[8];

Image::Image() : 
	m_pSurf( NULL ), m_iTransColor( -1 ),
	m_bRemapPalette( TRUE ), m_iCommon( 0 ), m_dwBackgroundColor( 0 ),
	m_iPersistent( 0 ), m_pBits( NULL ), m_iWalkable( 0 )
{
	width = height = 0;
	whichx = whichy = 0;
	image_numx = image_numy = 1;
	obstacle = 0;
	copy = 0;
	m_iNumInUse = 0;
	m_iSurfaceCnt = 0;
	m_iWhichSurf = 0;
	hotx = hoty = hotz = 0;
	m_iSysMem = 0;
	m_iNoColorKey = 0;
	m_rcObstacle = NULL;
	m_iOutline = 0;
	m_id = 0;

	m_iTotShades = 1;
	m_szMinSurface = CSize( 0, 0 );
}

CRect &Image::GetObstacleRect() {
	return m_rcObstacle[ whichy * image_numx + whichx ];
}

void Image::SetSurfaceCnt( int iCnt ) {
	// add it to list
	if (!m_iOutline) {
		POSITION POS = m_Images.Find( this );
		if (POS == NULL) m_Images.AddHead( this );
	}

	if (m_pSurf != NULL) {
		delete [] m_pSurf;
		m_pSurf = NULL;
	}
	if (iCnt < 1) return;

	m_iSurfaceCnt = iCnt;
	m_pSurf = new SurfInfo [ m_iSurfaceCnt ];
	for (int i=0; i<m_iSurfaceCnt; i++) {
		m_pSurf[i].m_pDDSurface = NULL;
	}
}

void Image::SetCells( const int &ix, const int &iy ) { 
	image_numx = ix;  image_numy = iy; 
	if (m_rcObstacle != NULL) delete [] m_rcObstacle, m_rcObstacle = NULL;
	m_rcObstacle = new CRect [ image_numx * image_numy ];
	for (int i=0; i<image_numx * image_numy; i++) m_rcObstacle[ i ] = CRect( 0, 0, 0, 0);
}

void Image::SetShading( const int &iDelShades, const int &iTotShades ) {
	m_iTotShades = iTotShades;
	for (int i=0; i<m_iSurfaceCnt; i++) {
		if (iTotShades-1 > 0) 
			m_pSurf[i].m_iLight = ((iTotShades-i-1) << 6) / (iTotShades-1);
		else m_pSurf[i].m_iLight = 64; // one light level
		if (m_pSurf[i].m_iLight == 0) m_pSurf[i].m_iLight = 1; // dim light
	}

	m_bRemapPalette = FALSE;  // it'll remap during the shading
}

void Image::SetShading( const int &iWhich, const int &iLevel, const int & ) {
	m_pSurf[iWhich].m_iLight = iLevel;
}

extern void DDSurfaceCreateError( const HRESULT &hResult );
LPDDSURFACEVERSION Image::m_pCommonSurf;

BOOL Image::MakeSurface( const int &iWidth, const int &iHeight ) {

	if (m_iCommon) { // just use the common surface
		m_pSurf[m_iWhichSurf].m_pDDSurface = m_pCommonSurf;
	}
	// get pointer to direct draw
	LPDIRECTDRAW2 pDirectDraw = GetDD();

	// Create and set transparency for images with color key
	DDSURFACEDESC ddsdDesc;
	::ZeroMemory(&ddsdDesc, sizeof(ddsdDesc));
	ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
	ddsdDesc.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
	if (m_iSysMem) 
		ddsdDesc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
	else
		ddsdDesc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
	ddsdDesc.dwWidth = max( width*image_numx, (int) m_szMinSurface.cx );
	ddsdDesc.dwHeight = max( height*image_numy, (int) m_szMinSurface.cy );
	HRESULT hResult;

	/*
#define MEM_TEST
#ifdef MEM_TEST
	DWORD         dwTotal0; 
	DWORD         dwFree0; 
	hResult = pDirectDraw->GetAvailableVidMem(&ddsdDesc.ddsCaps, &dwTotal0, &dwFree0); 
	TRACE("Video Mem: %d of %d\n", dwFree0, dwTotal0 );

	MEMORYSTATUS memStat;

	// determine memory status
	memStat.dwLength = sizeof MEMORYSTATUS;
	GlobalMemoryStatus (&memStat);

    DWORD dwMemoryLoad;    // percent of memory in use 
    DWORD dwTotalPhys;     // bytes of physical memory 
    DWORD dwAvailPhys;     // free physical memory bytes 
    DWORD dwTotalPageFile; // bytes of paging file 
    DWORD dwAvailPageFile; // free bytes of paging file 
    DWORD dwTotalVirtual;  // user bytes of address space 
    DWORD dwAvailVirtual;  // free user bytes 
	TRACE( "%% in use %d, Phys %d of %d, Page %d of %d, Virtual %d of %d\n", 
		memStat.dwMemoryLoad,
		memStat.dwAvailPhys,
		memStat.dwTotalPhys,
		memStat.dwAvailPageFile,
		memStat.dwTotalPageFile,
		memStat.dwTotalVirtual,
		memStat.dwAvailVirtual 
		);

#endif
	*/

	if (!m_iSysMem) {
		DWORD         dwTotal; 
		DWORD         dwFree; 
		hResult = pDirectDraw->GetAvailableVidMem(&ddsdDesc.ddsCaps, &dwTotal, &dwFree); 
		if (hResult != DD_OK) {
			m_iSysMem = 1;
			ddsdDesc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
			//app_assert( FALSE /* Error checking available video memory */ );
			//return FALSE;
		}
		if (!m_iSysMem) {
			// rough guess on whether this is enough memory
			DWORD iSize = ((ddsdDesc.dwWidth>>3) + 1) * ((ddsdDesc.dwHeight>>3) + 1) << 7;  // was w>>(3+1)
			if (iSize >= dwFree) { // not enough room
				m_iSysMem = 1;
				ddsdDesc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
			}
		}
	}

	if ((hResult = pDirectDraw->
		  CreateSurface(&ddsdDesc, &m_pSurf[m_iWhichSurf].m_pDDSurfOrig, NULL)) != DD_OK) {
    	ddsdDesc.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
        if ((hResult = pDirectDraw->
	          CreateSurface(&ddsdDesc, &m_pSurf[m_iWhichSurf].m_pDDSurfOrig, NULL)) != DD_OK) {
		    m_pSurf = NULL;
		    DDSurfaceCreateError( hResult );	
		    return FALSE;
        }
	}

	/*
	{ // test memory
		for (int ol=0; ol<10; ol++) {
			DDSURFACEDESC ddsdDesc2;
			::ZeroMemory(&ddsdDesc2, sizeof(ddsdDesc));
			ddsdDesc2.dwSize = sizeof(DDSURFACEDESC);
			ddsdDesc2.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
			ddsdDesc2.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
			ddsdDesc2.dwWidth = 640;
			ddsdDesc2.dwHeight = 480;
			HRESULT hResult2;
			LPDIRECTDRAWSURFACE  lpSurf2 = NULL; 
			LPDIRECTDRAWSURFACE2  lpSurf22 = NULL; 
			if ((hResult2 = pDirectDraw->CreateSurface(&ddsdDesc2, &lpSurf2, NULL)) != DD_OK) {
				return FALSE;
			}

			if(lpSurf2->QueryInterface( IID_IDDSurfaceVersion, 
				(LPVOID *)&(lpSurf22)) != S_OK) {
				app_assert( FALSE );
				return FALSE;
			}
			int i;
			while (	i=lpSurf22->Release() > 0) {
				TRACE1("COUNT %d\n", i );
			}
			while (	i=lpSurf2->Release() > 0) {
				TRACE1("COUNT %d\n", i );
			}
		}
	}
	*/

	app_assert( m_pSurf[m_iWhichSurf].m_pDDSurfOrig != NULL );

	if(m_pSurf[m_iWhichSurf].m_pDDSurfOrig->QueryInterface( IID_IDDSurfaceVersion, 
		(LPVOID *)&(m_pSurf[m_iWhichSurf].m_pDDSurface)) != S_OK) {
		app_assert( FALSE /*Error converting DirectDraw Surface */ );
		return FALSE;
	}

	// get surface description to find what it made
	ddsdDesc.dwFlags |= DDSD_PIXELFORMAT;
	hResult = m_pSurf[m_iWhichSurf].m_pDDSurface->GetSurfaceDesc( &ddsdDesc );
	if (hResult != DD_OK) {
		app_assert( FALSE /* Error getting surface description */ );
		return FALSE;
	}
	m_iSysMem = ddsdDesc.ddsCaps.dwCaps & DDSCAPS_SYSTEMMEMORY;

	// get transparent color
	DDCOLORKEY ddck;
	if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
		if (m_pDIB.GetSize() > 0)	{
			m_pDIB[m_pSurf[m_iWhichSurf].m_iWhichDIB]->SetTransColorIndex( m_iTransColor );
			ddck.dwColorSpaceHighValue = 
				ddck.dwColorSpaceLowValue = m_iTransColor = m_pDIB[m_pSurf[m_iWhichSurf].m_iWhichDIB]->GetTransColorIndex();
		} else {
			ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
		}
	} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
		if (m_pDIB.GetSize() > 0)	{
			m_pDIB[m_pSurf[m_iWhichSurf].m_iWhichDIB]->SetTransColorIndex( m_iTransColor );
			DWORD dwColor = GetColor(m_iTransColor = m_pDIB[m_pSurf[m_iWhichSurf].m_iWhichDIB]->GetTransColorIndex(), m_pDIB[m_pSurf[m_iWhichSurf].m_iWhichDIB] );
			ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = dwColor;
			/*
			if (m_pDIB[m_pSurf[m_iWhichSurf].m_iWhichDIB]->GetBitCount() == 24) {
				CString msg;
				msg.Format( "TCIMS %d", dwColor );
				DDMessageBox( msg );
			}
			*/
		} else {
			ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
		}
	}

  if ((hResult=m_pSurf[m_iWhichSurf].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
	  if (hResult == DDERR_SURFACELOST) {
		  m_pSurf[m_iWhichSurf].m_pDDSurface->Restore();
		  if ((hResult=m_pSurf[m_iWhichSurf].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
			  app_assert( FALSE /*Error Setting ColorKey for DirectDraw Surface */ );
			  return FALSE;
		  }
	  }
  }

	return TRUE;
}

Image::Image( const Image &im ) {
	m_pSurf = im.m_pSurf; 
	m_iSurfaceCnt = im.m_iSurfaceCnt;
	m_iWhichSurf = 0;
	width = im.width;
	height = im.height;
	hotx = im.hotx;  
	hoty = im.hoty;
	m_id = im.m_id;
	image_numx = im.image_numx;
	image_numy = im.image_numy;
	whichx = im.whichx;
	whichy = im.whichy;
	obstacle = im.obstacle;
	m_pDIB.Append( im.m_pDIB );
	copy = 1;
	m_iNumInUse = 0;
	m_szMinSurface = im.m_szMinSurface;
}

void Image::set(int w, int h, int hx, int hy, const UINT &id, int numx, int numy ) {

	// clear out the old one
	CDIBitmap *pDIB = NULL;
	/*
	if (m_pDIB.GetSize() > 0) {
		pDIB = m_pDIB[0];
		m_pDIB.RemoveAt( 0 );
		if (pDIB != NULL) delete pDIB, pDIB = NULL;
	}
	*/

	Set( w, h, hx, hy, id, numx, numy ); // create m_pDIB
	// never need to DirectDrawInit()... don't need a surface

	//SetSurfaceCnt( 1 );

	width = w;
	height = h;
	hotx = hx;  hoty = hy;
	image_numx = numx;
	image_numy = numy;
	if (m_rcObstacle != NULL) delete [] m_rcObstacle, m_rcObstacle = NULL;
	m_rcObstacle = new CRect [ image_numx * image_numy ];
	m_id = id;
	//char pixel;

	if (m_id == 0) return; // just allocate space

	// get rid of mouse while reading from file
	//CWaitCursor wait_cursor;


	pDIB = m_pDIB[0];
	
	if (pDIB->m_pBits == NULL) {
		CDC dcScreen;
		dcScreen.CreateCompatibleDC(NULL);

		pDIB->Create( &dcScreen, m_id, AfxGetInstanceHandle(), m_bRemapPalette ); 
		if ( pDIB == NULL) {
			app_assert( FALSE /* Error creating DIBitmap */ );
			return;
		}
	}


	int wide = pDIB->GetLineSize();
	int high = height * image_numy; 

	/*
	if (m_pBits == NULL) {
		m_pBits = new BYTE [ pDIB->GetLineSize() * pDIB->GetHeight() ];
		ZeroMemory( m_pBits, pDIB->GetLineSize() * pDIB->GetHeight() );
	}
	*/

	if (obstacle) {
		int mx, my;
		for (mx=0; mx<image_numx; mx++) { // iterate thru each image
			for (my=0; my<image_numy; my++) {
				m_rcObstacle[my*image_numx + mx] = CRect( width, height, 0, 0 );
				CRect &rcObstacle = m_rcObstacle[my*image_numx + mx];
				for (int i=0; i<height; i++) {
					int mi = my * height + i;
					for (int j=0; j<width; j++) {
						int mj = mx * width + j;
						if (pDIB->m_pBits[mi*wide + mj] != pDIB->m_iTransColorIndex) {
							if (pDIB->m_pBits[mi*wide + mj]==3) {
								m_iWalkable = 3;
							}
							if (pDIB->m_pBits[mi*wide + mj]==2) {
								m_iWalkable = 2;
							}
							CPoint pt(j, height-i-1);
							pt -= CPoint( hotx, hoty );
							pt.x += pt.y;
							if (pt.x < rcObstacle.left) rcObstacle.left = pt.x;
							if (pt.x > rcObstacle.right) rcObstacle.right = pt.x;
							if (pt.y > rcObstacle.bottom) rcObstacle.bottom = pt.y;
							if (pt.y < rcObstacle.top) rcObstacle.top = pt.y;
							//m_pBits[(mi*wide + mj) / 8] |= m_Bits[ (mi*wide + mj) % 8 ];
						}
					}
				}
			}
		}
	}

	//app_assert( pDIB != NULL );
	//pDIB->FreeBitmap();

}


void Image::SetObstacle( int w, int h, int hx, int hy ) {
	for (int mx=0; mx<image_numx; mx++) { // iterate thru each image
		for (int my=0; my<image_numy; my++) {
			m_rcObstacle[my*image_numx + mx] = CRect( width, height, 0, 0 );
			CRect &rcObstacle = m_rcObstacle[my*image_numx + mx];
			if (w < h) {
				int iW2 = w / 2;
				int iHx = hx - (h - hy);
				int iHy = hy - (h - iW2);
				rcObstacle = CRect( -iHx, -iHy, -iHx + iW2, -iHy + iW2 );
			} else {
				int iDel = w - h;
				if (iDel < 5 && w > 10) iDel = 5;
				rcObstacle = CRect( iDel-hx,h-iDel-hy, w-iDel-hx, h-hy );
			}
		}
	}
	obstacle = 2;
}

void Image::SetObstacleRect( const CRect &rcObs ) {
	for (int mx=0; mx<image_numx; mx++) { // iterate thru each image
		for (int my=0; my<image_numy; my++) {
			m_rcObstacle[my*image_numx + mx] = rcObs;
		}
	}
	obstacle = 2;
}

Image &Image::operator=(const Image &im) {
	m_iSurfaceCnt = im.m_iSurfaceCnt;
	copy = 1;
	SetSurfaceCnt( m_iSurfaceCnt );
	m_iWhichSurf = 0;
	for (int i=0; i<m_iSurfaceCnt; i++) {
		m_pSurf[i] = im.m_pSurf[i];
	}
	width = im.width;
	height = im.height;
	hotx = im.hotx;  
	hoty = im.hoty;
	m_id = im.m_id;
	image_numx = im.image_numx;
	image_numy = im.image_numy;
	whichx = im.whichx;
	whichy = im.whichy;
	//m_pDIB = NULL; //im.m_pDIB;

	return *this;
}

int Image::in(const CPoint3D &offset, const int &iWhichImageX, const int &iWhichImageY) {
	int iWhichY = iWhichImageY;
	if (iWhichY > image_numy-1) iWhichY = image_numy - 1;
	int dx = offset.x, dy = offset.y;
	dx -= dy;
	dx += hotx;  dy += hoty;  dy += hotz;
	if (offset.z != 0) {
		dy -= offset.z;
	}
	//int dx = xa - pm.x + hotx, dy = ya - pm.y + hoty;
	if (dx < 0 || dx >= width) return 0;
	if (dy < 0 || dy >= height) return 0; 
	int &iDIB = m_pSurf[ m_iWhichSurf ].m_iWhichDIB;
	if (iDIB >= 0 && m_pDIB[iDIB]->m_iMissing) return 0;

	if (obstacle==2) {
		dx -= hotx;
		dy -= hoty;
		dx += dy;
		return m_rcObstacle[ iWhichY * image_numx + iWhichImageX ].PtInRect( CPoint( dx, dy ) );
	} else if (obstacle==1) {
		// dc bitmap bits
		int index;
		index=m_pDIB[0]->m_pBits[(m_pDIB[0]->GetHeight() - (dy+iWhichY*height) - 1)
			*m_pDIB[0]->GetLineSize() + iWhichImageX*width + dx];
		if (index != m_iTransColor) return index;
		else return 0;
		
		// return index - m_iTransColor;
	} else { // for DIB
		/*
		int iMult = ( m_pDIB[0]->GetBitCount() == 8 ) ? 1 : 3;
		int iByte = (m_pDIB[iDIB]->GetHeight() - (dy+iWhichY*height) - 1)
			*m_pDIB[iDIB]->GetLineSize() / iMult + iWhichImageX*width + dx;
		*/
		int iByte = (height- dy - 1)
			*width + dx;
		if (m_pBits[ iByte / 8 ] & m_Bits[ iByte % 8]) return 1;
		return 0;

		/*
		int index;
		int iMult = ( m_pDIB[0]->GetBitCount() == 8 ) ? 1 : 3;
		BYTE *address = &m_pDIB[0]->m_pBits[(m_pDIB[0]->GetHeight() - (dy+iWhichY*height) - 1)
			*m_pDIB[0]->GetLineSize() + (iWhichImageX*width + dx) * iMult];
		if (iMult==1) {
			index=*address;
		} else {
			index = (address[0] << 16) | (address[1] << 8) | (address[2]);
		}
		return index - m_iTransColor;
		*/
	}
}

int Image::IsInSquare(const CPoint3D &offset) {
	int dx = offset.x, dy = offset.y;
	dx -= dy;
	dx += hotx;  dy += hoty;  dy += hotz;
	if (offset.z != 0) {
		dy -= offset.z;
	}
	//int dx = xa - pm.x + hotx, dy = ya - pm.y + hoty;
	if (dx < 0 || dx >= width) return 0;
	if (dy < 0 || dy >= height) return 0; 
	return 1;
}

int Image::put(LPDDSURFACEVERSION pDDDstSurface, const CPoint3D &p0, const CRect &rScreen, 
			   const int &iWhichImageX, const int &iWhichImageY, int iOutline, int iSysMem ) {
	int iWhichY = iWhichImageY;
	if (iWhichY > image_numy-1) iWhichY = image_numy - 1;
	CRect rcSrc(iWhichImageX*width, iWhichY*height, (iWhichImageX+1)*width, (iWhichY+1)*height );
	return put( pDDDstSurface, p0, rScreen, rcSrc, iOutline, iSysMem );
}

int Image::put(LPDDSURFACEVERSION pDDDstSurface, CPoint3D p, const CRect &rScreen, 
			   CRect rcSrc, const int &iOutline, const int &iSysMem ) {

	p.x -= hotx;
	p.y -= hoty;
	p.y -= (p.z + hotz);
	//TRACE("Blitting -- ");

	// clip the rectangle
	int iRight = p.x+rcSrc.Width();
	int iBottom = p.y+rcSrc.Height();
	if (p.x < rScreen.left) {
		rcSrc.left -= (p.x - rScreen.left);
		p.x = rScreen.left;
	} else if (p.x >= rScreen.right) return FALSE;
	if (iRight > rScreen.right) {
		rcSrc.right -= iRight - (rScreen.right);
	} else if (iRight < rScreen.left) return FALSE;
	if (p.y < rScreen.top) {
		rcSrc.top -= (p.y - rScreen.top);
		p.y = rScreen.top;
	} else if (p.y > rScreen.bottom) return FALSE;
	if (iBottom > rScreen.bottom) {
		rcSrc.bottom -= iBottom - (rScreen.bottom);
	} else if (iBottom < rScreen.top) return FALSE;

	/*
	// clip the rectangle
	CRect rcDest(p.x, p.y, p.x+rcSrc.Width(), p.y+rcSrc.Height() );
	if (rcDest.left < rScreen.left) {
		rcSrc.left -= (rcDest.left - rScreen.left);
		p.x = rcDest.left = rScreen.left;
	} else if (rcDest.left >= rScreen.right) return FALSE;
	if (rcDest.right > rScreen.right) {
		rcSrc.right -= rcDest.right - (rScreen.right);
		rcDest.right = rScreen.right;
	} else if (rcDest.right < rScreen.left) return FALSE;
	if (rcDest.top < rScreen.top) {
		rcSrc.top -= (rcDest.top - rScreen.top);
		p.y = rcDest.top = rScreen.top;
	} else if (rcDest.top > rScreen.bottom) return FALSE;
	if (rcDest.bottom > rScreen.bottom) {
		rcSrc.bottom -= rcDest.bottom - (rScreen.bottom);
		rcDest.bottom = rScreen.bottom ;
	} else if (rcDest.bottom < rScreen.top) return FALSE;
	*/

	if (rcSrc.Width() <= 0 || rcSrc.Height() <= 0) return FALSE;

	return putNoClip( pDDDstSurface, p, rcSrc, iOutline, iSysMem );
}

int Image::putNoClip(LPDDSURFACEVERSION pDDDstSurface, const CPoint3D &p,
		   const CRect &rcSrc, const int &iOutline, const int &iSysMem ) {

	app_assert(m_pSurf != NULL /*in Image::putNoClip*/);
	int &iDIB = m_pSurf[ m_iWhichSurf ].m_iWhichDIB;
	if (iDIB >= 0 && m_pDIB[iDIB]->m_iMissing) return 0;

	if (iOutline) {
		// create a temporary new surface
		// get transparent color
		m_Outline.m_iOutline = 1;
		int iWidth = rcSrc.Width();
		int iHeight = rcSrc.Height();
		app_assert( iWidth <= 320 );
		app_assert( iHeight <= 300 );
		//TRACE3("SystemMem %d %d %d\n", m_Outline.m_iSysMem, m_iSysMem, iSysMem );

		DDSURFACEDESC ddsdDesc;
		ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
		ddsdDesc.dwFlags = DDSD_PIXELFORMAT;
		if (m_Outline.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
			app_assert( FALSE );
			return FALSE;
		}

		DWORD dwBackground;
		DDCOLORKEY ddck;

		if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
			if (m_pDIB.GetSize() > 0)	{
				dwBackground = ddck.dwColorSpaceHighValue = 
					ddck.dwColorSpaceLowValue = m_iTransColor = m_pDIB[iDIB]->GetTransColorIndex();
			} else {
				ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = m_dwBackgroundColor;
			}
		} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
			if (m_pDIB.GetSize() > 0)	{
				DWORD dwColor = GetColor( m_iTransColor = m_pDIB[iDIB]->GetTransColorIndex(), m_pDIB[iDIB] );
				dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = dwColor;
			} else {
				dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = m_dwBackgroundColor;
			}
		}

		HRESULT hResult;
		if ((hResult=m_Outline.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
			if (hResult != DD_OK) {
				m_Outline.m_pSurf[0].m_pDDSurface->Restore();
				hResult=m_Outline.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck);
			}
			if (hResult != DD_OK) {
				app_assert( FALSE );
				return FALSE;
			}
		}

		// blit image onto new memory
		CRect rcDest( 0, 0, iWidth, iHeight );

		int iSaveNoColorKey = m_iNoColorKey;
		m_iNoColorKey = 1; // for blit to new surface
		HRESULT hrOutline = put( m_Outline.m_pSurf[0].m_pDDSurface, CPoint3D(hotx,hoty,-hotz), rcDest, rcSrc, 
			0, m_Outline.m_iSysMem );
		//TRACE1("putting orig surface on outline surface %d\n", hrOutline );
		m_iNoColorKey = iSaveNoColorKey;

		if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
			DDSURFACEDESC ddsdDesc2;
			ddsdDesc2.dwSize = sizeof(DDSURFACEDESC);
			if ((hResult=m_Outline.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc2, DDLOCK_WAIT, NULL)) != DD_OK) 
				return FALSE;
			BYTE *pPixelsTemp = (BYTE*)ddsdDesc2.lpSurface;
			int iLineSize2 = ddsdDesc2.lPitch;

			// allocate memory
			//BYTE *pSave = new BYTE [ iLineSize * rcSrc.Height() ];
			BYTE *pSave2 = new BYTE [ iLineSize2 * iHeight ];

			// copy to temp memory
			BYTE *pPixelLine = pPixelsTemp;
			BYTE *pSaveLine = pSave2;
			for (int i=0; i<iHeight; i++) {
				::CopyMemory( pSaveLine, pPixelLine, iWidth );  // *2 b/c bytes, not WORDS
				pSaveLine += iWidth;
				pPixelLine += iLineSize2;

			}
			//::CopyMemory( pSave2, pPixelsTemp, iLineSize2 * rcSrc.Height() );

			// unlock surfaces
			if ((hResult = m_Outline.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;

			// go thru and draw outline
			BYTE iColor = iOutline;
			for (i=0; i<iWidth; i++) {
				for (int j=0; j<iHeight; j++) {
					BYTE b = pSave2[i+j*iLineSize2];
					if (b!=(BYTE) dwBackground && b!=iColor) {
						// this is an opaque bit, so try setting those around it
						for (int i2=i-1; i2<i+2; i2++) {
							int iDel=(i2<=i) ? i2-i+1 : i-i2+1;
							if (i2 < 0 || i2 >= rcSrc.Width()) continue;
							for (int j2=j-iDel; j2<j+iDel+1; j2++) {
								if (j2 < 0 || j2 >= rcSrc.Height()) continue;
								BYTE b2 = pSave2[i2+j2*iLineSize2];
 								if (b2 == (BYTE) dwBackground) b2 = iColor;
								pSave2[i2 + j2*iLineSize2] = b2;
							}
						}
					} 
				}
			}

			// lock image
			DDSURFACEDESC ddsdDesc3;
			::ZeroMemory(&ddsdDesc3, sizeof(ddsdDesc3));
			ddsdDesc3.dwSize = sizeof(DDSURFACEDESC);
			ddsdDesc3.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
	#ifdef DXDEBUG
			ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
	#else
			ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
	#endif
			if ((hResult=m_Outline.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc3, DDLOCK_WAIT, NULL)) != DD_OK) 
				return FALSE;
			pPixelsTemp = (BYTE*)ddsdDesc3.lpSurface;
			iLineSize2 = ddsdDesc3.lPitch;
			pPixelLine = pPixelsTemp;
			pSaveLine = pSave2;
			for (i=0; i<iHeight; i++) {
				::CopyMemory( pPixelLine, pSaveLine, iWidth );  // *2 b/c bytes, not WORDS
				pSaveLine += iWidth;
				pPixelLine += iLineSize2;

			}
			//::CopyMemory( pPixelsTemp, pSave2, iLineSize2 * iHeight );

			// unlock surfaces
			if ((hResult = m_Outline.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;
			// delete allocated memory.. should do this for the return FALSES above too
			delete [] pSave2;
		} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
			DDSURFACEDESC ddsdDesc2;
			ddsdDesc2.dwSize = sizeof(DDSURFACEDESC);
			if ((hResult=m_Outline.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc2, DDLOCK_WAIT, NULL)) != DD_OK) 
				return FALSE;
			WORD *pPixelsTemp = (WORD *) ddsdDesc2.lpSurface;
			int iLineSize2 = ddsdDesc2.lPitch >> 1;

			// allocate memory
			WORD *pSave2 = new WORD [ iWidth * iHeight ];

			// copy to temp memory
			WORD *pPixelLine = pPixelsTemp;
			WORD *pSaveLine = pSave2;
			for (int i=0; i<iHeight; i++) {
				::CopyMemory( pSaveLine, pPixelLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
				pSaveLine += iWidth;
				pPixelLine += iLineSize2;

			}
			//::CopyMemory( pSave2, pPixelsTemp, iLineSize2 * iHeight * 2 );

			// unlock surfaces
			if ((hResult = m_Outline.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;

			// go thru and draw outline
			WORD wColor = (WORD) GetColor( iOutline );
			if (wColor == dwBackground) wColor += 1;
			for (i=0; i<iWidth; i++) {
				for (int j=0; j<iHeight; j++) {
					WORD b = pSave2[i+j*iWidth];
					if (b!=(WORD)dwBackground && b!=wColor) {
						// this is an opaque bit, so try setting those around it
						for (int i2=i-1; i2<i+2; i2++) {
							int iDel=(i2<=i) ? i2-i+1 : i-i2+1;
							if (i2 < 0 || i2 >= iWidth) continue;
							for (int j2=j-iDel; j2<j+iDel+1; j2++) {
								if (j2 < 0 || j2 >= iHeight) continue;
								WORD b2 = pSave2[i2+j2*iWidth];
 								if (b2 == (WORD) dwBackground) b2 = wColor;
								pSave2[i2 + j2*iWidth] = b2;
							}
						}
					} 
				}
			}

			// lock image
			DDSURFACEDESC ddsdDesc3;
			::ZeroMemory(&ddsdDesc3, sizeof(ddsdDesc3));
			ddsdDesc3.dwSize = sizeof(DDSURFACEDESC);
			ddsdDesc3.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
	#ifdef DXDEBUG
			ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
	#else
			ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
	#endif
			if ((hResult=m_Outline.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc3, DDLOCK_WAIT, NULL)) != DD_OK) 
				return FALSE;
			pPixelsTemp = (WORD *) ddsdDesc3.lpSurface;
			iLineSize2 = ddsdDesc3.lPitch >> 1;
			// copy to temp memory
			pPixelLine = pPixelsTemp;
			pSaveLine = pSave2;
			for (i=0; i<iHeight; i++) {
				::CopyMemory( pPixelLine, pSaveLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
				pSaveLine += iWidth;
				pPixelLine += iLineSize2;

			}
			//::CopyMemory( pPixelsTemp, pSave2, iLineSize2 * iHeight * 2 );

			// unlock surfaces
			if ((hResult = m_Outline.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;
			// delete allocated memory.. should do this for the return FALSES above too
			delete [] pSave2;
		
		} else {
			// other bit counts
		}

		CRect rcSrcOutline( 0, 0, rcSrc.Width(), rcSrc.Height() );

		if (m_Outline.m_iSysMem || iSysMem) {
			// blit the outlines image to the screen
			//TRACE("Blt\n");
			rcDest = CRect( p.x, p.y, p.x+rcSrc.Width(), p.y+rcSrc.Height() );
			hResult = pDDDstSurface->Blt( rcDest, m_Outline.m_pSurf[0].m_pDDSurface, rcSrcOutline, 
				DDBLT_WAIT | DDBLT_KEYSRC, NULL);
			if (hResult == DDERR_SURFACELOST) { // restore surface and try again
				pDDDstSurface->Restore();
				m_Outline.m_pSurf[0].m_pDDSurface->Restore();
				hResult = pDDDstSurface->Blt( rcDest, m_Outline.m_pSurf[0].m_pDDSurface, rcSrcOutline, 
					DDBLT_WAIT | DDBLT_KEYSRC, NULL);
			}
		} else {
			hResult = pDDDstSurface->BltFast(p.x, p.y,
				m_Outline.m_pSurf[0].m_pDDSurface, rcDest, DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY);
			if (hResult != DD_OK) {
				switch( hResult ) {
				case DDERR_EXCEPTION:
					TRACE( "DDERR_EXCEPTION\n" );
					break;
				case DDERR_GENERIC:
					TRACE( "DDERR_GENERIC\n" );
					break;
				case DDERR_INVALIDOBJECT:
					TRACE( "DDERR_INVALIDOBJECT\n" );
					break;
				case DDERR_INVALIDPARAMS:
					TRACE( "DDERR_INVALIDPARAMS\n" );
					break;
				case DDERR_INVALIDRECT:
					TRACE( "DDERR_INVALIDRECT\n" );
					break;
				case DDERR_NOBLTHW:
					TRACE( "DDERR_NOBLTHW\n" );
					break;
				case DDERR_SURFACEBUSY:
					TRACE( "DDERR_SURFACEBUSY\n" );
					break;
				case DDERR_SURFACELOST:
					TRACE( "DDERR_SURFACELOST\n" );
					if (pDDDstSurface->IsLost() == DDERR_SURFACELOST) {
						TRACE("1st surface lost\n");
						if (pDDDstSurface->Restore() == DDERR_WRONGMODE) {
							CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
							pMainFrame->m_bActive = 0;
							GetMouse()->m_bActive = 0;
							GetMouse()->m_bShowCursor = 0;
							TRACE("TURNING OFF MOUSE 0.2\n");
							return 0;
						}
					}
					if (m_Outline.m_pSurf == NULL) TRACE("Here's the problem\n");
					if (m_Outline.m_pSurf[0].m_pDDSurface->IsLost() == DDERR_SURFACELOST) {
						TRACE("2nd surface lost\n");
						if (m_Outline.m_pSurf[0].m_pDDSurface->Restore() == DDERR_WRONGMODE) {
							CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
							pMainFrame->m_bActive = 0;
							GetMouse()->m_bActive = 0;
							GetMouse()->m_bShowCursor = 0;
							TRACE("TURNING OFF MOUSE 2\n");
							return 0;
						}
						DirectDrawInit();
					}
					hResult = pDDDstSurface->BltFast(p.x, p.y,
						m_Outline.m_pSurf[0].m_pDDSurface, rcDest, DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY);
					break;
				case DDERR_UNSUPPORTED:
					TRACE( "DDERR_UNSUPPORTED\n" );
					break;
				case DD_OK:
					break;
				default:
					TRACE( "Huh?\n" );
					break;
				}
			}
		}
		/*
		if (hResult != DD_OK) {
			app_assert( FALSE );
			return FALSE;
		}
		*/
		//TRACE1("putting outline surface %d\n", hResult );
		
		return hResult;
	}

	// Blit the current frame to the destination surface
	//app_assert((pDDDstSurface != NULL) && (m_pSurf[m_iWhichSurf] != NULL));

	HRESULT hResult;

	/*
	DDSURFACEDESC ddsdDesc;
	ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
	ddsdDesc.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
	hResult = pDDDstSurface->GetSurfaceDesc( &ddsdDesc );
	if (hResult != DD_OK) {
		TRACE("Error getting first surf desc.\n");
		//app_assert( FALSE  );
		//return FALSE;
	}
	int iNewSysMem = ddsdDesc.ddsCaps.dwCaps & DDSCAPS_SYSTEMMEMORY;
	hResult = m_pSurf[m_iWhichSurf]->GetSurfaceDesc( &ddsdDesc );
	if (hResult != DD_OK) {
		TRACE("Error getting second surf desc.\n");
		//app_assert( FALSE  );
		//return FALSE;
	}
	int iNewSysMem2 = ddsdDesc.ddsCaps.dwCaps & DDSCAPS_SYSTEMMEMORY;
	*/

	//TRACE("SysMem -- %d %d %d %d\n", m_iSysMem, iSysMem, iNewSysMem2, iNewSysMem );
	if (m_iSysMem || iSysMem) {
		DWORD dwColorKey = (m_iNoColorKey) ? DDBLT_WAIT :
			DDBLT_WAIT | DDBLT_KEYSRC;
		CRect rcDest(p.x, p.y, p.x+rcSrc.Width(), p.y+rcSrc.Height() );
		hResult = pDDDstSurface->Blt( rcDest, m_pSurf[m_iWhichSurf].m_pDDSurface, (CRect) rcSrc, 
			dwColorKey, NULL);
		if (hResult == DDERR_SURFACELOST) { // restore surface and try again
			if (pDDDstSurface->IsLost() == DDERR_SURFACELOST) {
				pDDDstSurface->Restore();
			} else {
				m_pSurf[m_iWhichSurf].m_pDDSurface->Restore();
				DirectDrawInit();
			}
			hResult = pDDDstSurface->Blt( rcDest, m_pSurf[m_iWhichSurf].m_pDDSurface, (CRect) rcSrc, 
				dwColorKey, NULL);
		}
		if (hResult != DD_OK) {
			switch( hResult ) {
			case DDERR_EXCEPTION:
				TRACE( "DDERR_EXCEPTION\n" );
				break;
			case DDERR_GENERIC:
				TRACE( "DDERR_GENERIC\n" );
				break;
			case DDERR_INVALIDOBJECT:
				TRACE( "DDERR_INVALIDOBJECT\n" );
				break;
			case DDERR_INVALIDPARAMS:
				TRACE( "DDERR_INVALIDPARAMS\n" );
				break;
			case DDERR_INVALIDRECT:
				TRACE( "DDERR_INVALIDRECT\n" );
				break;
			case DDERR_NOBLTHW:
				TRACE( "DDERR_NOBLTHW\n" );
				break;
			case DDERR_SURFACEBUSY:
				TRACE( "DDERR_SURFACEBUSY\n" );
				break;
			case DDERR_SURFACELOST:
				TRACE( "DDERR_SURFACELOST\n" );
				if (pDDDstSurface->IsLost() == DDERR_SURFACELOST) {
					TRACE("1st surface lost\n");
					if (pDDDstSurface->Restore() == DDERR_WRONGMODE) {
						CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
						pMainFrame->m_bActive = 0;
						GetMouse()->m_bActive = 0;
						GetMouse()->m_bShowCursor = 0;
						TRACE("TURNING OFF MOUSE .5\n");
						return 0;
					}
				}
				if (m_pSurf == NULL) TRACE("Here's the problem\n");
				if (m_pSurf[m_iWhichSurf].m_pDDSurface->IsLost() == DDERR_SURFACELOST) {
					TRACE("2nd surface lost\n");
					if (m_pSurf[m_iWhichSurf].m_pDDSurface->Restore() == DDERR_WRONGMODE) {
						CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
						pMainFrame->m_bActive = 0;
						GetMouse()->m_bActive = 0;
						GetMouse()->m_bShowCursor = 0;
						TRACE("TURNING OFF MOUSE\n");
						return 0;
					}
					DirectDrawInit();
				}
				hResult = pDDDstSurface->BltFast(p.x, p.y,
					m_pSurf[m_iWhichSurf].m_pDDSurface, (CRect) rcSrc, dwColorKey);
				break;
			case DDERR_UNSUPPORTED:
				TRACE( "DDERR_UNSUPPORTED\n" );
				break;
			case DD_OK:
				break;
			default:
				TRACE( "Huh?\n" );
				break;
			}
		}
	} else {
		DWORD dwColorKey = (m_iNoColorKey) ? DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY :
			DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY;
		//TRACE("color key %d\n", m_iNoColorKey );
		hResult = pDDDstSurface->BltFast(p.x, p.y,
			m_pSurf[m_iWhichSurf].m_pDDSurface, (CRect) rcSrc, dwColorKey);
		if (hResult != DD_OK) {
			switch( hResult ) {
			case DDERR_EXCEPTION:
				TRACE( "DDERR_EXCEPTION\n" );
				break;
			case DDERR_GENERIC:
				TRACE( "DDERR_GENERIC\n" );
				break;
			case DDERR_INVALIDOBJECT:
				TRACE( "DDERR_INVALIDOBJECT\n" );
				break;
			case DDERR_INVALIDPARAMS:
				TRACE( "DDERR_INVALIDPARAMS\n" );
				break;
			case DDERR_INVALIDRECT:
				TRACE( "DDERR_INVALIDRECT\n" );
				break;
			case DDERR_NOBLTHW:
				TRACE( "DDERR_NOBLTHW\n" );
				break;
			case DDERR_SURFACEBUSY:
				TRACE( "DDERR_SURFACEBUSY\n" );
				break;
			case DDERR_SURFACELOST:
				TRACE( "DDERR_SURFACELOST\n" );
				if (pDDDstSurface->IsLost() == DDERR_SURFACELOST) {
					TRACE("1st surface lost\n");
					if (pDDDstSurface->Restore() == DDERR_WRONGMODE) {
						CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
						pMainFrame->m_bActive = 0;
						GetMouse()->m_bActive = 0;
						GetMouse()->m_bShowCursor = 0;
						TRACE("TURNING OFF MOUSE .5\n");
						return 0;
					}
				}
				if (m_pSurf == NULL) TRACE("Here's the problem\n");
				if (m_pSurf[m_iWhichSurf].m_pDDSurface->IsLost() == DDERR_SURFACELOST) {
					TRACE("2nd surface lost\n");
					if (m_pSurf[m_iWhichSurf].m_pDDSurface->Restore() == DDERR_WRONGMODE) {
						CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
						pMainFrame->m_bActive = 0;
						GetMouse()->m_bActive = 0;
						GetMouse()->m_bShowCursor = 0;
						TRACE("TURNING OFF MOUSE\n");
						return 0;
					}
					DirectDrawInit();
				}
				hResult = pDDDstSurface->BltFast(p.x, p.y,
					m_pSurf[m_iWhichSurf].m_pDDSurface, (CRect) rcSrc, dwColorKey);
				break;
			case DDERR_UNSUPPORTED:
				TRACE( "DDERR_UNSUPPORTED\n" );
				break;
			case DD_OK:
				break;
			default:
				TRACE( "Huh?\n" );
				break;
			}
		}

	}

	if (hResult != DD_OK) {
		TRACE("Blitting problem\n");
	}

	return hResult;
}


Image::~Image() {
	if (m_pBits != NULL) delete [] m_pBits, m_pBits = NULL;

	if (m_iCommon) { // just use the common surface
		for (int i=0; i<m_iSurfaceCnt; i++) 
			m_pSurf[i].m_pDDSurface = NULL;
	}

	if (m_rcObstacle != NULL) delete[] m_rcObstacle;
	if (m_pDIB.GetSize() > 0 && !copy) {
		for (int i=0; i<m_pDIB.GetSize(); i++) {
			delete m_pDIB[ i ];
		}
	}

	// remove it from list
	if (!m_iOutline) {
		POSITION POS = m_Images.Find( this );
		if (POS != NULL) m_Images.RemoveAt( POS );
	}

	//release direct draw surfaces
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (m_pSurf != NULL) {
		if (pMainFrame != NULL && GetDD() != NULL) {
			for (int i=0; i<m_iSurfaceCnt; i++) {
				if (copy && m_pSurf[i].m_pDDSurface != NULL) m_pSurf[i].m_pDDSurface = NULL;
			}
		}
		delete [] m_pSurf;
	}
	m_pSurf = NULL;
	//if (hor != NULL) delete[] hor;
}