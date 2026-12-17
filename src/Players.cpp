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
#include "players.h" 
#include "manip.h"
#include "useable.h"
#include "weapon.h"
#include "armour.h"
#include "Magic.h"
#include "Spells.h"
#include "PlayerImages.h"
#include "DSound.h"
#include "PEvent.h"
#include "Bag.h"
#include "LightSource.h"
#include "Group.h"
#include "randlist.h"
#include "HumanColor.h"
#include "MagicProperties.h"
#include "PlayerMove.h"
#include "UnusedNumber.h"
#include "Objects.h"
#include "GroupFormation.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define NEW_PLAYER_IMAGES

CString PlayerImages::m_szFileName;
void InitializePlayers() {
	for (int i=0; i< _countof( Human::m_iCnt ); i++)  // was NUM_NPC (10): wrote past the array
		Human::m_iCnt[ i ] = 0;

	PlayerImages::m_szFileName = CString("PlayerImages.dat");
	PlayerImages::m_ColorImage.Set( 320, 300, 0, 0, 0, 1, 1 );
	CGroupFormation::m_ColorImage.Set( 320, 300, 0, 0, 0, 1, 1 );
}



IMPLEMENT_SERIAL( ClearHound, Player, VERSIONABLE_SCHEMA|1 );
PlayerImages *ClearHound::m_pPlayerImages;
int ClearHound::m_iCnt;
void ClearHound::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
		if (m_pBag->m_iBagType != CBag::DEAD) m_pBag->m_iBagType = CBag::DOGPACK;
	}
}

CDSound *ClearHound::m_pSound[ClearHound::st_AllSounds];

ClearHound::ClearHound() : Player() {
	name = special_name = "ClearHound";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_BarkAttack] = new CDSound( "DogAttack.wav" );
		m_pSound[st_BarkAttack2] = new CDSound( "DogAttack.wav" );
		m_pSound[st_BarkAttack3] = new CDSound( "DogAttack.wav" );
		m_pSound[st_Whimper] = new CDSound( "DogWhimper.wav" );
		m_pSound[st_Whimper2] = new CDSound( "DogWhimper.wav" );
		m_pSound[st_Die] = new CDSound( "DogDie.wav" );
		m_pSound[st_Die2] = new CDSound( "DogDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "DarkHound" );

	// add darkness
	ModifyPlayer();
	m_iDexterity = m_iDexterityTemp = 70;
	m_iStrength = m_iStrengthTemp = 50;
	m_iIntelligence = m_iIntelligenceTemp = 40;

	Weapon *wea = new IntrinsicWeapon(IW1, 90, 10, 3, 1, 50, "Teeth", WATER_HIT );
	Use( wea );
	m_iHPBase = 9;
	SetLevel( 3 );
	m_iHPRem = m_iHPTot;

	bodyparts.AddHead(new BodyPart( DOGHEAD ) );
	bodyparts.AddHead(new BodyPart( DOGBODY ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDNECK ) );

	manipulator.AddHead(new Manipulator(MOUTH) );

	m_iCurrentSpeed = m_iBaseSpeed = 150;

	m_pBag->m_iBagType = CBag::DOGPACK;
	m_iChasing = 1;

}

void ClearHound::ModifyPlayer() {
	m_pMagicProp->m_iInvisible = 1;
}

ClearHound::~ClearHound() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	// Light will be deleting thru ~Player... by delete Using.RemoveHead();
	//delete m_pLight, m_pLight = NULL;
}


IMPLEMENT_SERIAL( Chomper, Player, VERSIONABLE_SCHEMA|1 );
PlayerImages *Chomper::m_pPlayerImages;
int Chomper::m_iCnt;
void Chomper::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
}

CDSound *Chomper::m_pSound[Chomper::st_AllSounds];

Chomper::Chomper() : Player() {
	name = special_name = "Chomper";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "ChomperAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "ChomperAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "ChomperHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "ChomperHurt.wav" );
		m_pSound[st_Die] = new CDSound( "ChomperDie.wav" );
		m_pSound[st_Die2] = new CDSound( "ChomperDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "Chomper" );

	// add darkness
	m_iDexterity = m_iDexterityTemp = 50;
	m_iStrength = m_iStrengthTemp = 95;
	m_iIntelligence = m_iIntelligenceTemp = 10;
	m_iHPBase = 14;
	SetLevel( 6 ); // base level is 10
	m_iHPRem = m_iHPTot;
	m_iBaseDamageAbsorption = 70;
	m_iRadius = 9;

	Weapon *wea = new IntrinsicWeapon(IW1, 90, 20, 6, 1, 50, "Chomp");
	Use( wea );

	m_iCurrentSpeed = m_iBaseSpeed = 70;
	m_iChasing = 1;

}

Chomper::~Chomper() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	// Light will be deleting thru ~Player... by delete Using.RemoveHead();
	//delete m_pLight, m_pLight = NULL;
}

int Chomper::Dead() {
	int iRand = ::rand()%100;
	Object *pGem = NULL;
	if (iRand < 1) {
		pGem = new Gem( Gem::LARGE_DIAMOND ); 
	} else if (iRand < 5) {
		pGem = new Gem( Gem::LARGE_EMERALD ); 
	} else if (iRand < 10) {
		pGem = new Gem( Gem::SMALL_DIAMOND ); 
	} else if (iRand < 15) {
		pGem = new Gem( Gem::LARGE_SAPPHIRE ); 
	} else if (iRand < 30) {
		pGem = new Gem( Gem::SMALL_EMERALD ); 
	} else if (iRand < 40) {
		pGem = new Gem( Gem::LARGE_RUBY ); 
	} else if (iRand < 70) {
		pGem = new Gem( Gem::SMALL_SAPPHIRE ); 
	} else {
		pGem = new Gem( Gem::SMALL_RUBY ); 
	}
	if (pGem != NULL) AddItem( pGem );
	
	return Player::Dead();
}


IMPLEMENT_SERIAL( DarkHound, Player, VERSIONABLE_SCHEMA|1 );
PlayerImages *DarkHound::m_pPlayerImages;
int DarkHound::m_iCnt;
void DarkHound::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
		if (m_pBag->m_iBagType != CBag::DEAD) m_pBag->m_iBagType = CBag::DOGPACK;
	}
}

CDSound *DarkHound::m_pSound[DarkHound::st_AllSounds];

DarkHound::DarkHound() : Player() {
	name = special_name = "DarkHound";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_BarkAttack] = new CDSound( "DogAttack.wav" );
		m_pSound[st_BarkAttack2] = new CDSound( "DogAttack.wav" );
		m_pSound[st_BarkAttack3] = new CDSound( "DogAttack.wav" );
		m_pSound[st_Whimper] = new CDSound( "DogWhimper.wav" );
		m_pSound[st_Whimper2] = new CDSound( "DogWhimper.wav" );
		m_pSound[st_Die] = new CDSound( "DogDie.wav" );
		m_pSound[st_Die2] = new CDSound( "DogDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "DarkHound" );



	// add darkness
	m_pLight = new MageLight( -1 );
	m_pLight->m_iIntensity = m_pLight->m_iTempIntensity = -50;
	m_pLight->m_bFlicker = FALSE;
	m_pLight->m_iOn = 1;
	CCanUse CanUse = CanAddUseable( m_pLight );
	switch( CanUse.m_iError ) {
		case CCanUse::CAN_USE:
		case CCanUse::CONFLICT:
			// will automatically kill old spells
			Use( m_pLight );
			break;
		case CCanUse::NOT_ABLE:
		case CCanUse::UNUSEABLE:
			delete m_pLight;
			DDMessageBox( "Eh?" );
			break;
	}

	m_iDexterity = m_iDexterityTemp = 70;
	m_iStrength = m_iStrengthTemp = 50;
	m_iIntelligence = m_iIntelligenceTemp = 40;

	Weapon *wea = new IntrinsicWeapon(IW1, 90, 10, 3, 1, 50, "Teeth");
	Use( wea );
	m_iHPBase = 9;

	bodyparts.AddHead(new BodyPart( DOGHEAD ) );
	bodyparts.AddHead(new BodyPart( DOGBODY ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDNECK ) );

	manipulator.AddHead(new Manipulator(MOUTH) );

	m_iCurrentSpeed = m_iBaseSpeed = 150;
	SetLevel( 3 );
	m_iHPRem = m_iHPTot;

	m_pBag->m_iBagType = CBag::DOGPACK;
	m_iChasing = 1;

}

