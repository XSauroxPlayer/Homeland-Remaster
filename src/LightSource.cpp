// LightSource.cpp  Light Source class
//

#include "stdafx.h"
#include "Homeland.h"
#include "LightSource.h"
#include "math.h"
#include "DSound.h"
#include "LightSourceProp.h"
#include "Globals.h"
#include "Map.h"
#include "Object.h"
#include "Player.h"
#include "DSound.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

LightSource::LightSource(CString szName) : Object( szName ), 
	m_iIntensity( 128 ), 
	m_bFlicker( TRUE ),	m_ptPos( 0, 0, 0 ), m_iTempIntensity( 128 ), 
	m_ptTempPos( 0, 0, 0 ), m_iLifetime( -1 ), m_iLastTime( 0 ), m_iBurning( 1 )
{
	m_iOn = 1;
	m_iType = NORMAL;
	m_dDecayLength = 0.05;
	m_dFrequency = 5e-4;
	m_dTime = ::rand();
	m_iDerived = 0;
	moveable = 0;
	m_iCanInteract = 1;
	m_iDelTime = 150;
	m_iMinRad = m_iMaxRad = 0;
	m_cWhere |= WATER_OBJECT; // Normal LightSource can be placed on water ;)
}

LightSource::~LightSource() {
}

IMPLEMENT_SERIAL( LightSource, Object, VERSIONABLE_SCHEMA|6 );

void LightSource::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	if ( ar.IsStoring() ) {
		ar << m_iType;
		ar << m_dDecayLength << m_dFrequency;
		ar << m_iLifetime;
		ar << m_iOn;
		ar << m_iCanInteract;
		ar << m_iIntensity;
	} else {
		if (nVersion > 1) ar >> m_iType;
		if (nVersion < 6 && m_iType > 0) m_iType++; // offset by one when I added LESS_FLICKER
		if (nVersion > 2) {
			ar >> m_dDecayLength >> m_dFrequency;
			ar >> m_iLifetime;
			ar >> m_iOn;
		}
		if (nVersion > 3) {
			ar >> m_iCanInteract;
		}
		if (nVersion > 4) {
			ar >> m_iIntensity;
		}
	}
}

void LightSource::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	m_ptCell = ptCell; 
	m_ptTempPos = m_ptPos = ptPos;
}

int LightSource::CreatePages( CPropertySheet &propSheet ) {

	Object::CreatePages( propSheet );

	CLightSourceProp *pLightSource = new CLightSourceProp();
	pLightSource->m_iType = m_iType;
	pLightSource->m_dFrequency = m_dFrequency;
	pLightSource->m_dDecayLength = m_dDecayLength;
	pLightSource->m_iLifetime = m_iLifetime;
	pLightSource->m_bOn = m_iOn;
	pLightSource->m_bUseable = m_iCanInteract;
	pLightSource->m_iIntensity = m_iIntensity;

	propSheet.AddPage( pLightSource );
	propSheet.SetActivePage( propSheet.GetPageIndex( pLightSource ) );

	return 1;
}

int LightSource::InfoFromPages( CPropertySheet &propSheet ) {

	Object::InfoFromPages( propSheet );

	CLightSourceProp *pLightSource = (CLightSourceProp *) propSheet.GetPage( 0 );
	m_iType = pLightSource->m_iType;
	m_dFrequency = pLightSource->m_dFrequency ;
	m_dDecayLength = pLightSource->m_dDecayLength ;
	m_iLifetime = pLightSource->m_iLifetime ;
	m_iOn = pLightSource->m_bOn ;
	m_iCanInteract = pLightSource->m_bUseable;
	m_iIntensity = pLightSource->m_iIntensity;

	propSheet.RemovePage( 0 );
	delete pLightSource;

	return 1;
}

LightSource &LightSource::operator=(const LightSource &light) {
	m_iType = light.m_iType;
	m_dDecayLength = light.m_dDecayLength;
	m_dFrequency = light.m_dFrequency;
	m_iLifetime = light.m_iLifetime;
	m_iOn = light.m_iOn;
	m_iCanInteract = light.m_iCanInteract;
	m_iIntensity = light.m_iIntensity;

	return *this;
}

Object *LightSource::Duplicate() {
	LightSource *pLightSource = (LightSource *) Object::Duplicate();
	*pLightSource = *this;

	return pLightSource;
}


