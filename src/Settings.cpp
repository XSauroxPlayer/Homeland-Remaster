// Settings.cpp : see Settings.h

#include "stdafx.h"
#include "Settings.h"

static const char SETTINGS_KEY[] = "SOFTWARE\\DragonLore\\Homeland";

HKEY OpenSettingsKey()
{
	HKEY hkey = NULL;
	DWORD disposition = 0;
	if (RegCreateKeyEx( HKEY_CURRENT_USER, SETTINGS_KEY, 0, NULL, 0,
			KEY_READ | KEY_WRITE, NULL, &hkey, &disposition ) != ERROR_SUCCESS)
		return NULL;

	if (disposition == REG_CREATED_NEW_KEY) {
		HKEY hkeyInstall;
		if (RegOpenKeyEx( HKEY_LOCAL_MACHINE, SETTINGS_KEY, 0, KEY_READ, &hkeyInstall ) == ERROR_SUCCESS) {
			RegCopyTree( hkeyInstall, NULL, hkey );
			RegCloseKey( hkeyInstall );
		}
	}
	return hkey;
}

CString GetGameDir()
{
	char path[MAX_PATH];
	DWORD len = GetModuleFileName( NULL, path, MAX_PATH );
	CString dir( path, len );
	return dir.Left( dir.ReverseFind( '\\' ) + 1 );
}