DarkHound::~DarkHound() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	// Light will be deleting thru ~Player... by delete Using.RemoveHead();
	//delete m_pLight, m_pLight = NULL;
}


IMPLEMENT_SERIAL( Dog, Player, VERSIONABLE_SCHEMA|2 );
PlayerImages *Dog::m_pPlayerImages;
int Dog::m_iCnt;
void Dog::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
		//ar << iMaster;
	} else {
		if (nVersion < 2) {
			int iMaster;
			ar >> iMaster;
		}
		if (m_pBag->m_iBagType != CBag::DEAD) m_pBag->m_iBagType = CBag::DOGPACK;
	}
}

CDSound *Dog::m_pSound[Dog::st_AllSounds];

Dog::Dog() : Player() {
	name = special_name = "Dog";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_BarkAttack] = new CDSound( "DogAttack.wav" );
		m_pSound[st_BarkAttack2] = new CDSound( "DogAttack.wav" );
		m_pSound[st_BarkAttack3] = new CDSound( "DogAttack.wav" );
		m_pSound[st_Whimper] = new CDSound( "DogWhimper.wav" );
		m_pSound[st_Whimper2] = new CDSound( "DogWhimper.wav" );
		m_pSound[st_Whimper3] = new CDSound( "DogWhimper.wav" );
		m_pSound[st_Die] = new CDSound( "DogDie.wav" );
		m_pSound[st_Die2] = new CDSound( "DogDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "Dog", 1 ); // force loading of the dog... he'll always be there

	m_iDexterity = m_iDexterityTemp = 70;
	m_iStrength = m_iStrengthTemp = 50;
	m_iIntelligence = m_iIntelligenceTemp = 40;

	m_dRelExpLR = m_dRelExpM = 0.15; 
	m_dRelExpSR = 0.7;

	Weapon *wea = new IntrinsicWeapon(IW1, 90, 10, 3, 1, 50, "Teeth");
	Use( wea );
	m_iHPBase = 12;

	bodyparts.AddHead(new BodyPart( DOGHEAD ) );
	bodyparts.AddHead(new BodyPart( DOGBODY ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDNECK ) );

	manipulator.AddHead(new Manipulator(MOUTH) );

	m_iCurrentSpeed = m_iBaseSpeed = 150;
	SetLevel( 2 );
	m_iHPRem = m_iHPTot;

	m_iFaceBitmapOn = IDB_KALEBL;
	m_iFaceBitmapOff = IDB_KALEBD;

	m_pBag->m_iBagType = CBag::DOGPACK;

}

Dog::~Dog() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
}


IMPLEMENT_SERIAL( Dothraki, Player, VERSIONABLE_SCHEMA|1 );
PlayerImages *Dothraki::m_pPlayerImages;
int Dothraki::m_iCnt;
void Dothraki::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
	name = special_name = "Blizzurd";
}

CDSound *Dothraki::m_pSound[Dothraki::st_AllSounds];

Dothraki::Dothraki() : Player() {
	name = special_name = "Blizzurd";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "DothrakiAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "DothrakiAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "DothrakiHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "DothrakiHurt.wav" );
		m_pSound[st_Die] = new CDSound( "DothrakiDie.wav" );
		m_pSound[st_Die2] = new CDSound( "DothrakiDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "Dothraki" );


	// add darkness
	m_iDexterity = m_iDexterityTemp = 70;
	m_iStrength = m_iStrengthTemp = 40;
	m_iIntelligence = m_iIntelligenceTemp = 40;
	m_iHPBase = 9;
	SetLevel( 8 ); // base level is 10
	m_iHPRem = m_iHPTot;
	m_iBaseDamageAbsorption = 15;
	m_iRadius = 4;

	Weapon *wea = new IntrinsicWeapon(IW1, 90, 10, 5, 1, 50, "Slash");
	Use( wea );

	m_iCurrentSpeed = m_iBaseSpeed = 130;

}

Dothraki::~Dothraki() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages;
		m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	// Light will be deleting thru ~Player... by delete Using.RemoveHead();
	//delete m_pLight, m_pLight = NULL;
}


IMPLEMENT_SERIAL( Drake, Player, VERSIONABLE_SCHEMA|1 );
PlayerImages *Drake::m_pPlayerImages;
int Drake::m_iCnt;
void Drake::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
}

CDSound *Drake::m_pSound[Drake::st_AllSounds];

Drake::Drake() : Player() {
	name = special_name = "Drake";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "DrakeAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "DrakeAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "DrakeHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "DrakeHurt.wav" );
		m_pSound[st_Die] = new CDSound( "DrakeDie.wav" );
		m_pSound[st_Die2] = new CDSound( "DrakeDie.wav" );
		m_pSound[st_Wing] = new CDSound( "DrakeWing.wav" );
		m_pSound[st_Wing2] = new CDSound( "DrakeWing.wav" );
		m_pSound[st_Wing3] = new CDSound( "DrakeWing.wav" );
		m_pSound[st_Wing4] = new CDSound( "DrakeWing.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "Drake" );

	m_cWhere |= WATER_OBJECT; // Snake can be placed on water ;)


	m_dRelExpLR = m_dRelExpM = 0.3; 
	m_dRelExpSR = 0.4;
	m_iDexterity = m_iDexterityTemp = 70;
	m_iStrength = m_iStrengthTemp = 50;
	m_iIntelligence = m_iIntelligenceTemp = 30;
	m_iHPBase = 9;
	SetLevel( 10 ); // base level is 10
	m_iHPRem = m_iHPTot;
	m_iBaseDamageAbsorption = 20;
	m_iRadius = 8;

	Spell *pSpell = new LightningBolt();
	pSpell->SetCastingWeight( 100 );
	AddSpell( pSpell );
	delete pSpell; // a duplicate is made
	pSpell = new Blink();
	pSpell->SetCastingWeight( 50 );
	AddSpell( pSpell );
	delete pSpell; // a duplicate is made
	magic->m_iRemMana = magic->m_iTotMana;
	magic->m_fAir = 100.0;
	magic->m_iRecovTime = 50; // recovers really fast

	Weapon *wea = new IntrinsicWeapon(IW1, 90, 20, 6, 1, 50, "Chomp");
	Use( wea );

	m_iCurrentSpeed = m_iBaseSpeed = 130;

}

Drake::~Drake() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages;
		m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	// Light will be deleting thru ~Player... by delete Using.RemoveHead();
	//delete m_pLight, m_pLight = NULL;
}

void Drake::ModifyPlayer() {
	m_pMagicProp->m_iGrounded = 100;
	m_pMagicProp->m_iFireProt = 100;
}