int LightSource::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	// switch light source
	int iLocalSignal;
	if (iSignal == -1 && !m_iCanInteract) return 1;
	if (iSignal == -1) iLocalSignal = !m_iOn;
	else iLocalSignal = iSignal;

	if (iLocalSignal==1) {
		if (m_iLifetime > 0) m_iOn = 2;
		else if (m_iLifetime == -1) m_iOn = 1;
	}
	else {
		m_iOn = 0;
		m_iWhichImageX = 0;
	}

	return 1;
}

#define PI 3.14159265359
#define PI_2 6.28318530781
int short LightSource::m_iNormal[100][100];

void LightSource::SetNormal() {
	for (int i=0; i<100; i++) {
		for (int j=0; j<100; j++) {
			int x = (400 * i) / 100;
			int y = (240 * j) / 100;
			double dFourPiRadSqr = ((double) (x * x) ) * 0.00000625 /*( 1 / 160000 )*/ + 
				((double) (y * y) ) * 1.7361e-5/* ( 1 / 57600.0 ) */ ;

			double dInten = 1.0 - sqrt( dFourPiRadSqr );
			if (dInten < 0.0) dInten = 0.0;
			m_iNormal[i][j] = (int) ( dInten * 255.0 );
		}
	}
}

float LightSource::Intensity( const CPoint3D &ptFrom ) {
	if (!m_iOn) return 0.0; 

	CPoint3D pt( ptFrom );

	// viewable screen is 402 by 346 (or so)
	// half of this is 201 by 173 for the radii
	// 201^2 ~ 40000     173^2 ~ 30000
	
	// offset from the reference... could be any light source
	pt -= m_ptTempPos;
	MapMaster *pMapMaster = GetMapMaster();
	if (pt.x >= pMapMaster->halfworldx) pt.x -= pMapMaster->worldx;
	if (pt.y >= pMapMaster->halfworldy) pt.y -= pMapMaster->worldy;
	if (pt.x < -pMapMaster->halfworldx) pt.x += pMapMaster->worldx;
	if (pt.y < -pMapMaster->halfworldy) pt.y += pMapMaster->worldy;
   

	if (m_iType <= LESS_FLICKER) {
		int iX = pt.x >> 2;  iX = (iX > 0) ? iX : -iX;  if (iX > 99) return 0.0;
		int iY = (pt.y*10) / 24;  iY = (iY > 0) ? iY : -iY;  if (iY > 99) return 0.0;
		
		return ((float) (m_iIntensity * m_iNormal[iX][iY])*0.0039216f  /* / 255.0f */);

		// now expand elliptically... this is probly too slow
		pt.x *= pt.x;  pt.y *= pt.y;  //pt.z *= pt.z;

		double dFourPiRadSqr = ((double) pt.x ) * 0.00000625 /*( 1 / 160000 )*/ + 
			((double) pt.y ) * 1.7361e-5/* ( 1 / 57600.0 ) */ ;

		//float fInten = ((float) m_iIntensity) / fFourPiRadSqr;
		double dInten = (double) m_iIntensity;
		if (m_iIntensity > 0) {
			dInten -= 100.0 * (double) sqrt( dFourPiRadSqr );
			if (dInten < 0.0) dInten = 0.0;
		}
		else {
			dInten += 100.0 * (double) sqrt( dFourPiRadSqr );
			if (dInten > 0.0) dInten = 0.0;
		}
		
		return (float) dInten;
	} else if (m_iType == RINGS) {
		// now expand elliptically... this is probly too slow
		pt.x *= pt.x;  pt.y *= pt.y;  //pt.z *= pt.z;

		double  dFourPiRadSqr = ((double) pt.x ) * 0.00000625 /*( 1 / 160000 )*/ + 
			((double) pt.y ) * 1.7361e-5/* ( 1 / 57600.0 ) */ ;

		//float fInten = ((float) m_iIntensity) / fFourPiRadSqr;
		double dInten = (double) m_iIntensity;
		double dRad = sqrt( dFourPiRadSqr );
		if (m_iIntensity > 0) {
			dInten -= 100.0 * dRad;
			if (dInten < 0.0) dInten = 0.0;
		}
		else {
			dInten += 100.0 * dRad;
			if (dInten > 0.0) dInten = 0.0;
		}

		dInten *= 0.5 +
			0.5*cos( m_dTime * m_dFrequency - dRad / m_dDecayLength );
		
		return (float) dInten;
	} else if (m_iType == SWIRL) {
		double dx = (double) pt.x;  dx *= 0.0025;  /* (1 / 400.0 ) */
		double dy = (double) pt.y;  dy *= 0.0041667;  /* (1 / 240.0 ) */
		double dRad = sqrt( dx * dx + dy * dy );

		double dTheta = acos( dx / dRad );
		if (dy < 0.0) dTheta *= -1.0;

		double dInten = (double) m_iIntensity;
		if (m_iIntensity > 0) {
			dInten -= 100.0 * dRad;
			if (dInten < 0.0) dInten = 0.0;
		}
		else {
			dInten += 100.0 * dRad;
			if (dInten > 0.0) dInten = 0.0;
		}

		dInten *= 0.5 +
			0.5 * cos( m_dTime * m_dFrequency - dRad / m_dDecayLength - dTheta );
		
		return (float) dInten;
	} else if (m_iType == STAR) {
		double dx = (double) pt.x;  dx *= 0.0025;  /* (1 / 400.0 ) */
		double dy = (double) pt.y;  dy *= 0.0041667;  /* (1 / 240.0 ) */
		double dRad = sqrt( dx * dx + dy * dy );

		double dTheta = acos( dx / dRad );
		if (dy < 0.0) dTheta = PI_2 - dTheta;

		double dInten = (double) m_iIntensity;
		if (m_iIntensity > 0) {
			dInten -= 100.0 * dRad;
			if (dInten < 0.0) dInten = 0.0;
		}
		else {
			dInten += 100.0 * dRad;
			if (dInten > 0.0) dInten = 0.0;
		}
		
		int iSpikes = 5;
		if (dRad > 1.0) dRad = 1.0;
		double dDelTheta = PI / 180.0 * ( 360.0 / iSpikes );
		double dDDelTheta = PI / 180.0 * 50.0 * ( 1.0 - dRad ); // 10 degrees
		double dThetaInt = 0.0;
		double dFreq = PI_2 / m_dFrequency;
		for (int i=0; i<iSpikes; i++) {
			
			m_dTime -= ( (int) (m_dTime / dFreq) - 1) * dFreq;
			while ( m_dTime > dFreq ) { m_dTime -= dFreq; }
			double dThetaSpike = m_dTime * m_dFrequency + dDelTheta * ((double) i - dRad ) ;
			while (dThetaSpike - dTheta < 0.0) { dTheta -= PI_2; }
			while (dThetaSpike - dTheta > PI_2) { dTheta += PI_2; }
			double dDelTheta = (dThetaSpike - dTheta) / dDDelTheta;
			if (dDelTheta < 0.0) dDelTheta = -dDelTheta;
			if (dDelTheta > 1.0) dDelTheta = 1.0;
			dThetaInt += (1.0 - dDelTheta);
		}
		dInten *= dThetaInt;
		
		return (float) dInten;
	} 

	return 0.0;
}

