#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include <direct.h>
#include <math.h>
#include "object.h"
#include "obj_hold.h"
#include "bitmap.h"
#include "land.h"
#include "map.h"
#include "mapcell.h"
#include "DiBitmap.h"
#include "Group.h"
#include "AStar.h"
#include "Fileio.h"
#include "DSound.h"

CDSound *Land::m_pSound[ st_AllSounds ];
int Land::m_iNum;

Land::Land(CString n) : Object( n ) { 
	m_iLandType = NONE;
	moveable = 0;
	image_type = MapCell::GRASS;
	BoundingBox = CRect(0,0,0,0);
	pTopLeft = CPoint( 0, 0);
	use_bitmap = 0;
	m_pDIB = NULL;
	filename = CString("");
	m_dEncounterTimeAvg = (double) 0.0;
	m_iEncounterTimeTot = 0;
	m_iEncounterTimeNext = 0;

	m_iLightSource = 0; // LEVEL Lighting
	m_iLightLevel = 0; // dark

	m_iSongExploring = m_iSongCombat = 1;
	m_iNum++;
}

Land::~Land() {
	m_iNum--;
	if (m_iNum==0) {
		for (int i=0; i< st_AllSounds; i++) {
			if (m_pSound[i] != NULL) {
				m_pSound[i]->Stop();
				delete m_pSound[i], m_pSound[i] = NULL;
			}
		}
	}

	// clear out sounds
	if (m_iLandType == FOREST) {
		if (m_pSound[SWAMP] != NULL) delete m_pSound[SWAMP], m_pSound[SWAMP] = NULL;
		if (m_pSound[OWL] != NULL) delete m_pSound[OWL], m_pSound[OWL] = NULL;
		if (m_pSound[TOAD] != NULL) delete m_pSound[TOAD], m_pSound[TOAD] = NULL;
		if (m_pSound[CARDINAL] != NULL) delete m_pSound[CARDINAL], m_pSound[CARDINAL] = NULL;
		if (m_pSound[BIRDCALL] != NULL) delete m_pSound[BIRDCALL], m_pSound[BIRDCALL] = NULL;
	} else if (m_iLandType == SEWERS) {
		if (m_pSound[DRIPS] != NULL) delete m_pSound[DRIPS], m_pSound[DRIPS] = NULL;
		if (m_pSound[DRIP] != NULL) delete m_pSound[DRIP], m_pSound[DRIP] = NULL;
		if (m_pSound[BATS] != NULL) delete m_pSound[BATS], m_pSound[BATS] = NULL;
	} else if (m_iLandType == VOLCANO) {
		if (m_pSound[VOLCANO_SOUNDS] != NULL) delete m_pSound[VOLCANO_SOUNDS], m_pSound[VOLCANO_SOUNDS] = NULL;
		if (m_pSound[BUBBLE1] != NULL) delete m_pSound[BUBBLE1], m_pSound[BUBBLE1] = NULL;
		if (m_pSound[BUBBLE2] != NULL) delete m_pSound[BUBBLE2], m_pSound[BUBBLE2] = NULL;
	} else if (m_iLandType == BLIZZARD) {
		if (m_pSound[BLIZZARD_SOUNDS] != NULL) delete m_pSound[BLIZZARD_SOUNDS], m_pSound[BLIZZARD_SOUNDS] = NULL;
		if (m_pSound[ICE_BREAK] != NULL) delete m_pSound[ICE_BREAK], m_pSound[ICE_BREAK] = NULL;
		if (m_pSound[GUST1] != NULL) delete m_pSound[GUST1], m_pSound[GUST1] = NULL;
		if (m_pSound[GUST2] != NULL) delete m_pSound[GUST2], m_pSound[GUST2] = NULL;
	} else if (m_iLandType == TOMB) {
		if (m_pSound[TOMB_SOUNDS] != NULL) delete m_pSound[TOMB_SOUNDS], m_pSound[TOMB_SOUNDS] = NULL;
		if (m_pSound[MOAN] != NULL) delete m_pSound[MOAN], m_pSound[MOAN] = NULL;
		if (m_pSound[LAUGH] != NULL) delete m_pSound[LAUGH], m_pSound[LAUGH] = NULL;
		if (m_pSound[WHISPER] != NULL) delete m_pSound[WHISPER], m_pSound[WHISPER] = NULL;
	} else if (m_iLandType == STORM) {
		if (m_pSound[STORM_SOUNDS] != NULL) delete m_pSound[STORM_SOUNDS], m_pSound[STORM_SOUNDS] = NULL;
		if (m_pSound[THUNDER] != NULL) delete m_pSound[THUNDER], m_pSound[THUNDER] = NULL;
		if (m_pSound[LIGHTNING1] != NULL) delete m_pSound[LIGHTNING1], m_pSound[LIGHTNING1] = NULL;
		if (m_pSound[LIGHTNING2] != NULL) delete m_pSound[LIGHTNING2], m_pSound[LIGHTNING2] = NULL;
	} else if (m_iLandType == FOREST2) {
		if (m_pSound[SWAMP] != NULL) delete m_pSound[SWAMP], m_pSound[SWAMP] = NULL;
		if (m_pSound[OWL] != NULL) delete m_pSound[OWL], m_pSound[OWL] = NULL;
		if (m_pSound[TOAD] != NULL) delete m_pSound[TOAD], m_pSound[TOAD] = NULL;
		if (m_pSound[WOLVES] != NULL) delete m_pSound[WOLVES], m_pSound[WOLVES] = NULL;
	}

	// maybe delete parts
	int iCnt = 0;
	while (!part.IsEmpty()) {
		/*
		TRACE1("iCnt %d\n", iCnt );
		if (iCnt == 1638) {
			iCnt = iCnt;
		}
		iCnt++;
		*/
		ObjectHolder *pHolder = (ObjectHolder *) part.RemoveTail();
		// go thru and clear out matching ships... who cares how they got there
		POSITION POS;
		while ( (POS = part.Find( pHolder )) != NULL) {
			part.RemoveAt( POS );
		}

		if (pHolder->ob != NULL) {
			pHolder->ob->m_pHolder = NULL;  // so it won't try to delete the holder we're about to delete
			delete (*pHolder)();
		}
		delete pHolder;

	}

	if (m_pDIB != NULL) delete m_pDIB;
	while (!m_RandomEncounters.IsEmpty()) delete m_RandomEncounters.RemoveTail();
}


