// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "Homeland.h"
#include "FileErrors.h"

#include "MainFrm.h"
#include "afxwin.h"

#include "object.h"
#include "map.h"
#include "land.h"
#include "Player.h"
#include "walls.h"
#include "Globals.h"

#include "AddWorld.h"
#include "GameEvent.h"
#include "XferWnd.h"
#include "MainFrmDialog.h"
#include "Spells.h"
#include "Line.h"
#include "Group.h"
#include "magic.h"
#include "Objects.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

void CMainFrame::Load() {
	m_bLoadOverride = TRUE;

	m_pLastLand = NULL; // reset music
    Player* pPlayerTemp = m_pPlayer;
	m_pPlayer = NULL; // otherwise Inventory will get triggered, possibly before player is loaded

	map_master->cell = map_master->SetCell( m_ptMap );
	// reset player array (they'll be loaded in by region
	int i, iSize = PlayerArray.GetSize();
	for (i=0; i<iSize; i++) {
		if (PlayerArray[i] != NULL) {
			Player *pPlayer = (Player *) PlayerArray[i];
			//pPlayer->UnsetAsTarget(); // need to break these links before loading
			pPlayer->m_pTargetHolder = NULL; // many OHs are invalid, so UnsetAsTarget will crash
			if (pPlayer->m_pHolder != NULL) { // clear out m_ThoseActivating
				CObList &List = pPlayer->m_pHolder->m_ThoseActivating;
				while (!List.IsEmpty()) List.RemoveHead();
			}
			pPlayer->defender = NULL; // many OHs are invalid, so UnsetAsTarget will crash
		}
		PlayerArray[i] = NULL;
	}

	map_master->Load(map_master->cell.x, map_master->cell.y );

	if (m_bMajorLoad || m_bMajorSave && (m_iVersion>6 || m_bLoadOverride)) {
		// this is in order to be compatible with older versions
		// delete already loaded group
		if (GroupArray.GetSize() > 1) {
			Group *pGroup = (Group *) GroupArray[ 1 ];
			if (pGroup != NULL) {
				PullFromMap( pGroup );
				// remaster: the party is read anew just below, with the same player numbers, so the
				// spells cast by and on it stay (~Player ended them: loading a game lost the spells
				// it had saved)
				extern bool g_bPartyReloading;
				g_bPartyReloading = !m_bNoLoadPlayers;
				delete pGroup;
				g_bPartyReloading = false;
			}
		}

		if (!m_bNoLoadPlayers) {
			Group *pMainGroup;
			// read in player's group
			CString filename = CString("players");

			try {
				CFile desc_file( filename, CFile::modeRead );
				CArchive ar( &desc_file, CArchive::load );
				ar >> pMainGroup;
				ar.Close();
				desc_file.Close();
			}
			catch( CFileException *e )
			{
				FileError( e );
			}

			// go thru and put the members back in the map
			int iNum = 0;
			int iOKMapPosition = PutInMap( pMainGroup, iNum );
			while ( GroupArray.GetSize() - 1 <  pMainGroup->m_iGroupNum ) GroupArray.Add( NULL );
			GroupArray.SetAtGrow( pMainGroup->m_iGroupNum, pMainGroup );
			if (!iOKMapPosition) {
				m_ptMap = traveller->pos;
				Load();  // reload
			} 

            //figure out which player was selected last 
            POSITION POS = pMainGroup->member.GetHeadPosition();
            m_iWhichPlayer = 0;
            while (POS!=NULL) { 
              Player * temp = (Player *) pMainGroup->member.GetNext( POS );
              if (temp->m_bSelected) {
                pPlayerTemp = temp;
                  break;
                }
                if (POS == NULL) { //got to the end and didn't find one
  					//select a player so bad stuff doesn't happen
                    m_pPlayer = traveller;
					m_pPlayer->m_bSelected = true;  //set the new
                }
              m_iWhichPlayer++;  //is this actually needed? worry later
            }

			if (m_bNewGame) {
				m_bNewGame = FALSE;
				traveller->m_iStrength = traveller->m_iStrengthTemp = m_iStr;
				traveller->m_iDexterity = traveller->m_iDexterityTemp = m_iDex;
				traveller->m_iIntelligence = traveller->m_iIntelligenceTemp = m_iInt;
				traveller->special_name = m_szName;
				if (traveller->magic != NULL) {
					traveller->DeleteMagic();
				}

				// get dog
				POS = pMainGroup->member.GetHeadPosition();
				while (POS!=NULL) {
					Player *pPlayer = (Player *) pMainGroup->member.GetNext( POS );
					if (pPlayer != traveller) { // dog
						pPlayer->special_name = m_szDogName;
						pPlayer->MessageNodeName = CString("DOGHELLO");
					}
				}
			}

		}
		if (m_szName == CString("")) {
			// try to figure out name
			Player *pPlayer = FindPlayer( 234 );
			if (pPlayer != NULL) m_szName = pPlayer->GetSpecialName();
		}
		if (m_szDogName == CString("")) {
			// try to figure out dog's name
			Player *pPlayer = FindPlayer( 235 );
			if (pPlayer != NULL) m_szDogName = pPlayer->GetSpecialName();
		}
	}

	if (m_bLoadGame) {
		// for historical reasons... see if player is dead and remove spells cast on and by him
		POSITION POS = m_SpellsInUse.GetHeadPosition(), POS2;
		while ( (POS2=POS) != NULL ) {
			Spell *pSpell = (Spell *) m_SpellsInUse.GetNext( POS );
			int iBroke = 0;

			// first for caster
			Player *pPlayer = FindPlayer( pSpell->m_iCaster );
			if (pPlayer != NULL) {
				if (pPlayer->living < 1) {
					pPlayer->KillSpellCastBy( Spell::ALL );
					iBroke = 1;
				}
			}
			
			if (iBroke) {
				POS = m_SpellsInUse.GetHeadPosition();
				continue;
			}

			// now for recipients
			int iSize = pSpell->m_RecipientNums.GetSize();
			for (int i=0; i<iSize; i++) {
				DWORD iPlayerNum = pSpell->m_RecipientNums[i];
				Player *pPlayerFound = FindPlayer( iPlayerNum );
				if (pPlayerFound != NULL && pPlayerFound->living < 1) {
					pPlayerFound->KillSpellCastOn( Spell::ALL );
					iBroke = 1;
				}
			}
			if (iBroke) POS = m_SpellsInUse.GetHeadPosition();
		}
	}

	m_bLoadOverride = FALSE;
	m_bLoadGame = FALSE;

	// go thru players and make sure they're all linked up properly
	for (i=1; i<GroupArray.GetSize(); i++) {
		Group *pGroup = (Group *) GroupArray[i];
		if (pGroup != NULL) {
			if (pGroup->m_iLeader >= 0 && PlayerArray.GetSize() > pGroup->m_iLeader) 
				pGroup->m_pLeader = (Player *) PlayerArray[ pGroup->m_iLeader ];
			else pGroup->m_pLeader = NULL;

			// restart any ongoing attacks
			if (pGroup->hostile && traveller != NULL) {
				Group *pGrp1 = pGroup, *pGrp2 = traveller->Parent;
				if (pGrp1 != NULL && pGrp2 != NULL && pGrp1 != pGrp2 ) {
					pGrp1->SetHostile( 1, pGrp2 );
					pGrp2->SetHostile( 1, pGrp1 );
					pGrp1->Attack( pGrp2 );
				}
			}
		}
	}

	// check if any local events have been triggered
	POSITION POS = m_EventList.GetHeadPosition(), POS2;
	while ((POS2=POS) != NULL) {
		CGameEvent *pEvent = (CGameEvent *) m_EventList.GetNext( POS );
		if (pEvent->m_iOn > 0) {
			int iRet = pEvent->Do();
			if (iRet == -1) {
				m_EventList.RemoveAt( POS2 );
				delete pEvent; 
			}
			if (iRet != 0) {
				POS = m_EventList.GetHeadPosition();
			}
		}
	}

	// link player controls
    if (pPlayerTemp == NULL) {
      m_pPlayer = traveller;
    }
    else {
      m_pPlayer = pPlayerTemp;
    }

	if (!m_bErase && !m_bMajorLoad) {
		if (traveller != NULL) {
			Group *pGroup = traveller->Parent;
			// remove them from the list
			for (int i=0; i<6; i++) 
				if (m_pWhichPlayer[i] != NULL) 
					pGroup->RemoveMember( m_pWhichPlayer[i] );

			// put 'em back in in reverse order
			for (i=5; i>=0; i--) 
				if (m_pWhichPlayer[i] != NULL) 
					pGroup->AddMember( m_pWhichPlayer[i] );
		}
	} 

	int iPlayerNum = (m_pPlayer != NULL) ? m_pPlayer->m_iPlayerNum : -1;
	if (!m_bLoadGame && iPlayerNum >= 0) {
		for (int i=0; i<6; i++) 
			if (m_pWhichPlayer[i] != NULL)
				if (m_pWhichPlayer[i]->m_iPlayerNum == iPlayerNum) 
					m_pPlayer = m_pWhichPlayer[i];
	}

	if (traveller != NULL && !m_bErase) {
		SetOffsetVectors();
		LinkPlayerControls();
		ShowPlayerControls();
	}

	if (build_mode && !m_bErase) {
		HidePlayerControls();
		if (m_pDialog == NULL) {
			build_mode = 0;  // this gets reset in OnBuild();
			OnBuild();
		}
		else m_pDialog->RedrawWindow( );
	}
}

