// RemasterDepths.cpp : the Depths, a dungeon under the Catacombs made anew at each visit (remaster).
//
// The developers left a dungeon generator (Dungeon.cpp) and a tool that turned its maps into lands
// (CreateDungeon.cpp), but no level of the game came from them at play time. Here a stair in the
// Catacombs leads down to RemasterDepths.hld: every time the party goes down, the world, its lands
// and its terrain bitmap are written again in the temp folder from a new map, with stairs further
// down, a stair back up to the Catacombs, chests and monsters that grow with the depth.
// The files travel with a saved game like the other worlds of the temp folder.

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
#include "Land.h"
#include "Obj_hold.h"
#include "Players.h"
#include "Undead.h"
#include "Useable.h"
#include "Potions.h"
#include "Money.h"
#include "Bag.h"
#include "Container.h"
#include "Traps.h"
#include "Walls.h"
#include "Dungeon.h"
#include "Armour.h"
#include "Weapon.h"
#include "MagicProperties.h"
#include "Inventory.h"
#include "LightSource.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// from CreateDungeon.cpp
void AddWall( Land *pLand, Object *pObj, const CPoint &cell );
bool IsClear( const short int &wall );
bool IsDoor( const short int &cave );

namespace {

const char DEPTHS_WORLD[] = "RemasterDepths.hld";
const char DEPTHS_LAND[] = "RemasterDepthsReal";   // the walls, stairs and chests
const char DEPTHS_BASE[] = "RemasterDepths";       // the darkness around them
const char DEPTHS_BITMAP[] = "RemasterDepths.bmp";
const int DEPTH_W = 66, DEPTH_H = 44;              // cells: 6 by 4 blocks of the generator

// the stair down, in the corridor of the Catacombs that leads to the prison's stair
const char GATE_WORLD[] = "Catacomb.hld";
const char GATE_VAR[] = "RemasterDepthsGate";
const int GATE_X = 5203, GATE_Y = 6226;            // map units

// the level just written, for the word on arrival
int s_iArrived = 0;

// Every fifth level a guardian (numbered GUARDIAN_NUM - level / 5) holds a room with a chest: the
// first four times a thing found nowhere else, then gold and elixirs. Its fall sets the script
// variable RemasterGuard<level> (the journal's Depths chapter).
const int GUARDIAN_EVERY = 5;
const int GUARDIAN_NUM = -2000;

bool Floor( Dungeon &d, int x, int y )
{
	return x >= 0 && y >= 0 && x < d.cur_wid && y < d.cur_hgt && IsClear( (short) d.cave[x][y].ftyp );
}

// a plain room cell with room all around it: a chest there blocks no way
bool RoomInside( Dungeon &d, int x, int y )
{
	for (int dx = -1; dx <= 1; dx++)
		for (int dy = -1; dy <= 1; dy++)
			if (!Floor( d, x + dx, y + dy ) || d.cave[x + dx][y + dy].ftyp != 0x01
				|| !(d.cave[x + dx][y + dy].fdat & CAVE_ROOM)) return false;
	return true;
}

CPoint3D CellMiddle( int x, int y )
{
	return CPoint3D( x * CELLX + CELLX / 2, y * CELLY + CELLY / 2, 0 );
}

// 8-bit terrain bitmap: 24 brick floor, 64 cave (black), the palette of the Catacombs'
bool WriteBitmap( const CString &szPath, Dungeon &d )
{
	CMainFrame *pMainFrame = GetMainFrame();
	BYTE palette[1024] = { 0 };
	CFile fPal;
	if (fPal.Open( pMainFrame->base_dir + "Images\\Catacombs.bmp", CFile::modeRead )) {
		fPal.Seek( sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER), CFile::begin );
		fPal.Read( palette, sizeof(palette) );
		fPal.Close();
	}
	const int iLine = (d.cur_wid + 3) & ~3;
	CByteArray bits;
	bits.SetSize( iLine * d.cur_hgt );
	for (int y = 0; y < d.cur_hgt; y++)
		for (int x = 0; x < iLine; x++)
			bits[(d.cur_hgt - y - 1) * iLine + x] = (x < d.cur_wid && Floor( d, x, y )) ? 24 : 64;

