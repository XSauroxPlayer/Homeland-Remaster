#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"
#include <afx.h> 
#include "object.h"
#include "bitmap.h"

#include "manip.h"
#include "useable.h"
#include "weapon.h"
#include "Globals.h"
#include "MagicProperties.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CObList weaponlist;

Object * GetWeapon( int wtype ) {
	POSITION pos = weaponlist.GetHeadPosition();
	for (; pos!=NULL; weaponlist.GetNext( pos )) {
      Weapon *w = (Weapon *) weaponlist.GetAt( pos );
      if ( w->WType() == wtype ) return w;
	}
	return NULL;
}

IMPLEMENT_SERIAL( Weapon, Useable, VERSIONABLE_SCHEMA|3 )
void Weapon::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Useable));
	Useable::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iSpeed << m_iRange << m_iDamRange << m_iDamBase;
		ar << m_iStun;
		ar << m_iToHit;
	} else {
		if (nVersion > 1) {
			ar >> m_iSpeed >> m_iRange >> m_iDamRange >> m_iDamBase;
			ar >> m_iStun;
		}
		if (nVersion > 2) ar >> m_iToHit;
	}
}

Weapon::Weapon(int iSpeed, int iDamRange, int iDamBase, int iRange, 
			   int iStun, CString n, int iDamType ): 
	Useable(n) { 
	m_iSpeed = iSpeed;
	m_iDamRange = iDamRange;
	m_iDamBase = iDamBase;
	m_iRange = iRange;
	m_iStun = iStun;
	m_iUseType = SR; // Most Weapons are Short Range;
	m_iDamageType = iDamType; // normal damage
	m_iToHit = 0;
} 

CString Weapon::GetDesc() {
	CString szDesc( GetSpecialName() ), szMore;
	szMore.Format( "\nSpeed: %d", m_iSpeed );  szDesc += szMore;
	szMore.Format( "\nDam: %d-%d", m_iDamBase, m_iDamBase + m_iDamRange );
		szDesc += szMore;
	szMore.Format( "\nWeight: %d", m_iWeight );  szDesc += szMore;
	szMore.Format( "\nStun: %d", m_iStun );  szDesc += szMore;
	szMore.Format( "\nBonus To Hit: %d", m_iToHit );  szDesc += szMore;
	return szDesc;
}

#include "WeaponProp.h"

int Weapon::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CWeaponProp *pWeapon = new CWeaponProp();
	pWeapon->m_iSpeed = m_iSpeed;
	pWeapon->m_iDamBase = m_iDamBase;
	pWeapon->m_iDamRange = m_iDamRange;
	pWeapon->m_iStun = m_iStun;
	pWeapon->m_iToHit = m_iToHit;
	propSheet.AddPage( pWeapon );
	propSheet.SetActivePage( propSheet.GetPageIndex( pWeapon ) );

	return 1;
}

int Weapon::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CWeaponProp *pWeapon = (CWeaponProp *) propSheet.GetPage( 0 );
	m_iSpeed = pWeapon->m_iSpeed;
	m_iDamBase = pWeapon->m_iDamBase;
	m_iDamRange = pWeapon->m_iDamRange;
	m_iStun = pWeapon->m_iStun;
	m_iToHit = pWeapon->m_iToHit;

	propSheet.RemovePage( 0 );
	delete pWeapon;

	return 1;
}



IMPLEMENT_SERIAL( IntrinsicWeapon, Weapon, 1 )
void IntrinsicWeapon::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}

IntrinsicWeapon::IntrinsicWeapon(WeaponType wt, int s, int iDamRange, int iDamBase,  
	int r, int iStun, CString n, int iDamType) : Weapon(s, iDamRange, iDamBase, r, iStun, n, iDamType) {
	wtype = wt;
}