int Drake::UpdateMovement( int iChangeType, int iMovementType ) {
	int iRet = Player::UpdateMovement( iChangeType, iMovementType );
	if (iRet) {
		WingSound();
	}
	return iRet;
}

int Drake::Dead() {
	int iRand = ::rand()%100;
	Object *pGem = NULL;
	if (iRand < 5) {
		pGem = new Gem( Gem::LARGE_DIAMOND ); 
	} else if (iRand < 15) {
		pGem = new Gem( Gem::LARGE_EMERALD ); 
	} else if (iRand < 25) {
		pGem = new Gem( Gem::SMALL_DIAMOND ); 
	} else if (iRand < 35) {
		pGem = new Gem( Gem::LARGE_SAPPHIRE ); 
	} else if (iRand < 45) {
		pGem = new Gem( Gem::SMALL_EMERALD ); 
	} else if (iRand < 60) {
		pGem = new Gem( Gem::LARGE_RUBY ); 
	} else if (iRand < 80) {
		pGem = new Gem( Gem::SMALL_SAPPHIRE ); 
	} else {
		pGem = new Gem( Gem::SMALL_RUBY ); 
	}
	if (pGem != NULL) AddItem( pGem );
	
	return Player::Dead();
}

IMPLEMENT_SERIAL( FireHound, Player, VERSIONABLE_SCHEMA|1 );
PlayerImages *FireHound::m_pPlayerImages;
int FireHound::m_iCnt;
void FireHound::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
		if (m_pBag->m_iBagType != CBag::DEAD) m_pBag->m_iBagType = CBag::DOGPACK;
	}
}

CDSound *FireHound::m_pSound[FireHound::st_AllSounds];

FireHound::FireHound() : Player() {
	name = special_name = "FireHound";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_BarkAttack] = new CDSound( "DogAttack.wav" );
		m_pSound[st_BarkAttack2] = new CDSound( "DogAttack.wav" );
		m_pSound[st_BarkAttack3] = new CDSound( "DogAttack.wav" );
		m_pSound[st_Whimper] = new CDSound( "DogWhimper.wav" );
		m_pSound[st_Whimper2] = new CDSound( "DogWhimper.wav" );
		m_pSound[st_Die] = new CDSound( "DogDie.wav" );
		m_pSound[st_Die2] = new CDSound( "DogDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "FireHound" );

	// add darkness
	m_pLight = new MageLight( -1 );
	m_pLight->m_iIntensity = m_pLight->m_iTempIntensity = 50;
	m_pLight->m_bFlicker = FALSE;
	m_pLight->m_iOn = 1;
	CCanUse CanUse = CanAddUseable( m_pLight );
	switch( CanUse.m_iError ) {
		case CCanUse::CAN_USE:
		case CCanUse::CONFLICT:
			// will automatically kill old spells
			Use( m_pLight );
			break;
		case CCanUse::NOT_ABLE:
		case CCanUse::UNUSEABLE:
			delete m_pLight;
			DDMessageBox( "Eh?" );
			break;
	}

	Spell *pSpell = new FlameDart();
	pSpell->SetCastingWeight( 100 );
	AddSpell( pSpell );
	delete pSpell; // a duplicate is made
	magic->m_iTotMana = 30;
	magic->m_iRemMana = magic->m_iTotMana;
	magic->m_fWater = 100.0;
	magic->m_fFire = 100.0;
	magic->m_iRecovTime = 50; // recovers really fast
	SetLevel( 3 );

	m_iDexterity = m_iDexterityTemp = 70;
	m_iStrength = m_iStrengthTemp = 50;
	m_iIntelligence = m_iIntelligenceTemp = 40;

	Weapon *wea = new IntrinsicWeapon(IW1, 90, 10, 3, 1, 50, "Teeth", FIRE_HIT );
	Use( wea );
	m_iHPBase = 9;

	bodyparts.AddHead(new BodyPart( DOGHEAD ) );
	bodyparts.AddHead(new BodyPart( DOGBODY ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDNECK ) );

	manipulator.AddHead(new Manipulator(MOUTH) );

	m_iCurrentSpeed = m_iBaseSpeed = 150;
	SetLevel( 3 );
	m_iHPRem = m_iHPTot;

	m_pBag->m_iBagType = CBag::DOGPACK;

}

void FireHound::ModifyPlayer() {
	m_pMagicProp->m_iFireProt = 100;
}

FireHound::~FireHound() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	// Light will be deleting thru ~Player... by delete Using.RemoveHead();
	//delete m_pLight, m_pLight = NULL;
}

void FireHound::Hit( int iDamage, int iHitType, Weapon *pWeapon, int iFamiliar ) {
	if (living < 1) return;

	if (iHitType == Player::FIRE_HIT) { // recharge
		m_iHPRem += iDamage;
		if (m_iHPRem > m_iHPTot) m_iHPRem = m_iHPTot;
		return;
	} else if (iHitType == Player::WATER_HIT) { // extra
		iDamage *= 2;
	}

	Player::Hit( iDamage, iHitType );

	// first recharge HPs
}


PlayerImages *GiantRat::m_pPlayerImages;
int GiantRat::m_iCnt;
IMPLEMENT_SERIAL( GiantRat, Player, 1 );
CDSound *GiantRat::m_pSound[GiantRat::st_AllSounds];
void GiantRat::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
}

GiantRat::GiantRat() : Player() {
	name = special_name = "Giant Rat";

	m_iCnt++;
	if (m_iCnt==1) {
		m_pSound[st_Attack] = new CDSound( "RatAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "RatAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "RatHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "RatHurt.wav" );
		m_pSound[st_Die] = new CDSound( "RatDie.wav" );
		m_pSound[st_Die2] = new CDSound( "RatDie.wav" );
	}
	TryLoadTestImages( "Rat" );
	if (m_pPlayerImages != NULL) m_pPlayerImages->SetRecolorable( 1 );

	Weapon *wea = new IntrinsicWeapon(IW1, 150, 7, 3, 1, 20, "Teeth");
	Use( wea );
	m_iHPBase = 7;

	bodyparts.AddHead(new BodyPart( DOGHEAD ) );
	bodyparts.AddHead(new BodyPart( DOGBODY ) );

	manipulator.AddHead(new Manipulator(MOUTH) );

	m_iCurrentSpeed = m_iBaseSpeed = 130;

}

GiantRat::~GiantRat() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
}

IMPLEMENT_SERIAL( GiantRatBrown, GiantRat, 1 );
void GiantRatBrown::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(GiantRat));
	GiantRat::Serialize( ar );
}

GiantRatBrown::GiantRatBrown() : GiantRat() {
	name = special_name = "Giant Rat - Brown";
  	m_rgbHair.red = 0;
	m_rgbHair.green = 0;
	m_rgbHair.blue = 0;

	m_iCurrentSpeed = m_iBaseSpeed = 130;
	SetLevel( 1 );
	m_iHPRem = m_iHPTot;

}

GiantRatBrown::~GiantRatBrown() { 
}

IMPLEMENT_SERIAL( GiantRatGrey, GiantRat, 1 );
void GiantRatGrey::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(GiantRat));
	GiantRat::Serialize( ar );
}

GiantRatGrey::GiantRatGrey() : GiantRat() {
	name = special_name = "Giant Rat - Black";
	m_rgbHair.red = -10;
	m_rgbHair.green = -9;
	m_rgbHair.blue = -8;

	m_iCurrentSpeed = m_iBaseSpeed = 130;
	m_dExpKludge = 1.1;
	SetLevel( 2 );
	m_iHPRem = m_iHPTot;

}