extern CPoint SetCell( CPoint &p );

void Land::CalculateArea( MapMaster *map_master ) { 
	if (!use_bitmap) return;
	BoundingBox = CRect( pTopLeft.x, pTopLeft.y, 
		pTopLeft.x + m_pDIB->m_pbiInfo->bmiHeader.biWidth, pTopLeft.y + m_pDIB->GetHeight() );
	map_master->MapToWorld( BoundingBox );
}

int Land::GetThumbnailValue( CDIBitmap *pDIB, int dx, int dy) {
	dx *= 2;
	dy *= 2;
	return pDIB->m_pBits[ (pDIB->GetHeight() - dy - 1)*pDIB->GetLineSize() + dx];
}

int Land::In( const int &xcell, const int &ycell, MapMaster *map_master ) {
	if (!use_bitmap) {
		int iImageType = ImageType();
		
		int dx = xcell - map_master->tx;
		int dy = ycell - map_master->ty;
		if (dx < 0) dx += map_master->worldcellx;
		if (dx >= map_master->worldcellx) dx -= map_master->worldcellx;
		if (dy < 0) dy += map_master->worldcelly;
		if (dy >= map_master->worldcelly) dy -= map_master->worldcelly;
		if (iImageType == MapCell::CAVE || iImageType == MapCell::SPACE) 
			map_master->SetThumbnailValue( dx, dy, 0 );
		return iImageType;
	}

	// bitmap useage
	CPoint p = CPoint(xcell, ycell)- pTopLeft;
	if (p.x < 0) p.x += map_master->worldcellx;
	if (p.x >= map_master->worldcellx) p.x -= map_master->worldcellx;
	if (p.y < 0) p.y += map_master->worldcelly;
	if (p.y >= map_master->worldcelly) p.y -= map_master->worldcelly;
	if (p.x < 0 || p.x > m_pDIB->m_pbiInfo->bmiHeader.biWidth-1) return -1;
	if (p.y < 0 || p.y > m_pDIB->GetHeight()-1) return -1;

	int value = m_pDIB->m_pBits[(m_pDIB->GetHeight() - p.y - 1) *
		m_pDIB->GetLineSize() + p.x];

	int dx = xcell - map_master->tx;
	int dy = ycell - map_master->ty;
	if (dx < 0) dx += map_master->worldcellx;
	if (dx >= map_master->worldcellx) dx -= map_master->worldcellx;
	if (dy < 0) dy += map_master->worldcelly;
	if (dy >= map_master->worldcelly) dy -= map_master->worldcelly;
	return BitmapImageType( value );
}

