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
#include "Globals.h"
#include "RandList.h"
#include "LightSource.h"
#include "Group.h" // for shadows
#include "Player.h" // for shadows

extern int GetShadePercentage( CPoint3D pt, const CPoint3D &ptRef );

void MapMaster::PrintCellNumber( const int &x, const int &y, const int &i, const int &j) {
	if (!label_cells) return;
	HDC hdc;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->m_pDDSScreen->GetDC( &hdc ) != DD_OK) {
		pMainFrame->m_pDDSScreen->Restore();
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
	
	pMainFrame->m_pDDSScreen->ReleaseDC( hdc );
}

void MapMaster::SetXY(CPoint3D &pos, int &x, int &y) {
	/*
	// have cell... get offset from top, left cell edge
	int yoff = pos.y - cell.y * CELLY;
	int xoff = pos.x - cell.x * CELLX - yoff;

	// the sum of these offsets is the position of the focus relative
	// to the top, left corner of the bitmap
	x = xoff + cellxoff; 
	y = yoff + cellyoff; 
	*/
	int yoff = (pos.y-pos.z) - cellyoff;  if (yoff < -halfworldy) yoff += worldy;
	int xoff = (pos.x-pos.z) - cellxoff - yoff;  if (xoff < -halfworldx) xoff += worldx;
	x = g_iScreenW / 2 + xoff;
	y = g_iScreenH / 2 + yoff;
}

CPoint &MapMaster::SetXY( const CPoint &abs_pos, const CPoint &Cell ) {
	// have cell... get offset from top, left cell edge
	CPoint3D offset = Offset( CPoint3D( Cell.x*CELLX, Cell.y*CELLY, 0), CPoint3D( abs_pos.x, abs_pos.y, 0) );
	offset.x -= offset.y;
	// the sum of these offsets is the position of the focus relative
	// to the top, left corner of the bitmap
	m_ptTemp.x = offset.x + cellxoff; 
	m_ptTemp.y = offset.y + cellyoff; 
	return m_ptTemp;
}

void MakePlayerList( CObList &List, Group *pGroup ) {
	POSITION POS = pGroup->GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = (Member *) pGroup->GetNext( POS );
		if (pMem->Type() == GROUP) {
			MakePlayerList( List, (Group *) pMem );
		} else {
			List.AddHead( pMem );
		}
	}
}

