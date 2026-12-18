// FrameClock.h : the beat of the game's clock (CMainFrame::OnTimer)
//
// The original drew a frame and moved the game on at each WM_TIMER of a 50 ms
// SetTimer. Windows' timers move in 15.6 ms steps, so the frames came at
// uneven times, out of step with the display. FrameClock posts the WM_TIMER
// instead, from a thread that waits for the display's vertical blank: a tick
// at most FrameRate times a second (Homeland.ini), always on a blank, so
// every frame stays on screen for the same time. Without a display to wait
// for it uses a precise timer.
//
// A tick is posted only when the last one has started and, unless it has run
// for over 100 ms (a modal window inside OnTimer, which needs the ticks going
// on, as SetTimer gave them), ended: the queue then always has idle moments
// for the messages Windows makes only then (WM_PAINT, SetTimer's WM_TIMER).
// A posted tick that never starts within 100 ms was dropped (the game drops
// the main window's messages while one of its dialogs is open) and is posted
// again.

#pragma once

// Starts posting WM_TIMER with wParam uId to hWnd; returns uId, or 0 when the
// thread could not start.
UINT FrameClockStart( HWND hWnd, UINT uId );
void FrameClockStop();

// For the duration of one OnTimer: lets FrameClock know a tick started and ended.
class FrameClockTick {
public:
	FrameClockTick();
	~FrameClockTick();
};
