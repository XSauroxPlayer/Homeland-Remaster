// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include <math.h>
#include <direct.h>
#include "Homeland.h"
#include "FileErrors.h"
#include "Settings.h"

#include "MainFrm.h"
#include "afxwin.h"
#include "AddWorld.h"
#include "land.h"

#include "object.h"
#include "map.h"
#include "mapcell.h"
#include "member.h"
#include "Player.h"
#include "Group.h"
#include "Keys.h"
#include "UnusedNumber.h"
#include "Traps.h"
#include "TradeWnd.h"
#include "TalkWnd.h"
#include "TimeOfDay.h"
#include "StatusWnd.h"
#include "GameEvent.h"
#include "EquipWnd.h"
#include "GroupControls.h"
#include "Spells.h"
#include "Missile.h"
#include "Globals.h"

#include "MonsterGenerator.h"
#include "Inventory.h"
#include "CombatButtons.h"
#include "HotKey.h"
#include "AddKey.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainFrame


#define NVERSION 23

void CMainFrame::Serialize(CArchive& ar) 
{
	m_nCursor = IDC_WAIT_CURSOR;
	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );
	Group *pMainGroup = NULL;

	for (int i=0; i<6; i++) {
		if (m_pWhichPlayer[i]!=NULL) m_pWhichPlayer[i]->UnsetAsTarget();
		if (m_pWhichPlayer[i]!=NULL) m_pWhichPlayer[i]->ClearPath();
	}

	for (int k=0; k<4; k++) 
		if (m_CombatButtons[k] != NULL) m_CombatButtons[k]->m_pPlayer = NULL;

	if (ar.IsStoring()) {
		m_bMajorSave = TRUE; // setting this to call OnPlayerShowstats() after everything is loaded
	} else {
		m_bMajorLoad = TRUE;
	}
	if (m_pInventory != NULL) m_pInventory->ClearItems();

	if (m_pMonGen) delete m_pMonGen, m_pMonGen = NULL;

	// first set version
	if (ar.IsStoring()) {
		m_iVersion = NVERSION;

		// get rid of these entries
		while (!DoObjects.IsEmpty()) {
			DoObjects.RemoveHead(); // don't delete 'em
		}

		ar << m_iVersion;

		// version 7
		int iTraveller = (traveller == NULL) ? 0 : 1;
		if (iTraveller) {
			if (traveller->m_pDriving != NULL) {
				traveller->m_pDriving->ReceiveSignal( 2, NULL );
			}
			Group *pGroup = traveller->Parent;
			PullFromMap( pGroup );
			// write out player's group
			{
				CString filename = CString("players");

				try {
					CFile desc_file( filename, CFile::modeCreate | CFile::modeWrite );
					CArchive ar( &desc_file, CArchive::store );
					ar << pGroup;
					ar.Close();
					desc_file.Close();
				}
				catch( CFileException *e ) {
					FileError( e );
				}
			}
			GroupArray.SetAt( 1, NULL );
			delete pGroup;
		}
	} else {
		ar >> m_iVersion;

		// get rid of these entries
		while (!DoObjects.IsEmpty()) {
			Object *pObject = (Object *) DoObjects.RemoveHead();
			if (pObject->m_pHolder == NULL && pObject->Type() == FIRED_MISSILE)
				delete pObject;
		}
		while (!m_StoreList.IsEmpty()) {
			delete m_StoreList.RemoveHead();
		}

		// silence
		FiredMissile::StopPlayingAll();

		// clear out some pointers
		m_pPlayer = NULL;
		for (int i=0; i<6; i++) m_pWhichPlayer[i] = NULL;

		// initialize face entries to darkness
		for (i=0; i<6; i++) {
			m_iFace[i][0] = IDB_FACE2;
			m_iFace[i][1] = IDB_FACE2;
			m_iFace[i][2] = IDB_FACE2;
		}

	}

	if (m_iVersion > 8) // dunno if this'll work
		ar.SerializeClass(RUNTIME_CLASS(MapMaster));
	map_master->Serialize( ar );

	// save and load stores 
	m_StoreList.Serialize( ar );

	if (ar.IsStoring()) {
		m_EventList.Serialize( ar );
	} else {
		if (m_bLoadGame) {  // read in new set
			while (!m_EventList.IsEmpty()) {
				delete m_EventList.RemoveHead();
			}
			m_EventList.Serialize( ar ); 
		} else {
			// read list of temp events
			CObList TempEvents;
			TempEvents.Serialize( ar );
			// go thru events and see if they're already loaded
			POSITION POS = TempEvents.GetHeadPosition();
			while (POS != NULL) {
				CGameEvent *pEvent = (CGameEvent *) TempEvents.GetNext( POS );
				POSITION POS2 = m_EventList.GetHeadPosition(), POS3;
				int iFound = 0;
				while ((POS3=POS2) != NULL) {
					CGameEvent *pEvent2 = (CGameEvent *) m_EventList.GetNext( POS2 );
					if (pEvent->m_iEventNum == pEvent2->m_iEventNum) {
						//m_EventList.RemoveAt( POS3 );
						iFound = 1;
						POS2 = NULL;
					}
				}
				if (!iFound) {
					m_EventList.AddHead( pEvent );
				} else {
					delete pEvent; // it'll get removed from TempEvents automatically
				}
			}
		}
	}

	if (ar.IsStoring())
	{	// storing code

		ar << m_iMaxPlayerNum;
		/*
		// write out keys
		ar << KeyArray.GetSize();
		for (int i=0; i<KeyArray.GetSize(); i++) {
			KeyStorage *pKeyStorage = (KeyStorage *) KeyArray[i];
			ar << pKeyStorage->m_szDesc;
		}
		*/
		m_KeyList.Serialize( ar );

		// write out groups
		ar << (int)GroupArray.GetSize();	// 32-bit on every platform (save format)
		for (int i=1; i<GroupArray.GetSize(); i++) {
			Group *pGroup = (Group *) GroupArray[i];
			int ok = !(pGroup == NULL);
			ar << ok;
			if (ok) ar << pGroup;
		}

		// save sound controls
		//ar << midi_on;
		//ar << sound_on;
		ar << m_pRandomPlayerNums;
		ar << m_ptMap;
		ar << m_pTimeOfDay->m_iHour << m_pTimeOfDay->m_iMinute;
		m_pTimeOfDay->MakeString();

		// save message file variables
		m_MessageVars.Serialize( ar );

		// save base vectors... the player offsets
		for (i=0; i<6; i++) ar << m_BaseVectors[i];

		// save player and dog names
		ar << m_szName << m_szDogName;

		// save formation info... 
		ar << m_iHoldFormation;

		{
			// load players back into map

			// this is in order to be compatible with older versions
			// delete already loaded group
			if (GroupArray.GetSize() > 1) {
				Group *pGroup = (Group *) GroupArray[ 1 ];
				if (pGroup != NULL) {
					PullFromMap( pGroup );
					delete pGroup;
				}
			}

			if (!m_bNoLoadPlayers) {
				/*
				Group *pMainGroup;
				// read in player's group
				{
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
				}
				// go thru and put the members back in the map
				int iNum = 0;
				PutInMap( pMainGroup, iNum );
				GroupArray.SetAtGrow( pMainGroup->m_iGroupNum, pMainGroup );
				if (m_bNewGame) {
					m_bNewGame = FALSE;
					traveller->m_iStrength = m_iStr;
					traveller->m_iDexterity = m_iDex;
					traveller->m_iIntelligence = m_iInt;
					traveller->special_name = m_szName;

					// get dog
					POSITION POS = pMainGroup->member.GetHeadPosition();
					while (POS!=NULL) {
						Player *pPlayer = (Player *) pMainGroup->member.GetNext( POS );
						if (pPlayer != traveller) { // dog
							pPlayer->special_name = m_szDogName;
						}
					}
				}
				*/

			}
		}

		// store temp group
		if (m_pGroupTempStorage != NULL && m_bSaveGame) {
			ar << 1;
			ar << m_pGroupTempStorage;
		} else ar << 0;

		if (m_bSaveGame) {
			m_SpellsInUse.Serialize( ar );
		} else {
			CObList empty;
			empty.Serialize( ar );
		}
		ar << Spell::s_iSpellNum;
		ar << m_iStruckByLightning;

		for (i=0; i<6; i++) {
			ar.SerializeClass(RUNTIME_CLASS(HotKey));
			m_pHotKeys[ i ].Serialize( ar );
		}
		// reset map - objects were moved back to buildings to save
		//Load();
	}
	else
	{	// loading code

		if (m_iVersion > 20)
			ar >> m_iMaxPlayerNum;
		else m_iMaxPlayerNum = 0;

		// get rid of groups & players
		AllGroups->Delete_Entries();
		if (m_bLoadGame && m_pGroupTempStorage != NULL) delete m_pGroupTempStorage, m_pGroupTempStorage = NULL;

		// We just Delete_Entried RandomEncounters, so lets make new one
		RandomEncounters = new Group();
		RandomEncounters->SetName( CString("Random Encounters") );
		AllGroups->AddMember( RandomEncounters );

		// delete some old pointers
		if (m_pRandomPlayerNums != NULL) delete m_pRandomPlayerNums;

		// need to clear out group & player arrays too
		int iGroupSize = GroupArray.GetSize();
		if (iGroupSize > 1) GroupArray.RemoveAt( 1, iGroupSize - 1);
		PlayerArray.RemoveAll( );

		// delete present keys
		while (!m_KeyList.IsEmpty()) delete m_KeyList.RemoveHead();

		if (m_iVersion < 6) {
			// load keys
			int iSize;
			ar >> iSize;
			for (int i=0; i<iSize; i++) {
				KeyStorage *pKeyStorage = new KeyStorage();
				CString szDesc;
				ar >> szDesc;
				pKeyStorage->m_szDesc = szDesc;
				//int iWhich = KeyArray.Add( pKeyStorage );

				// translate into new keys
				pKeyStorage->m_iKeyNum = i;
				m_KeyList.AddHead( pKeyStorage );
			}

		} else m_KeyList.Serialize( ar );

		// load groups
		int iSize;
		ar >> iSize;
		for (int i=1; i<iSize; i++) {
			Group *pGroup;
			int ok;
			ar >> ok;
			if (ok)	{
				ar >> pGroup;
				while ( GroupArray.GetSize() - 1 < pGroup->m_iGroupNum ) GroupArray.Add( NULL );
				GroupArray.SetAtGrow( pGroup->m_iGroupNum, pGroup );
			}
		}

		// load sound controls
		if (m_iVersion < 2) {
			UINT d1, d2;
			ar >> d1;
			ar >> d2;
		}

		if (m_iVersion < 3) {
			m_pRandomPlayerNums = new UnusedNumbers( 1000, -1, FALSE ); // generate random encounter numbers
			// starting at -1 and iterating down
		} else {
			ar >> m_pRandomPlayerNums;
			if (m_pRandomPlayerNums == NULL) 
				m_pRandomPlayerNums = new UnusedNumbers( 1000, -1, FALSE ); // generate random encounter numbers
		}

		ar >> m_ptMap;
		if (m_iVersion < 4) {
			m_ptMap.x *= 140; m_ptMap.x /= 67;
			m_ptMap.y *= 100; m_ptMap.y /= 47;
		}
		if (m_iVersion < 8) {
			m_ptMap.x *= 165; m_ptMap.x /= 140;
			m_ptMap.y *= 104; m_ptMap.y /= 100;
		}
		if (m_iVersion < 10) {
			m_ptMap.x *= 160; m_ptMap.x /= 165;
			m_ptMap.y *= 96; m_ptMap.y /= 104;
		}
		if (m_iVersion < 13) {
			m_ptMap.x *= 165; m_ptMap.x /= 160;
			m_ptMap.y *= 104; m_ptMap.y /= 96;
		}

		if (m_iVersion > 10) {
			short iHour, iMinute;
			ar >> iHour >> iMinute;
			if (m_bLoadGame) {
				m_pTimeOfDay->m_iHour = iHour;
				m_pTimeOfDay->m_iMinute = iMinute;
				m_pTimeOfDay->m_iLastTime = m_time = 0;
			} // else just continue on
			m_pTimeOfDay->MakeString();
		}

		if (m_iVersion > 4) {
			// load message file variables
			if (m_bLoadGame) {
				while (!m_MessageVars.IsEmpty()) {
					delete m_MessageVars.RemoveHead();
				}
				m_MessageVars.Serialize( ar );
			} else {
				CObList TempMessages;
				TempMessages.Serialize( ar );
				// go thru messages and see if they're already loaded
				POSITION POS = TempMessages.GetHeadPosition();
				while (POS != NULL) {
					Object *pVar = (Object *) TempMessages.GetNext( POS );
					POSITION POS2 = m_MessageVars.GetHeadPosition(), POS3;
					int iFound = 0;
					while ((POS3=POS2) != NULL) {
						Object *pVar2 = (Object *) m_MessageVars.GetNext( POS2 );
						if (pVar->special_name == pVar2->special_name) { // cannot do GetSpecialName() or this will fail
							//m_MessageVars.RemoveAt( POS3 );
							iFound = 1;
							POS2 = NULL;
						}
					}
					if (!iFound) {
						m_MessageVars.AddHead( pVar );
					} else {
						delete pVar; // don't have to remove it from TempMessages list
					}
				}
			}
		}

		if (m_iVersion > 11) { // load base vectors... the player offsets
			CPoint BaseVectors[6];
			for (i=0; i<6; i++) ar >> BaseVectors[i];
			if (m_bLoadGame) 
				for (i=0; i<6; i++) 
					m_BaseVectors[i] = BaseVectors[i];
			m_bBaseVectorsSet = TRUE;
		}

		if (m_iVersion > 13) {	// load player and dog names
			CString szName, szDogName;
			ar >> szName >> szDogName;
			if (!m_bNewGame) {
				if (szName != CString("")) m_szName = szName;
				else {
					// try to figure out name
					Player *pPlayer = FindPlayer( 234 );
					if (pPlayer != NULL) m_szName = pPlayer->GetSpecialName();
				}
				if (szDogName != CString("")) m_szDogName = szDogName;
				else {
					// try to figure out dog's name
					Player *pPlayer = FindPlayer( 235 );
					if (pPlayer != NULL) m_szName = pPlayer->GetSpecialName();
				}
			}
		}

		if (m_iVersion > 14) { // load formation info... 
			ar >> m_iHoldFormation;
		}

		if (m_iVersion > 15) { // load temp group
			int iTempGroup;
			ar >> iTempGroup;
			if (m_iVersion < 19 && iTempGroup) {
				Group *pTemp;
				ar >> pTemp;
			}
			if (m_iVersion > 18 && iTempGroup) {
				app_assert(m_pGroupTempStorage == NULL);
				ar >> m_pGroupTempStorage;
			}
		}

		if (m_iVersion > 16) {
			if (m_bLoadGame) {
				while (!m_SpellsInUse.IsEmpty()) { delete m_SpellsInUse.RemoveHead(); }
				m_SpellsInUse.Serialize( ar );
			} else {
				CObList empty;
				empty.Serialize( ar );
			}
		}
		if (m_iVersion > 17) {
			unsigned long int iSpellNum;
			if (m_bLoadGame) ar >> Spell::s_iSpellNum;
			else ar >> iSpellNum;

			POSITION POS = m_SpellsInUse.GetHeadPosition(), POS2;
			while ( (POS2=POS) != NULL ) {
				Spell *pSpell = (Spell *) m_SpellsInUse.GetNext( POS );
				POSITION POS3 = m_SpellsInUse.GetHeadPosition();
				int iBroke = 0;
				while (POS3 != NULL && !iBroke) {
					Spell *pSpell2 = (Spell *) m_SpellsInUse.GetNext( POS3 );
					if (pSpell->m_iSpellNum == pSpell2->m_iSpellNum && pSpell != pSpell2) {
						m_SpellsInUse.RemoveAt( POS2 );
						delete pSpell;
						iBroke = 1;
					}
				}

				if (iBroke) POS = m_SpellsInUse.GetHeadPosition();
			}
		}
		if (m_iVersion > 19) {
			ar >> m_iStruckByLightning;
		}

		if (m_iVersion > 21 && m_iVersion < 23) {
			//if (m_pHotKeys != NULL) delete [] m_pHotKeys, m_pHotKeys = NULL;
			//ar >> m_pHotKeys;
			HotKey *phk;
			ar >> phk;
			delete phk;
		} else {
		}
		if (m_iVersion > 22) {
			for (i=0; i<6; i++) {
				ar.SerializeClass(RUNTIME_CLASS(HotKey));
				m_pHotKeys[ i ].Serialize( ar );
			}
		}
		/*
		SinglePlayerAttackInfo::m_SinglePlayerAttack.Set();
		DefenseSpellInfo::m_DefenseSpell.Set();
		EvadeInfo::m_Evade.Set();
		SinglePlayerAttackInfo::m_SPASave.szFileName = CString("NNSPAS.dat");
		DefenseSpellInfo::m_DSSave.szFileName = CString("NNDSS.dat");
		EvadeInfo::m_EvadeSave.szFileName = CString("NNES.dat");
		SinglePlayerAttackInfo::m_SPASave.Set();
		DefenseSpellInfo::m_DSSave.Set();
		EvadeInfo::m_EvadeSave.Set();
		*/

	}

	m_nCursor = IDC_CURSOR;

}

