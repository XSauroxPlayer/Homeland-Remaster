// HomelandDoc.cpp : implementation of the CHomelandDoc class
//

#include "stdafx.h"
#include "Homeland.h"

#include "object.h"
#include "bitmap.h"

#include "manip.h"
#include "walls.h"
#include "player.h"
#include "magic.h"
#include "Spells.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

Magic &Magic::operator=( const Magic &magic ) {
	/*
	Do( const UINT &iTime );
    UINT m_iEarth, m_iAir, m_iWater, m_iFire;
	UINT m_iRecovTime, m_iTimeLast, m_iFirst;
	CObList m_SpellsKnown, m_SpellsInUse;
	UINT m_iTotMana, m_iRemMana;
	*/
	return *this;
}

IMPLEMENT_SERIAL( Magic, CObject, VERSIONABLE_SCHEMA|3 );

void Magic::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	CObject::Serialize( ar );

	m_SpellsKnown.Serialize( ar );
	if (ar.IsLoading() && nVersion < 3) {
		CObList Temp;
		Temp.Serialize( ar );  // used to be a spells list
	}
	if ( ar.IsStoring() ) {
		ar << m_iTotMana << m_iRemMana;
		ar << m_fAir << m_fEarth << m_fFire << m_fWater ;
		ar << m_iRecovTime;
	} else {
		ar >> m_iTotMana >> m_iRemMana;
		if (nVersion < 2) {
			UINT iAir, iEarth, iFire, iWater;
			ar >> iAir >> iEarth >> iFire >> iWater ;
			m_fAir = (float) iAir;
			m_fEarth = (float) iEarth;
			m_fFire = (float) iFire;
			m_fWater = (float) iWater;
		} else {
			ar >> m_fAir >> m_fEarth >> m_fFire >> m_fWater ;
		}
		ar >> m_iRecovTime;
	}

}

Magic::Magic() { 
	m_fEarth = m_fAir = m_fWater = m_fFire = 0.0;
	m_iRecovTime = 1000;
	m_iFirst = 1;
}

int Magic::Do( const UINT &iTime, const double &dAlertness ) {
	if (m_iFirst) {
		m_iFirst = 0;
		m_iTimeLast = iTime;
		return 0;
	}

	int iRecovTime = m_iRecovTime;
	iRecovTime *= ( int((100.0 - dAlertness) / 10.0) + 1 );
	if (iTime - m_iTimeLast < m_iRecovTime) return 0;
	int iNum = (iTime - m_iTimeLast ) / iRecovTime;
	m_iTimeLast += iNum * iRecovTime;
	m_iRemMana += iNum;
	if (m_iRemMana > m_iTotMana) m_iRemMana = m_iTotMana;
	
	return 1;
};