	BITMAPFILEHEADER fh = { 0 };
	fh.bfType = 0x4D42;
	fh.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + sizeof(palette);
	fh.bfSize = fh.bfOffBits + (DWORD) bits.GetSize();
	BITMAPINFOHEADER ih = { 0 };
	ih.biSize = sizeof(ih);
	ih.biWidth = d.cur_wid;
	ih.biHeight = d.cur_hgt;
	ih.biPlanes = 1;
	ih.biBitCount = 8;
	ih.biSizeImage = (DWORD) bits.GetSize();
	ih.biClrUsed = 256;
	CFile f;
	if (!f.Open( szPath, CFile::modeCreate | CFile::modeWrite )) return false;
	f.Write( &fh, sizeof(fh) );
	f.Write( &ih, sizeof(ih) );
	f.Write( palette, sizeof(palette) );
	f.Write( bits.GetData(), (UINT) bits.GetSize() );
	f.Close();
	return true;
}

bool WriteLand( const CString &szPath, Land *pLand )
{
	CFile f;
	if (!f.Open( szPath, CFile::modeCreate | CFile::modeWrite )) return false;
	CArchive ar( &f, CArchive::store );
	ar << pLand;
	ar.Close();
	f.Close();
	return true;
}

void PutString( CByteArray &out, const char *sz )
{
	const int n = (int) strlen( sz );
	out.Add( (BYTE) n );
	for (int i = 0; i < n; i++) out.Add( (BYTE) sz[i] );
}

void PutInt( CByteArray &out, int i )
{
	for (int k = 0; k < 4; k++) out.Add( (BYTE) (i >> (8 * k)) );
}

void PutBytes( CByteArray &out, const BYTE *p, int n )
{
	for (int i = 0; i < n; i++) out.Add( p[i] );
}

// The world file, as CMainFrame::Serialize reads one of version 19: the map with its two lands
// (the bitmap land inside the dark one), nothing known yet, then the rest of a world without
// people, stores or events (the end of AFOL6.hld, the empty top floor of Melcor's tower).
bool WriteWorld( const CString &szPath, const CString &szLand, const CString &szBase )
{
	static const BYTE s_Tail[] = {
		0x00,0x00, 0x00,0x00,                                  // stores, events
		0x01,0x00, 0xff,0xff,0x03,0x00,0x0a,0x00,'K','e','y','S','t','o','r','a','g','e',
		0x10,'L','o','s','t',' ','o','r',' ','T','e','m','p',' ','K','e','y', 0x00,0x00,0x00,0x00,
		0x01,0x00,0x00,0x00,                                   // groups
		0x00,0x00,                                             // random player numbers: new ones
		0xa0,0x0f,0x00,0x00,0xd0,0x0b,0x00,0x00,               // map position
		0x0c,0x00,0x0f,0x00,                                   // hour, minute
		0x00,0x00,                                             // script variables
		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00, 0x19,0x00,0x00,0x00,0x19,0x00,0x00,0x00,
		0x19,0x00,0x00,0x00,0xe7,0xff,0xff,0xff, 0x28,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
		0x37,0x00,0x00,0x00,0x28,0x00,0x00,0x00, 0x37,0x00,0x00,0x00,0xd8,0xff,0xff,0xff,
		0x00, 0x00,                                            // names
		0x01,0x00,0x00,0x00, 0x00,0x00,0x00,0x00, 0x00,0x00, 0x00,0x00,0x00,0x00, 0x3a,0x00,0x00,0x00,
	};
	CByteArray out;
	PutInt( out, 19 );
	static const BYTE s_MapMaster[] = { 0xff,0xff,0x02,0x00,0x09,0x00,'M','a','p','M','a','s','t','e','r' };
	PutBytes( out, s_MapMaster, sizeof(s_MapMaster) );
	static const BYTE s_LandGraph[] = { 0xff,0xff,0x01,0x00,0x09,0x00,'L','a','n','d','G','r','a','p','h',
		0x01,0x00, 0x02,0x80, 0x00,0x00 };                 // one child graph, without children
	PutBytes( out, s_LandGraph, sizeof(s_LandGraph) );
	static const BYTE s_LandInfo[] = { 0xff,0xff,0x01,0x00,0x08,0x00,'L','a','n','d','I','n','f','o' };
	PutBytes( out, s_LandInfo, sizeof(s_LandInfo) );
	for (int k = 0; k < 2; k++) {
		if (k == 1) out.Add( 0x05 ), out.Add( 0x80 );     // the LandInfo class again
		PutInt( out, 0 ); PutInt( out, 0 ); PutInt( out, DEPTH_W ); PutInt( out, DEPTH_H );
		const CString &szName = (k == 0) ? szLand : szBase;
		PutString( out, szName + ".lnd" );
		PutString( out, szName );
	}
	const int iKnown = (DEPTH_W / 8 + ((DEPTH_W % 8) ? 1 : 0)) * DEPTH_H;
	for (int i = 0; i < iKnown; i++) out.Add( 0 );
	PutBytes( out, s_Tail, sizeof(s_Tail) );

	CFile f;
	if (!f.Open( szPath, CFile::modeCreate | CFile::modeWrite )) return false;
	f.Write( out.GetData(), (UINT) out.GetSize() );
	f.Close();
	return true;
}

