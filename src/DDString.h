// DDString.h: interface for the CDDString class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DDSTRING_H__BCB4C901_1DAC_11D1_85FB_444553540000__INCLUDED_)
#define AFX_DDSTRING_H__BCB4C901_1DAC_11D1_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#define DIRECTDRAW_VERSION 0x0300
#include <DDraw.h>
#include "Colors.h"
class Image;

class CDDString : public CString {
public:
	CDDString( );
	CDDString( char *c );
	CDDString( const CDDString &sz ) ;
	CDDString( const CString &sz, int iColor=CSTRINGCOLOR, 
		int iOutlineColor=CSTRINGOUTLINE, int iCreateLater=0);
	CDDString &operator=(const CString &sz);

	int m_iWidth, m_iHeight;
	static int CharSize( const char &c );
	static int LetterIndex( char c );
	static BOOL BuildAlphabet( );
	static BOOL DestroyAlphabet( );
	int GetPixelLength();
	int m_iCreateLater;

	virtual ~CDDString();

	int SetLetterColor( int iLetterColor=CSTRINGCOLOR );
	int GetLetterColor();
	int SetOutlineColor( int iOutlineColor=CSTRINGOUTLINE);
	int GetOutlineColor();

#define NUM_STR 100
	static Image *m_pStringImage[NUM_STR];
	Image *GetImage() { if (m_iWhichEntry < 0) return NULL;  else return m_pStringImage[ m_iWhichEntry ]; }
	static int m_iUsed[NUM_STR];
	int m_iWhichEntry;
	int CreateBitmap();

	CPoint SetScreenPos( CPoint ptPos = CPoint(0,0) );
	CPoint GetScreenPos();

	int DrawString( CPoint ptDraw = CPoint(-1,-1), 
		CRect rcClipRect = CRect(0,0,640,480), LPDDSURFACEVERSION pSurf = NULL);
	int DrawString( Image *pImage, CPoint ptDraw = CPoint(-1,-1), 
		CRect rcClipRect = CRect(0,0,640,480));

	enum { NUM_ACCENTS = 16, ALPHABET_SIZE = 96 + NUM_ACCENTS };  // remaster: accented letters (tools/font.py)
	static Image AlphaBet;
	static CRect m_rcLetter[ ALPHABET_SIZE ];
	static Image *m_pLetterImage[ ALPHABET_SIZE ];
	static int m_iWhichLetter[ ALPHABET_SIZE ];
	static int m_iWidthLetter[ ALPHABET_SIZE ];
	static int m_iCharWidth;
	static int m_iCharHeight;

private:
	int m_iLetterColor, m_iOutlineColor;
	CPoint m_ptScreenPos;

};

inline int CDDString::SetLetterColor( int iLetterColor ) {
    int iOldColor = m_iLetterColor;
    m_iLetterColor = iLetterColor;
	CreateBitmap();
    return iOldColor;
}

inline int CDDString::GetLetterColor() { return m_iLetterColor; }

inline int CDDString::SetOutlineColor( int iOutlineColor ) {
    int iOldColor = m_iOutlineColor;
    m_iOutlineColor = iOutlineColor;
 	CreateBitmap();
	return iOldColor;
}

inline int CDDString::GetOutlineColor() { return m_iOutlineColor; }

inline CPoint CDDString::SetScreenPos( CPoint ptScreen ) {
    CPoint ptOldPos = m_ptScreenPos;
    m_ptScreenPos = ptScreen;
    return ptOldPos;
}

inline CPoint CDDString::GetScreenPos() { return m_ptScreenPos; }

#endif // !defined(AFX_DDSTRING_H__BCB4C901_1DAC_11D1_85FB_444553540000__INCLUDED_)