int LightSource::UpdateFlicker( const unsigned long int &iTime ) {
	int iUpdate = 0;

	if (!m_iOn) return 0;
	if (m_iOn == 2) { // just turned on
		m_iLastTime = iTime;
		m_iOn = 1;
	} else if (m_iOn == 1) { // been on
		if (iTime - m_iLastTime >= (UINT) m_iDelTime) {
			iUpdate = 1;
			if (m_iLifetime > 0) { // temporary source
				m_iLifetime -= int ( iTime - m_iLastTime );
				if (m_iLifetime <= 0) { // used up
					m_iLifetime = 0;
					ReceiveSignal( 0 );
				}
			}
			m_iLastTime = iTime;
		}
	}

	if (!m_bFlicker) return 0;
	if (!iUpdate) return 0;

	if (m_iType == NORMAL) {
		int iDelIntensity = m_iIntensity / 10;
		m_iTempIntensity = m_iIntensity - iDelIntensity 
			+ 2 * ::rand() % iDelIntensity;

		m_ptTempPos.x = m_ptPos.x - 10 + ::rand() % 20;
		m_ptTempPos.y = m_ptPos.y - 10 + ::rand() % 20;
	} else if (m_iType == LESS_FLICKER) {
		int iDelIntensity = m_iIntensity / 5;
		m_iTempIntensity = m_iIntensity - iDelIntensity 
			+ 2 * ::rand() % iDelIntensity;

		m_ptTempPos.x = m_ptPos.x - 5 + ::rand() % 10;
		m_ptTempPos.y = m_ptPos.y - 5 + ::rand() % 10;
	} else if (m_iType == RINGS || m_iType == STAR || m_iType == SWIRL) {
		m_dTime = (double) iTime;
	}

	return 1;
}


IMPLEMENT_SERIAL( Torch, LightSource, VERSIONABLE_SCHEMA|1 );