Object *MakeLoot( int iDepth, int iWhich )
{
	if (iWhich == 0) {
		Money *pGold = new Money();
		pGold->m_iBulkNum = 15 * iDepth + ::rand() % (25 * iDepth + 1);
		return pGold;
	}
	static const int s_iCommon[] = { Potion::HEAL, Potion::HEAL, Potion::RESTORE_MANA, Potion::CURE_POISON,
		Potion::STRENGTH, Potion::SPEED, Potion::TOUGHSKIN, Potion::RESTORE_ALERTNESS };
	static const int s_iRare[] = { Potion::ELIXIR_STR, Potion::ELIXIR_DEX, Potion::ELIXIR_INT, Potion::ELIXIR_POWER };
	Potion *pPotion = new Potion();
	const int iRareChance = min( 5 + 3 * iDepth, 30 );   // percent
	if (::rand() % 100 < iRareChance) pPotion->SetType( s_iRare[::rand() % _countof( s_iRare )] );
	else pPotion->SetType( s_iCommon[::rand() % _countof( s_iCommon )] );
	return pPotion;
}

// The monsters by the depth they start at: vermin and the dead first, hounds and golems lower down.
Player *MakeMonster( int iDepth )
{
	const int iKinds = (iDepth >= 5) ? 16 : (iDepth >= 3) ? 11 : 6;
	switch (::rand() % iKinds) {
	case 0: return new GiantRat();
	case 1: return new GiantRatGrey();
	case 2: return new Snake();
	case 3: return new BlackSpider();
	case 4: return new SlimeGreen();
	case 5: return new Skeleton();
	case 6: return new Scorpion();
	case 7: return new WatchSpider();
	case 8: return new Chomper();
	case 9: return new Mummy();
	case 10: return new DarkHound();
	case 11: return new GolemStone();
	case 12: return new SnakeHuge();
	case 13: return new FireHound();
	case 14: return new ClearHound();
	default: return new Ug();
	}
}

CString GuardVar( int iDepth )
{
	CString sz;
	sz.Format( "RemasterGuard%d", iDepth );
	return sz;
}