// The terrain a land bitmap's byte stands for (-1: none, the land below shows): eight shades per
// kind of ground (remaster: shared with the world map, RemasterMap.cpp).
int Land::BitmapImageType( int value ) {
	int hvalue = value / 8 - 1;
	int lvalue = value % 8;
	if (hvalue < 0) return -1;
	else if (hvalue == 0) { // grass, forest
		if (lvalue == 0) {
			return MapCell::GRASS;
		} else if (lvalue == 1) {
			return MapCell::LIGHT_FOREST;
		} else if (lvalue == 2) {
			return MapCell::HEAVY_FOREST;
		} else if (lvalue == 4) {
			return MapCell::CROPS;
		} else {
			return MapCell::GRASS_ONLY;
		}
	} else if (hvalue == 1 ) { // dirt
		if (lvalue == 0) return MapCell::DIRT;
		else return MapCell::WOOD;
	} else if (hvalue == 2 ) { // brick floor
		return MapCell::BRICK;
	} else if (hvalue == 3 ) { // water
		if (lvalue == 0) return MapCell::WATER;
		else if (lvalue == 1) return MapCell::WATER_STORM;
		return MapCell::WATER;
	} else if (hvalue == 4 ) { // road
		if (lvalue == 0) return MapCell::DIRT;
		else return MapCell::WOOD;
	} else if (hvalue == 5 ) { // mtns
		//if (lvalue == 0) return MapCell::LIGHT_MOUNTAIN;
		//else 
		return MapCell::HEAVY_MOUNTAIN;
	} else if (hvalue == 6 ) { // rocky
		return MapCell::ROCKY;
	} else if (hvalue == 7 ) { // cave floor
		if (lvalue == 0) return MapCell::CAVE;
		else return MapCell::SPACE;
	} else if (hvalue == 8) { // road
		if (lvalue == 0) return MapCell::ROAD_NSWE;
		else if (lvalue == 1) return MapCell::ROAD_NS;
		else if (lvalue == 2) return MapCell::ROAD_WE;
		else if (lvalue == 3) return MapCell::ROAD_SWE;
		else if (lvalue == 4) return MapCell::ROAD_NWE;
		else if (lvalue == 5) return MapCell::ROAD_NSW;
		else if (lvalue == 6) return MapCell::ROAD_NSE;
		else if (lvalue == 7) return MapCell::ROAD_SE;
		else return -1;
	} else if (hvalue == 9) { // road
		if (lvalue == 0) return MapCell::ROAD_NW;
		else if (lvalue == 1) return MapCell::ROAD_NE;
		else if (lvalue == 2) return MapCell::ROAD_SW;
		else if (lvalue == 3) return MapCell::ROAD_S;
		else if (lvalue == 4) return MapCell::ROAD_N;
		else if (lvalue == 5) return MapCell::ROAD_E;
		else if (lvalue == 6) return MapCell::ROAD_W;
		else return -1;
	} else if (hvalue == 10) { // road
		if (lvalue == 0) return MapCell::DROAD_NSWE;
		else if (lvalue == 1) return MapCell::DROAD_NS;
		else if (lvalue == 2) return MapCell::DROAD_WE;
		else if (lvalue == 3) return MapCell::DROAD_SWE;
		else if (lvalue == 4) return MapCell::DROAD_NWE;
		else if (lvalue == 5) return MapCell::DROAD_NSW;
		else if (lvalue == 6) return MapCell::DROAD_NSE;
		else if (lvalue == 7) return MapCell::DROAD_SE;
		else return -1;
	} else if (hvalue == 11) { // road
		if (lvalue == 0) return MapCell::DROAD_NW;
		else if (lvalue == 1) return MapCell::DROAD_NE;
		else if (lvalue == 2) return MapCell::DROAD_SW;
		else if (lvalue == 3) return MapCell::DROAD_S;
		else if (lvalue == 4) return MapCell::DROAD_N;
		else if (lvalue == 5) return MapCell::DROAD_E;
		else if (lvalue == 6) return MapCell::DROAD_W;
		else return -1;
	} else if (hvalue == 13) { // ice
		if (lvalue == 0) {
			return MapCell::ICE;
		}
		else if (lvalue == 1) return MapCell::ICE_MOUNTAIN;
		else return -1;
	} else if (hvalue == 15) { // ice
		if (lvalue == 0) return MapCell::SAND;
		else if (lvalue == 1) return MapCell::SAND_MOUNTAIN;
		else return -1;
	} else if (hvalue == 16) { // ice
		if (lvalue == 0) return MapCell::FIRE_MOUNTAIN;
		else if (lvalue == 1) return MapCell::LAVA;
		else if (lvalue == 2) return MapCell::HARD_LAVA;
		else return -1;
	} else return -1;
}

