// Spells.cpp : implementation of the Spells class
//

#include "stdafx.h"
#include "Homeland.h"
#include "defs.h"

#include <math.h>

#include "object.h"
#include "bitmap.h"

#include "manip.h"
#include "useable.h"
#include "Group.h"
#include "player.h"
#include "magic.h"
#include "Spells.h"
#include "MainFrm.h"
#include "Globals.h"
#include "MagicProperties.h"
#include "PlayerImages.h"

#include "Group.h"
//#include "Player.h"
#include "Map.h"
#include "Line.h"
#include "DSound.h"
#include "DDEdit.h"
#include "DMouse.h"
#include "Pevent.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDSound *Spell::m_pSound[Spell::st_AllSounds];
int Spell::m_iCnt;

void MagicOverflow( const UINT &m_iDiff ) {
	char msg[80];
	sprintf(msg, "You need %d more mana.", m_iDiff );
	DDMessageBox( msg );
}

int Spell::SpellOKSound(Object *pCaster) {
	return PlaySound( pCaster, st_SpellOK, 3, 0 );
}

int Spell::SpellFailSound(Object *pCaster) {
	return PlaySound( pCaster, st_SpellFail, 3, 0 );
}

int Player::CastSpell( Spell *pSpell, Object *pObj, int requid ) {
	int cast;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd(); // need this for sound

	// lose some alertness
	UseAlertness( 0.1, ALERT_SPELL );

    if (magic == NULL) cast = 0;
    else cast = 1;
    if (cast && pSpell->m_iManaNeeded > magic->m_iRemMana) cast = 0;
    if (!cast && requid) {
        MagicOverflow( pSpell->m_iManaNeeded - magic->m_iRemMana );
	} else if (!cast) { // do nothing and report nothing
    } else {
		// try casting pSpell
		int iSuccess = 1;
		if (::rand()%100 >= pSpell->ChanceToCast( this, pObj ) ) iSuccess = 0;
		// test for prot against magic (remaster: not against a friend's help, which it used to stop
		// too, and spells of the mind against a MindShield)
		if (iSuccess && pSpell->Target() != Spell::FRIEND) {
			if (pObj && pObj->Type() == PLAYER) {
				Player *pTarget = (Player *) pObj;
				if (::rand() %100 < pTarget->m_pMagicProp->m_iMagicProt) iSuccess = 0;
				if (MindShieldStops( pSpell, pTarget )) iSuccess = 0;
			}
			if (pObj && pObj->Type() == GROUP) {
				Group *pGroup = (Group *) pObj;
				POSITION POS = pGroup->GetHeadPosition();
				while (POS != NULL) {
					Member *pMem = (Member *) pGroup->GetNext( POS );
					if (pMem->Type() != PLAYER) continue;
					Player *pTarget = (Player *) pMem;
					if (::rand() %100 < pTarget->m_pMagicProp->m_iMagicProt) iSuccess = 0;
				}
			}
		}
		if (iSuccess ) {
			cast = pSpell->Cast( this, pObj );
			pSpell->SpellOKSound( this );
		} else {
			cast = 2;
			pSpell->SpellFailSound( this );
		}

	}
    if (cast) {
		if (PType() == GIANT) image->whichx = 9;
		magic->m_iRemMana -= pSpell->m_iManaNeeded;
		if (cast == 2) {
			image->whichx = 0; // revert back to movable drawing
			delete pSpell; // instantaneous spell
		}
		return 1;
	} else {
		delete pSpell;
		return 0;
	}
}        

