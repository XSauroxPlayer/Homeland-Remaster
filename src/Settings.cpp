// Settings.cpp : see Settings.h

#include "stdafx.h"
#include "Settings.h"

static const char SECTION[] = "Homeland";

// The values the original installer wrote, and ours that are not 0.
static const struct { const char *name; int iValue; } s_Defaults[] = {
	{ "Windows", 0 },  // EXCLUSIVE: full screen
	{ "Sound", 10 },
	{ "Midi", 15 },
	{ "HDCharacters", 1 },
	{ "AutoSave", 1 },  // save after each change of map
	{ "FastSpeed", 2 },  // the V key's game speed, 2 to 4
	{ "Difficulty", 1 },  // 0 easy, 1 normal, 2 hard (Combat.cpp)
	{ "FrameRate", 60 },  // ticks of the game's clock a second, at most (FrameClock.h)
};

static CString IniPath()
{
	char path[MAX_PATH];
	DWORD n = ::GetEnvironmentVariableA( "HOMELAND_INI", path, MAX_PATH );
	if (n != 0 && n < MAX_PATH) return path;
	return GetGameDir() + "Homeland.ini";
}

int GetSetting( const char *name )
{
	int iDefault = 0;
	for (const auto &d : s_Defaults)
		if (_stricmp( d.name, name ) == 0) iDefault = d.iValue;
	return (int) GetPrivateProfileInt( SECTION, name, iDefault, IniPath() );
}

void SetSetting( const char *name, int iValue )
{
	char sz[16];
	sprintf_s( sz, "%d", iValue );
	WritePrivateProfileString( SECTION, name, sz, IniPath() );
}

CString GetSettingString( const char *name )
{
	char sz[MAX_PATH] = "";
	GetPrivateProfileString( SECTION, name, "", sz, sizeof(sz), IniPath() );
	return sz;
}

int GetFrameRate()
{
	return max( 16, min( 240, GetSetting( "FrameRate" ) ) );
}

const CString &GetLanguage()
{
	static CString s_szLang;
	if (s_szLang.IsEmpty()) {
		CString sz = GetSettingString( "Language" );
		sz.MakeLower();
		if (sz != "en" && sz != "it")
			sz = PRIMARYLANGID( GetUserDefaultUILanguage() ) == LANG_ITALIAN ? "it" : "en";
		s_szLang = sz;
	}
	return s_szLang;
}

CString LangFile( const CString &szPath )
{
	const CString szDir = GetGameDir();
	CString szRel = szPath;
	if (szRel.GetLength() > szDir.GetLength() && _strnicmp( szRel, szDir, szDir.GetLength() ) == 0)
		szRel = szRel.Mid( szDir.GetLength() );
	else szRel = szRel.Mid( szRel.ReverseFind( '\\' ) + 1 );
	const CString szLang = szDir + "Lang\\" + GetLanguage() + "\\" + szRel;
	return ::GetFileAttributes( szLang ) != INVALID_FILE_ATTRIBUTES ? szLang : szPath;
}

static UINT KeyFromName( CString sz )
{
	sz.Trim();
	sz.MakeUpper();
	if (sz.GetLength() == 1 && isalnum( (unsigned char) sz[0] )) return (UINT) sz[0];
	if (sz == "SPACE") return VK_SPACE;
	if (sz == "ENTER") return VK_RETURN;
	if (sz == "TAB") return VK_TAB;
	if (sz.GetLength() >= 2 && sz[0] == 'F') {
		int n = atoi( sz.Mid( 1 ) );
		if (n >= 1 && n <= 12) return VK_F1 + n - 1;
	}
	return 0;
}

UINT RemapKey( UINT vk )
{
	static const struct { const char *name; UINT vk; } s_Keys[] = {
		{ "Equipment", 'Q' }, { "Items", 'I' }, { "Spells", 'C' }, { "Water", 'W' },
		{ "Earth", 'E' }, { "Air", 'A' }, { "Fire", 'F' }, { "Status", 'S' },
		{ "Skills", 'K' }, { "Target", 'X' }, { "Pause", VK_SPACE }, { "Formation", VK_RETURN },
		{ "NextTarget", VK_TAB }, { "QuickSave", VK_F5 }, { "Speed", 'V' }, { "Talk", 'T' }, { "Journal", 'J' },
		{ "Map", 'M' },
	};
	static UINT s_Map[256];
	static bool s_bRead = false;
	if (!s_bRead) {
		s_bRead = true;
		for (UINT i = 0; i < 256; i++) s_Map[i] = i;
		const CString szIni = IniPath();
		for (const auto &k : s_Keys) {  // moved keys go dead first...
			char sz[32] = "";
			GetPrivateProfileString( "Keys", k.name, "", sz, sizeof(sz), szIni );
			UINT vkNew = KeyFromName( sz );
			if (vkNew != 0 && vkNew != k.vk) s_Map[k.vk] = 0;
		}
		for (const auto &k : s_Keys) {  // ...then the new ones take their actions
			char sz[32] = "";
			GetPrivateProfileString( "Keys", k.name, "", sz, sizeof(sz), szIni );
			UINT vkNew = KeyFromName( sz );
			if (vkNew != 0 && vkNew != k.vk) s_Map[vkNew] = k.vk;
		}
	}
	return vk < 256 ? s_Map[vk] : vk;
}

CString GetGameDir()
{
	char path[MAX_PATH];
	DWORD len = GetModuleFileName( NULL, path, MAX_PATH );
	CString dir( path, len );
	return dir.Left( dir.ReverseFind( '\\' ) + 1 );
}
