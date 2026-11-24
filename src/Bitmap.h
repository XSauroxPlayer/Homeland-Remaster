#ifndef _BITMAP_H_
#define _BITMAP_H_  

#define DIRECTDRAW_VERSION 0x0300
#include <DDraw.h>
#include "afx.h"
#include "Point3D.h"

class CDIBitmap;	
#include "DIBitmap.h"		 
#include <afxtempl.h>

class SurfInfo {
public:
	int m_iFile;
	CString m_szFileName;
	int m_iDIB;
	int m_iStartX, m_iStartY;
	int m_iWhichDIB;
	int m_iLight;
	int m_iRed, m_iGreen, m_iBlue;
	SurfInfo();
	~SurfInfo();
	void Set( const int &iDIB ) {
		m_iFile = 0;  m_iDIB = iDIB;
	}
	void Set( const CString &szFileName ) {
		m_iFile = 1; m_szFileName = szFileName;
	}
	LPDDSURFACEVERSION m_pDDSurface;
	LPDIRECTDRAWSURFACE m_pDDSurfOrig;
};

class Image {
private:
	BOOL copy;
public:
	int width, height;
	int hotx, hoty, hotz;
	int m_id;
	int x, y;
	//int **top, **bottom, ***hor, **hor_num;
	int obstacle;
	CRect *m_rcObstacle;
	int image_numx, image_numy, whichx, whichy;

	SurfInfo *m_pSurf;
	BOOL MakeSurface( const int &iWidth, const int &iHeight );
	// a surface at least this big, for an image drawn over after loading
	CSize m_szMinSurface;
	int m_iCommon;
	void SetCommon() { m_iCommon = 1;}
	static LPDDSURFACEVERSION m_pCommonSurf;
	static Image m_Common;
	Image *GetCommon();

	int m_iSurfaceCnt, m_iWhichSurf;
	int m_iPersistent;
	void SetSurfaceCnt( int iCnt = 1 );
	CRect				m_rSrc;
	CArray<CDIBitmap *,CDIBitmap *> m_pDIB;
	BYTE *m_pBits;
	static BYTE m_Bits[8];
	int m_iWalkable;

	BOOL DirectDrawInit();
	void CleanupDirectDraw();
	BOOL Restore();
	BOOL SetColorKey( int iTransColor = -1 );
	int m_iTransColor, m_dwBackgroundColor;
	int operator++(int) { return ++m_iNumInUse; }
	int operator--(int) { return --m_iNumInUse; }

	BOOL Set( int w, int h, int hx, int hy, const UINT &id, int ix, int iy );
	BOOL Reset();
	void SetHotPoint( const int &hx, const int &hy, int hz = 0 ) { hotx = hx;  hoty = hy;  hotz = hz; }
	void SetSize( const int &sx, const int &sy ) { width = sx;  height = sy; }
	void SetShading( const int &iDelShades, const int &iTotShades );
	void SetShading( const int &iWhich, const int &iLevel, const int &iBlank );
	void SetCells( const int &ix, const int &iy );
	BOOL SetImageID( const int &id, const int &iStart, const int &dx, const int &iSurf );
	BOOL SetImageFile( CString &szFile, const int &iStart, const int &dx, const int &iSurf, int iDelX=1 );
	BOOL SetImage( const int &iStart, const int &dx, const int &iSurf, int iDelX=1 );
	void SetRemap( const BOOL &bRemap ) { m_bRemapPalette = bRemap; }
	CRect &GetObstacleRect();

	int m_iTotShades;

	BOOL m_bRemapPalette;

public:
	int		m_iNumInUse;
	int m_iSysMem;  // DDSurf in system memory
	void UseSystemMemory() { m_iSysMem = 1; }
	void UseVideoMemory() { m_iSysMem = 0; }

	Image();
	Image(const Image &im) ;
	/*
	int HorNum() { 
		if (obstacle) return hor_num[whichx][whichy]; 
		else return 2;
	}
	int Hor(const int &z) { 
		if (obstacle) return hor[whichx][whichy][z]; 
		else return hotx;
	}
	int Top() { 
		if (obstacle) return top[whichx][whichy]; 
		else return hoty;
	}
	int Bottom() { 
		if (obstacle) return bottom[whichx][whichy]; 
		else return hoty;
	}
	*/

	virtual ~Image();
	Image &operator=(const Image &im);
	void SetObstacle(int o) { obstacle = o; }
	void set(int w, int h, int hx, int hy, const UINT &id, int numx=1, int numy=1 );
	void SetObstacle( int w, int h, int hx, int hy );
	void SetObstacleRect( const CRect &rcObs );
	int in(const CPoint3D &pos, const int &iWhichImageX, const int &iWhichImageY);
	int IsInSquare(const CPoint3D &pos);
	int put(LPDDSURFACEVERSION pDDSurface, const CPoint3D &pos, const CRect &rScreen, 
		const int &iWhichImageX, const int &iWhichImageY, int iOutline=0, int iSysMem=0 );
	int m_iNoColorKey;
	int put(LPDDSURFACEVERSION pDDSurface, CPoint3D pos, const CRect &rScreen, 
		CRect rcSource, const int &iOutline, const int &iSysMem );
	int putNoClip(LPDDSURFACEVERSION pDDSurface, const CPoint3D &pos,  
		const CRect &rcSource, const int &iOutline, const int &iSysMem );

	int m_iOutline;
	static CPtrList m_Images;
	static void RestoreAll();
};

#endif
