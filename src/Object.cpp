#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"
#include <afx.h> 
#include "object.h"
#include "useable.h"
#include "bitmap.h"
#include "Globals.h"
#include "MagicProperties.h"
#include "Obj_Hold.h"
#include "Translate.h"
#include "ObjProp.h"
#include "MagicProp.h"
#include "MagicProperties.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


Object::Object(CString n): m_pHolder( NULL ), m_pMagicProp( NULL ) {
	name = special_name = n;
	Images = 0;
	moveable = 1;
	m_iKeyNum = -1;
	m_iValue = 0;
	m_iWeight = 1;
	m_iUseType = NOT_USEABLE;
	m_cWhere = LAND_OBJECT;
	m_iWhichImageX = m_iWhichImageY = 0;
	m_iOnObject = 0;
	m_iIsRemoveable = 1; // most objects removeable
	m_bBulkable = FALSE;
	m_iBulkNum = 1;
	m_iNPCInteract = 1;
	CreateBitmap();
	m_iInventoryNum = -1;
	m_iOwnedBy = -1;
	m_iHidden = 0;
	m_iDelTime = 0;
	m_iTimeOffset = ::rand() % 10000;

	m_iMagicProp = 0;
	m_pMagicProp = NULL;
} 

CString Object::GetSpecialName() {
	char msg[80];
	if (m_iBulkNum == 1)
		sprintf(msg, "%s", (const char *) special_name);
	else
		sprintf(msg, "%s (%d)", (const char *) special_name, m_iBulkNum);
	return CString(msg);
}

CString Object::GetPriceName(const int &iLen, const double &dMarkUp) {
	CString szPriceName = Tr( GetSpecialName() );  // translated before the price is lined up

	// full up to length with spaces
	for (int i=szPriceName.GetLength(); i<iLen; i++)
		szPriceName = szPriceName + CString(" ");
	
	// convert price to string
	int iPrice = int( double( GetValue() ) * dMarkUp );
	char prc[80];
	sprintf(prc, "%d", iPrice );
	CString szPrice( prc );
	int iPriceLen = szPrice.GetLength();

	// clip first part to add price and add price
	szPriceName = szPriceName.Left( iLen - iPriceLen ) + szPrice;

	return szPriceName;
}

CString Object::GetDesc() {
	CString szDesc( GetSpecialName() ), szMore;
	szMore.Format( "\nWeight: %d", m_iWeight );  szDesc += szMore;
	return szDesc;
}

Object::~Object() {
	// No longer deleting images -- using statics for classes
	//if (Images > 0) delete image;
	//if (Images > 1) delete obstacle;
	if (m_pHolder != NULL) m_pHolder->ob = NULL, m_pHolder = NULL;
	if (m_pMagicProp != NULL) delete m_pMagicProp, m_pMagicProp = NULL;

	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame == NULL) return;

	if (m_iKeyNum >= 0) {
		pMainFrame->RemoveFromKeys( this );
	}
	RemoveBitmap();
}
 
void Object::SetImage( Image *im ) {
	Images = 1;
	image = obstacle = im;
}

void Object::SetImages( Image *im1, Image *im2 ) {
	Images = 2;
	image = im1;
	obstacle = im2;
}

void Object::SetImageNum( const int &iNumx, const int &iNumy ) {
	if (iNumx >= 0) {
		m_iWhichImageX = iNumx;
		//image->whichx = iNumx;
		//if (Images == 2) obstacle->whichx = iNumx;
	}
	if (iNumy >= 0) {
		m_iWhichImageY = iNumy;
		//image->whichy = iNumy;
		//if (Images == 2) obstacle->whichy = iNumy;
	}
}

void Object::GetImageNum( int &iNumx, int &iNumy ) {
	if (iNumx >= 0) {
		iNumx = m_iWhichImageX;
	}
	if (iNumy >= 0) {
		iNumy = m_iWhichImageY;
	}
}

Image *Object::GetInventoryImage() {
	return image;
}