void CMainFrame::AddLand(Land *land, CString &filename) 
{
	LandInfo *li = new LandInfo( filename, land );
	delete land;
	li->land = NULL;
		
	// land gets recreated in Load()
	if (map_master->land_graph == NULL) map_master->land_graph = new LandGraph();
	map_master->land_graph->Add( li, map_master );
	Load();
}

BOOL CMainFrame::SaveLand( CString &filename ) {
	CString ext = _T("lnd");
	CString szFilter = CString("Land Files (*.lnd) | *.lnd;*.lnd ||");

	CFileDialog save_dlg(FALSE, ext, filename, 
		OFN_HIDEREADONLY | OFN_LONGNAMES | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST, 
		szFilter, NULL );
	if (save_dlg.DoModal() == IDOK) {
		//filename = save_dlg.GetPathName();
		filename = save_dlg.GetFileName();
		return 1;
	}
	else return 0;
}

Land *CMainFrame::GetLand( LandInfo *li ) {
	int land_loaded = (li->land!=NULL);
	if (!land_loaded) { // load it
		CString LandFilename = li->filename;
		CFile f;
		if (!f.Open( LandFilename, CFile::modeRead ) ) {
			#ifdef _DEBUG
				afxDump << "Unable to open file " << LandFilename << "\n";
				exit( 1);
			#endif
		}

		CArchive ar( &f, CArchive::load );

		#define new DEBUG_NEW
		Land *land;
		ar >> land;
		ar.Close();
		f.Close();

		li->land = land;
	}

	Land *land = (Land *) li->land;

	return land;
}


