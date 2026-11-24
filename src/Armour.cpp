#include "stdafx.h"
#include "Homeland.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "object.h"
#include "bitmap.h"

#include "manip.h"
#include "useable.h"
#include "armour.h"
#include "MagicProperties.h"

extern CObList armourlist;

Object * GetArmour( int atype ) {
	POSITION pos = armourlist.GetHeadPosition();
	for (; pos!=NULL; armourlist.GetNext( pos )) {
      Armour *a = (Armour *) armourlist.GetAt( pos );
      if ( a->AType() == atype ) return a;
   }
   return NULL;
}


IMPLEMENT_SERIAL( Armour, Useable, VERSIONABLE_SCHEMA|4 )
void Armour::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Useable));
	Useable::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iMaterial;
		ar << m_iModified;
		if (m_iModified) {
			ar << m_iSpeed;
			ar << m_iDamageAbsorption;
		}
	} else {
		if (nVersion > 1) ar >> m_iMaterial;
		else m_iMaterial = 0;
		if (nVersion > 2) {
			if (nVersion > 3)
				ar >> m_iModified;
			if (m_iModified || nVersion <= 3) {
				int iSpeed, iDamAbs;
				ar >> iSpeed >> iDamAbs;
				if (nVersion <= 3 && m_pMagicProp != NULL) m_iModified = 1;
				if (m_iModified) {
					m_iSpeed = iSpeed;
					m_iDamageAbsorption = iDamAbs;
				}
			}
		}
		// save the damn cost... what bother
		int iValue = m_iValue;
		this->SetMaterial( m_iMaterial );
		if (m_iModified) m_iValue = iValue;
	}
}

Armour::Armour(int iSpeed, int iDamageAbsorption, PartType pt, CString n, int iMat ):Useable(n) {
	m_iSpeed = iSpeed;
	m_iDamageAbsorption = iDamageAbsorption;
	part = pt;
	m_iMaterial = iMat;
	m_iModified = 0;
}

CString Armour::GetDesc() {
	CString szDesc( GetSpecialName() ), szMore;
	szMore.Format( "\nSpeed Factor: %d", m_iSpeed );  szDesc += szMore;
	szMore.Format( "\nDam. Abs.: %d", m_iDamageAbsorption ); szDesc += szMore;
	szMore.Format( "\nWeight: %d", m_iWeight );  szDesc += szMore;
	return szDesc;
}

Object *Armour::Duplicate() {
	CRuntimeClass* pRuntimeClass = GetRuntimeClass();
	Object *pNewObject = (Object *) pRuntimeClass->CreateObject();

	Armour *pArmour = (Armour *) pNewObject;
	*pArmour = *this;
	return pArmour;
}

Armour &Armour::operator=(const Armour &armour) {
	special_name = name; // resets
	this->SetMaterial( armour.m_iMaterial );
	return *this;
}

void Armour::SetMaterial( const int &iMat ) {
	this->SetMaterial( iMat );
}

void Armour::GetImageNum( int &iNumx, int &iNumy ) {
	this->SetMaterial( m_iMaterial );
	if (iNumx >= 0) {
		iNumx = m_iWhichImageX;
	}
	if (iNumy >= 0) {
		iNumy = m_iWhichImageY;
	}
}

#include "ArmourProp.h"

int Armour::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CArmourProp *pArmour = new CArmourProp();
	pArmour->m_iSpeed = m_iSpeed;
	pArmour->m_iAbsorb = m_iDamageAbsorption;
	propSheet.AddPage( pArmour );
	propSheet.SetActivePage( propSheet.GetPageIndex( pArmour ) );

	return 1;
}

int Armour::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CArmourProp *pArmour = (CArmourProp *) propSheet.GetPage( 0 );
	if (m_iSpeed != pArmour->m_iSpeed || m_iDamageAbsorption != pArmour->m_iAbsorb ) {
		m_iModified = 1;
		m_iSpeed = pArmour->m_iSpeed;
		m_iDamageAbsorption = pArmour->m_iAbsorb;
	}

	propSheet.RemovePage( 0 );
	delete pArmour;

	return 1;
}




IMPLEMENT_SERIAL( IntrinsicArmour, Armour, 1 )
void IntrinsicArmour::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Armour));
	Armour::Serialize( ar );
}
IntrinsicArmour::IntrinsicArmour(int at, int s, int d, PartType pt, CString n ) :
	Armour(s, d, pt, n) { 
	atype = at;
}

IMPLEMENT_SERIAL( Boots, Armour, 1 )
void Boots::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Armour));
	Armour::Serialize( ar );
}
Boots::Boots( int iMat ) {
 	image =  &m_DDImage;
	Images = 1;
	m_iMaterial = iMat;
	special_name = name = CString( "Boots" );
	part = HUMANOIDFEET;
	SetMaterial( iMat );
	CreateBitmap();
}

