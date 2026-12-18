// SoftDraw.h : software replacement for the parts of DirectDraw the game uses.
//
// Surfaces live in system memory; the "display mode" is only the size and
// depth of the logical screen. A presenter thread scales the primary surface
// into the game window at the monitor's native resolution, so the display mode
// of the monitor never changes.

#pragma once

#include <ddraw.h>

// Drop-in for ::DirectDrawCreate( NULL, ppDD, NULL ).
HRESULT SoftDrawCreate( LPDIRECTDRAW *ppDD );

// Shows only the w x h top-left part of the primary surface (and keeps the
// cursor inside it). The game asks for the whole logical screen while it is
// playing and for 640x480 elsewhere. Whatever is asked, while a full-page
// window of the game (menu, load, save, setup...) is visible only its
// 640x480 corner is shown.
void SoftDrawSetView( int w, int h );

// The world editor's layout (remaster, F12 with Editor=1 in Homeland.ini):
// the logical screen is shown 1:1 at the top left of the game window, the
// rest black, and the cursor is not kept inside it, so it reaches the
// editor's own windows beside the map.
void SoftDrawSetEditor( bool bOn );

// The size of the part of the primary shown now (see SoftDrawSetView), for
// windows that centre themselves on it.
SIZE SoftDrawGetView();

// HD: while on, every picture drawn on the screen is also kept at twice the
// logical size, and that is what is shown. Surfaces with an HD picture
// (SoftDrawSetHiSource) are drawn from it there, so they look sharper than
// their pixels; the game's own effects on them (colours, darkness, freezing...)
// carry over. Turning it on or off drops every twice-size copy.
void SoftDrawSetHD( bool bOn );

// The HD picture of a surface: the part at (x, y) of the RGBA picture file
// szFile (PNG), twice the surface's size, lit as Image::DirectDrawInit lit the
// surface (iLight, 64 = full) and transparent where its alpha is below half.
// Loaded when first needed; NULL removes it.
void SoftDrawSetHiSource( LPDIRECTDRAWSURFACE2 pSurf, const char *szFile, int x, int y, int iLight );

// Changes the display mode's size while the game runs: the primary surface
// and its back buffer become w x h and black. False when out of memory (the
// mode is then unchanged).
bool SoftDrawSetMode( int w, int h );

// For HOMELAND_PERF: one tick of the game's clock (CMainFrame::OnTimer) began at
// llStart (QueryPerformanceCounter) and ends now.
void SoftDrawPerfTick( LONGLONG llStart );