void MapMaster::Reset( const CPoint3D &pos, const UINT &iTime ) {

	//TRACE("Reset\n");
	// get correct cell
	CPoint3D p3D(pos.x-pos.z, pos.y-pos.z, 0);
	UpdatePos( p3D );
	cell = SetCell( p3D );

	// update images after certain time
	if (iTime - m_iLastTime > m_iDelTime) {
		m_iLastTime = iTime;
		m_iSeed = ::rand();
	}
	
	int iTimeShift = 0;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	
    // get bottom and top cells 
	cellxoff = p3D.x;  cellyoff = p3D.y;
    int cx = cell.x - tx;
    int cy = cell.y - ty;
    if (cx < 0) cx += worldcellx;
    if (cx >= worldcellx) cx -= worldcellx;
    if (cy < 0) cy += worldcelly;
    if (cy >= worldcelly) cy -= worldcelly;

	// get central cell for lighting 
	{
		CPoint3D p3D2(pos.x, pos.y, 0);
		UpdatePos( p3D2 );
		CPoint ptCell2 = SetCell( p3D2 );

		// get bottom and top cells 
		int cx2 = ptCell2.x - tx;
		int cy2 = ptCell2.y - ty;
		if (cx2 < 0) cx2 += worldcellx;
		if (cx2 >= worldcellx) cx2 -= worldcellx;
		if (cy2 < 0) cy2 += worldcelly;
		if (cy2 >= worldcelly) cy2 -= worldcelly;
		m_ptRelCell = CPoint( cx2, cy2 );
	}


    ybot = max( 0, ( cy - m_iRowsAbove ));
    ytop = min(( cy + m_iRowsBelow ), ( high - 1 ));


	CObList PlayerList;
	MakePlayerList( PlayerList, pMainFrame->AllGroups );

	// get offset of current position from current cell edge
	int yoff = p3D.y - cell.y * CELLY;
	int xoff = p3D.x - cell.x * CELLX - yoff;
	int ybasecelloffset = CELLY * ( cy - ybot );
	// where the central cell's floor goes: the 640x480 map view put it at
	// (265, 173), the middle of the view less (3, 6)
	int iFloorX = pMainFrame->sw2 - 3, iFloorY = pMainFrame->sh2 - 6;

	// create a quick and sloppy random # generator
	CRand rand;

	for (int j=ybot; j<=ytop; j++) {
		// get bottom and top in x direction
		int xj = j - ybot ; // plus 1 b/c we started offset by one
		int iYCenter = ( xj == 3 ) ? 1 : 0;

		xbot[xj] = cx + xlo[xj] ; //offsetting these by 1 temporarily too
		xtop[xj] = cx + xhi[xj] ;
		xbot[xj] = max( 0, xbot[xj] );
		xtop[xj] = min( xtop[xj], wide-1 );

		// get offset of top-left cell from current cell
		int xbasecelloffset = CELLX * ( -xlo[xj] ) - ybasecelloffset+CELLY;
		int ycelloff = CELLY * xj;

		for (int i=xbot[xj]; i<=xtop[xj]; i++) {
			int xi = i - xbot[xj];
			int iXCenter = ( xi == 2 ) ? 1 : 0;
			MapCell &cell = cellarray[i][j];
			
			Image *image = cell.GetImage();
			app_assert( image != NULL );
			//if (image == NULL) return 0;
			//app_assert( image != NULL );

			// Calculate the source rect and the destination
			// point for smooth wrapping
			//CRect rcClip( 0, 0, 640, 480 );
			//CRect rcClip( 320 - 201, 240 - 173, 320 + 201, 240 + 173 );
			CRect &rcClip = pMainFrame->rcScreen;
			//CPoint3D &pt = ptCell[xj][i-xbot[xj]];

			// have cell... get offset from top, left cell edge

			int xcelloff = CELLX * (xi) - ycelloff;
			CPoint3D pt( - xoff - xbasecelloffset + xcelloff + iFloorX, 
				- yoff - ybasecelloffset + ycelloff + iFloorY, 0);

			int iWater = 0;
			int iImageType = cell.image_num;
			int iRoadType = cell.m_iRoadNum;
			int iRoad = 0;
			if (iRoadType > MapCell::ROAD_W) {
				iRoadType -= (MapCell::ROAD_W - MapCell::ROAD_NSWE + 1);
				iRoad = 1;
			}

			if (iImageType != MapCell::HEAVY_MOUNTAIN 
				&& iImageType != MapCell::ICE_MOUNTAIN
				&& iImageType != MapCell::SAND_MOUNTAIN
				&& iImageType != MapCell::FIRE_MOUNTAIN) { 
				// draw floor

				int iShift = 0;
				if (iRoadType == MapCell::WATER_STORM) {
					iShift = 1;
				}

				if (iImageType == MapCell::BRICK) {
					image = &MapCell::image_array[MapCell::BRICK];
				} else if (iImageType == MapCell::DIRT) {
					image = &MapCell::image_array[MapCell::DIRT];
				} else if (iImageType == MapCell::WATER) {
					image = &MapCell::image_array[MapCell::WATER];
					//rand.Seed( m_iSeed );
					iTimeShift = iTime / 20;
					iWater = 1;
				} else if (iImageType == MapCell::WOOD) {
					image = &MapCell::image_array[MapCell::WOOD];
				} else if (iImageType == MapCell::ICE) {
					image = &MapCell::image_array[MapCell::ICE];
				} else if (iImageType == MapCell::SAND) {
					image = &MapCell::image_array[MapCell::SAND];
				} else if (iImageType == MapCell::LAVA) {
					image = &MapCell::image_array[MapCell::LAVA];
					iTimeShift = iTime / 20;
					iWater = 2;
				} else if (iImageType == MapCell::HARD_LAVA) {
					image = &MapCell::image_array[MapCell::HARD_LAVA];
				} else if (iImageType == MapCell::CAVE || iImageType == MapCell::SPACE) {
					image = &MapCell::image_array[MapCell::CAVE];
				} else {
					image = &MapCell::image_array[MapCell::GRASS];
				} 

				// clear lighting numbers
				for (int j2 = 0; j2 < 8; j2++) {
					for (int i2 = 0; i2<5; i2++) {
						if (pMainFrame->m_iOverloadLights) CellLight[xi][xj].subcell[i2][j2] = (128 >> iShift);
						else CellLight[xi][xj].subcell[i2][j2] = (m_iLightLevel >> iShift) ;
					}
				}

				if (!pMainFrame->m_iOverloadLights) {
					// set lighting numbers
					POSITION POS = m_AllLights.GetHeadPosition();
					int iPlayer = 1;
					while ((POS != NULL) | iPlayer) { // use '|' instead of '||' for speedup
						ObjectHolder *pOH = NULL;
						LightSource *pLight = NULL;
						CPoint ptCell( i, j );
						CPoint ptCorner( (ptCell.x+tx) * CELLX, (ptCell.y+ty) * CELLY );
						if (ptCorner.x > worldx ) ptCorner.x -= worldx;
						if (ptCorner.y > worldy ) ptCorner.y -= worldy;
						CPoint ptDelCell(-ptCell.x, -ptCell.y);
						if (POS != NULL) {
							pOH = (ObjectHolder *) m_AllLights.GetNext( POS );
							pLight = (LightSource *) (*pOH)()->GetLightSource();
							ptDelCell += pLight->m_ptCell;
						} else {
							iPlayer = 0;
							ptDelCell += m_ptRelCell;
						}
						
						// make sure the cell is visible from present position
						//CPoint ptCorner( pt.x - pt.y + pMainFrame->m_ptMap.x, pt.y + pMainFrame->m_ptMap.y );
						//CPoint ptCell = SetCell( ptCorner );
						//RelativeCell( ptCell, ptCell );

						// make sure its in range first
						int iInRange = 1;
						if ((ptDelCell.x > 3) | (ptDelCell.x < -3)) iInRange = 0;
						if (iInRange & ((ptDelCell.y > 3) | (ptDelCell.y < -3))) iInRange = 0;
						// now see if its visible
						if (iInRange && !IsVisible( ptCell.x, ptCell.y, 
							ptDelCell.x, ptDelCell.y )) iInRange = 0;

						for (int j2 = 0; j2 < 8; j2++) {
							for (int i2 = 0; i2<5; i2++) {
								if (iInRange & iPlayer) {
									CPoint3D ptNew( ptCorner.x + 32 * i2+16, ptCorner.y + 14 * j2+4, 0 );
									CellLight[xi][xj].subcell[i2][j2] += (((int) pLight->Intensity( ptNew )) >> iShift);
								} else if ((!iPlayer) & (!iInRange)) {
									CellLight[xi][xj].subcell[i2][j2] = -1;
								}
							}
						}
					}

					// go thru player list and cast shadows
					POS = PlayerList.GetHeadPosition();
					while (POS != NULL) {
						Player *pPlayer = (Player *) PlayerList.GetNext( POS );
						if (pPlayer == NULL) continue;
						if (pPlayer->m_iInactive) continue;
						CPoint &ptPlayer = pPlayer->pos;
						CPoint ptCell = SetCell( ptPlayer );
						CPoint ptRelCell;
						RelativeCell( ptRelCell, ptCell );
						ptRelCell.y -= ybot;
						if (ptRelCell.y < 0 || ptRelCell.y > ytop-ybot) continue; // off lighting map
						ptRelCell.x -= xbot[ ptRelCell.y ];
						if (xi < ptRelCell.x -1 || xi > ptRelCell.x+1) continue;
						if (xj < ptRelCell.y -1 || xj > ptRelCell.y+1) continue;
						//if (xi != ptRelCell.x || xj != ptRelCell.y) continue;// off lighting map

						CPoint ptRel( ptPlayer.x - ptCell.x*CELLX, ptPlayer.y - ptCell.y*CELLY );
						int i2 = ptRel.x / 32;  if (i2 > 4) i2 = 4;
						int j2 = ptRel.y / 14;  if (j2 > 7) j2 = 7;
						if (ptRelCell.x == xi && ptRelCell.y == xj) {
							int &iLight = CellLight[ptRelCell.x][ptRelCell.y].subcell[i2][j2];
							if (iLight > 128) iLight = 128;
							pPlayer->m_iLightLevel = iLight;
							//if (pPlayer->m_iLightLevel > 128) pPlayer->m_iLightLevel = 128;
							if (iLight > 0) {
								iLight *= 105;
								iLight >>= 7;
							}
						}
						int iX = ptRelCell.x, iY = ptRelCell.y;
						int i2b = i2-1, j2b = j2;
						if (i2b < 0) { i2b=4; iX--;}
						//if (j2b < 0) { j2b=7; iY--;}
						if (iX == xi && iY == xj) {
							int &iLight2 = CellLight[iX][iY].subcell[i2b][j2b];
							if (iLight2 > 0) {
								if (iLight2 > 128) iLight2 = 128;
								iLight2 *= 120;
								iLight2 >>= 7;
							}
						}
						iX = ptRelCell.x, iY = ptRelCell.y;
						i2b = i2+1, j2b = j2;
						if (i2b > 4) { i2b=0; iX++;}
						//if (j2b < 0) { j2b=7; iY--;}
						if (iX == xi && iY == xj) {
							int &iLight2 = CellLight[iX][iY].subcell[i2b][j2b];
							if (iLight2 > 0) {
								if (iLight2 > 128) iLight2 = 128;
								iLight2 *= 120;
								iLight2 >>= 7;
							}
						}
						iX = ptRelCell.x, iY = ptRelCell.y;
						i2b = i2, j2b = j2-1;
						//if (i2b > 4) { i2b=0; iX++;}
						if (j2b < 0) { j2b=7; iY--;
							iX += xbot[ iY+1 ] - xbot[ iY ];
						}
						if (iX == xi && iY == xj) {
							int &iLight2 = CellLight[iX][iY].subcell[i2b][j2b];
							if (iLight2 > 0) {
								if (iLight2 > 128) iLight2 = 128;
								iLight2 *= 120;
								iLight2 >>= 7;
							}
						}
						iX = ptRelCell.x, iY = ptRelCell.y;
						i2b = i2, j2b = j2+1;
						//if (i2b < 0) { i2b=4; iX--;}
						if (j2b > 7) { j2b=0; iY++;
							iX += xbot[ iY-1 ] - xbot[ iY ];
						}
						if (iX == xi && iY == xj) {
							int &iLight2 = CellLight[iX][iY].subcell[i2b][j2b];
							if (iLight2 > 0) {
								if (iLight2 > 128) iLight2 = 128;
								iLight2 *= 120;
								iLight2 >>= 7;
							}
						}
					}
				} else {
					// go thru player list and cast shadows
					POSITION POS = PlayerList.GetHeadPosition();
					while (POS != NULL) {
						Player *pPlayer = (Player *) PlayerList.GetNext( POS );
						if (pPlayer == NULL) continue;
						if (pPlayer->m_iInactive) continue;
						CPoint &ptPlayer = pPlayer->pos;
						CPoint ptCell = SetCell( ptPlayer );
						CPoint ptRelCell;
						RelativeCell( ptRelCell, ptCell );
						ptRelCell.y -= ybot;
						if (ptRelCell.y < 0 || ptRelCell.y > ytop-ybot) continue; // off lighting map
						ptRelCell.x -= xbot[ ptRelCell.y ];
						if (xi < ptRelCell.x -1 || xi > ptRelCell.x+1) continue;
						if (xj < ptRelCell.y -1 || xj > ptRelCell.y+1) continue;
						//if (xi != ptRelCell.x || xj != ptRelCell.y) continue;// off lighting map

						CPoint ptRel( ptPlayer.x - ptCell.x*CELLX, ptPlayer.y - ptCell.y*CELLY );
						int i2 = ptRel.x / 32;  if (i2 > 4) i2 = 4;
						int j2 = ptRel.y / 14;  if (j2 > 7) j2 = 7;
						if (ptRelCell.x == xi && ptRelCell.y == xj) {
							pPlayer->m_iLightLevel = 128;
						}
					}
				}

				// rescale lighting numbers
				for (j2 = 0; j2 < 8; j2++) {
					for (int i2 = 0; i2<5; i2++) {
						int iMax = 88;
						CPoint ptCell( i, j );
						CPoint ptCorner( (ptCell.x+tx) * CELLX, (ptCell.y+ty) * CELLY );
						if (ptCorner.x > worldx ) ptCorner.x -= worldx;
						if (ptCorner.y > worldy ) ptCorner.y -= worldy;
						CPoint pt( ptCorner.x + 32 * i2+16, ptCorner.y + 14 * j2+4 );
						if (!iWater) {
							int iMax1;
							int x1 = pt.x - (pt.x/500) * 500; // x varies from 0 to 500
							if (x1 < 250) iMax1 = (13*x1)/250;
							if (x1 >= 250) iMax1 = (13*(500-x1))/250;

							int iMax2;
							int x2 = pt.x - (pt.x/6) * 6; // x varies from 0 to 5
							if (x2 < 3) iMax2 = (7*x2)/3;
							if (x2 >= 3) iMax2 = (7*(6-x2))/3;

							int iMax3;
							int iVal = (pt.x + 2*pt.y) / 3;
							int y1 = iVal - (iVal/400) * 400; // x varies from 0 to 500
							if (y1 < 200) iMax3 = (13*y1)/200;
							if (y1 >= 200) iMax3 = (13*(400-y1))/200;

							int iMax4;
							iVal = (3*pt.x - pt.y) / 4;
							if (iVal < 0) iVal = -iVal;
							int y2 = iVal - (iVal/6) * 6; // x varies from 0 to 5
							if (y2 < 3) iMax4 = (7*y2)/3;
							if (y2 >= 3) iMax4 = (7*(6-y2))/3;

							iMax += iMax1 + iMax2 + iMax3 + iMax4;
						} else if (iWater == 1) {
							int iMax1;
							int iVal = pt.x + pt.y - iTimeShift;
							if (iVal < 0) iVal = -iVal;
							int x1 = iVal - (iVal/500) * 500; // x varies from 0 to 500
							if (x1 < 250) iMax1 = (40*x1)/250;
							if (x1 >= 250) iMax1 = (40*(500-x1))/250;

							/*
							int iMax2;
							int iVal2 = pt.x - pt.y - iTimeShift;
							if (iVal2 < 0) iVal2 = -iVal2;
							int x2 = iVal2 - (iVal2/3) * 3; // x varies from 0 to 500
							if (x2 < 3) iMax2 = (10*x2)/6;
							if (x2 >= 3) iMax2 = (10*(500-x2))/6;
							iMax += iMax1 + iMax2;
							*/
							iMax += iMax1;
						} else if (iWater == 2) { // lava
							int iMax2;
							int iVal = pt.x - (pt.x/6) * 6 - iTimeShift; // x varies from 0 to 5
							if (iVal < 0) iVal = -iVal;
							int x2 = iVal - (iVal/6) * 6; 
							if (x2 < 3) iMax2 = (13*x2)/3;
							if (x2 >= 3) iMax2 = (13*(6-x2))/3;

							int iMax4;
							iVal = (3*pt.x - pt.y) / 4 - iTimeShift;
							if (iVal < 0) iVal = -iVal;
							int y2 = iVal - (iVal/6) * 6; // x varies from 0 to 5
							if (y2 < 3) iMax4 = (13*y2)/3;
							if (y2 >= 3) iMax4 = (13*(6-y2))/3;

							int iMax5;
							iVal = (5*pt.x - 2*pt.y) / 7 + iTimeShift;
							if (iVal < 0) iVal = -iVal;
							int y3 = iVal - (iVal/100) * 100; // x varies from 0 to 5
							if (y3 < 50) iMax5 = (14*y2)/50;
							if (y3 >= 50) iMax5 = (14*(50-y2))/50;

							iMax += iMax2 + iMax4 + iMax5;
							CellLight[xi][xj].subcell[i2][j2] = iMax;
						}
						
						CellLight[xi][xj].subcell[i2][j2]*=iMax;
						CellLight[xi][xj].subcell[i2][j2] = CellLight[xi][xj].subcell[i2][j2] >> 7;
					}
				}


				rand.Seed( cell.m_iCellNumber + 1 );
				for (j2 = 0; j2 < 8; j2++) {
					for (int i2 = 0; i2<5; i2++) {
						// save original type of image
						Image *pSaveImage = image;
						int iDist = 0;
						int iWhichFloor = rand.Eval( 2 );

						//CPoint3D ptNew = pt;
						CPoint ptSrc( ( 160+112 - 32 * ( 5 - i2 ) - 14 - 14 * j2 + 12 ), ( j2 * 14 + 13) );
						//if (ptSrc.x < 0) ptSrc.x = 0;
						//ptNew += ptSrc;
						//CPoint3D ptDraw = ptNew - CPoint( 320 - 201 - 118, 240 - 173 - 8);
						//CPoint3D ptDraw = ptNew - CPoint( 320 - 260 - 0, 240 - 173 - 0);
						CPoint3D ptDraw = pt + ptSrc;
						// quick clip for gross inconsistencies (saves call to GetShadeNumber)
						if ((ptDraw.x > rcClip.right) || (ptDraw.x + 45 < rcClip.left)) continue;
						if ((ptDraw.y > rcClip.bottom) || (ptDraw.y + 14 < rcClip.top)) continue;

						// set the shading
						iDist = 128 - CellLight[xi][xj].subcell[i2][j2];

						if (iImageType == MapCell::LAVA) {
							//iDist = 0; 
						}

						if (iDist == 128) {
							// send it to black... grass goes black
							image = &MapCell::image_array[MapCell::GRASS];
						}
						if (iDist >= 128) iDist = 127;
						if (iDist < 0) iDist = 0;
						iDist = (iDist << 5) >> 7;
						if (image == &MapCell::image_array[MapCell::CAVE]) iDist = 0;

						// possibly modify for roads
						if (MapCell::m_Road[iRoadType][i2][j2] == 1) {
							if (iRoad==1) 
								image = &MapCell::image_array[MapCell::DIRT];
							else 
								image = &MapCell::image_array[MapCell::BRICK];
						}

						// make a beach
						if (image == &MapCell::image_array[MapCell::WATER]) {
						}

						image->m_iWhichSurf = iDist;
						int iWhich = 0;
						if (image == &MapCell::image_array[MapCell::BRICK]) iWhich = iWhichFloor;

						// move ptSrc for smaller object
						CPoint ptSrc2(iWhich * 45, 0);
						
						// make src rect l,t,r,b
						CRect rcSrc( ptSrc2.x, ptSrc2.y, ptSrc2.x + 45, ptSrc2.y + 14 );

						//image->put( m_pDDSurface, ptNew, rcClip, rcSrc, 0, 0, 0 );
						//TRACE("Put main -- ");
						if (0 & iXCenter & iYCenter) {
							image->putNoClip( pMainFrame->m_pDDSScreen, ptDraw, rcSrc, 0, m_iScreenSysMem );
						} else {
							image->put( pMainFrame->m_pDDSScreen, ptDraw, rcClip, rcSrc, 0, m_iScreenSysMem );
						}

					
						//TRACE("Thru putting.\n");
						// set back to original
						image = pSaveImage;
					}
				}
			} else {
				// clear lighting numbers
				for (int j2 = 0; j2 < 8; j2++) {
					for (int i2 = 0; i2<5; i2++) {
						//if (pMainFrame->m_iOverloadLights) CellLight[xi][xj].subcell[i2][j2] = 128;
						//else 
						CellLight[xi][xj].subcell[i2][j2] = 128; //m_iLightLevel;
					}
				}

				/*
				if (!pMainFrame->m_iOverloadLights) {
					// set lighting numbers
					POSITION POS = m_AllLights.GetHeadPosition();
					int iPlayer = 1;
					while ((POS != NULL) | iPlayer) { // use '|' instead of '||' for speedup
						ObjectHolder *pOH = NULL;
						LightSource *pLight = NULL;
						CPoint ptCell( i, j );
						CPoint ptCorner( (ptCell.x+tx) * CELLX, (ptCell.y+ty) * CELLY );
						if (ptCorner.x > worldx ) ptCorner.x -= worldx;
						if (ptCorner.y > worldy ) ptCorner.y -= worldy;
						CPoint ptDelCell;
						if (POS != NULL) {
							pOH = (ObjectHolder *) m_AllLights.GetNext( POS );
							pLight = (LightSource *) (*pOH)()->GetLightSource();
							ptDelCell = pLight->m_ptCell - ptCell;
						} else {
							iPlayer = 0;
							ptDelCell = m_ptRelCell - ptCell;
						}
						
						// make sure the cell is visible from present position
						//CPoint ptCorner( pt.x - pt.y + pMainFrame->m_ptMap.x, pt.y + pMainFrame->m_ptMap.y );
						//CPoint ptCell = SetCell( ptCorner );
						//RelativeCell( ptCell, ptCell );

						// make sure its in range first
						int iInRange = 1;
						if ((ptDelCell.x > 3) | (ptDelCell.x < -3)) iInRange = 0;
						if (iInRange & ((ptDelCell.y > 3) | (ptDelCell.y < -3))) iInRange = 0;
						// now see if its visible
						if (iInRange && !IsVisible( ptCell.x, ptCell.y, 
							ptDelCell.x, ptDelCell.y )) iInRange = 0;

						for (int j2 = 0; j2 < 8; j2++) {
							for (int i2 = 0; i2<5; i2++) {
								if (iInRange & iPlayer) {
									CPoint3D ptNew( ptCorner.x + 32 * i2+16, ptCorner.y + 14 * j2+4, 0 );
									CellLight[xi][xj].subcell[i2][j2] += (int) pLight->Intensity( ptNew );
								} else if ((!iPlayer) & (!iInRange)) {
									CellLight[xi][xj].subcell[i2][j2] = -1;
								}
							}
						}
					}
				}*/
			}
			
			// draw terrain
			POSITION POS = cell.terrain.GetHeadPosition();
			while (POS != NULL) {
				ObjectHolder *pOH = cell.terrain.GetNext( POS );
				CPoint p = Offset( pMainFrame->m_ptMap, pOH->pos );
				p.x = p.x - p.y;  // Due to diagonal shift
				p += CPoint(pMainFrame->sw2+pMainFrame->ptTopLeft.x, pMainFrame->sh2+pMainFrame->ptTopLeft.y);
				Object *pObj = (*pOH)();

				CPoint3D pos3D( p.x, p.y, pOH->pos.z );
				if (pos3D.z != 0 ) {
					//CPoint3D p2 = pos3D;
					//p2 += p2;
				}

				pObj->DrawObject( pMainFrame->m_pDDSScreen, pos3D, rcClip, pOH->pos, 1 );
			}
			/*
			} else {
				image->put( m_pDDSurface, pt, rcClip, 0, 0, 0 );
			}
			*/

			// print cell number in cell
			PrintCellNumber( pt.x, pt.y , i, j );
		}
	}

	//TRACE("Return from Reset\n");

	//return DD_OK;
}

