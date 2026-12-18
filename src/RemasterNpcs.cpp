// RemasterNpcs.cpp : people the original scripts wrote but never put on a map (remaster).
//
// Kellery, Elvenara, Helga and Aranthael have their talk in the scripts, but nobody placed them in
// the world. PlaceOrphanNpcs makes each one the first time its place is in memory.
//
// Test aid: HOMELAND_WORLDDUMP=<file> writes every person and store of the world in play to
// <file> once the game runs, to find where people stand and who keeps which store.

#include "stdafx.h"
#include "Homeland.h"
#include "defs.h"
#include "object.h"
#include "Group.h"
#include "player.h"
#include "MainFrm.h"
#include "Globals.h"
#include "Map.h"
#include "Mapcell.h"
#include "Store.h"
#include "Land.h"
#include "Obj_hold.h"
#include "Players.h"
#include "Useable.h"
#include "Potions.h"
#include "Traps.h"
#include "Bag.h"
#include "Container.h"
#include "Spells.h"

Object *MakeOdranRing();  // RemasterDepths.cpp

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static void DumpPlayer( FILE *f, const char *szWhere, Player *p )
{
	fprintf( f, "%s %d %s name=%s gender=%d cell=%d,%d msg=%s:%s chat=%s store=%d ingroup=%d\n",
		szWhere, p->m_iPlayerNum, p->GetRuntimeClass()->m_lpszClassName, (LPCTSTR) p->GetSpecialName(),
		p->m_iGender, p->pos.x / CELLX, p->pos.y / CELLY,
		(LPCTSTR) p->MessageFileName, (LPCTSTR) p->MessageNodeName,
		(LPCTSTR) p->m_szChatFileName, p->m_iStoreNum, p->m_iInGroup );
}

static void DumpLands( FILE *f, CMainFrame *pMainFrame, LandGraph *pGraph )
{
	if (pGraph == NULL) return;
	LandInfo *li = pGraph->land_info;
	if (li != NULL) {
		CRect rc = li->BoundingBox;
		fprintf( f, "land %s file=%s box=%d,%d-%d,%d%s\n", (LPCTSTR) li->name, (LPCTSTR) li->filename,
			rc.left, rc.top, rc.right, rc.bottom, li->land != NULL ? " loaded" : "" );
		fflush( f );
		Land *pLand = li->land;
		// HOMELAND_WORLDDUMP_LANDS=<name>,<name>: load only those lands (loading all takes minutes)
		char szOnly[512];
		bool bSkip = false;
		if (GetEnvironmentVariableA( "HOMELAND_WORLDDUMP_LANDS", szOnly, sizeof(szOnly) ))
			bSkip = (CString( "," ) + szOnly + ",").Find( CString( "," ) + li->name + "," ) < 0;
		if (bSkip) pLand = NULL;
		else if (pLand == NULL) {
			try {
				pLand = pMainFrame->GetLand( li );
			} catch (CException *e) {
				e->Delete();
				fprintf( f, "  (could not load)\n" );
				pLand = NULL;
			}
		}
		if (pLand != NULL) {
			for (POSITION pos = pLand->part.GetHeadPosition(); pos != NULL; ) {
				ObjectHolder *pOH = (ObjectHolder *) pLand->part.GetNext( pos );
				if (pOH != NULL && pOH->ob != NULL && pOH->ob->Type() == PLAYER)
					DumpPlayer( f, "  lplayer", (Player *) pOH->ob );
			}
		}
	}
	for (POSITION pos = pGraph->children.GetHeadPosition(); pos != NULL; )
		DumpLands( f, pMainFrame, (LandGraph *) pGraph->children.GetNext( pos ) );
}

