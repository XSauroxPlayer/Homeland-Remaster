#ifndef _MAGIC_H_
#define _MAGIC_H_

#include "Bag.h"

class Touch;
class Magic : public CObject {
	DECLARE_SERIAL( Magic )
public:
	Magic();
	Magic( const Magic &magic ) { *this = magic; }
	Magic &operator=( const Magic &magic );
	~Magic();
	int Do( const UINT &iTime, const double &dAlertness );
	float m_fEarth, m_fAir, m_fWater, m_fFire;
	void ReceiveSkill( int iType, float fAmount );
	UINT m_iRecovTime, m_iTimeLast, m_iFirst;
	CObList m_SpellsKnown;
	CBag m_BagFire, m_BagEarth, m_BagAir, m_BagWater;
	UINT m_iTotMana, m_iRemMana;
	CBag *GetSpells( const int &iType );
	virtual void Serialize(CArchive& ar);
};

#endif