IMPLEMENT_SERIAL( Axe, Weapon, 1 )
void Axe::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
Axe::Axe() : Weapon(100, 10, 3, 3, 50, "Axe") { 
	image =  &m_DDImage;
	Images = 1;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) ); 
	m_iValue = 5;
	m_iWeight = 15;
	CreateBitmap();
} 
Image Axe::m_DDImage, Axe::m_DDInventoryImage;
int Axe::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 15, 17 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_AXE2, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_AXE2, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

int Axe::RemoveBitmap() {
	m_DDImage--;
	m_DDInventoryImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDInventoryImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Axe::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage;
}


IMPLEMENT_SERIAL( AxeBattle, Weapon, 1 )
void AxeBattle::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
AxeBattle::AxeBattle() : Weapon(100, 10, 5, 3, 50, "Axe, Battle") { 
	image =  &m_DDImage;
	Images = 1;
	m_iWeight = 20;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) ); 
	m_iValue = 5;
	CreateBitmap();
} 
Image AxeBattle::m_DDImage, AxeBattle::m_DDInventoryImage;
int AxeBattle::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 36, 33 );
		m_DDImage.SetHotPoint( 16, 17 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_AXE_BATTLE2, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_AXE_BATTLE2, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

int AxeBattle::RemoveBitmap() {
	m_DDImage--;
	m_DDInventoryImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDInventoryImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *AxeBattle::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage;
}


IMPLEMENT_SERIAL( IceBreaker, AxeBattle, VERSIONABLE_SCHEMA|2 )
void IceBreaker::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(AxeBattle));
	if (nVersion < 2 && ar.IsLoading()) m_iMagicProp = 0;
	AxeBattle::Serialize( ar );
	if (nVersion < 2 && ar.IsLoading()) {
		m_iMagicProp = 1;
		if (m_pMagicProp == NULL) {
			m_pMagicProp = new MagicProperties();
			m_pMagicProp->m_iColdDamage = 70;
			m_pMagicProp->m_szImageName = CString("IceBreaker.bmp");
		}
	}

}

IceBreaker::IceBreaker() : AxeBattle() { 
	// gotta set things by hand
	name = special_name = CString("IceBreaker");

	m_iSpeed = 100;
	m_iDamRange = 30;
	m_iDamBase = 8;
	m_iRange = 50;
	m_iStun = 20;

	image =  &AxeBattle::m_DDImage;
	Images = 1;
	m_iWeight = 8;
	m_iValue = 1500;
	CreateBitmap();

	m_iMagicProp = 1;
	m_pMagicProp = new MagicProperties();
	m_pMagicProp->m_iColdDamage = 70;
	m_pMagicProp->m_szImageName = CString("IceBreaker.bmp");
} 


IMPLEMENT_SERIAL( Dagger, Weapon, 1 )
void Dagger::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
Dagger::Dagger() : Weapon(100, 5, 2, 3, 20, "Dagger") { 
	image =  &m_DDImage;
	Images = 1;
	m_iWeight = 8;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) ); 
	m_iValue = 5;
	CreateBitmap();
} 
Image Dagger::m_DDImage;
Image Dagger::m_DDInventoryImage[2];
int Dagger::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage[0]++;
	m_DDInventoryImage[1]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 16 );
		m_DDImage.SetHotPoint( 8, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_DAGGER, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage[0].SetCells( 1, 1 );
		m_DDInventoryImage[0].SetSurfaceCnt( 1 );
		m_DDInventoryImage[0].SetSize( 36, 33 );
		m_DDInventoryImage[0].SetHotPoint( 0, 0 );
		m_DDInventoryImage[0].SetShading( 0, 1 );
		m_DDInventoryImage[0].SetImageID( IDB_INV_DAGGER, 0, 1, 0 ); 
		m_DDInventoryImage[0].DirectDrawInit();
		m_DDInventoryImage[1].SetCells( 1, 1 );
		m_DDInventoryImage[1].SetSurfaceCnt( 1 );
		m_DDInventoryImage[1].SetSize( 36, 33 );
		m_DDInventoryImage[1].SetHotPoint( 0, 0 );
		m_DDInventoryImage[1].SetShading( 0, 1 );
		m_DDInventoryImage[1].SetImageID( IDB_INV_HUNTING_DAGGER, 0, 1, 0 ); 
		m_DDInventoryImage[1].DirectDrawInit();
	}

	return 1;
}