void Boots::SetMaterial( const int &iMat ) {
	m_iMaterial = iMat;

	switch( m_iMaterial ) {
	case CLOTH:
		SetImageNum( CLOTH, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 3;
		m_iWeight = 4;
		special_name = CString( "Shoes" );
		break;
	case LEATHER:
		SetImageNum( LEATHER, -1 );
		if (m_iModified) break;
		m_iSpeed = 99;
		m_iDamageAbsorption = 3;
		m_iValue = 10;
		m_iWeight = 18;
		special_name = CString( "Leather Boots" );
		break;
	case SNAKESKIN:
		SetImageNum( SNAKESKIN, -1 );
		if (m_iModified) break;
		m_iSpeed = 99;
		m_iDamageAbsorption = 6;
		m_iValue = 30;
		m_iWeight = 13;
		special_name = CString( "Snakeskin Boots" );
		break;
	case SCALE:
	case CHAIN:
		SetImageNum( CHAIN-1, -1 );
		if (m_iModified) break;
		m_iSpeed = 90;
		m_iDamageAbsorption = 8;
		m_iValue = 100;
		m_iWeight = 25;
		special_name = CString( "Chain Boots" );
		break;
	case PLATE:
		SetImageNum( PLATE-1, -1 );
		if (m_iModified) break;
		m_iSpeed = 80;
		m_iDamageAbsorption = 9;
		m_iValue = 300;
		m_iWeight = 40;
		special_name = CString( "Plate Boots" );
		break;
	default:
		SetImageNum( CLOTH, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 3;
		m_iWeight = 4;
		special_name = CString( "Shoes" );
		break;
	}

}

Image Boots::m_DDImage;
Image Boots::m_DDInventoryImage[ ALL_ARMOURS ];

int Boots::CreateBitmap() {
	m_DDImage++;
	for (int i=0; i<ALL_ARMOURS; i++) 
		m_DDInventoryImage[i]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 5, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 15, 14 );
		m_DDImage.SetHotPoint( 8, 10 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BOOTS, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		for (i=0; i<ALL_ARMOURS; i++) {
			m_DDInventoryImage[i].SetCells( 1, 1 );
			m_DDInventoryImage[i].SetSurfaceCnt( 1 );
			m_DDInventoryImage[i].SetSize( 36, 33 );
			m_DDInventoryImage[i].SetHotPoint( 0, 0 );
			m_DDInventoryImage[i].SetShading( 0, 1 );
			switch( i ) {
			case CLOTH:
				m_DDInventoryImage[i].SetImageID( IDB_BOOTS_CLOTH, 0, 1, 0 ); 
				break;
			case LEATHER:
				m_DDInventoryImage[i].SetImageID( IDB_BOOTS_LEATHER, 0, 1, 0 ); 
				break;
			case SNAKESKIN:
				m_DDInventoryImage[i].SetImageID( IDB_BOOTS_SNAKE, 0, 1, 0 ); 
				break;
			case SCALE:
			case CHAIN:
				m_DDInventoryImage[i].SetImageID( IDB_BOOTS_CHAIN, 0, 1, 0 ); 
				break;
			case PLATE:
				m_DDInventoryImage[i].SetImageID( IDB_BOOTS_PLATE, 0, 1, 0 ); 
				break;
			default:
				m_DDInventoryImage[i].SetImageID( IDB_BOOTS_CLOTH, 0, 1, 0 ); 
				break;
			}
			m_DDInventoryImage[i].DirectDrawInit();
		}
	}

	return 1;
}

int Boots::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<ALL_ARMOURS; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<ALL_ARMOURS; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Boots::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage[ m_iMaterial ];
}


IMPLEMENT_SERIAL( Cape, Armour, 1 )
void Cape::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Armour));
	Armour::Serialize( ar );
}
Cape::Cape( int iMat ) {
 	image =  &m_DDImage;
	Images = 1;
	m_iMaterial = iMat;
	part = HUMANOIDBACK;
	SetMaterial( iMat );
	CreateBitmap();
}

void Cape::SetMaterial( const int &iMat ) {
	m_iMaterial = iMat;
	SetImageNum( iMat, -1 );

	switch( m_iMaterial ) {
	case CLOTH:
		m_iSpeed = 98;
		m_iDamageAbsorption = 1;
		m_iValue = 2;
		m_iWeight = 4;
		special_name = CString( "Cloth Cape" );
		break;
	default:
		m_iSpeed = 98;
		m_iDamageAbsorption = 1;
		m_iValue = 2;
		m_iWeight = 4;
		special_name = CString( "Cloth Cape" );
		break;
	}

}
Image Cape::m_DDImage;
int Cape::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 9, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 32, 32 );
		m_DDImage.SetHotPoint( 16, 28 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_CAPE, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

IMPLEMENT_SERIAL( Amulet, Armour, VERSIONABLE_SCHEMA|2 )
void Amulet::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Armour));
	if (nVersion < 2 && ar.IsLoading()) m_iMagicProp = 0;
	Armour::Serialize( ar );
	if (nVersion < 2 && ar.IsLoading() && m_iMaterial==AMULET_OF_PROTECTION) {
		m_iMagicProp = 1;
		if (m_pMagicProp == NULL) {
			m_pMagicProp = new MagicProperties();
			m_pMagicProp->m_szImageName = CString("AmuletOfProtection.bmp");
		}
	}
}

Amulet::Amulet( int iMat ) {
 	image =  &m_DDImage;
	special_name = name = CString( "Necklace" );
	Images = 1;
	m_iMaterial = iMat;
	part = HUMANOIDNECK;
	SetMaterial( iMat );
	CreateBitmap();
}

void Amulet::SetMaterial( const int &iMat ) {
	m_iMaterial = iMat;

	switch( m_iMaterial ) {
	case NECKLACE:
		SetImageNum( 0, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 10;
		m_iWeight = 6;
		if (special_name == CString("Necklace")) special_name = CString( "Gold Necklace" );
		break;
	case AMULET_OF_PROTECTION:
		SetImageNum( 0, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 10;
		m_iValue = 500;
		m_iWeight = 6;
		special_name = CString( "Amulet of Protection" );
		m_iMagicProp = 1;
		if (m_pMagicProp == NULL) {
			m_pMagicProp = new MagicProperties();
			m_pMagicProp->m_szImageName = CString("AmuletOfProtection.bmp");
		}
		break;
	default:
		SetImageNum( 0, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 2;
		m_iWeight = 6;
		special_name = CString( "Necklace" );
		break;
	}

}

Image Amulet::m_DDImage;
Image Amulet::m_DDInventoryImage[ ALL_AMULETS ];

int Amulet::CreateBitmap() {
	m_DDImage++;
	for (int i=0; i<ALL_AMULETS; i++) 
		m_DDInventoryImage[i]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 32, 32 );
		m_DDImage.SetHotPoint( 16, 28 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_AMULET, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		for (i=0; i<ALL_AMULETS; i++) {
			m_DDInventoryImage[i].SetCells( 1, 1 );
			m_DDInventoryImage[i].SetSurfaceCnt( 1 );
			m_DDInventoryImage[i].SetSize( 36, 33 );
			m_DDInventoryImage[i].SetHotPoint( 0, 0 );
			m_DDInventoryImage[i].SetShading( 0, 1 );
			switch( i ) {
			case NECKLACE:
				m_DDInventoryImage[i].SetImageID( IDB_NECKLACE, 0, 1, 0 ); 
				break;
			case NECKLACE2:
				m_DDInventoryImage[i].SetImageID( IDB_NECKLACE2, 0, 1, 0 ); 
				break;
			case AMULET_OF_PROTECTION:
				m_DDInventoryImage[i].SetImageID( IDB_AMULET_OF_PROT, 0, 1, 0 ); 
				break;
			case NECKLACE3:
				m_DDInventoryImage[i].SetImageID( IDB_NECKLACE3, 0, 1, 0 ); 
				break;
			default:
				m_DDInventoryImage[i].SetImageID( IDB_NECKLACE, 0, 1, 0 ); 
				break;
			}
			m_DDInventoryImage[i].DirectDrawInit();
		}
	}

	return 1;
}

int Amulet::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<ALL_AMULETS; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<ALL_AMULETS; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Amulet::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage[ m_iMaterial ];
}


IMPLEMENT_SERIAL( Doggie, Armour, 1 )
void Doggie::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Armour));
	Armour::Serialize( ar );
}
Doggie::Doggie( int iMat ) {
 	image =  &m_DDImage;
	Images = 1;
	special_name = name = CString( "Doggie" );
	m_iMaterial = iMat;
	part = DOGBODY;
	SetMaterial( iMat );
	CreateBitmap();
}

