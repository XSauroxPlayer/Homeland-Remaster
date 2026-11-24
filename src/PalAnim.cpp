// AnimPal.cpp  Palette animation class
//

#include "stdafx.h"
#include "Homeland.h"
#include "PalAnim.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

PalAnim::PalAnim() {
	m_pTable = NULL;
}

void PalAnim::Set( unsigned char iIndex, PALETTEENTRY *pTable, short iTableLen, 
				 unsigned long int iTime ) {
	m_iIndex = iIndex;
	m_pTable = pTable;
	m_iTableLen = iTableLen;
	m_iTimeNext = m_iDelta = iTime;
	m_iTableLoc = 0;
	
}

PalAnim::~PalAnim() {
	if (m_pTable != NULL) delete[] m_pTable;
}

BOOL PalAnim::TimeToAdvance( unsigned int &iTime ) {
	if (iTime >= m_iTimeNext) {
		// set time for next update
		m_iTimeNext = iTime + m_iDelta;
		return 1;
	} else return 0;
}

void PalAnim::Advance( LPDIRECTDRAWPALETTE &pDDPalette ){

	// Set new palette entry
	PALETTEENTRY pePalette[1];
	pDDPalette->GetEntries( 0, m_iIndex, 1, pePalette );
	pePalette[0] = m_pTable[ m_iTableLoc ];
	pDDPalette->SetEntries( 0, m_iIndex, 1, pePalette );

	// advance table location, with wraparound
	m_iTableLoc++;
	if (m_iTableLoc >= m_iTableLen) m_iTableLoc = 0;

}
