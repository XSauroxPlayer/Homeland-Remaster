#include "stdafx.h"
#include "Homeland.h"

#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "object.h"
#include "bitmap.h"
#include "useable.h"
#include "MainFrm.h"
#include "Map.h"
#include "Player.h"
#include "MapCell.h"
#include "Globals.h"
#include "DDEdit.h"
#include "Scroll.h"
#include "DMouse.h"
#include "DSound.h"
#include "Magic.h"
#include "Spells.h"
#include "Group.h"

IMPLEMENT_SERIAL( Scroll, Useable, VERSIONABLE_SCHEMA|2 );

void Scroll::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Useable));
	Useable::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iType;
		ar << m_iGroup;
	} else {
		ar >> m_iType;
		if (nVersion > 1) ar >> m_iGroup;
		SetType( m_iType );
	}
}

CDSound *Scroll::m_pSound;
Scroll::Scroll() : Useable( "Scroll" ) {
	m_iValue = 10;
	image = &m_DDImage;
	Images = 1;
	m_iWeight = 1;
	m_iGroup = 0;
	CreateBitmap();
	SetType( EMPTY );
}

Object *Scroll::Duplicate() {
	CRuntimeClass* pRuntimeClass = GetRuntimeClass();
	Object *pNewObject = (Object *) pRuntimeClass->CreateObject();

	Scroll *pScroll = (Scroll *) pNewObject;
	//*pPotion = *this;
	pScroll->m_iGroup = this->m_iGroup;
	pScroll->SetType( this->m_iType );
	return pScroll;
}

void Scroll::SetType( const int &iType ) {
	m_iType = iType;
	//m_iWhichImageX = m_iType;
	if (GetSpecialName() != CString("Scroll") &&
		GetSpecialName() != CString("Blank Scroll")) return;

	switch( m_iType ) {
	case EMPTY:
		SetName("Blank Scroll");
		break;
	case HEAL:
		SetName("Scroll of Healing");
		break;
	case RESTORE_MANA:
		SetName("Scroll of Restore Mana");
		break;
	case STRENGTH:
		SetName("Scroll of Strength");
		break;
	case SPEED:
		SetName("Scroll of Speed");
		break;
	case TOUGHSKIN:
		SetName("Scroll of Toughskin");
		break;
	case SUNLIGHT:
		SetName("Scroll of SunLight");
		break;
	case INVISIBLE:
		SetName("Scroll of Invisibility");
		break;
	}
	if (m_iGroup) {
		CString szName;
		szName.Format( "%s - Group", GetSpecialName() );
		SetName( szName );
	}
}

int Scroll::Use( Player *pPlayer, int iVal ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (m_iType == EMPTY) {
		CString szInfo;
		szInfo.Format( "Blank scroll..." );
		pMainFrame->m_pInfoWnd->SetText( szInfo );
		return 2;
	}

	if (m_iType==SUNLIGHT) {
		UseOn( pPlayer, pPlayer );
		return 1;
	}
	if (m_iType==INVISIBLE && m_iGroup) {
		UseOn( pPlayer, pPlayer );
		return 1;
	}

	pMainFrame->paused = 1;
	pMainFrame->Target( 3 ); // can be used at a distance... why not
	pMainFrame->m_pUseOnTarget = this;
	pMainFrame->m_pTargetUser = pPlayer;
	CString szInfo;
	szInfo.Format( "Use Scroll on..." );
	pMainFrame->m_pInfoWnd->SetText( szInfo );
	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL) {
		pMouse->SetTempCursor( image );
	}
	return 2;
}

int Scroll::CanUseOn( Object *pObject ) { 
	if (pObject->IsKindOf( RUNTIME_CLASS( Player ) ) ) return 1;
	return 0; 
}

Image Scroll::m_DDImage;
int Scroll::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 30, 22 );
		m_DDImage.SetHotPoint( 12, 12 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_SCROLL, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();

		m_pSound = new CDSound( "SpellOK.wav" );
	}

	return 1;
}

int Scroll::RemoveBitmap() {
	m_DDImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		delete m_pSound, m_pSound = NULL;
	}
	image = NULL;
	return 1;
}

int Scroll::UseOn( Player *pUsing, Object *pUsedOn) {
	app_assert( pUsing != NULL && pUsedOn != NULL );

	if (pUsedOn->Type() != PLAYER) return 0;
	Player *pPlayerUsedOn = (Player *) pUsedOn;
	int iUsed = 0;

	switch( m_iType ) {
	case EMPTY:
		SetName("Blank Scroll");
		break;
	case HEAL:
		pPlayerUsedOn->m_iHPRem += ( 10 + ::rand()%10 );
		if (pPlayerUsedOn->m_iHPRem >= pPlayerUsedOn->m_iHPTot)
			pPlayerUsedOn->m_iHPRem = pPlayerUsedOn->m_iHPTot;
		iUsed = 1;
		break;
	case RESTORE_MANA: {
		if (pPlayerUsedOn->magic == NULL) break;
		Magic *pMag = pPlayerUsedOn->magic;
		pMag->m_iRemMana += ( 10 + ::rand()%10 );
		if (pMag->m_iRemMana >= pMag->m_iTotMana) pMag->m_iRemMana = pMag->m_iTotMana;
		iUsed = 1;
					   }
		break;
	case STRENGTH: {
		Spell *pSpell =  new Strength();
		pSpell->Cast( NULL, pPlayerUsedOn );
		iUsed = 1;
				   }
		break;
	case SPEED:{
		Spell *pSpell =  new Haste();
		pSpell->Cast( NULL, pPlayerUsedOn );
		iUsed = 1;
				   }
		break;
	case TOUGHSKIN:{
		Spell *pSpell =  new Toughskin();
		pSpell->Cast( NULL, pPlayerUsedOn );
		iUsed = 1;
				   }
	case SUNLIGHT:{
		Spell *pSpell =  new Sunlight();
		pSpell->Cast( pUsing, NULL );
		iUsed = 1;
				   }
	case INVISIBLE:{
		Spell *pSpell = new Invisibility();
		if (!m_iGroup) 
			pSpell->Cast( NULL, pPlayerUsedOn );
		else {
			Group *pGroup = pPlayerUsedOn->Parent;
			app_assert( pGroup != NULL );
			POSITION POS = pGroup->GetHeadPosition();
			while (POS != NULL) {
				Member *pMem = (Member *) pGroup->GetNext( POS );
				if (pMem->Type() == PLAYER) {
					Player *pTarget = (Player *) pMem;
					pSpell->Cast( NULL, pTarget );
				}
			}
		}
		iUsed = 1;
					  }
		break;
	}

	// unpause it
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->paused = 0;
	if (iUsed) {
		if (m_pSound != NULL) m_pSound->Play();
		pUsing->RemoveItem( this );
		return 1; // will be deleted
	}

	return 0;
}


