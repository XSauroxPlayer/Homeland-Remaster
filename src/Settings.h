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
// (1: save into the AutoSave slot after each change of map), FastSpeed (2-4: the
// speed of the V key's fast game), Difficulty (0 easy, 1 normal, 2 hard: the
// launcher writes it; Combat.cpp), FrameRate (frames a second at most, default 60:
// FrameClock.h). A missing
// key has the value the original installer wrote, or 0. HOMELAND_INI=<path>
// (tests) names another file.

#pragma once

int GetSetting( const char *name );
void SetSetting( const char *name, int iValue );
CString GetSettingString( const char *name );

// FrameRate, 16 to 240.
int GetFrameRate();

// Folder of Homeland.exe, with a trailing backslash.
CString GetGameDir();

// The language of the texts: "en" or "it".
const CString &GetLanguage();
// A game file in the chosen language: <game dir>\Lang\<language>\<the path below
// the game dir, or the file name> if that exists, else the path itself. Lang\en
// holds original files with their mistakes mended (tools/lang.py FIXES).
CString LangFile( const CString &szPath );

// Keys: section [Keys] of the ini, "<action>=<key>" (a letter or digit, Space, Enter,
// Tab, F1..F12), moves an action of the game to another key; the old key then does
// nothing, unless another action takes it. Actions and their keys: Equipment Q,
// Items I, Spells C, Water W, Earth E, Air A, Fire F, Status S, Skills K, Target X,
// Pause Space, Formation Enter, NextTarget Tab, QuickSave F5, Speed V, Talk T,
// Journal J, Map M.
// The key OnKeyDown should handle for a pressed one (vk): its action's original key,
// or 0 for none.
UINT RemapKey( UINT vk );
