// RemasterMap.cpp : the map of the whole world in play, on the M key (remaster).
//
// The small map at the bottom of the screen shows only the cells in memory around the party. This
// one shows every place the party has seen (MapMaster::KnownWorld, kept by the game and saved with
// each world), in the small map's colours. The ground comes from the lands' bitmaps: the tail of
// each .lnd names its bitmap and where it lies, so no land has to be loaded. Unseen cells stay
// black. The game pauses while the map is up; M, Escape or a click closes it.

#include "stdafx.h"
#include "Homeland.h"
#include "defs.h"
#include "object.h"
#include "MainFrm.h"
#include "Globals.h"
#include "Map.h"
#include "Mapcell.h"
#include "Land.h"
#include "Bitmap.h"
#include "DIBitmap.h"
#include "DDString.h"
#include "Colors.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

namespace {

bool s_bOpen = false;
int s_iWasPaused = 0;
Image *s_pImage = NULL;
CRect s_rcMap;          // where the picture goes in the play area

bool ReadFile( const CString &szPath, CByteArray &data )
{
	CFile f;
	if (!f.Open( szPath, CFile::modeRead | CFile::shareDenyNone )) return false;
	data.SetSize( (INT_PTR) f.GetLength() );
	const UINT n = f.Read( data.GetData(), (UINT) data.GetSize() );
	f.Close();
	return n == (UINT) data.GetSize();
}

// Land::Serialize ends with image_type, BoundingBox, pTopLeft, use_bitmap, filename: found by the
// bounding box the world's LandInfo gives (the last copy of it in the file).
struct LandTail {
	int iImageType;
	CPoint ptTopLeft;
	int bBitmap;
	CString szBitmap;
};

bool ReadLandTail( const CString &szPath, const CRect &rcBox, LandTail &tail )
{
	CByteArray data;
	if (!ReadFile( szPath, data )) return false;
	const int key[4] = { rcBox.left, rcBox.top, rcBox.right, rcBox.bottom };
	const BYTE *p = data.GetData();
	const int n = (int) data.GetSize();
	for (int i = n - 29; i >= 4; i--) {
		if (memcmp( p + i, key, sizeof(key) ) != 0) continue;
		memcpy( &tail.iImageType, p + i - 4, 4 );
		int xy[2];
		memcpy( xy, p + i + 16, 8 );
		tail.ptTopLeft = CPoint( xy[0], xy[1] );
		memcpy( &tail.bBitmap, p + i + 24, 4 );
		const int iLen = p[i + 28];
		if (iLen == 0xFF || i + 29 + iLen > n) return false;
		tail.szBitmap = CString( (const char *) p + i + 29, iLen );
		return true;
	}
	return false;
}

struct Terrain {
	int w, h;
	CByteArray cells;  // ThumbnailColor of each cell
	BYTE &At( int x, int y ) { return cells[((y % h + h) % h) * w + ((x % w + w) % w)]; }
};

void FillBox( Terrain &t, const CRect &rc, BYTE c )
{
	const int iW = (rc.right >= rc.left) ? rc.right - rc.left : rc.right + t.w - rc.left;
	const int iH = (rc.bottom >= rc.top) ? rc.bottom - rc.top : rc.bottom + t.h - rc.top;
	for (int y = 0; y < iH; y++)
		for (int x = 0; x < iW; x++) t.At( rc.left + x, rc.top + y ) = c;
}

// an 8-bit land bitmap laid on the world from its top left cell; bytes of no ground let the land
// below show, as in Land::In
void PaintBitmap( Terrain &t, const CString &szPath, CPoint ptTopLeft )
{
	CByteArray data;
	if (!ReadFile( szPath, data ) || data.GetSize() < 54) return;
	const BYTE *p = data.GetData();
	BITMAPFILEHEADER fh;
	BITMAPINFOHEADER ih;
	memcpy( &fh, p, sizeof(fh) );
	memcpy( &ih, p + sizeof(fh), sizeof(ih) );
	if (fh.bfType != 0x4D42 || ih.biBitCount != 8 || ih.biCompression != BI_RGB) return;
	const int iW = ih.biWidth, iH = abs( ih.biHeight ), iLine = (iW + 3) & ~3;
	if ((INT_PTR) fh.bfOffBits + (INT_PTR) iLine * iH > data.GetSize()) return;
	for (int y = 0; y < iH; y++) {
		const BYTE *row = p + fh.bfOffBits + (ih.biHeight > 0 ? iH - 1 - y : y) * iLine;
		for (int x = 0; x < iW; x++) {
			const int iType = Land::BitmapImageType( row[x] );
			if (iType >= 0) t.At( ptTopLeft.x + x, ptTopLeft.y + y ) = (BYTE) MapMaster::ThumbnailColor( iType );
		}
	}
}

// the lands from the widest down, each over the one it lies in
void PaintLands( CMainFrame *pMainFrame, Terrain &t, LandGraph *pGraph, bool bRoot )
{
	if (pGraph == NULL) return;
	LandInfo *pInfo = pGraph->land_info;
	LandTail tail;
	if (pInfo != NULL && ReadLandTail( pMainFrame->base_dir + pMainFrame->temp_dir + pInfo->filename, pInfo->BoundingBox, tail )) {
		if (tail.bBitmap)
			PaintBitmap( t, pMainFrame->base_dir + "Images\\" + tail.szBitmap, tail.ptTopLeft );
		else if (bRoot)
			FillBox( t, CRect( 0, 0, t.w, t.h ), (BYTE) MapMaster::ThumbnailColor( tail.iImageType ) );
		else
			FillBox( t, pInfo->BoundingBox, (BYTE) MapMaster::ThumbnailColor( tail.iImageType ) );
	}
	for (POSITION pos = pGraph->children.GetHeadPosition(); pos != NULL; )
		PaintLands( pMainFrame, t, (LandGraph *) pGraph->children.GetNext( pos ), false );
}

bool WriteMapBitmap( const CString &szPath, int iW, int iH, const CByteArray &bits, CDIBitmap *pPalette )
{
	const int iLine = (iW + 3) & ~3;
	BITMAPFILEHEADER fh = { 0 };
	fh.bfType = 0x4D42;
	fh.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD);
	fh.bfSize = fh.bfOffBits + iLine * iH;
	BITMAPINFOHEADER ih = { 0 };
	ih.biSize = sizeof(ih);
	ih.biWidth = iW;
	ih.biHeight = iH;
	ih.biPlanes = 1;
	ih.biBitCount = 8;
	ih.biSizeImage = iLine * iH;
	ih.biClrUsed = 256;
	CFile f;
	if (!f.Open( szPath, CFile::modeCreate | CFile::modeWrite )) return false;
	f.Write( &fh, sizeof(fh) );
	f.Write( &ih, sizeof(ih) );
	f.Write( pPalette->GetBitmapInfo()->bmiColors, 256 * sizeof(RGBQUAD) );
	CByteArray row;
	row.SetSize( iLine );
	for (int y = iH - 1; y >= 0; y--) {
		memset( row.GetData(), 0, iLine );
		memcpy( row.GetData(), bits.GetData() + y * iW, iW );
		f.Write( row.GetData(), iLine );
	}
	f.Close();
	return true;
}

