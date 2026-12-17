// DDString.cpp: implementation of the CDDString class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Homeland.h"
#include "DDString.h"
#include "Translate.h"
#include "Globals.h"
#include "DIBitmap.h"

#include "Bitmap.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CRect CDDString::m_rcLetter[ CDDString::ALPHABET_SIZE ];
Image *CDDString::m_pLetterImage[ CDDString::ALPHABET_SIZE ];
int CDDString::m_iWhichLetter[ CDDString::ALPHABET_SIZE ];
int CDDString::m_iWidthLetter[ CDDString::ALPHABET_SIZE ];

CDDString::CDDString() : CString(), 
	m_iWidth( 0 ), m_iHeight( 0 ), m_iWhichEntry( -1 ) {};

CDDString::CDDString( const CString &sz, int iColor, int iOutlineColor, int iCreateLater ) : 
	CString( Tr( sz ) ), m_iWidth( 0 ), m_iHeight( 0 ), m_iWhichEntry( -1 ) { 
	if (sz == CString("")) CString::operator=( " " );
	m_iLetterColor=iColor;
	m_iOutlineColor = iOutlineColor;
	m_iCreateLater = iCreateLater;
	if (!iCreateLater) CreateBitmap();
};

CDDString::CDDString( char *c ) : CString( Tr( c ) ), m_iWidth( 0 ),
		  m_iHeight( 0 ), m_iWhichEntry( -1 ), m_iCreateLater( 0 )
{ 
	CreateBitmap(); 
};

CDDString::CDDString( const CDDString &sz ) : CString( sz ), m_iWidth( 0 ),
		  m_iHeight( 0 ), m_iWhichEntry( -1 ), m_iCreateLater( 0 ) { 
	CreateBitmap(); 
};

CDDString &CDDString::operator=(const CString &sz) {
	CString::operator=( Tr( sz ) );
	CreateBitmap();
	return *this;
}


CDDString::~CDDString() {
	//if (m_pStringImage != NULL) delete m_pStringImage;
	if (m_iWhichEntry >= 0)
		m_iUsed[m_iWhichEntry] = 0;
}

Image *CDDString::m_pStringImage[NUM_STR];
int CDDString::m_iUsed[NUM_STR];