int Dagger::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<2; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<2; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Dagger::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	if (GetSpecialName()==CString("Dagger")) return &m_DDInventoryImage[0];
	else return &m_DDInventoryImage[1];
}


IMPLEMENT_SERIAL( IcePick, Dagger, VERSIONABLE_SCHEMA|2 )
void IcePick::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Dagger));
	if (nVersion < 2 && ar.IsLoading()) m_iMagicProp = 0;
	Dagger::Serialize( ar );
	if (nVersion < 2 && ar.IsLoading()) {
		m_iMagicProp = 1;
		if (m_pMagicProp == NULL) {
			m_pMagicProp = new MagicProperties();
			m_pMagicProp->m_iColdDamage = 70;
			m_pMagicProp->m_szImageName = CString("IcePick.bmp");
		}
	}

}

IcePick::IcePick() : Dagger() { 
	// gotta set things by hand
	name = special_name = CString("IcePick");

	m_iSpeed = 100;
	m_iDamRange = 10;
	m_iDamBase = 6;
	m_iRange = 50;
	m_iStun = 10;

	image =  &Dagger::m_DDImage;
	Images = 1;
	m_iWeight = 8;
	m_iValue = 500;
	CreateBitmap();

	m_iMagicProp = 1;
	m_pMagicProp = new MagicProperties();
	m_pMagicProp->m_iColdDamage = 70;
	m_pMagicProp->m_szImageName = CString("IcePick.bmp");
} 


IMPLEMENT_SERIAL( Flail, Weapon, 1 )
void Flail::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
Flail::Flail() : Weapon(100, 10, 3, 4, 40, "Flail") {
	image =  &m_DDImage;
	Images = 1;
	m_iWeight = 16;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) );
	m_iValue = 30;
	CreateBitmap();
}
Image Flail::m_DDImage;
int Flail::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 16 );
		m_DDImage.SetHotPoint( 8, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_FLAIL, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( HammerForge, Weapon, 1 )
void HammerForge::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
HammerForge::HammerForge() : Weapon(80, 10, 3, 5, 50, "Hammer, Forge") {
 	image =  &m_DDImage;
	Images = 1;
	m_iWeight = 20;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) );
	m_iValue = 100;
	CreateBitmap();
}
Image HammerForge::m_DDImage;
int HammerForge::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 16 );
		m_DDImage.SetHotPoint( 8, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_HAMMER_FORGE, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( HammerWar, Weapon, 1 )
void HammerWar::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
HammerWar::HammerWar() : Weapon(80, 10, 3, 5, 60, "Hammer, War") {
 	image =  &m_DDImage;
	Images = 1;
	m_iWeight = 25;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) );
	manipulators.AddHead( new Manipulator(MHAND) );
	m_iValue = 100;
	CreateBitmap();
}
Image HammerWar::m_DDImage;
int HammerWar::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 24, 24 );
		m_DDImage.SetHotPoint( 12, 12 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_HAMMER_WAR, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( ForgeFire, HammerWar, VERSIONABLE_SCHEMA|1 )
void ForgeFire::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(HammerWar));
	HammerWar::Serialize( ar );

}

ForgeFire::ForgeFire() : HammerWar() { 
	// gotta set things by hand
	name = special_name = CString("ForgeFire");

	m_iSpeed = 95;
	m_iDamRange = 20;
	m_iDamBase = 20;
	m_iRange = 35;
	m_iStun = 40;

	image =  &HammerWar::m_DDImage;
	Images = 1;
	m_iWeight = 25;
	m_iValue = 2000;
	CreateBitmap();

	m_iMagicProp = 1;
	m_pMagicProp = new MagicProperties();
	m_pMagicProp->m_iFireDamage = 70;
	m_pMagicProp->m_szImageName = CString("ForgeFire.bmp");
} 