Spell::Spell(CString szName) : Object( szName ) {
	m_iSpellNum = s_iSpellNum++;
	m_iCastingWeight = 10;
	m_iDuration = 0;
	m_iUseType = M; // set for Object of Magic
	m_iCastTime = 700;
	m_RecipientNums.SetSize( 0, 5 ); // one by default, increase by 5

	// should be zero the first time
	m_iCnt++;
	if (m_iCnt==1) {
		m_pSound[st_SpellFail] = new CDSound( "SpellFail.wav" );
		m_pSound[st_SpellFail2] = new CDSound( "SpellFail.wav" );
		m_pSound[st_SpellFail3] = new CDSound( "SpellFail.wav" );
		m_pSound[st_SpellOK] = new CDSound( "SpellOK.wav" );
		m_pSound[st_SpellOK2] = new CDSound( "SpellOK.wav" );
		m_pSound[st_SpellOK3] = new CDSound( "SpellOK.wav" );
	}
}

CString Spell::GetDesc() {
	CString szDesc;
	szDesc.Format("%s\nMana: %d\n", GetSpecialName(), m_iManaNeeded );
	switch( this->SpellType() ) {
	case FIRE: {
		CString sz2;
		sz2.Format("Fire Skill: %d\n", m_iSkillNeeded );
		szDesc += sz2;
		break;
			   }
	case WATER:{
		CString sz2;
		sz2.Format("Water Skill: %d\n", m_iSkillNeeded );
		szDesc += sz2;
		break;
			   }
	case EARTH:{
		CString sz2;
		sz2.Format("Earth Skill: %d\n", m_iSkillNeeded );
		szDesc += sz2;
		break;
			   }
	case AIR:{
		CString sz2;
		sz2.Format("Air Skill: %d\n", m_iSkillNeeded );
		szDesc += sz2;
		break;
			 }
	}

	return szDesc;
}

Object *Spell::Duplicate() {
	CRuntimeClass* pRuntimeClass = GetRuntimeClass();
	Object *pNewObject = (Object *) pRuntimeClass->CreateObject();

	Spell *pSpell = (Spell *) pNewObject;
	*pSpell = *this;
	return pSpell;
}

Spell &Spell::operator=(const Spell &spell) {
	m_iSkillCaster = spell.m_iSkillCaster;
	m_iDuration = spell.m_iDuration;
	m_iTimeWhenCast = spell.m_iTimeWhenCast;
	m_iCaster = spell.m_iCaster;
	m_iCastingWeight = spell.m_iCastingWeight;

	return *this;
}

int Spell::Do(unsigned long int iTime) {
	if (iTime > m_iTimeWhenCast + m_iDuration) {
		return -1;
	}
	return 1;
}

int Spell::GetCastingWeight( Player *pPlayer ) {
	//m_pTarget = pPlayer;
	return m_iCastingWeight; 
}

IMPLEMENT_SERIAL( Spell, Object, VERSIONABLE_SCHEMA|6 );

unsigned long int Spell::s_iSpellNum;

void Spell::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );
	
	if (ar.IsStoring()) {
		ar << m_iManaNeeded;
		ar << m_iCastTime;
		ar << m_iSkillNeeded << m_iSkillCaster;
		ar << m_iSpellNum ;
		m_RecipientNums.Serialize( ar );
		ar << m_iCaster;
	} else {
		if (nVersion == 1) return;
		ar >> m_iManaNeeded;
		if (nVersion < 5) {
			unsigned long junk;
			ar >> junk;
		}
		ar >> m_iCastTime;
		ar >> m_iSkillNeeded >> m_iSkillCaster;
		unsigned long int iTemp;
		if (nVersion > 2) {
			if (nVersion > 5) ar >> m_iSpellNum;
			else {
				ar >> m_iSpellNum >> iTemp;
				if (iTemp+1 > s_iSpellNum) s_iSpellNum = iTemp + 1;
			}
		}
		m_RecipientNums.Serialize( ar );
		int iSize = m_RecipientNums.GetSize();
		for (int i=0; i<iSize; i++) {
			DWORD iPlayerNum = m_RecipientNums[i];
			Player *pPlayer = FindPlayer( iPlayerNum );
			if (pPlayer != NULL) {
				CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
				if (!pMainFrame->m_SpellsInUse.Find( this )) 
					pMainFrame->m_SpellsInUse.AddHead( this );
				i = iSize;
			}
		}
		if (nVersion > 3) {
			ar >> m_iCaster;
		}
	}
}