Player *MakeGuardian( int iDepth, int iParty, int iGroup )
{
	Player *pGuard;
	switch ((iDepth / GUARDIAN_EVERY - 1) % 4) {
	case 0: pGuard = new GolemStone(); break;
	case 1: pGuard = new SnakeHuge(); break;
	case 2: pGuard = new FireHound(); break;
	default: pGuard = new Ug(); break;
	}
	const int iSpeed = pGuard->m_iBaseSpeed;
	pGuard->SetLevel( iParty + 1 + iDepth / GUARDIAN_EVERY );
	pGuard->CalculateLevels();
	pGuard->m_iCurrentSpeed = pGuard->m_iBaseSpeed = iSpeed;
	pGuard->m_iHPRem = pGuard->m_iHPTot = pGuard->m_iHPTot * 3;
	pGuard->special_name = CString( "Guardian of the Depths" );
	pGuard->m_iAlertedAction = Player::ATTACK;
	pGuard->m_bRandomEncounter = 1;
	pGuard->m_iInGroup = iGroup;
	pGuard->m_iPlayerNum = GUARDIAN_NUM - iDepth / GUARDIAN_EVERY;
	return pGuard;
}

MagicProperties *NewMagic( Object *pItem )
{
	pItem->m_iMagicProp = 1;
	if (pItem->m_pMagicProp == NULL) pItem->m_pMagicProp = new MagicProperties();
	return pItem->m_pMagicProp;
}

// what the guardian of a level keeps: on the first win at levels 5, 10, 15 and 20 a thing of its own
void GuardianTreasure( CObList &items, int iDepth, bool bFirst )
{
	const int iGuard = iDepth / GUARDIAN_EVERY;
	if (bFirst && iGuard == 1) {
		Amulet *pAmulet = new Amulet( Amulet::NECKLACE );
		pAmulet->m_iModified = 1;
		pAmulet->special_name = CString( "Amulet of the Depths" );
		pAmulet->m_iDamageAbsorption = 6;
		pAmulet->m_iValue = 1500;
		MagicProperties *m = NewMagic( pAmulet );
		m->m_iMagicProt = 25;
		m->m_iFireProt = m->m_iColdProt = 30;
		items.AddTail( pAmulet );
	} else if (bFirst && iGuard == 2) {
		Spear *pSpear = new Spear();  // never in the original game
		pSpear->special_name = CString( "Spear of the Depths" );
		pSpear->m_iDamBase = 9;
		pSpear->m_iDamRange = 18;
		pSpear->m_iToHit = 10;
		pSpear->m_iValue = 2000;
		NewMagic( pSpear )->m_iColdDamage = 50;
		items.AddTail( pSpear );
	} else if (bFirst && iGuard == 3) {
		Scythe *pScythe = new Scythe();  // never in the original game
		pScythe->special_name = CString( "Reaper of the Depths" );
		pScythe->m_iDamBase = 12;
		pScythe->m_iDamRange = 20;
		pScythe->m_iValue = 3000;
		MagicProperties *m = NewMagic( pScythe );
		m->m_iFireDamage = 60;
		m->m_iStr = 5;
		items.AddTail( pScythe );
	} else if (bFirst && iGuard == 4) {
		Ring *pRing = new Ring( Ring::RING );
		pRing->m_iModified = 1;
		pRing->special_name = CString( "Ring of the Depths" );
		pRing->m_iDamageAbsorption = 8;
		pRing->m_iValue = 4000;
		MagicProperties *m = NewMagic( pRing );
		m->m_iRegeneration = 10;
		m->m_iMagicProt = 30;
		items.AddTail( pRing );
	}
	Money *pGold = new Money();
	pGold->m_iBulkNum = 60 * iDepth + ::rand() % (40 * iDepth + 1);
	items.AddTail( pGold );
	static const int s_iRare[] = { Potion::ELIXIR_STR, Potion::ELIXIR_DEX, Potion::ELIXIR_INT, Potion::ELIXIR_POWER };
	for (int n = 0; n < 2; n++) {
		Potion *pPotion = new Potion();
		pPotion->SetType( s_iRare[::rand() % _countof( s_iRare )] );
		items.AddTail( pPotion );
	}
}

}  // namespace

