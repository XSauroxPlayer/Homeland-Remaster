// CombatButtons.cpp: implementation of the CCombatButtons class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Homeland.h"
#include "CombatButtons.h"
#include "Globals.h"
#include "Bitmap.h"
#include "Player.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
Image  *CCombatButtons::m_pIcon[ 9 ];

CCombatButtons::CCombatButtons(const CPoint &ptTopLeft)
{
	m_pPlayer = NULL;
	m_ptTopLeft = ptTopLeft;
	m_iRange = BOTH;
	m_iSize = RANDOM;
	m_iStay = MOVE;
	m_iAggresiveness = NORMAL;

	m_rcIcon[0] = CRect( 2, 2, 2+20, 2+20 );
	m_rcIcon[1] = CRect( 23, 2, 23+20, 2+20 );
	m_rcIcon[2] = CRect( 44, 2, 44+20, 2+20 );
	m_rcIcon[3] = CRect( 13, 22, 13+20, 22+20 );
	m_rcIcon[4] = CRect( 34, 22, 34+20, 22+20 );
	m_rcIcon[5] = CRect( 2, 43, 2+20, 43+20 );
	m_rcIcon[6] = CRect( 2, 64, 2+20, 64+20 );
	m_rcIcon[7] = CRect( 23, 64, 23+20, 64+20 );
	m_rcIcon[8] = CRect( 44, 64, 44+20, 64+20 );

	if (m_pIcon[0] == NULL) {
		for (int i=0; i<9; i++) 
			m_pIcon[i] = new Image();
		m_pIcon[0]->Set( 20, 20, 0, 0, IDB_COMBAT_MELEE, 1, 1 );
		m_pIcon[1]->Set( 20, 20, 0, 0, IDB_COMBAT_RANGE, 1, 1 );
		m_pIcon[2]->Set( 20, 20, 0, 0, IDB_COMBAT_MIX, 1, 1 );
		m_pIcon[3]->Set( 20, 20, 0, 0, IDB_COMBAT_LARGEST, 1, 1 );
		m_pIcon[4]->Set( 20, 20, 0, 0, IDB_COMBAT_SMALLEST, 1, 1 );
		m_pIcon[5]->Set( 20, 20, 0, 0, IDB_COMBAT_STAY, 1, 1 );
		m_pIcon[6]->Set( 20, 20, 0, 0, IDB_COMBAT_DEFENSIVE, 1, 1 );
		m_pIcon[7]->Set( 20, 20, 0, 0, IDB_COMBAT_NORMAL, 1, 1 );
		m_pIcon[8]->Set( 20, 20, 0, 0, IDB_COMBAT_BERSERK, 1, 1 );
		for (i=0; i<9; i++) 
			m_pIcon[i]->DirectDrawInit();
	}
}

CCombatButtons::~CCombatButtons()
{

	for (int i=0; i<9; i++) {
		if (m_pIcon[i] != NULL) delete m_pIcon[i], m_pIcon[i] = NULL;
	}
}

void CCombatButtons::SetPlayer( Player *pPlayer ) {
	m_pPlayer = pPlayer;
	m_iRange = m_pPlayer->m_iRange;
	m_iSize = m_pPlayer->m_iSize;
	m_iStay = m_pPlayer->m_iStay;
	m_iAggresiveness = m_pPlayer->m_iCombatMethod;

	if (m_pPlayer->m_pLongRange == NULL)
		m_iRange = m_pPlayer->m_iRange = MELEE;
}

void CCombatButtons::Draw() {
	if (m_pPlayer == NULL) return;

	if (m_pPlayer->m_pLongRange == NULL) m_iRange = MELEE;

	for (int i=0; i<9; i++) {
		CPoint3D ptIcon( m_rcIcon[i].left, m_rcIcon[i].top, 0 );  
		ptIcon += m_ptTopLeft;

		int iHighlight = 0;
		switch (i) {
		case 0:
			if (m_iRange == MELEE) iHighlight = 38;
			break;
		case 1:
			if (m_iRange == RANGED) iHighlight = 38;
			break;
		case 2:
			if (m_iRange == BOTH) iHighlight = 38;
			break;
		case 3:
			if (m_iSize == LARGEST) iHighlight = 38;
			break;
		case 4:
			if (m_iSize == SMALLEST) iHighlight = 38;
			break;
		case 5:
			if (m_iStay == STAY) iHighlight = 38;
			break;
		case 6:
			if (m_iAggresiveness == DEFENSIVE) iHighlight = 38;
			break;
		case 7:
			if (m_iAggresiveness == NORMAL) iHighlight = 38;
			break;
		case 8:
			if (m_iAggresiveness == BERSERK) iHighlight = 38;
			break;
		}

		if (m_pPlayer->m_pLongRange == NULL && (i==1 || i==2)) continue;
		if (i==3 || i==4) continue; // I'm not ready for these yet

		if (m_iHighlight == i && !iHighlight) iHighlight = 255;
		m_pIcon[i]->putNoClip(GetPrimaryDDSurface(), ptIcon, CRect( 0, 0, 20, 20), iHighlight, 0);
		JustRedrew( m_rcIcon[i] ); // for mouse
	}
}

void CCombatButtons::SetHighlight( CPoint point ) {
	if (m_pPlayer == NULL) return;

	point -= m_ptTopLeft;
	m_iHighlight = -1;
	for (int i=0; i<9; i++) {
		if (m_rcIcon[i].PtInRect( point )) m_iHighlight = i;
	}
}

int CCombatButtons::LBDown( CPoint point ) {
	if (m_pPlayer == NULL) return 0;

	point -= m_ptTopLeft;
	int iWhich = -1;
	for (int i=0; i<9; i++) {
		if (m_rcIcon[i].PtInRect( point )) iWhich = i;
	}

	if (iWhich == -1) return 0; // did not hit a control... get out
	if (m_pPlayer->m_pLongRange == NULL && (iWhich==1 || iWhich==2)) return 0;
	if (iWhich==3 || iWhich==4) return 0;

	// hit a control
	switch (iWhich) {
	case 0:
		m_iRange = m_pPlayer->m_iRange = MELEE;
		break;
	case 1:
		if (m_pPlayer->m_pLongRange != NULL)
			m_iRange = m_pPlayer->m_iRange = RANGED;
		else m_iRange = m_pPlayer->m_iRange = MELEE;
		break;
	case 2:
		if (m_pPlayer->m_pLongRange != NULL)
			m_iRange = m_pPlayer->m_iRange = BOTH;
		else m_iRange = m_pPlayer->m_iRange = MELEE;
		break;
	case 3:
		if (m_iSize == LARGEST) m_iSize = m_pPlayer->m_iSize = RANDOM;
		else m_iSize = m_pPlayer->m_iSize = LARGEST;
		break;
	case 4:
		if (m_iSize == SMALLEST) m_iSize = m_pPlayer->m_iSize = RANDOM;
		else m_iSize = m_pPlayer->m_iSize = SMALLEST;
		break;
	case 5:
		if (m_iStay == STAY) m_iStay = m_pPlayer->m_iStay = MOVE;
		else m_iStay = m_pPlayer->m_iStay = STAY;
		break;
	case 6:
		m_iAggresiveness = m_pPlayer->m_iCombatMethod = DEFENSIVE;
		break;
	case 7:
		m_iAggresiveness = m_pPlayer->m_iCombatMethod = NORMAL;
		break;
	case 8:
		m_iAggresiveness = m_pPlayer->m_iCombatMethod = BERSERK;
		break;
	}


	return 1;
}
