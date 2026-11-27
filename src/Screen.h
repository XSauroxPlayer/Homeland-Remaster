// Screen.h : size of the logical screen the game draws in.
//
// The game was written for 640x480. The remaster draws the game itself on a
// larger logical screen: the map view grows and the HUD keeps to the edges.
// Menus and other full-page screens stay 640x480 and are shown centred (see
// SoftDrawSetView).
//
// The player picks a resolution and a scale in Options; the logical screen is
// the resolution divided by the scale, so the scale sets how big the HUD and
// the map look. The picture is then stretched to the monitor, keeping its shape.

#pragma once

extern int g_iScreenW, g_iScreenH;

// Limits of the logical screen. The map keeps 51x48 cells around the party in
// memory, enough for a 2048x1536 view.
const int SCREEN_MIN_W = 640, SCREEN_MIN_H = 480;
const int SCREEN_MAX_W = 2048, SCREEN_MAX_H = 1536;

// A resolution and the whole scale its logical screen is drawn at.
struct ScreenMode {
	int iWidth, iHeight, iScale;
};

// Sets g_iScreenW and g_iScreenH at start-up, before the map or the display
// are created, from the mode saved in the registry. Without one: the monitor's
// resolution at the largest scale that leaves at least 640x480, so every
// logical pixel covers the same number of real ones. HOMELAND_SCREEN=<w>x<h>
// in the environment forces a logical size (the mode is then w x h at 1x);
// HOMELAND_SCREEN=<w>x<h>x<scale> forces the scale too.
void InitScreenSize();

// The mode in use.
ScreenMode GetScreenMode();

// The logical screen of a mode (even sizes keep the map view centred on whole
// pixels). False when it falls outside the limits or the monitor.
bool ScreenModeSize( const ScreenMode &mode, int &w, int &h );

// The mode in use moved by iResStep resolutions (smallest first: common sizes
// and the monitor's own) and iScaleStep scales. A new resolution keeps the
// scale when it fits, else takes the largest one that does. Steps past either
// end leave the mode as it is.
ScreenMode StepScreenMode( int iResStep, int iScaleStep );

// Makes mode the one in use and saves it in the registry. It does not change
// g_iScreenW and g_iScreenH: CMainFrame::SetScreenSize does that.
void SetScreenMode( const ScreenMode &mode );

// HD characters (Options): drawn from the remaster's HD pictures (see
// SoftDrawSetHD) when the scale is 2x or more, where each logical pixel has
// 2x2 real ones to show them. On unless the player turned it off; saved in the
// registry.
bool GetHDCharacters();
void SetHDCharacters( bool bOn );

// How far the HUD's right and bottom parts move from their 640x480 places.
inline int ScreenDX() { return g_iScreenW - 640; }
inline int ScreenDY() { return g_iScreenH - 480; }

// How far a window laid out for 640x480 over the middle of the screen (the
// game's dialogs over the map) moves, to stay in the middle.
inline int OverlayDX() { return ScreenDX() / 2; }
inline int OverlayDY() { return ScreenDY() / 2; }