// Called by CMainFrame::ChangeWorld between saving the world left and opening the new one: going
// to the Depths writes a new level and puts the party on its stair up.
void RemasterDepthsPrepare( CMainFrame *pMainFrame, const CString &szFrom, const CString &szTo, CPoint &ptCell )
{
	s_iArrived = 0;
	if (szTo.CompareNoCase( DEPTHS_WORLD ) != 0) return;
	char szStart[8];  // test aid: HOMELAND_DEPTHSTART=<n>, the first level down is the n-th
	const int iStart = GetEnvironmentVariableA( "HOMELAND_DEPTHSTART", szStart, sizeof(szStart) ) ? max( 1, atoi( szStart ) ) : 1;
	const int iDepth = (szFrom.CompareNoCase( DEPTHS_WORLD ) == 0) ? pMainFrame->GetScriptVar( "RemasterDepth" ) + 1 : iStart;
	pMainFrame->SetScriptVar( "RemasterDepth", iDepth );
	if (iDepth > pMainFrame->GetScriptVar( "RemasterDepthMax" )) pMainFrame->SetScriptVar( "RemasterDepthMax", iDepth );

	char szSeed[16];  // test aid: HOMELAND_DEPTHSEED=<n>, the same level every time
	::srand( GetEnvironmentVariableA( "HOMELAND_DEPTHSEED", szSeed, sizeof(szSeed) ) ? (unsigned) atoi( szSeed )
		: GetTickCount() );  // not the level of the last run when the game has just started
	const CString szDir = pMainFrame->base_dir + pMainFrame->temp_dir;
	Dungeon *pDungeon = new Dungeon( DEPTH_W, DEPTH_H );
	Dungeon &d = *pDungeon;
	WriteBitmap( szDir + DEPTHS_BITMAP, d );

	Land *pLand = new Land();
	CPoint ptArrive( -1, -1 );
	CArray<CPoint, CPoint> rooms;
	for (int j = 1; j < d.cur_hgt; j++) {
		for (int i = 1; i < d.cur_wid; i++) {
			// the walls, as the developers' tool made them
			const short ftyp = (short) d.cave[i][j].ftyp;
			const bool bClear = IsClear( ftyp );
			const bool bClearXm = IsClear( (short) d.cave[i - 1][j].ftyp );
			const bool bClearYm = IsClear( (short) d.cave[i][j - 1].ftyp );
			const bool bClearXYm = IsClear( (short) d.cave[i - 1][j - 1].ftyp );
			if (bClearXm != bClear) AddWall( pLand, new SideWallBrick(), CPoint( i, j ) );
			if (bClearYm != bClear) AddWall( pLand, new FrontWallBrick(), CPoint( i, j ) );
			if (bClearXm != bClear || bClearYm != bClear || bClearXYm != bClear)
				AddWall( pLand, new PegBrick(), CPoint( i, j ) );
			if (IsDoor( ftyp )) {
				if (d.cave[i - 1][j].fdat & CAVE_ROOM) AddWall( pLand, new SideDoorBrick(), CPoint( i, j ) );
				if (d.cave[i][j - 1].fdat & CAVE_ROOM) AddWall( pLand, new FrontDoorBrick(), CPoint( i, j ) );
				if (i + 1 < d.cur_wid && (d.cave[i + 1][j].fdat & CAVE_ROOM))
					AddWall( pLand, new SideDoorBrick(), CPoint( i + 1, j ) );
				if (j + 1 < d.cur_hgt && (d.cave[i][j + 1].fdat & CAVE_ROOM))
					AddWall( pLand, new FrontDoorBrick(), CPoint( i, j + 1 ) );
			}

			// the stairs: up to the Catacombs, down to a new level
			if (ftyp == 0x06 || ftyp == 0x07) {
				Stairs *pStairs = new Stairs();
				if (ftyp == 0x06) {
					pStairs->m_iUp = 1;
					pStairs->SetWorldName( GATE_WORLD );
					pStairs->m_ptPos = CPoint( GATE_X / CELLX, GATE_Y / CELLY );
					if (ptArrive.x < 0) ptArrive = CPoint( i, j );
				} else {
					pStairs->SetWorldName( DEPTHS_WORLD );
				}
				pLand->part.AddHead( new ObjectHolder( CellMiddle( i, j ), pStairs ) );
			}
			if (RoomInside( d, i, j )) rooms.Add( CPoint( i, j ) );
		}
	}
	if (ptArrive.x < 0) {  // never seen: the generator always makes one or two
		for (int k = 0; k < rooms.GetSize() && ptArrive.x < 0; k++) ptArrive = rooms[k];
	}

	// chests and monsters in the rooms, the monsters away from the stair the party comes down by.
	// The monsters are written in the land, as the game saves the random encounters it meets: a map
	// in memory holds only the cells around the party. Each joins the encounter group its m_iInGroup
	// names (Member::Serialize), with a number below those the game gives out (-1 to -1000).
	const int iChests = 2 + iDepth / 2, iGroups = 4 + iDepth;
	const int iParty = pMainFrame->traveller != NULL ? (int) pMainFrame->traveller->GetLevel() : 1;
	static const CPoint s_Offsets[] = { CPoint( 0, 0 ), CPoint( CELLX, 0 ), CPoint( 0, CELLY ), CPoint( -CELLX, 0 ) };

	// the guardian, in the room farthest from the stair, its chest beside it
	if (iDepth % GUARDIAN_EVERY == 0 && rooms.GetSize() > 0) {
		int iFar = 0;
		for (int n = 1; n < rooms.GetSize(); n++)
			if (abs( rooms[n].x - ptArrive.x ) + abs( rooms[n].y - ptArrive.y )
				> abs( rooms[iFar].x - ptArrive.x ) + abs( rooms[iFar].y - ptArrive.y )) iFar = n;
		const CPoint pt = rooms[iFar];
		CPoint ptChest = pt;  // a room cell next to it
		for (int n = 0; n < rooms.GetSize() && ptChest == pt; n++)
			if (abs( rooms[n].x - pt.x ) + abs( rooms[n].y - pt.y ) == 1) ptChest = rooms[n];
		for (int n = (int) rooms.GetSize() - 1; n >= 0; n--)
			if (abs( rooms[n].x - pt.x ) <= 2 && abs( rooms[n].y - pt.y ) <= 2) rooms.RemoveAt( n );
		Player *pGuard = MakeGuardian( iDepth, iParty, -2 - iGroups );
		pGuard->pos = CellMiddle( pt.x, pt.y );
		pLand->part.AddHead( new ObjectHolder( pGuard->pos, pGuard ) );
		if (ptChest != pt) {
			Chest *pChest = new Chest();
			CObList items;
			GuardianTreasure( items, iDepth, pMainFrame->GetScriptVar( GuardVar( iDepth ) ) == 0 );
			while (!items.IsEmpty()) pChest->m_pBag->AddItem( (Object *) items.RemoveHead() );
			pLand->part.AddHead( new ObjectHolder( CellMiddle( ptChest.x, ptChest.y ), pChest ) );
		}
	}
	int iMonster = 0;
	for (int k = 0; k < iChests + iGroups && rooms.GetSize() > 0; k++) {
		const CPoint pt = rooms[::rand() % rooms.GetSize()];
		for (int n = (int) rooms.GetSize() - 1; n >= 0; n--)  // the cell and those around it
			if (abs( rooms[n].x - pt.x ) <= 1 && abs( rooms[n].y - pt.y ) <= 1) rooms.RemoveAt( n );
		if (abs( pt.x - ptArrive.x ) + abs( pt.y - ptArrive.y ) < 8) { k--; continue; }
		const CPoint3D ptAt = CellMiddle( pt.x, pt.y );
		if (k < iChests) {
			Chest *pChest = new Chest();
			const int iItems = 1 + ::rand() % 3;
			for (int n = 0; n <= iItems; n++) pChest->m_pBag->AddItem( MakeLoot( iDepth, n ) );
			if (k == 0) pChest->m_pBag->AddItem( new Torch() );  // the Depths are dark
			pLand->part.AddHead( new ObjectHolder( ptAt, pChest ) );
			continue;
		}
		const int iCount = 1 + ::rand() % min( 2 + iDepth / 3, 4 );
		for (int n = 0; n < iCount; n++) {
			Player *pMonster = MakeMonster( iDepth );
			const int iSpeed = pMonster->m_iBaseSpeed;  // SetLevel puts every speed to 130
			pMonster->SetLevel( max( 1, iParty - 2 + (iDepth - 1) / 2 + ::rand() % 3 ) );
			pMonster->CalculateLevels();                // and leaves the hit points as they were
			pMonster->m_iCurrentSpeed = pMonster->m_iBaseSpeed = iSpeed;
			pMonster->m_iHPRem = pMonster->m_iHPTot;
			pMonster->m_iAlertedAction = Player::ATTACK;
			pMonster->m_bRandomEncounter = 1;
			pMonster->m_iInGroup = -2 - (k - iChests);
			pMonster->m_iPlayerNum = -1001 - iMonster++;
			pMonster->pos = CPoint3D( ptAt.x + s_Offsets[n].x, ptAt.y + s_Offsets[n].y, 0 );
			pLand->part.AddHead( new ObjectHolder( pMonster->pos, pMonster ) );
		}
	}

	pLand->special_name = DEPTHS_LAND;
	pLand->image_type = MapCell::BRICK;
	pLand->pTopLeft = CPoint( 0, 0 );
	pLand->BoundingBox = CRect( 0, 0, d.cur_wid, d.cur_hgt );
	pLand->filename = CString( "..\\" ) + pMainFrame->temp_dir + DEPTHS_BITMAP;
	pLand->use_bitmap = 1;
	pLand->m_iSongCombat = pLand->m_iSongExploring = 8;   // the Catacombs' music and air
	pLand->m_iLightSource = MapMaster::LEVEL;
	pLand->m_iLightLevel = 0;
	pLand->m_iLandType = Land::TOMB;
	WriteLand( szDir + DEPTHS_LAND + ".lnd", pLand );
	pLand->m_iLandType = Land::NONE;  // ~Land would drop the tomb sounds the Catacombs still play
	delete pLand;

	Land *pBase = new Land();
	pBase->special_name = DEPTHS_BASE;
	pBase->image_type = MapCell::CAVE;
	pBase->BoundingBox = CRect( 0, 0, d.cur_wid, d.cur_hgt );
	pBase->m_iSongCombat = pBase->m_iSongExploring = 8;
	pBase->m_iLightSource = MapMaster::LEVEL;
	pBase->m_iLightLevel = 0;
	pBase->m_iLandType = Land::TOMB;
	WriteLand( szDir + DEPTHS_BASE + ".lnd", pBase );
	pBase->m_iLandType = Land::NONE;
	delete pBase;

	WriteWorld( szDir + DEPTHS_WORLD, DEPTHS_LAND, DEPTHS_BASE );
	delete pDungeon;
	ptCell = ptArrive;
	s_iArrived = iDepth;
}