IMPLEMENT_SERIAL( Mace, Weapon, 1 )
void Mace::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
Mace::Mace() : Weapon(80, 10, 3, 5, 50, "Mace") { 
	image =  &m_DDImage;
	Images = 1;
	m_iWeight = 20;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) );
	m_iValue = 25;
	CreateBitmap();
} 
Image Mace::m_DDImage;
int Mace::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 16 );
		m_DDImage.SetHotPoint( 8, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_MACE, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( Pitchfork, Weapon, 1 )
void Pitchfork::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
Pitchfork::Pitchfork() : Weapon(80, 10, 3, 5, 50, "Pitchfork") { 
	image =  &m_DDImage;
	Images = 1;
	m_iWeight = 15;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) );
	manipulators.AddHead( new Manipulator(MHAND) );
	m_iValue = 25;
	CreateBitmap();
} 
Image Pitchfork::m_DDImage;
int Pitchfork::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 32, 32 );
		m_DDImage.SetHotPoint( 16, 16 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_PITCHFORK, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( Touch, Weapon, 1 )
void Touch::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
Touch::Touch() : Weapon(100, 0, 0, 3, 10, "Touch") { 
	manipulators.AddHead( new Manipulator(MFIGHTHAND) ); 
	m_iValue = 5;
} 


IMPLEMENT_SERIAL( Scythe, Weapon, 1 )
void Scythe::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
Scythe::Scythe() : Weapon(90, 10, 3, 5, 40, "Scythe") {
	image =  &m_DDImage;
	Images = 1;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) );
	manipulators.AddHead( new Manipulator(MHAND) );
	m_iValue = 25;
	CreateBitmap();
}
Image Scythe::m_DDImage, Scythe::m_DDInventoryImage;
int Scythe::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 32, 24 );
		m_DDImage.SetHotPoint( 16, 16 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SCYTHE, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}
	// remaster: a picture for the inventory too (the game never gave out one of these and drew none)
	m_DDInventoryImage++;
	if (m_DDInventoryImage.m_iNumInUse == 1) {
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_SCYTHE, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}
Image *Scythe::GetInventoryImage() {
	return &m_DDInventoryImage;
}


IMPLEMENT_SERIAL( Spear, Weapon, 1 )
void Spear::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
Spear::Spear() : Weapon(90, 10, 3, 7, 50, "Spear") {
	image =  &m_DDImage;
	Images = 1;
	m_iWeight = 15;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) );
	manipulators.AddHead( new Manipulator(MHAND) );
	m_iValue=20;
	CreateBitmap();
}
Image Spear::m_DDImage, Spear::m_DDInventoryImage;
int Spear::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 24, 24 );
		m_DDImage.SetHotPoint( 12, 12 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SPEAR, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}
	// remaster: a picture for the inventory too (the game never gave out one of these and drew none)
	m_DDInventoryImage++;
	if (m_DDInventoryImage.m_iNumInUse == 1) {
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_SPEAR, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}
Image *Spear::GetInventoryImage() {
	return &m_DDInventoryImage;
}

IMPLEMENT_SERIAL( Sword, Weapon, 1 )
void Sword::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
Sword::Sword() : Weapon(90, 10, 3, 5, 50, "Sword") { 
	image =  &m_DDImage;
	Images = 1;
	m_iWeight = 30;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) );
	m_iValue = 40;
	CreateBitmap();
} 
Image Sword::m_DDImage;
Image Sword::m_DDInventoryImage[1];
int Sword::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage[0]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 23, 23 );
		m_DDImage.SetHotPoint( 8, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SWORD, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage[0].SetCells( 1, 1 );
		m_DDInventoryImage[0].SetSurfaceCnt( 1 );
		m_DDInventoryImage[0].SetSize( 36, 33 );
		m_DDInventoryImage[0].SetHotPoint( 0, 0 );
		m_DDInventoryImage[0].SetShading( 0, 1 );
		m_DDInventoryImage[0].SetImageID( IDB_INV_SWORD, 0, 1, 0 ); 
		m_DDInventoryImage[0].DirectDrawInit();
	}

	return 1;
}