void CastOn( Spell *pSpell, Member *pMem ) {
	if (pMem->Type() == GROUP) {
		Group *pGroup = (Group *) pMem;
		POSITION POS = pGroup->GetHeadPosition();
		while (POS != NULL) {
			Member *pMem2 = (Member *) pGroup->GetNext( POS );
			CastOn( pSpell, pMem2 );
		}
	} else { // Player
		Player *pRecipient = (Player *) pMem;
		pSpell->m_RecipientNums.Add( pRecipient->m_iPlayerNum );
		pRecipient->FightingInfo();  // make sure the spell is 'activated'
	}
}

Spell::~Spell() {
	// remove it from recipients spells lists
	int iSize = m_RecipientNums.GetSize();
	for (int i=0; i<iSize; i++) {
		DWORD iPlayerNum = m_RecipientNums[i];
		Player *pPlayer = FindPlayer( iPlayerNum );
		if (pPlayer != NULL) {
			/*
			// remove instance of this spell
			POSITION POS = pPlayer->m_SpellsCastUpon.Find( this );
			if (POS != NULL) {
				pPlayer->m_SpellsCastUpon.RemoveAt( POS );
			}
			*/
		}
	}
	m_iCnt--;
	if (m_iCnt==0) {
		for (int i=0; i< st_AllSounds; i++) delete m_pSound[i], m_pSound[i] = NULL;
	}
}

int Spell::Cast( Player *pCaster, Object *pObj ) {
    // add spell to player's list
    //if (m_iDuration) pCaster->magic->m_SpellsInUse.AddHead( this );
	// add spell to mainframe's list
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
    if (m_iDuration && !pMainFrame->m_SpellsInUse.Find( this )) 
		pMainFrame->m_SpellsInUse.AddHead( this );

	// no caster is scroll or potion
	if (pCaster != NULL) m_iCaster = pCaster->m_iPlayerNum;
	else m_iCaster = -1;

	m_iTimeWhenCast = pMainFrame->m_time;


	float fDelSkill = (float) (( 100.0 - (float) ChanceToCast( pCaster, pObj) ) / 10.0);
	if (fDelSkill < 0.0) fDelSkill = 0.0;
	if (fDelSkill > 5.0) fDelSkill = 5.0;

	// if its a caster, increase his/her skill
	if (pCaster != NULL) AddSkill( pCaster->magic, fDelSkill );

	if (pObj != NULL) 
		if (pObj->Type() == PLAYER || pObj->Type() == GROUP) CastOn( this, (Member *) pObj );

	return 1;
}

int Spell::ChanceToCast( Player *pCaster, Object *pOb ) {
	return 100;
}

int Spell::Use( Player *pPlayer, int iVal ) {
	if (this->Target() == NO_TARGET) {
		app_assert( pPlayer != NULL );
		//Spell *pSpell = (Spell *) this->Duplicate();
		PlayerImages *pPI = pPlayer->GetPlayerImages();
		if (pPI != NULL) pPI->SetImageAction( pPlayer, PlayerImages::CAST, GetMainFrame()->m_time, 0 );
		pPlayer->event_queue->Add(
			ObjectEvent::CAST_SPELL, GetMainFrame()->m_time+int(this->m_iCastTime), NULL, this );
		//pPlayer->CastSpell( pSpell, NULL );
		return 2;
	}

	// target
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->Target( pMainFrame->paused = 2 );
	pMainFrame->m_pUseOnTarget = this;
	pMainFrame->m_pTargetUser = pPlayer;
	CString szInfo;
	szInfo.Format( "Use %s on...", GetSpecialName() );
	pMainFrame->m_pInfoWnd->SetText( szInfo );
	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL) {
		pMouse->SetTempCursor( image );
	}
	return 2;
}