void Doggie::SetMaterial( const int &iMat ) {
	m_iMaterial = iMat;
	SetImageNum( iMat, -1 );

	switch( m_iMaterial ) {
	case CLOTH:
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 3;
		m_iWeight = 6;
		special_name = CString( "Cloth Dog Armour" );
		break;
	case LEATHER:
		m_iSpeed = 95;
		m_iDamageAbsorption = 7;
		m_iValue = 10;
		m_iWeight = 15;
		special_name = CString( "Leather Dog Armour" );
		break;
	case SNAKESKIN:
		m_iSpeed = 95;
		m_iDamageAbsorption = 8;
		m_iValue = 30;
		m_iWeight = 14;
		special_name = CString( "Snakeskin Dog Armour" );
		break;
	case SCALE:
	case CHAIN:
		m_iSpeed = 84;
		m_iDamageAbsorption = 20;
		m_iValue = 100;
		m_iWeight = 30;
		special_name = CString( "Chain Dog Armour" );
		break;
	case PLATE:
		m_iSpeed = 70;
		m_iDamageAbsorption = 30;
		m_iValue = 300;
		m_iWeight = 50;
		special_name = CString( "Plate Dog Armour" );
		break;
	default:
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 3;
		m_iWeight = 6;
		special_name = CString( "Cloth Dog Armour" );
		break;
	}

}
Image Doggie::m_DDImage;
int Doggie::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 9, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 32, 32 );
		m_DDImage.SetHotPoint( 16, 28 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_DOG_ARMOUR, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( DragonArmour, Doggie, VERSIONABLE_SCHEMA|1 )

void DragonArmour::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Boots));
	Doggie::Serialize( ar );

}

DragonArmour::DragonArmour() { 
	image = &Doggie::m_DDImage;
	Images = 1;
	part = DOGBODY;

	m_iSpeed = 100;
	m_iDamageAbsorption = 40;
	m_iValue = 10000;
	m_iWeight = 15;
	m_iMagicProp = 1;
	if (m_pMagicProp == NULL) {
		m_pMagicProp = new MagicProperties();
		m_pMagicProp->m_iMagicProt = 40;
		m_pMagicProp->m_iRegeneration = 10;
		//m_pMagicProp->m_szImageName = CString("Grounders.bmp");
	}

	name = special_name = CString( "DragonArmour" );

	CreateBitmap();
}

void DragonArmour::SetMaterial( const int &iMat ) {
	m_iMaterial = PLATE; // for image
	SetImageNum( PLATE-1, -1 );
}


IMPLEMENT_SERIAL( Gloves, Armour, 1 )
void Gloves::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Armour));
	Armour::Serialize( ar );
}
Gloves::Gloves( int iMat ) { 
 	image =  &m_DDImage;
	Images = 1;
	m_iMaterial = iMat;
	special_name = name = CString( "Gloves" );
	part = HUMANOIDHANDS;
	SetMaterial( iMat );
	CreateBitmap();
}