#define REMOVE 0
#define ADD 1

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

#define DCELL 6


int MapMaster::UpdateOHList(CPoint &pos) {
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
			int xj = j - ybot;

			if (move == RIGHT) {
				xbot[xj]++;
				xtop[xj]++;
				int i;
				if (j == ytop-2) i = xtop[xi] - 3;
				else i = xtop[xi] - 2;
				for (; i<=xtop[xi]; i++) {

					Image *image = cellarray[i][j].GetImage();

					// Calculate the source rect and the destination
					// point for smooth wrapping
					CRect rcClip( 0, 0, 640, 480 );
					CPoint3D &pt = ptCell[xi][i-xbot[xi]];
					image->put( m_pDDSurface, pt, rcClip, 0 );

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
					CRect rcClip( 0, 0, 640, 480 );
					CPoint3D &pt = ptCell[xi][i-xbot[xi]];
					image->put( m_pDDSurface, pt, rcClip, 0 );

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
				CRect rcClip( 0, 0, 640, 480 );
				CPoint3D &pt = ptCell[xi][i-xbot[xi]];
				image->put( m_pDDSurface, pt, rcClip, 0 );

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
					CRect rcClip( 0, 0, 640, 480 );
					CPoint3D &pt = ptCell[xi][i-xbot[xi]];
					image->put( m_pDDSurface, pt, rcClip, 0 );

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
					CRect rcClip( 0, 0, 640, 480 );
					CPoint3D &pt = ptCell[xi][i-xbot[xi]];
					image->put( m_pDDSurface, pt, rcClip, 0 );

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
					CRect rcClip( 0, 0, 640, 480 );
					CPoint3D &pt = ptCell[xi][i-xbot[xi]];
					image->put( m_pDDSurface, pt, rcClip, 0 );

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

