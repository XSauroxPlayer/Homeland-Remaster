#include "stdafx.h"
#include "Homeland.h"
#include "land.h"
#define DIRECTDRAW_VERSION 0x0300
#include <DDraw.h>

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include "object.h"
#include "mapcell.h"
#include "map.h"

extern int GetShadePercentage( CPoint3D pt, const CPoint3D &ptRef );

void MapMaster::PrintCellNumber( const int &x, const int &y, const int &i, const int &j) {
	if (!label_cells) return;
	HDC hdc;
	if (m_pDDSurface->GetDC( &hdc ) != DD_OK) {
		m_pDDSurface->Restore();
		return;
	}
	SetBkMode( hdc, TRANSPARENT );

	if (label_cells == 1 ) {
		// print cell number in cell
		char msg[20];
		sprintf(msg, "%d, %d", i, j);
		int xt = x + ( 120 - strlen(msg) * 8 ) / 2+4;
		int yt = y + ( CELLY - 12 ) / 2 -8;
		CString mess( msg );
		TextOut( hdc, xt, yt, mess, lstrlen( mess ) );

		char msg2[20];
		sprintf(msg2, "%d, %d", i+tx, j+ty);
		CString mess2( msg2 );
		xt = x + ( 120 - strlen(msg) * 8 ) / 2 - 22;
		yt = y + ( CELLY + 12  ) / 2;
		TextOut( hdc, xt, yt, mess2, lstrlen( mess2 ) );
	} else if (label_cells == 2) {
		char msg[20];
		sprintf(msg, "%d", cellarray[i][j].supercell);
		int xt = x + (120 - strlen(msg)*8) / 2 - 10;
		int yt = y + (CELLY - 12)/2 - 15;
		CString mess( msg );
		TextOut( hdc, xt, yt, mess, lstrlen( mess ) );
	}


	// draw outline
	MoveToEx( hdc, x+CELLY, y, NULL );
	LineTo( hdc, x+CELLY+CELLX, y );
	LineTo( hdc, x+CELLX, y+CELLY );
	LineTo( hdc, x, y+CELLY );
	LineTo( hdc, x+CELLY, y );
	
	m_pDDSurface->ReleaseDC( hdc );
}

void MapMaster::SetXY(CPoint &pos, int &x, int &y) {
	/*
	// have cell... get offset from top, left cell edge
	int yoff = pos.y - cell.y * CELLY;
	int xoff = pos.x - cell.x * CELLX - yoff;

	// the sum of these offsets is the position of the focus relative
	// to the top, left corner of the bitmap
	x = xoff + cellxoff; 
	y = yoff + cellyoff; 
	*/
	int yoff = pos.y - cellyoff;
	int xoff = pos.x - cellxoff - yoff;
	x = 320 + xoff;
	y = 240 + yoff;
}

CPoint MapMaster::SetXY( const CPoint &abs_pos, const CPoint &Cell ) {
	// have cell... get offset from top, left cell edge
	CPoint offset = Offset( CPoint( Cell.x*CELLX, Cell.y*CELLY), abs_pos );
	offset.x -= offset.y;
	// the sum of these offsets is the position of the focus relative
	// to the top, left corner of the bitmap
	int x = offset.x + cellxoff; 
	int y = offset.y + cellyoff; 
	return CPoint( x, y );
}

