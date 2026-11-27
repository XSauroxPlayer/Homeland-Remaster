// Screen.cpp : see Screen.h

#include "stdafx.h"
#include "Screen.h"
#include "Settings.h"
#include "SoftDraw.h"

#include <algorithm>
#include <vector>

int g_iScreenW = 640, g_iScreenH = 480;

static ScreenMode s_mode = { 640, 480, 1 };
static bool s_bHDCharacters = true;

static void ApplyHD() {
	SoftDrawSetHD( s_bHDCharacters && s_mode.iScale >= 2 );
}

static SIZE MonitorSize() {
	MONITORINFO mi = { sizeof(mi) };
	POINT pt = { 0, 0 };
	::GetMonitorInfo( ::MonitorFromPoint( pt, MONITOR_DEFAULTTOPRIMARY ), &mi );
	SIZE sz = { mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top };
	return sz;
}

bool ScreenModeSize( const ScreenMode &mode, int &w, int &h ) {
	if (mode.iScale < 1) return false;
	w = (mode.iWidth / mode.iScale) & ~1;
	h = (mode.iHeight / mode.iScale) & ~1;
	// the mouse moves over the logical screen in real pixels (see
	// ClipCursorToScreen), so it has to fit on the monitor
	const SIZE mon = MonitorSize();
	return w >= SCREEN_MIN_W && h >= SCREEN_MIN_H && w <= SCREEN_MAX_W && h <= SCREEN_MAX_H
		&& w <= mon.cx && h <= mon.cy;
}

// The largest scale that fits a resolution, 0 if none does.
static int LargestScale( int iWidth, int iHeight ) {
	int w, h;
	for (int s = iWidth / SCREEN_MIN_W; s >= 1; s--) {
		ScreenMode mode = { iWidth, iHeight, s };
		if (ScreenModeSize( mode, w, h )) return s;
	}
	return 0;
}

// The resolutions offered, smallest first.
static std::vector<SIZE> Resolutions() {
	static const SIZE common[] = {
		{ 640, 480 }, { 800, 600 }, { 1024, 768 }, { 1280, 720 }, { 1280, 800 },
		{ 1280, 1024 }, { 1366, 768 }, { 1440, 900 }, { 1600, 900 }, { 1680, 1050 },
		{ 1920, 1080 }, { 1920, 1200 }, { 2560, 1080 }, { 2560, 1440 }, { 2560, 1600 },
		{ 3440, 1440 }, { 3840, 1600 }, { 3840, 2160 },
	};
	std::vector<SIZE> v( std::begin( common ), std::end( common ) );
	v.push_back( MonitorSize() );
	auto less = []( const SIZE &a, const SIZE &b ) { return a.cx != b.cx ? a.cx < b.cx : a.cy < b.cy; };
	std::sort( v.begin(), v.end(), less );
	v.erase( std::unique( v.begin(), v.end(), []( const SIZE &a, const SIZE &b ) {
		return a.cx == b.cx && a.cy == b.cy; } ), v.end() );
	v.erase( std::remove_if( v.begin(), v.end(), []( const SIZE &s ) {
		return LargestScale( s.cx, s.cy ) == 0; } ), v.end() );
	return v;
}

static ScreenMode NativeMode() {
	SIZE sz = MonitorSize();
	ScreenMode mode = { sz.cx, sz.cy, LargestScale( sz.cx, sz.cy ) };
	if (mode.iScale == 0) mode = { 640, 480, 1 };
	return mode;
}