// Called by CMainFrame::ChangeWorld once the new world is loaded: where the party is.
void RemasterDepthsArrived( CMainFrame *pMainFrame )
{
	if (s_iArrived == 0) return;
	CString sz;
	if (s_iArrived % GUARDIAN_EVERY == 0 && pMainFrame->GetScriptVar( GuardVar( s_iArrived ) ) == 0)
		sz.Format( "The Depths, level %d. A guardian holds this level.", s_iArrived );
	else
		sz.Format( "The Depths, level %d.", s_iArrived );
	DisplayInfoText( sz );
	s_iArrived = 0;
}

// Called by Player::Dead: a guardian of the Depths has fallen.
void RemasterDepthsDied( Player *pPlayer )
{
	if (!pPlayer->m_bRandomEncounter || pPlayer->m_iPlayerNum > GUARDIAN_NUM - 1 || pPlayer->m_iPlayerNum < GUARDIAN_NUM - 999) return;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL || pMainFrame->open_file.CompareNoCase( DEPTHS_WORLD ) != 0) return;
	const int iDepth = (GUARDIAN_NUM - pPlayer->m_iPlayerNum) * GUARDIAN_EVERY;
	if (pMainFrame->GetScriptVar( GuardVar( iDepth ) ) != 0) return;
	pMainFrame->SetScriptVar( GuardVar( iDepth ), 1 );
	DisplayInfoText( "The guardian of the Depths has fallen." );
}

