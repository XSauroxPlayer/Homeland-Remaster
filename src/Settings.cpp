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

CString GetGameDir()
{
	char path[MAX_PATH];
	DWORD len = GetModuleFileName( NULL, path, MAX_PATH );
	CString dir( path, len );
	return dir.Left( dir.ReverseFind( '\\' ) + 1 );
}