void CloseImage()
{
	if (s_pImage == NULL) return;
	s_pImage->CleanupDirectDraw();
	delete s_pImage;
	s_pImage = NULL;
}

// The picture: the seen part of the world (and some room around it), as large as the play area
// allows, unseen cells black, the party a white dot ringed in red.
bool MakeImage( CMainFrame *pMainFrame )
{
	MapMaster *mm = pMainFrame->map_master;
	if (mm == NULL || mm->KnownWorld == NULL || mm->m_pThumbnailMap == NULL) return false;
	Terrain t;
	t.w = mm->worldcellx;
	t.h = mm->worldcelly;
	t.cells.SetSize( t.w * t.h );
	memset( t.cells.GetData(), CBLACK, t.w * t.h );
	PaintLands( pMainFrame, t, mm->land_graph, true );

	// test aid: HOMELAND_MAPALL=1 shows the whole world as seen
	char szAll[8] = "";
	const bool bAll = GetEnvironmentVariableA( "HOMELAND_MAPALL", szAll, sizeof(szAll) ) > 0 && szAll[0] == '1';
	auto Known = [&]( int x, int y ) { return bAll || mm->IsKnown( x, y ); };

	const CPoint ptParty = mm->SetCell( pMainFrame->m_ptMap );
	CRect rcSeen( ptParty.x, ptParty.y, ptParty.x + 1, ptParty.y + 1 );
	for (int y = 0; y < t.h; y++)
		for (int x = 0; x < t.w; x++)
			if (Known( x, y )) rcSeen |= CRect( x, y, x + 1, y + 1 );
	rcSeen.InflateRect( 6, 6 );

	// the frame: the play area less a margin, the cells square
	const int iMaxW = max( 64, pMainFrame->rcScreen.Width() - 40 ), iMaxH = max( 48, pMainFrame->rcScreen.Height() - 60 );
	int iCellsW = max( rcSeen.Width(), 24 ), iCellsH = max( rcSeen.Height(), 18 );
	if (iCellsW * iMaxH > iCellsH * iMaxW) iCellsH = (iCellsW * iMaxH + iMaxW - 1) / iMaxW;  // fill the frame's shape
	else iCellsW = (iCellsH * iMaxW + iMaxH - 1) / iMaxH;
	iCellsW = min( iCellsW, t.w );
	iCellsH = min( iCellsH, t.h );
	const CPoint ptCentre = rcSeen.CenterPoint();
	const int x0 = ptCentre.x - iCellsW / 2, y0 = ptCentre.y - iCellsH / 2;
	const double dScale = min( (double) iMaxW / iCellsW, (double) iMaxH / iCellsH );
	const int iW = max( 1, (int) (iCellsW * dScale) ), iH = max( 1, (int) (iCellsH * dScale) );

	CByteArray bits;
	bits.SetSize( iW * iH );
	for (int py = 0; py < iH; py++) {
		const int cy = y0 + (int) (py / dScale);
		for (int px = 0; px < iW; px++) {
			const int cx = x0 + (int) (px / dScale);
			const int wx = (cx % t.w + t.w) % t.w, wy = (cy % t.h + t.h) % t.h;
			bits[py * iW + px] = Known( wx, wy ) ? t.At( wx, wy ) : (BYTE) CBLACK;
		}
	}
	// the party
	int iPx = (int) (((ptParty.x - x0 + t.w) % t.w + 0.5) * dScale), iPy = (int) (((ptParty.y - y0 + t.h) % t.h + 0.5) * dScale);
	const int iDot = max( 2, min( 6, (int) (dScale / 3) ) );
	for (int dy = -iDot - 1; dy <= iDot + 1; dy++)
		for (int dx = -iDot - 1; dx <= iDot + 1; dx++) {
			const int x = iPx + dx, y = iPy + dy;
			if (x < 0 || y < 0 || x >= iW || y >= iH) continue;
			const bool bRing = abs( dx ) > iDot - 1 || abs( dy ) > iDot - 1;
			bits[y * iW + x] = (BYTE) (bRing ? CRED : CWHITE);
		}
	// a gold frame
	for (int x = 0; x < iW; x++) bits[x] = bits[(iH - 1) * iW + x] = (BYTE) CGOLD;
	for (int y = 0; y < iH; y++) bits[y * iW] = bits[y * iW + iW - 1] = (BYTE) CGOLD;

	// through a file, as the game makes all its pictures (the file goes at once: the temp folder is
	// what a save copies)
	const CString szFile = pMainFrame->base_dir + pMainFrame->temp_dir + "RemasterMap.bmp";
	if (!WriteMapBitmap( szFile, iW, iH, bits, mm->m_pThumbnailMap->m_pDIB[0] )) return false;
	CloseImage();
	s_pImage = new Image();
	(*s_pImage)++;
	s_pImage->m_iPersistent = 1;
	s_pImage->m_iNoColorKey = 1;
	s_pImage->SetCells( 1, 1 );
	s_pImage->SetSurfaceCnt( 1 );
	s_pImage->SetSize( iW, iH );
	s_pImage->SetHotPoint( 0, 0 );
	s_pImage->SetShading( 0, 1 );
	CString szLoad = szFile;
	s_pImage->SetImageFile( szLoad, 0, 1, 0 );
	s_pImage->DirectDrawInit();
	DeleteFile( szFile );
	const CRect &rc = pMainFrame->rcScreen;
	s_rcMap = CRect( CPoint( rc.left + (rc.Width() - iW) / 2, rc.top + 30 + (rc.Height() - 30 - iH) / 2 ), CSize( iW, iH ) );
	return true;
}

}  // namespace

