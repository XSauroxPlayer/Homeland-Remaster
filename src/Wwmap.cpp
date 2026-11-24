#include "stdafx.h"
#include "Homeland.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "defs.h"
#include "bitmap.h"
#include "object.h"
#include "obj_hold.h"
#include "objects.h"
#include "mapcell.h"
#include "map.h"
#include "Useable.h"
#include "Useables.h"



CPoint3D GetRandomPosition( CPoint3D ptBase, const int &iBorder ) {
	// keep 3 away from either end
	//int x = int ( drand() * 60.0 ) + 3;
	//int y = int ( drand() * 40.0 ) + 3;

	// only put them on even numbers
	int iBorder2 = iBorder + iBorder;
	ptBase.x += (::rand() % (CELLX-iBorder2)) + iBorder;
	ptBase.y += (::rand() % (CELLY-iBorder2)) + iBorder;

	// get on even point
	if (ptBase.x % 2) ptBase.x++;
	if (ptBase.y % 2) ptBase.y++;

	//char msg[80];
	//sprintf(msg, "%d %d", ptBase.x, ptBase.y);
	//AfxMessageBox( msg );
	return ptBase;
}

int MapMaster::SetImage( CPoint &pos, MapCell &mc ) {
	int image_num = mc.WhichImage();
	mc.image = &mc.image_array[ image_num ];

	//mc.ClearInherent();
	// set up some degree of randomization
	int save_rand = rand();
	srand( pos.x + pos.y * worldcellx );


	// add inherents
	// only important for certain types
	CPoint3D pos3D( pos.x*CELLX, pos.y*CELLY, 0 );
	CPoint ptCell = SetCell( pos3D );
	switch( mc.m_iRoadNum ) {
		case MapCell::GRASS: {
			for (int i=0; i<5; i++) {
				if ( ::rand() %2 ) {
					Object *pWhich = pShrub[ ::rand() % 4 ];
					ObjectHolder *oh1 = new ObjectHolder( GetRandomPosition( pos3D, 6 ), pWhich );
					mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
				}
			}
			if ( ::rand() % 5==1 ) {
				int iWhich = ::rand() % 11;
				if (iWhich < 3) {
					Object *pWhich = DarkPatch[ 0 ];
					ObjectHolder *oh1 = new ObjectHolder( GetRandomPosition( pos3D, 20), pWhich );
					mc.terrain.Insert( oh1, ptCell.x, ptCell.y  );
				} else if (iWhich < 6) {
					Object *pWhich = DarkPatch[ 1 ];
					ObjectHolder *oh1 = new ObjectHolder( GetRandomPosition( pos3D, 20), pWhich );
					mc.terrain.Insert( oh1, ptCell.x, ptCell.y  );
					oh1 = new ObjectHolder( GetRandomPosition( pos3D, 20), pWhich );
					mc.terrain.Insert( oh1, ptCell.x, ptCell.y  );
					oh1 = new ObjectHolder( GetRandomPosition( pos3D, 20), pWhich );
					mc.terrain.Insert( oh1, ptCell.x, ptCell.y  );
				} else if (iWhich < 9) {
					Object *pWhich = DarkPatch[ 2 ];
					ObjectHolder *oh1 = new ObjectHolder( GetRandomPosition( pos3D, 20), pWhich );
					mc.terrain.Insert( oh1, ptCell.x, ptCell.y  );
					oh1 = new ObjectHolder( GetRandomPosition( pos3D, 20), pWhich );
					mc.terrain.Insert( oh1, ptCell.x, ptCell.y  );
				} else if (iWhich < 10) {
					Object *pWhich = Mountain[ 2 ];
					ObjectHolder *oh1 = new ObjectHolder( GetRandomPosition( pos3D, 20), pWhich );
					mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
				} else {
					Object *pWhich = Mountain[ 3 ];
					ObjectHolder *oh1 = new ObjectHolder( GetRandomPosition( pos3D, 30), pWhich );
					mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
				}
			}
							 }
			break;
		case MapCell::LIGHT_FOREST: {
			if ( ::rand() %2 ) {
				Object *pWhich = pShrub[ ::rand() % 4 ];
				ObjectHolder *oh1 = new ObjectHolder( GetRandomPosition( pos3D, 6 ), pWhich );
					mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
			}
			if ( ::rand() % 2 ) {
				Object *pWhich = Tree[1];
				ObjectHolder *oh1 = new ObjectHolder( GetRandomPosition( pos3D, 6 ), pWhich );
					mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
			}
			if ( ::rand() % 2 ) {
				// 50% change of having a tree
				Object *pWhich = ( ::rand() % 2 ) ? Tree[0] : Tree[1] ;
				ObjectHolder *oh1 = new ObjectHolder( GetRandomPosition( pos3D, 6 ), pWhich );
					mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
			}
						   }
			break;
		case MapCell::HEAVY_FOREST: {
			{	// definately 1 tree
				Object *pWhich = Tree[0];
				ObjectHolder *oh1 = new ObjectHolder( GetRandomPosition( pos3D, 6 ), pWhich );
					mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
			}
			if ( ::rand() % 2 ) {
				// 50% change of having a 2nd tree
				int iWhich = ::rand() % 3;
				Object *pWhich = Tree[ iWhich ];
				ObjectHolder *oh2 = new ObjectHolder( GetRandomPosition( pos3D, 6 ), pWhich );
					mc.inherent.Insert( oh2, ptCell.x, ptCell.y  );
			}
			if ( (::rand() % 4) == 1) { 
				// 25% change of having a 3rd tree
				Object *pWhich = ( ::rand() % 2 ) ? Tree[0] : Tree[1] ;
				ObjectHolder *oh3 = new ObjectHolder( GetRandomPosition( pos3D, 6 ), pWhich );
					mc.inherent.Insert( oh3, ptCell.x, ptCell.y  );
			}
			}
			break;
		case MapCell::CROPS: {
			for (int i=0; i<5; i++) {
				for (int j=0; j<2; j++) {
					Object *pWhich = pShrub[4];
					CPoint3D pt( CELLX*(i*2+1)/10, CELLY*(j*2+1)/4, 0 );  pt += pos3D;
					ObjectHolder *oh1 = new ObjectHolder( pt, pWhich );
						mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
				}
			}
							 }
			break;
		case MapCell::HEAVY_MOUNTAIN: {
			ObjectHolder *oh1 = new ObjectHolder( pos3D, Mountain[0] );
				mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
			/*
			for (int i=0; i<3; i++) {
				ObjectHolder *oh1 = new ObjectHolder( GetRandomPosition( pos3D, 10 ) , Mountain[2] );
					mc.terrain.Insert( oh1, ptCell.x, ptCell.y  );
			}
			for (i=0; i<2; i++) {
				ObjectHolder *oh1 = new ObjectHolder( GetRandomPosition( pos3D, 20 ) , Mountain[3] );
					mc.terrain.Insert( oh1, ptCell.x, ptCell.y  );
			}
			*/

			/*
			if ( ::rand() % 3 == 1 ) {	// 1 mountain
				ObjectHolder *oh1 = new ObjectHolder( pos3D + CPoint3D(1, 48, 0) , Mountain[0] );
					mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
			} else {
				ObjectHolder *oh1 = new ObjectHolder( pos3D + CPoint3D(1, 48, 0) , Mountain[1] );
					mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
			}
			*/
									  }
			break;
		case MapCell::ICE_MOUNTAIN: {
			ObjectHolder *oh1 = new ObjectHolder( pos3D, Mountain[1] );
				mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
									  }
			break;
		case MapCell::SAND_MOUNTAIN: {
			ObjectHolder *oh1 = new ObjectHolder( pos3D, Mountain[4] );
				mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
									  }
			break;
		case MapCell::FIRE_MOUNTAIN: {
			ObjectHolder *oh1 = new ObjectHolder( pos3D, Mountain[5] );
				mc.inherent.Insert( oh1, ptCell.x, ptCell.y  );
									  }
			break;
		case MapCell::WATER_STORM: {
			// put these on celllist instead of inherent... they must be deleted when thru
			Storm *pStorm = new Storm();
			ObjectHolder *oh1 = new ObjectHolder( pos3D, pStorm );
			//mc.inherent.Insert( oh1, ptCell.x + CELLX/2, ptCell.y+CELLY/2 );
			mc.celllist.Insert( oh1, ptCell.x + CELLX/2, ptCell.y+CELLY/2 );
			pStorm->AddToMap( pos, pos ); // second pos is ignored for storms
									  }
			break;
		case MapCell::SPACE: {
			// put these on celllist instead of inherent... they must be deleted when thru
			Star *pStar = new Star();
			CPoint3D ptFirst = GetRandomPosition( pos3D, 30);
			ObjectHolder *oh1 = new ObjectHolder( ptFirst, pStar );
				mc.inherent.Insert( oh1, ptCell.x + CELLX/2, ptCell.y+CELLY/2 );
			pStar = new Star();
			CPoint3D ptNew;
			int iDone = 0, iCnt = 0;
			while (!iDone) {
				iCnt++;
				if (iCnt == 10) iDone = -1;
				ptNew = GetRandomPosition( pos3D, 30);
				int dx = ptNew.x - ptFirst.x;
				if (dx < 0) dx = -dx;
				int dy = ptNew.y - ptFirst.y;
				if (dy < 0) dy = -dy;
				if (dx < 30 || dy < 30) continue;
				iDone = 1;
			}
			if (iDone == 1) {
				ObjectHolder *oh2 = new ObjectHolder( ptNew, pStar );
					mc.inherent.Insert( oh2, ptCell.x + CELLX/2, ptCell.y+CELLY/2 );
			} else {
				delete pStar;
			}
									  }
			break;
	}

	srand( save_rand ); 

	POSITION POS = mc.inherent.GetHeadPosition();
	while (POS != NULL) {
		ObjectHolder *pOH = mc.inherent.GetNext( POS );
		mc.celllist.Insert( pOH, ptCell.x, ptCell.y );
	}
	return 1;
}

int wide = 2;  // number of discrete images wide
int high = 15;  // number of discrete images high

void MapCellTerrain::SetName(const CString &n) {
	name = n;
}