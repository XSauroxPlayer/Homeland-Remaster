// RemasterSaves.cpp : where and when a game was saved, under its description (remaster).
//
// A slot's description was only what the player typed (or "QuickSave"). Now a second line tells
// the place and the date: "<typed text>\n<place>, <date and time>". The save window edits only the
// first line; the load window shows both.

#include "stdafx.h"
#include "Homeland.h"
#include "MainFrm.h"
#include "Globals.h"
#include "Map.h"
#include "Land.h"
#include "Settings.h"
#include "Translate.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

namespace {

// Places by world file, or in World.hld by land file (the smallest land around the party wins);
// the names are the journal's chapters where there is one.
const struct { const char *szFile, *szPlace; } s_Places[] = {
	{ "AFOL", "Melcor's Tower" }, { "afol.lnd", "Melcor's Tower" },
	{ "Library.hld", "The Ruins" },
	{ "Catacomb.hld", "The Catacombs" },
	{ "BuolkaUnderground", "Under Buolkaloch" },
	{ "ChangelingCavern", "The Changeling Cavern" },
	{ "Volcano", "The Volcano" },
	{ "Winds2.hld", "The Isle of Winds" },
	{ "Void.hld", "The Void" },
	{ "Sewer2.hld", "The Sewers" },
	{ "PhylundCrypt.hld", "Phylund's Crypt" },
	{ "Lauriston.lnd", "Lauriston" }, { "Graveyard.lnd", "Lauriston" },
	{ "Harbordale.lnd", "Harbordale" }, { "ThirstyThroat.lnd", "Harbordale" },
	{ "WhiteWaterTown.lnd", "WhiteWater" },
	{ "BuolkalochIsland.lnd", "Buolkaloch" }, { "LandBridge.lnd", "Buolkaloch" }, { "BuolkaTurf.lnd", "Buolkaloch" },
	{ "Mendenes.lnd", "Buolkaloch" }, { "Spindle.lnd", "Buolkaloch" }, { "DothrakiCaves.lnd", "Buolkaloch" },
	{ "IsleofWinds.lnd", "The Isle of Winds" }, { "DragonCaves.lnd", "The Isle of Winds" },
	{ "IsleOfDead.lnd", "The Isle of the Dead" },
	{ "GilgameshForest.lnd", "Gilgamesh Forest" }, { "GilgHut.lnd", "Gilgamesh Forest" },
	{ "Spiders.lnd", "Gilgamesh Forest" }, { "Spiders2.lnd", "Gilgamesh Forest" },
	{ "Tree2.lnd", "Gilgamesh Forest" }, { "Tree3.lnd", "Gilgamesh Forest" },
	{ "MainContinent.lnd", "The mainland" }, { "World.lnd", "At sea" },
};

const char *KnownPlace( const CString &szFile )
{
	for (const auto &p : s_Places) {
		const CString szKey( p.szFile );
		if (szKey.Find( '.' ) >= 0 ? szFile.CompareNoCase( szKey ) == 0
			: szFile.Left( szKey.GetLength() ).CompareNoCase( szKey ) == 0) return p.szPlace;
	}
	return NULL;
}

// "WhiteWaterTown.lnd" -> "White Water Town"
CString Spaced( CString sz )
{
	const int iDot = sz.ReverseFind( '.' );
	if (iDot > 0) sz = sz.Left( iDot );
	CString szOut;
	for (int i = 0; i < sz.GetLength(); i++) {
		if (i > 0 && isupper( (unsigned char) sz[i] ) && islower( (unsigned char) sz[i - 1] )) szOut += ' ';
		szOut += sz[i];
	}
	return szOut;
}

void SmallestLand( LandGraph *pGraph, CPoint ptCell, LandInfo *&pBest )
{
	if (pGraph == NULL) return;
	LandInfo *pInfo = pGraph->land_info;
	if (pInfo != NULL) {
		const CRect &rc = pInfo->BoundingBox;
		if (ptCell.x >= rc.left && ptCell.x < rc.right && ptCell.y >= rc.top && ptCell.y < rc.bottom
			&& (pBest == NULL || rc.Width() * rc.Height() < pBest->BoundingBox.Width() * pBest->BoundingBox.Height()))
			pBest = pInfo;
	}
	for (POSITION pos = pGraph->children.GetHeadPosition(); pos != NULL; )
		SmallestLand( (LandGraph *) pGraph->children.GetNext( pos ), ptCell, pBest );
}

CString PlaceName( CMainFrame *pMainFrame )
{
	const CString &szWorld = pMainFrame->open_file;
	if (szWorld.CompareNoCase( "RemasterDepths.hld" ) == 0) {
		CString sz;
		sz.Format( Tr( "The Depths, level %d" ), pMainFrame->GetScriptVar( "RemasterDepth" ) );
		return sz;
	}
	if (szWorld.CompareNoCase( "World.hld" ) == 0 && pMainFrame->map_master != NULL) {
		LandInfo *pBest = NULL;
		SmallestLand( pMainFrame->map_master->land_graph, pMainFrame->map_master->SetCell( pMainFrame->m_ptMap ), pBest );
		if (pBest != NULL) {
			const char *szPlace = KnownPlace( pBest->filename );
			return szPlace != NULL ? Tr( szPlace ) : Spaced( pBest->filename );
		}
	}
	const char *szPlace = KnownPlace( szWorld );
	return szPlace != NULL ? Tr( szPlace ) : Spaced( szWorld );
}

}  // namespace

// The description of a slot saved now: szFirst (what the player typed, or "QuickSave"), then the
// place and the date.
CString RemasterSaveDescription( CMainFrame *pMainFrame, const CString &szFirst )
{
	SYSTEMTIME st;
	GetLocalTime( &st );
	CString szWhen;
	if (GetLanguage() == "en")
		szWhen.Format( "%04d-%02d-%02d %02d:%02d", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute );
	else
		szWhen.Format( "%02d/%02d/%04d %02d:%02d", st.wDay, st.wMonth, st.wYear, st.wHour, st.wMinute );
	CString szFirstLine = szFirst.SpanExcluding( "\r\n" );
	szFirstLine.Trim();
	return szFirstLine + "\n" + PlaceName( pMainFrame ) + ", " + szWhen;
}

// What the save window lets the player edit: the first line.
CString RemasterSaveTypedPart( const CString &szDescription )
{
	return szDescription.SpanExcluding( "\r\n" );
}
