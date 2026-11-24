// PalAnim.h  Palette animation class


#ifndef _PALANIM_H_
#define _PALANIM_H_

#define DIRECTDRAW_VERSION 0x0300
#include <DDraw.h>

class PalAnim {
	//PALETTEENTRY peBasePalette[256], pePalette[256];
	//LPDIRECTDRAWSURFACE m_pDDSurf; // surface to grab palette
	PALETTEENTRY *m_pTable; // ptr to array of RGB values
	short m_iTableLen; // table length in bytes
	short m_iTableLoc; // current table location (byte offset)
	unsigned long int m_iDelta, m_iTimeNext; // delta time and next time
	unsigned char m_iIndex; // index of palette which is being changed
public:
	PalAnim();
	void Set( unsigned char iIndex, PALETTEENTRY *pRGB, short iTableLen, unsigned long int iTime);
	~PalAnim();
	BOOL TimeToAdvance( unsigned int &iTime );
	void Advance( LPDIRECTDRAWPALETTE &pDDPalette );

};

#endif