void Object::PlayerEquip( Player *pPlayer ) {

}

//********************* HELLO ***************************
//*******************************************************
// should get rid of this some day as its now meaningless
int Object::operator==(Object &ob) { 
	if (special_name == ob.special_name) return 1; 
	else return 0; 
} 
 
int Object::operator+=(Object &ob) { 
	if (!m_bBulkable) return 0;

	m_iBulkNum += ob.m_iBulkNum;
	return m_iBulkNum;
} 
 
int Object::operator-=(Object &ob) { 
	if (!m_bBulkable) return 0;

	m_iBulkNum -= ob.m_iBulkNum;
	app_assert( m_iBulkNum >= 0);
	return m_iBulkNum;
} 
 
Object &Object::operator=(const Object &ob) {
	m_iBulkNum = ob.m_iBulkNum;
	moveable = ob.moveable;
	return *this;
}

int Object::Do(unsigned long int, MapMaster *) { 
	return 0; 
}

int Object::ResetDirectDrawImage() {
/*
	if (Images > 0) {  //use pointer to TrueImage to update pointer to Surface
		image->m_pDDSurface = image->m_pTrueImage->m_pDDSurface; 
		image->m_pDIB = image->m_pTrueImage->m_pDIB;
		image->dc_bitmap = image->m_pTrueImage->dc_bitmap;
		image->bitmap = image->m_pTrueImage->bitmap;
	}
*/
	return 1;
}


Image Object::m_DDImage;
int Object::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = 1;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 64, 64 );
		m_DDImage.SetHotPoint( 32, 32 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_OBJECT, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}
	image = obstacle = &m_DDImage;

	return 1;
}

int Object::RemoveBitmap() {
	Image *pImage = GetInventoryImage();
	if (pImage != image && pImage != NULL) {
		(*pImage)--;
		if (pImage->m_iNumInUse == 0) {
			pImage->CleanupDirectDraw();
		}
	}
	if (image == NULL) return 0;
	(*image)--;
	if (image->m_iNumInUse == 0) {
		image->CleanupDirectDraw();
	}
	return 1;
}

extern int GetShadePercentage( CPoint3D pt /*not reference*/, const CPoint3D &ptRef );