static void DumpWorld( CMainFrame *pMainFrame, const char *szFile )
{
	FILE *f = NULL;
	if (fopen_s( &f, szFile, "w" ) != 0 || f == NULL) return;
	fprintf( f, "world %s\n", (LPCTSTR) pMainFrame->open_file );
	for (int i = 0; i < pMainFrame->PlayerArray.GetSize(); i++) {
		Player *p = (Player *) pMainFrame->PlayerArray[i];
		if (p == NULL) continue;
		int iGroup = -1;
		for (int g = 0; g < pMainFrame->GroupArray.GetSize(); g++)
			if (pMainFrame->GroupArray[g] == p->Parent) iGroup = g;
		fprintf( f, "player %d %s name=%s gender=%d pos=%d,%d,%d cell=%d,%d msg=%s:%s chat=%s/%d store=%d group=%d ingroup=%d%s\n",
			i, p->GetRuntimeClass()->m_lpszClassName, (LPCTSTR) p->GetSpecialName(), p->m_iGender,
			p->pos.x, p->pos.y, p->pos.z, p->pos.x / CELLX, p->pos.y / CELLY,
			(LPCTSTR) p->MessageFileName, (LPCTSTR) p->MessageNodeName,
			(LPCTSTR) p->m_szChatFileName, p->m_iChatImageNum, p->m_iStoreNum, iGroup, p->m_iInGroup,
			p->m_pHolder == NULL ? " offmap" : "" );
	}
	DumpLands( f, pMainFrame, pMainFrame->map_master->land_graph );
	// HOMELAND_WORLDDUMP_OBJECTS=1: every object in the map's memory, by cell
	if (GetEnvironmentVariableA( "HOMELAND_WORLDDUMP_OBJECTS", NULL, 0 )) {
		MapMaster *mm = pMainFrame->map_master;
		for (int a = 0; a < mm->wide; a++) {
			for (int b = 0; b < mm->high; b++) {
				SortedOHList &list = mm->cellarray[a][b].celllist;
				for (POSITION pos = list.GetHeadPosition(); pos != NULL; ) {
					ObjectHolder *pOH = list.GetNext( pos );
					Object *pObj = pOH != NULL ? pOH->ob : NULL;
					if (pObj == NULL) continue;
					fprintf( f, "object %d,%d %s name=%s pos=%d,%d,%d", (a + mm->tx) % mm->worldcellx,
						(b + mm->ty) % mm->worldcelly, pObj->GetRuntimeClass()->m_lpszClassName,
						(LPCTSTR) pObj->GetSpecialName(), pOH->pos.x, pOH->pos.y, pOH->pos.z );
					if (pObj->IsKindOf( RUNTIME_CLASS( Container ) ) && ((Container *) pObj)->m_pBag != NULL) {  // its contents
						fprintf( f, " holds:" );
						CObList &items = ((Container *) pObj)->m_pBag->Items();
						for (POSITION p2 = items.GetHeadPosition(); p2 != NULL; ) {
							Object *pItem = (Object *) items.GetNext( p2 );
							fprintf( f, " [%s %s x%d magic=%d]", pItem->GetRuntimeClass()->m_lpszClassName,
								(LPCTSTR) pItem->GetSpecialName(), pItem->m_iBulkNum, pItem->m_pMagicProp != NULL );
						}
					}
					if (pObj->IsKindOf( RUNTIME_CLASS( Stairs ) )) {  // where they lead
						Stairs *pStairs = (Stairs *) pObj;
						fprintf( f, " to=%s,%d,%d", (LPCTSTR) pStairs->m_szWorldFileName, pStairs->m_ptPos.x, pStairs->m_ptPos.y );
					}
					fprintf( f, "\n" );
				}
			}
		}
	}
	for (int g = 0; g < pMainFrame->GroupArray.GetSize(); g++) {
		Group *pGroup = (Group *) pMainFrame->GroupArray[g];
		if (pGroup != NULL) fprintf( f, "group %d %s members=%d\n", g, (LPCTSTR) pGroup->GetSpecialName(), pGroup->member.GetCount() );
	}
	for (POSITION pos = pMainFrame->RandomEncounters->member.GetHeadPosition(); pos != NULL; ) {  // monsters
		Member *pMem = (Member *) pMainFrame->RandomEncounters->member.GetNext( pos );
		if (pMem->Type() != GROUP) continue;
		Group *pGroup = (Group *) pMem;
		for (POSITION p2 = pGroup->member.GetHeadPosition(); p2 != NULL; ) {
			Member *pM = (Member *) pGroup->member.GetNext( p2 );
			if (pM->Type() != PLAYER) continue;
			Player *p = (Player *) pM;
			fprintf( f, "encounter %d %s num=%d pos=%d,%d level=%.1f hp=%d/%d living=%d speed=%d\n", pGroup->m_iInGroup,
				p->GetRuntimeClass()->m_lpszClassName, p->m_iPlayerNum, (int) p->pos.x, (int) p->pos.y, p->GetLevel(),
				p->m_iHPRem, p->m_iHPTot, p->living, p->m_iBaseSpeed );
		}
	}
	for (POSITION pos = pMainFrame->m_StoreList.GetHeadPosition(); pos != NULL; ) {
		Store *pStore = (Store *) pMainFrame->m_StoreList.GetNext( pos );
		fprintf( f, "store %d %s forsale=%d tobuy=%d:", pStore->m_iStoreNum, (LPCTSTR) pStore->GetSpecialName(),
			pStore->m_ForSale.GetCount(), pStore->m_ToBuy.GetCount() );
		for (POSITION p2 = pStore->m_ForSale.GetHeadPosition(); p2 != NULL; ) {
			Object *pObj = (Object *) pStore->m_ForSale.GetNext( p2 );
			fprintf( f, " %s", (LPCTSTR) pObj->GetSpecialName() );
		}
		fprintf( f, "\n" );
	}
	fclose( f );
}