Torch::Torch() : LightSource( "Torch" )
{
	m_iOn = 0;
	//m_iIntensity = m_iTempIntensity = 35;
	m_iIntensity = m_iTempIntensity = 80;
	m_iMaxRad = 200;
	m_iWeight = 11;
	m_iValue = 5;
	moveable = 1;
	m_iLifetime = 600000;
	image = &m_DDImage;
	Images = 1;
	m_iDerived = 1;
	m_cWhere = LAND_OBJECT;
	CreateBitmap();
	m_iCnt++;
	if (m_iCnt==1) {
	}
}

Torch::~Torch() {
	m_iCnt--;
	if (m_iCnt==0) {
	}
}

Image Torch::m_DDImage;
Image Torch::m_DDInventoryImage[2];
CDSound *Torch::m_pSound[Torch::st_AllSounds];
int Torch::m_iCnt;
int Torch::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage[0]++;
	m_DDInventoryImage[1]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 4, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 16 );
		m_DDImage.SetHotPoint( 8, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TORCH, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage[0].SetCells( 1, 1 );
		m_DDInventoryImage[0].SetSurfaceCnt( 1 );
		m_DDInventoryImage[0].SetSize( 36, 33 );
		m_DDInventoryImage[0].SetHotPoint( 0, 0 );
		m_DDInventoryImage[0].SetShading( 0, 1 );
		m_DDInventoryImage[0].SetImageID( IDB_INV_TORCH, 0, 1, 0 ); 
		m_DDInventoryImage[0].DirectDrawInit();
		m_DDInventoryImage[1].SetCells( 1, 1 );
		m_DDInventoryImage[1].SetSurfaceCnt( 1 );
		m_DDInventoryImage[1].SetSize( 36, 33 );
		m_DDInventoryImage[1].SetHotPoint( 0, 0 );
		m_DDInventoryImage[1].SetShading( 0, 1 );
		m_DDInventoryImage[1].SetImageID( IDB_INV_TORCH_LIT, 0, 1, 0 ); 
		m_DDInventoryImage[1].DirectDrawInit();
	}

	return 1;
}

Image *Torch::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	if (!m_iOn) return &m_DDInventoryImage[0];
	else return &m_DDInventoryImage[1];
}

void Torch::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
	} else {
	}
}

int Torch::UpdateFlicker( const unsigned long int &iTime ) {
	if (LightSource::UpdateFlicker( iTime )) {
		m_iWhichImageX = rand() % 3 + 1;
		return 1;
	}
	if (m_iLifetime == -1) m_iLifetime = 600000;
	return 0;
}

CString Torch::GetDesc() {
	if (m_iLifetime == -1) m_iLifetime = 600000;
	CString szDesc( Object::GetDesc() ), szMore;
	szMore.Format( "\nLifetime: %d/100", m_iLifetime/6000 );  szDesc += szMore;
	return szDesc;
}


MageLight::MageLight( int iSpellNum ) : LightSource( "MageLight" )
{
	m_iOn = 1;
	//m_iIntensity = m_iTempIntensity = 35;
	m_iIntensity = m_iTempIntensity = 128;
	moveable = 1;
	m_iLifetime = -1;
	m_iBurning = 0;
	m_iMaxRad = 300;
	image = NULL;
	Images = 1;
	m_iDerived = 1;
	m_cWhere = LAND_OBJECT;
	m_iSpellNum = iSpellNum;
	m_iRemoving = 0;
	m_bFlicker = FALSE;
	CreateBitmap();
}

Image MageLight::m_DDInventoryImage;
int MageLight::CreateBitmap() {
	m_DDInventoryImage++;
	if (m_DDInventoryImage.m_iNumInUse == 1) {
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_MAGELIGHT, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

Image *MageLight::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage;
}

IMPLEMENT_SERIAL( MageLight, LightSource, VERSIONABLE_SCHEMA|1 );

void MageLight::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
		ar << m_iSpellNum;
	} else {
		ar >> m_iSpellNum;
	}
}


IMPLEMENT_SERIAL( Candle, LightSource, VERSIONABLE_SCHEMA|1 );

Candle::Candle() : LightSource( "Candle" )
{
	m_iOn = 0;
	//m_iIntensity = m_iTempIntensity = 35;
	m_iIntensity = m_iTempIntensity = 50;
	m_iMaxRad = 100;
	moveable = 1;
	m_iLifetime = 600000;
	image = &m_DDImage;
	Images = 1;
	m_iDerived = 1;
	m_cWhere = LAND_OBJECT;
	CreateBitmap();
}

Candle::~Candle() {
}