int Land::LeaveLand() {
	if (m_iLandType == FOREST) {
		m_pSound[ SWAMP ]->Stop();
	} else if (m_iLandType == SEWERS) {
		m_pSound[ DRIPS ]->Stop();
	} else if (m_iLandType == VOLCANO) {
		m_pSound[ VOLCANO_SOUNDS ]->Stop();
	} else if (m_iLandType == BLIZZARD) {
		m_pSound[ BLIZZARD_SOUNDS ]->Stop();
	} else if (m_iLandType == TOMB) {
		m_pSound[ TOMB_SOUNDS ]->Stop();
	} else if (m_iLandType == STORM) {
		m_pSound[ STORM_SOUNDS ]->Stop();
	} else if (m_iLandType == FOREST2) {
		m_pSound[ SWAMP ]->Stop();
	}

	return 1;
}

int Land::Do( unsigned long time ) {
	// remaster: the clock ticks more often now (CMainFrame::OnTimer); the ambient sounds
	// keep one roll of their chances per 100 game ms, as at the original ticks
	static unsigned long s_iNextRoll = 0;
	if (time + 1000 < s_iNextRoll || time > s_iNextRoll + 1000) s_iNextRoll = time;  // a load, a long pause
	const bool bRoll = time >= s_iNextRoll;
	if (bRoll) s_iNextRoll += 100;
	// play a swampy sound
	if (m_iLandType == FOREST) {
		if (m_pSound[ SWAMP ] == NULL) {
			if (m_pSound[SWAMP] == NULL) m_pSound[SWAMP] = new CDSound( "Swamp.wav" );
			if (m_pSound[OWL] == NULL) m_pSound[OWL] = new CDSound( "Owl.wav" );
			if (m_pSound[TOAD] == NULL) m_pSound[TOAD] = new CDSound( "Toad.wav" );
			if (m_pSound[CARDINAL] == NULL) m_pSound[CARDINAL] = new CDSound( "Cardinal.wav" );
			if (m_pSound[BIRDCALL] == NULL) m_pSound[BIRDCALL] = new CDSound( "Birdcall.wav" );
		}
		m_pSound[ SWAMP ]->Play( 0, -2000, 1 );

		for (int i=OWL; i<=BIRDCALL; i++) {
			if (bRoll && ::rand()%300==0) {
				m_pSound[ i ]->Play( -10000 + rand()%20000, -6000 + rand()%5000 );
			}
		}
	} else if (m_iLandType == SEWERS) {
		if (m_pSound[ DRIPS ] == NULL) {
			m_pSound[DRIPS] = new CDSound( "Sewers.wav" );
			m_pSound[DRIP] = new CDSound( "Drip.wav" );
			m_pSound[BATS] = new CDSound( "Bats.wav" );
		}

		m_pSound[ DRIPS ]->Play( 0, -2500, 1 );
		for (int i=DRIP; i<=BATS; i++) {
			if (bRoll && ::rand()%300==0) {
				m_pSound[ i ]->Play( -10000 + rand()%20000, -6000 + rand()%5000 );
			}
		}
	} else if (m_iLandType == VOLCANO) {
		if (m_pSound[ VOLCANO_SOUNDS ] == NULL) {
			m_pSound[VOLCANO_SOUNDS] = new CDSound( "Volcano.wav" );
			m_pSound[BUBBLE1] = new CDSound( "Bubble1.wav" );
			m_pSound[BUBBLE2] = new CDSound( "Bubble2.wav" );
		}

		m_pSound[ VOLCANO_SOUNDS ]->Play( 0, -1000, 1 );
		for (int i=BUBBLE1; i<=BUBBLE2; i++) {
			if (bRoll && ::rand()%100==0) {
				m_pSound[ i ]->Play( -10000 + rand()%20000, -6000 + rand()%5000 );
			}
		}

	} else if (m_iLandType == BLIZZARD) {
		if (m_pSound[ BLIZZARD_SOUNDS ] == NULL) {
			m_pSound[BLIZZARD_SOUNDS] = new CDSound( "WindBlizzard.wav" );
			m_pSound[ICE_BREAK] = new CDSound( "IceBreak.wav" );
			m_pSound[GUST1] = new CDSound( "Gust1.wav" );
			m_pSound[GUST2] = new CDSound( "Gust2.wav" );
		}

		m_pSound[ BLIZZARD_SOUNDS ]->Play( 0, -2000, 1 );
		for (int i=ICE_BREAK; i<=GUST2; i++) {
			if (bRoll && ::rand()%100==0) {
				m_pSound[ i ]->Play( -10000 + rand()%20000, -6000 + rand()%5000 );
			}
		}
	} else if (m_iLandType == TOMB) {
		if (m_pSound[ TOMB_SOUNDS ] == NULL) {
			m_pSound[TOMB_SOUNDS] = new CDSound( "WindCave.wav" );
			m_pSound[MOAN] = new CDSound( "GhostMoan.wav" );
			m_pSound[LAUGH] = new CDSound( "GhostLaugh.wav" );
			m_pSound[WHISPER] = new CDSound( "GhostWhisper.wav" );
		}

		m_pSound[ TOMB_SOUNDS ]->Play( 0, -1000, 1 );
		for (int i=MOAN; i<=WHISPER; i++) {
			if (bRoll && ::rand()%75==0) {
				m_pSound[ i ]->Play( -10000 + rand()%20000, -5500 + rand()%5000 );
			}
		}
	} else if (m_iLandType == STORM) {
		if (m_pSound[ STORM_SOUNDS ] == NULL) {
			m_pSound[STORM_SOUNDS] = new CDSound( "Storm.wav" );
			m_pSound[THUNDER] = new CDSound( "Thunder.wav" );
			m_pSound[LIGHTNING1] = new CDSound( "Lightning1.wav" );
			m_pSound[LIGHTNING2] = new CDSound( "Lightning2.wav" );
		}

		m_pSound[ STORM_SOUNDS ]->Play( 0, -1000, 1 );
		for (int i=THUNDER; i<=LIGHTNING2; i++) {
			if (bRoll && ::rand()%100==0) {
				m_pSound[ i ]->Play( -10000 + rand()%20000, -5500 + rand()%5000 );
			}
		}
	} else if (m_iLandType == FOREST2) {
		if (m_pSound[ SWAMP ] == NULL) {
			if (m_pSound[SWAMP] == NULL) m_pSound[SWAMP] = new CDSound( "Swamp.wav" );
			if (m_pSound[OWL] == NULL) m_pSound[OWL] = new CDSound( "Owl.wav" );
			if (m_pSound[TOAD] == NULL) m_pSound[TOAD] = new CDSound( "Toad.wav" );
			if (m_pSound[WOLVES] == NULL) m_pSound[WOLVES] = new CDSound( "Wolves.wav" );
		}
		m_pSound[ SWAMP ]->Play( 0, -2000, 1 );

		for (int i=OWL; i<=TOAD; i++) {
			if (bRoll && ::rand()%300==0) {
				m_pSound[ i ]->Play( -10000 + rand()%20000, -6000 + rand()%5000 );
			}
		}
			if (bRoll && ::rand()%100==0) {
				m_pSound[ WOLVES ]->Play( -10000 + rand()%20000, -6000 + rand()%5000 );
			}
	}

	if (m_iEncounterTimeNext == 0) {
		// set time for next encounter
		double dT = m_dEncounterTimeAvg * 
			log( ((double) ::rand() + (double) 1.0) / ((double) (RAND_MAX) + (double) 1.0) ) ;
		if (dT > -20000) dT = -20000;
		if (dT < -300000) dT = -300000;
		m_iEncounterTimeNext = time - (int) dT;
		return 0;
	}

	if (m_iEncounterTimeTot == 0) return 0;
		

 	if ( time > m_iEncounterTimeNext ) { // we have an encounter!!!
		// set time for next encounter
		double dT = m_dEncounterTimeAvg * 
			log( ((double) ::rand() + (double) 1.0) / ((double) (RAND_MAX) + (double) 1.0) ) ;
		// clip to 10 sec or 2.5 min
		if (dT > -20000) dT = -20000;
		if (dT < -300000) dT = -300000;
		m_iEncounterTimeNext = time - (int) dT;

		// now choose an encounter
		int iWhich = ::rand() % (m_iEncounterTimeTot / 1000);
		POSITION pos = m_RandomEncounters.GetHeadPosition();
		RandomEncounter *pRandEnctr = NULL;
		while (pos != NULL) {
			pRandEnctr = (RandomEncounter *) m_RandomEncounters.GetNext( pos );
			iWhich -= (pRandEnctr->m_iTimeInterval );
			if (iWhich <= 0) pos = NULL;
		}
		if (pRandEnctr != NULL) {
			Group *pNewGroup = new Group( *pRandEnctr->m_pGroup );
			pNewGroup->m_bRandomEncounter = TRUE;
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

			// now lets move this point around the edge some
			CPoint pt = pMainFrame->m_ptMap;
			float x = (float) (-300 + ::rand() % 600) ;
			float y = (float) sqrt( (float) ( 40000.0 - (x*x*4.0)/9.0 ) );
			if (::rand()%2) y = -y;
			pt += CPoint( (int) x, (int) y );

			// make sure new point is in correct land
			CPoint3D p3D(pt.x, pt.y, 0);
			pMainFrame->map_master->UpdatePos( p3D );
			CPoint ptNewCell = pMainFrame->map_master->SetCell( p3D );
			int cx = ptNewCell.x - pMainFrame->map_master->tx;
			int cy = ptNewCell.y - pMainFrame->map_master->ty;
			if (cx < 0) cx += pMainFrame->map_master->worldcellx;
			if (cy < 0) cy += pMainFrame->map_master->worldcelly;
			if ( pMainFrame->map_master->cellarray[cx][cy].land != this ) {
				delete pNewGroup;
				return 0;
			}

			// should do a check to make sure the player is reachable
			// so that enemy does not stack up behind locked doors.
			CPoint ptCurrentCell = pMainFrame->map_master->SetCell( pMainFrame->m_ptMap );
			Path pPath;
			pPath.Init( ptCurrentCell.x, ptCurrentCell.y, ptNewCell.x, ptNewCell.y, pMainFrame->map_master );
			if (!pPath) { // a path is found... I know, skrewy convention
			} else {
				delete pNewGroup;
				return 0;
			}

			pNewGroup->AddToMap( pt );
			pNewGroup->special_name = CString("Random");
		}
	}
	return 1;
}

