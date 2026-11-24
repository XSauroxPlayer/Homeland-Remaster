#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "object.h"
#include "bitmap.h"

#include <math.h> 
#include "defs.h" 
#include "member.h"
#include "player.h" 
#include "pevent.h"
#include "useable.h"
#include "weapon.h"
#include "missile.h"
#include "armour.h"
#include "bitmap.h"
#include "map.h"
#include "Globals.h"
#include "LightSource.h"
#include "MagicProperties.h"
#include "DSound.h"

#include "Line.h"

#include "Manip.h"

IMPLEMENT_SERIAL( LRWeapon, Weapon, 1 )
void LRWeapon::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );
}


IMPLEMENT_SERIAL( Missile, Weapon, VERSIONABLE_SCHEMA|2 )
void Missile::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Weapon));
	Weapon::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_pFiredMissile;
	} else {
		if (nVersion > 1) {
			ar >> m_pFiredMissile;
			if (m_pFiredMissile != NULL) {
				m_pFiredMissile->m_pMissile = this;
			}
		}
	}


}

void Missile::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (m_pFiredMissile == NULL) return;

	if (m_pHolder != NULL) m_pFiredMissile->m_pHolder = m_pHolder;
	if (!pMainFrame->DoObjects.Find( m_pFiredMissile )) pMainFrame->DoObjects.AddHead( m_pFiredMissile );
}

Missile::Missile(Object *pObj, Weapon *pWeapon) : 
	Weapon(100, 7, 2, 20, 20, "Missile") 
{ 
	m_pFiredFrom = pObj;
	m_pFiredMissile = NULL;
	m_pWeapon = pWeapon;
	m_iValue = 1;

	// take on properties of the weapon that cast it
	if (pWeapon!=NULL) {
		m_iSpeed = pWeapon->m_iSpeed;
		m_iRange = pWeapon->m_iRange;
		m_iDamRange = pWeapon->m_iDamRange;
		m_iDamBase = pWeapon->m_iDamBase;
		m_iStun = pWeapon->m_iStun;
	}

	image =  &m_DDImage;
	Images = 1;
	m_iUseType = LR; // Long-range missile
	m_cWhere = MISSILE_OBJECT;
	m_iDamageType = Player::NON_MAGIC;
	if (pWeapon != NULL) m_iDamageType = pWeapon->m_iDamageType;
	moveable = 0;
	CreateBitmap();
}

Missile::~Missile() {
	if (m_pFiredMissile != NULL) {
		m_pFiredMissile->m_pMissile = NULL;
		m_pFiredMissile->m_pHolder = NULL;
	}
}

Image Missile::m_DDImage;
int Missile::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 4, 8 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 16 );
		m_DDImage.SetHotPoint( 8, 40 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_ARROW, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( MagicMissile, Missile, 1 )
void MagicMissile::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Missile));
	Missile::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iWhich;
		ar << m_pLightSource;
	} else {
		ar >> m_iWhich;
		m_iWhichImageX = m_iWhich;
		ar >> m_pLightSource;
	}
}

MagicMissile::MagicMissile(const int iWhich, Object *pObj, Weapon *pWeapon, UINT iSkillCaster, int iDamageType, LightSource *pLight) : 
	Missile( pObj, pWeapon )
{ 
	m_iWhich = iWhich;
	m_iSkillCaster = iSkillCaster;
	if (pWeapon == NULL) {
		m_iDamRange = 7;
		m_iDamBase = 5;
	}
	m_iDamageType = iDamageType;

	image =  &m_DDImage;
	Images = 1;
	m_iWhichImageX = m_iWhich;
	m_iUseType = LR; // Long-range missile
	m_cWhere = MISSILE_OBJECT;
	CreateBitmap();
	m_pLightSource = pLight;
}

MagicMissile::~MagicMissile() {
	if (m_pLightSource != NULL) delete m_pLightSource, m_pLightSource = NULL;
}

Image MagicMissile::m_DDImage;
int MagicMissile::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 4, 8 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 16 );
		m_DDImage.SetHotPoint( 8, 40 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_MAGIC_DARTS, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}