Image Candle::m_DDImage;
Image Candle::m_DDInventoryImage[2];
int Candle::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage[0]++;
	m_DDInventoryImage[1]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 4, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 16 );
		m_DDImage.SetHotPoint( 8, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_TORCH, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage[0].SetCells( 1, 1 );
		m_DDInventoryImage[0].SetSurfaceCnt( 1 );
		m_DDInventoryImage[0].SetSize( 36, 33 );
		m_DDInventoryImage[0].SetHotPoint( 0, 0 );
		m_DDInventoryImage[0].SetShading( 0, 1 );
		m_DDInventoryImage[0].SetImageID( IDB_INV_TORCH, 0, 1, 0 ); 
		m_DDInventoryImage[0].DirectDrawInit();
		m_DDInventoryImage[1].SetCells( 1, 1 );
		m_DDInventoryImage[1].SetSurfaceCnt( 1 );
		m_DDInventoryImage[1].SetSize( 36, 33 );
		m_DDInventoryImage[1].SetHotPoint( 0, 0 );
		m_DDInventoryImage[1].SetShading( 0, 1 );
		m_DDInventoryImage[1].SetImageID( IDB_INV_TORCH_LIT, 0, 1, 0 ); 
		m_DDInventoryImage[1].DirectDrawInit();
	}

	return 1;
}

Image *Candle::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	if (!m_iOn) return &m_DDInventoryImage[0];
	else return &m_DDInventoryImage[1];
}

void Candle::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
	} else {
	}
}

int Candle::UpdateFlicker( const unsigned long int &iTime ) {
	if (LightSource::UpdateFlicker( iTime )) {
		m_iWhichImageX = rand() % 3 + 1;
		return 1;
	}
	if (m_iLifetime == -1) m_iLifetime = 600000;
	return 0;
}

CString Candle::GetDesc() {
	if (m_iLifetime == -1) m_iLifetime = 600000;
	CString szDesc( GetSpecialName() ), szMore;
	szMore.Format( "\nLifetime: %d/100", m_iLifetime/6000 );  szDesc += szMore;
	return szDesc;
}


IMPLEMENT_SERIAL( Hearth, LightSource, VERSIONABLE_SCHEMA|1 );

Hearth::Hearth() : LightSource( "Hearth" )
{
	m_iIntensity = m_iTempIntensity = 150;
	m_bFlicker = TRUE;
	image = &m_DDImage;
	obstacle = &m_DDObstacle;
	Images = 2;
	moveable = 0;
	m_iMaxRad = 400;
	m_iDerived = 1;
	CreateBitmap();
	m_cWhere = LAND_OBJECT;
#ifdef FULL
	m_pSound[st_Hearth] = new CDSound( "Hearth.wav" );
#else
	m_pSound[st_Hearth] = new CDSound( "BrazierShort.wav" );
#endif
}

Hearth::~Hearth() {
	for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
}

void Hearth::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
	} else {
	}
}

Image Hearth::m_DDImage;
Image Hearth::m_DDObstacle;
int Hearth::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 4, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 88, 65 );
		m_DDImage.SetHotPoint( 45, 57 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_HEARTH, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDObstacle.SetObstacle(1);
		m_DDObstacle.set( 88, 65, 45, 57, IDB_HEARTH_OB, 4, 1);
	} else {
		m_DDImage.Restore(); // in case it got lost :(
	}

	return 1;
}

int Hearth::UpdateFlicker( const unsigned long int &iTime ) {
	// change sound
	if (m_iOn) PlaySound( st_Hearth, 1, 1 );
	else StopSound( st_Hearth, 1 );

	if (LightSource::UpdateFlicker( iTime )) {
		m_iWhichImageX = rand() % 3 + 1;
		return 1;
	}
	
	return 0;
}



IMPLEMENT_SERIAL( FloatingLight, LightSource, VERSIONABLE_SCHEMA|1 );

CDSound *FloatingLight::m_pSound[FloatingLight::st_AllSounds];
int FloatingLight::m_iCnt;
int FloatingLight::m_pVol[FloatingLight::st_AllSounds];
Object *FloatingLight::m_pSoundObject[FloatingLight::st_AllSounds];
FloatingLight::FloatingLight() : LightSource( "Floating Light" )
{
	m_iIntensity = m_iTempIntensity = 150;
	m_iMaxRad = 250;
	m_iDelTime = 400;
	m_iType = LESS_FLICKER;
	m_bFlicker = TRUE;

	obstacle = image = &m_DDImage;
	Images = 1;
	moveable = 0;
	m_iMaxRad = 400;
	m_iDerived = 1;
	CreateBitmap();
	m_cWhere = LAND_OBJECT;
	m_iDelTime = 100;
	m_iCnt++;
	if (m_iCnt == 1) {
		for (int i=0; i<st_AllSounds; i++) {
			m_pSound[st_FloatLight+i] = new CDSound( "FloatingLight.wav" );
			m_pVol[st_FloatLight+i] = -10001;
			m_pSoundObject[st_FloatLight+i] = NULL;
		}
	}
	m_iSoundIndex = -1;
}

