// D3DPresent.h : shows SoftDraw's frames with Direct3D 11.
//
// The GPU stretches each frame to the window with a "sharp bilinear" filter:
// logical pixels stay crisp and only their edges are blended when the window
// is not a whole number of times larger. Without a usable Direct3D 11 device
// (or with HOMELAND_PRESENT=gdi in the environment) Show returns false and
// SoftDraw presents with GDI instead.

#pragma once

namespace D3DPresent {

// Shows w x h pixels of a frame (bpp 16 = RGB565, 32 = XRGB; lPitch bytes per
// row) in rcView of hWnd's client area, the rest black, and waits for the
// display. False when Direct3D 11 can't be used; it is not tried again.
// Call it from one thread only.
bool Show( HWND hWnd, const void *pBits, LONG lPitch, DWORD w, DWORD h, DWORD bpp, const RECT &rcView );

// Releases the device; call it from the thread that calls Show.
void Shutdown();

}
