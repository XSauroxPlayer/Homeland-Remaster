#include "stdafx.h"
#include "MagicProperties.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


MagicProperties::MagicProperties() {
	m_iMageLight = m_iPoison = 0;
	m_iLevitate = 0;
	m_iFrozen = m_iStoned = m_iMindSense = m_iHaste = m_iInvisible = 0;
	m_iEthereal = m_iConfused = m_iCharmed = m_iMindShield = 0;

	m_iFireDamage = m_iColdDamage = m_iShockDamage = 0;
	m_iFireProt = m_iColdProt = m_iGrounded = m_iEarthProt = 0;
	m_iRegeneration = 0;
	m_iMagicProt = 0;
	m_iDamageAbs = 0;

	m_iStr = m_iInt = m_iDex = 0;

	m_szImageName = CString("");
}

void MagicProperties::Reset() {
	m_iMageLight = m_iPoison = 0;
	m_iLevitate = m_iFrozen = m_iStoned = 0;
	m_iHaste = m_iMindSense = m_iInvisible = m_iEthereal = m_iConfused = 0;
	m_iCharmed = m_iMindShield = 0;

	m_iFireDamage = m_iColdDamage = m_iShockDamage = 0;
	m_iFireProt = m_iColdProt = m_iGrounded = m_iEarthProt = 0;
	m_iRegeneration = 0;
	m_iMagicProt = 0;
	m_iDamageAbs = 0;

	m_iStr = m_iInt = m_iDex = 0;
}

MagicProperties &MagicProperties::AddEffects( MagicProperties &mp ) {
	m_iMageLight += mp.m_iMageLight;
	m_iPoison += mp.m_iPoison;
	m_iLevitate += mp.m_iLevitate;
	m_iFrozen += mp.m_iFrozen;
	m_iStoned += mp.m_iStoned;
	m_iHaste += mp.m_iHaste;
	m_iMindSense += mp.m_iMindSense;
	m_iInvisible += mp.m_iInvisible;
	m_iEthereal += mp.m_iEthereal;
	m_iConfused += mp.m_iConfused;
	m_iCharmed += mp.m_iCharmed;

	m_iMindShield += mp.m_iMindShield;
	m_iFireDamage += mp.m_iFireDamage;
	m_iColdDamage += mp.m_iColdDamage;
	m_iShockDamage += mp.m_iShockDamage;
	m_iColdProt += mp.m_iColdProt;
	m_iFireProt += mp.m_iFireProt;
	m_iEarthProt += mp.m_iEarthProt;
	m_iGrounded += mp.m_iGrounded;

	m_iRegeneration += mp.m_iRegeneration;
	m_iMagicProt += mp.m_iMagicProt;
	m_iDamageAbs += mp.m_iDamageAbs;

	m_iStr += mp.m_iStr;
	m_iInt += mp.m_iInt;
	m_iDex += mp.m_iDex;

	return *this;
}

IMPLEMENT_SERIAL( MagicProperties, CObject, VERSIONABLE_SCHEMA|7 );

void MagicProperties::Serialize( CArchive &ar ) {
	CObject::Serialize( ar );

	if ( ar.IsStoring() ) {
		ar << m_iMageLight << m_iFireProt << m_iPoison ;
		ar << m_iGrounded << m_iStr << m_iShockDamage << m_iLevitate ;
		ar << m_iFrozen << m_iMindSense << m_iHaste << m_iInvisible ;
		ar << m_iEthereal << m_iConfused << m_iCharmed << m_iMindShield;
		ar << m_iFireDamage << m_iColdDamage << m_iColdProt;
		ar << m_iRegeneration;
		ar << m_iMagicProt;
		ar << m_szImageName;
		ar << m_iDamageAbs;

		ar << m_iDex << m_iInt;
		ar << m_iStoned << m_iEarthProt;
	} else {
		int nVersion = ar.GetObjectSchema();
		if (nVersion != -1) {
			nVersion = nVersion;
		} else {
			nVersion = nVersion;
		}
		ar >> m_iMageLight >> m_iFireProt >> m_iPoison ;
		ar >> m_iGrounded >> m_iStr >> m_iShockDamage >> m_iLevitate ;
		ar >> m_iFrozen >> m_iMindSense >> m_iHaste >> m_iInvisible ;
		ar >> m_iEthereal >> m_iConfused >> m_iCharmed >> m_iMindShield;
		ar >> m_iFireDamage >> m_iColdDamage >> m_iColdProt;
		ar >> m_iRegeneration;
		if (nVersion > 3) {
			ar >> m_iMagicProt;
		}
		if (nVersion > 2) ar >> m_szImageName;
		if (nVersion > 4) ar >> m_iDamageAbs;
		if (nVersion > 5) ar >> m_iDex >> m_iInt;
		if (nVersion > 6) ar >> m_iStoned >> m_iEarthProt;
	}
}

