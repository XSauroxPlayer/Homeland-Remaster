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

CString GetGameDir()
{
	char path[MAX_PATH];
	DWORD len = GetModuleFileName( NULL, path, MAX_PATH );
	CString dir( path, len );
	return dir.Left( dir.ReverseFind( '\\' ) + 1 );
}