// remaster: World=<folder> in Homeland.ini (a world the editor saved, e.g. worlds\\MyIsland) is
// where new games start, in place of original\\, if the folder has a world in it.
static CString StartWorldDir( const CString &base_dir ) {
	CString dir = GetSettingString( "World" );
	dir.Replace( '/', '\\' );
	dir.TrimLeft( "\\ " ); dir.TrimRight( "\\ " );
	if (dir.IsEmpty() || dir.Find( ':' ) >= 0 || dir.Find( ".." ) >= 0) return CString( "original\\" );
	dir += '\\';
	if (GetFileAttributes( base_dir + dir + "Position" ) == INVALID_FILE_ATTRIBUTES) return CString( "original\\" );
	return dir;
}

CString CMainFrame::GetDirectory( const int &which ) {
	CString dir;
	if (which == 0 || which > NUM_SLOTS) {
		dir = StartWorldDir( base_dir );
	} else if (which < 11) {
		char msg[20];
		sprintf( msg, "save%d\\", which );
		dir = CString( msg );
	} else if (which == SLOT_AUTO + 1) {
		dir = CString( "autosave\\" );
	} else { 
		dir = CString( "quicksave\\" );
	}
	return dir;
}

void CopyAFile( const CString &from, const CString &to ) {
	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );

	try {
	// read data
		CFile fromfile( from, CFile::modeRead );
		DWORD len = fromfile.GetLength();
		char *pbuf = new char [ len+1 ];
		fromfile.Read( pbuf, len );
		fromfile.Close();

		// write data
		CFile tofile( to, CFile::modeCreate | CFile::modeWrite );
		tofile.Write( pbuf, len );
		tofile.Close();
		delete[] pbuf;
	}
	catch( CFileException *e )
	{
		FileError( e );
	}

}

