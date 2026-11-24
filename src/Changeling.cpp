#include "stdafx.h"
#include "Homeland.h"
#include "GroupTree.h"

#include "MainFrm.h"
#include <afx.h> 
#include "object.h"
#include "defs.h"
#include "bitmap.h"

#include "obj_hold.h"
#include "member.h"
#include "player.h"
#include "changeling.h" 
#include "manip.h"
#include "useable.h"
#include "weapon.h"
#include "armour.h"
#include "PlayerImages.h"
#include "DSound.h"
#include "PEvent.h"
#include "Bag.h"
#include "Globals.h"


IMPLEMENT_SERIAL( Changeling, Player, VERSIONABLE_SCHEMA|1 );

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

PlayerImages *Changeling::m_pPlayerImages;
int Changeling::m_iCnt;
void Changeling::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iMorphed;
		ar << m_szMorphImageName;
		ar << m_szMorphName;
	} else {
		ar >> m_iMorphed;
		ar >> m_szMorphImageName;
		ar >> m_szMorphName;
		if (m_iMorphed == -1) { // put into shell 
			// go into an egg
			event_queue->ClearAll();
			event_queue->Add(ObjectEvent::SPECIAL, 0, NULL, NULL, CPoint( 3, 0) );
		}
		if (m_iMorphed == 1) {
			TryLoadTestImages( m_szMorphImageName );
		}
	}
}

CDSound *Changeling::m_pSound[Changeling::ALLSOUNDS];

Changeling::Changeling() : Player(), m_pShell( NULL), m_szMorphImageName(_T("")), 
	m_pVictimImage( NULL ), m_szMorphName(_T("")) {
	m_iMorphed = 0;
	name = special_name = "Changeling";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[LAUGH] = new CDSound( "ChangelingLaugh.wav" );
		m_pSound[LAUGH2] = new CDSound( "ChangelingLaugh.wav" );
		m_pSound[HURT] = new CDSound( "ChangelingHurt.wav" );
		m_pSound[HURT2] = new CDSound( "ChangelingHurt.wav" );
		m_pSound[XFORM] = new CDSound( "ChangelingXForm.wav" );
		m_pSound[XFORM2] = new CDSound( "ChangelingXForm.wav" );
		m_pSound[DIE] = new CDSound( "ChangelingDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "Changeling" );

	// add darkness

	m_iDexterity = m_iDexterityTemp = 80;
	m_iStrength = m_iStrengthTemp = 60;
	m_iIntelligence = m_iIntelligenceTemp = 30;

	Weapon *wea = new IntrinsicWeapon(IW1, 100, 10, 3, 1, 50, "Teeth");
	Use( wea );
	m_iHPBase = 6;
	bodyparts.AddHead(new BodyPart(HUMANOIDCHEST) );
	SetLevel( 4 );
	m_iHPRem = m_iHPTot;

	m_iCurrentSpeed = m_iBaseSpeed = 150;

}

Changeling::~Changeling() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages;
		m_pPlayerImages = NULL;
		for (int i=0; i<ALLSOUNDS;i++) 
			if (m_pSound[i] != NULL) delete m_pSound[i], m_pSound[i] = NULL;
	}
	if (m_iMorphed > 0) {
		//if (m_pVictimImage != NULL) delete m_pVictimImage;
		m_pVictimImage = NULL;
	}
	if (m_pShell != NULL) delete m_pShell, m_pShell = NULL;
}

int Changeling::DeliverAttack(Player *defender, Weapon *pWeapon) {

	int iHit = Player::DeliverAttack( defender, pWeapon );

	// changelings morph
	if (!m_iMorphed) {
		m_iDodgeFoe = 1;
		PlayerImages *pPI = defender->GetPlayerImages();

		if (pPI != NULL) {
			m_szMorphImageName = pPI->m_szNode;
			m_pVictimImage = pPI;
		}
		m_szMorphName = defender->GetSpecialName();
		event_queue->Add(ObjectEvent::SPECIAL, 0, NULL, NULL, CPoint( 1, 0) );
	}

	return 1;
}


int Changeling::SpecialEvent( unsigned long true_time, const int &iEventNum ) {
	if (iEventNum == 1) {
		m_iMorphed = -1;  // run away and morph
		m_iDodgeFoe = 1;
		event_queue->Add(ObjectEvent::SPECIAL, true_time+int(2000), NULL, NULL, CPoint( 2, 0) );
		FigureDo(true_time, GetMapMaster()); 
	} else if (iEventNum == 2) {
		PlayerImages *pPI = GetPlayerImages();

		// go into an egg
		event_queue->ClearAll();
		pPI->SetImageAction( this, PlayerImages::ATTACK3, true_time, 500 );
		event_queue->Add(ObjectEvent::SPECIAL, true_time+int(500), NULL, NULL, CPoint( 3, 0) );
		if (m_pHolder != NULL) 
			m_pSound[ XFORM ]->Play( m_pHolder->pos );  
	} else if (iEventNum == 3) {
		PlayerImages *pPI = GetPlayerImages();

		// stay in an egg
		event_queue->ClearAll();
		pPI->SetImageAction( this, PlayerImages::ATTACK4, true_time, 4000 );
		m_pShell = new Armour(100, 99, HUMANOIDCHEST, "Shell");
		event_queue->Add(ObjectEvent::SPECIAL, true_time+int(4000), NULL, NULL, CPoint( 4, 0) );
		AddUseable( m_pShell );
	} else if (iEventNum == 4) {
		RemoveUseable( m_pShell );
		delete m_pShell, m_pShell = NULL;
		event_queue->ClearAll();

		m_iDodgeFoe = 0;
		m_iMorphed = 1;
		if (m_pVictimImage == NULL) TryLoadTestImages( m_szMorphImageName );
	}

	return 1;
}

void Changeling::SetPlayerImages(PlayerImages *pPI)
{ 
	if (m_iMorphed == 1) {
		if (pPI != NULL) m_pVictimImage = pPI;
	}
	else {
		if (pPI != NULL) m_pPlayerImages = pPI; 
	}
};

PlayerImages *Changeling::GetPlayerImages() { 
	if (m_iMorphed == 1) {
		return m_pVictimImage;
	}
	return m_pPlayerImages; 
}

CString Changeling::GetSpecialName() {
	if (m_iMorphed == 1) return m_szMorphName;
	else return Player::GetSpecialName();
}

int Changeling::Dead() { 
	m_iMorphed = 2; // return to old image

	return Player::Dead();
}