BOOL CDDString::BuildAlphabet() {
	TRACE("Create Alphabet\n");
	CDDString::AlphaBet.SetColorKey( 2 );
	CDDString::AlphaBet.m_iPersistent = 1;
	//CDDString::AlphaBet.m_iNoColorKey = 1;
	if (!CDDString::AlphaBet.Set( 13, 16, 0, 0, IDB_ALPHABET3, 48, 3 )) return FALSE;
	if (!CDDString::AlphaBet.DirectDrawInit()) return FALSE;

	int i=0;
	CDIBitmap *pBitmap = CDDString::AlphaBet.m_pDIB[0];
	int iLineSize = pBitmap->GetLineSize();
	int iLetterWidth = 13; //11;
	int iLetterHeight = 16; //16;
	int iLeft = 0, iRight = iLetterWidth;
	BYTE *pByte = pBitmap->m_pBits;
	for (i=0; i<3; i++) { // rows
		// columns: 48, 47 on the 2nd row; remaster: the 3rd row has the accented letters
		const int iColumns = i < 2 ? 48 - i : NUM_ACCENTS;
		for (int j=0; j<iColumns; j++) {
			CRect rcLetter( j * iLetterWidth, i * iLetterHeight,  
				(j+1)*iLetterWidth, (i+1)*iLetterHeight ); // cell bounding box

			// left
			int iFound = 0;
			for (int k = 0; k<iLetterWidth && !iFound; k++) {
				for (int l = 0; l<iLetterHeight && !iFound; l++) {
					int iWhich;
					if (pBitmap->GetHeight() > 0)
						iWhich = (pBitmap->GetHeight() - 1 - (rcLetter.top + l)) * iLineSize + (rcLetter.left + k);
					else 
						iWhich = (rcLetter.top + l) * iLineSize + (rcLetter.left + k);
					iFound = (pByte[ iWhich ] == 2);
					if (iFound) {
						iFound = iFound;
					}
				}
			}
			iLeft = k-2;
			if (iLeft < 0) iLeft = 0;
			//iLeft = k-1;
			//if (iLeft < 0) iLeft = 0;

			// right
			iFound = 0;
			for (k = iLetterWidth-1; k>=0 && !iFound; k--) {
				for (int l = iLetterHeight-1; l>=0 && !iFound; l--) {
					int iWhich;
					if (pBitmap->GetHeight() > 0)
						iWhich = (pBitmap->GetHeight() - 1 - (rcLetter.top + l)) * iLineSize + (rcLetter.left + k);
					else 
						iWhich = (rcLetter.top + l) * iLineSize + (rcLetter.left + k);
					iFound = (pByte[ iWhich ] == 2);
				}
			}
			iRight = k+1;

			m_rcLetter[i*48+j] = rcLetter;
			m_rcLetter[i*48+j].left += iLeft;  
			m_rcLetter[i*48+j].right -= ((iLetterWidth-1) - iRight);
			m_pLetterImage[ i*48+j ] = &AlphaBet;
			m_iWhichLetter[ i*48+j ] = i*48+j;
			m_iWidthLetter[ i*48+j ] = iLetterWidth;
			if (i*48+j == 0) {
				m_rcLetter[0] = rcLetter;
				m_rcLetter[0].right = 5;
			}

		}
	}

	// allocate space for fixed number of strings
	for (i=0; i<NUM_STR; i++) {
		m_pStringImage[i] = new Image();
		m_pStringImage[i]->Set( 640, m_iCharHeight, 0, 0, 0, 1, 1 );
		m_pStringImage[i]->SetColorKey( GetColor( 0 ) );
		DWORD dwColor = GetColor( 0 );
		DDCOLORKEY ddck;
		ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = dwColor;

		HRESULT hResult;
		if ((hResult=m_pStringImage[i]->m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
			if (hResult == DDERR_SURFACELOST) {
				m_pStringImage[i]->m_pSurf[0].m_pDDSurface->Restore();
				if ((hResult=m_pStringImage[i]->m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
					app_assert( FALSE /*Error Setting ColorKey for DirectDraw Surface */ );
					return FALSE;
				}
			}
		}
		m_iUsed[i] = 0;
	}

	return TRUE;
}

BOOL CDDString::DestroyAlphabet() {
	TRACE("Destroy Alphabet\n");

	// allocate space for fixed number of strings
	for (int i=0; i<NUM_STR; i++) {
		delete m_pStringImage[i];
	}

	return TRUE;
}

int CDDString::GetPixelLength() {
	int iWidth = 0;

	for (int i=0; i<GetLength(); i++) {
		iWidth += CDDString::m_rcLetter[ LetterIndex( (*this)[i] ) ].Width();
	}

	return iWidth;
}

int CDDString::CharSize( const char &c ) {
	return CDDString::m_rcLetter[ LetterIndex( c ) ].Width();
}

// The letter of the alphabet image (printable ASCII from ' ') that shows c.
// The font has no accents, so Latin-1 accented letters (the Italian talk
// texts have them) show as their plain letter and the typographic quotes and
// dashes as the ASCII ones; anything else outside the font shows as a space.
// (The text measuring used to index outside the alphabet for those, and the
// word wrap could then loop forever.)
int CDDString::LetterIndex( char c ) {
	// remaster: Windows-1252 letters with a cell on the font's 3rd row (tools/font.py ACCENTS)
	static const char szAccents[] = "\xE0\xE1\xE8\xE9\xEC\xED\xF2\xF3\xF9\xFA\xC0\xC8\xC9\xCC\xD2\xD9";
	static_assert( sizeof(szAccents) - 1 == NUM_ACCENTS, "accents" );
	if ((unsigned char) c >= 0x80) {
		const char *p = strchr( szAccents, c );
		if (p != NULL) return 96 + (int) (p - szAccents);
	}
	static const char *const szFrom = "\x91\x92\x93\x94\x96\x97"
		"\xC0\xC1\xC2\xC3\xC4\xC5\xC7\xC8\xC9\xCA\xCB\xCC\xCD\xCE\xCF\xD1"
		"\xD2\xD3\xD4\xD5\xD6\xD9\xDA\xDB\xDC\xDD"
		"\xE0\xE1\xE2\xE3\xE4\xE5\xE7\xE8\xE9\xEA\xEB\xEC\xED\xEE\xEF\xF1"
		"\xF2\xF3\xF4\xF5\xF6\xF9\xFA\xFB\xFC\xFD\xFF";
	static const char *const szTo = "''\"\"--"
		"AAAAAACEEEEIIIIN"
		"OOOOOUUUUY"
		"aaaaaaceeeeiiiin"
		"ooooouuuuyy";
	if ((unsigned char) c >= 0x80) {
		const char *p = strchr( szFrom, c );
		c = (p != NULL) ? szTo[ p - szFrom ] : ' ';
	}
	int iWhich = (unsigned char) c - 32;
	if (iWhich < 0) iWhich = 0;
	if (iWhich > ALPHABET_SIZE-1) iWhich = ALPHABET_SIZE-1;
	return iWhich;
}

int CDDString::CreateBitmap() {

	LPDIRECTDRAW2 pDirectDraw = GetDD();

	// get size of new image
	m_iWidth = GetPixelLength(), m_iHeight = m_iCharHeight;

	// grab an available image
	m_iWhichEntry = -1;
	for (int i=0; i<NUM_STR; i++) {
		if (!m_iUsed[i]) {
			m_iWhichEntry = i;
			i = NUM_STR;
			m_iUsed[m_iWhichEntry] = 1;
		}
	}
	app_assert(m_iWhichEntry != -1);

	// set background to desired letter color
	DDBLTFX ddbltfx;
	ddbltfx.dwSize = sizeof(DDBLTFX);
	ddbltfx.dwFillColor = GetColor( m_iLetterColor );
	HRESULT hresult;
	if ((hresult=(m_pStringImage[m_iWhichEntry]->m_pSurf[0].m_pDDSurface)->Blt( NULL, NULL, NULL, DDBLT_WAIT |
		DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			(m_pStringImage[m_iWhichEntry]->m_pSurf[0].m_pDDSurface)->Restore();
			if ((hresult=(m_pStringImage[m_iWhichEntry]->m_pSurf[0].m_pDDSurface)->Blt( NULL, NULL, NULL, DDBLT_WAIT |
				DDBLT_COLORFILL, &ddbltfx)) != DD_OK) return FALSE;
		}
	}

	// copy letters over...
	// letters should be black background with the foreground color set to xparent
	int iXOffset = 0;
	for (i=0; i<GetLength(); i++) {
		int iWhich = LetterIndex( (*this)[i] );

		// its split into two rows to meet the 640x480 criteria
		int iWhichx = iWhich, iWhichy = 0;
		if (iWhich > 47) {
			iWhichx -= 48;
			iWhichy += 1;
		}

		// write to surface
		Image *pImage = m_pLetterImage[ iWhich ];
		int iWidth = m_rcLetter[ iWhich ].Width();
		int iWhichX = m_iWhichLetter[ iWhich ];
		int iWhichY = iWhichX / 48;  // remaster: 3 rows (accents on the 3rd)
		iWhichX %= 48;
		int iDelX = iWhichX * m_iWidthLetter[ iWhich ] - m_rcLetter[ iWhich ].left;
		pImage->put( m_pStringImage[m_iWhichEntry]->m_pSurf[0].m_pDDSurface, 
			CPoint3D( iXOffset + iDelX, 0, 0),
			CRect( iXOffset, 0, iXOffset+iWidth, 16 ), // rect
			iWhichX, iWhichY, 0, m_pStringImage[m_iWhichEntry]->m_iSysMem );  // from

		/*
		CSize &cs = m_Size[ iWhich ];
		AlphaBet.put( m_pStringImage->m_pDDSurface[0], 
			CPoint3D( iXOffset, 0, 0 ), // to
			CRect( iXOffset, 0, iXOffset+cs.cx+1, cs.cy+1 ), // rect
			iWhichx, iWhichy, 0, m_pStringImage->m_iSysMem );  // from
			*/

		// increase offset
		iXOffset += iWidth;
	}

	return 1;
}

int CDDString::DrawString( CPoint ptDraw, CRect rcClipRect, LPDDSURFACEVERSION pSurf ) {
	if (m_iCreateLater) CreateBitmap();
	if (ptDraw.x == -1) ptDraw = m_ptScreenPos;
	if (pSurf == NULL) pSurf = GetPrimaryDDSurface();
	CRect rcSrc( 0, 0, m_iWidth, m_iCharHeight );

    int iRet = m_pStringImage[m_iWhichEntry]->put( pSurf, 
		CPoint3D(ptDraw.x, ptDraw.y, 0),
		rcClipRect, // rect	
		rcSrc,
		0, m_iScreenSysMem ); // no history of the target surface, assuming this is the primary
//		0, 0, 0, m_iScreenSysMem ); // no history of the target surface, assuming this is the primary

	if (m_iCreateLater && m_iWhichEntry >= 0) {
		m_iUsed[m_iWhichEntry] = 0;
		m_iWhichEntry = -1;
	}

	return iRet;

}

int CDDString::DrawString( Image *pImage, CPoint ptDraw, CRect rcClipRect ) {
	if (m_iCreateLater) CreateBitmap();
    if (ptDraw.x == -1) ptDraw = m_ptScreenPos;
	CRect rcSrc( 0, 0, m_iWidth, m_iCharHeight );

    int iRet = m_pStringImage[m_iWhichEntry]->put( pImage->m_pSurf[0].m_pDDSurface, 
		CPoint3D(ptDraw.x, ptDraw.y, 0),
		rcClipRect, // rect	
		rcSrc,
		0, pImage->m_iSysMem ); 
		//0, 0, 0, pImage->m_iSysMem ); 

	if (m_iCreateLater && m_iWhichEntry >= 0) {
		m_iUsed[m_iWhichEntry] = 0;
		m_iWhichEntry = -1;
	}

	return iRet;

}


