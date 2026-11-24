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
#include "Potions.h"
#include "DMouse.h"
#include "Spells.h"
#include "Magic.h"
#include "DSound.h"


IMPLEMENT_SERIAL( Potion, Useable, 1 );

void Potion::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Useable));
	Useable::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iType;
	} else {
		ar >> m_iType;
		SetType( m_iType );
	}
}

CDSound *Potion::m_pSound[Potion::st_AllSounds];
int Potion::m_iCnt;
Potion::Potion() : Useable( "Potion" ) {
	m_iValue = 10;
	image = &m_DDImage;
	Images = 1;
	CreateBitmap();
	SetType( EMPTY );
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Drink] = new CDSound( "Swallow.wav" );
		m_pSound[st_Drink2] = new CDSound( "Swallow.wav" );
	}
}

Potion::~Potion() {
	RemoveBitmap();
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
};

Object *Potion::Duplicate() {
	CRuntimeClass* pRuntimeClass = GetRuntimeClass();
	Object *pNewObject = (Object *) pRuntimeClass->CreateObject();

	Potion *pPotion = (Potion *) pNewObject;
	//*pPotion = *this;
	pPotion->SetType( this->m_iType );
	return pPotion;
}

void Potion::SetType( const int &iType ) {
	m_iType = iType;
	switch( m_iType ) {
	case EMPTY:
		SetName("Empty potion");
		m_iWeight = 3;
		m_iWhichImageX = EMPTY;
		break;
	case HEAL:
		m_iWeight = 9;
		SetName("Potion of Healing");
		m_iWhichImageX = HEAL;
		break;
	case RESTORE_MANA:
		m_iWeight = 9;
		SetName("Potion of Restore Mana");
		m_iWhichImageX = RESTORE_MANA;
		break;
	case STRENGTH:
		m_iWeight = 9;
		SetName("Potion of Strength");
		m_iWhichImageX = STRENGTH;
		break;
	case SPEED:
		m_iWeight = 9;
		SetName("Potion of Speed");
		m_iWhichImageX = SPEED;
		break;
	case TOUGHSKIN:
		m_iWeight = 9;
		SetName("Potion of Toughskin");
		m_iWhichImageX = TOUGHSKIN;
		break;
	case CURE_POISON:
		m_iWeight = 9;
		SetName("Potion of Cure Poison");
		m_iWhichImageX = CURE_POISON;
		break;
	case ELIXIR_STR:
		m_iWeight = 9;
		SetName("Elixir of Strength");
		m_iWhichImageX = ELIXIR_STR;
		break;
	case ELIXIR_INT:
		m_iWeight = 9;
		SetName("Elixir of Enlightenment");
		m_iWhichImageX = ELIXIR_STR;
		break;
	case ELIXIR_DEX:
		m_iWeight = 9;
		SetName("Elixir of Dexterity");
		m_iWhichImageX = ELIXIR_STR;
		break;
	case ELIXIR_POWER:
		m_iWeight = 9;
		SetName("Elixir of Power");
		m_iWhichImageX = ELIXIR_STR;
		break;
	case RESTORE_ALERTNESS:
		m_iWeight = 9;
		SetName("Potion of Alertness");
		m_iWhichImageX = ELIXIR_STR;
		break;
	}
}

int Potion::Use( Player *pPlayer, int iVal ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (m_iType == EMPTY) {
		CString szInfo;
		szInfo.Format( "Empty potion..." );
		pMainFrame->m_pInfoWnd->SetText( szInfo );
		return 2;
	}

	pMainFrame->paused = 1;
	pMainFrame->Target( 3 ); // can be used at a distance... why not
	pMainFrame->m_pUseOnTarget = this;
	pMainFrame->m_pTargetUser = pPlayer;
	CString szInfo;
	if (m_iType < ELIXIR_STR) 
		szInfo.Format( "Use Potion on..." );
	else 
		szInfo.Format( "Use Elixir on..." );
	pMainFrame->m_pInfoWnd->SetText( szInfo );
	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL) {
		m_DDInventoryImage.whichx = m_iWhichImageX;
		m_DDInventoryImage.whichy = m_iWhichImageY;
		pMouse->SetTempCursor( &m_DDInventoryImage );
	}
	return 2;
}