IMPLEMENT_SERIAL( FiredMissile, Object, VERSIONABLE_SCHEMA|2 )

void FiredMissile::Serialize(CArchive& ar) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	if (ar.IsStoring()) {
		ar << ptStart << ptEnd;
		ar << tDt;
		ar << pos ;
		ar << m_iCasterNum;
		ar << m_iTargetNum;
	} else {
		ar >> ptStart >> ptEnd;
		ar >> tDt;
		lPath.Init( ptStart, ptEnd );
		ar >> pos ;
		ar >> m_iCasterNum;
		if (nVersion > 1) ar >> m_iTargetNum;

		tTime = -1;
		
		// add it to Do list
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (!pMainFrame->DoObjects.Find( this )) pMainFrame->DoObjects.AddHead( this );
	}

}

CDSound *FiredMissile::m_pSound[FiredMissile::st_AllSounds];
int FiredMissile::m_iCnt;
int FiredMissile::m_pVol[FiredMissile::st_AllSounds];
Object *FiredMissile::m_pSoundObject[FiredMissile::st_AllSounds];
FiredMissile::FiredMissile( ) : m_pMissile( NULL ) {
	ptStart = pos = ptEnd = CPoint( 0, 0);
	tTime = 0;
	tDt = 10;
	m_iCasterNum = m_iTargetNum = -1;
	m_cWhere = MISSILE_OBJECT;
	m_iSoundIndex = -1;

	m_iCnt++;
	if (m_iCnt == 1) {
		for (int i=0; i<10; i++) {
#ifdef FULL
			m_pSound[st_Arrow+i] = new CDSound( "Arrow.wav" );
#else
			m_pSound[st_Arrow+i] = new CDSound( "ArrowShort.wav" );
#endif
			m_pSound[st_Cold+i] = new CDSound( "ColdArrow.wav" );
			m_pSound[st_Lightning+i] = new CDSound( "LightningArrow.wav" );
			m_pSound[st_Fire+i] = new CDSound( "FlameArrow.wav" );
			m_pVol[st_Arrow+i] = -10001;
			m_pVol[st_Cold+i] = -10001;
			m_pVol[st_Lightning+i] = -10001;
			m_pVol[st_Fire+i] = -10001;
			m_pSoundObject[st_Arrow+i] = NULL;
			m_pSoundObject[st_Cold+i] = NULL;
			m_pSoundObject[st_Lightning+i] = NULL;
			m_pSoundObject[st_Fire+i] = NULL;
		}
	}
};

FiredMissile::FiredMissile( Missile *pMis, int iCasterNum, int iTargetNum, 
	const CPoint &start, const CPoint &end,	const UINT &stime, UINT dt, ObjectHolder *pHolder ) {

	ptStart = pos = start;
	ptEnd = end;
	tTime = stime;
	tDt = dt;
	m_pMissile = pMis;
	m_pMissile->moveable = 0; // cannot move missile in-flight
	m_pMissile->m_pFiredMissile = this;
	m_iCasterNum = iCasterNum;
	m_iTargetNum = iTargetNum;
	m_cWhere = MISSILE_OBJECT;
	m_pHolder = pHolder;  //m_pHolder->ob = this;
	lPath.Init( ptStart, ptEnd );
	m_iCnt++;
	m_iSoundIndex = -1;

	float fx = float(ptEnd.x - ptStart.x), fy = float(ptEnd.y - ptStart.y);
	fx = fx - fy;
	if (fx > 0.0) fx *= fx;
	else fx *= - fx;
	if (fy > 0.0) fy *= fy;
	else fy *= - fy;
	float psqr = float( fabs(fx) + fabs(fy) );
	fx /= psqr;  
	fy /= psqr;
	int direction;

	if ( fabs(fy) > 0.75) {
		if (fy < 0.0) { // up on screen
			direction = 2;
		} else { // down on screen
			direction = 6;
		}
	} else if ( fabs(fy) > 0.25) {
		if (fy < 0.0) { // up on screen
			if (fx > 0.0) { // up-right on screen
				direction = 3;
			} else { // up-left on screen
				direction = 1;
			}
		} else { // down on screen
			if (fx > 0.0) { // down-right on screen
				direction = 5;
			} else { // down-left on screen
				direction = 7;
			}
		}
	} else { // left and right on screen
		if (fx > 0.0) { // right on screen
			direction = 4;
		} else { // left on screen
			direction = 0;
		}
	}

	m_pMissile->m_iWhichImageY = direction;
};