bool RemasterMapIsOpen()
{
	return s_bOpen;
}

// M: opens the map, or closes it (Escape and a click close it too: CMainFrame::OnKeyDown,
// OnLButtonDown)
void RemasterMapToggle( CMainFrame *pMainFrame )
{
	if (s_bOpen) {
		s_bOpen = false;
		pMainFrame->paused = s_iWasPaused;
		CloseImage();
		return;
	}
	if (!MakeImage( pMainFrame )) return;
	s_bOpen = true;
	s_iWasPaused = pMainFrame->paused;
	pMainFrame->paused = 1;
}

// Called by CMainFrame::DrawPlayscreen last, over the view.
void RemasterMapDraw( CMainFrame *pMainFrame, LPDDSURFACEVERSION pSurf, const CRect &rcScreen )
{
	if (!s_bOpen || s_pImage == NULL) return;
	DDBLTFX fx = { 0 };
	fx.dwSize = sizeof(fx);
	fx.dwFillColor = GetColor( CBLACK );
	CRect rcBack = s_rcMap;
	rcBack.InflateRect( 4, 28, 4, 4 );
	rcBack &= rcScreen;
	pSurf->Blt( rcBack, NULL, NULL, DDBLT_WAIT | DDBLT_COLORFILL, &fx );
	s_pImage->put( pSurf, CPoint3D( s_rcMap.left, s_rcMap.top, 0 ), rcScreen, 0, 0, 0 );
	CDDString szTitle( CString( "Map (M, Esc or a click: close)" ), CGOLD );
	szTitle.DrawString( CPoint( s_rcMap.left + 2, s_rcMap.top - 22 ), rcScreen, pSurf );
}