int Sword::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<1; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<1; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Sword::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	//if (GetSpecialName()==CString("Sword")) return &m_DDInventoryImage[0];
	//else return &m_DDInventoryImage[1];
	return &m_DDInventoryImage[0];
}


IMPLEMENT_SERIAL( FrostBite, Sword, VERSIONABLE_SCHEMA|2 )
void FrostBite::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Sword));
	if (nVersion < 2 && ar.IsLoading()) m_iMagicProp = 0;
	Sword::Serialize( ar );
	if (nVersion < 2 && ar.IsLoading()) {
		m_iMagicProp = 1;
		if (m_pMagicProp == NULL) {
			m_pMagicProp = new MagicProperties();
			m_pMagicProp->m_iColdDamage = 70;
			m_pMagicProp->m_szImageName = CString("FrostBite.bmp");
		}
	}

}

FrostBite::FrostBite() : Sword() { 
	// gotta set things by hand
	name = special_name = CString("FrostBite");

	m_iSpeed = 95;
	m_iDamRange = 20;
	m_iDamBase = 10;
	m_iRange = 50;
	m_iStun = 20;

	image =  &Sword::m_DDImage;
	Images = 1;
	m_iWeight = 30;
	m_iValue = 2000;
	CreateBitmap();

	m_iMagicProp = 1;
	m_pMagicProp = new MagicProperties();
	m_pMagicProp->m_iColdDamage = 70;
	m_pMagicProp->m_szImageName = CString("FrostBite.bmp");
} 



IMPLEMENT_SERIAL( SwordLong, Weapon, 1 )
void SwordLong::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
SwordLong::SwordLong() : Weapon(80, 15, 5, 6, 60, "Sword, Long") {
	image =  &m_DDImage;
	Images = 1;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) );
	m_iValue = 70;
	m_iWeight = 40;
	CreateBitmap();
}
Image SwordLong::m_DDImage;
Image SwordLong::m_DDInventoryImage[1];
int SwordLong::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage[0]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 33, 33 );
		m_DDImage.SetHotPoint( 12, 12 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SWORD_LONG, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage[0].SetCells( 1, 1 );
		m_DDInventoryImage[0].SetSurfaceCnt( 1 );
		m_DDInventoryImage[0].SetSize( 36, 33 );
		m_DDInventoryImage[0].SetHotPoint( 0, 0 );
		m_DDInventoryImage[0].SetShading( 0, 1 );
		m_DDInventoryImage[0].SetImageID( IDB_INV_SWORD_LONG, 0, 1, 0 ); 
		m_DDInventoryImage[0].DirectDrawInit();
	}

	return 1;
}

int SwordLong::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<1; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<1; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *SwordLong::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	//if (GetSpecialName()==CString("Sword")) return &m_DDInventoryImage[0];
	//else return &m_DDInventoryImage[1];
	return &m_DDInventoryImage[0];
}



IMPLEMENT_SERIAL( FlamingSword, SwordLong, 1 )
void FlamingSword::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(SwordLong));
	SwordLong::Serialize( ar );

	name = special_name = CString("HeatStroke");

}

FlamingSword::FlamingSword() : SwordLong() { 
	// gotta set things by hand
	name = special_name = CString("HeatStroke");

	m_iSpeed = 95;
	m_iDamRange = 25;
	m_iDamBase = 15;
	m_iRange = 60;
	m_iStun = 20;

	image =  &SwordLong::m_DDImage;
	Images = 1;
	m_iWeight = 10;
	m_iValue = 2500;
	CreateBitmap();

	m_iMagicProp = 1;
	m_pMagicProp = new MagicProperties();
	m_pMagicProp->m_iFireDamage = 70;
	m_pMagicProp->m_szImageName = CString("FlamingSword.bmp");
} 