int CMainFrame::CopyFiles( const CString &from, const CString &to ) {

	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );
	// first make sure target directory exists
	if (chdir( to ) == -1) {
		//make the directory
		if( _mkdir( to ) == -1 ) {
			CString msg;
			msg.Format("Could not create directory %s", to );
			AfxMessageBox( msg );
			PostQuitMessage( 0 );
		}
	}
	// change to correct directory
	chdir( from );

	CFileFind dir_list;
	dir_list.FindFile( "*.*" );
	int done = 0;
	while ( !done ) {
		if ( !dir_list.FindNextFile() ) done = 1; 
		if ( dir_list.IsDots() ) continue;
		CString filename = dir_list.GetFileName(); 
		CString fromfilename = from + filename;
		CString tofilename = to + filename;
	
		CopyAFile( fromfilename, tofilename );
	}

	return 1;
}

int CMainFrame::ReadPositionFile() {

	// read in save file descriptions
	{
		CString filename = base_dir + load_dir + CString("Position");

		try {
			CFile desc_file( filename, CFile::modeRead );
			CArchive ar( &desc_file, CArchive::load );
			ar >> open_file;
			ar.Close();
			desc_file.Close();
		}
		catch( CFileException *e )
		{
			FileError( e );
		}
	}
	return 1;
}