void CMainFrame::OnLandLabelCells1() 
{
	int &label = map_master->label_cells;
	if (label==1) label=0;
	else if (label==0 || label==2) label=1;
	Load();
}

void CMainFrame::OnUpdateLandLabelCells1(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck( (map_master->label_cells==1) );
}

void CMainFrame::OnLandLabelCells2() 
{
	int &label = map_master->label_cells;
	if (label==2) label=0;
	else if (label==0 || label==1) label=2;
	Load();
}

void CMainFrame::OnUpdateLandLabelCells2(CCmdUI* pCmdUI) 
{
	pCmdUI->SetCheck( (map_master->label_cells==2) );
}


ObjectHolder *CMainFrame::Add( Object *pObj, const CPoint &mouse ) {

	// get correct coordinates
	int dy = mouse.y - sh2 ; //+ obj->image->hoty;
	int dx = mouse.x - sw2 + dy; // + obj->image->hotx;
	CPoint3D ptPos( dx + m_ptMap.x, dy + m_ptMap.y, 0 );

	ObjectType ot = pObj->Type();

	int iMoveAmount = 1;
	if (pObj->m_bBulkable) {
		if (pObj->m_iBulkNum > 1) {
			CXferWnd dlg( pObj->m_iBulkNum, 0, pObj );

			if (dlg.DoModal() == IDOK) {
				iMoveAmount = dlg.m_iNum;
			} else {
				iMoveAmount = 0;
			}
			m_iBackgroundRedrawn = 1;
		}

		if (iMoveAmount == 0) return NULL;
		Object *pNewObj = pObj->Duplicate();
		pNewObj->m_iBulkNum = iMoveAmount;
		//pObj->m_iBulkNum -= iMoveAmount;
		pObj = pNewObj;
	}
	
	else if (ot == SCENERY) {
		if ( ((Scenery *) pObj)->SType() == IDB_MOUNTAIN_ICE_CAVE2) {
			CPoint ptCell = map_master->SetCell( ptPos );
			CPoint3D pos3D( ptCell.x*CELLX, ptCell.y*CELLY, 0 );
			ptPos = pos3D;
		}
	} else if (ot == WALL) {
		ObjectHolder *pOH = AddBuildingPiece( pObj, ptPos );
		return pOH;
	}

	ObjectHolder *pOH = new ObjectHolder( ptPos, pObj ) ;

	CPoint ptEnd(ptPos);
	ObjectHolder *pCollisionOH = NULL;
	// try adding the object to the map_master
	CObList Ignore;  Ignore.AddHead( pObj );
	int iTryPoint = 0;
	if ((pCollisionOH = map_master->GetCollisionPartner( pObj, ptPos, Ignore)) == NULL) {
		iTryPoint = map_master->Insert( ptPos, pOH, Ignore );
	} 
	if (!iTryPoint) {
		// unsuccessfully added...
		// try moving it away from a wall
		int iSuccess = 0;
		CPoint3D ptAddPos(ptPos);
		if (pCollisionOH != NULL && pCollisionOH->Type() == WALL) {
			Wall *pWall= (Wall *) (*pCollisionOH)();
			WallType wt = pWall->GetWallType();
			// add 1 to whichever is not being checked for sake of loops
			if ( wt == FRONT) {
				ptEnd = CPoint( ptPos.x + 1, ptPos.y + 30 );
			} else if (wt == SIDE) {
				ptEnd = CPoint( ptPos.x + 30, ptPos.y + 1 );
			}
		} else { // move object toward center of cell
			CPoint ptCellPos = map_master->SetCell( ptPos );
			ptEnd = ptCellPos;
			ptEnd.x = ptEnd.x * CELLX + CELLXHALF;
			ptEnd.y = ptEnd.y * CELLY + CELLYHALF;
			CPoint ptDiff( ptEnd - ptPos );
			if (ptDiff.x >=0 && ptDiff.x < 4) ptEnd.x += 10;
			if (ptDiff.x <=0 && ptDiff.x > -4) ptEnd.x -= 10;
			if (ptDiff.y >=0 && ptDiff.y < 4) ptEnd.y += 10;
			if (ptDiff.y <=0 && ptDiff.y > -4) ptEnd.y -= 10;
		}
		// loop thru possible positions
		Line1 line( ptPos, ptEnd );
		int iPathClear = 1;
		CObList Ignore;  Ignore.AddHead( pObj );
		while (!line.Done() && !iSuccess) {
			ptAddPos = line.Iterate();
			pOH->pos = ptAddPos;
			iSuccess = map_master->Insert( ptAddPos, pOH, Ignore );
			//if (map_master->GetCollisionPartner( pObj, ptAddPos, Ignore) == NULL) 
			//	iSuccess = 1;
		}

		if (iSuccess) {
			//pOH->pos = ptAddPos;
			//map_master->Insert( ptAddPos, pOH, Ignore );
		} else {
			MessageBeep( MB_ICONEXCLAMATION );
			delete pOH;
			return NULL;
		}
	}

	pObj->m_pHolder = pOH; // reconnect
 
	return pOH;
}

