#include "stdafx.h"
#include "Homeland.h"
#include "HotKey.h"

#include "Object.h"
#include "Spells.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


HotKey::HotKey() {
	m_iPlayerNum = 0;
	m_pSpell = NULL;
};

HotKey::~HotKey() {
	if (m_pSpell != NULL) delete m_pSpell, m_pSpell = NULL;
}

IMPLEMENT_SERIAL( HotKey, CObject, 1);

void HotKey::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	CObject::Serialize( ar );
	
	if (ar.IsStoring()) {
		ar << m_iPlayerNum;
		int iSpell = (m_pSpell == NULL) ? 0 : 1;
		ar << iSpell;
		if (iSpell)	ar << m_pSpell;
	} else {
		ar >> m_iPlayerNum;
		int iSpell;
		ar >> iSpell;
		if (iSpell)	{
			if (m_pSpell != NULL) delete m_pSpell, m_pSpell = NULL;
			ar >> m_pSpell;
		}
	}
}
