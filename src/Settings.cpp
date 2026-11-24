// Settings.cpp : see Settings.h

#include "stdafx.h"
#include "Settings.h"

static const char SETTINGS_KEY[] = "SOFTWARE\\DragonLore\\Homeland";

// Copies the values (the installer's key has no subkeys) of src into dest.
// RegCopyTree is not used: it fails with ERROR_ACCESS_DENIED on the read-only HKLM key.
static void CopyValues( HKEY src, HKEY dest )
{
	char name[256];
	BYTE data[4096];
	for (DWORD i = 0; ; i++) {
		DWORD nameLen = sizeof(name), dataLen = sizeof(data), type;
		LONG rc = RegEnumValue( src, i, name, &nameLen, NULL, &type, data, &dataLen );
		if (rc == ERROR_NO_MORE_ITEMS) break;
		if (rc == ERROR_SUCCESS) RegSetValueEx( dest, name, 0, type, data, dataLen );
	}
}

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
			CopyValues( hkeyInstall, hkey );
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