int Potion::CanUseOn( Object *pObject ) { 
	if (pObject->IsKindOf( RUNTIME_CLASS( Player ) ) ) {
		Player *pPlayer = (Player *) pObject;
		if (pPlayer->living > 0 && pPlayer->control_player !=0 ) return 1;
	}
	return 0; 
}

Image Potion::m_DDImage, Potion::m_DDInventoryImage;
int Potion::CreateBitmap() {
	m_DDImage++;
	m_DDInventoryImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 8, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 18, 17 );
		m_DDImage.SetHotPoint( 9, 13 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_POTIONS, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();

		m_DDInventoryImage.SetCells( 8, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 33 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_POTIONS_INV, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

Image *Potion::GetInventoryImage() {
	//m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage;
}

int Potion::RemoveBitmap() {
	m_DDImage--;
	m_DDInventoryImage--;
	if (m_DDImage.m_iNumInUse == 0) {
		m_DDImage.CleanupDirectDraw();
		m_DDInventoryImage.CleanupDirectDraw();
	}
	image = NULL;
	return 1;
}

int Potion::UseOn( Player *pUsing, Object *pUsedOn) {
	app_assert( pUsing != NULL && pUsedOn != NULL );

	if (pUsedOn->Type() != PLAYER) return 0;
	Player *pPlayerUsedOn = (Player *) pUsedOn;
	//pUsing->RemoveItem( this );

	int iUsed = 0;

	switch( m_iType ) {
	case EMPTY:
		SetName("Empty potion");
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
		int iPerc = pMag->m_iTotMana / 2;
		if (iPerc < 10) iPerc = 10;
		pMag->m_iRemMana += ( 10 + ::rand()%iPerc );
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
		break;
	case CURE_POISON:{
		Spell *pSpell =  new CurePoison();
		pSpell->Cast( NULL, pPlayerUsedOn );
		iUsed = 1;
		delete pSpell;
				   }
		break;
	case ELIXIR_STR:{
		pPlayerUsedOn->m_iStrength++;
		pPlayerUsedOn->m_iStrengthTemp++;
		iUsed = 1;
				   }
		break;
	case ELIXIR_INT:{
		pPlayerUsedOn->m_iIntelligence++;
		pPlayerUsedOn->m_iIntelligenceTemp++;
		iUsed = 1;
				   }
		break;
	case ELIXIR_DEX:{
		pPlayerUsedOn->m_iDexterity++;
		pPlayerUsedOn->m_iDexterityTemp++;
		iUsed = 1;
				   }
		break;
	case ELIXIR_POWER:{
		pPlayerUsedOn->m_iIntelligence++;
		pPlayerUsedOn->m_iStrength++;
		pPlayerUsedOn->m_iStrengthTemp++;
		pPlayerUsedOn->m_iIntelligenceTemp++;
		pPlayerUsedOn->m_iDexterity++;
		pPlayerUsedOn->m_iDexterityTemp++;
		iUsed = 1;
					  }
		break;
	case RESTORE_ALERTNESS:{
		pPlayerUsedOn->m_dAlertness += 30.0;
		if (pPlayerUsedOn->m_dAlertness > 99.0) pPlayerUsedOn->m_dAlertness = 99.0;
		iUsed = 1;
				   }
		break;
	}

	// unpause it
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->paused = 0;

	if (iUsed) {
		if (m_pSound != NULL) PlaySound( pUsing, st_Drink, 2 );
		SetType( EMPTY );
		((CWnd *) pMainFrame->m_pInventory)->RedrawWindow(); // this'll redraw it
	}

	return 0;
}