GiantRatGrey::~GiantRatGrey() { 
}


IMPLEMENT_SERIAL( GolemStone, Player, 1 );
PlayerImages *GolemStone::m_pPlayerImages;
int GolemStone::m_iCnt;
void GolemStone::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );
}

CDSound *GolemStone::m_pSound[GolemStone::st_AllSounds];

GolemStone::GolemStone() : Player() {
	name = special_name = "Stone Golem";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "GolemAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "GolemAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "GolemHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "GolemHurt.wav" );
		m_pSound[st_Die] = new CDSound( "GolemDie.wav" );
		m_pSound[st_Die2] = new CDSound( "GolemDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "Golem" );

	Weapon *wea = new IntrinsicWeapon(IW1, 120, 15, 7, 1, 50, "Fists");
	Use( wea );
	m_iHPBase = 12;
	m_iBaseDamageAbsorption = 80;

	m_iCurrentSpeed = m_iBaseSpeed = 80;
	ModifyPlayer();
	SetLevel( 5 );
	m_iHPRem = m_iHPTot;

	CalculateLevels();

}

void GolemStone::ModifyPlayer() {
	m_pMagicProp->m_iStr = 100;  // extra strong
}

GolemStone::~GolemStone() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages;
		m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	// Light will be deleting thru ~Player... by delete Using.RemoveHead();
	//delete m_pLight, m_pLight = NULL;
}

int GolemStone::Do(unsigned long int time, MapMaster *map_master) { 

	if (m_pMagicProp->m_iStr > 0) {
		m_iCurrentSpeed = m_iBaseSpeed = 80;
		FightingInfo();
		return Player::Do( time, map_master );
	}
	else if (m_iStrength==0) {
		m_iCurrentSpeed = m_iBaseSpeed = 40;
		FightingInfo();
		return Player::Do( time, map_master );
	} else {
		m_iCurrentSpeed = m_iBaseSpeed = 10;
		FightingInfo();
		return Player::Do( time, map_master );
	}
}


IMPLEMENT_SERIAL( Human, Player, VERSIONABLE_SCHEMA|2 );
PlayerImages *Human::m_pPlayerImages[ 3 ];
int Human::m_iCnt[ 3 ];
int Human::m_iTotCnt;
void Human::Serialize(CArchive& ar) {
	int nVersion = 2; // storing writes the schema in IMPLEMENT_SERIAL
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_rgbShirt.red << m_rgbShirt.green << m_rgbShirt.blue ;
		ar << m_rgbPants.red << m_rgbPants.green << m_rgbPants.blue;
		ar << m_rgbHair.red << m_rgbHair.green << m_rgbHair.blue;
	} else {
		// for older versions, whichy could be set thu saving object to non-zero value
		image->whichy = 0; 
		if (nVersion > 1) {
		ar >> m_rgbShirt.red >> m_rgbShirt.green >> m_rgbShirt.blue ;
		ar >> m_rgbPants.red >> m_rgbPants.green >> m_rgbPants.blue;
		ar >> m_rgbHair.red >> m_rgbHair.green >> m_rgbHair.blue;
		}
	}
	if (special_name == CString("Tobe")) {
		int i = 10;
	}

	if (nVersion < 2) {
		GenerateRandomColor();
	}

}

void Human::GenerateRandomColor() {
	// get altering color based on name
	CString szName = GetSpecialName();
	int iLen = szName.GetLength();
	int iSeed = 0;
	for (int i=0; i<iLen; i++) {
		iSeed += szName[i];
	}
	CRand rand;
	rand.Seed( iSeed );
	m_rgbShirt.red = rand.Eval( 4 );
	m_rgbShirt.green  = rand.Eval( 4 );
	m_rgbShirt.blue = rand.Eval( 4 );
	if (m_rgbShirt.red + m_rgbShirt.green + m_rgbShirt.blue == 0) {
		int iWhich = rand.Eval( 3 );
		if (iWhich == 0) m_rgbShirt.red++;
		else if (iWhich==1) m_rgbShirt.green++;
		else m_rgbShirt.blue++;
	}

	m_rgbPants.red = -3 + rand.Eval( 5 );
	m_rgbPants.green = -3 + rand.Eval( 5 );
	m_rgbPants.blue = -3 + rand.Eval( 5 );
	m_rgbHair.red = rand.Eval( 4 );
	m_rgbHair.green = rand.Eval( 4 );
	m_rgbHair.blue = rand.Eval( 4 );
	int iWhichHair = rand.Eval( 4 );
	if (iWhichHair==0) { // brown
		m_rgbHair.red -= 10;
		m_rgbHair.green -= 10;
		m_rgbHair.blue -= 10;
	} else if (iWhichHair==1) { // blond
		m_rgbHair.red -= 0;
		m_rgbHair.green -= 0;
		m_rgbHair.blue -= 7;
	} else if (iWhichHair==2) { // red
		m_rgbHair.red -= 0;
		m_rgbHair.green -= 11;
		m_rgbHair.blue -= 11;
	} else { // black
		m_rgbHair.red -= 16;
		m_rgbHair.green -= 16;
		m_rgbHair.blue -= 16;
	}
}

int Human::TryLoadTestImages( CString szName, int iForced ) {
	if (m_iGender == FEMALE)
		return Player::TryLoadTestImages( "HumanFemale", 1 );
	else if (m_iGender == CHILD) 
		return Player::TryLoadTestImages( "HumanChild", 1 );
	else 
		return Player::TryLoadTestImages( "HumanMale", 1 );
}

CDSound *Human::m_pSound[st_AllSounds];
Human::Human() : Player() {
	name = special_name = "Human";
	m_iCnt[m_iGender]++;
	m_iTotCnt++;
	if (m_iTotCnt==1) { // first creation - need to create image
		m_pSound[st_HitMale] = new CDSound( "HumanMaleHurt.wav" );
		m_pSound[st_HitMale2] = new CDSound( "HumanMaleHurt.wav" );
		m_pSound[st_HitFemale] = new CDSound( "HumanFemaleHurt.wav" );
		m_pSound[st_HitFemale2] = new CDSound( "HumanFemaleHurt.wav" );
		m_pSound[st_Sword] = new CDSound( "Sword.wav" );
		m_pSound[st_Sword2] = new CDSound( "Sword.wav" );
		m_pSound[st_Sword3] = new CDSound( "Sword.wav" );
		m_pSound[st_Bow] = new CDSound( "Bow.wav" );
		m_pSound[st_Bow2] = new CDSound( "Bow.wav" );
		m_pSound[st_Bow3] = new CDSound( "Bow.wav" );
	}
	TryLoadTestImages( "Human" );
	//}
	m_iWhichImageY = 0;

	GenerateRandomColor();

	Weapon *wea = new IntrinsicWeapon(IW1, 100, 3, 1, 1, 20, "Hands");
	Use( wea );

	bodyparts.AddHead(new BodyPart(HUMANOIDHEAD) );
	bodyparts.AddHead(new BodyPart(HUMANOIDCHEST) );
	bodyparts.AddHead(new BodyPart(HUMANOIDHANDS) );
	bodyparts.AddHead(new BodyPart(HUMANOIDLEGS) );
	bodyparts.AddHead(new BodyPart(HUMANOIDFEET) );
	bodyparts.AddHead(new BodyPart( HUMANOIDNECK ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDFINGERL ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDFINGERR ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDSHIELD ) );

	manipulator.AddHead(new Manipulator(MFIGHTHAND) );
	manipulator.AddHead(new Manipulator(MHAND) );
	manipulator.AddHead(new Manipulator(LRFIGHTHAND) );
	manipulator.AddHead(new Manipulator(LRHAND) );

	keepdead = 1;
	m_iFaceBitmapOn = IDB_KORRL;
	m_iFaceBitmapOff = IDB_KORRD;
	SetLevel( 1 );
	m_iHPRem = m_iHPTot;
}