int Land::LoadBitmap( const CString &szFileName ) {
	// Create a DC compatible with the screen
	CDC dcScreen;
	dcScreen.CreateCompatibleDC(NULL);

	// Load the bitmap 
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	chdir( pMainFrame->base_dir + pMainFrame->temp_dir );
	m_pDIB = new CDIBitmap(&dcScreen, szFileName, FALSE);
	if (m_pDIB == NULL) {
		AfxMessageBox( "Error loading bitmap" );
		return 0;
	}
	use_bitmap = 1;

	return 1;
}

int Land::SetBitmapMapping() {
	// change to base directory
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	chdir( pMainFrame->base_dir + pMainFrame->temp_dir );

	// get bitmap name
	CString ext = _T("bmp");
	CString szFilter = CString("Bitmap Files (*.bmp) | *.bmp;*.bmp ||");
	filename = CString("");

	CFileDialog load_dlg(TRUE, ext, filename, 
		OFN_HIDEREADONLY | OFN_LONGNAMES | OFN_PATHMUSTEXIST, 
		szFilter, NULL );
	if (load_dlg.DoModal() == IDOK) {
		filename = load_dlg.GetFileName();
			// now tack on path
		int ret = LoadBitmap( GetBasePath() + CString("Images\\") + filename );

		chdir( pMainFrame->base_dir + pMainFrame->temp_dir );
		return ret;
	} else {
		chdir( pMainFrame->base_dir + pMainFrame->temp_dir );
		return 0;
	}

	
}