static CObList PlayerList;
void SaveDuplicatePlayers() {
	// because there are sometimes players of the same type created and destroyed here, 
	// lets make a list containing duplicates of each type of player.  This way, their
	// images don't get deleted.  

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bMajorLoad = TRUE; // set this to TRUE so that duplicated players don't mess with inventory on screen
	int i, iSize = pMainFrame->PlayerArray.GetSize();
	for (i=0; i<iSize; i++) {
		if (pMainFrame->PlayerArray[i] != NULL) {
			Player *pPlayer1 = (Player *) pMainFrame->PlayerArray[i];
			if (pPlayer1->PType() == DOG || pPlayer1->PType() == HUMAN) continue;

			// go thru PlayerList and see if there is a matching type
			POSITION POS = PlayerList.GetHeadPosition();
			int iFound = 0;
			while (POS != NULL) {
				Player *pPlayer2 = (Player *) PlayerList.GetNext( POS );
				if (pPlayer2->PType() == pPlayer1->PType() && pPlayer2->m_iGender == pPlayer1->m_iGender) iFound = 1;
			}
			if (!iFound) {
				Player *pDupPlayer = (Player *) pPlayer1->Duplicate();
				PlayerList.AddHead( pDupPlayer );
			}
		}
	}

	CObList Randoms;
	pMainFrame->RandomEncounters->GetPlayers( Randoms );
	POSITION POS = Randoms.GetHeadPosition();
	while (POS != NULL) {
		Player *pPlayer1 = (Player *) Randoms.GetNext( POS );
		if (pPlayer1->PType() == DOG || pPlayer1->PType() == HUMAN) continue;

		// go thru PlayerList and see if there is a matching type
		POSITION POS = PlayerList.GetHeadPosition();
		int iFound = 0;
		while (POS != NULL) {
			Player *pPlayer2 = (Player *) PlayerList.GetNext( POS );
			if (pPlayer2->PType() == pPlayer1->PType() && pPlayer2->m_iGender == pPlayer1->m_iGender) iFound = 1;
		}
		if (!iFound) {
			Player *pDupPlayer = (Player *) pPlayer1->Duplicate();
			PlayerList.AddHead( pDupPlayer );
		}
	}

}