FloatingLight::~FloatingLight() {
	m_iCnt--;
	if (m_iCnt == 0) {
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	} else {
		if (m_iSoundIndex >= 0)	{
			CDSound **pSound = GetSound();
			m_pVol[	m_iSoundIndex ] = -10001;
			pSound[m_iSoundIndex]->Stop();
			m_pSoundObject[m_iSoundIndex] = NULL;
		}
	}
}

void FloatingLight::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
	} else {
	}
}

Image FloatingLight::m_DDImage;
int FloatingLight::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 16, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 50, 75 );
		m_DDImage.SetHotPoint( 25, 60 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_FLOATING_LIGHT, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacle( 50, 75, 25, 60 );
	} else {
		m_DDImage.Restore(); // in case it got lost :(
	}

	return 1;
}

int FloatingLight::UpdateFlicker( const unsigned long int &iTime ) {
	if (m_iOn) PlaySound( st_FloatLight, 4, m_iSoundIndex, m_pSoundObject, m_pVol );
	else {
		if (m_iSoundIndex >= 0)	{
			CDSound **pSound = GetSound();
			m_pVol[	m_iSoundIndex ] = -10001;
			pSound[m_iSoundIndex]->Stop();
			m_pSoundObject[m_iSoundIndex] = NULL;
			m_iSoundIndex = -1;
		}
	}


	if (LightSource::UpdateFlicker( iTime )) {
		m_iWhichImageX++;
		if (m_iWhichImageX > 15) m_iWhichImageX=1;
		return 1;
	}
	return 0;

	//if (LightSource::UpdateFlicker( iTime )) {
	if (m_iOn) m_iWhichImageX=1;
	else m_iWhichImageX=0;
	return 1;
	//}
	//return 0;
}


IMPLEMENT_SERIAL( Candelabra, LightSource, VERSIONABLE_SCHEMA|1 );

Candelabra::Candelabra() : LightSource( "Candelabra" )
{
	m_iIntensity = m_iTempIntensity = 100;
	m_iMaxRad = 250;
	m_bFlicker = TRUE;
	image = &m_DDImage;
	Images = 1;
	moveable = 0;
	m_iDerived = 1;
	CreateBitmap();
	m_cWhere = LAND_OBJECT;
}

Candelabra::~Candelabra() {
}

void Candelabra::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
	} else {
	}
}

Image Candelabra::m_DDImage;
int Candelabra::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 4, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 22, 67 );
		m_DDImage.SetHotPoint( 11, 63 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_CANDELABRA, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	} else {
		m_DDImage.Restore(); // in case it got lost :(
	}

	return 1;
}

int Candelabra::UpdateFlicker( const unsigned long int &iTime ) {
	if (LightSource::UpdateFlicker( iTime )) {
		m_iWhichImageX = rand() % 3 + 1;
		return 1;
	}
	return 0;
}




IMPLEMENT_SERIAL( Candelabra2, LightSource, VERSIONABLE_SCHEMA|1 );

Candelabra2::Candelabra2() : LightSource( "Candelabra" )
{
	m_iIntensity = m_iTempIntensity = 100;
	m_iMaxRad = 250;
	m_bFlicker = TRUE;
	image = &m_DDImage;
	Images = 1;
	moveable = 0;
	m_iDerived = 1;
	CreateBitmap();
	m_cWhere = LAND_OBJECT;
}

Candelabra2::~Candelabra2() {
}

void Candelabra2::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
	} else {
	}
}

Image Candelabra2::m_DDImage;
int Candelabra2::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 4, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 22, 67 );
		m_DDImage.SetHotPoint( 11, 63 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_CANDELABRA2, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	} else {
		m_DDImage.Restore(); // in case it got lost :(
	}

	return 1;
}

int Candelabra2::UpdateFlicker( const unsigned long int &iTime ) {
	if (LightSource::UpdateFlicker( iTime )) {
		m_iWhichImageX = rand() % 3 + 1;
		return 1;
	}
	return 0;
}


IMPLEMENT_SERIAL( CampFire, LightSource, VERSIONABLE_SCHEMA|1 );

