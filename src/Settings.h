// Settings.h : where the game keeps its settings and finds its files
//
// The original opened HKLM\SOFTWARE\DragonLore\Homeland with KEY_ALL_ACCESS and
// took the game folder from its "Path" value. On current Windows that only works
// through UAC registry virtualization, which applies to executables without a
// manifest. This port reads and writes a per-user copy of the key instead and
// always runs from the folder that holds the executable.

#pragma once

// Opens HKCU\Software\DragonLore\Homeland for reading and writing. On first use the
// key is seeded with the installer's values from HKLM. Close it with RegCloseKey.
// Returns NULL on failure; the registry functions then fail and the game keeps its
// defaults, as it did before.
HKEY OpenSettingsKey();

// Folder of Homeland.exe, with a trailing backslash.
CString GetGameDir();