Human::~Human() { 
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	m_iCnt[m_iGender]--;
	if (m_iCnt[m_iGender]==0) { // delete images
		if (m_pPlayerImages[m_iGender] != NULL) delete m_pPlayerImages[m_iGender];
		m_pPlayerImages[m_iGender] = NULL;
	}
	m_iTotCnt--;
	if (m_iTotCnt==0) { // delete images
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}

}

PlayerImages *Human::GetPlayerImages() { 
	return m_pPlayerImages[m_iGender]; 
}

int Human::AttackSound( Weapon *pWeap ) { 
	if (pWeap == NULL) return PlaySound( st_Sword, 3);

	if (pWeap->Range() == Weapon::SHORT_RANGE) return PlaySound( st_Sword, 3 );

	return PlaySound( st_Bow, 3 );
}

void Human::SetGender( const int &iGender ) {
	m_iCnt[m_iGender]--;
	if (m_iCnt[m_iGender]==0) { // delete images
		if (m_pPlayerImages[m_iGender] != NULL) delete m_pPlayerImages[m_iGender];
		m_pPlayerImages[m_iGender] = NULL;
	}

	m_iGender = iGender;
	m_iCnt[m_iGender]++;
	TryLoadTestImages( );
}

void Human::SetPlayerImages( PlayerImages *pPI ) {
	if (pPI != NULL) {
		m_pPlayerImages[m_iGender] = pPI;
		pPI->SetRecolorable( 1 );
	}
};

void Human::SetDirection( const int &iDir ) {
	Player::SetDirection( iDir );
	/*
	if (direction != iDir) {
		if ((direction==0 || direction==1 || direction==4 || direction==5) // left or right
			&& (iDir==2 || iDir==3 || iDir==6 || iDir==7)) m_iWhichImageX = (m_iWhichImageX/4)*3;
		if ((direction==2 || direction==3 || direction==6 || direction==7) // up-right or down-left
			&& (iDir==0 || iDir==1 || iDir==4 || iDir==5)) m_iWhichImageX = (m_iWhichImageX/3)*4;
		direction = iDir;
	}
	SetImageNum( -1, direction );
	*/
}

int Human::CreatePages( CPropertySheet &propSheet ) {

	Player::CreatePages( propSheet );

	CHumanColor *pColor = new CHumanColor();
	pColor->m_iHairBlue = m_rgbHair.blue;
	pColor->m_iHairGreen = m_rgbHair.green;
	pColor->m_iHairRed = m_rgbHair.red;
	pColor->m_iPantsBlue = m_rgbPants.blue;
	pColor->m_iPantsGreen = m_rgbPants.green;
	pColor->m_iPantsRed = m_rgbPants.red;
	pColor->m_iShirtBlue = m_rgbShirt.blue;
	pColor->m_iShirtGreen = m_rgbShirt.green;
	pColor->m_iShirtRed = m_rgbShirt.red;
	propSheet.AddPage( pColor );

	return 1;
}

int Human::InfoFromPages( CPropertySheet &propSheet ) {

	Player::InfoFromPages( propSheet );

	CHumanColor *pColor = (CHumanColor *) propSheet.GetPage( 0 );
	m_rgbHair.blue = pColor->m_iHairBlue;
	m_rgbHair.green = pColor->m_iHairGreen;
	m_rgbHair.red = pColor->m_iHairRed;
	m_rgbPants.blue = pColor->m_iPantsBlue;
	m_rgbPants.green = pColor->m_iPantsGreen;
	m_rgbPants.red = pColor->m_iPantsRed;
	m_rgbShirt.blue = pColor->m_iShirtBlue;
	m_rgbShirt.green = pColor->m_iShirtGreen;
	m_rgbShirt.red = pColor->m_iShirtRed;
	propSheet.RemovePage( 0 );
	delete pColor;

	return 1;
}


IMPLEMENT_SERIAL( IceBrother, Player, VERSIONABLE_SCHEMA|1 );
PlayerImages *IceBrother::m_pPlayerImages;
int IceBrother::m_iCnt;
void IceBrother::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
}

CDSound *IceBrother::m_pSound[IceBrother::st_AllSounds];

IceBrother::IceBrother() : Player() {
	name = special_name = "IceBrother";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Teleport] = new CDSound( "SpellBlink.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "IceBrother" );

	// add darkness
	m_iDexterity = m_iDexterityTemp = 70;
	m_iStrength = m_iStrengthTemp = 65;
	m_iIntelligence = m_iIntelligenceTemp = 50;
	m_iHPBase = 10;
	SetLevel( 12 ); // base level is 10
	m_iHPRem = m_iHPTot;
	m_iBaseDamageAbsorption = 15;
	m_iRadius = 5;

	Weapon *wea = new IntrinsicWeapon(IW1, 90, 10, 5, 1, 50, "Slash");
	Use( wea );

	m_iCurrentSpeed = m_iBaseSpeed = 130;

}

IceBrother::~IceBrother() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	// Light will be deleting thru ~Player... by delete Using.RemoveHead();
	//delete m_pLight, m_pLight = NULL;
}

int IceBrother::AttackSound(Weapon *pWeap) { 
	if (m_pHolder != NULL) {
		int iOK = m_pSound[st_Teleport]->Play( m_pHolder->pos ); 
	}

	return 1;
}



IMPLEMENT_SERIAL( MoldYellow, Player, 1 );
PlayerImages *MoldYellow::m_pPlayerImages;
int MoldYellow::m_iCnt;
CDSound *MoldYellow::m_pSound[MoldYellow::st_AllSounds];
void MoldYellow::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );
}

