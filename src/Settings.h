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
// ScreenScale (0 = automatic), HDCharacters, Language (en, it; auto or missing =
// Italian on an Italian Windows, else English; the launcher writes it), AutoSave
// (1: save into the AutoSave slot after each change of map). A missing
// key has the value the original installer wrote, or 0. HOMELAND_INI=<path>
// (tests) names another file.

#pragma once

int GetSetting( const char *name );
void SetSetting( const char *name, int iValue );
CString GetSettingString( const char *name );

// Folder of Homeland.exe, with a trailing backslash.
CString GetGameDir();

// The language of the texts: "en" or "it".
const CString &GetLanguage();
// A game file in the chosen language: <game dir>\Lang\<language>\<the path below
// the game dir, or the file name> if that exists, else the path itself. Lang\en
// holds original files with their mistakes mended (tools/lang.py FIXES).
CString LangFile( const CString &szPath );
