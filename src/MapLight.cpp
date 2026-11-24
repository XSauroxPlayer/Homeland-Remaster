// MapLight.cpp  MapMaster Light Source class
//

#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include "Object.h"
#include "mapcell.h"
#include "map.h"
#include "LightSource.h"

int MapMaster::DistanceFromLight( const CPoint3D &pt ) {

	// if in build mode, light up
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->m_iOverloadLights) return 1;

	// find that point relative to the stupid drawn cells
	CPoint ptCell = SetCell( pt );
	CPoint ptRelCell;
	RelativeCell( ptRelCell, ptCell );
	ptRelCell.y -= ybot;
	if (ptRelCell.y < 0 || ptRelCell.y > ytop-ybot) return -1; // off lighting map

	ptRelCell.x -= xbot[ ptRelCell.y ];
	if (ptRelCell.x < 0 || ptRelCell.x > xtop[ ptRelCell.y ]-xbot[ptRelCell.y]) return -1; // off lighting map

	CPoint ptRel( pt.x - ptCell.x*CELLX, pt.y - ptCell.y*CELLY );
	int i2 = ptRel.x / 32;  if (i2 > 4) i2 = 4;
	int j2 = ptRel.y / 14;  if (j2 > 7) j2 = 7;

	if (CellLight[ptRelCell.x][ptRelCell.y].subcell[i2][j2] == -1) return -1;

	int iDist = 128 - CellLight[ptRelCell.x][ptRelCell.y].subcell[i2][j2];
	if (iDist < 0) iDist = 0;
	if (iDist >= 128) iDist = 127;
	app_assert( iDist < 128 );
	return iDist;

	/*
	// need both light and darkness levels
	float fIntensity = (float) m_iLightLevel;
	POSITION POS = m_AllLights.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = (ObjectHolder *) m_AllLights.GetNext( POS );
		LightSource *pLight = (LightSource *) (*pOH)()->GetLightSource();
		
		// make sure the cell is visible from present position
		CPoint ptCell = SetCell( pt );
		RelativeCell( ptCell, ptCell );
		CPoint ptDelCell = pLight->m_ptCell - ptCell;
		// make sure its in range first
		if (ptDelCell.x > 3 || ptDelCell.x < -3) continue;
		if (ptDelCell.y > 3 || ptDelCell.y < -3) continue;
		// now see if its visible
		if (!IsVisible( ptCell.x, ptCell.y, 
			ptDelCell.x, ptDelCell.y )) continue;

		// ok, its visible, so how much light reaches
		fIntensity += pLight->Intensity( pt );
	}

	if (fIntensity < 0.0) fIntensity = 0.0;
	if (fIntensity > 99.0) fIntensity = 99.0;

	return int (99.0 - fIntensity);
	*/
}

int MapMaster::Update( const long unsigned int &iTime, const int &iTimeOfDay ) {

	if (m_iLightSource == SUNLIGHT) { // set light level by time of day
		// vary linearly from 4 to 8, then back down from 16 to 20
		switch( iTimeOfDay ) {
		case 0:
		case 1:
		case 2:
		case 3:
			m_iLightLevel = 0;
			break;
		case 4:
			m_iLightLevel = 20;
			break;
		case 5:
			m_iLightLevel = 40;
			break;
		case 6:
			m_iLightLevel = 60;
			break;
		case 7:
			m_iLightLevel = 80;
			break;
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			m_iLightLevel = 100;
			break;
		case 16:
			m_iLightLevel = 80;
			break;
		case 17:
			m_iLightLevel = 60;
			break;
		case 18:
			m_iLightLevel = 40;
			break;
		case 19:
			m_iLightLevel = 20;
			break;
		case 20:
		case 21:
		case 22:
		case 23:
		default: 
			m_iLightLevel = 0;
			break;
		}

	}

	POSITION POS = m_AllLights.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = (ObjectHolder *) m_AllLights.GetNext( POS );
		LightSource *pLight = (LightSource *) (*pOH)()->GetLightSource();
		if (pLight == NULL) continue; // can happen when you die with torch in hand
		if (pLight->UpdateFlicker( iTime ) == -3) { // done... delete it
			int iRemove = Remove( pOH->pos, pOH );
			app_assert( iRemove );
			if (pLight->m_pHolder != NULL) {
				pLight->m_pHolder->ob = NULL; 
			}
			delete pLight;
			delete pOH;
		}
	}

	return 1;
}


int GetShadeNumber( const CPoint3D &ptTrue, const int &iShades ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	MapMaster *pMapMaster = pMainFrame->map_master;

	int iDist = pMapMaster->DistanceFromLight( ptTrue );
	if (iDist < 0) return -1;

	iDist = ( iDist * iShades ) >> 7;
	if (iDist > iShades-1) iDist = iShades-1;
	if (iDist < 0) iDist = 0;

	return iDist;
}

int LightSource::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
						   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (pMainFrame->build_mode == 1 || m_iDerived) 
		return Object::DrawObject( pDDSurface, pt, rScreen, ptTrue, iOpaque );

	else return 0;
}


