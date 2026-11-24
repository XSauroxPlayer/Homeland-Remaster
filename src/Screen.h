// Screen.h : size of the logical screen the game draws in.
//
// The game was written for 640x480. The remaster draws the game itself on a
// larger logical screen that matches the monitor's shape: the map view grows
// and the HUD keeps to the edges. Menus and other full-page screens stay
// 640x480 and are shown centred (see SoftDrawSetView).

#pragma once

extern int g_iScreenW, g_iScreenH;

// Sets g_iScreenW and g_iScreenH: the monitor divided by the largest whole
// scale that still leaves at least 640x480, so every logical pixel covers the
// same number of real ones. HOMELAND_SCREEN=<w>x<h> in the environment forces
// a size. Call once at start-up, before the map or the display are created.
void InitScreenSize();

// How far the HUD's right and bottom parts move from their 640x480 places.
inline int ScreenDX() { return g_iScreenW - 640; }
inline int ScreenDY() { return g_iScreenH - 480; }

// How far a window laid out for 640x480 over the middle of the screen (the
// game's dialogs over the map) moves, to stay in the middle.
inline int OverlayDX() { return ScreenDX() / 2; }
inline int OverlayDY() { return ScreenDY() / 2; }
