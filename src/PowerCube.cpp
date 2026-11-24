// PowerCube.cpp: implementation of the PowerCube class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Homeland.h"
#include "PowerCube.h"
#include "Obj_hold.h"
#include "Player.h"
#include "Spells.h"
#include "walls.h"
#include "MainFrm.h"
#include "DSound.h"
#include "Globals.h"
#include "DDEdit.h"
#include "DMouse.h"
#include "DSound.h"
#include "Magic.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDSound *PowerCube::m_pSoundCharged;
CDSound *PowerCube::m_pSoundDischarged;

PowerCube::PowerCube() : Object( "Cogo'Septem" ), 
	m_iCharge( 0 ), m_iChargeNum( 0 )
{
	image = &m_DDImage;
	m_iWeight = 5;
	Images = 1;
	CreateBitmap();
	Reset( 0 );
	m_iDelTime = 150;
}

IMPLEMENT_SERIAL( PowerCube, Object, VERSIONABLE_SCHEMA|2 );

void PowerCube::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );
	
	if (ar.IsStoring()) {
		ar << m_iType << m_iCharge << m_iChargeNum;
	} else {
		if (nVersion > 1) ar >> m_iType >> m_iCharge >> m_iChargeNum;
	}
}

Image PowerCube::m_DDImage;
int PowerCube::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 15, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 35, 26 );
		m_DDImage.SetHotPoint( 17, 23 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_POWERCUBE, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
		m_pSoundCharged = new CDSound( "Cube.wav" );
		m_pSoundDischarged = new CDSound( "Cube.wav" );
	}

	return 1;
}

int PowerCube::RemoveBitmap() {
	m_DDImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		delete m_pSoundCharged, m_pSoundCharged = NULL;
		delete m_pSoundDischarged, m_pSoundDischarged = NULL;
	}
	image = NULL;
	return 1;
}

PowerCube::~PowerCube()
{
	RemoveBitmap();
}

PowerCube &PowerCube::operator=(const PowerCube &cube) {
	m_iType = cube.m_iType;
	m_iCharge = cube.m_iCharge;
	m_iChargeNum = cube.m_iChargeNum;

	return *this;
}

Object *PowerCube::Duplicate() {
	PowerCube *pPowerCube = (PowerCube *) Object::Duplicate();
	*pPowerCube = *this;

	return pPowerCube;
}

void PowerCube::Reset( int iPlay ) {
	m_iChargeNum--;
	if (m_iChargeNum<=0) {
		m_iCharge = 0;  
		m_iWhichImageX = 0;
		m_iChargeNum = 0;
	}
	if (iPlay && m_pSoundDischarged != NULL) m_pSoundDischarged->Play();
}

void PowerCube::Set( const int &iCharge, int iChargeNum ) {
	m_iChargeNum += iChargeNum;
	m_iCharge = iCharge;
	m_iWhichImageX = 1;
	if (m_pSoundCharged != NULL) m_pSoundCharged->Play();
}

int PowerCube::CanUseOn( Object *pObject ) { 
	// section for charging
	if (pObject->IsKindOf( RUNTIME_CLASS( PowerCubeStand ) )) {
		// possibly charge it
		return 1;
	}

	// section for discharging
	if (pObject->IsKindOf( RUNTIME_CLASS( Player ) )) {
		Player *pPlayer = (Player *) pObject;
		if (m_iType == STANDARD) {
			return 1;
		}
	} else if (pObject->IsKindOf( RUNTIME_CLASS( FrontDoorBrick ) ) ||
		pObject->IsKindOf( RUNTIME_CLASS( SideDoorBrick ) ) ) {
		Wall *pWall = (Wall *) pObject;
		if (m_iType == CHILDS) {
			return 1;
		}
	}
	return 0; 
}

CString PowerCube::GetSpecialName() {
	CString szBase = Object::GetSpecialName();
	CString szFinal = szBase;
	if (m_iType == CHILDS) {
		szFinal += CString( " - Horsies" );
		if (m_iCharge == PowerCubeStand::HEAL) {
			szFinal += CString( ", glowing red" );
		} else if (m_iCharge == PowerCubeStand::STRENGTH) {
			szFinal += CString( ", glowing blue" );
		} else if (m_iCharge == PowerCubeStand::SPEED) {
			szFinal += CString( ", glowing green" );
		} else if (m_iCharge == PowerCubeStand::TOUGHSKIN) {
			szFinal += CString( ", glowing yellow" );
		}
	}
	if (m_iType == STANDARD) {
		szFinal += CString( " - Stars" );
		if (m_iCharge == PowerCubeStand::HEAL) {
			szFinal += CString( ", glowing red" );
		} else if (m_iCharge == PowerCubeStand::STRENGTH) {
			szFinal += CString( ", glowing blue" );
		} else if (m_iCharge == PowerCubeStand::SPEED) {
			szFinal += CString( ", glowing green" );
		} else if (m_iCharge == PowerCubeStand::TOUGHSKIN) {
			szFinal += CString( ", glowing yellow" );
		} else if (m_iCharge == PowerCubeStand::RESTORE_MANA) {
			szFinal += CString( ", glowing purple" );
		}
	}

	return szFinal;
}

int PowerCube::Use( Player *pPlayer, int iVal ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->Target( pMainFrame->paused = 1 );
	pMainFrame->m_pUseOnTarget = this;
	pMainFrame->m_pTargetUser = pPlayer;
	CString szInfo;
	szInfo.Format( "Use Cogo'Septem on..." );
	pMainFrame->m_pInfoWnd->SetText( szInfo );
	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL) {
		pMouse->SetTempCursor( image );
	}
	return 2;
}