CampFire::CampFire() : LightSource( "Campfire" )
{
	m_iIntensity = m_iTempIntensity = 128;
	m_iMaxRad = 300;
	m_bFlicker = TRUE;
	image = &m_DDImage;
	Images = 1;
	moveable = 0;
	m_iDerived = 1;
	CreateBitmap();
	m_cWhere = LAND_OBJECT;
#ifdef FULL
	m_pSound[st_Campfire] = new CDSound( "Campfire.wav" );
#else
	m_pSound[st_Campfire] = new CDSound( "BrazierShort.wav" );
#endif
}

CampFire::~CampFire() {
	for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
}

void CampFire::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
	} else {
	}
}

Image CampFire::m_DDImage;
int CampFire::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 11, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 40, 61 );
		m_DDImage.SetHotPoint( 21, 51 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_CAMPFIRE, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -15, -10, 15, 10) );
	} else {
		m_DDImage.Restore(); // in case it got lost :(
	}

	return 1;
}

int CampFire::UpdateFlicker( const unsigned long int &iTime ) {
	// change sound
	if (m_iOn) PlaySound( st_Campfire, 1, 1 );
	else StopSound( st_Campfire, 1 );

	if (LightSource::UpdateFlicker( iTime )) {
		m_iWhichImageX++;
		if (m_iWhichImageX > 10) m_iWhichImageX=1;
		return 1;
	}

	return 0;
}


CDSound *Brazier::m_pSound[Brazier::st_AllSounds];
int Brazier::m_iCnt;
int Brazier::m_pVol[Brazier::st_AllSounds];
Object *Brazier::m_pSoundObject[Brazier::st_AllSounds];
Brazier::Brazier() : LightSource( "Brazier" )
{
	m_iIntensity = m_iTempIntensity = 128;
	m_iMaxRad = 250;
	m_iDelTime = 400;
	m_iType = LESS_FLICKER;
	m_bFlicker = TRUE;
	image = &m_DDImage;
	Images = 1;
	moveable = 0;
	m_iDerived = 1;
	CreateBitmap();
	m_cWhere = LAND_OBJECT;
	m_iCnt++;
	if (m_iCnt == 1) {
		for (int i=0; i<st_AllSounds; i++) {
#ifdef FULL
			m_pSound[st_Brazier+i] = new CDSound( "Brazier.wav" );
#else
			m_pSound[st_Brazier+i] = new CDSound( "BrazierShort.wav" );
#endif
			m_pVol[st_Brazier+i] = -10001;
			m_pSoundObject[st_Brazier+i] = NULL;
		}
	}
	m_iSoundIndex = -1;
}

Brazier::~Brazier() {
	m_iCnt--;
	if (m_iCnt == 0) {
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	} else {
		if (m_iSoundIndex >= 0)	{
			CDSound **pSound = GetSound();
			m_pVol[	m_iSoundIndex ] = -10001;
			pSound[m_iSoundIndex]->Stop();
			m_pSoundObject[m_iSoundIndex] = NULL;
		}
	}
}

IMPLEMENT_SERIAL( Brazier, LightSource, VERSIONABLE_SCHEMA|2 );

void Brazier::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
	} else {
		if (nVersion < 2) m_iType = LESS_FLICKER;
	}
}

Image Brazier::m_DDImage;
int Brazier::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 29, 50 );
		m_DDImage.SetHotPoint( 16, 45 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BRAZIER, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -20, -15, 20, 15) );
	} else {
		m_DDImage.Restore(); // in case it got lost :(
	}

	return 1;
}

int Brazier::UpdateFlicker( const unsigned long int &iTime ) {
	if (m_iOn) PlaySound( st_Brazier, 4, m_iSoundIndex, m_pSoundObject, m_pVol );
	else {
		if (m_iSoundIndex >= 0)	{
			CDSound **pSound = GetSound();
			m_pVol[	m_iSoundIndex ] = -10001;
			pSound[m_iSoundIndex]->Stop();
			m_pSoundObject[m_iSoundIndex] = NULL;
			m_iSoundIndex = -1;
		}
	}


	if (LightSource::UpdateFlicker( iTime )) {
		m_iWhichImageX=1;
		return 1;
	}
	return 0;

	//if (LightSource::UpdateFlicker( iTime )) {
	if (m_iOn) m_iWhichImageX=1;
	else m_iWhichImageX=0;
	return 1;
	//}
	//return 0;
}


IMPLEMENT_SERIAL( DarkPillar, LightSource, VERSIONABLE_SCHEMA|1 );