IMPLEMENT_SERIAL( Land, Object, VERSIONABLE_SCHEMA|6);

void Land::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );
	part.Serialize( ar );

	POSITION POS = part.GetHeadPosition();

	if (ar.IsStoring()) {
		ar << image_type;
		ar << BoundingBox;
		ar << pTopLeft;
		ar << use_bitmap;
		ar << filename;
		m_RandomEncounters.Serialize( ar );
		ar << m_iSongCombat << m_iSongExploring;
		ar << m_iLightSource << m_iLightLevel;
		ar << m_iLandType;
	} else {

		ar >> image_type;
		ar >> BoundingBox;

		ar >> pTopLeft;
		ar >> use_bitmap;
		ar >> filename;
		if (use_bitmap) LoadBitmap( GetBasePath() + CString("Images\\") + filename );
		m_RandomEncounters.Serialize( ar );

		ar >> m_iSongCombat >> m_iSongExploring;

		if (nVersion > 4) {
			ar >> m_iLightSource >> m_iLightLevel;
		}

		if (nVersion > 5) {
			ar >> m_iLandType;
		}

		InitRandomEncounters();
			
	}

	if (m_iLandType == FOREST) {
		if (m_pSound[SWAMP] == NULL) m_pSound[SWAMP] = new CDSound( "Swamp.wav" );
		if (m_pSound[OWL] == NULL) m_pSound[OWL] = new CDSound( "Owl.wav" );
		if (m_pSound[TOAD] == NULL) m_pSound[TOAD] = new CDSound( "Toad.wav" );
		if (m_pSound[CARDINAL] == NULL) m_pSound[CARDINAL] = new CDSound( "Cardinal.wav" );
		if (m_pSound[BIRDCALL] == NULL) m_pSound[BIRDCALL] = new CDSound( "Birdcall.wav" );
	} else if (m_iLandType == SEWERS) {
		if (m_pSound[DRIPS] == NULL) m_pSound[DRIPS] = new CDSound( "Sewers.wav" );
		if (m_pSound[DRIP] == NULL) m_pSound[DRIP] = new CDSound( "Drip.wav" );
		if (m_pSound[BATS] == NULL) m_pSound[BATS] = new CDSound( "Bats.wav" );
	} else if (m_iLandType == VOLCANO) {
		if (m_pSound[VOLCANO_SOUNDS] == NULL) m_pSound[VOLCANO_SOUNDS] = new CDSound( "Volcano.wav" );
		if (m_pSound[BUBBLE1] == NULL) m_pSound[BUBBLE1] = new CDSound( "Bubble1.wav" );
		if (m_pSound[BUBBLE2] == NULL) m_pSound[BUBBLE2] = new CDSound( "Bubble2.wav" );
	} else if (m_iLandType == BLIZZARD) {
		if (m_pSound[BLIZZARD_SOUNDS] == NULL) m_pSound[BLIZZARD_SOUNDS] = new CDSound( "WindBlizzard.wav" );
		if (m_pSound[ICE_BREAK] == NULL) m_pSound[ICE_BREAK] = new CDSound( "IceBreak.wav" );
		if (m_pSound[GUST1] == NULL) m_pSound[GUST1] = new CDSound( "Gust1.wav" );
		if (m_pSound[GUST2] == NULL) m_pSound[GUST2] = new CDSound( "Gust2.wav" );
	} else if (m_iLandType == TOMB) {
		if (m_pSound[TOMB_SOUNDS] == NULL) m_pSound[TOMB_SOUNDS] = new CDSound( "WindCave.wav" );
		if (m_pSound[MOAN] == NULL) m_pSound[MOAN] = new CDSound( "GhostMoan.wav" );
		if (m_pSound[LAUGH] == NULL) m_pSound[LAUGH] = new CDSound( "GhostLaugh.wav" );
		if (m_pSound[WHISPER] == NULL) m_pSound[WHISPER] = new CDSound( "GhostWhisper.wav" );
	} else if (m_iLandType == STORM) {
		if (m_pSound[STORM_SOUNDS] == NULL) m_pSound[STORM_SOUNDS] = new CDSound( "Storm.wav" );
		if (m_pSound[THUNDER] == NULL) m_pSound[THUNDER] = new CDSound( "Thunder.wav" );
		if (m_pSound[LIGHTNING1] == NULL) m_pSound[LIGHTNING1] = new CDSound( "Lightning1.wav" );
		if (m_pSound[LIGHTNING2] == NULL) m_pSound[LIGHTNING2] = new CDSound( "Lightning2.wav" );
	} else if (m_iLandType == FOREST2) {
		if (m_pSound[SWAMP] == NULL) m_pSound[SWAMP] = new CDSound( "Swamp.wav" );
		if (m_pSound[OWL] == NULL) m_pSound[OWL] = new CDSound( "Owl.wav" );
		if (m_pSound[TOAD] == NULL) m_pSound[TOAD] = new CDSound( "Toad.wav" );
		if (m_pSound[WOLVES] == NULL) m_pSound[WOLVES] = new CDSound( "Wolves.wav" );
	}

}