void RemoveDuplicatePlayers() {
	while (!PlayerList.IsEmpty()) delete PlayerList.RemoveHead();
}

void CMainFrame::LoadAll( const int &which) {
	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );
	load_dir = GetDirectory( which );
	CopyFiles( base_dir + load_dir, base_dir + temp_dir );
	chdir( base_dir + temp_dir );

	if (!ReadPositionFile()) AfxMessageBox("Error reading Position file... crashing.");

	// have to create a dumplicate to make OnOpenDoc happy
	open_file.LockBuffer();
	CString dummy = open_file;
	open_file.UnlockBuffer();
	SaveDuplicatePlayers();
	OnOpenDocument( dummy );

	// reset to temp directory
	chdir( base_dir + temp_dir );
	// with m_ptMap point loaded or saved, reload map info
	if (!m_bErase) { // only do this in not starting at the beginning
		Load(); 
		m_pPlayer = traveller;
	}
	RemoveDuplicatePlayers();
}

void CMainFrame::OnFileLoadGame(const int &iWhich) 
{
	which_saved = iWhich;
	m_bLoadGame = 1;
	LoadAll( which_saved + 1 );
	m_bLoadGame = 0;
	map_master->UpdateOHList( m_ptMap );

	//reset all inaction-type flags
	if (m_bTalking) delete m_pTalkWnd;
	if (m_bStatusing) delete m_pStatusWnd;
	if (m_bEquiping) delete m_pEquipWnd;
	if (m_bTrading) delete m_pTradeWnd;
	if (m_bSkillsing) delete m_pSkillsWnd;
	//if (m_bFighting) delete m_pCombatOptions;

}

void CMainFrame::SaveAll( const int &which ) {
	SaveAllTo( GetDirectory( which ), TRUE );
}

// Saves the game in save_dir (under base_dir): a save slot, with the slots' descriptions, or a
// world the editor saves (remaster: SaveAll did both, and the editor wrote over original\\).
void CMainFrame::SaveAllTo( const CString &save_dir, BOOL bSlot ) {
	// update saves for currently running file
	if ( open_file == CString("")) { // nothing selected yet
		AfxMessageBox( "Need to Save World First" );
		return;
	}
	open_file.LockBuffer();
	CString dummy = open_file;
	open_file.UnlockBuffer();
	OnSaveDocument( dummy );

	CopyFiles( base_dir + temp_dir, base_dir + save_dir );
	chdir( base_dir + save_dir );

	// write out save file descriptions
	if (bSlot) {
		CString filename = base_dir + CString("saved");

		try {
			CFile desc_file( filename, CFile::modeCreate | CFile::modeWrite );
			CArchive ar( &desc_file, CArchive::store );
			for (int i=0; i<NUM_SLOTS; i++) {
				ar << saved_games[ i ].description;
				ar << saved_games[ i ].saved;
			}
			ar.Close();
			desc_file.Close();
		}
		catch( CFileException *e )
		{
			FileError( e );
		}
	}

	// write out file name
	{
		CString filename = base_dir + save_dir + CString("Position");

		try {
			CFile desc_file( filename, CFile::modeCreate | CFile::modeWrite );
			CArchive ar( &desc_file, CArchive::store );
			ar << open_file;
			ar.Close();
			desc_file.Close();
		}
		catch( CFileException *e )
		{
			FileError( e );
		}
	}
	chdir( base_dir + temp_dir );
}	