void FiredMissile::StopPlayingAll() {
	for (int i=0; i<10; i++) {
		if (m_pSound[st_Arrow+i] != NULL) m_pSound[st_Arrow+i]->Stop();
		if (m_pSound[st_Cold+i] != NULL) m_pSound[st_Cold+i]->Stop();
		if (m_pSound[st_Lightning+i] != NULL) m_pSound[st_Lightning+i]->Stop();
		if (m_pSound[st_Fire+i] != NULL) m_pSound[st_Fire+i]->Stop();
		m_pVol[st_Arrow+i] = -10001;
		m_pVol[st_Cold+i] = -10001;
		m_pVol[st_Lightning+i] = -10001;
		m_pVol[st_Fire+i] = -10001;
		m_pSoundObject[st_Arrow+i] = NULL;
		m_pSoundObject[st_Cold+i] = NULL;
		m_pSoundObject[st_Lightning+i] = NULL;
		m_pSoundObject[st_Fire+i] = NULL;
	}
}

void FiredMissile::ReleaseAll() {
	for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
}

FiredMissile::~FiredMissile() {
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


	if (m_pHolder!=NULL) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		m_pHolder->ob = NULL;
		int iRemove = pMainFrame->map_master->Remove( m_pHolder->pos, m_pHolder );
		if (!iRemove) iRemove = pMainFrame->map_master->FindAndRemove( m_pHolder );
		//if (iRemove)
			delete m_pHolder, m_pHolder = NULL;
		// else lets just rish losing a little memory
	}
	if (m_pMissile != NULL) {
		if (m_pMissile->m_pHolder != NULL) {
			m_pMissile->m_pHolder->ob = NULL;
			m_pMissile->m_pHolder = NULL; // doing something weird here
		}
	}
	if (m_pMissile != NULL) delete m_pMissile, m_pMissile = NULL;
}

void FiredMissile::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { 
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (!pMainFrame->DoObjects.Find( this )) pMainFrame->DoObjects.AddHead( this );
}

#define DEBUG_MISSILE
int FiredMissile::Do(unsigned long int time , MapMaster * )
{
	if (m_pMissile == NULL) return -2;
	if (m_pHolder == NULL) return -2;
	if (tTime == -1) tTime = time;
	int itime = (int) time;
	if (itime - tTime < tDt) return 0;
	int inum = (itime - tTime ) / tDt;
	tTime += inum * tDt;
	CPoint3D newpos = pos;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CPoint point;
#ifdef DEBUG_MISSILE
	point = CPoint( lPath.x, lPath.y );
#endif
	for (int i=0; i<inum; i++) {
		if (lPath.Done()) {
#ifdef DEBUG_MISSILE
			CPoint3D p3D(point.x, point.y, 0);
			ObjectHolder *pOH;
			// exclude the one who fired
			Object *pObj = m_pMissile->m_pFiredFrom ;
			CObList Ignore;  
			Ignore.AddHead( pObj );
			Ignore.AddHead( m_pMissile );
			if ( (pOH = pMainFrame->map_master->GetCollisionPartner( this, p3D, Ignore) ) != NULL) {
				//Hit( pOH );
				return -2;
			}
#endif
			Hit( NULL );
			break;
		}
		point = lPath.Iterate();
		CPoint3D p3D(point.x, point.y, 0);
		ObjectHolder *pOH;
		// exclude the one who fired
		Object *pObj = m_pMissile->m_pFiredFrom ;
		CObList Ignore;  
		Ignore.AddHead( pObj );
		Ignore.AddHead( m_pMissile );
		if ( (pOH = pMainFrame->map_master->GetCollisionPartner( this, p3D, Ignore) ) != NULL) {
			Hit( pOH );
			return -2;
		}
		else newpos = p3D;
	}

	if (lPath.Done()) {
#ifdef DEBUG_MISSILE
		CPoint3D p3D(point.x, point.y, 0);
		ObjectHolder *pOH;
		// exclude the one who fired
		Object *pObj = m_pMissile->m_pFiredFrom ;
		CObList Ignore;  
		Ignore.AddHead( pObj );
		Ignore.AddHead( m_pMissile );
		if ( (pOH = pMainFrame->map_master->GetCollisionPartner( this, p3D, Ignore) ) != NULL) {
			//Hit( pOH );
			return -2;
		}
#endif

		return -2;
	}
	else {
		pMainFrame->map_master->UpdateCell( pos, newpos, m_pHolder );
		pos = newpos;
		// change sound
		int iType = m_pMissile->m_iDamageType * 10;
		if (iType == 10) iType = 0;
		PlaySound( iType, 10, m_iSoundIndex, m_pSoundObject, m_pVol );
		//m_pHolder->pos = pos;
	}

	return 0;
	
}
 