MoldYellow::MoldYellow() : Player() {
	name = special_name = "Yellow Mold";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "SlimeAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "SlimeAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "SlimeHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "SlimeHurt.wav" );
		m_pSound[st_Die] = new CDSound( "SlimeDie.wav" );
		m_pSound[st_Die2] = new CDSound( "SlimeDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( name );

	Weapon *wea = new IntrinsicWeapon(IW1, 120, 5, 3, 1, 30, "Mold");
	Use( wea );
	m_iHPBase = 7;

	m_iCurrentSpeed = m_iBaseSpeed = 50;
	m_iSplitEnergy = 0;
	m_iSplitEnergyNeeded = 20;
	ModifyPlayer();  
	m_iRadius = 6;
	SetLevel( 2 );
	m_iHPRem = m_iHPTot;

}

void MoldYellow::ModifyPlayer() {
	m_pMagicProp->m_iFireProt = 100;  // proof against fire :)
}

void MoldYellow::Hit( int iDamage, int iHitType, Weapon *pWeapon, int iFamiliar ) {
	if (living < 1) return;

	if (iHitType == Player::AIR_HIT) {
		Player::Hit( iDamage, Player::AIR_HIT );
		return;
	}

	iDamage /= 3;
	m_iSplitEnergy += iDamage;

	// first recharge HPs
	int iHPDiff = m_iHPTot - m_iHPRem;
	if (iHPDiff > 0) {
		if ((int)m_iSplitEnergy < iHPDiff) {
			m_iHPRem += m_iSplitEnergy;
			m_iSplitEnergy = 0;
		} else {
			m_iHPRem= m_iHPTot;
			m_iSplitEnergy -= iHPDiff;
		}
	}

	// now see about splitting
	if (m_iSplitEnergy >= m_iSplitEnergyNeeded) { // split 'em
		// go thru and see how many are alive in the group
		Group *pGroup = Parent;
		if (Parent == NULL) return;
		POSITION POS = pGroup->GetHeadPosition();
		int iSlimes = 0;
		while (POS != NULL) {
			Member *pMem = (Member *) pGroup->GetNext( POS );
			if (pMem->Type() != PLAYER) continue;
			Player *pPlayer = (Player *) pMem;
			if (pPlayer->living > 0) iSlimes++;
		}

		// clip number of slimes to 6
		if (iSlimes > 5) return;
		// make a new slime
		MoldYellow *pSlime = new MoldYellow();
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		int iNum = pMainFrame->m_pRandomPlayerNums->Retrieve();
		if (iNum==0) {
			delete pSlime;
			return;
		}
		pSlime->m_iPlayerNum = iNum;
		pSlime->m_bRandomEncounter = 1;
		pSlime->m_iHPRem = pSlime->m_iHPTot = m_iHPBase;
		m_iSplitEnergy -= m_iSplitEnergyNeeded;

		// translate into screen coordinates
		CPoint ptDrop;
		ptDrop = pos - pMainFrame->m_ptMap;
		ptDrop.x -= ptDrop.y;
		ptDrop += CPoint( pMainFrame->sw2, pMainFrame->sh2 );
		ObjectHolder *new_oh = pMainFrame->Add( pSlime, ptDrop );
		if (new_oh == NULL) {
			pMainFrame->m_pRandomPlayerNums->Reinsert( pSlime->m_iPlayerNum );
			delete pSlime;
			m_iSplitEnergy += m_iSplitEnergyNeeded;
		} else {
			// for quasi-random movements
			POS = m_MovesList.GetHeadPosition();
			while (POS != NULL) {
				PlayerMove *pMove = (PlayerMove *) m_MovesList.GetNext( POS );
				// create duplicate object
				PlayerMove *pNewMove = NULL;
				if (pMove->Type() == PLAYER_MOVE_TO) {
					PlayerMoveTo *pMoveTo = (PlayerMoveTo *) pMove;
					pNewMove = new PlayerMoveTo( pMoveTo->x, pMoveTo->y );
				}
				if (pNewMove != NULL) pSlime->m_MovesList.AddHead( pNewMove );
			}

			// set position & parent
			pSlime->pos = new_oh->pos;
			if (Parent == NULL) app_assert( FALSE );
			Parent->AddMemberLast( pSlime );

			// need to make 'em hostile
			pSlime->hostile = 1;
			pSlime->m_iAlertedAction = Player::ATTACK;
			POSITION POS = m_Defenders.GetHeadPosition();
			while (POS != NULL) {
				pSlime->m_Defenders.AddHead( m_Defenders.GetNext( POS ) );
			}

			// give it 1/10th of mom's experience
			pSlime->m_dExpLongRange = m_dExpLongRange * 0.1;
			pSlime->m_dExpShortRange = m_dExpShortRange * 0.1;
			pSlime->m_dExpMagic = m_dExpMagic * 0.1;
		}
	}

}

MoldYellow::~MoldYellow() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	image = NULL;
}



IMPLEMENT_SERIAL( Scorpion, Player, 1 );
PlayerImages *Scorpion::m_pPlayerImages;
int Scorpion::m_iCnt;
void Scorpion::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );
}

CDSound *Scorpion::m_pSound[Scorpion::st_AllSounds];

Scorpion::Scorpion() : Player() {
	name = special_name = "Scorpion";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "ScorpionAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "ScorpionAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "ScorpionHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "ScorpionHurt.wav" );
		m_pSound[st_Die] = new CDSound( "ScorpionDie.wav" );
		m_pSound[st_Die2] = new CDSound( "ScorpionDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "Scorpion" );
  
	Weapon *wea = new IntrinsicWeapon(IW1, 150, 12, 3, 3, 50, "Tail");
	Use( wea );
	m_iHPBase = 11;
	m_iRadius = 4;
	m_dExpKludge = 0.8;
	m_iBaseDamageAbsorption = 10;
	SetLevel( 0 );
	m_iHPRem = m_iHPTot;

	CalculateLevels();
}

Scorpion::~Scorpion() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages;
		m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
}


IMPLEMENT_SERIAL( SlimeGreen, Player, 1 );
PlayerImages *SlimeGreen::m_pPlayerImages;
int SlimeGreen::m_iCnt;
CDSound *SlimeGreen::m_pSound[SlimeGreen::st_AllSounds];
void SlimeGreen::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );
}

SlimeGreen::SlimeGreen() : Player() {
	name = special_name = "Green Slime";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "SlimeAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "SlimeAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "SlimeHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "SlimeHurt.wav" );
		m_pSound[st_Die] = new CDSound( "SlimeDie.wav" );
		m_pSound[st_Die2] = new CDSound( "SlimeDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( name );

	Weapon *wea = new IntrinsicWeapon(IW1, 120, 5, 3, 1, 30, "Slime");
	Use( wea );
	m_iHPBase = 7;

	m_iCurrentSpeed = m_iBaseSpeed = 50;
	m_iSplitEnergy = 0;
	m_iSplitEnergyNeeded = 20;
	ModifyPlayer();  
	SetLevel( 2 );
	m_iHPRem = m_iHPTot;
	m_iRadius = 6;

}

void SlimeGreen::ModifyPlayer() {
	m_pMagicProp->m_iGrounded = 100;  // proof against lightning bolts :)
}

void SlimeGreen::Hit( int iDamage, int iHitType, Weapon *pWeapon, int iFamiliar ) {
	if (living < 1) return;

	if (iHitType == Player::FIRE_HIT) {
		Player::Hit( iDamage, Player::FIRE_HIT );
		return;
	}

	iDamage /= 3;
	m_iSplitEnergy += iDamage;

	// first recharge HPs
	int iHPDiff = m_iHPTot - m_iHPRem;
	if (iHPDiff > 0) {
		if ((int)m_iSplitEnergy < iHPDiff) {
			m_iHPRem += m_iSplitEnergy;
			m_iSplitEnergy = 0;
		} else {
			m_iHPRem= m_iHPTot;
			m_iSplitEnergy -= iHPDiff;
		}
	}

	// now see about splitting
	if (m_iSplitEnergy >= m_iSplitEnergyNeeded) { // split 'em
		// go thru and see how many are alive in the group
		Group *pGroup = Parent;
		if (Parent == NULL) return;
		POSITION POS = pGroup->GetHeadPosition();
		int iSlimes = 0;
		while (POS != NULL) {
			Member *pMem = (Member *) pGroup->GetNext( POS );
			if (pMem->Type() != PLAYER) continue;
			Player *pPlayer = (Player *) pMem;
			if (pPlayer->living > 0) iSlimes++;
		}

		// clip number of slimes to 6
		if (iSlimes > 5) return;

		// make a new slime
		SlimeGreen *pSlime = new SlimeGreen();
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		int iNum = pMainFrame->m_pRandomPlayerNums->Retrieve();
		if (iNum==0) {
			delete pSlime;
			return;
		}
		pSlime->m_iPlayerNum = iNum;
		pSlime->m_bRandomEncounter = 1;
		pSlime->m_iHPRem = pSlime->m_iHPTot = m_iHPBase;
		m_iSplitEnergy -= m_iSplitEnergyNeeded;

		// translate into screen coordinates
		CPoint ptDrop;
		ptDrop = pos - pMainFrame->m_ptMap;
		ptDrop.x -= ptDrop.y;
		ptDrop += CPoint( pMainFrame->sw2, pMainFrame->sh2 );
		ObjectHolder *new_oh = pMainFrame->Add( pSlime, ptDrop );
		if (new_oh == NULL) {
			pMainFrame->m_pRandomPlayerNums->Reinsert( pSlime->m_iPlayerNum );
			delete pSlime;
			m_iSplitEnergy += m_iSplitEnergyNeeded;
		} else {
			// for quasi-random movements
			POS = m_MovesList.GetHeadPosition();
			while (POS != NULL) {
				PlayerMove *pMove = (PlayerMove *) m_MovesList.GetNext( POS );
				// create duplicate object
				PlayerMove *pNewMove = NULL;
				if (pMove->Type() == PLAYER_MOVE_TO) {
					PlayerMoveTo *pMoveTo = (PlayerMoveTo *) pMove;
					pNewMove = new PlayerMoveTo( pMoveTo->x, pMoveTo->y );
				}
				if (pNewMove != NULL) pSlime->m_MovesList.AddHead( pNewMove );
			}

			// set position & parent
			pSlime->pos = new_oh->pos;
			Parent->AddMemberLast( pSlime );

			// need to make 'em hostile
			pSlime->hostile = 1;
			pSlime->m_iAlertedAction = Player::ATTACK;
			POSITION POS = m_Defenders.GetHeadPosition();
			while (POS != NULL) {
				pSlime->m_Defenders.AddHead( m_Defenders.GetNext( POS ) );
			}

			// give it 1/10th of mom's experience
			pSlime->m_dExpLongRange = m_dExpLongRange * 0.1;
			pSlime->m_dExpShortRange = m_dExpShortRange * 0.1;
			pSlime->m_dExpMagic = m_dExpMagic * 0.1;
		}
	}

}

SlimeGreen::~SlimeGreen() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	image = NULL;
}