void CMainFrame::OnFileSaveGame( const int &iWhich ) 
{
    // need to break some links
	int i, iSize = PlayerArray.GetSize();
	for (i=0; i<iSize; i++) {
		if (PlayerArray[i] != NULL) {
			Player *pPlayer = (Player *) PlayerArray[i];
			pPlayer->UnsetAsTarget();
		}
	}

//	int iPlayerNum = (m_pPlayer != NULL) ? m_pPlayer->m_iPlayerNum : -1;
int iWhichPlayer = m_iWhichPlayer;
	which_saved = iWhich;
	m_bSaveGame = 1;
	SaveAll( which_saved + 1 );
	m_bSaveGame = 0;

m_iWhichPlayer = iWhichPlayer;
/*      // players aren't in here so don't bother looking
	if (iPlayerNum >= 0) {
		// need to establish some links
		int i, iSize = PlayerArray.GetSize();
		for (i=0; i<iSize; i++) {
			if (PlayerArray[i] != NULL) {
                CString name = ((Player *) PlayerArray[i])->GetSpecialName (); 
				if ( ((Player *) PlayerArray[i])->m_iPlayerNum == iPlayerNum) 
					m_pPlayer = (Player *) PlayerArray[i];
			}
		}
	}
*/
}

BOOL CMainFrame::OnOpenDocument(LPCTSTR lpszPathName) 
{
	open_file = CString( lpszPathName );

	char filename[_MAX_FNAME];
	_splitpath( open_file, NULL, NULL, filename, NULL );
	m_szWorldName = filename;
	// reset this pointer
	traveller = NULL;
	for (int i=0; i<4; i++) m_pWhichPlayer[ i ] = NULL;

	try {
		// Open and Serialize
		CFile fLoad( lpszPathName, CFile::modeRead );
		CArchive ar( &fLoad, CArchive::load );
		Serialize( ar );
		ar.Close();
		fLoad.Close();
	}
	catch( CFileException *e )
	{
		FileError( e );
	}

	return TRUE;
}

BOOL CMainFrame::OnSaveDocument(LPCTSTR lpszPathName) 
{
	try {
		// Open and Serialize
		CFile fSave( lpszPathName, CFile::modeCreate | CFile::modeWrite );
		CArchive ar( &fSave, CArchive::store );
		Serialize( ar );
		ar.Close();
		fSave.Close();
	}
	catch( CFileException *e )
	{
		FileError( e );
	}

	return TRUE;
}



int CMainFrame::OnFileLoadWorld() 
{
	chdir( base_dir + GetDirectory( 0 ) );

	SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );
	load_dir = GetDirectory( 0 );
	CopyFiles( base_dir + load_dir, base_dir + temp_dir );
	chdir( base_dir + temp_dir );

	if (!m_iTrainingLoop) {
		CString filename = open_file;
		CString ext = _T("hld");
		CString szFilter = CString("Homeland Files (*.hld) | *.hld;*.hld ||");

		CFileDialog load_dlg(TRUE, ext, filename, 
			OFN_HIDEREADONLY | OFN_LONGNAMES | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST, 
			szFilter, NULL );
		if (load_dlg.DoModal() == IDOK) {
			filename = load_dlg.GetFileName();
		} else {
			AfxMessageBox( "Load Cancelled" );
			chdir( base_dir + temp_dir );
			return IDCANCEL;
		}
		open_file = filename;
	}

	chdir( base_dir + temp_dir );

	// have to create a dumplicate to make OnOpenDoc happy
	open_file.LockBuffer();
	CString dummy = open_file;
	open_file.UnlockBuffer();
	SaveDuplicatePlayers();
	OnOpenDocument( dummy );

	// reset to temp directory
	chdir( base_dir + temp_dir );
	// with m_ptMap point loaded or saved, reload map info
	Load();
	RemoveDuplicatePlayers();

	return IDOK;
}

void CMainFrame::OnFileSaveWorld() 
{
	// remaster: the editor's Save World. The developers saved over the world new games start from
	// (original\\); now the whole game as it stands, every map and the party, goes to a folder of
	// its own under worlds\\, and World=worlds\\<folder> in Homeland.ini starts new games there.
	CString szWorlds = base_dir + "worlds\\";
	::CreateDirectory( szWorlds, NULL );
	CString szFolder;
	char szTest[MAX_PATH];
	if (GetEnvironmentVariableA( "HOMELAND_SAVEWORLD", szTest, MAX_PATH )) {
		szFolder = szWorlds + szTest;  // test aid: the folder without asking
	} else {
		CFolderPickerDialog dlg( szWorlds, 0, this );
		dlg.m_ofn.lpstrTitle = "Save the world in a folder under worlds\\";
		if (dlg.DoModal() != IDOK) {
			chdir( base_dir + temp_dir );
			return;
		}
		szFolder = dlg.GetPathName();
	}
	szFolder.TrimRight( '\\' );
	szFolder += '\\';
	// only a folder inside worlds\\, never worlds\\ itself
	if (szFolder.GetLength() <= szWorlds.GetLength()
		|| szFolder.Left( szWorlds.GetLength() ).CompareNoCase( szWorlds ) != 0) {
		AfxMessageBox( "Choose (or make) a folder inside worlds\\." );
		chdir( base_dir + temp_dir );
		return;
	}
	chdir( base_dir + temp_dir );
	int i, iSize = PlayerArray.GetSize();
	for (i=0; i<iSize; i++)
		if (PlayerArray[i] != NULL) ((Player *) PlayerArray[i])->UnsetAsTarget();
	m_bSaveGame = 1;
	SaveAllTo( szFolder.Mid( base_dir.GetLength() ), FALSE );
	m_bSaveGame = 0;
	CString msg;
	msg.Format( "World saved in %s\n\nWith World=%s in Homeland.ini, new games start there.",
		(LPCTSTR) szFolder, (LPCTSTR) szFolder.Mid( base_dir.GetLength() ) );
	AfxMessageBox( msg, MB_ICONINFORMATION );
}


