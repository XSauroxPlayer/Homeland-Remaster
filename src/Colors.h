//just a listing of colors for convenience sake in case the palette changes
#ifndef _COLORS_H_
#define _COLORS_H_

#define CBACKGROUNDBLACK 0
#define CRED 166
#define CGREEN 2
#define CGOLD 130
#define CSTRINGCOLOR 130
#define CBLUE 38
#define CPURPLE 5
#define CGREY 37
#define CCREAM 145
#define CLIGHTGREY 69
#define CLIGHTBLUE 20
#define CBLACK 245
#define CYELLOW 103
#define CSTRINGOUTLINE 4
#define CLIGHTGREEN 92
#define CDARKGREEN 87
#define CBROWN 46
#define CDARKRED 173
#define CDARKBLUE 4
#define CSAND 134
#define CSANDMOUNTAIN 135
#define CWHITE 255

class CDIBitmap;
extern DWORD GetColor( const int &iPalIndex, CDIBitmap *pDIB = NULL );
extern void FetchColor( DWORD dwColor, int &iRed, int &iGreen, int &iBlue );

// you need this struct for the getrgb16 proc
typedef struct
{
    RGBQUAD depth;
    RGBQUAD Amount;
    RGBQUAD Amount2;
    RGBQUAD Position;
    RGBQUAD BitMask;
} RGB16;
extern RGB16 rgb16;
extern void GetRGB( RGBQUAD &rgb, const WORD &w );
extern DWORD GetColor( const int &iRed, const int &iGreen, const int &iBlue );
extern int GetRedMax();

#endif