void Gloves::SetMaterial( const int &iMat ) {
	m_iMaterial = iMat;

	switch( m_iMaterial ) {
	case CLOTH:
		SetImageNum( CLOTH, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 3;
		m_iWeight = 3;
		special_name = CString( "Cloth Gloves" );
		break;
	case LEATHER:
		SetImageNum( LEATHER, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 2;
		m_iValue = 10;
		m_iWeight = 7;
		special_name = CString( "Leather Gloves" );
		break;
	case SNAKESKIN:
		SetImageNum( SNAKESKIN, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 4;
		m_iValue = 30;
		m_iWeight = 6;
		special_name = CString( "Snakeskin Gloves" );
		break;
	case SCALE:
	case CHAIN:
		SetImageNum( CHAIN-1, -1 );
		if (m_iModified) break;
		m_iSpeed = 95;
		m_iDamageAbsorption = 7;
		m_iValue = 100;
		m_iWeight = 13;
		special_name = CString( "Chain Gloves" );
		break;
	case PLATE:
		SetImageNum( PLATE-1, -1 );
		if (m_iModified) break;
		m_iSpeed = 90;
		m_iDamageAbsorption = 8;
		m_iValue = 300;
		m_iWeight = 18;
		special_name = CString( "Plate Gloves" );
		break;
	default:
		SetImageNum( CLOTH, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 3;
		m_iWeight = 1;
		special_name = CString( "Cloth Gloves" );
		break;
	}

}

Image Gloves::m_DDImage;
Image Gloves::m_DDInventoryImage[ ALL_ARMOURS ];
int Gloves::CreateBitmap() {
	m_DDImage++;
	for (int i=0; i<ALL_ARMOURS; i++) 
		m_DDInventoryImage[i]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 5, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 15, 12 );
		m_DDImage.SetHotPoint( 7, 6 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_GLOVES, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		for (i=0; i<ALL_ARMOURS; i++) {
			m_DDInventoryImage[i].SetCells( 1, 1 );
			m_DDInventoryImage[i].SetSurfaceCnt( 1 );
			m_DDInventoryImage[i].SetSize( 36, 33 );
			m_DDInventoryImage[i].SetHotPoint( 0, 0 );
			m_DDInventoryImage[i].SetShading( 0, 1 );
			switch( i ) {
			case CLOTH:
				m_DDInventoryImage[i].SetImageID( IDB_GLOVES_CLOTH, 0, 1, 0 ); 
				break;
			case LEATHER:
				m_DDInventoryImage[i].SetImageID( IDB_GLOVES_LEATHER, 0, 1, 0 ); 
				break;
			case SNAKESKIN:
				m_DDInventoryImage[i].SetImageID( IDB_GLOVES_SNAKE, 0, 1, 0 ); 
				break;
			case SCALE:
			case CHAIN:
				m_DDInventoryImage[i].SetImageID( IDB_GLOVES_CHAIN, 0, 1, 0 ); 
				break;
			case PLATE:
				m_DDInventoryImage[i].SetImageID( IDB_GLOVES_PLATE, 0, 1, 0 ); 
				break;
			default:
				m_DDInventoryImage[i].SetImageID( IDB_GLOVES_CLOTH, 0, 1, 0 ); 
				break;
			}
			m_DDInventoryImage[i].DirectDrawInit();
		}
	}

	return 1;
}

int Gloves::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<ALL_ARMOURS; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<ALL_ARMOURS; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Gloves::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage[ m_iMaterial ];
}


IMPLEMENT_SERIAL( Helm, Armour, 1 )
void Helm::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Armour));
	Armour::Serialize( ar );
}
Helm::Helm( int iMat ) {
 	image =  &m_DDImage;
	Images = 1;
	m_iMaterial = iMat;
	special_name = name = CString( "Helm" );
	part = HUMANOIDHEAD;
	SetMaterial( iMat );
	CreateBitmap();
}

void Helm::SetMaterial( const int &iMat ) {
	m_iMaterial = iMat;

	switch( m_iMaterial ) {
	case CLOTH:
		SetImageNum( CLOTH, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 3;
		m_iWeight = 3;
		special_name = CString( "Hat" );
		break;
	case LEATHER:
		SetImageNum( LEATHER, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 2;
		m_iValue = 10;
		m_iWeight = 15;
		special_name = CString( "Leather Helm" );
		break;
	case SNAKESKIN:
		SetImageNum( SNAKESKIN, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 4;
		m_iValue = 30;
		m_iWeight = 10;
		special_name = CString( "Snakeskin Helm" );
		break;
	case SCALE:
	case CHAIN:
		SetImageNum( CHAIN-1, -1 );
		if (m_iModified) break;
		m_iSpeed = 93;
		m_iDamageAbsorption = 8;
		m_iValue = 100;
		m_iWeight = 20;
		special_name = CString( "Chain Helm" );
		break;
	case PLATE:
		SetImageNum( PLATE-1, -1 );
		if (m_iModified) break;
		m_iSpeed = 90;
		m_iDamageAbsorption = 9;
		m_iValue = 300;
		m_iWeight = 30;
		special_name = CString( "Plate Helm" );
		break;
	default:
		SetImageNum( CLOTH, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 3;
		m_iWeight = 1;
		special_name = CString( "Hat" );
		break;
	}

}

Image Helm::m_DDImage;
Image Helm::m_DDInventoryImage[ ALL_ARMOURS ];
int Helm::CreateBitmap() {
	m_DDImage++;
	for (int i=0; i<ALL_ARMOURS; i++) 
		m_DDInventoryImage[i]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 5, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 22, 19 );
		m_DDImage.SetHotPoint( 11, 12 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_HELM, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		for (i=0; i<ALL_ARMOURS; i++) {
			m_DDInventoryImage[i].SetCells( 1, 1 );
			m_DDInventoryImage[i].SetSurfaceCnt( 1 );
			m_DDInventoryImage[i].SetSize( 36, 33 );
			m_DDInventoryImage[i].SetHotPoint( 0, 0 );
			m_DDInventoryImage[i].SetShading( 0, 1 );
			switch( i ) {
			case CLOTH:
				m_DDInventoryImage[i].SetImageID( IDB_HELM_CLOTH, 0, 1, 0 ); 
				break;
			case LEATHER:
				m_DDInventoryImage[i].SetImageID( IDB_HELM_LEATHER, 0, 1, 0 ); 
				break;
			case SNAKESKIN:
				m_DDInventoryImage[i].SetImageID( IDB_HELM_SNAKE, 0, 1, 0 ); 
				break;
			case SCALE:
			case CHAIN:
				m_DDInventoryImage[i].SetImageID( IDB_HELM_CHAIN, 0, 1, 0 ); 
				break;
			case PLATE:
				m_DDInventoryImage[i].SetImageID( IDB_HELM_PLATE, 0, 1, 0 ); 
				break;
			default:
				m_DDInventoryImage[i].SetImageID( IDB_HELM_CLOTH, 0, 1, 0 ); 
				break;
			}
			m_DDInventoryImage[i].DirectDrawInit();
		}
	}

	return 1;
}

int Helm::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<ALL_ARMOURS; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<ALL_ARMOURS; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Helm::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage[ m_iMaterial ];
}



Image Leggings::m_DDImage;
Image Leggings::m_DDInventoryImage[ ALL_ARMOURS ];
IMPLEMENT_SERIAL( Leggings, Armour, 1 )
void Leggings::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Armour));
	Armour::Serialize( ar );
}
Leggings::Leggings( int iMat ) {
 	image =  &m_DDImage;
	Images = 1;
	m_iMaterial = iMat;
	special_name = name = CString( "Leggings" );
	part = HUMANOIDLEGS;
	SetMaterial( iMat );
	CreateBitmap();
}