void WorldDumpTest( CMainFrame *pMainFrame )
{
	// HOMELAND_TELEPORT=<cell x>,<cell y>: the party goes there first, and the dump and the talk
	// follow 5 s later, once the lands around are loaded
	static int s_iStep = 0;
	static DWORD s_dwTeleported = 0;
	if (s_iStep == 4 || pMainFrame->traveller == NULL) return;
	char szFile[MAX_PATH];
	if (s_iStep == 3) {  // after HOMELAND_SAVELOAD: the world as the load left it
		if (GetTickCount() - s_dwTeleported < 3000) return;
		s_iStep = 4;
		if (GetEnvironmentVariableA( "HOMELAND_WORLDDUMP", szFile, MAX_PATH - 8 ))
			DumpWorld( pMainFrame, (CString( szFile ) + ".after") );
		return;
	}
	char szCell[32];
	int x, y;
	// with HOMELAND_TALKTO and no other world, the move waits for the opening talk to be over (the
	// driver closes it; 60 s at most): Sandra, coming to talk, would hold the party where it lands
	static DWORD s_dwStart = GetTickCount();
	static bool s_bOpeningTalk = false;
	if (s_iStep == 0 && GetEnvironmentVariableA( "HOMELAND_TALKTO", NULL, 0 )
		&& !GetEnvironmentVariableA( "HOMELAND_LOADWORLD", NULL, 0 ) && GetTickCount() - s_dwStart < 60000) {
		const bool bTalk = pMainFrame->m_iNPCTalk || pMainFrame->IsControlLocked() || pMainFrame->m_pTalkWnd != NULL;
		static DWORD s_dwTalkOver = 0;
		if (bTalk) s_bOpeningTalk = true, s_dwTalkOver = 0;
		if (bTalk || !s_bOpeningTalk) return;
		if (s_dwTalkOver == 0) s_dwTalkOver = GetTickCount();
		if (GetTickCount() - s_dwTalkOver < 5000) return;
	}
	if (s_iStep == 0) {
		s_iStep = 1;
		s_dwTeleported = GetTickCount();  // the dump waits HOMELAND_DUMPDELAY from the start too
		// HOMELAND_SETVARS=<Var>=<n>,<Var>=<n>...: script variables set first (a quest's state)
		char szVars[512];
		if (GetEnvironmentVariableA( "HOMELAND_SETVARS", szVars, sizeof(szVars) )) {
			char *pNext = NULL;
			for (char *p = strtok_s( szVars, ",", &pNext ); p != NULL; p = strtok_s( NULL, ",", &pNext )) {
				char *pEq = strchr( p, '=' );
				if (pEq == NULL) continue;
				*pEq = 0;
				pMainFrame->SetScriptVar( p, atoi( pEq + 1 ) );
			}
		}
		// HOMELAND_LOADWORLD=<file.hld>,<cell x>,<cell y>: the same into another world (test games
		// only: AutoSave=0 in their ini, the change of world would save over run\autosave)
		char szWorld[MAX_PATH];
		if (GetEnvironmentVariableA( "HOMELAND_LOADWORLD", szWorld, sizeof(szWorld) )) {
			char *pComma = strchr( szWorld, ',' );
			if (pComma != NULL && sscanf_s( pComma + 1, "%d,%d", &x, &y ) == 2) {
				*pComma = 0;
				pMainFrame->ChangeWorld( szWorld, CPoint( x, y ) );
				pMainFrame->m_iImmobile = 0;  // the opening talk, cut short by the move, held the party
				if (GetEnvironmentVariableA( "HOMELAND_TELEPORT", szCell, sizeof(szCell) )  // and on from there
					&& sscanf_s( szCell, "%d,%d", &x, &y ) == 2)
					pMainFrame->Teleport( CPoint( x, y ) );
				s_dwTeleported = GetTickCount();
				return;
			}
		}
		if (GetEnvironmentVariableA( "HOMELAND_TELEPORT", szCell, sizeof(szCell) )
			&& sscanf_s( szCell, "%d,%d", &x, &y ) == 2) {
			pMainFrame->Teleport( CPoint( x, y ) );
			s_dwTeleported = GetTickCount();
			return;
		}
	}
	char szDelay[16];  // HOMELAND_DUMPDELAY=<ms>: another wait than 5 s
	const DWORD dwDelay = GetEnvironmentVariableA( "HOMELAND_DUMPDELAY", szDelay, sizeof(szDelay) ) ? atoi( szDelay ) : 5000;
	if (s_dwTeleported != 0 && GetTickCount() - s_dwTeleported < dwDelay) return;
	s_iStep = 2;
	// HOMELAND_TALKTO=<player number>: the party walks to that person and talks
	if (GetEnvironmentVariableA( "HOMELAND_TALKTO", szCell, sizeof(szCell) )) {
		const int iNum = atoi( szCell );
		Player *p = iNum >= 0 && iNum < pMainFrame->PlayerArray.GetSize() ? (Player *) pMainFrame->PlayerArray[iNum] : NULL;
		Player *pActive = pMainFrame->traveller;  // m_pPlayer is Sandra while she comes to talk at the start
		if (p != NULL && p->m_pHolder != NULL) {
			pMainFrame->m_iNPCTalk = 0;  // whoever was coming to talk at the start was left behind
			pMainFrame->m_iImmobile = 0;  // and the talk they were to open held the party
			pMainFrame->m_pTargetHolder = p->m_pHolder;
			pActive->SetAsTarget( p->m_pHolder );
		}
	}
	if (GetEnvironmentVariableA( "HOMELAND_WORLDDUMP", szFile, MAX_PATH )) DumpWorld( pMainFrame, szFile );
	// HOMELAND_SAVELOAD=1: save into slot 10 (folder save10: delete it afterwards), load it back,
	// and dump again 3 s later into <dump>.after
	s_iStep = 4;
	// HOMELAND_TAKESTAIRS=up|down: the party takes the nearest stairs of that kind, as a click and a
	// yes would (Update makes the journey), and the dump follows 3 s later into <dump>.after
	char szStairs[8];
	if (GetEnvironmentVariableA( "HOMELAND_TAKESTAIRS", szStairs, sizeof(szStairs) )) {
		const int iUp = (_stricmp( szStairs, "up" ) == 0) ? 1 : 0;
		MapMaster *mm = pMainFrame->map_master;
		Stairs *pBest = NULL;
		double dBest = 1e30;
		for (int a = 0; a < mm->wide; a++) {
			for (int b = 0; b < mm->high; b++) {
				SortedOHList &list = mm->cellarray[a][b].celllist;
				for (POSITION pos = list.GetHeadPosition(); pos != NULL; ) {
					ObjectHolder *pOH = list.GetNext( pos );
					if (pOH == NULL || pOH->ob == NULL || pOH->ob->Type() != STAIRS) continue;
					Stairs *pStairs = (Stairs *) pOH->ob;
					const double dx = pOH->pos.x - pMainFrame->traveller->pos.x, dy = pOH->pos.y - pMainFrame->traveller->pos.y;
					if (pStairs->m_iUp == iUp && dx * dx + dy * dy < dBest) dBest = dx * dx + dy * dy, pBest = pStairs;
				}
			}
		}
		if (pBest != NULL) {
			pMainFrame->SaveStairs( pBest );
			s_iStep = 3;
			s_dwTeleported = GetTickCount();
			return;
		}
	}
	char szSave[8];
	if (GetEnvironmentVariableA( "HOMELAND_SAVELOAD", szSave, sizeof(szSave) )) {
		// the slot gets a description as the save window would give it (and run\saved lists it:
		// keep a copy of that file and put it back)
		extern CString RemasterSaveDescription( CMainFrame *, const CString & );
		pMainFrame->saved_games[ 9 ].description = RemasterSaveDescription( pMainFrame, "Test" );
		pMainFrame->saved_games[ 9 ].saved = 1;
		const unsigned long iTimeSaved = pMainFrame->m_time;
		const int iSpellsSaved = (int) pMainFrame->m_SpellsInUse.GetCount();
		pMainFrame->OnFileSaveGame( 9 );
		pMainFrame->OnFileLoadGame( 9 );
		FILE *f = NULL;  // for HOMELAND_CASTTEST's log: when, and the spells kept
		if (fopen_s( &f, pMainFrame->base_dir + "casttest.txt", "a" ) == 0 && f != NULL) {
			fprintf( f, "saveload at %lu (now %lu): spells in use %d, after loading %d\n", iTimeSaved,
				pMainFrame->m_time, iSpellsSaved, (int) pMainFrame->m_SpellsInUse.GetCount() );
			for (POSITION POS = pMainFrame->m_SpellsInUse.GetHeadPosition(); POS != NULL; ) {
				Spell *pSpell = (Spell *) pMainFrame->m_SpellsInUse.GetNext( POS );
				fprintf( f, "  %s cast %lu for %d, %d recipients\n", (LPCSTR) pSpell->GetSpecialName(),
					pSpell->m_iTimeWhenCast, pSpell->m_iDuration, (int) pSpell->m_RecipientNums.GetSize() );
			}
			fclose( f );
		}
		s_iStep = 3;
		s_dwTeleported = GetTickCount();
	}
}