void FiredMissile::Hit( ObjectHolder *pOH ) {
	int iLiveTarget = 1;
	if (m_pMissile == NULL) return;

	if ( pOH == NULL ) iLiveTarget = 0;
	else {
		Object *pObj = (*pOH)();
		if (pObj->Type() != PLAYER) {
			Object *pTarget = pObj;
			//pPlayer->DeliverAttack( pTarget, m_pMissile );
				
			// now figure out damage
			int iDamage = m_pMissile->DamageIfHit( NULL, NULL );

			pTarget->Hit( iDamage, m_pMissile->m_iDamageType ); 
			iLiveTarget = 0;
		}
		else { // hit a player
			Player *pTarget = (Player *) pObj;
			if (pTarget->living > 0)  { 
				Player *pAttacker = FindPlayer( m_iCasterNum );
				//pPlayer->DeliverAttack( pTarget, m_pMissile );
				int iHitProb = 0;
				iHitProb += m_pMissile->ChanceToHit( pAttacker, pTarget, GetMainFrame()->m_iMindSense );
					
				if (rand()%100 > iHitProb) { 
					// missed 
					return; 
				} 
   
				// now figure out damage
				pTarget->event_queue->Delay( 
					(unsigned long) (((pTarget->move_time * m_pMissile->m_iStun) / 100) * 0.5) );
				int iDamage = m_pMissile->DamageIfHit( pAttacker, pTarget );

				double fDamage = (double) iDamage / (double) pTarget->m_iHPTot;

				if (pAttacker != NULL) 
					pAttacker->ReceiveExperience( 0.01 * fDamage * pTarget->m_dExpTot * pTarget->m_dExpKludge, 
						Player::LONG_RANGE);
				pTarget->Hit( iDamage, m_pMissile->m_iDamageType ); 
			}
		}
	}

	if (!iLiveTarget) { // put it on ground
	}
}
  
   
Missile *LRWeapon::CreateMissile( Player *pPlayer ) {
	Missile *pMissile = NULL;
	LightSource *pLight = NULL;

	// pick type of Missile
	switch( m_iDamageType ) {
	case FIRE_HIT:
		pLight = new LightSource();
		pLight->m_iIntensity = 50;
		pMissile = new MagicMissile( 1, pPlayer, this, 10, Player::FIRE_HIT, pLight );
		break;
	case AIR_HIT:
		pLight = new LightSource();
		pLight->m_iIntensity = 20;
		pMissile = new MagicMissile( 2, pPlayer, this, 10, Player::AIR_HIT, pLight );
		break;
	case WATER_HIT:
		pLight = new LightSource();
		pLight->m_iIntensity = 20;
		pMissile = new MagicMissile( 3, pPlayer, this, 10, Player::WATER_HIT, pLight );
		break;
	default:
		pMissile = new Missile( pPlayer, this );
	}

	return pMissile;
}

IMPLEMENT_SERIAL( Bow, LRWeapon, 1 )
void Bow::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(LRWeapon));
	LRWeapon::Serialize( ar );
}