void Leggings::SetMaterial( const int &iMat ) {
	m_iMaterial = iMat;

	switch( m_iMaterial ) {
	case CLOTH:
		SetImageNum( CLOTH, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 3;
		m_iWeight = 5;
		special_name = CString( "Cloth Leggings" );
		break;
	case LEATHER:
		SetImageNum( LEATHER, -1 );
		if (m_iModified) break;
		m_iSpeed = 95;
		m_iDamageAbsorption = 5;
		m_iValue = 10;
		m_iWeight = 20;
		special_name = CString( "Leather Leggings" );
		break;
	case SNAKESKIN:
		SetImageNum( SNAKESKIN, -1 );
		if (m_iModified) break;
		m_iSpeed = 95;
		m_iDamageAbsorption = 8;
		m_iValue = 30;
		m_iWeight = 15;
		special_name = CString( "Snakeskin Leggings" );
		break;
	case SCALE:
	case CHAIN:
		SetImageNum( CHAIN-1, -1 );
		if (m_iModified) break;
		m_iSpeed = 86;
		m_iDamageAbsorption = 15;
		m_iValue = 100;
		m_iWeight = 26;
		special_name = CString( "Chain Leggings" );
		break;
	case PLATE:
		SetImageNum( PLATE-1, -1 );
		if (m_iModified) break;
		m_iSpeed = 80;
		m_iDamageAbsorption = 20;
		m_iValue = 300;
		m_iWeight = 30;
		special_name = CString( "Plate Leggings" );
		break;
	default:
		SetImageNum( CLOTH, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 2;
		m_iWeight = 2;
		special_name = CString( "Cloth Leggings" );
		break;
	}

}

int Leggings::CreateBitmap() {
	m_DDImage++;
	for (int i=0; i<ALL_ARMOURS; i++) 
		m_DDInventoryImage[i]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 5, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 42, 28 );
		m_DDImage.SetHotPoint( 24, 11 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_LEGGINGS, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		for (i=0; i<ALL_ARMOURS; i++) {
			m_DDInventoryImage[i].SetCells( 1, 1 );
			m_DDInventoryImage[i].SetSurfaceCnt( 1 );
			m_DDInventoryImage[i].SetSize( 36, 33 );
			m_DDInventoryImage[i].SetHotPoint( 0, 0 );
			m_DDInventoryImage[i].SetShading( 0, 1 );
			switch( i ) {
			case CLOTH:
				m_DDInventoryImage[i].SetImageID( IDB_PANTS_CLOTH, 0, 1, 0 ); 
				break;
			case LEATHER:
				m_DDInventoryImage[i].SetImageID( IDB_PANTS_LEATHER, 0, 1, 0 ); 
				break;
			case SNAKESKIN:
				m_DDInventoryImage[i].SetImageID( IDB_PANTS_SNAKE, 0, 1, 0 ); 
				break;
			case SCALE:
			case CHAIN:
				m_DDInventoryImage[i].SetImageID( IDB_PANTS_CHAIN, 0, 1, 0 ); 
				break;
			case PLATE:
				m_DDInventoryImage[i].SetImageID( IDB_PANTS_PLATE, 0, 1, 0 ); 
				break;
			default:
				m_DDInventoryImage[i].SetImageID( IDB_PANTS_CLOTH, 0, 1, 0 ); 
				break;
			}
			m_DDInventoryImage[i].DirectDrawInit();
		}
	}

	return 1;
}

int Leggings::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<ALL_ARMOURS; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<ALL_ARMOURS; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Leggings::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage[ m_iMaterial ];
}


IMPLEMENT_SERIAL( HotPants, Leggings, VERSIONABLE_SCHEMA|2 )

void HotPants::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Leggings));
	if (nVersion < 2 && ar.IsLoading()) m_iMagicProp = 0;
	Leggings::Serialize( ar );
	if (nVersion < 2 && ar.IsLoading()) {
		m_iMagicProp = 1;
		if (m_pMagicProp == NULL) {
			m_pMagicProp = new MagicProperties();
			m_pMagicProp->m_iColdProt = 70;
			m_pMagicProp->m_szImageName = CString("HotPants.bmp");
		}
	}
}

HotPants::HotPants() { 
	image = &Leggings::m_DDImage;
	Images = 1;
	part = HUMANOIDLEGS;

	m_iSpeed = 100;
	m_iDamageAbsorption = 25;
	m_iValue = 4000;
	m_iWeight = 20;
	m_iMagicProp = 1;
	m_iModified = 1;
	if (m_pMagicProp == NULL) {
		m_pMagicProp = new MagicProperties();
		m_pMagicProp->m_iFireProt = 70;
		m_pMagicProp->m_szImageName = CString("HotPants.bmp");
	}

	name = special_name = CString( "'HotPants'" );

	CreateBitmap();
}

void HotPants::SetMaterial( const int &iMat ) {
	m_iMaterial = PLATE; // for image
	SetImageNum( PLATE-1, -1 );
}


IMPLEMENT_SERIAL( Ring, Armour, VERSIONABLE_SCHEMA|3 )
void Ring::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Armour));
	if (nVersion < 2 && ar.IsLoading()) m_iMagicProp = 0;
	Armour::Serialize( ar );
	if (nVersion < 2 && ar.IsLoading() && m_iMaterial==RING_OF_PROTECTION) {
		m_iMagicProp = 1;
		if (m_pMagicProp == NULL) {
			m_pMagicProp = new MagicProperties();
			m_pMagicProp->m_szImageName = CString("RingOfProtection.bmp");
		}
	}
	if (ar.IsStoring()) {
		int iPart = (int) part;;
		ar << part;
	} else {
		if (nVersion >=3) {
			int iPart;
			ar >> iPart;
			part = (PartType) iPart;
		}
	}
}


Ring::Ring( int iMat ) {
 	image =  &m_DDImage;
	Images = 1;
	m_iMaterial = iMat;
	special_name = name = CString("Ring");
	part = HUMANOIDFINGERL;
	SetMaterial( iMat );
	CreateBitmap();
}