IMPLEMENT_SERIAL( Jolt, SwordLong, 1 )
void Jolt::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(SwordLong));
	SwordLong::Serialize( ar );

	if (m_pMagicProp != NULL) {
		if (m_pMagicProp->m_iColdDamage == 70) {
			m_pMagicProp->m_iColdDamage = 0;
			m_pMagicProp->m_iShockDamage = 70;
		}
	}
}

Jolt::Jolt() : SwordLong() { 
	// gotta set things by hand
	name = special_name = CString("Jolt");

	m_iSpeed = 90;
	m_iDamRange = 25;
	m_iDamBase = 15;
	m_iRange = 60;
	m_iStun = 20;

	image =  &SwordLong::m_DDImage;
	Images = 1;
	m_iWeight = 10;
	m_iValue = 2500;
	CreateBitmap();

	m_iMagicProp = 1;
	m_pMagicProp = new MagicProperties();
	m_pMagicProp->m_iShockDamage = 70;
	m_pMagicProp->m_szImageName = CString("Jolt.bmp");
} 



IMPLEMENT_SERIAL( DemonSlayer, SwordLong, 1 )
void DemonSlayer::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(SwordLong));
	SwordLong::Serialize( ar );

}

DemonSlayer::DemonSlayer() : SwordLong() { 
	// gotta set things by hand
	name = special_name = CString("DemonSlayer");

	m_iSpeed = 90;
	m_iDamRange = 30;
	m_iDamBase = 20;
	m_iRange = 60;
	m_iStun = 25;

	image =  &SwordLong::m_DDImage;
	Images = 1;
	m_iWeight = 10;
	m_iValue = 5000;
	m_iToHit = 10;
	CreateBitmap();

	m_iMagicProp = 1;
	m_pMagicProp = new MagicProperties();
	m_pMagicProp->m_szImageName = CString("DemonSlayer.bmp");
} 



IMPLEMENT_SERIAL( Whip, Weapon, 1 )
void Whip::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}

Whip::Whip() : Weapon(100, 10, 3, 7, 40, "Whip") {
	image =  &m_DDImage;
	Images = 1;
	m_iWeight = 12;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) );
	m_iValue=30;
	CreateBitmap();
}
Image Whip::m_DDImage;
int Whip::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 16 );
		m_DDImage.SetHotPoint( 8, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_WHIP, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( Zapper, Whip, 1 )
void Zapper::Serialize(CArchive& ar) {
	int nVersion = -1;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Whip));
	Whip::Serialize( ar );

}

Zapper::Zapper() : Whip() { 
	// gotta set things by hand
	name = special_name = CString("Zapper");

	m_iSpeed = 100;
	m_iDamRange = 20;
	m_iDamBase = 10;
	m_iRange = 7;
	m_iStun = 40;

	image =  &Whip::m_DDImage;
	Images = 1;
	m_iWeight = 12;
	m_iValue = 2000;
	CreateBitmap();

	m_iMagicProp = 1;
	m_pMagicProp = new MagicProperties();
	m_pMagicProp->m_iShockDamage = 70;
	m_pMagicProp->m_szImageName = CString("Zapper.bmp");
} 


IMPLEMENT_SERIAL( WhipBarbed, Weapon, 1 )

void WhipBarbed::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}
WhipBarbed::WhipBarbed() : Weapon(100, 10, 4, 7, 50, "Whip, Barbed") {
	image =  &m_DDImage;
	Images = 1;
	manipulators.AddHead( new Manipulator(MFIGHTHAND) );
	m_iWeight = 17;
	m_iValue = 70;
	CreateBitmap();
}
Image WhipBarbed::m_DDImage;
int WhipBarbed::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 16 );
		m_DDImage.SetHotPoint( 8, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_WHIP_BARBED, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