#define Min(A, B) ((A) < (B)) ? (A) : (B)
int Object::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
					   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) { 
	int iDist = GetShadeNumber( ptTrue, image->m_iTotShades );
	if (Images>1 && iDist>0) {
		CRect &rcObj = obstacle->GetObstacleRect();
		int iD2 = GetShadeNumber( CPoint3D( ptTrue.x + rcObj.left, ptTrue.y + rcObj.top, ptTrue.z ), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x + rcObj.left, ptTrue.y + rcObj.bottom, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x + rcObj.right, ptTrue.y + rcObj.top, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
		iD2 = GetShadeNumber( CPoint3D( ptTrue.x + rcObj.right, ptTrue.y + rcObj.bottom, ptTrue.z), image->m_iTotShades );
		if (iD2 > 0) iDist = Min( iDist, iD2 );
	}

	if (iDist < 0) {
		m_iHidden = 1;
		return 0; // don't draw
	} else m_iHidden = 0;

	// this default member function ignores the iOpaque value
	int iWhichx=0, iWhichy=0;
	GetImageNum( iWhichx, iWhichy );
	int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? CBLUE : 0 ; 
	if (iOutline) {
		iOutline = iOutline;
	}

	image->m_iWhichSurf = iDist;

	if (m_iDelTime > 0) {
		UINT iDels = (GetTime() + m_iTimeOffset) / m_iDelTime;
		iWhichx = iDels % image->image_numx;
	}

	if (image->put( pDDSurface, pt, rScreen, iWhichx, iWhichy, iOutline ) == DDERR_SURFACELOST) {
	}
	return 0; 
}

int Object::HitTest( CPoint3D &ptTest, int iObstacle ) { return 0; }

Object *Object::Duplicate() {
	CRuntimeClass* pRuntimeClass = GetRuntimeClass();
	Object *pNewObject = (Object *) pRuntimeClass->CreateObject();

	*pNewObject = *this;
	return pNewObject;
}

int Object::Properties() {

	if (GetMainFrame()->build_mode) {
		//CObjectProperties dlg( this );
		//dlg.DoModal();
		OnProperties();
	}

	return -1;
}


IMPLEMENT_SERIAL( Object, CObject, VERSIONABLE_SCHEMA|13 );

void Object::Serialize( CArchive &ar ) {
	CObject::Serialize( ar );

	if ( ar.IsStoring() ) {
		// store imagex and y
		ar << m_iWhichImageX << m_iWhichImageY;
		ar << m_iWeight;
		ar << m_iValue;
		ar << name << special_name;
		ar << m_iKeyNum;
		ar << m_iUseType;
		ar << m_iIsRemoveable;
		ar << m_iBulkNum << m_bBulkable;
		ar << m_iNPCInteract;
		ar << m_iInventoryNum;
		ar << m_iOwnedBy;
		ar << m_iMagicProp;
		if (m_iMagicProp) {
			if (m_pMagicProp == NULL) m_pMagicProp = new MagicProperties();
			ar.SerializeClass(RUNTIME_CLASS(MagicProperties));
			m_pMagicProp->Serialize( ar );
		}
	} else {
		int nVersion = ar.GetObjectSchema();

		if (nVersion > 1 && nVersion < 6) {
			// no image stored for this one
			// set image
			ar >> image->whichx >> image->whichy;
			m_iWhichImageX = image->whichx;
			m_iWhichImageY = image->whichy;
			SetImageNum( m_iWhichImageX, m_iWhichImageY );
			//obstacle->whichx = image->whichx;
			//obstacle->whichy = image->whichy;
		}
		if (nVersion > 5) {
			ar >> m_iWhichImageX >> m_iWhichImageY;
			SetImageNum( m_iWhichImageX, m_iWhichImageY );
		}
		if (nVersion < 4) {
			float tmp;
			ar >> tmp;
			m_iWeight = 1;
		} else {
			int iWeight;
			ar >> iWeight; // dummy value
		}

		ar >> m_iValue;
		ar >> name >> special_name;
		ar >> m_iKeyNum;
		if (m_iKeyNum >= 0) {
			GetMainFrame()->AddToKeys( this );
		}
		if (nVersion > 2) ar >> m_iUseType;
		if (nVersion > 6) ar >> m_iIsRemoveable;
		if (nVersion > 7) ar >> m_iBulkNum >> m_bBulkable;
		if (nVersion > 8) ar >> m_iNPCInteract;
		if (nVersion > 9) ar >> m_iInventoryNum;
		if (nVersion > 10) ar >> m_iOwnedBy;

		if (nVersion > 11) {
			ar >> m_iMagicProp;
			if (m_iMagicProp) {
				if (m_pMagicProp == NULL) m_pMagicProp = new MagicProperties();
				if (nVersion > 12) ar.SerializeClass(RUNTIME_CLASS(MagicProperties));
				m_pMagicProp->Serialize ( ar );
			} else {
				if (m_pMagicProp != NULL) delete m_pMagicProp, m_pMagicProp = NULL;
			}
		}
	}
}

void Object::Hit(int iDamage, int iHitType, Weapon *pWeapon) { 
	return;
}

int Object::OnProperties()
{
	// TODO: The property sheet attached to your project
	// via this function is not hooked up to any message
	// handler.  In order to actually use the property sheet,
	// you will need to associate this function with a control
	// in your project such as a menu item or tool bar button.

	CMainFrame *pMainFrame = GetMainFrame();
	pMainFrame->m_bDialog = TRUE;

	CPropertySheet propSheet;
	this->CreatePages( propSheet );

	int iRet = 0;
	if (propSheet.DoModal() == IDOK) {
		iRet = 1;
		this->InfoFromPages( propSheet );
	} else { // should delete pages
		while (propSheet.GetPageCount()) {
			CPropertyPage *pPage = propSheet.GetPage( 0 );
			propSheet.RemovePage( 0 );
			delete pPage;
		}
	}

	pMainFrame->m_bDialog = FALSE;

	return iRet;
}


int Object::CreatePages( CPropertySheet &propSheet ) {

	propSheet.SetTitle( special_name );

	CObjProp *pGeneral = new CObjProp();
	pGeneral->m_szName = name;
	pGeneral->m_szSpecialName = special_name;
	pGeneral->m_iValue = m_iValue;
	pGeneral->m_iOwnedBy = m_iOwnedBy;
	if (pGeneral->m_iOwnedBy > 0) {
		Object *pPlayer = (Object *) FindPlayer( m_iOwnedBy );
		if (pPlayer != NULL) pGeneral->m_szOwnedBy = pPlayer->GetSpecialName();
	}
	pGeneral->m_iKeyNum = m_iKeyNum;
	pGeneral->m_iBulkNum = m_iBulkNum;
	pGeneral->m_iInteract = m_iNPCInteract;
	pGeneral->m_iMoveable = moveable;
	pGeneral->m_pObject = this;

	CMagicProp *pMagic = new CMagicProp();
	pMagic->m_bMagic = m_iMagicProp;
	if (m_iMagicProp) {
		pMagic->m_iCharmed = m_pMagicProp->m_iCharmed;
		pMagic->m_iConfused = m_pMagicProp->m_iConfused;
		pMagic->m_iEtheral = m_pMagicProp->m_iEthereal;
		pMagic->m_iFrozen = m_pMagicProp->m_iFrozen;
		pMagic->m_iStoned = m_pMagicProp->m_iStoned;
		pMagic->m_iHaste = m_pMagicProp->m_iHaste;
		pMagic->m_iInvis = m_pMagicProp->m_iInvisible;
		pMagic->m_iLevitate = m_pMagicProp->m_iLevitate;
		pMagic->m_iLight = m_pMagicProp->m_iMageLight;
		pMagic->m_iMindSense = m_pMagicProp->m_iMindSense;
		pMagic->m_iMindShield = m_pMagicProp->m_iMindShield;
		pMagic->m_iPoison = m_pMagicProp->m_iPoison;
		pMagic->m_iFireDam = m_pMagicProp->m_iFireDamage;
		pMagic->m_iFireProt = m_pMagicProp->m_iFireProt;
		pMagic->m_iColdDam = m_pMagicProp->m_iColdDamage;
		pMagic->m_iColdProt = m_pMagicProp->m_iColdProt;
		pMagic->m_iShockDam = m_pMagicProp->m_iShockDamage;
		pMagic->m_iGrounded = m_pMagicProp->m_iGrounded;
		pMagic->m_iEarthProt = m_pMagicProp->m_iEarthProt;
		pMagic->m_iRegeneration = m_pMagicProp->m_iRegeneration;
		pMagic->m_iMagicProt = m_pMagicProp->m_iMagicProt;
		pMagic->m_szImageName = m_pMagicProp->m_szImageName;
		pMagic->m_iStr = m_pMagicProp->m_iStr;
		pMagic->m_iDex = m_pMagicProp->m_iDex;
		pMagic->m_iInt = m_pMagicProp->m_iInt;
	}


	// Add all of the property pages here.  Note that
	// the order that they appear in here will be
	// the order they appear in on screen.  By default,
	// the first page of the set is the active one.
	// One way to make a different property page the 
	// active one is to call SetActivePage().

	propSheet.AddPage( pGeneral );
	propSheet.AddPage( pMagic );
	
	return 1;
}

int Object::InfoFromPages( CPropertySheet &propSheet ) {

	CMainFrame *pMainFrame = GetMainFrame();

	CObjProp *pGeneral = (CObjProp *) propSheet.GetPage( 0 );
	propSheet.RemovePage( 0 );
	name = pGeneral->m_szName;
	special_name = pGeneral->m_szSpecialName;
	m_iValue = pGeneral->m_iValue;
	m_iOwnedBy = pGeneral->m_iOwnedBy;
	m_iKeyNum = pGeneral->m_iKeyNum;
	SetImageNum( pGeneral->m_iXNum, pGeneral->m_iYNum );
	m_iBulkNum = pGeneral->m_iBulkNum;
	m_iNPCInteract = pGeneral->m_iInteract;
	moveable = pGeneral->m_iMoveable;

	if (m_iKeyNum >= 0) pMainFrame->AddToKeys( this );
	delete pGeneral;

	CMagicProp *pMagic = (CMagicProp *) propSheet.GetPage( 0 );
	propSheet.RemovePage( 0 );
	if (pMagic->m_bMagic) {
		if (m_pMagicProp == NULL) m_pMagicProp = new MagicProperties();
		m_iMagicProp = 1;
		m_pMagicProp->m_iCharmed = pMagic->m_iCharmed;
		m_pMagicProp->m_iConfused = pMagic->m_iConfused;
		m_pMagicProp->m_iEthereal = pMagic->m_iEtheral;
		m_pMagicProp->m_iFrozen = pMagic->m_iFrozen;
		m_pMagicProp->m_iStoned = pMagic->m_iStoned;
		m_pMagicProp->m_iHaste = pMagic->m_iHaste;
		m_pMagicProp->m_iInvisible = pMagic->m_iInvis;
		m_pMagicProp->m_iLevitate = pMagic->m_iLevitate;
		m_pMagicProp->m_iMageLight = pMagic->m_iLight;
		m_pMagicProp->m_iMindSense = pMagic->m_iMindSense;
		m_pMagicProp->m_iMindShield = pMagic->m_iMindShield;
		m_pMagicProp->m_iPoison = pMagic->m_iPoison;
		m_pMagicProp->m_iColdDamage = pMagic->m_iColdDam;
		m_pMagicProp->m_iColdProt = pMagic->m_iColdProt;
		m_pMagicProp->m_iFireDamage = pMagic->m_iFireDam;
		m_pMagicProp->m_iFireProt = pMagic->m_iFireProt;
		m_pMagicProp->m_iShockDamage = pMagic->m_iShockDam;
		m_pMagicProp->m_iGrounded = pMagic->m_iGrounded;
		m_pMagicProp->m_iEarthProt = pMagic->m_iEarthProt;
		m_pMagicProp->m_iRegeneration = pMagic->m_iRegeneration;
		m_pMagicProp->m_iMagicProt = pMagic->m_iMagicProt;
		m_pMagicProp->m_szImageName = pMagic->m_szImageName;
		m_pMagicProp->m_iStr = pMagic->m_iStr;
		m_pMagicProp->m_iDex = pMagic->m_iDex;
		m_pMagicProp->m_iInt = pMagic->m_iInt;
	} else {
		if (m_pMagicProp != NULL) delete m_pMagicProp, m_pMagicProp = NULL, m_iMagicProp = 0;
	}

	delete pMagic;

	return 1;
}

CString Object::GetMagicDesc() {
	if (m_pMagicProp == NULL) return CString("");

	CString szDesc(""), szMore;
	if (m_pMagicProp->m_iCharmed > 0) { szMore.Format( "\nCharm: %d%%", m_pMagicProp->m_iCharmed ); szDesc += szMore; }
	if (m_pMagicProp->m_iCharmed < 0) { szMore.Format( "\nProt. from Charm: %d%%", -m_pMagicProp->m_iCharmed ); szDesc += szMore; }
	if (m_pMagicProp->m_iConfused) { szMore.Format( "\nConfuse: %d%%", m_pMagicProp->m_iConfused ); szDesc += szMore; }
	if (m_pMagicProp->m_iEthereal) { szMore.Format( "\nEthereal: %d%%", m_pMagicProp->m_iEthereal ); szDesc += szMore; }
	if (m_pMagicProp->m_iFrozen) { szMore.Format( "\nFrozen" ); szDesc += szMore; }
	if (m_pMagicProp->m_iStoned) { szMore.Format( "\nStoned" ); szDesc += szMore; }
	if (m_pMagicProp->m_iHaste) { szMore.Format( "\nHaste: %d%%", m_pMagicProp->m_iHaste ); szDesc += szMore; }
	if (m_pMagicProp->m_iInvisible) { szMore.Format( "\nInvisible: %d%%", m_pMagicProp->m_iInvisible ); szDesc += szMore; }
	if (m_pMagicProp->m_iLevitate) { szMore.Format( "\nLevitate: %d%%", m_pMagicProp->m_iLevitate ); szDesc += szMore; }
	if (m_pMagicProp->m_iMageLight) { szMore.Format( "\nMageLight: %d%%", m_pMagicProp->m_iMageLight ); szDesc += szMore; }
	if (m_pMagicProp->m_iMindSense) { szMore.Format( "\nMindSense: %d%%", m_pMagicProp->m_iMindSense ); szDesc += szMore; }
	if (m_pMagicProp->m_iMindShield) { szMore.Format( "\nMindShield: %d%%", m_pMagicProp->m_iMindShield ); szDesc += szMore; }
	if (m_pMagicProp->m_iPoison > 0) { szMore.Format( "\nPoison: %d%%", m_pMagicProp->m_iPoison ); szDesc += szMore; }
	if (m_pMagicProp->m_iPoison < 0) { szMore.Format( "\nPoison Prot.: %d%%", -m_pMagicProp->m_iPoison ); szDesc += szMore; }
	if (m_pMagicProp->m_iStr) { szMore.Format( "\nStrength: %d%%", m_pMagicProp->m_iStr ); szDesc += szMore; }
	if (m_pMagicProp->m_iDex) { szMore.Format( "\nDexterity: %d%%", m_pMagicProp->m_iDex ); szDesc += szMore; }
	if (m_pMagicProp->m_iInt) { szMore.Format( "\nIntelligence: %d%%", m_pMagicProp->m_iInt ); szDesc += szMore; }
	if (m_pMagicProp->m_iFireDamage) { szMore.Format( "\nFire Damage: %d%%", m_pMagicProp->m_iFireDamage ); szDesc += szMore; }
	if (m_pMagicProp->m_iFireProt) { szMore.Format( "\nFire Prot.: %d%%", m_pMagicProp->m_iFireProt ); szDesc += szMore; }
	if (m_pMagicProp->m_iColdDamage) { szMore.Format( "\nCold Damage: %d%%", m_pMagicProp->m_iColdDamage ); szDesc += szMore; }
	if (m_pMagicProp->m_iColdProt) { szMore.Format( "\nCold Prot.: %d%%", m_pMagicProp->m_iColdProt ); szDesc += szMore; }
	if (m_pMagicProp->m_iShockDamage) { szMore.Format( "\nShock Damage: %d%%", m_pMagicProp->m_iShockDamage ); szDesc += szMore; }
	if (m_pMagicProp->m_iGrounded) { szMore.Format( "\nGrounded: %d%%", m_pMagicProp->m_iGrounded ); szDesc += szMore; }
	if (m_pMagicProp->m_iEarthProt) { szMore.Format( "\nPetrify Prot: %d%%", m_pMagicProp->m_iEarthProt ); szDesc += szMore; }
	if (m_pMagicProp->m_iRegeneration) { szMore.Format( "\nRegeneration: %d%%", m_pMagicProp->m_iRegeneration ); szDesc += szMore; }
	if (m_pMagicProp->m_iMagicProt) { szMore.Format( "\nMagic Prot.: %d%%", m_pMagicProp->m_iMagicProt ); szDesc += szMore; }
	return szDesc;
}


IMPLEMENT_SERIAL( Useable, Object, 1 );

void Useable::Serialize( CArchive &ar ) {
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}

}

