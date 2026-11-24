#ifndef _MAGIC_ITEMS_H_
#define _MAGIC_ITEMS_H_

class Spell;

class MagicItemProp : public CObject {
	DECLARE_SERIAL( MagicItemProp )
public: 
	double m_dStrBonus;
	double m_dIntBonus;
	double m_dDexBonus;
	double m_dSpeedBonus;

	int m_iMageLight, m_iProtectFromFire;
	int m_iPoison, m_iGrounded, m_iStrengthen, m_iShock, m_iLevitate, m_iFrozen;
	int m_iMindSense, m_iHaste, m_iInvisible, m_iEthereal, m_iConfused, m_iCharmed;
	int m_iMindShield;

	Spell *m_pSpell;
	int m_iCharges;
	int m_iRechargeRate; // charges per day

	virtual void Serialize( CArchive &ar );
};

#endif