extern int iGetDirection( const CPoint3D &pos, const CPoint3D &ptTarget, CrashPath *pPath );

int Spell::UseOn( Player *pUsing, Object *pUsedOn) {
	//if (pUsedOn->Type() != PLAYER) return 0;
	//Player *pPlayerUsedOn = (Player *) pUsedOn;

	PlayerImages *pPI = pUsing->GetPlayerImages();
	if (pPI != NULL) pPI->SetImageAction( pUsing, PlayerImages::CAST, GetMainFrame()->m_time, 0 );
	if (pUsing != NULL) {
		if (pUsedOn != NULL) {
			if (pUsedOn->m_pHolder != NULL) {
				pUsing->SetDirection( iGetDirection( pUsing->pos, pUsedOn->m_pHolder->pos, NULL ) );
			}
		}
		pUsing->event_queue->Add(
			ObjectEvent::CAST_SPELL, GetMainFrame()->m_time+int(this->m_iCastTime), (Player *) pUsedOn, this );
	}

	//Spell *pSpell = (Spell *) Duplicate();
	//pUsing->CastSpell( pSpell, pUsedOn );
	return 0;
}

int Spell::CanUseOn( Object *pObject ) { 
	if (pObject->IsKindOf( RUNTIME_CLASS( Player ) ) ) {
		Player *pPlayer = (Player *) pObject;
		if (pPlayer->living > 0) {
			Spell *pSpell = this; // so that we can grab virtuals
			if (pPlayer->control_player != 0 && pSpell->Target() == FRIEND) return 1;
			if (pPlayer->control_player == 0 && pPlayer->hostile && pSpell->Target() == ENEMY) return 1;
			if (pSpell->Target() == ANYONE) return 1;
		}
		else return 0;
	}
	return 0; 
}

void Spell::Experience( Player *pCaster, Player *pRecip, int iFlag) {
	if (iFlag==ENEMY && pCaster != NULL && pRecip !=NULL) {
		pCaster->ReceiveExperience( 0.01 * pRecip->m_dExpTot, Player::MAGIC );
		pRecip->ReceiveExperience( 0.001 * pCaster->m_dExpTot, Player::MAGIC );
	}
	if (iFlag==FRIEND) {
		if (pCaster != NULL) pCaster->ReceiveExperience( 0.001 * pCaster->m_dExpTot, Player::MAGIC );
		if (pCaster != pRecip && pRecip!=NULL && pCaster != NULL) 
			pRecip->ReceiveExperience( 0.001 * pCaster->m_dExpTot, Player::MAGIC );
	}
	if (iFlag==ANYONE) {
		if (pCaster != NULL) pCaster->ReceiveExperience( 0.001 * pCaster->m_dExpTot, Player::MAGIC );
	}
}

int Spell::EvaluateUse( Player *pUser ) {
	if (pUser->magic->m_iRemMana < m_iManaNeeded ) return 0;
	return 1;
}

int Spell::EvaluateUseDefensive( Player *pUser, const int &iNum ) {
	return 1;
}

int Spell::EvaluateUseSR( Player *pUser ) {
	return 1;
}

int	Player::KillSpellCastBy( const int &iSpell ) {
	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame == NULL) return 0;

	CObList &Spells = pMainFrame->m_SpellsInUse;
	CObList Spells2;

	int iFound = 0;
	while (!Spells.IsEmpty()) {
		Spell *pSpell = (Spell *) Spells.RemoveHead();
		// see if there's a spell match
		if (iSpell == Spell::ALL || pSpell->DurationType() == iSpell) {
			// see if there's a player match
			if (m_iPlayerNum == pSpell->m_iCaster) {
				delete pSpell, pSpell = NULL;
				iFound = 1;
			}
		}
		if (pSpell != NULL) Spells2.AddHead( pSpell );
	}

	while (!Spells2.IsEmpty()) {
		Spells.AddHead( Spells2.RemoveHead() );
	}
	
	return iFound;
}

