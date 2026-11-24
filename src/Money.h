// Money.h: interface for the CMoney class.
//
//////////////////////////////////////////////////////////////////////

#if !defined _MONEY_H_
#define _MONEY_H_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
#include "Object.h"

class Money : public Object {
	DECLARE_SERIAL( Money )
public:
	Money(CString szName = "Gold");
	virtual ~Money() {}
	virtual ObjectType Type() { return GOLD; }
	virtual void Serialize( CArchive &ar );
	virtual int GetWeight() { return m_iWeight * m_iBulkNum; }
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};


/*
class CValue : public CObject  
{
	DECLARE_SERIAL( CValue )
public:
	int m_iCopper, m_iSilver, m_iGold;
	CValue();
	virtual ~CValue();
	virtual void Serialize( CArchive &ar );
};
*/

#endif 

/*
IMPLEMENT_SERIAL( CMoney, Object, VERSIONABLE_SCHEMA|1 )

CMoney::CMoney( CString szName ) : Object( szName )
{
	moveable = 1;
 	image =  &m_DDImage;
	Images = 1;
	CreateBitmap();
}

CMoney::~CMoney()
{
	RemoveBitmap();
}

Image CMoney::m_DDImage;

int CMoney::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 32, 16 );
		m_DDImage.SetHotPoint( 16, 14 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImage( IDB_SNAKESKIN, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
	}

	return 1;
}

void CMoney::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
}


IMPLEMENT_SERIAL( CValue, CObject, VERSIONABLE_SCHEMA|1 )

CValue::CValue() : CObject()
{
}

CValue::~CValue()
{
}

void CValue::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	CObject::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iCopper << m_iSilver << m_iGold ;
	} else {
		ar >> m_iCopper >> m_iSilver >> m_iGold ;
	}
}

*/