ObjectHolder *CMainFrame::AddBuildingPiece( Object *pObj, const CPoint &ptPos ) {

	// get corner of cell
	CPoint3D cellpos(ptPos.x, ptPos.y, 0);
	map_master->UpdatePos( cellpos );
	cellpos = map_master->SetCell( CPoint(cellpos.x, cellpos.y) );
	cellpos.x *= CELLX;
	cellpos.y *= CELLY;

	CPoint3D newpos(0,0,0);
	if (pObj->Type() == WALL) {
		Wall *pWall = (Wall *) pObj;
		WallType wt = pWall->GetWallType();
		if ( wt == FRONT) {
			newpos.x = cellpos.x + CELLXHALF;
			newpos.y = cellpos.y;
		} else if (wt == SIDE) {
			newpos.x = cellpos.x;
			newpos.y = cellpos.y + CELLYHALF;
		} else if (wt == PEG) {
			newpos.x = cellpos.x ;
			newpos.y = cellpos.y ;
		} else if (wt == TILE) {
			newpos.x = cellpos.x;
			newpos.y = cellpos.y;
			newpos.z = 45;
		}
	}

	// make objectholder and set image
	ObjectHolder *pOH = new ObjectHolder( newpos, pObj ) ;
	if (pObj->Type() == WALL) {
		Wall *pWall = (Wall *) pObj;
		pWall->SetImage( newpos.x, newpos.y );
		/*
		if (map_master->IsWallType( newpos, pWall->GetWallType() )) {
			SetCursor( LoadCursor( NULL, IDC_NO ) );
			MessageBeep( 0xFFFFFFFF );
			delete pOH;
			SetCursor( LoadCursor( NULL, IDC_ARROW ) );
			return NULL;
		}
		*/
	}

	CObList Ignore;
	if (!map_master->Insert( newpos, pOH, Ignore )) {
		// unsuccessfully added
		//MessageBeep( MB_ICONEXCLAMATION );
		//MessageBeep( 0xFFFFFFFF );
		delete pOH;
		return NULL;
	}

	//m_pSelectedBldg->AddCell( newpos, map_master, m_pSelectedBldg->current_supercell );

	// ReLoad map_master so that floor is drawn correctly
	//Load();

	return pOH;
}

int	CMainFrame::RemoveFromMap( ObjectHolder *pOH ) {
	int iRemove = map_master->Remove( pOH->pos, pOH );
	//if (iRemove && pOH->ob != NULL) pOH->ob->m_pHolder = NULL;
	return iRemove;
}


