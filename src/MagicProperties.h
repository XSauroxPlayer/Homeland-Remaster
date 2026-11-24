#ifndef MAGIC_PROPERTIES_H_
#define MAGIC_PROPERTIES_H_

// really more of a struct, but I wanted Serialization
class MagicProperties: public CObject {
	DECLARE_SERIAL( MagicProperties )
public:
	MagicProperties();
	void Reset();
	virtual void Serialize( CArchive &ar );
	MagicProperties &AddEffects( MagicProperties &mp );
	int m_iMageLight;
	int m_iPoison, m_iLevitate, m_iFrozen, m_iStoned;
	int m_iMindSense, m_iHaste, m_iInvisible, m_iEthereal, m_iConfused, m_iCharmed;
	int m_iMindShield;


	int m_iDamageAbs;

	int m_iColdDamage, m_iFireDamage, m_iShockDamage ;
	int m_iColdProt, m_iFireProt, m_iGrounded, m_iEarthProt; ;
	int m_iRegeneration;
	int m_iMagicProt;

	int m_iStr, m_iDex, m_iInt;
	CString m_szImageName;
};

#endif