IMPLEMENT_SERIAL( Snake, Player, 1 );
PlayerImages *Snake::m_pPlayerImages;
int Snake::m_iCnt;
CDSound *Snake::m_pSound[Snake::st_AllSounds];
void Snake::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );
}

Snake::Snake() : Player() {
	name = special_name = "Snake";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "SnakeAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "SnakeAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "SnakeHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "SnakeHurt.wav" );
		m_pSound[st_Die] = new CDSound( "SnakeDie.wav" );
		m_pSound[st_Die2] = new CDSound( "SnakeDie.wav" );
	}
	TryLoadTestImages( name );
	m_cWhere |= WATER_OBJECT; // Snake can be placed on water ;)
  
	m_iDexterity = m_iDexterityTemp = 70;
	m_iStrength = m_iStrengthTemp = 30;
	m_iIntelligence = m_iIntelligenceTemp = 20;

	Weapon *wea = new IntrinsicWeapon(IW1, 90, 4, 1, 1, 10, "Bite");
	Use( wea );
	m_iHPBase = 5;
	m_iRadius = 2;
	SetLevel( 1 );
	m_iHPRem = m_iHPTot;

}

Snake::~Snake() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	image = NULL;
}


IMPLEMENT_SERIAL( SnakeHuge, Player, 1 );

int SnakeHuge::m_iCnt;
PlayerImages *SnakeHuge::m_pPlayerImages;
CDSound *SnakeHuge::m_pSound[SnakeHuge::st_AllSounds];
void SnakeHuge::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );
}

SnakeHuge::SnakeHuge() : Player() {
	name = special_name = "Huge Snake";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "SnakeAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "SnakeAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "SnakeHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "SnakeHurt.wav" );
		m_pSound[st_Die] = new CDSound( "SnakeDie.wav" );
		m_pSound[st_Die2] = new CDSound( "SnakeDie.wav" );
	}
	TryLoadTestImages( "HugeSnake" );
 	m_cWhere |= WATER_OBJECT; // SnakeHuge can be placed on water ;)
 
	Weapon *wea = new IntrinsicWeapon(IW1, 100, 12, 3, 3, 40, "Bite");
	Use( wea );
	m_iHPBase = 11;
	m_iRadius = 4;
	SetLevel( 1 );
	m_iHPRem = m_iHPTot;

}

SnakeHuge::~SnakeHuge() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	image = NULL;
}


IMPLEMENT_SERIAL( SnowCat, Player, VERSIONABLE_SCHEMA|1 );
PlayerImages *SnowCat::m_pPlayerImages;
int SnowCat::m_iCnt;
CDSound *SnowCat::m_pSound[SnowCat::st_AllSounds];
void SnowCat::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
}


SnowCat::SnowCat() : Player() {
	name = special_name = "SnowCat";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "SnowCatAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "SnowCatAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "SnowCatHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "SnowCatHurt.wav" );
		m_pSound[st_Die] = new CDSound( "SnowCatDie.wav" );
		m_pSound[st_Die2] = new CDSound( "SnowCatDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "SnowCat" );

	// add darkness
	ModifyPlayer();
	m_iDexterity = m_iDexterityTemp = 80;
	m_iStrength = m_iStrengthTemp = 60;
	m_iIntelligence = m_iIntelligenceTemp = 30;
	m_iHPBase = 10;
	SetLevel( 10 ); // base level is 10
	m_iHPRem = m_iHPTot;

	Weapon *wea = new IntrinsicWeapon(IW1, 100, 10, 6, 1, 50, "Teeth");
	Use( wea );

	m_iCurrentSpeed = m_iBaseSpeed = 140;

}

void SnowCat::ModifyPlayer() {
	m_pMagicProp->m_iColdProt = 90;
}


SnowCat::~SnowCat() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	// Light will be deleting thru ~Player... by delete Using.RemoveHead();
	//delete m_pLight, m_pLight = NULL;
}


IMPLEMENT_SERIAL( SnowPuff, Player, 1 );
PlayerImages *SnowPuff::m_pPlayerImages;
int SnowPuff::m_iCnt;
CDSound *SnowPuff::m_pSound[SnowPuff::st_AllSounds];
void SnowPuff::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );
}

