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