MapMaster::Reset( CPoint *pos ) {

	// get correct cell
	if (pos != NULL) {
		CPoint3D p3D(pos->x, pos->y, 0);
		UpdatePos( p3D );
		cell = SetCell( p3D );
	}
    else return 0;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	
	//HRESULT     ddrval;

	// set context so put() will work properly
    //GrClearContext( NULL );
	//dc_bitmap->BitBlt( 0, 0, width, height, NULL, 0, 0, BLACKNESS );

    // get bottom and top cells 
	cellxoff = pos->x;  cellyoff = pos->y;
    int cx = cell.x - tx;
    int cy = cell.y - ty;
    if (cx < 0) cx += worldcellx;
    if (cx >= worldcellx) cx -= worldcellx;
    if (cy < 0) cy += worldcelly;
    if (cy >= worldcelly) cy -= worldcelly;

    ybot = max( 0, ( cy - 3 ));
    ytop = min(( cy + 2 ), ( high - 1 ));


	// get offset of current position from current cell edge
	int yoff = pos->y - cell.y * CELLY;
	int xoff = pos->x - cell.x * CELLX - yoff;
	int ybasecelloffset = CELLY * ( cy - ybot );

	for (int j=ybot; j<=ytop; j++) {
		// get bottom and top in x direction
		int xi = j - ybot ; // plus 1 b/c we started offset by one

		xbot[xi] = cx + xlo[xi] ; //offsetting these by 1 temporarily too
		xtop[xi] = cx + xhi[xi] ;
		xbot[xi] = max( 0, xbot[xi] );
		xtop[xi] = min( xtop[xi], wide-1 );

		// get offset of top-left cell from current cell
		int xbasecelloffset = CELLX * ( -xlo[xi] ) - ybasecelloffset+CELLY;
		int ycelloff = CELLY * xi;

		for (int i=xbot[xi]; i<=xtop[xi]; i++) {
			Image *image = cellarray[i][j].GetImage();
			if (image == NULL) return 0;
			//app_assert( image != NULL );

			// Calculate the source rect and the destination
			// point for smooth wrapping
			//CRect rcDest( 0, 0, 640, 480 );
			//CRect rcDest( 320 - 201, 240 - 173, 320 + 201, 240 + 173 );
			CRect rcDest( pMainFrame->rcScreen );
			//CPoint3D &pt = ptCell[xi][i-xbot[xi]];

			// have cell... get offset from top, left cell edge

			int xcelloff = CELLX * (i-xbot[xi]) - ycelloff;
			CPoint3D pt( 320 - xoff - xbasecelloffset + xcelloff, 
				240 - yoff - ybasecelloffset + ycelloff, 0);

			if (cellarray[i][j].image_num == MapCell::BRICK) {
				image = &MapCell::image_array[MapCell::DIRT];
			}

			for (int j2 = 0; j2 < 8; j2++) {
				for (int i2 = 0; i2<6; i2++) {
					CPoint3D ptNew = pt;
					CPoint ptSrc( ( 256 - 32 * ( 6 - i2 ) + 10 - 12 * j2 ), ( j2 * 12 ) );
					if (ptSrc.x < 0) ptSrc.x = 0;
					ptNew += ptSrc;

					if (cellarray[i][j].image_num == MapCell::DIRT || 
						cellarray[i][j].image_num == MapCell::BRICK ||
						cellarray[i][j].image_num == MapCell::GRASS ) {
						// set the shading
						CPoint3D ptOffset = ptNew - CPoint3D( 320, 240, 0);
						ptOffset.x += ptOffset.y;
						ptOffset += pMainFrame->m_ptMap;
						int iDist = GetShadeNumber( ptOffset, 16 );
						image->m_iWhichSurf = iDist;
						// move ptSrc for smaller object
						if (i2 == 0) ptSrc = CPoint( 0, 0 );
						else if (i2 == 5) ptSrc = CPoint( 24, 0 );
						else ptSrc = CPoint( 12, 0 );
					} else {
						ptSrc.x += 1; // for 1 pt offset of image... temporary
						ptNew.x += 1;
					}
					
					ptNew -= CPoint( 320 - 201 - 118, 240 - 173 - 8);
					// make src rect l,t,r,b
					CRect rcSrc( ptSrc.x, ptSrc.y, ptSrc.x + 32, ptSrc.y + 12 );

					//image->put( m_pDDSurface, ptNew, rcDest, rcSrc, 0, 0, 0 );
					image->put( pMainFrame->m_pDDSScreen, ptNew, rcDest, rcSrc, 0, 0, 0 );
				}
			}

			/*
			} else {
				image->put( m_pDDSurface, pt, rcDest, 0, 0, 0 );
			}
			*/

			// print cell number in cell
			PrintCellNumber( pt.x, pt.y , i, j );
		}
	}

	return DD_OK;
}

#define REMOVE 0
#define ADD 1

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

#define DCELL 6