int CMainFrame::OnFileNew() 
{
	int worldcellx, worldcelly;
	CString filename, special_name;


	if (map_master == NULL) {
		map_master = new MapMaster( &m_ptMap );
	} else 	map_master->ClearLandGraph();

	// get to correct directory
	load_dir = GetDirectory( 0 );
	CString dir = base_dir + load_dir;
	chdir( dir );


	CAddWorld dlg;
	dlg.m_XSize = dlg.m_YSize = 500;
	if (dlg.DoModal() == IDOK) {
		// try to save data
		CString name = dlg.m_WorldName;
		if ( SaveLand( name ) ) {
			// retrieve the dialog data
			special_name = dlg.m_WorldName;
			worldcellx = dlg.m_XSize;
			worldcelly = dlg.m_YSize;
			filename = name;
		}
	} else return IDCANCEL;  // IDCANCEL

	Land *world = new Land();
	world->image_type = MapCell::WATER;
	world->special_name = special_name;
	world->BoundingBox = CRect( 0, 0, worldcellx, worldcelly );

	map_master->CreateWorld( worldcellx, worldcelly );
	map_master->ResetMap();
	m_ptMap = CPoint(0, 0);

	AddLand( world, filename );

	CopyFiles( base_dir + load_dir, base_dir + temp_dir );
	chdir( base_dir + temp_dir );

	return IDOK;
}


void CMainFrame::AddToKeys( Object *pObj ) {
	// find matching Storage item
	KeyStorage *pFoundKey = NULL;
	if (pObj->m_iKeyNum <= 0) return;

	POSITION POS = m_KeyList.GetHeadPosition();
	while (POS != NULL) {
		KeyStorage *pKeyStorage = (KeyStorage *) m_KeyList.GetNext( POS );
		if (pObj->m_iKeyNum == pKeyStorage->m_iKeyNum) {
			POS = NULL;
			pFoundKey = pKeyStorage;
		}
	}
	if (pFoundKey == NULL) {
		pFoundKey = new KeyStorage();
		pFoundKey->m_szDesc = CString("Lost or Temp Key");
		pFoundKey->m_iKeyNum = pObj->m_iKeyNum;
		m_KeyList.AddHead( pFoundKey );
	}
	
	if (!pFoundKey->Attachments.Find( pObj ))
		pFoundKey->Attachments.AddHead( pObj );
}

void CMainFrame::RemoveFromKeys( Object *pObj ) {
	// find matching Storage item
	KeyStorage *pFoundKey = NULL;
	if (pObj->m_iKeyNum <= 0) return;

	POSITION POS = m_KeyList.GetHeadPosition();
	while (POS != NULL) {
		KeyStorage *pKeyStorage = (KeyStorage *) m_KeyList.GetNext( POS );
		if (pObj->m_iKeyNum == pKeyStorage->m_iKeyNum) {
			POS = NULL;
			pFoundKey = pKeyStorage;
		}
	}
	if (pFoundKey == NULL) return;
	
	POSITION pos = pFoundKey->Attachments.Find( pObj );
	if (pos != NULL) pFoundKey->Attachments.RemoveAt( pos );
}

int CMainFrame::PullFromMap( Group *pGroup ) {
	// set pGroup m_bRandomEncounter to 1 so that members will be saved
	pGroup->m_bRandomEncounter = TRUE;

	// go thru and pull the members from the map
	POSITION POS = pGroup->GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = (Member *) pGroup->GetNext( POS );
		if (pMem->Type() == GROUP) PullFromMap( (Group *) pMem ); // send groups into this loop
		else { // pull players from map
			Player *pPlayer = (Player *) pMem;
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			pPlayer->m_pLand = NULL;
			if (pPlayer->m_pHolder != NULL) {
				pMainFrame->map_master->Remove( pPlayer->m_pHolder->pos, pPlayer->m_pHolder );
				delete pPlayer->m_pHolder;
				pPlayer->m_pHolder = NULL;
			}
		}
	}
	return 1;
}

