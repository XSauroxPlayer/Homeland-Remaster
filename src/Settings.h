// Settings.h : where the game keeps its settings and finds its files
//
// The original kept its settings in HKLM\SOFTWARE\DragonLore\Homeland (written
// by the installer) and took the game folder from its "Path" value. The remaster
// runs from any folder without an installer and leaves the registry alone: the
// settings are in Homeland.ini, section [Homeland], next to the executable, and
// the game folder is the executable's folder.
//
// Keys: Sound, Midi (volumes), Windows (0 = full screen), Build, Demo, SrcDir
// (where the CD files are looked for when missing), ScreenWidth, ScreenHeight,
// ScreenScale (0 = automatic), HDCharacters. A missing key has the value the
// original installer wrote, or 0. HOMELAND_INI=<path> (tests) names another file.

#pragma once

int GetSetting( const char *name );
void SetSetting( const char *name, int iValue );
CString GetSettingString( const char *name );

// Folder of Homeland.exe, with a trailing backslash.
CString GetGameDir();