void Ring::SetMaterial( const int &iMat ) {
	m_iMaterial = iMat;

	switch( m_iMaterial ) {
	case RING:
		SetImageNum( 0, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 10;
		m_iWeight = 1;
		special_name = CString( "Gold Ring" );
		break;
	case RING_OF_PROTECTION:
		SetImageNum( 0, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 10;
		m_iValue = 1000;
		m_iWeight = 1;
		m_iMagicProp = 1;
		if (m_pMagicProp == NULL) {
			m_pMagicProp = new MagicProperties();
			m_pMagicProp->m_szImageName = CString("RingOfProtection.bmp");
		}
		special_name = CString( "Ring of Protection" );
		break;
	default:
		SetImageNum( 0, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 2;
		m_iWeight = 1;
		special_name = CString( "Ring" );
		break;
	}

}

Image Ring::m_DDImage;
Image Ring::m_DDInventoryImage[ ALL_RINGS ];

int Ring::CreateBitmap() {
	m_DDImage++;
	for (int i=0; i<ALL_RINGS; i++) 
		m_DDInventoryImage[i]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 6, 5 );
		m_DDImage.SetHotPoint( 3, 3 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_RINGS, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		for (i=0; i<ALL_RINGS; i++) {
			m_DDInventoryImage[i].SetCells( 1, 1 );
			m_DDInventoryImage[i].SetSurfaceCnt( 1 );
			m_DDInventoryImage[i].SetSize( 36, 33 );
			m_DDInventoryImage[i].SetHotPoint( 0, 0 );
			m_DDInventoryImage[i].SetShading( 0, 1 );
			switch( i ) {
			case RING_OF_PROTECTION:
				m_DDInventoryImage[i].SetImageID( IDB_RING_OF_PROT, 0, 1, 0 ); 
				break;
			default:
				m_DDInventoryImage[i].SetImageID( IDB_RING, 0, 1, 0 ); 
				break;
			}
			m_DDInventoryImage[i].DirectDrawInit();
		}
	}

	return 1;
}

int Ring::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<ALL_RINGS; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<ALL_RINGS; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Ring::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage[ m_iMaterial ];
}



IMPLEMENT_SERIAL( Shield, Armour, 1 )
void Shield::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Armour));
	Armour::Serialize( ar );
}
Shield::Shield( int iMat ) {
 	image =  &m_DDImage;
	Images = 1;
	special_name = name = CString("Shield");

	m_iMaterial = iMat;
	part = HUMANOIDSHIELD;
	SetMaterial( iMat );
	CreateBitmap();
}

void Shield::SetMaterial( const int &iMat ) {
	m_iMaterial = iMat;

	switch( m_iMaterial ) {
	case SMALL_WOOD:
		SetImageNum( SMALL_WOOD, -1 );
		if (m_iModified) break;
		m_iSpeed = 98;
		m_iDamageAbsorption = 2;
		m_iValue = 10;
		m_iWeight = 8;
		special_name = CString( "Small Wooden Shield" );
		break;
	case LARGE_WOOD:
		SetImageNum( LARGE_WOOD, -1 );
		if (m_iModified) break;
		m_iSpeed = 95;
		m_iDamageAbsorption = 4;
		m_iValue = 30;
		m_iWeight = 10;
		special_name = CString( "Large Wooden Shield" );
		break;
	case SNAKESKIN:
		SetImageNum( SNAKESKIN, -1 );
		if (m_iModified) break;
		m_iSpeed = 95;
		m_iDamageAbsorption = 5;
		m_iValue = 50;
		m_iWeight = 6;
		special_name = CString( "Snakeskin Shield" );
		break;
	case SMALL_METAL:
		SetImageNum( SMALL_METAL, -1 );
		if (m_iModified) break;
		m_iSpeed = 90;
		m_iDamageAbsorption = 7;
		m_iValue = 100;
		m_iWeight = 14;
		special_name = CString( "Small Metal Shield" );
		break;
	case LARGE_METAL:
		SetImageNum( LARGE_METAL, -1 );
		if (m_iModified) break;
		m_iSpeed = 87;
		m_iDamageAbsorption = 10;
		m_iValue = 300;
		m_iWeight = 16;
		special_name = CString( "Large Metal Shield" );
		break;
	default:
		SetImageNum( SMALL_WOOD, -1 );
		if (m_iModified) break;
		m_iSpeed = 98;
		m_iDamageAbsorption = 2;
		m_iValue = 10;
		m_iWeight = 8;
		special_name = CString( "Small Wooden Shield" );
		break;
	}

}

Image Shield::m_DDImage;
Image Shield::m_DDInventoryImage[ ALL_ARMOURS ];
int Shield::CreateBitmap() {
	m_DDImage++;
	for (int i=0; i<ALL_ARMOURS; i++) 
		m_DDInventoryImage[i]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 5, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 36, 18 );
		m_DDImage.SetHotPoint( 20, 9 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SHIELD, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		for (i=0; i<ALL_ARMOURS; i++) {
			m_DDInventoryImage[i].SetCells( 1, 1 );
			m_DDInventoryImage[i].SetSurfaceCnt( 1 );
			m_DDInventoryImage[i].SetSize( 36, 33 );
			m_DDInventoryImage[i].SetHotPoint( 0, 0 );
			m_DDInventoryImage[i].SetShading( 0, 1 );
			switch( i ) {
			case SMALL_WOOD:
				m_DDInventoryImage[i].SetImageID( IDB_SHIELD_SMALL_WOOD, 0, 1, 0 ); 
				break;
			case LARGE_WOOD:
				m_DDInventoryImage[i].SetImageID( IDB_SHIELD_LARGE_WOOD, 0, 1, 0 ); 
				break;
			case SNAKESKIN:
				m_DDInventoryImage[i].SetImageID( IDB_SHIELD_SNAKE, 0, 1, 0 ); 
				break;
			case SMALL_METAL:
				m_DDInventoryImage[i].SetImageID( IDB_SHIELD_SMALL_METAL, 0, 1, 0 ); 
				break;
			case LARGE_METAL:
				m_DDInventoryImage[i].SetImageID( IDB_SHIELD_LARGE_METAL, 0, 1, 0 ); 
				break;
			default:
				m_DDInventoryImage[i].SetImageID( IDB_SHIELD_SMALL_WOOD, 0, 1, 0 ); 
				break;
			}
			m_DDInventoryImage[i].DirectDrawInit();
		}
	}

	return 1;
}