int PowerCube::UseOn( Player *pUsing, Object *pUsedOn) {

	// section for charging
	if (pUsedOn->IsKindOf( RUNTIME_CLASS( PowerCubeStand ) )) {
		// possibly charge it
		PowerCubeStand *pStand = (PowerCubeStand *) pUsedOn;
		if (m_iType == CHILDS) {
			if (pStand->m_iType == PowerCubeStand::HEAL) {
				Set( PowerCubeStand::HEAL+1000 );
			} else if (pStand->m_iType == PowerCubeStand::STRENGTH) {
				Set( PowerCubeStand::STRENGTH+1000 );
			} else if (pStand->m_iType == PowerCubeStand::SPEED) {
				Set( PowerCubeStand::SPEED+1000 );
			} else if (pStand->m_iType == PowerCubeStand::TOUGHSKIN) {
				Set( PowerCubeStand::TOUGHSKIN+1000 );
			}
		}
		if (m_iType == STANDARD) {
			if (pStand->m_iType == PowerCubeStand::HEAL) {
				Set( PowerCubeStand::HEAL );
			} else if (pStand->m_iType == PowerCubeStand::STRENGTH) {
				Set( PowerCubeStand::STRENGTH );
			} else if (pStand->m_iType == PowerCubeStand::SPEED) {
				Set( PowerCubeStand::SPEED );
			} else if (pStand->m_iType == PowerCubeStand::TOUGHSKIN) {
				Set( PowerCubeStand::TOUGHSKIN );
			} else if (pStand->m_iType == PowerCubeStand::RESTORE_MANA) {
				Set( PowerCubeStand::RESTORE_MANA );
			}
		}
	}

	// section for discharging
	if (pUsedOn->IsKindOf( RUNTIME_CLASS( Player ) )) {
		Player *pPlayer = (Player *) pUsedOn;
		if (m_iType == STANDARD) {
			if (m_iCharge == PowerCubeStand::HEAL) {
				pPlayer->m_iHPRem += ( 10 + ::rand()%10 );
				if (pPlayer->m_iHPRem >= pPlayer->m_iHPTot) 
					pPlayer->m_iHPRem = pPlayer->m_iHPTot;
				Reset();
			} else if (m_iCharge == PowerCubeStand::STRENGTH) {
				Spell *pSpell =  new Strength();
				pSpell->Cast( NULL, pPlayer );
				Reset();
			} else if (m_iCharge == PowerCubeStand::SPEED) {
				Spell *pSpell =  new Haste();
				pSpell->Cast( NULL, pPlayer );
				Reset();
			} else if (m_iCharge == PowerCubeStand::TOUGHSKIN) {
				Spell *pSpell =  new Toughskin();
				pSpell->Cast( NULL, pPlayer );
				Reset();
			} else if (m_iCharge == PowerCubeStand::RESTORE_MANA) {
				if (pPlayer->magic != NULL) {
					Magic *pMag = pPlayer->magic;
					pMag->m_iRemMana += ( 10 + ::rand()%10 );
					if (pMag->m_iRemMana >= pMag->m_iTotMana) pMag->m_iRemMana = pMag->m_iTotMana;
				}
				Reset();
			}
		}
	} else if (pUsedOn->IsKindOf( RUNTIME_CLASS( Wall ) )) {
		Wall *pWall = (Wall *) pUsedOn;
		if (m_iType == CHILDS) {
			if (pWall->m_iKeyNum == m_iCharge) { //its a match!!!
				pWall->ReceiveSignal( 3, pUsing ); // try to unlock
				Reset();
			} else {
				pWall->UnlockSound();
				Reset();
			}
		}
	}

	// unpause it
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->paused = 0;
	((CWnd *) pMainFrame->m_pInventory)->RedrawWindow(); // this'll redraw it

	return 0;
}


PowerCubeStand::PowerCubeStand() : Object( "Nutrio'Septem" )
{
	moveable = 0;
	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
}

PowerCubeStand::~PowerCubeStand()
{
}

PowerCubeStand &PowerCubeStand::operator=(const PowerCubeStand &stand) {
	m_iType = stand.m_iType;

	return *this;
}

Object *PowerCubeStand::Duplicate() {
	PowerCubeStand *pPowerCubeStand = (PowerCubeStand *) Object::Duplicate();
	*pPowerCubeStand = *this;

	return pPowerCubeStand;
}

IMPLEMENT_SERIAL( PowerCubeStand, Object, VERSIONABLE_SCHEMA|2 );

void PowerCubeStand::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );
	
	if (ar.IsStoring()) {
		ar << m_iType;
	} else {
		if (nVersion > 1)
			ar >> m_iType;
	}
}

Image PowerCubeStand::m_DDImage;
int PowerCubeStand::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 19, 41 );
		m_DDImage.SetHotPoint( 9, 31 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_POWERCUBESTAND, 0, 1, i ); 
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

CString PowerCubeStand::GetSpecialName() {
	CString szBase = Object::GetSpecialName();
	CString szFinal = szBase;
	if (m_iType == HEAL) {
		szFinal += CString( " - Sun" );
	}
	if (m_iType == STRENGTH) {
		szFinal += CString( " - Mighty Oak" );
	}
	if (m_iType == SPEED) {
		szFinal += CString( " - Hourglass" );
	}
	if (m_iType == TOUGHSKIN) {
		szFinal += CString( " - Shield" );
	}
	if (m_iType == RESTORE_MANA) {
		szFinal += CString( " - Wavy Lines" );
	}

	return szFinal;
}