DarkPillar::DarkPillar() : LightSource( "Pillar of Darkness" )
{
	m_iIntensity = m_iTempIntensity = -128;
	m_iMaxRad = 300;
	m_bFlicker = TRUE;
	image = &m_DDImage;
	Images = 1;
	moveable = 0;
	m_iDerived = 1;
	CreateBitmap();
	m_cWhere = LAND_OBJECT;
}

DarkPillar::~DarkPillar() {
}

void DarkPillar::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
	} else {
	}
}

int DarkPillar::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	// switch light source
	int iLocalSignal;
	if (iSignal == -1) iLocalSignal = 1;
	else iLocalSignal = iSignal;

	if (iLocalSignal==1) {
		if (m_iLifetime > 0) m_iOn = 2;
		else if (m_iLifetime == -1) m_iOn = 1;
	}
	else {
		m_iOn = 0;
		m_iWhichImageX = 0;
	}

	return 1;
}

Image DarkPillar::m_DDImage;
int DarkPillar::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 32, 36 );
		m_DDImage.SetHotPoint( 15, 32 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_PILLAR, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDImage.SetObstacleRect( CRect( -20, -15, 20, 15) );
	} else {
		m_DDImage.Restore(); // in case it got lost :(
	}

	return 1;
}

int DarkPillar::UpdateFlicker( const unsigned long int &iTime ) {
	if (LightSource::UpdateFlicker( iTime )) {
		//m_iWhichImageX++;
		//if (m_iWhichImageX > 11) m_iWhichImageX=1;
		return 1;
	}
	return 0;
}


IMPLEMENT_SERIAL( WallTorch, LightSource, VERSIONABLE_SCHEMA|1 );

WallTorch::WallTorch() : LightSource( "Wall Torch" )
{
	m_iIntensity = m_iTempIntensity = 80;
	m_iMaxRad = 200;
	m_bFlicker = TRUE;
	image = &m_DDImage;
	Images = 1;
	moveable = 0;
	m_iDerived = 1;
	m_iCanInteract = 1;
	CreateBitmap();
	m_cWhere = LAND_OBJECT;
}

WallTorch::~WallTorch() {
}

void WallTorch::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
	} else {
	}
}

Image WallTorch::m_DDImage;
int WallTorch::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 4, 2 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 23 );
		m_DDImage.SetHotPoint( 8, 12, 50 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_WALLTORCH, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	} else {
		m_DDImage.Restore(); // in case it got lost :(
	}

	return 1;
}

int WallTorch::UpdateFlicker( const unsigned long int &iTime ) {
	if (LightSource::UpdateFlicker( iTime )) {
		m_iWhichImageX = rand() % 3 + 1;
		return 1;
	}
	return 0;
}


IMPLEMENT_SERIAL( Lightning, LightSource, VERSIONABLE_SCHEMA|1 );

int Lightning::m_iCnt;

Lightning::Lightning() : LightSource( "Lightning" )
{
	m_iIntensity = m_iTempIntensity = 50;
	m_bFlicker = TRUE;
	image = &m_DDImage;
	Images = 1;
	moveable = 0;
	m_iDerived = 1;
	CreateBitmap();
	m_iOn = 2;
	m_iMaxRad = 50;
	m_iCnt++;
}

Lightning::~Lightning() {
	m_iCnt--;
	if (m_iCnt == 0) {
		for (int i=0; i<5; i++)
			delete m_pSound[i], m_pSound[i] = NULL;
	}
}

void Lightning::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(LightSource));
	LightSource::Serialize( ar );

	if ( ar.IsStoring() ) {
	} else {
		m_iOn = 2; // restart it
	}
}

Image Lightning::m_DDImage;
CDSound *Lightning::m_pSound[5];

int Lightning::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 100, 100 );
		m_DDImage.SetHotPoint( 45, 80 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_LIGHTNING, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_pSound[0] = new CDSound( "Lightning1.wav" );
		m_pSound[1] = new CDSound( "Lightning2.wav" );
		m_pSound[2] = new CDSound( "Lightning1.wav" );
		m_pSound[3] = new CDSound( "Lightning2.wav" );
		m_pSound[4] = new CDSound( "Thunder.wav" );
	} else {
		m_DDImage.Restore(); // in case it got lost :(
	}

	return 1;
}

void Lightning::ScrambleSounds() {
	CDSound *pTmp = m_pSound[0];
	m_pSound[0] = m_pSound[1];
	m_pSound[1] = m_pSound[2];
	m_pSound[2] = m_pSound[3];
	m_pSound[3] = m_pSound[4];
	m_pSound[4] = pTmp;
}