// ---------------------------------------------------------------------------
// The people themselves. Each is made once, when the map around its place is in memory (the
// lands far away are not), and from then on it belongs to that land like any other person: it is
// saved with it and with the game. The script variable says it has been made.

namespace {

struct OrphanNpc {
	int iPlayerNum;         // a number of its own, above the original world's (3207 at most)
	const char *szVar;      // script variable set once it is made
	const char *szWorld;    // the world file it lives in
	int iX, iY;             // where it stands, in map units (a cell is CELLX by CELLY)
	int iGroup;             // the group of the people around it (GroupArray)
	int iGender;
	const char *szName, *szFile, *szNode, *szChat;  // chat: portrait file in Images
	int iStore;             // its store (MakeStore), -1 for none
};

// Kellery: Tjerry's sister and Lythis' mother, among the people of Lauriston's market streets.
// Elvenara: the potion seller of the Isle of the Dead, with Vierna and the other merchants.
// Helga: the second keeper of Buolkaloch's Kennel, beside Thaena and the hounds.
// Aranthael: an old DragonSworn by the village on the Isle of the Winds.
// Maela: new in the remaster, an apprentice of the magic school by the stairs to the Catacombs; she
// gives the Depths quest (lang/additions/Lauriston.txt) and carries its reward, Odran's Ring.
// (Harbild's only line is a note to the playtesters that he was to be removed: left out.)
const OrphanNpc s_Npcs[] = {
	{ 4001, "RemasterNpcKellery", "World.hld", 54113, 13113, 8, Player::FEMALE, "Kellery",
	  "lauriston.smb", "KELLERY_HELLO", "Aridarye.bmp", -1 },
	{ 4002, "RemasterNpcElvenara", "World.hld", 96078, 32865, 47, Player::FEMALE, "Elvenara",
	  "dead.smb", "ELVENARA_HELLO", "StudentFemale.bmp", 100 },
	{ 4003, "RemasterNpcHelga", "World.hld", 53860, 91180, 55, Player::FEMALE, "Helga",
	  "buolkaloch.smb", "HELGA_HELLO", "BuolkaFisherFemale.bmp", -1 },
	{ 4004, "RemasterNpcAranthael", "World.hld", 120080, 66136, 40, Player::MALE, "Aranthael",
	  "winds.smb", "ARANTHAEL_HELLO", "DragonSwornMale.bmp", -1 },
	{ 4005, "RemasterNpcMaela", "World.hld", 53850, 13394, 8, Player::FEMALE, "Maela",
	  "lauriston.smb", "MAELA_HELLO", "StudentFemale.bmp", -1 },
};

// What the other shops of the world ask for a potion of that kind (the value is set per item in
// the original world), 0 if none sells it.
int PotionValue( CMainFrame *pMainFrame, int iType )
{
	for (POSITION pos = pMainFrame->m_StoreList.GetHeadPosition(); pos != NULL; ) {
		Store *pStore = (Store *) pMainFrame->m_StoreList.GetNext( pos );
		for (POSITION pos2 = pStore->m_ForSale.GetHeadPosition(); pos2 != NULL; ) {
			Object *pObj = (Object *) pStore->m_ForSale.GetNext( pos2 );
			if (pObj->IsKindOf( RUNTIME_CLASS( Potion ) ) && ((Potion *) pObj)->m_iType == iType)
				return pObj->GetValue();
		}
	}
	return 0;
}

// Elvenara's potions: strength, speed and the mind, as her lines promise, at the prices of the
// other shops.
void MakeStore( CMainFrame *pMainFrame, int iStoreNum )
{
	for (POSITION pos = pMainFrame->m_StoreList.GetHeadPosition(); pos != NULL; )
		if (((Store *) pMainFrame->m_StoreList.GetNext( pos ))->m_iStoreNum == iStoreNum) return;
	Store *pStore = new Store();
	pStore->SetName( "Elvenara's Potions" );
	pStore->m_iStoreNum = iStoreNum;
	static const int iSell[] = { Potion::STRENGTH, Potion::SPEED, Potion::ELIXIR_STR, Potion::ELIXIR_DEX,
		Potion::ELIXIR_INT, Potion::RESTORE_ALERTNESS };
	for (int i = 0; i < _countof( iSell ); i++) {
		Potion *pSell = new Potion(), *pBuy = new Potion();
		pSell->SetType( iSell[i] );
		pBuy->SetType( iSell[i] );
		const int iValue = PotionValue( pMainFrame, iSell[i] );
		if (iValue > 0) pSell->SetValue( iValue ), pBuy->SetValue( iValue );
		pStore->m_ForSale.AddTail( pSell );
		pStore->m_ToBuy.AddTail( pBuy );
	}
	pMainFrame->m_StoreList.AddTail( pStore );
}

bool PlaceNpc( CMainFrame *pMainFrame, const OrphanNpc &npc )
{
	MapMaster *pMap = pMainFrame->map_master;
	CPoint ptRel;
	if (pMap == NULL || !pMap->RelativeCell( ptRel, CPoint( npc.iX / CELLX, npc.iY / CELLY ) )) return false;
	if (npc.iGroup >= pMainFrame->GroupArray.GetSize() || pMainFrame->GroupArray[npc.iGroup] == NULL) return false;
	if (npc.iPlayerNum < pMainFrame->PlayerArray.GetSize() && pMainFrame->PlayerArray[npc.iPlayerNum] != NULL)
		return true;  // already there (a game saved between the making and the variable)

	Human *pNpc = new Human();
	pNpc->SetGender( npc.iGender );
	pNpc->special_name = npc.szName;
	pNpc->MessageFileName = npc.szFile;
	pNpc->MessageNodeName = npc.szNode;
	pNpc->m_szChatFileName = npc.szChat;
	pNpc->m_iStoreNum = npc.iStore;
	pNpc->m_bRandomEncounter = FALSE;
	pNpc->AddToPlayerArray( npc.iPlayerNum );
	// its place, else the nearest free one around it (Insert looks in a spiral)
	CPoint3D ptInsert( npc.iX, npc.iY, 0 );
	pNpc->pos = ptInsert;
	pNpc->m_pHolder = new ObjectHolder( ptInsert, pNpc );
	CObList Ignore;
	if (!pMap->Insert( ptInsert, pNpc->m_pHolder, Ignore )) {
		pMainFrame->PlayerArray.SetAt( npc.iPlayerNum, NULL );
		delete pNpc->m_pHolder;
		pNpc->m_pHolder = NULL;
		delete pNpc;
		return false;
	}
	((Group *) pMainFrame->GroupArray[npc.iGroup])->AddMember( pNpc );
	if (npc.iStore >= 0) MakeStore( pMainFrame, npc.iStore );
	if (npc.iPlayerNum == 4005) pNpc->AddItem( MakeOdranRing() );  // Maela's reward, taken from her pack by her script
	return true;
}

}

// Called from CMainFrame::Update: makes the people whose place is in memory now.
void PlaceOrphanNpcs( CMainFrame *pMainFrame )
{
	static DWORD s_dwNext = 0;
	const DWORD dwNow = GetTickCount();
	if ((LONG) (dwNow - s_dwNext) < 0) return;
	s_dwNext = dwNow + 2000;
	if (pMainFrame->traveller == NULL || pMainFrame->m_bMajorLoad || pMainFrame->m_bMajorSave) return;
	for (int i = 0; i < _countof( s_Npcs ); i++) {
		const OrphanNpc &npc = s_Npcs[i];
		if (pMainFrame->GetScriptVar( npc.szVar ) != 0) {
			if (npc.iStore >= 0) MakeStore( pMainFrame, npc.iStore );  // a save without it
			continue;
		}
		if (pMainFrame->open_file.CompareNoCase( npc.szWorld ) != 0) continue;
		if (PlaceNpc( pMainFrame, npc )) pMainFrame->SetScriptVar( npc.szVar, 1 );
	}
}