SnowPuff::SnowPuff() : Player() {
	name = special_name = "SnowPuff";
	m_iDodgeFoe = 1;
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Hit] = new CDSound( "SnowPuffHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "SnowPuffHurt.wav" );
		m_pSound[st_Die] = new CDSound( "SnowPuffDie.wav" );
		m_pSound[st_Die2] = new CDSound( "SnowPuffDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( name );

	m_dRelExpLR = m_dRelExpM = 0.4; 
	m_dRelExpSR = 0.2;
	SetLevel( 6 ); // base level is 6
	m_iHPRem = m_iHPTot;

	//Weapon *wea = new IntrinsicWeapon(IW1, 120, 15, 7, 1, 50, "Fists");
	//Use( wea );
	// uses spells for weapons
	m_iHPBase = 9;

	m_iCurrentSpeed = m_iBaseSpeed = 170;

}

void SnowPuff::CalculateLevels() {
	Player::CalculateLevels();

	// add spells based on level
	DeleteMagic();
	Spell *pSpell = new FlameDart();
	pSpell->SetCastingWeight( 100 );
	AddSpell( pSpell );
	delete pSpell; // a duplicate is made
	pSpell = new ColdRay();
	pSpell->SetCastingWeight( 100 );
	AddSpell( pSpell );
	delete pSpell; // a duplicate is made

	if (m_dLevel > 6.0) {
		pSpell = new FreezeMonster();
		pSpell->SetCastingWeight( 100 );
		AddSpell( pSpell );
		delete pSpell; // a duplicate is made
	}
	magic->m_iTotMana = 50;
	magic->m_iRemMana = magic->m_iTotMana;
	magic->m_fWater = 100.0;
	magic->m_fFire = 100.0;
	magic->m_iRecovTime = 50; // recovers really fast
}

void SnowPuff::ModifyPlayer() {
	m_pMagicProp->m_iColdProt = 95;
	m_pMagicProp->m_iFireProt = 95;
}

SnowPuff::~SnowPuff() { 
	m_iCnt--;
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	image = NULL;
}

void SnowPuff::Hit( int iDamage, int iHitType, Weapon *pWeapon, int iFamiliar ) {
	if (living < 1) return;

	if (iHitType == Player::WATER_HIT) { // recharge
		m_iHPRem += iDamage;
		if (m_iHPRem > m_iHPTot) m_iHPRem = m_iHPTot;
		return;
	} else if (iHitType == Player::AIR_HIT) { // extra
		iDamage *= 2;
	}

	Player::Hit( iDamage, iHitType );

	// first recharge HPs
}



IMPLEMENT_SERIAL( Ug, Player, VERSIONABLE_SCHEMA|1 );
PlayerImages *Ug::m_pPlayerImages;
int Ug::m_iCnt;
CDSound *Ug::m_pSound[Ug::st_AllSounds];
void Ug::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
}

Ug::Ug() : Player() {
	name = special_name = "Ug";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "UgAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "UgAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "UgHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "UgHurt.wav" );
		m_pSound[st_Die] = new CDSound( "UgDie.wav" );
		m_pSound[st_Die2] = new CDSound( "UgDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "Ug" );

	// add darkness
	ModifyPlayer();
	m_iDexterity = m_iDexterityTemp = 50;
	m_iStrength = m_iStrengthTemp = 95;
	m_iIntelligence = m_iIntelligenceTemp = 10;
	m_iHPBase = 14;
	SetLevel( 10 ); // base level is 10
	m_iHPRem = m_iHPTot;
	m_iBaseDamageAbsorption = 25;

	bodyparts.AddHead(new BodyPart(HUMANOIDHEAD) );
	bodyparts.AddHead(new BodyPart(HUMANOIDCHEST) );
	bodyparts.AddHead(new BodyPart(HUMANOIDHANDS) );
	bodyparts.AddHead(new BodyPart(HUMANOIDLEGS) );
	bodyparts.AddHead(new BodyPart(HUMANOIDFEET) );
	bodyparts.AddHead(new BodyPart( HUMANOIDNECK ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDFINGERL ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDFINGERR ) );
	bodyparts.AddHead(new BodyPart( HUMANOIDSHIELD ) );

	manipulator.AddHead(new Manipulator(MFIGHTHAND) );
	manipulator.AddHead(new Manipulator(MHAND) );
	manipulator.AddHead(new Manipulator(LRFIGHTHAND) );
	manipulator.AddHead(new Manipulator(LRHAND) );

	Weapon *wea = new IntrinsicWeapon(IW1, 90, 20, 6, 1, 50, "Fists");
	Use( wea );

	m_iCurrentSpeed = m_iBaseSpeed = 70;

}

void Ug::ModifyPlayer() {
	m_pMagicProp->m_iColdProt = 90;
}


Ug::~Ug() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
	// Light will be deleting thru ~Player... by delete Using.RemoveHead();
	//delete m_pLight, m_pLight = NULL;
}


IMPLEMENT_SERIAL( WatchSpider, Player, VERSIONABLE_SCHEMA|1 );
PlayerImages *WatchSpider::m_pPlayerImages;
int WatchSpider::m_iCnt;
CDSound *WatchSpider::m_pSound[WatchSpider::st_AllSounds];
void WatchSpider::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
}

WatchSpider::WatchSpider() : Player() {
	name = special_name = "Brown Spider";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "SpiderAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "SpiderAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "SpiderHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "SpiderHurt.wav" );
		m_pSound[st_Die] = new CDSound( "SpiderDie.wav" );
		m_pSound[st_Die2] = new CDSound( "SpiderDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "WatchSpider" );

	// add darkness

	m_iDexterity = m_iDexterityTemp = 80;
	m_iStrength = m_iStrengthTemp = 60;
	m_iIntelligence = m_iIntelligenceTemp = 30;

	Weapon *wea = new IntrinsicWeapon(IW1, 100, 10, 3, 1, 50, "Teeth");
	wea->m_iDamageType = POISON_HIT; // should only be a chance of poison
	Use( wea );
	m_iHPBase = 6;
	m_iBaseDamageAbsorption = 10;
	SetLevel( 5 );
	m_iHPRem = m_iHPTot;

	m_iCurrentSpeed = m_iBaseSpeed = 150;

}

WatchSpider::~WatchSpider() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
}


IMPLEMENT_SERIAL( BlackSpider, Player, VERSIONABLE_SCHEMA|1 );

PlayerImages *BlackSpider::m_pPlayerImages;
int BlackSpider::m_iCnt;
CDSound *BlackSpider::m_pSound[BlackSpider::st_AllSounds];
void BlackSpider::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Player));
	Player::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
}

BlackSpider::BlackSpider() : Player() {
	m_rgbColor.red = -10;
	m_rgbColor.green = -10;
	m_rgbColor.blue = -10;

	name = special_name = "Black Spider";
	m_iCnt++;
	if (m_iCnt==1) { // first creation - need to create image
		m_pSound[st_Attack] = new CDSound( "SpiderAttack.wav" );
		m_pSound[st_Attack2] = new CDSound( "SpiderAttack.wav" );
		m_pSound[st_Hit] = new CDSound( "SpiderHurt.wav" );
		m_pSound[st_Hit2] = new CDSound( "SpiderHurt.wav" );
		m_pSound[st_Die] = new CDSound( "SpiderDie.wav" );
		m_pSound[st_Die2] = new CDSound( "SpiderDie.wav" );
		if (m_pPlayerImages == NULL) {
			m_pPlayerImages = new PlayerImages();
		}
	}
	TryLoadTestImages( "WatchSpider" );
	if (m_pPlayerImages != NULL) m_pPlayerImages->SetRecolorable( 1 );

	// add darkness

	m_iDexterity = m_iDexterityTemp = 80;
	m_iStrength = m_iStrengthTemp = 60;
	m_iIntelligence = m_iIntelligenceTemp = 40;

	Weapon *wea = new IntrinsicWeapon(IW1, 100, 12, 5, 1, 50, "Teeth");
	wea->m_iDamageType = POISON_HIT; // should only be a chance of poison
	Use( wea );
	m_iHPBase = 8;
	m_iBaseDamageAbsorption = 15;
	SetLevel( 7 );
	m_iHPRem = m_iHPTot;

	m_iCurrentSpeed = m_iBaseSpeed = 150;

}

BlackSpider::~BlackSpider() { 
	m_iCnt--;
	image = NULL; // so Object::RemoveBitmap won't delete m_pPlayerImages
	if (m_iCnt==0) { // delete images
		if (m_pPlayerImages != NULL) delete m_pPlayerImages, m_pPlayerImages = NULL;
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
}

