#ifndef _HOTKEY_H_
#define _HOTKEY_H_

class Spell;

class HotKey: public CObject {
	DECLARE_SERIAL( HotKey )
public:
	HotKey();
	~HotKey();
    virtual void Serialize(CArchive& ar);
	int m_iPlayerNum;
	Spell *m_pSpell;
};

#endif