int	Player::KillSpellCastOn( const int &iSpell ) {
	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame == NULL) return 0;

	CObList &Spells = pMainFrame->m_SpellsInUse;
	CObList Spells2;

	int iFound = 0;
	while (!Spells.IsEmpty()) {
		Spell *pSpell = (Spell *) Spells.RemoveHead();
		// see if there's a spell match
		if (iSpell == Spell::ALL || pSpell->DurationType() == iSpell) {
			// see if there's a player match
			for (int i=0; pSpell != NULL && i<pSpell->m_RecipientNums.GetSize(); i++) {
				DWORD iPlayerNum = pSpell->m_RecipientNums[i];
				Player *pPlayerFound = FindPlayer( iPlayerNum );
				if (this == pPlayerFound) {
					pSpell->m_RecipientNums.RemoveAt( i );
					if (pSpell->m_RecipientNums.GetSize() == 0) {
						delete pSpell, pSpell = NULL;
					}
					iFound = 1;
				}
			}
		}
		if (pSpell != NULL) Spells2.AddHead( pSpell );
	}

	while (!Spells2.IsEmpty()) {
		Spells.AddHead( Spells2.RemoveHead() );
	}
	
	FightingInfo(); // reset spell effects
	return iFound;
}

Magic::~Magic() {
	// empty bags
	m_BagAir.EmptyBag();
	m_BagWater.EmptyBag();
	m_BagEarth.EmptyBag();
	m_BagFire.EmptyBag();

	while (!m_SpellsKnown.IsEmpty()) delete m_SpellsKnown.RemoveTail();

	//if (pTouch != NULL) delete pTouch;
}

CBag *Magic::GetSpells( const int &iType ) {
	// clear out storage
	m_BagAir.EmptyBag();  m_BagAir.m_iBagType = CBag::SPELLS_AIR;
	m_BagWater.EmptyBag();  m_BagWater.m_iBagType = CBag::SPELLS_WATER;
	m_BagEarth.EmptyBag();  m_BagEarth.m_iBagType = CBag::SPELLS_EARTH;
	m_BagFire.EmptyBag();  m_BagFire.m_iBagType = CBag::SPELLS_FIRE;
	// remaster: more than the ten a bag holds (the spell panel has pages, CInventory::SetItems)
	m_BagAir.SetMaxSize( 100 );  m_BagWater.SetMaxSize( 100 );
	m_BagEarth.SetMaxSize( 100 );  m_BagFire.SetMaxSize( 100 );

	POSITION POS = m_SpellsKnown.GetHeadPosition();
	while (POS != NULL) {
		Spell *pSpell = (Spell *) m_SpellsKnown.GetNext( POS );
		if (pSpell->SpellType() == Spell::AIR) {
			m_BagAir.AddItem( pSpell );
		} else if (pSpell->SpellType() == Spell::WATER) {
			m_BagWater.AddItem( pSpell );
		} else if (pSpell->SpellType() == Spell::EARTH) {
			m_BagEarth.AddItem( pSpell );
		} else if (pSpell->SpellType() == Spell::FIRE) {
			m_BagFire.AddItem( pSpell );
		}
	}

	if (iType == Spell::AIR) return &m_BagAir;
	else if (iType == Spell::WATER) return &m_BagWater;
	else if (iType == Spell::EARTH) return &m_BagEarth;
	else return &m_BagFire;
}

void Magic::ReceiveSkill( int iType, float fAmount ) {
	if (iType == Spell::FIRE) m_fFire += fAmount;
	if (iType == Spell::WATER) m_fWater += fAmount;
	if (iType == Spell::EARTH) m_fEarth += fAmount;
	if (iType == Spell::AIR) m_fAir += fAmount;
}