// test aid: HOMELAND_KILLGUARDIAN=1 strikes the guardian in memory down, as a blow would
void KillGuardian( CMainFrame *pMainFrame )
{
	if (pMainFrame->open_file.CompareNoCase( DEPTHS_WORLD ) != 0 || !GetEnvironmentVariableA( "HOMELAND_KILLGUARDIAN", NULL, 0 )) return;
	for (POSITION pos = pMainFrame->RandomEncounters->member.GetHeadPosition(); pos != NULL; ) {
		Member *pMem = (Member *) pMainFrame->RandomEncounters->member.GetNext( pos );
		if (pMem->Type() != GROUP) continue;
		Group *pGroup = (Group *) pMem;
		for (POSITION p2 = pGroup->member.GetHeadPosition(); p2 != NULL; ) {
			Member *pM = (Member *) pGroup->member.GetNext( p2 );
			if (pM->Type() != PLAYER) continue;
			Player *p = (Player *) pM;
			if (p->m_iPlayerNum <= GUARDIAN_NUM - 1 && p->living) {
				p->Hit( p->m_iHPRem );
				return;
			}
		}
	}
}

// Called from CMainFrame::Update: the stair down, made in the Catacombs the first time they are in
// memory.
void PlaceDepthsGate( CMainFrame *pMainFrame )
{
	static DWORD s_dwNext = 0;
	const DWORD dwNow = GetTickCount();
	if ((LONG) (dwNow - s_dwNext) < 0) return;
	s_dwNext = dwNow + 2000;
	if (pMainFrame->traveller == NULL || pMainFrame->m_bMajorLoad || pMainFrame->m_bMajorSave) return;
	KillGuardian( pMainFrame );
	static bool s_bGiven = false;  // test aid: HOMELAND_GIVEREWARDS=1, the four guardians' things in the pack
	static DWORD s_dwFirst = dwNow;  // (once the new game has settled)
	if (!s_bGiven && dwNow - s_dwFirst > 20000 && GetEnvironmentVariableA( "HOMELAND_GIVEREWARDS", NULL, 0 )) {
		s_bGiven = true;
		for (int iDepth = GUARDIAN_EVERY; iDepth <= 4 * GUARDIAN_EVERY; iDepth += GUARDIAN_EVERY) {
			CObList items;
			GuardianTreasure( items, iDepth, true );
			while (!items.IsEmpty()) {
				Object *pItem = (Object *) items.RemoveHead();
				if (pItem->IsKindOf( RUNTIME_CLASS( Useable ) )) pMainFrame->traveller->AddItem( pItem );
				else delete pItem;
			}
		}
		if (pMainFrame->m_pInventory != NULL) pMainFrame->m_pInventory->SetPlayer( pMainFrame->traveller, 1 );
	}
	if (pMainFrame->GetScriptVar( GATE_VAR ) != 0 || pMainFrame->open_file.CompareNoCase( GATE_WORLD ) != 0) return;
	MapMaster *pMap = pMainFrame->map_master;
	CPoint ptRel;
	if (pMap == NULL || !pMap->RelativeCell( ptRel, CPoint( GATE_X / CELLX, GATE_Y / CELLY ) )) return;

	Stairs *pStairs = new Stairs();
	pStairs->SetWorldName( DEPTHS_WORLD );
	CPoint3D ptInsert( GATE_X, GATE_Y, 0 );
	ObjectHolder *pHolder = new ObjectHolder( ptInsert, pStairs );
	CObList Ignore;
	if (!pMap->Insert( ptInsert, pHolder, Ignore )) {
		delete pHolder;
		delete pStairs;
		return;
	}
	pMainFrame->SetScriptVar( GATE_VAR, 1 );
}