Bow::Bow(Missile *m) : LRWeapon(40, 7, 2, 20, m, "Bow") {
	m_pMissile = m;
	image =  &m_DDImage;
	Images = 1;
	m_iWeight = 17;
	manipulators.AddHead( new Manipulator(LRFIGHTHAND) ); 
	manipulators.AddHead( new Manipulator(LRHAND) ); 
	m_iValue = 100;
	m_cWhere = MISSILE_OBJECT;
	CreateBitmap();
}

Image Bow::m_DDImage;
Image Bow::m_DDInventoryImage[1];
int Bow::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage[0]++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 23, 23 );
		m_DDImage.SetHotPoint( 11, 11 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BOW, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage[0].SetCells( 1, 1 );
		m_DDInventoryImage[0].SetSurfaceCnt( 1 );
		m_DDInventoryImage[0].SetSize( 36, 33 );
		m_DDInventoryImage[0].SetHotPoint( 0, 0 );
		m_DDInventoryImage[0].SetShading( 0, 1 );
		m_DDInventoryImage[0].SetImageID( IDB_INV_BOW, 0, 1, 0 ); 
		m_DDInventoryImage[0].DirectDrawInit();
	}

	return 1;
}

int Bow::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<1; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<1; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Bow::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	//if (GetSpecialName()==CString("Sword")) return &m_DDInventoryImage[0];
	//else return &m_DDInventoryImage[1];
	return &m_DDInventoryImage[0];
}



IMPLEMENT_SERIAL( BowTraining, LRWeapon, 1 )
void BowTraining::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(LRWeapon));
	LRWeapon::Serialize( ar );
}

BowTraining::BowTraining(Missile *m) : LRWeapon(40, 4, 1, 20, m, "Training Bow") {
	m_pMissile = m;
	image =  &m_DDImage;
	Images = 1;
	m_iWeight = 10;
	manipulators.AddHead( new Manipulator(LRFIGHTHAND) ); 
	manipulators.AddHead( new Manipulator(LRHAND) ); 
	m_iValue = 10;
	m_cWhere = MISSILE_OBJECT;
	CreateBitmap();
}

Image BowTraining::m_DDImage;
Image BowTraining::m_DDInventoryImage[1];
int BowTraining::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage[0]++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 23, 23 );
		m_DDImage.SetHotPoint( 11, 11 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BOW, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage[0].SetCells( 1, 1 );
		m_DDInventoryImage[0].SetSurfaceCnt( 1 );
		m_DDInventoryImage[0].SetSize( 36, 33 );
		m_DDInventoryImage[0].SetHotPoint( 0, 0 );
		m_DDInventoryImage[0].SetShading( 0, 1 );
		m_DDInventoryImage[0].SetImageID( IDB_INV_BOW, 0, 1, 0 ); 
		m_DDInventoryImage[0].DirectDrawInit();
	}

	return 1;
}

int BowTraining::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<1; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<1; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *BowTraining::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	//if (GetSpecialName()==CString("Sword")) return &m_DDInventoryImage[0];
	//else return &m_DDInventoryImage[1];
	return &m_DDInventoryImage[0];
}



IMPLEMENT_SERIAL( Longbow, LRWeapon, 1 )
void Longbow::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(LRWeapon));
	LRWeapon::Serialize( ar );
}

Longbow::Longbow(Missile *m) : LRWeapon(30, 10, 3, 40, m, "Longbow") {
	image =  &m_DDImage;
	Images = 1;
	m_pMissile = m;
	m_iWeight = 23;
	manipulators.AddHead( new Manipulator(LRFIGHTHAND) ); 
	manipulators.AddHead( new Manipulator(LRHAND) ); 
	m_iValue = 150;
	m_cWhere = MISSILE_OBJECT;
	CreateBitmap();
}

