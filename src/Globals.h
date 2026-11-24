#ifndef _GLOBALS_H_
#define _GLOBALS_H_

#define DIRECTDRAW_VERSION 0x0300
#include <DDraw.h>

LPDDSURFACEVERSION GetPrimaryDDSurface( int iPrim = 0 );
int GetFlipSurf();
int IsFlipping();
LPDIRECTDRAW2 GetDD();


class MapMaster;
MapMaster *GetMapMaster();

class CMainFrame;
CMainFrame *GetMainFrame();

int IsBuildMode();

void SetPlayer();

CObArray &GetPlayerArray();

class Player;
Player *FindPlayer( const int &iPlayerNum );

class CDMouse;
CDMouse *GetMouse();

void JustRedrew( const CRect &rcRedrew, int iOverride=0 );

int DMouseMove( const UINT &nFlags );

class CDDEdit;
CDDEdit *GetInfoWnd();
int DisplayInfoText( const CString &sz );

extern BOOL m_iScreenSysMem;

enum { LEFT, UPLEFT, UP, UPRIGHT, RIGHT, DOWNRIGHT, DOWN, DOWNLEFT };
class CPoint3D;
class CrashPath;
int iGetDirection( const CPoint3D &pos, const CPoint3D &ptTarget, CrashPath *pPath=NULL );

extern UINT GetTime();

extern int HasLoaded();
extern int SetLoaded( const int & );

void Signal( const int &iKeyNum, const int &iSignal, Player *pPlayer );

#endif