int CMainFrame::PutInMap( Group *pGroup, int &iNum ) {
	int iRet = 1;

	// return pGroup m_bRandomEncounter to 0 
	pGroup->m_bRandomEncounter = FALSE;

	// go thru and put the members in the map
	POSITION POS = pGroup->GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = (Member *) pGroup->GetNext( POS );
		if (pMem->Type() == GROUP) iRet = PutInMap( (Group *) pMem, iNum ); // send groups into this loop
		else { // put players in map
			Player *pPlayer = (Player *) pMem;
			if (m_bLoadOverride && (!m_bLoadGame || m_bNewGame) && !m_bMajorSave) {
				CPoint ptNewPos = m_ptMap;
				int iXMod = iNum % 3;
				int iYMod = iNum / 3;
				ptNewPos += CPoint( iXMod*20 + 10, iYMod*20 + 10 );
				pPlayer->pos = ptNewPos;
			} 
			if (pPlayer->m_pHolder != NULL) {
				map_master->Remove( pPlayer->m_pHolder->pos, pPlayer->m_pHolder );
				delete pPlayer->m_pHolder, pPlayer->m_pHolder = NULL;
			}
			pPlayer->m_pHolder = new ObjectHolder( pPlayer->pos, pPlayer );
			CObList Ignore;

			ObjectHolder *pOHCollide = map_master->GetCollisionPartner( pPlayer, pPlayer->m_pHolder->pos, Ignore, 0 );
			if (pOHCollide != NULL) {
				Object *pObject = (*pOHCollide)();
				if (pObject != NULL) pObject->WalkUpon( pPlayer->m_pHolder->pos, pPlayer );
			} 

			map_master->Insert( pPlayer->m_pHolder->pos, pPlayer->m_pHolder, Ignore );
			iNum++;
		}
	}

	// get correct m_ptMap from traveller's position, which should have been set above
	if (traveller != NULL) {
		CPoint ptTravellerCell = map_master->SetCell( traveller->pos );
		if (!map_master->RelativeCell( ptTravellerCell, ptTravellerCell )) {
			// go thru this loop again
			BOOL bSave1 = m_bLoadOverride, bSave2 = m_bLoadGame;
			m_bLoadOverride = TRUE, m_bLoadGame = FALSE;
			iRet = PutInMap( pGroup, iNum );
			m_bLoadOverride = bSave1, m_bLoadGame = bSave2;
			return iRet;
		}
	}

	return iRet;
}


int CMainFrame::ChangeWorld( CString pWorldName, CPoint ptCell ) {
	// first get main player's group
	if (traveller == NULL) return 0;

	Group *pGroup = traveller->Parent;

	// save the current file
	open_file.LockBuffer();
	CString dummy = open_file;
	open_file.UnlockBuffer();
	OnSaveDocument( dummy );
	m_bMajorSave = 0; // want this off for an internal save, so that Load() isn't called
	// again unneccesarily
	extern void RemasterDepthsPrepare( CMainFrame *, const CString &, const CString &, CPoint & );
	RemasterDepthsPrepare( this, open_file, pWorldName, ptCell );  // remaster: a new level of the Depths

	// set the new cooridnate override and load the new file
	m_bLoadOverride = TRUE;
	open_file = pWorldName;
	open_file.LockBuffer();
	dummy = open_file;
	open_file.UnlockBuffer();
	SaveDuplicatePlayers();
	OnOpenDocument( dummy );

	// reset m_ptMap to put players in stairs.
	m_ptMap = CPoint( ptCell.x * CELLX+10, ptCell.y * CELLY+10 );
	Load();
	RemoveDuplicatePlayers();
	extern void RemasterDepthsArrived( CMainFrame * );
	RemasterDepthsArrived( this );  // remaster: the level's name on arrival

	m_bAutoSavePending = TRUE;  // remaster: Update saves once nothing is going on
	SetScriptVar( "RemasterRecallX", ptCell.x + 1 );  // remaster: for the Recall spell (0: none)
	SetScriptVar( "RemasterRecallY", ptCell.y + 1 );
	return 1;
}

int CMainFrame::GetScriptVar( const CString &szName ) {
	for (POSITION POS = m_MessageVars.GetHeadPosition(); POS != NULL; ) {
		Object *pVar = (Object *) m_MessageVars.GetNext( POS );
		if (pVar->GetName() == szName) return pVar->GetValue();
	}
	return 0;
}

void CMainFrame::SetScriptVar( const CString &szName, int iValue ) {
	for (POSITION POS = m_MessageVars.GetHeadPosition(); POS != NULL; ) {
		Object *pVar = (Object *) m_MessageVars.GetNext( POS );
		if (pVar->GetName() == szName) {
			pVar->SetValue( iValue );
			return;
		}
	}
	Object *pVar = new Object( szName );
	pVar->SetValue( iValue );
	m_MessageVars.AddHead( pVar );
}

// the Recall spell: Update makes the journey, like the stairs'
int CMainFrame::RequestRecall() {
	if (GetScriptVar( "RemasterRecallX" ) <= 0) {
		DisplayInfoText( "There is nowhere to return to." );
		return 0;
	}
	m_bRecallPending = TRUE;
	return 1;
}

// No saving in a window, a fight or on a horse: the F5 QuickSave rules
int CMainFrame::CanSaveHere() {
	if (m_bTalking || m_bTrading || m_bStatusing
		|| m_bOpenContainer || m_bEquiping || m_bSkillsing ||
		traveller == NULL || !traveller->m_Defenders.IsEmpty()) return 0;
	if (traveller->m_pDriving != NULL && traveller->m_pDriving->Type() == PLAYER) return 0;
	return 1;
}

// remaster: after a change of map (stairs, doors, travel) the game goes into the
// AutoSave slot, beside QuickSave in the load window. Homeland.ini AutoSave=0 turns it off.
void CMainFrame::AutoSave() {
	m_bAutoSavePending = FALSE;
	if (!GetSetting( "AutoSave" )) return;
	int iFullScreenSetup = m_iFullScreenSetup;
	extern CString RemasterSaveDescription( CMainFrame *, const CString & );  // remaster: + place, date
	saved_games[ SLOT_AUTO ].description = RemasterSaveDescription( this, "AutoSave" );
	saved_games[ SLOT_AUTO ].saved = 1;
	OnFileSaveGame( SLOT_AUTO );
	m_iFullScreenSetup = iFullScreenSetup;
	DisplayInfoText( "AutoSave completed." );
}

