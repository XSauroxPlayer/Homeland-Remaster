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

// The size of the part of the primary shown now (see SoftDrawSetView), for
// windows that centre themselves on it.
SIZE SoftDrawGetView();

// Changes the display mode's size while the game runs: the primary surface
// and its back buffer become w x h and black. False when out of memory (the
// mode is then unchanged).
bool SoftDrawSetMode( int w, int h );