void InitScreenSize() {
	DWORD dw[4] = { 0, 0, 0, 1 };
	static const char *names[4] = { "ScreenWidth", "ScreenHeight", "ScreenScale", "HDCharacters" };
	HKEY hkey = OpenSettingsKey();
	for (int i = 0; i < 4; i++) {
		DWORD dwType = 0, dwSize = sizeof(DWORD), dwValue = 0;
		if (RegQueryValueEx( hkey, names[i], 0, &dwType, (BYTE *) &dwValue, &dwSize ) == ERROR_SUCCESS
			&& dwType == REG_DWORD) dw[i] = dwValue;
		else if (i < 3) dw[i] = 0;
	}
	RegCloseKey( hkey );
	s_bHDCharacters = dw[3] != 0;

	int w = 0, h = 0, s = 1;
	char sz[32];
	DWORD n = ::GetEnvironmentVariableA( "HOMELAND_SCREEN", sz, sizeof(sz) );
	if (n != 0 && n < sizeof(sz) && sscanf_s( sz, "%dx%dx%d", &w, &h, &s ) >= 2) {
		g_iScreenW = min( max( w, SCREEN_MIN_W ), SCREEN_MAX_W ) & ~1;
		g_iScreenH = min( max( h, SCREEN_MIN_H ), SCREEN_MAX_H ) & ~1;
		s_mode = { g_iScreenW * max( s, 1 ), g_iScreenH * max( s, 1 ), max( s, 1 ) };
		ApplyHD();
		return;
	}

	ScreenMode mode = { (int) dw[0], (int) dw[1], (int) dw[2] };
	if (!ScreenModeSize( mode, w, h )) {
		mode.iScale = LargestScale( mode.iWidth, mode.iHeight );
		if (mode.iScale == 0) mode = NativeMode();
		ScreenModeSize( mode, w, h );
	}
	s_mode = mode;
	g_iScreenW = w;
	g_iScreenH = h;
	ApplyHD();
}

ScreenMode GetScreenMode() {
	return s_mode;
}

ScreenMode StepScreenMode( int iResStep, int iScaleStep ) {
	ScreenMode mode = s_mode;
	int w, h;
	if (iResStep != 0) {
		// the next resolution after (or before) the one in use, which may not be listed
		std::vector<SIZE> v = Resolutions();
		const SIZE cur = { mode.iWidth, mode.iHeight };
		auto less = []( const SIZE &a, const SIZE &b ) { return a.cx != b.cx ? a.cx < b.cx : a.cy < b.cy; };
		int i = iResStep > 0
			? (int) (std::upper_bound( v.begin(), v.end(), cur, less ) - v.begin()) + iResStep - 1
			: (int) (std::lower_bound( v.begin(), v.end(), cur, less ) - v.begin()) + iResStep;
		if (i < 0 || i >= (int) v.size()) return s_mode;
		mode.iWidth = v[i].cx;
		mode.iHeight = v[i].cy;
		if (!ScreenModeSize( mode, w, h )) mode.iScale = LargestScale( mode.iWidth, mode.iHeight );
	}
	if (iScaleStep != 0) {
		// the next scale that fits, smaller scales give a larger logical screen
		ScreenMode next = mode;
		do {
			next.iScale += iScaleStep > 0 ? 1 : -1;
			if (next.iScale < 1 || next.iScale > mode.iWidth / SCREEN_MIN_W) return mode;
		} while (!ScreenModeSize( next, w, h ));
		mode = next;
	}
	return mode;
}

void SetScreenMode( const ScreenMode &mode ) {
	s_mode = mode;
	ApplyHD();
	DWORD dw[3] = { (DWORD) mode.iWidth, (DWORD) mode.iHeight, (DWORD) mode.iScale };
	static const char *names[3] = { "ScreenWidth", "ScreenHeight", "ScreenScale" };
	HKEY hkey = OpenSettingsKey();
	for (int i = 0; i < 3; i++) RegSetValueEx( hkey, names[i], 0, REG_DWORD, (BYTE *) &dw[i], sizeof(DWORD) );
	RegCloseKey( hkey );
}

bool GetHDCharacters() {
	return s_bHDCharacters;
}

void SetHDCharacters( bool bOn ) {
	s_bHDCharacters = bOn;
	ApplyHD();
	DWORD dw = bOn ? 1 : 0;
	HKEY hkey = OpenSettingsKey();
	RegSetValueEx( hkey, "HDCharacters", 0, REG_DWORD, (BYTE *) &dw, sizeof(DWORD) );
	RegCloseKey( hkey );
}