Image Longbow::m_DDImage;
Image Longbow::m_DDInventoryImage[1];
int Longbow::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage[0]++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 33, 33 );
		m_DDImage.SetHotPoint( 16, 16 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BOW_LONG, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage[0].SetCells( 1, 1 );
		m_DDInventoryImage[0].SetSurfaceCnt( 1 );
		m_DDInventoryImage[0].SetSize( 36, 33 );
		m_DDInventoryImage[0].SetHotPoint( 0, 0 );
		m_DDInventoryImage[0].SetShading( 0, 1 );
		m_DDInventoryImage[0].SetImageID( IDB_INV_BOW_LONG, 0, 1, 0 ); 
		m_DDInventoryImage[0].DirectDrawInit();
	}

	return 1;
}

int Longbow::RemoveBitmap() {
	m_DDImage--;
	for (int i=0; i<1; i++) m_DDInventoryImage[i]--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		for (int i=0; i<1; i++) m_DDInventoryImage[i].CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

Image *Longbow::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	//if (GetSpecialName()==CString("Sword")) return &m_DDInventoryImage[0];
	//else return &m_DDInventoryImage[1];
	return &m_DDInventoryImage[0];
}


IMPLEMENT_SERIAL( FireBow, Longbow, 1 )
void FireBow::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Longbow));
	Longbow::Serialize( ar );
}

FireBow::FireBow(Missile *m) : Longbow( m ) {
	name = special_name = CString( "FireBow" );
	image =  &Longbow::m_DDImage;
	Images = 1;
	m_pMissile = m;
	m_iWeight = 23;
	//manipulators.AddHead( new Manipulator(LRFIGHTHAND) ); 
	//manipulators.AddHead( new Manipulator(LRHAND) ); 
	m_iValue = 2000;
	m_iDamageType = FIRE_HIT;
	m_iSpeed = 80;
	m_iDamRange = 15;
	m_iDamBase = 10;
	m_iRange = 35;
	m_iStun = 40;

	CreateBitmap();

	m_iMagicProp = 1;
	m_pMagicProp = new MagicProperties();
	m_pMagicProp->m_iFireDamage = 70;
	m_pMagicProp->m_szImageName = CString("FireBow.bmp");
}

IMPLEMENT_SERIAL( ColdBow, Longbow, 1 )
void ColdBow::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Longbow));
	Longbow::Serialize( ar );
}

ColdBow::ColdBow(Missile *m) : Longbow( m ) {
	image =  &Longbow::m_DDImage;
	Images = 1;
	m_pMissile = m;
	m_iWeight = 23;
	name = special_name = CString( "ColdBow" );
	//manipulators.AddHead( new Manipulator(LRFIGHTHAND) ); 
	//manipulators.AddHead( new Manipulator(LRHAND) ); 
	m_iValue = 2000;
	m_iDamageType = WATER_HIT;
	m_iSpeed = 80;
	m_iDamRange = 15;
	m_iDamBase = 10;
	m_iRange = 35;
	m_iStun = 40;

	CreateBitmap();

	m_iMagicProp = 1;
	m_pMagicProp = new MagicProperties();
	m_pMagicProp->m_iColdDamage = 70;
	m_pMagicProp->m_szImageName = CString("ColdBow.bmp");
}

IMPLEMENT_SERIAL( ShockBow, Longbow, 1 )

void ShockBow::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Longbow));
	Longbow::Serialize( ar );
}

ShockBow::ShockBow(Missile *m) : Longbow( m ) {
	image =  &Longbow::m_DDImage;
	name = special_name = CString( "ShockBow" );
	Images = 1;
	m_pMissile = m;
	m_iWeight = 23;
	//manipulators.AddHead( new Manipulator(LRFIGHTHAND) ); 
	//manipulators.AddHead( new Manipulator(LRHAND) ); 
	m_iValue = 2000;
	m_iDamageType = AIR_HIT;
	m_iSpeed = 80;
	m_iDamRange = 15;
	m_iDamBase = 10;
	m_iRange = 35;
	m_iStun = 40;

	CreateBitmap();

	m_iMagicProp = 1;
	m_pMagicProp = new MagicProperties();
	m_pMagicProp->m_iShockDamage = 70;
	m_pMagicProp->m_szImageName = CString("ShockBow.bmp");
}