MapMaster::UpdateOHList(CPoint &pos) {
	CPoint3D pt3D( pos.x, pos.y, 0);
	UpdatePos( pt3D );
	pos.x = pt3D.x, pos.y = pt3D.y;

	CPoint newcell = SetCell( pos );

	//Reset( &pos );
	//return 1;
/*
	int reset = 0;
	if (cell.x() != newcell.x()) {
		// loop position around
		if (pos.x() >= worldx) pos.x() = pos.x() - worldx;
		if (pos.x() < 0) pos.x() = pos.x() + worldx;
		reset = 1;
	}
	if (cell.y() != newcell.y()) {
		// loop position around
		if (pos.y() >= worldy) pos.y() = pos.y() - worldy;
		if (pos.y() < 0) pos.y() = pos.y() + worldy;
		reset = 1;
	}
	if (reset) newcell = SetCell( pos );
*/

	int cx = cell.x - tx;
	int cy = cell.y - ty;
	if (cx < 0) cx += worldcellx;
	if (cx >= worldcellx) cx -= worldcellx;
	if (cy < 0) cy += worldcelly;
	if (cy >= worldcelly) cy -= worldcelly;

	int nx = newcell.x - tx;
	int ny = newcell.y - ty;
	if (nx < 0) nx += worldcellx;
	if (nx >= worldcellx) nx -= worldcellx;
	if (ny < 0) ny += worldcelly;
	if (ny >= worldcelly) ny -= worldcelly;

	int xdiff = nx - cx, ydiff = ny - cy;
	if (xdiff) {
		if ( (nx<xrange+4) || (nx>wide-(xrange+6)) ) { 
			//Load( thisfile, newcell.x, newcell.y );
			return -3;
		}
		//Reset( &pos );
		if (!ydiff) return 1;
	}
	if (ydiff) {
		if ( (ny<yrange + 3) || (ny>high-(yrange+3)) ) { 
			//Load( thisfile, newcell.x, newcell.y );
			return -3;
		}
		//Reset( &pos );
		return 1;
	}

	//Reset( &pos );
	return 1;

/*
	if (cx != nx) {

		// check if new set of cells should be read in
		if ( (nx<xrange+4) || (nx>wide-(xrange+6)) ) { 
			//Load( thisfile, newcell.x, newcell.y );
			return -3;
		}

		// first, move old image over
		int move;
		if (nx > cx) {
			//dc_bitmap->BitBlt( 0, 0, width-CELLX, height, dc_bitmap, CELLX, 0, SRCCOPY);
			//dc_bitmap->BitBlt( width-CELLX, 0, CELLX, height, NULL, 0, 0, BLACKNESS );
			m_pDDSurface->BltFast( 0, 0, m_pDDSurface, CRect( CELLX, 0, width, height),
				DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY);
			move = RIGHT;
		} else {
			//dc_bitmap->BitBlt( CELLX, 0, width-CELLX, height, dc_bitmap, 0, 0, SRCCOPY);
			//dc_bitmap->BitBlt( 0, 0, CELLX, height, NULL, 0, 0, BLACKNESS );
			 m_pDDSurface->BltFast( CELLX, 0, m_pDDSurface, CRect( 0, 0, width-CELLX, height),
				DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY);
			move = LEFT;
		}

		for (int j=ybot; j<=ytop; j++) {

			// get bottom and top in x direction
			int xi = j - ybot;

			if (move == RIGHT) {
				xbot[xi]++;
				xtop[xi]++;
				int i;
				if (j == ytop-2) i = xtop[xi] - 3;
				else i = xtop[xi] - 2;
				for (; i<=xtop[xi]; i++) {

					Image *image = cellarray[i][j].GetImage();

					// Calculate the source rect and the destination
					// point for smooth wrapping
					CRect rcDest( 0, 0, 640, 480 );
					CPoint3D &pt = ptCell[xi][i-xbot[xi]];
					image->put( m_pDDSurface, pt, rcDest, 0 );

					// print cell number in cell
					PrintCellNumber( pt.x, pt.y , i, j );
				}
			} else { // LEFT
				xbot[xi]--;
				xtop[xi]--;
				for (int i=xbot[xi]; i<=xbot[xi]+2; i++) {

					// Draw new cells 
					Image *image = cellarray[i][j].GetImage();

					// Calculate the source rect and the destination
					// point for smooth wrapping
					CRect rcDest( 0, 0, 640, 480 );
					CPoint3D &pt = ptCell[xi][i-xbot[xi]];
					image->put( m_pDDSurface, pt, rcDest, 0 );

					// print cell number in cell
					PrintCellNumber( pt.x, pt.y , i, j );
				}
			}
		}
		cell.x = newcell.x;
	}

	if (cy != ny) {

		// check if new set of cells should be read in
		if ( (ny<yrange + 3) || (ny>high-(yrange+3)) ) { 
			//Load( thisfile, newcell.x, newcell.y );
			return -3;
		}

		// first, move old image over
		int move;
		if (ny > cy) {
			move = DOWN;
			//dc_bitmap->BitBlt( CELLY, 0, width-CELLY, height-CELLY, dc_bitmap, 0, CELLY, SRCCOPY);
			//dc_bitmap->BitBlt( 0, 0, CELLY, height-CELLY, NULL, 0, 0, BLACKNESS );
			//dc_bitmap->BitBlt( 0, height-CELLY, width, CELLY, NULL, 0, 0, BLACKNESS );
			m_pDDSurface->BltFast( CELLY, 0, m_pDDSurface, CRect( 0, CELLY, width-CELLY, height),
				DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY);

			// fix left side
			ybot++;
			ytop++;

			for (int j=ybot; j<=ytop; j++) {

				// get bottom and top in x direction
				int xi = j - ybot;
				xbot[xi] = nx + xlo[xi];
				xtop[xi] = nx + xhi[xi];

				// Draw new cells on left
				int i = xbot[xi]+1;
				Image *image = cellarray[i][j].GetImage();

				// Calculate the source rect and the destination
				// point for smooth wrapping
				CRect rcDest( 0, 0, 640, 480 );
				CPoint3D &pt = ptCell[xi][i-xbot[xi]];
				image->put( m_pDDSurface, pt, rcDest, 0 );

				// print cell number in cell
				PrintCellNumber( pt.x, pt.y , i, j );
			}
	 
			// now add new cells on bottom

			for (j = ytop-2; j<=ytop-1; j++) {
				int xi = j - ybot;

				for (int i=xbot[xi]; i<=xtop[xi]; i++) {
					Image *image = cellarray[i][j].GetImage();

					// Calculate the source rect and the destination
					// point for smooth wrapping
					CRect rcDest( 0, 0, 640, 480 );
					CPoint3D &pt = ptCell[xi][i-xbot[xi]];
					image->put( m_pDDSurface, pt, rcDest, 0 );

					// print cell number in cell
					PrintCellNumber( pt.x, pt.y , i, j );
				}
			}
		} else {
			move = UP;
			//dc_bitmap->BitBlt( 0, CELLY, width-CELLY, height-CELLY, dc_bitmap, CELLY, 0, SRCCOPY);
			//dc_bitmap->BitBlt( width-CELLY, CELLY, CELLY, height-CELLY, NULL, 0, 0, BLACKNESS );
			//dc_bitmap->BitBlt( 0, 0, width, CELLY, NULL, 0, 0, BLACKNESS );
			m_pDDSurface->BltFast( 0, CELLY, m_pDDSurface, CRect( CELLY, 0, width, height-CELLY),
				DDBLTFAST_WAIT | DDBLTFAST_NOCOLORKEY);

			// fix left and right sides 
			ybot--;
			ytop--;
			for (int j=ybot; j<=ytop; j++) {

				// get bottom and top in x direction
				int xi = j - ybot;
				xbot[xi] = nx + xlo[xi];
				xtop[xi] = nx + xhi[xi];

				// Draw new cells on right
				for (int i= xtop[xi]-2; i<=xtop[xi]; i++) {
					Image *image = cellarray[i][j].GetImage();

					// Calculate the source rect and the destination
					// point for smooth wrapping
					CRect rcDest( 0, 0, 640, 480 );
					CPoint3D &pt = ptCell[xi][i-xbot[xi]];
					image->put( m_pDDSurface, pt, rcDest, 0 );

					// print cell number in cell
					PrintCellNumber( pt.x, pt.y , i, j );
				}
			}
	 
			// now add new cells on top
			// need to redo objects (ploh's) on next to top row,
			// 'cause thier tops are choped off
			for (j = ybot+1; j <= ybot+2; j++) {
				int xi = j - ybot;

				for (int i=xbot[xi]; i<=xtop[xi]; i++) {
					Image *image = cellarray[i][j].GetImage();

					// Calculate the source rect and the destination
					// point for smooth wrapping
					CRect rcDest( 0, 0, 640, 480 );
					CPoint3D &pt = ptCell[xi][i-xbot[xi]];
					image->put( m_pDDSurface, pt, rcDest, 0 );

					// print cell number in cell
					PrintCellNumber( pt.x, pt.y , i, j );
				}
			}
		}
		cell.y = newcell.y;
	}
	return 1;
	*/
}