int Shield::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<ALL_ARMOURS; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<ALL_ARMOURS; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Shield::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage[ m_iMaterial ];
}


IMPLEMENT_SERIAL( Shirt, Armour, 1 )

void Shirt::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Armour));
	Armour::Serialize( ar );
}
Shirt::Shirt( int iMat ) { 
 	image =  &m_DDImage;
	Images = 1;
	m_iMaterial = iMat;
	special_name = name = CString( "Shirt" );
	part = HUMANOIDCHEST;
	SetMaterial( iMat );
	CreateBitmap();
}

void Shirt::SetMaterial( const int &iMat ) {
	m_iMaterial = iMat;

	switch( m_iMaterial ) {
	case CLOTH:
		SetImageNum( CLOTH, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 3;
		m_iWeight = 8;
		special_name = CString( "Cloth Shirt" );
		break;
	case LEATHER:
		SetImageNum( LEATHER, -1 );
		if (m_iModified) break;
		m_iSpeed = 95;
		m_iDamageAbsorption = 3;
		m_iValue = 10;
		m_iWeight = 16;
		special_name = CString( "Leather Shirt" );
		break;
	case SNAKESKIN:
		SetImageNum( SNAKESKIN, -1 );
		if (m_iModified) break;
		m_iSpeed = 95;
		m_iDamageAbsorption = 6;
		m_iValue = 30;
		m_iWeight = 12;
		special_name = CString( "Snakeskin Shirt" );
		break;
	case SCALE:
	case CHAIN:
		SetImageNum( CHAIN-1, -1 );
		if (m_iModified) break;
		m_iSpeed = 90;
		m_iDamageAbsorption = 15;
		m_iValue = 100;
		m_iWeight = 40;
		special_name = CString( "Chain Shirt" );
		break;
	case PLATE:
		SetImageNum( PLATE-1, -1 );
		if (m_iModified) break;
		m_iSpeed = 85;
		m_iDamageAbsorption = 20;
		m_iValue = 300;
		m_iWeight = 60;
		special_name = CString( "Plate Shirt" );
		break;
	default:
		SetImageNum( CLOTH, -1 );
		if (m_iModified) break;
		m_iSpeed = 100;
		m_iDamageAbsorption = 1;
		m_iValue = 2;
		m_iWeight = 1;
		special_name = CString( "Cloth Shirt" );
		break;
	}

}
Image Shirt::m_DDImage;
Image Shirt::m_DDInventoryImage[ ALL_ARMOURS ];
int Shirt::CreateBitmap() {
	m_DDImage++;
	for (int i=0; i<ALL_ARMOURS; i++) 
		m_DDInventoryImage[i]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 5, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 32, 16 );
		m_DDImage.SetHotPoint( 16, 8 );
		for (i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SHIRT, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		for (i=0; i<ALL_ARMOURS; i++) {
			m_DDInventoryImage[i].SetCells( 1, 1 );
			m_DDInventoryImage[i].SetSurfaceCnt( 1 );
			m_DDInventoryImage[i].SetSize( 36, 33 );
			m_DDInventoryImage[i].SetHotPoint( 0, 0 );
			m_DDInventoryImage[i].SetShading( 0, 1 );
			switch( i ) {
			case CLOTH:
				m_DDInventoryImage[i].SetImageID( IDB_SHIRT_CLOTH, 0, 1, 0 ); 
				break;
			case LEATHER:
				m_DDInventoryImage[i].SetImageID( IDB_SHIRT_LEATHER, 0, 1, 0 ); 
				break;
			case SNAKESKIN:
				m_DDInventoryImage[i].SetImageID( IDB_SHIRT_SNAKE, 0, 1, 0 ); 
				break;
			case SCALE:
			case CHAIN:
				m_DDInventoryImage[i].SetImageID( IDB_SHIRT_CHAIN, 0, 1, 0 ); 
				break;
			case PLATE:
				m_DDInventoryImage[i].SetImageID( IDB_SHIRT_PLATE, 0, 1, 0 ); 
				break;
			default:
				m_DDInventoryImage[i].SetImageID( IDB_SHIRT_CLOTH, 0, 1, 0 ); 
				break;
			}
			m_DDInventoryImage[i].DirectDrawInit();
		}
	}

	return 1;
}

int Shirt::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<ALL_ARMOURS; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<ALL_ARMOURS; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Shirt::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage[ m_iMaterial ];
}



IMPLEMENT_SERIAL( HeartOfIce, Shirt, VERSIONABLE_SCHEMA|2 )

void HeartOfIce::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Shirt));
	if (nVersion < 2 && ar.IsLoading()) m_iMagicProp = 0;
	Shirt::Serialize( ar );
	if (nVersion < 2 && ar.IsLoading()) {
		m_iMagicProp = 1;
		if (m_pMagicProp == NULL) {
			m_pMagicProp = new MagicProperties();
			m_pMagicProp->m_iColdProt = 70;
			m_pMagicProp->m_szImageName = CString("HeartOfIce.bmp");
		}
	}
}

HeartOfIce::HeartOfIce() { 
	image = &Shirt::m_DDImage;
	Images = 1;
	part = HUMANOIDCHEST;

	m_iSpeed = 100;
	m_iDamageAbsorption = 25;
	m_iValue = 4000;
	m_iWeight = 30;
	m_iMagicProp = 1;
	m_iModified = 1;
	if (m_pMagicProp == NULL) {
		m_pMagicProp = new MagicProperties();
		m_pMagicProp->m_iColdProt = 70;
		m_pMagicProp->m_szImageName = CString("HeartOfIce.bmp");
	}

	name = special_name = CString( "'Heart of Ice' Shirt" );

	CreateBitmap();
}