void Land::InitRandomEncounters() {
	// set up encounter times
	POSITION pos = m_RandomEncounters.GetHeadPosition();
	m_iEncounterTimeTot = 0;
	m_iEncounterTimeNext = 0;
	double dInverseEncTimeAvg = 0.0;
	while (pos != NULL) {
		RandomEncounter *pRandomEnctr = (RandomEncounter *) m_RandomEncounters.GetNext( pos );
		m_iEncounterTimeTot += pRandomEnctr->m_iTimeInterval * 2000;
		dInverseEncTimeAvg += (double) 1.0 / (double) (pRandomEnctr->m_iTimeInterval*2000) ;
	}
	m_dEncounterTimeAvg = (double) 1.0 / dInverseEncTimeAvg;
}


IMPLEMENT_SERIAL( RandomEncounter, Object, 1 );

void RandomEncounter::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_pGroup;
		ar << m_iTimeInterval;
	} else {
		ar >> m_pGroup;
		ar >> m_iTimeInterval;
	}
}

RandomEncounter::~RandomEncounter() {
	if (m_pGroup != NULL) delete m_pGroup;
}

CString RandomEncounter::GetSpecialName() {
	char msg[200];
	sprintf( msg, "%s [%d]", m_pGroup->GetSpecialName(), m_iTimeInterval );
	return CString( msg );
}