void HeartOfIce::SetMaterial( const int &iMat ) {
	m_iMaterial = PLATE; // for image
	SetImageNum( PLATE-1, -1 );
}


IMPLEMENT_SERIAL( Grounders, Boots, VERSIONABLE_SCHEMA|1 )

void Grounders::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Boots));
	Boots::Serialize( ar );

	if (m_pMagicProp != NULL) {
		if (m_pMagicProp->m_iColdProt == 70) {
			m_pMagicProp->m_iColdProt = 0;
			m_pMagicProp->m_iGrounded = 70;
		}
	}
}

Grounders::Grounders() { 
	image = &Boots::m_DDImage;
	Images = 1;
	part = HUMANOIDFEET;

	m_iSpeed = 100;
	m_iDamageAbsorption = 12;
	m_iValue = 4000;
	m_iWeight = 15;
	m_iMagicProp = 1;
	m_iModified = 1;
	if (m_pMagicProp == NULL) {
		m_pMagicProp = new MagicProperties();
		m_pMagicProp->m_iGrounded = 70;
		m_pMagicProp->m_szImageName = CString("Grounders.bmp");
	}

	name = special_name = CString( "'Grounders' Boots" );

	CreateBitmap();
}

void Grounders::SetMaterial( const int &iMat ) {
	m_iMaterial = PLATE; // for image
	SetImageNum( PLATE-1, -1 );
}


IMPLEMENT_SERIAL( DancingShoes, Boots, VERSIONABLE_SCHEMA|1 )

void DancingShoes::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Boots));
	Boots::Serialize( ar );

	if (m_pMagicProp != NULL) {
		if (m_pMagicProp->m_iColdProt == 70) {
			m_pMagicProp->m_iColdProt = 0;
			m_pMagicProp->m_iGrounded = 70;
		}
	}
}

DancingShoes::DancingShoes() { 
	image = &Boots::m_DDImage;
	Images = 1;
	part = HUMANOIDFEET;

	m_iSpeed = 100;
	m_iDamageAbsorption = 2;
	m_iValue = 2000;
	m_iWeight = 5;
	m_iMagicProp = 1;
	m_iModified = 1;
	if (m_pMagicProp == NULL) {
		m_pMagicProp = new MagicProperties();
		m_pMagicProp->m_iDex = 15;
		//m_pMagicProp->m_szImageName = CString("DancingShoes.bmp");
	}

	name = special_name = CString( "Dancing Shoes" );

	CreateBitmap();
}

void DancingShoes::SetMaterial( const int &iMat ) {
	m_iMaterial = CLOTH; // for image
	SetImageNum( CLOTH, -1 );
}


IMPLEMENT_SERIAL( GlovesOfPower, Gloves, VERSIONABLE_SCHEMA|1 )

void GlovesOfPower::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Gloves));
	Gloves::Serialize( ar );
}

GlovesOfPower::GlovesOfPower() { 
	image = &Gloves::m_DDImage;
	Images = 1;
	part = HUMANOIDHANDS;

	m_iSpeed = 100;
	m_iDamageAbsorption = 5;
	m_iValue = 1000;
	m_iWeight = 3;
	m_iMagicProp = 1;
	m_iModified = 1;
	if (m_pMagicProp == NULL) {
		m_pMagicProp = new MagicProperties();
		m_pMagicProp->m_iRegeneration = 5;
		m_pMagicProp->m_iPoison = -20;
		m_pMagicProp->m_iStr = 10;
		//m_pMagicProp->m_szImageName = CString("Grounders.bmp");
	}

	name = special_name = CString( "Gloves of Power" );

	CreateBitmap();
}

void GlovesOfPower::SetMaterial( const int &iMat ) {
	m_iMaterial = PLATE; // for image
	SetImageNum( PLATE-1, -1 );
}


IMPLEMENT_SERIAL( HelmOfInsightMinor, Helm, VERSIONABLE_SCHEMA|1 )

void HelmOfInsightMinor::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Helm));
	Helm::Serialize( ar );
}

HelmOfInsightMinor::HelmOfInsightMinor() { 
	image = &Helm::m_DDImage;
	Images = 1;
	part = HUMANOIDHEAD;

	m_iSpeed = 100;
	m_iDamageAbsorption = 10;
	m_iValue = 1000;
	m_iWeight = 20;
	m_iMagicProp = 1;
	m_iModified = 1;
	if (m_pMagicProp == NULL) {
		m_pMagicProp = new MagicProperties();
		m_pMagicProp->m_iInt = 10;
		//m_pMagicProp->m_szImageName = CString("Grounders.bmp");
	}

	name = special_name = CString( "Helm of Minor Insight" );

	CreateBitmap();
}

void HelmOfInsightMinor::SetMaterial( const int &iMat ) {
	m_iMaterial = PLATE; // for image
	SetImageNum( PLATE-1, -1 );
}


IMPLEMENT_SERIAL( HelmOfInsightMajor, Helm, VERSIONABLE_SCHEMA|1 )

void HelmOfInsightMajor::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Helm));
	Helm::Serialize( ar );
}

HelmOfInsightMajor::HelmOfInsightMajor() { 
	image = &Helm::m_DDImage;
	Images = 1;
	part = HUMANOIDHEAD;

	m_iSpeed = 100;
	m_iDamageAbsorption = 10;
	m_iValue = 3000;
	m_iWeight = 20;
	m_iMagicProp = 1;
	m_iModified = 1;
	if (m_pMagicProp == NULL) {
		m_pMagicProp = new MagicProperties();
		m_pMagicProp->m_iInt = 20;
		//m_pMagicProp->m_iMindSense = 20;
		//m_pMagicProp->m_szImageName = CString("Grounders.bmp");
	}

	name = special_name = CString( "Helm of Major Insight" );

	CreateBitmap();
}

void HelmOfInsightMajor::SetMaterial( const int &iMat ) {
	m_iMaterial = PLATE; // for image
	SetImageNum( PLATE-1, -1 );
}

