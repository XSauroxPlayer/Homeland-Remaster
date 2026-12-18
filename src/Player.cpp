#include "stdafx.h"
#include "Homeland.h"
#include "PlayerImages.h"
#include "LightSource.h"
#include "MainFrm.h"

#include <afx.h> 
#include <math.h>

#include "object.h"
#include "bitmap.h"
#include "useable.h"
#include "weapon.h"
#include "armour.h"
#include "Group.h"
#include "pevent.h"
#include "player.h"
#include "magic.h"
#include "fskill.h"
#include "CombatDefs.h"
#include "Spells.h"
#include "PlayerPropertySheet.h"
#include "PlayerPropertyPageBuild2.h"
#include "PlayerMove.h"
#include "Bag.h"
#include "Globals.h"
#include "DSound.h"
#include "MagicProperties.h"
#include "Players.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int Player::m_iCnt;

int Object::NPCInteract( Player *pPlayer ) { 
	if (pPlayer->PType() == HUMAN ||
		pPlayer->PType() == DOG ||
		pPlayer->PType() == SKELETON )
		return m_iNPCInteract; 
	else return 0;
}

void Object::ModifyPlayerMagic( Player *pPlayer ) {
	if (m_pMagicProp == NULL) return;
	if (pPlayer == NULL) return;

	pPlayer->m_pMagicProp->AddEffects( *m_pMagicProp );
}

void Player::Init() {

	// unique number && sound
	m_iCnt++;
	m_iGender = MALE;
	if (m_iCnt==1) { // first creation - need to create image
		TryLoadTestImages( name );
	}

	// Image info
	Images = 1;
	m_iImageNum = 0;
	m_iChatImageNum = IDB_CHAT_DEFAULT;
	m_iGhost = 0;
	m_pThisImage = NULL;

	// targets
	m_pTargetHolder = NULL;
	m_pSpellToCast = NULL;

	// basics 
	m_stats = NULL;
	moveable = 0;
	if (m_pBag == NULL) {
		m_pBag = new CBag();
		m_pBag->m_iBagType = CBag::BACKPACK;
	}
	m_iInTempStorage = 0;
	m_iInactive = 0;
	m_pOnObject = m_pDriving = NULL;
	m_iDrivingNum = -1;
	m_iLightLevel = -1;

	// action setups
	default_action = ObjectEvent::CAST_ATTACK;

	// magic
	m_bMagic = FALSE;
	magic = NULL;

	// combat
	m_pLongRange = m_pShortRange = NULL;
	m_iCombatAction = WAIT;
	actively_searching = 0;
	m_iAlertedAction = 0;
	defender = NULL;
	m_pOverride = m_pOneTimeOverride = NULL;
	m_iInvulnerable = 0;
	m_iUnknown55 = 0;
	m_iRange = BOTH;
	m_iSize = RANDOM;
	m_iStay = MOVE_;
	m_iDodgeFoe = 0;
	m_iBaseDamageAbsorption = 0;

	// set up event queue
	event_queue = new ObjectEventQueue();
	event_queue->Add( ObjectEvent(ObjectEvent::NONE) );
	move = new ObjectEvent();
	*move = ObjectEvent(ObjectEvent::NONE);
	m_ptStayInCell = CPoint(0,0);
	m_iStayInCell = 0;
	m_iImmobile = 0;

	// this will be assigned by the mainframe
	m_iPlayerNum = -1;

	// hit points
	m_iHPRegenPercent = 1;
	m_iHPRegenNext = 0;

	// store interactions... default is none
	m_iStoreNum = -1;

	// movement
	m_iForward = 1;
	m_iMovementCount = 0;
	m_iMovementType = PlayerImages::STOP;
	m_iWounded = 0;
	m_dRunFactor = 5.0;
	m_iIgnoreEnemy = 0;
	m_iRunning = 0;
	m_iFollowingNPC = m_iFollowingNPCTalk = -1; // don't think I need to save/load this one
	m_szFollowingNPCTalkNode = CString("");

	// light sources
	m_pLightSource = m_pTempLightSource = NULL;
	//m_pTempLightSource = new LightSource( "Intrinsic Light" );
	//m_pTempLightSource->m_iIntensity = 20;
	//m_pTempLightSource->m_bFlicker = FALSE;

	// spells
	ResetStats();
	m_iHostileByMagic = 0;

	// chatting
	m_szDeathNodeName = "HELLO";
	MessageFileName = "lauriston.smb";
	MessageNodeName = "HELLO";
	m_szChatFileName = "";

	// sleeping
	m_iSleepLevel = 0;
	m_iSleepLoc = 0;
	m_iAlertTime = 21600;
	m_iAlertNext = 0;
	m_dAlertness = 100;

	m_dRelExpLR = m_dRelExpM = 0.15; 
	m_dRelExpSR = 0.7;

	m_iSignalKey = m_iSignalVal = -1;

	// chase/track info
	m_iChasing = 0;
	m_iChasePlayerNum = -1;

}

void Player::ResetStats() {
	m_pMagicProp->Reset();
	m_pMagicProp->m_iPoison = m_iPoison;

	m_iDexterityTemp = m_iDexterity;
	m_iStrengthTemp = m_iStrength;
	m_iIntelligenceTemp = m_iIntelligence;

}

Player::Player() : Member("Player"), m_pBag( NULL )
{
	m_pMagicProp = new MagicProperties();
	m_iMagicProp = 1;
	m_iPoison = 0;

	Init();

	// some basics
	pos = moveto = last_moveto = CPoint( 0, 0 );
	m_dExpShortRange = m_dExpLongRange = m_dExpMagic = m_dExpTot = 1.0;
	m_dExpKludge = 1.0;
	CalculateLevels();
	hostile = 0;
	m_iCurrentSpeed = m_iBaseSpeed = 100;
	direction = 0;
	control_player = 0;
	m_bCanNamePlayer = FALSE;
	m_iDirectionIter = 0;
	m_iFaceBitmapOn = IDB_FACE2;
	m_iFaceBitmapOff = IDB_FACE2;

	// characteristics
	m_iDexterity = m_iStrength = m_iIntelligence = 50;
	m_iDexterityTemp = m_iStrengthTemp = m_iIntelligenceTemp = 50;
	m_iRadius = 3;
	special_name = "Player";
	name = special_name;

	// combat
	m_iCombatPref = CLOSE_ATTACK;
	m_iCombatMode = NEAREST;
	m_iCombatFlee = FLEE;
	m_iCombatSpell = ATTACK_SPELLS;
	m_iCombatCommand = NO_COMMAND;
	m_iCombatWhom = WHOM_ANYONE;
	m_iCombatMethod = NORMAL;
	m_bAttackRandoms = FALSE;
	m_ptCellGuard = CPoint(0,0);

	// hit points
	m_iHPTot = m_iHPRem = m_iHPBase = 10;
	living = 1;
	keepdead = 0;

}

Player::Player( const Player &player ) : Member("Player"), m_pBag( NULL )
{ 
	m_pMagicProp = new MagicProperties();
	m_iMagicProp = 1;
	m_iPoison = 0;

	Init();
	*this = player; 
};

Object *Player::Duplicate() {
	CRuntimeClass* pRuntimeClass = GetRuntimeClass();
	Object *pNewObject = (Object *) pRuntimeClass->CreateObject();

	Player *pPlayer = (Player *) pNewObject;
	*pPlayer = *this;
	return pPlayer;
}

Player &Player::operator=(const Player &player) {
	pos = player.pos;
	moveto = player.moveto;
	last_moveto = player.last_moveto;
	m_ptStayInCell = player.m_ptStayInCell;
	m_iStayInCell = player.m_iStayInCell;
	m_iGhost = player.m_iGhost;
	SetGender( player.m_iGender );

	m_dExpShortRange = player.m_dExpShortRange;
	m_dExpLongRange = player.m_dExpLongRange;
	m_dExpMagic = player.m_dExpMagic;

	hostile = player.hostile;
	m_iCurrentSpeed = player.m_iCurrentSpeed;
	m_iBaseSpeed = player.m_iBaseSpeed;
	direction = player.direction;
	control_player = player.control_player;
	MessageFileName = player.MessageFileName;
	MessageNodeName = player.MessageNodeName;
	m_szDeathNodeName = player.m_szDeathNodeName;

	m_iDexterity = player.m_iDexterity;
	m_iStrength = player.m_iStrength;
	m_iIntelligence = player.m_iIntelligence;
	m_iDexterityTemp = player.m_iDexterityTemp;
	m_iStrengthTemp = player.m_iStrengthTemp;
	m_iIntelligenceTemp = m_iIntelligenceTemp;

	special_name = player.special_name;
	m_bCanNamePlayer = player.m_bCanNamePlayer;
	m_bMagic = player.m_bMagic;
	if (player.magic != NULL) {
		if (magic == NULL) magic = new Magic( *player.magic );
		else *magic = *player.magic;
	}

	// combat
	m_iCombatPref = player.m_iCombatPref;
	m_iCombatMode = player.m_iCombatMode;
	m_iCombatFlee = player.m_iCombatFlee;
	m_iCombatSpell = player.m_iCombatSpell;
	m_iCombatCommand = player.m_iCombatCommand;
	m_iCombatWhom = player.m_iCombatWhom;
	m_iCombatMethod = player.m_iCombatMethod;
	m_iHPRegenPercent = player.m_iHPRegenPercent;

	m_iHPTot = player.m_iHPTot;
	m_iHPRem = player.m_iHPRem;
	m_iHPBase = player.m_iHPBase;
	living = player.living;
	keepdead = player.keepdead;

	*m_pBag = *(player.m_pBag);

	POSITION POS = player.Using.GetHeadPosition();
	while (POS != NULL) {
		Object *pObject = (Object *) player.Using.GetNext( POS );
		if (pObject->Type() == USEABLE) {
			Useable *u = (Useable *) pObject;
			if (u->UType() == WEAPON) {
				Weapon *w = (Weapon *) u;
				if (w->WType() == IW1) continue;
			} else if (u->UType() == ARMOUR) {
				Armour *a = (Armour *) u;
				if (a->AType() == Armour::IA1) continue;
			}
		}
		// create duplicate object
		Object *pNewObject = pObject->Duplicate();

		// don't need to set duplicate equal to original
		Use( pNewObject );
	}

	// for quasi-random movements
	POS = player.m_MovesList.GetHeadPosition();
	while (POS != NULL) {
		PlayerMove *pMove = (PlayerMove *) player.m_MovesList.GetNext( POS );
		// create duplicate object
		PlayerMove *pNewMove = NULL;
		if (pMove->Type() == PLAYER_MOVE_TO) {
			PlayerMoveTo *pMoveTo = (PlayerMoveTo *) pMove;
			pNewMove = new PlayerMoveTo( pMoveTo->x, pMoveTo->y );
		}
		if (pNewMove != NULL) m_MovesList.AddHead( pNewMove );
	}

	m_iStoreNum = player.m_iStoreNum;
	m_iAlertedAction = player.m_iAlertedAction;

	m_bAttackRandoms = player.m_bAttackRandoms;
	m_ptCellGuard = player.m_ptCellGuard;

	CalculateLevels();

	return *this;
}

#define XP_CURVE 1.5 
// XP_CURVE defines the acceleration of the speed at 
// which skills increase. 
// XP_CURVE = 1 would generate a linear increase 
// XP_CURVE = 2 would generate a logarithmic increase 
// Probably something between the two is what you 
// would want. Of course this can be tuned later 

void Player::CalculateLevels() {

	m_dHPInc = 1000.0, m_dSRLevelInc = 1000.0, m_dLRLevelInc = 1000.0, m_dMLevelInc = 1000.0; 

	m_dLevelSR = 0;
	while (m_dExpShortRange > m_dSRLevelInc) {
		m_dLevelSR+=1;
		m_dSRLevelInc *= XP_CURVE;
	}
	double dPrevLevel = m_dSRLevelInc / XP_CURVE;
	if (m_dLevelSR == 0) dPrevLevel = 0.0;
	m_dLevelSR += (m_dExpShortRange - dPrevLevel) / (m_dSRLevelInc - dPrevLevel );

	m_dLevelLR = 0;
	while (m_dExpLongRange > m_dLRLevelInc) {
		m_dLevelLR+=1;
		m_dLRLevelInc *= XP_CURVE;
	}
	dPrevLevel = m_dLRLevelInc / XP_CURVE;
	if (m_dLevelLR == 0) dPrevLevel = 0.0;
	m_dLevelLR += (m_dExpLongRange - dPrevLevel) / (m_dLRLevelInc - dPrevLevel );

	m_dLevelM = 0;
	while (m_dExpMagic > m_dMLevelInc) {
		m_dLevelM+=1;
		m_dMLevelInc *= XP_CURVE;
	}
	if (m_bMagic) {
		dPrevLevel = m_dMLevelInc / XP_CURVE;
		if (m_dLevelM == 0) dPrevLevel = 0.0;
		m_dLevelM += (m_dExpMagic - dPrevLevel) / (m_dMLevelInc - dPrevLevel );

		magic->m_iTotMana = (int) (m_dLevelM * 20.0) ;
	}

	int iHPMult = 1;
	m_dExpTot = m_dExpMagic + m_dExpLongRange + m_dExpShortRange;
	while (m_dExpTot > m_dHPInc) {
		iHPMult+=1;
		m_dHPInc *= XP_CURVE;
	}

	m_dLevel = iHPMult - 1;
	m_iHPTot = m_iHPBase * iHPMult;
	if (m_iHPRem > m_iHPTot) m_iHPRem = m_iHPTot;

	/*
	// for short-range
	if (m_iExperienceShortRange < 100) {
		m_fLevelSR = (float) ((double) m_iExperienceShortRange / 100.0 );
	} else {
		m_fLevelSR = (float) (0.9102 * log( (double) m_iExperienceShortRange ) - 3.1916 );
	}

	// for long-range
	if (m_iExperienceLongRange < 100) {
		m_fLevelLR = (float) ((double) m_iExperienceLongRange / 100.0 );
	} else {
		m_fLevelLR = (float) (0.9102 * log( (double) m_iExperienceLongRange ) - 3.1916 );
	}

	// for magic
	if (m_iExperienceMagic < 0) m_iExperienceMagic = 0;
	if (m_iExperienceMagic < 100) {
		m_fLevelM = (float) ((double) m_iExperienceMagic / 100.0 );
	} else {
		m_fLevelM = (float) (0.9102 * log( (double) m_iExperienceMagic ) - 3.1916 );
	}
	if (m_bMagic) {
		magic->m_iTotMana = (int) (m_fLevelM * 10.0) ;
	}

	int iTot = m_iExperienceShortRange + m_iExperienceLongRange + m_iExperienceMagic;
	float fHP;
	// for hit points
	if (iTot < 100) {
		fHP = (float) ((1.0 + ((double) iTot / 100.0 )) * ((double) m_iHPBase));
	} else {
		fHP = (float) (((0.9102 * log( (double) iTot ) - 1.6916)) * ((double) m_iHPBase));
	}
	m_iHPTot = (int) fHP;
	*/

	// base rate is 1% every 6 seconds, or 6000 counts
	// Rate = .01 * HPtot / 6 sec = 1 / dT; --> ; dT = 6000 / (.01 HPtot) = 600000 / HPtot;
	m_iHPRegenTime = (int) ( 600000.0 / ((double) m_iHPRegenPercent * (double) m_iHPTot) );
}

int Player::SetLevel( int iLevel ) {
	double dHPInc = 1000.0; 
	double dExpLR = m_dExpLongRange;
	double dExpSR = m_dExpShortRange;
	double dExpM = m_dExpMagic;

	while ( iLevel > 1) {
		iLevel--;
		dHPInc *= XP_CURVE;
	}

	double dExpTot = dHPInc + 1.0; // the 1 pushes it over the limit
	dExpTot -= (dExpLR + dExpSR + dExpM);

	if (dExpTot > 0.0) {
		m_dExpLongRange += dExpTot * m_dRelExpLR;
		m_dExpShortRange += dExpTot * m_dRelExpSR;
		m_dExpMagic += dExpTot * m_dRelExpM;
	} else {
		double dCurSum = m_dExpLongRange + m_dExpShortRange + m_dExpMagic;
		m_dExpLongRange += dExpTot * ( m_dExpLongRange / dCurSum );
		m_dExpShortRange += dExpTot * ( m_dExpShortRange / dCurSum );
		m_dExpMagic += dExpTot * ( m_dExpMagic / dCurSum );
		if (m_dExpLongRange < 1.0) m_dExpLongRange = 1.0;
		if (m_dExpShortRange < 1.0) m_dExpShortRange = 1.0;
		if (m_dExpMagic < 1.0) m_dExpMagic = 1.0;
	}
	CalculateLevels();

	return 1;
}

int Player::SetLevelFromEnemy() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->traveller == NULL) return 0;

	double dLevel = 0.0;
	// go thru and find player in group with highest level
	Group *pGroup = pMainFrame->traveller->Parent;
	if (pGroup == NULL) return 0;
	POSITION POS = pGroup->GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = (Member *) pGroup->GetNext( POS );
		if (pMem->Type() != PLAYER) continue;
		Player *pPlayer = (Player *) pMem;
		if (pPlayer->m_dLevel > dLevel) dLevel = pPlayer->m_dLevel;
	}

	if (m_dLevel < dLevel) SetLevel( (int) dLevel );

	return 1;
}

// Set while CMainFrame::Load deletes the party it then reads again from the save.
bool g_bPartyReloading = false;

Player::~Player() {
	// kill spells cast by and on this player (not when the same player comes back at once)
	if ( !control_player && !g_bPartyReloading ) {
		KillSpellCastBy( Spell::ALL );
		KillSpellCastOn( Spell::ALL );
	}

	delete m_pMagicProp, m_pMagicProp = NULL;

	if (m_pTempLightSource != NULL) delete m_pTempLightSource, m_pTempLightSource = NULL;

	m_iCnt--;
	if (m_iCnt==0) { // delete images
		// delete m_pPlayerImages;
	}

	// pull from player array by setting entry to Null
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame != NULL) {
		if (m_iPlayerNum > -1 && pMainFrame->PlayerArray.GetSize() > m_iPlayerNum) pMainFrame->PlayerArray.SetAt( m_iPlayerNum, NULL );
	}

	//message( "deleting Player " + GetSpecialName() );
	while (!CanEverUse.IsEmpty()) {
		Object *pObj = (Object *) CanEverUse.RemoveTail();
		if (pObj->Type() == USEABLE) {
			Useable *u = (Useable *) pObj;
			if (u->UType() == WEAPON) {
				Weapon *w = (Weapon *) u;
				if (w->WType() == IW1) delete w;
			} else if (u->UType() == ARMOUR) {
				 Armour *a = (Armour *) u;
				 if (a->AType() == Armour::IA1) delete a;
			}
		}
	}

	while (!bodyparts.IsEmpty()) delete bodyparts.RemoveTail();
	while (!manipulator.IsEmpty()) delete manipulator.RemoveTail();
	while (!m_CombatPlayerInfo.IsEmpty()) delete m_CombatPlayerInfo.RemoveTail();
	//while (!m_SpellsCastUpon.IsEmpty()) delete m_SpellsCastUpon.RemoveHead();
	while (!m_MovesList.IsEmpty()) delete m_MovesList.RemoveTail();
	if (m_pBag != NULL) { delete m_pBag;  m_pBag = NULL; }

	// delete event queue info
	delete event_queue;
	delete move;
	/*
	while (!noticed.IsEmpty()) {
		noticed.RemoveHead();
	}
	*/

	while (!Using.IsEmpty()) {
		delete Using.RemoveTail();
	}

	// go thru and remove from defender's list 
	while (!m_Defenders.IsEmpty() && GetMainFrame() != NULL) {
		Player *pPlayer = (Player *) m_Defenders.RemoveTail();
		POSITION POS = pPlayer->m_Defenders.Find( this );
		if (POS != NULL) pPlayer->m_Defenders.RemoveAt( POS );
	}

	// delete magic stuff
	DeleteMagic();

	if (m_pOverride != NULL) delete m_pOverride;
	if (m_pOneTimeOverride != NULL) delete m_pOneTimeOverride;

	//if (pNPCWrapper != NULL) delete pNPCWrapper;

	if (control_player < 0 && pMainFrame != NULL) 
		pMainFrame->traveller = NULL;
}

void Player::AddToPlayerArray( int which ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (which == -1) {
		m_iPlayerNum = pMainFrame->PlayerArray.GetSize();
		if (m_iPlayerNum <= pMainFrame->m_iMaxPlayerNum) m_iPlayerNum = pMainFrame->m_iMaxPlayerNum + 1;
		//iPlayerNumCntr++;
	} else {
		m_iPlayerNum = which;
		if (m_iPlayerNum < pMainFrame->PlayerArray.GetSize()) {
			// make sure its not already entered
			Player *pPlayer = (Player *) pMainFrame->PlayerArray.GetAt( m_iPlayerNum );
			if (pPlayer != NULL) {
				if (pPlayer != this) {
					if (pPlayer->m_bRandomEncounter || m_bRandomEncounter) {
						if (m_bRandomEncounter) {
							m_iPlayerNum = pMainFrame->PlayerArray.GetSize();
							if (m_iPlayerNum <= pMainFrame->m_iMaxPlayerNum) m_iPlayerNum = pMainFrame->m_iMaxPlayerNum + 1;
						} else if (pPlayer->m_bRandomEncounter) {
							// invalidate old player array
							while ( pMainFrame->PlayerArray.GetSize() - 1 <  pPlayer->m_iPlayerNum ) pMainFrame->PlayerArray.Add( NULL );
							pMainFrame->PlayerArray.SetAtGrow( pPlayer->m_iPlayerNum, NULL );
							pPlayer->m_iPlayerNum = pMainFrame->PlayerArray.GetSize();
							if (pPlayer->m_iPlayerNum <= pMainFrame->m_iMaxPlayerNum) pPlayer->m_iPlayerNum = pMainFrame->m_iMaxPlayerNum + 1;
							if (pPlayer->m_iPlayerNum > pMainFrame->m_iMaxPlayerNum) pMainFrame->m_iMaxPlayerNum = pPlayer->m_iPlayerNum;
							while ( pMainFrame->PlayerArray.GetSize() - 1 <  pPlayer->m_iPlayerNum ) pMainFrame->PlayerArray.Add( NULL );
							pMainFrame->PlayerArray.SetAtGrow( pPlayer->m_iPlayerNum, this );
						}
					} else {
						CString msg;
						msg.Format( "Player number %d overlaps.\n%s and %s\nGoing to renumber %s", m_iPlayerNum, 
							pPlayer->GetSpecialName(), GetSpecialName(), GetSpecialName() );
						DDMessageBox( msg );
						m_iPlayerNum = pMainFrame->m_iMaxPlayerNum + 1;
					}
				}
				//return;
			}
		}
	}
	// put in player array
	if (m_iPlayerNum > pMainFrame->m_iMaxPlayerNum) pMainFrame->m_iMaxPlayerNum = m_iPlayerNum;
	while ( pMainFrame->PlayerArray.GetSize() - 1 <  m_iPlayerNum ) pMainFrame->PlayerArray.Add( NULL );
	pMainFrame->PlayerArray.SetAtGrow( m_iPlayerNum, this );
}

void Player::ModifyPlayer() {
	if (m_iGhost) m_pMagicProp->m_iInvisible = 1;
}


IMPLEMENT_SERIAL( Player, Member, VERSIONABLE_SCHEMA|56 );  // 56 as in 1.03z

void Player::Serialize( CArchive &ar ) {
	int nVersion;
	if (!ar.IsStoring()) nVersion = ar.GetObjectSchema();

	ar.SerializeClass(RUNTIME_CLASS(Member));
	Member::Serialize( ar );
	//ArmourWorn.Serialize( ar );
	if (ar.IsStoring()) {
	} else if (nVersion < 33) {
		CObList OldItems;
		OldItems.Serialize( ar );
		if (!ar.IsStoring()) {
			// move items over to bag
			app_assert( m_pBag != NULL );
			POSITION POS = OldItems.GetHeadPosition();
			while (POS != NULL) {
				POSITION OLDPOS = POS;
				Object *pObject = (Object *) OldItems.GetNext( POS );
				m_pBag->AddItem( pObject );
				OldItems.RemoveAt( OLDPOS );
			}
		}
	}

	if (ar.IsStoring()) {
		Using.Serialize( ar );
		ar << m_iPlayerNum;
		// holder gets created elsewhere
		// noticed and Friends elsewhere
		// Local and Searchgroup elsewhere
		// actively_searching set elsewhere
		ar << control_player;
		//ar << m_iBaseSpeed << m_iCurrentSpeed << move_time;

		// direction and standard_drawing reset
		ar << MessageFileName << MessageNodeName;
		ar << fight_speed << attack_time;
		// inflicted and received damage set elsewhere
		//ar << experience << fight_skill;
		// move set elsewhere

		// don't need manipulators
		// don't need bodyparts
		ar << living << keepdead ;
		ar << time_dead;
		ar << m_dExpLongRange << m_dExpShortRange << m_dExpMagic;
		ar << m_bMagic;
		if (m_bMagic) {
			ar << magic;
		}
		ar << m_iCombatPref << m_iCombatMode <<	m_iCombatFlee ;
		ar << m_iCombatSpell << m_iCombatCommand << m_iCombatWhom << m_iCombatMethod;

		ar << m_iAlertedAction;

		ar << m_iStoreNum;

		//ar << m_iWhichBitmap  ;

		ar << m_ptStayInCell << m_iStayInCell;

		ar << m_bCanNamePlayer;

		int iWhichx = -1, iWhichy = 0;
		GetImageNum( iWhichx, iWhichy );
		ar << iWhichy;
		
		ar << m_bAttackRandoms;
		ar << m_ptCellGuard;

		m_MovesList.Serialize( ar ); // Version 17

		//ar << m_iNPC;

		//m_SpellsCastOnNums.Serialize( ar ); // who has spells cast onto this player
		app_assert( m_pBag != NULL );
		ar << m_pBag;

		ar << m_iChatImageNum;
		ar << m_szChatFileName;

		ar << m_iDexterity << m_iStrength << m_iIntelligence;
		ar << m_iDexterityTemp << m_iStrengthTemp << m_iIntelligenceTemp;

		ar << m_szDeathNodeName;

		ar << m_dAlertness;

		ar << m_iSleepLevel << m_iSleepLoc;

		ar << m_iSize << m_iStay << m_iRange;  // combat prefs

		ar << m_iInTempStorage; // in temporary storage

		ar << m_iPoison;
		//m_pMagicProp->Serialize( ar );

		/*
		ar << m_iMageLight << m_iProtectFromFire << m_iPoison;

		ar << m_iGrounded << m_iStrengthen;

		ar << m_iShock << m_iLevitate;

		ar << m_iHaste << m_iMindSense << m_iInvisible;

		ar << m_iFrozen << m_iConfused << m_iCharmed;

		ar << m_iEthereal;
		*/

		ar << m_iMovementType;

		ar << m_iHostileByMagic;

		ar << m_iInactive;

		ar << m_iGhost;

		ar << m_iDrivingNum;
		m_pDriving = NULL; // this will reset in PlayerEvents

		ar << m_iGender;

        ar << m_bSelected;

		ar << m_iImmobile;

		ar << m_iSignalKey << m_iSignalVal;

		ar << m_iInvulnerable;

		m_Familiars.Serialize( ar );

		ar << m_iUnknown55;
		ar << m_iOnObject;  // 1.03z saves this Object field for players too

	} else {

		CObList TempUsing;
		TempUsing.Serialize( ar );
		// transfer over to using
		POSITION POS = TempUsing.GetHeadPosition();
		for (; POS != NULL; TempUsing.GetNext( POS ) ) {
			Object *pObj = (Object *) TempUsing.GetAt( POS ) ;
			Use( pObj );
		}
		ar >> m_iPlayerNum;
		if (m_iPlayerNum == 205) { // keegan
			m_iFaceBitmapOn = IDB_KEEGANL;
			m_iFaceBitmapOff = IDB_KEEGAND;
		} else if (m_iPlayerNum == 203) { // sandra
			m_iFaceBitmapOn = IDB_MWL;
			m_iFaceBitmapOff = IDB_MWD;
		} else if (m_iPlayerNum == 2381) { // sandra
			m_iFaceBitmapOn = IDB_SNOWCATL;
			m_iFaceBitmapOff = IDB_SNOWCATD;
		} else if (m_iPlayerNum == 2768) { // sandra
			m_iFaceBitmapOn = IDB_REAPL;
			m_iFaceBitmapOff = IDB_REAPD;
		} else if (m_iPlayerNum == 2379) { // sandra
			m_iFaceBitmapOn = IDB_SHANTRAL;
			m_iFaceBitmapOff = IDB_SHANTRAD;
		} else if (m_iPlayerNum == 2385) { // sandra
			m_iFaceBitmapOn = IDB_DARIENL;
			m_iFaceBitmapOff = IDB_DARIEND;
		} else if (m_iPlayerNum == 2428) { // sandra
			m_iFaceBitmapOn = IDB_VENDELL;
			m_iFaceBitmapOff = IDB_VENDELD;
		} else if (m_iPlayerNum == 2383) { // sandra
			m_iFaceBitmapOn = IDB_CLEARHOUNDL;
			m_iFaceBitmapOff = IDB_CLEARHOUNDD;
		}
		if (!m_bRandomEncounter) AddToPlayerArray( m_iPlayerNum );

		CMainFrame *pMainFrame = (CMainFrame *) GetMainFrame();

		// holder gets created elsewhere
		// noticed and Friends elsewhere
		// Local and Searchgroup elsewhere
		// actively_searching set elsewhere
		ar >> control_player;
		if ( control_player ) {
			//CHomelandDoc *pCD = (CHomelandDoc *) pCDT->GetNextDoc( pos );
			/*
			if (nVersion < 18) {
				pMainFrame->traveller = this ;
				actively_searching = 1;
				control_player = -1;
			} else {
			*/
				int iControl = (control_player < 0) ? -control_player : control_player;
				pMainFrame->m_pWhichPlayer[iControl-1] = this;
				if (control_player < 0) {
					pMainFrame->traveller = this ;
					actively_searching = 1;
				}
			//}
		}

		/*
		if ( nVersion < 24 ) {
			int iBaseSpeed = m_iBaseSpeed;
			if ( nVersion >= 3 ) ar >> m_iBaseSpeed;
			else { 
				double s; 
				ar >> s;  
				m_iBaseSpeed = (int) (s*100.0); 
			}
			if ( nVersion >= 4 && nVersion < 21) {
				int iUnderSpell;
				ar >> m_iCurrentSpeed >> iUnderSpell;
			} else if (nVersion >= 21) {
				ar >> m_iCurrentSpeed;
			}
			else m_iCurrentSpeed = m_iBaseSpeed;
			ar >> move_time;

			// reset it back
			m_iBaseSpeed = iBaseSpeed;
		}
		*/

		// direction and standard_drawing reset
		ar >> MessageFileName >> MessageNodeName;
		if (MessageFileName == CString("general.mes")) MessageFileName = "talk.smb";
;
		//if ( nVersion >= 3 ) 
			ar >> fight_speed >> attack_time;
		/*
		else {
			double f, a;
			ar >> f >> a;
			fight_speed = (int) f;
			attack_time = (int) f;
		}
		// inflicted and received damage set elsewhere
		if ( nVersion < 3) {
			double experience, fight_skill;
			ar >> experience >> fight_skill;
		}
		*/
		// move set elsewhere

		// don't need manipulators
		// don't need bodyparts
		ar >> living >> keepdead;
		
		if (living <= 0) {
			m_iMovementType = PlayerImages::DEAD;
			PlayerImages *pPI = GetPlayerImages();
			if (pPI != NULL) 
				m_iImageNum = pPI->m_iNumActions[m_iMovementType]-1;
		}

		ar >> time_dead;

		if (nVersion >= 3 && nVersion < 43) {
			int iExpLongRange, iExpShortRange, iExpMagic;
			ar >> iExpLongRange >> iExpShortRange >> iExpMagic;
			m_dExpLongRange = (double) iExpLongRange;
			m_dExpShortRange = (double) iExpShortRange;
			m_dExpMagic = (double) iExpMagic;
		} else if (nVersion >= 43) {
			ar >> m_dExpLongRange >> m_dExpShortRange >> m_dExpMagic;
		}
		if (nVersion >=2) {
			// get magic values
			int iMagic = m_bMagic;
			ar >> m_bMagic;
			if (m_bMagic) {
				int iRecovTime = 1000;
				if (magic != NULL) iRecovTime = magic->m_iRecovTime;
				DeleteMagic(); // intrinsic magic has now been saved and loaded
				ar >> magic;
				magic->m_iRecovTime = iRecovTime;
			} else {m_bMagic = iMagic;} // this was somehow brokend
		}

		// Second Spells
		if ( m_bMagic ) {
			POS = magic->m_SpellsKnown.GetHeadPosition();
			while (POS!=NULL) {
				Object *pObj = (Object *) magic->m_SpellsKnown.GetNext( POS );
				if ( pObj->m_iUseType != NOT_USEABLE ) {

					// Add it to useable list
					POSITION pos1 = CanEverUse.Find( pObj );
					if (pos1 == NULL) CanEverUse.AddHead( pObj );
				}
			}
		}

		if ( nVersion > 5 ) {
			ar >> m_iCombatPref >> m_iCombatMode >>	m_iCombatFlee ;
			ar >> m_iCombatSpell >> m_iCombatCommand;
		}
		if ( nVersion > 6 ) {
			ar >> m_iCombatWhom;
		}
		if ( nVersion > 14 ) {
			ar >> m_iCombatMethod;
		}
		if ( nVersion > 7 ) {
			ar >> m_iAlertedAction;
		}
		if ( nVersion > 8 ) {
			ar >> m_iStoreNum;
		}
		if ( nVersion > 9 && nVersion < 54) {
			int iWhichBitmap;
			ar >> iWhichBitmap ;
			//SetBitmap();
		}
		if ( nVersion > 10 ) {
			ar >> m_ptStayInCell >> m_iStayInCell;
		}
		if ( nVersion > 12 ) {
			ar >> m_bCanNamePlayer;
		}
		if ( nVersion > 13 ) {
			int iImageY;
			ar >> iImageY;
			SetImageNum( -1, iImageY); // important if'n you're dead
		}
		if ( nVersion > 15 ) {
			ar >> m_bAttackRandoms;
			ar >> m_ptCellGuard;
		}

		if ( nVersion > 16 ) {
			m_MovesList.Serialize( ar ); // Version 17
		}

		if ( nVersion > 18 && nVersion < 54 ) {
			int iNPC;
			ar >> iNPC; // Version 19
			//SetNPC( iNPC );
		}

		if ( nVersion > 19 && nVersion < 21) {
			CDWordArray SpellsCastOnNums;
			SpellsCastOnNums.Serialize( ar ); // who has spells cast onto this player
		}

		if ( nVersion > 20 && nVersion < 49) {
			int iMagicSpeedEnh;
			ar >> iMagicSpeedEnh ;
		}

		if ( nVersion > 21 ) {
			if (m_pBag != NULL) { delete m_pBag;  m_pBag = NULL; }
			ar >> m_pBag; 
			//m_pBag->m_iBagType = CBag::BACKPACK;
		}
		if (living < 1) m_pBag->m_iBagType = CBag::DEAD;

		if ( nVersion > 22 ) {
			ar >> m_iChatImageNum;
			// make a list of valid entries
			if (m_iChatImageNum != IDB_CHAT_GHARRY &&
				m_iChatImageNum != IDB_CHAT_TAVISH &&
				m_iChatImageNum != IDB_CHAT_TOBE ) m_iChatImageNum = IDB_CHAT_DEFAULT;

			if (nVersion > 43) {
				ar >> m_szChatFileName;
			}
		}

		if ( nVersion > 24 ) {
			ar >> m_iDexterity >> m_iStrength >> m_iIntelligence;
			ar >> m_iDexterityTemp >> m_iStrengthTemp >> m_iIntelligenceTemp;
		}

		if ( nVersion > 25 ) {
			ar >> m_szDeathNodeName;
		}

		if ( nVersion > 26 ) {
			if (nVersion > 50) ar >> m_dAlertness;
			else {
				int iOldAlertness;
				ar >> iOldAlertness;
				m_dAlertness = iOldAlertness * 0.1;
				if (m_dAlertness > 100.0) m_dAlertness = 100.0;
			}
		}

		if ( nVersion > 27 ) {
			ar >> m_iSleepLevel >> m_iSleepLoc;
		}

		if ( nVersion > 28 ) { // combat prefs
			ar >> m_iSize >> m_iStay >> m_iRange;
		}

		if ( nVersion > 29 ) { // in temp storage
			ar >> m_iInTempStorage;
		}

		if (nVersion < 48) {
			if ( nVersion > 30 ) { // spells
				ar >> m_pMagicProp->m_iMageLight >> m_pMagicProp->m_iFireProt >> m_pMagicProp->m_iPoison;
				m_iPoison = 0;
			}

			if ( nVersion > 31 ) { // spells
				ar >> m_pMagicProp->m_iGrounded >> m_pMagicProp->m_iStr;
			}

			if ( nVersion > 33 ) { // spells
				ar >> m_pMagicProp->m_iShockDamage >> m_pMagicProp->m_iLevitate;
			}
			
			if ( nVersion > 34 ) { // spells
				ar >> m_pMagicProp->m_iHaste >> m_pMagicProp->m_iMindSense;
				if ( nVersion > 35 ) ar >> m_pMagicProp->m_iInvisible;
				if ( nVersion > 44 ) ar >> m_pMagicProp->m_iFrozen >> m_pMagicProp->m_iConfused >> m_pMagicProp->m_iCharmed;
			}
		} //else m_pMagicProp->Serialize( ar ); 
		else {
			ar >> m_iPoison;
		}
		
		if ( nVersion > 32 ) { // movement
			ar >> m_iMovementType;
		}

		if ( nVersion > 36 ) { // made hostile by the use of magic
			ar >> m_iHostileByMagic;
		}

		if ( nVersion > 37 ) { // hade the player to appear suddenly later
			ar >> m_iInactive;
		}

		if ( nVersion > 38 ) { // hade the player to appear suddenly later
			ar >> m_iGhost;
			if (m_iGhost) {
				m_pMagicProp->m_iInvisible = 1; // ghosties are invisible
			}
		}

 		if (nVersion < 48) {
			if ( nVersion > 39 ) {
				ar >> m_pMagicProp->m_iEthereal;
			}
		}

		if ( nVersion > 40 ) {
			ar >> m_iDrivingNum;
		}

		if ( nVersion > 41 ) {
			int iGender;
			ar >> iGender;
			this->SetGender( iGender );
		}

		if ( nVersion > 45 ) {
			ar >> m_bSelected;
		}

		if ( nVersion > 46 ) {
			ar >> m_iImmobile;
		}

        FightingInfo();
		CalculateLevels();	
		if (m_dLevel < 1) SetLevel( 1 );

		if (m_iPlayerNum == 3010) { // special for story... Braccus
			//if (!m_iInactive)
			//DDMessageBox( "Loaded PowerBraccus" );
		}

		if ( nVersion > 49 ) {
			ar >> m_iSignalKey >> m_iSignalVal;
		}

		if ( nVersion > 51 ) {
			ar >> m_iInvulnerable ;
		}

		if (nVersion > 52 ) {
			m_Familiars.Serialize( ar );
		}

		if (nVersion > 54) {
			ar >> m_iUnknown55;
		}

		if (nVersion > 55) {
			ar >> m_iOnObject;
		}

	}

}

int Player::IsUsingVisibleMagic() {
	if (m_pMagicProp->m_iLevitate) return 1;
	if (m_pMagicProp->m_iMageLight) return 1;

	return 0;
}

int Player::CanInteract()  // whether to highlight the item under mouse cursor
{ return !m_pMagicProp->m_iEthereal; }

/*
void IsValidSpells( Player *pPlayer ) {
	if (pPlayer->magic == NULL) return;
	POSITION POS = pPlayer->magic->m_SpellsKnown.GetHeadPosition();
	while (POS != NULL) {
		Spell *pSpell = (Spell *) pPlayer->magic->m_SpellsKnown.GetNext( POS );
		app_assert( pSpell->IsKindOf( RUNTIME_CLASS( Spell ) ) );
	}
}
*/

void Player::DeleteMagic() {
	if (magic == NULL) return;
	POSITION POS = magic->m_SpellsKnown.GetHeadPosition();
	while (POS != NULL) {
		Spell *pSpell = (Spell *) magic->m_SpellsKnown.GetNext( POS );
		app_assert( pSpell->IsKindOf( RUNTIME_CLASS( Spell ) ) );
		RemoveSpell( pSpell );
	}
	delete magic;
	magic = NULL;
	m_bMagic = FALSE;
}

void Player::RemoveSpell( Spell *pSpell ) {
	// Remove it from useable list
	POSITION POS = CanEverUse.Find( pSpell );
	if (POS!=NULL) CanEverUse.RemoveAt( POS );
	POS = magic->m_SpellsKnown.Find( pSpell );
	if (POS!=NULL) magic->m_SpellsKnown.RemoveAt( POS );
	delete pSpell;
}

int Player::AddSpell( Spell *pSpell ) {
	if (magic == NULL) {
		magic = new Magic();
		m_bMagic = TRUE;
	}

	// go thru list of spells and see if you already have it
	POSITION POS = magic->m_SpellsKnown.GetHeadPosition();
	while (POS != NULL) {
		Spell *pKnownSpell = (Spell *) magic->m_SpellsKnown.GetNext( POS );
		if (pKnownSpell->GetSpecialName() == pSpell->GetSpecialName()) {
			// you already know it
			return 0;
		}
	}

	Spell *pNewSpell = (Spell *) pSpell->Duplicate();
	magic->m_SpellsKnown.AddHead( pNewSpell );
	if (CanEverUse.Find( pNewSpell ) == NULL) {
		CanEverUse.AddHead( pNewSpell );
	}
	return 1;
}

int Player::OnProperties()
{
	// TODO: The property sheet attached to your project
	// via this function is not hooked up to any message
	// handler.  In order to actually use the property sheet,
	// you will need to associate this function with a control
	// in your project such as a menu item or tool bar button.

	CMainFrame *pMainFrame = GetMainFrame();
	pMainFrame->m_bDialog = TRUE;

	CPlayerPropertySheet propSheet;
	this->CreatePages( propSheet );

	int iRet = 0;
	if (propSheet.DoModal() == IDOK) {
		iRet = 1;
		this->InfoFromPages( propSheet );
	} else {
		CPlayerPropertyPageAttributes *pGeneral = (CPlayerPropertyPageAttributes *) propSheet.GetPage( 0 );
		propSheet.RemovePage( 0 );
		delete pGeneral;

		CPlayerPropertyPageStats *pStats = (CPlayerPropertyPageStats *) propSheet.GetPage( 0 );
		propSheet.RemovePage( 0 );
		delete pStats;

		CPlayerPropertyPageEquipment *pEquipment = (CPlayerPropertyPageEquipment *) propSheet.GetPage( 0 );
		propSheet.RemovePage( 0 );
		delete pEquipment;

		CPlayerPropertyPageSpells *pSpells = (CPlayerPropertyPageSpells *) propSheet.GetPage( 0 );
		propSheet.RemovePage( 0 );
		delete pSpells;

		CPlayerPropertyPageBuild *pBuild = (CPlayerPropertyPageBuild *) propSheet.GetPage( 0 );
		propSheet.RemovePage( 0 );
		delete pBuild;

		CPlayerPropertyPageBuild2 *pBuild2 = (CPlayerPropertyPageBuild2 *) propSheet.GetPage( 0 );
		propSheet.RemovePage( 0 );
		delete pBuild2;
	}

	pMainFrame->m_bDialog = FALSE;

	return iRet;
}

int Player::CreatePages( CPropertySheet &propSheet ) {

	propSheet.SetTitle( special_name );

	CPlayerPropertyPageAttributes *pGeneral = new CPlayerPropertyPageAttributes();
	pGeneral->m_szName = special_name;
	pGeneral->m_szType = name;
	pGeneral->m_iHPTot = m_iHPTot;
	pGeneral->m_iHPRem = m_iHPRem;
	pGeneral->m_iXPos = pos.x;
	pGeneral->m_iYPos = pos.y;
	pGeneral->m_bCanNamePlayer = m_bCanNamePlayer;
	pGeneral->m_bLiving = living;
	pGeneral->m_bGhost = m_iGhost;
	pGeneral->m_iPlayerNum = m_iPlayerNum;
	pGeneral->m_iManaTot = ( magic == NULL ) ? 0 : magic->m_iTotMana;
	pGeneral->m_iManaRem = ( magic == NULL ) ? 0 : magic->m_iRemMana;
	pGeneral->m_dAlertness = m_dAlertness;
	pGeneral->m_bHostileByMagic = m_iHostileByMagic;
	pGeneral->m_iInactive = m_iInactive;
	pGeneral->m_bEthereal = m_pMagicProp->m_iEthereal;
	pGeneral->m_iStr = m_iStrength;
	pGeneral->m_iDex = m_iDexterity;
	pGeneral->m_iInt = m_iIntelligence;
	pGeneral->m_iGender = m_iGender;
	pGeneral->m_pPlayer = this;

	CPlayerPropertyPageStats *pStats = new CPlayerPropertyPageStats();
	pStats->m_iSpeed = m_iBaseSpeed;
	pStats->m_iFightSpeed = fight_speed;
	pStats->m_dShortRange = m_dExpShortRange;
	pStats->m_dLongRange = m_dExpLongRange;
	pStats->m_dMagic = m_dExpMagic;
	pStats->m_pPlayer = this; // needed for CalculateLevels
	pStats->m_dLevel= m_dLevel;
	pStats->m_pPlayerAttributes = pGeneral; // needed for Calculate Levels
	pGeneral->m_pPlayerStats = pStats; // needed for Calculate Levels
	
	CPlayerPropertyPageEquipment *pEquipment = new CPlayerPropertyPageEquipment();
	pEquipment->m_pPlayer = this; // needed for lists

	CPlayerPropertyPageSpells *pSpells = new CPlayerPropertyPageSpells();;
	if (!m_bMagic) magic = new Magic(); // make a temp... can be deleted later
	m_bMagic = TRUE;
	pSpells->m_pPlayer = this; // needed for lists
	pSpells->m_fFire = magic->m_fFire;
	pSpells->m_fEarth = magic->m_fEarth;
	pSpells->m_fAir = magic->m_fAir;
	pSpells->m_fWater = magic->m_fWater;


	CPlayerPropertyPageBuild *pBuild = new CPlayerPropertyPageBuild();
	pBuild->m_iStoreNum = m_iStoreNum;
	pBuild->m_szNodeName = MessageNodeName;
	pBuild->m_szFileName = MessageFileName;
	pBuild->m_szDeathNode = m_szDeathNodeName;
	pBuild->m_iAlertedAction = m_iAlertedAction;
	pBuild->m_bAttackRandoms = m_bAttackRandoms;
	pBuild->m_iDefendX = m_ptCellGuard.x;
	pBuild->m_iDefendY = m_ptCellGuard.y;
	pBuild->m_bStayInPlace = ( m_iStayInCell < 0 );
	pBuild->m_iStayX = m_ptStayInCell.x;
	pBuild->m_iStayY = m_ptStayInCell.y;
	pBuild->m_iDeathKey = m_iSignalKey;
	pBuild->m_iDeathKeyVal = m_iSignalVal;
	pBuild->m_pPlayer = this; // needed for MovesList

	CPlayerPropertyPageBuild2 *pBuild2 = new CPlayerPropertyPageBuild2();;
	pBuild2->m_iChatImageNum = m_iChatImageNum;
	pBuild2->m_szFileName = m_szChatFileName;
	if (m_szChatFileName == CString("")) pBuild2->m_iExternal = 0;
	else pBuild2->m_iExternal = 1;

	// Add all of the property pages here.  Note that
	// the order that they appear in here will be
	// the order they appear in on screen.  By default,
	// the first page of the set is the active one.
	// One way to make a different property page the 
	// active one is to call SetActivePage().

	propSheet.AddPage( pGeneral );
	propSheet.AddPage( pStats );
	propSheet.AddPage( pEquipment );
	propSheet.AddPage( pSpells );
	propSheet.AddPage( pBuild );
	propSheet.AddPage( pBuild2 );
	
	return 1;
}

int Player::InfoFromPages( CPropertySheet &propSheet ) {

	CMainFrame *pMainFrame = GetMainFrame();

	CPlayerPropertyPageAttributes *pGeneral = (CPlayerPropertyPageAttributes *) propSheet.GetPage( 0 );
	special_name = pGeneral->m_szName;
	// cannot alter class or type
	//m_iHPTot = pGeneral->m_iHPTot;
	m_iHPRem = pGeneral->m_iHPRem;
	pos.x = pGeneral->m_iXPos;
	pos.y = pGeneral->m_iYPos;
	m_bCanNamePlayer = pGeneral->m_bCanNamePlayer;
	living = pGeneral->m_bLiving;
	if (magic != NULL) {
		magic->m_iRemMana = pGeneral->m_iManaRem;
	}
	pGeneral->m_iManaRem = ( magic == NULL ) ? 0 : magic->m_iRemMana;
	// pull from player array by setting entry to Null
	if (pMainFrame != NULL) {
		if (m_iPlayerNum > -1 && pMainFrame->PlayerArray.GetSize() > m_iPlayerNum) 
			pMainFrame->PlayerArray.SetAt( m_iPlayerNum, NULL );
	}
	m_iPlayerNum = pGeneral->m_iPlayerNum;
	if (!m_bRandomEncounter) AddToPlayerArray( m_iPlayerNum );
	m_dAlertness = pGeneral->m_dAlertness;
	m_iHostileByMagic = pGeneral->m_bHostileByMagic;
	m_iInactive = pGeneral->m_iInactive;
	m_iGhost = pGeneral->m_bGhost;  if (m_iGhost) m_pMagicProp->m_iInvisible = 1;
	m_pMagicProp->m_iEthereal = pGeneral->m_bEthereal;
	m_iStrength = pGeneral->m_iStr;
	m_iDexterity = pGeneral->m_iDex;
	m_iIntelligence = pGeneral->m_iInt;
	this->SetGender( pGeneral->m_iGender );
	propSheet.RemovePage( 0 );
	delete pGeneral;


	CPlayerPropertyPageStats *pStats = (CPlayerPropertyPageStats *) propSheet.GetPage( 0 );
	m_iBaseSpeed = pStats->m_iSpeed;
	// cannot alter fight_speed
	m_dExpShortRange = pStats->m_dShortRange;
	m_dExpLongRange = pStats->m_dLongRange;
	m_dExpMagic = pStats->m_dMagic;
	propSheet.RemovePage( 0 );
	delete pStats;

	CPlayerPropertyPageEquipment *pEquipment = (CPlayerPropertyPageEquipment *) propSheet.GetPage( 0 );
	propSheet.RemovePage( 0 );
	delete pEquipment;

	CPlayerPropertyPageSpells *pSpells = (CPlayerPropertyPageSpells *) propSheet.GetPage( 0 );
	magic->m_fFire = pSpells->m_fFire;
	magic->m_fEarth = pSpells->m_fEarth;
	magic->m_fAir = pSpells->m_fAir;
	magic->m_fWater = pSpells->m_fWater;
	propSheet.RemovePage( 0 );
	delete pSpells;


	CPlayerPropertyPageBuild *pBuild = (CPlayerPropertyPageBuild *) propSheet.GetPage( 0 );
	// cannot alter m_iBitmapsTot
	m_iStoreNum = pBuild->m_iStoreNum;
	MessageNodeName = pBuild->m_szNodeName;
	MessageFileName = pBuild->m_szFileName;
	m_szDeathNodeName = pBuild->m_szDeathNode;
	m_iAlertedAction = pBuild->m_iAlertedAction;
	m_bAttackRandoms = pBuild->m_bAttackRandoms;
	m_ptCellGuard.x = pBuild->m_iDefendX;
	m_ptCellGuard.y = pBuild->m_iDefendY;
	if (pBuild->m_bStayInPlace) m_iStayInCell = -1;
	else if (m_iStayInCell < 0) m_iStayInCell = 0;
	m_ptStayInCell.x = pBuild->m_iStayX;
	m_ptStayInCell.y = pBuild->m_iStayY;
	m_iSignalKey = pBuild->m_iDeathKey;
	m_iSignalVal = pBuild->m_iDeathKeyVal;
	propSheet.RemovePage( 0 );
	delete pBuild;


	CPlayerPropertyPageBuild2 *pBuild2 = (CPlayerPropertyPageBuild2 *) propSheet.GetPage( 0 );
	m_iChatImageNum = pBuild2->m_iChatImageNum;
	m_szChatFileName = pBuild2->m_szFileName;
	propSheet.RemovePage( 0 );
	delete pBuild2;

	// get rid of magic if unused
	if (magic->m_fFire == 0.0 && 
		magic->m_fEarth == 0.0 && 
		magic->m_fAir == 0.0 &&
		magic->m_fWater == 0.0 &&
		magic->m_SpellsKnown.IsEmpty()) {
		// delete magic stuff
		DeleteMagic();
		magic = NULL;
		m_bMagic = FALSE;
	}

	return 1;
}


void Player::SetDirection( const int &iDir ) {
	if (direction != iDir) {
		direction = iDir;
	}
	SetImageNum( -1, direction );
}

int Player::UpdateMovement( int iChangeType, int iMovementType ) {
	m_iMovementCount++;
	int iCnt = 3;  if (m_iRunning) iCnt = 10;
	if (m_iMovementCount>=iCnt) {
		m_iMovementCount = 0;

		PlayerImages *pPI = GetPlayerImages();
		if (pPI != NULL) {
			if (++m_iImageNum > pPI->m_iNumActions[m_iMovementType]-1) {
				m_iImageNum = 0;
				return 1; // trigger sounds
			}

		} 
	}

	return 0;
}

int Player::DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &ptIn, 
					   CRect &rScreen, const CPoint3D &ptTrue, int iOpaque ) { 

	if (m_iInactive) {
		m_iHidden = 1;
		return 0;
	}

	int iDist = GetShadeNumber( ptTrue, image->m_iTotShades );
	if (iDist < 0) {
		m_iHidden = 1;
		return 0; // don't draw
	} else m_iHidden = 0;

	CMainFrame *pMainFrame = GetMainFrame();

	// get outline color
	int iOutline = (iOpaque & DRAWHIGHLIGHTED) ? CWHITE : 0 ; 
	if (!iOutline && pMainFrame->m_pPlayer != NULL && !pMainFrame->m_pPlayer->m_Defenders.IsEmpty()) {
	 	if (pMainFrame->m_pWhichPlayer[3] != NULL) 
			if (pMainFrame->m_pWhichPlayer[3]->defender == this) iOutline = CYELLOW;
		if (pMainFrame->m_pWhichPlayer[2] != NULL) 
			if (pMainFrame->m_pWhichPlayer[2]->defender == this) iOutline = CGREEN;
		if (pMainFrame->m_pWhichPlayer[1] != NULL) 
			if (pMainFrame->m_pWhichPlayer[1]->defender == this) iOutline = CBLUE;
		if (pMainFrame->m_pWhichPlayer[0] != NULL) 
			if (pMainFrame->m_pWhichPlayer[0]->defender == this) iOutline = CRED;
	}

	/*
	if (iOutline && MessageNodeName == CString("HELLO")) iOutline = CWHITE;
	if (pMainFrame->m_bFighting && pMainFrame->m_pPlayer && 
		pMainFrame->m_pPlayer->defender == this) 
		iOutline = CDARKRED;
	if (pMainFrame->m_bFighting && pMainFrame->m_pPlayer == this) 
		iOutline = CDARKBLUE;
		*/

	PlayerImages *pPI = GetPlayerImages();
	if (pPI != NULL) {
		// use direction and m_iWhichImageX (num in seq), and movement
		int iColorImage = pPI->IsRecolorable();
		Image *pThisImage = pPI->GetImage( m_iMovementType, direction, m_iImageNum );
		if (pThisImage == NULL) return 0;
		image = pThisImage; // for hp bar
		//iDist = 128 - m_iLightLevel; //GetShadeNumber( ptTrue, 128 ); // light is cut in half, so double 
		//iDist >> 1;
		if (m_iLightLevel < 0) {
			m_iHidden = 1;
			return 0; // don't draw
		} else m_iHidden = 0;
		if (m_pMagicProp->m_iInvisible && !(pMainFrame->m_iMindSense || (m_Defenders.IsEmpty() && !m_iGhost))) {
			m_iHidden = 1; // not selectable
			return 0; // don't draw
		} else if (m_pMagicProp->m_iInvisible) {
			pThisImage = pPI->InvisImage( pThisImage, 0, 0 );
		} 
		
		if (iColorImage) {
			if (PType() == HUMAN) {
				Human *pHuman = (Human *) this;
				pThisImage = pPI->ColorImage( pThisImage, m_iLightLevel,
					pHuman->m_rgbShirt, pHuman->m_rgbPants, pHuman->m_rgbHair );
			} else if (PType() == GIANT_RAT_GREY) {
				GiantRat *pGiantRat = (GiantRat *) this;
				pThisImage = pPI->ColorRat( pThisImage, m_iLightLevel, pGiantRat->m_rgbHair );
			} else if (PType() == SPIDER_BLACK) {
				BlackSpider *pBlackSpider = (BlackSpider *) this;
				pThisImage = pPI->ColorSpider( pThisImage, m_iLightLevel, pBlackSpider->m_rgbColor );
			}
		} else {
			pThisImage = pPI->DarkenImage( pThisImage, m_iLightLevel, 0, 0 );
		}

		if (m_pMagicProp->m_iEthereal) {
			pThisImage = pPI->BlurImage( pThisImage, 0, 0 );
		} 
		
		if (m_pMagicProp->m_iFrozen || m_pMagicProp->m_iStoned) {
			pThisImage = pPI->FreezeImage( pThisImage, m_pMagicProp->m_iStoned );
		} 
		
		//image = pThisImage;
		if ( pThisImage->put( pDDSurface, ptIn, rScreen, 0, 0, iOutline ) == DDERR_SURFACELOST) {
		}

		m_iLightLevel = -1;

		if (m_iWounded && pPI->m_iNumActions[PlayerImages::WOUNDED] > 0) { 
			// draw blood-splatter or something
			Image &WoundedImage = pPI->m_Image[PlayerImages::WOUNDED];
			WoundedImage.m_iWhichSurf = m_iWounded;
			CPoint3D ptWounded = ptIn;
			ptWounded.y += (-3 + ::rand() % 6);
			ptWounded.x += (-3 + ::rand() % 6);
			if ( WoundedImage.put( pDDSurface, ptWounded, rScreen, 0, 0, iOutline ) == DDERR_SURFACELOST) {
			}
			m_iWoundedTimeCnt++;
			if (m_iWoundedTimeCnt == 3) {
				m_iWounded = 0;
				m_iWoundedTimeCnt = 0;
			}
		}

		m_pThisImage = pThisImage;

	} else {
		// this default member function ignores the iOpaque value
		int iWhichx=0, iWhichy=0;
		GetImageNum( iWhichx, iWhichy );

		iDist = GetShadeNumber( ptTrue, 128 );
		if (iDist < 0) {
			m_iHidden = 1;
			return 0; // don't draw
		} else m_iHidden = 0;
		Image *pThisImage = image;
		pThisImage = PlayerImages::DarkenImage( pThisImage, 128-iDist, iWhichx, iWhichy );

		if ( pThisImage->put( pDDSurface, ptIn, rScreen, 0, 0, iOutline ) == DDERR_SURFACELOST) {
		}
		//if (pThisImage->put( pDDSurface, ptIn, rScreen, iWhichx, iWhichy, iOutline ) == DDERR_SURFACELOST) {
		//}
		m_pThisImage = pThisImage;
	}

	// get out of here if you're dead
	if (m_iHPRem < 1) return 0;

	// get starting point
	CPoint3D pt( ptIn );
	pt.x -= image->hotx;
	pt.y -= image->hoty;
	pt.y -= pt.z;
	pt.x += image->width/2 - 10;

	// now draw the health bar (make sure it clips)
	int iRelHp = (m_iHPRem) % 20;
	if (iRelHp == 0) iRelHp = 20;  // zero is already gone ;)

	CRect rcProgress( pt.x, pt.y-6, pt.x + iRelHp, pt.y-1 );
	if (rcProgress.left < rScreen.left) rcProgress.left = rScreen.left;
	if (rcProgress.right > rScreen.right) rcProgress.right = rScreen.right;
	if (rcProgress.top < rScreen.top) rcProgress.top = rScreen.top;
	if (rcProgress.bottom > rScreen.bottom) rcProgress.bottom = rScreen.bottom;

	// blit these three rectangles to the screen
	DDBLTFX ddbltfx;
	ddbltfx.dwSize = sizeof(DDBLTFX);

	int iColor = 1;
	if (m_iHPRem <= 20) iColor = 1;
	else if (m_iHPRem <= 40) iColor = 3;
	else if (m_iHPRem <= 60) iColor = 4;
	else if (m_iHPRem <= 80) iColor = 5;
	else if (m_iHPRem <= 100) iColor = 6;

	ddbltfx.dwFillColor = GetColor( iColor );
	HRESULT hresult;
	if ((hresult=pDDSurface->Blt( rcProgress, NULL, NULL, DDBLT_WAIT |
		DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			pDDSurface->Restore();
			if ((hresult=pDDSurface->Blt( rcProgress, NULL, NULL, DDBLT_WAIT |
				DDBLT_COLORFILL, &ddbltfx)) != DD_OK) return 0;
		}
	}

	return 0; 
}

extern int IsImageSpecified( CString szNodeName, CString &szLine );

int Player::TryLoadTestImages( CString szName, int iForced ) {
	CString szLine;

	// set default first
	SetPlayerImages();
	PlayerImages *pPI = GetPlayerImages();

	// see if it is already loaded
	//if (szName==CString("") && pPI!=NULL) szName = pPI->m_szNode;
	if (szName!=CString("")) m_szImages[ m_iGender ] = szName;
	szName = m_szImages[ m_iGender ];
	if (pPI!=NULL && pPI->IsLoaded( szName )) {
		// set speeds
		m_iBaseSpeed = pPI->m_iBaseSpeed;
		m_dRunFactor = pPI->m_dRunFactor;
		FightingInfo();  // to set times from speeds
		return 1;
	}

	if (!iForced) return 0;

	// see if this type is specified
	if (!IsImageSpecified( szName, szLine)) return 0;

	// actually load the images
	if (pPI == NULL) pPI = new PlayerImages();
	pPI->LoadImages( szName, szLine );
	SetPlayerImages( pPI );
	image = &(pPI->m_Image[PlayerImages::MOVE]);

	// set speeds
	m_iBaseSpeed = pPI->m_iBaseSpeed;
	m_dRunFactor = pPI->m_dRunFactor;
	FightingInfo();  // to set times from speeds

	return 1;
}

int Player::ClearImages() {
	PlayerImages *pPI = GetPlayerImages();
	if (pPI != NULL) pPI->ClearImages();

	return 1;
}

BOOL PlayerImages::SetImageAction( Player *pPlayer, int iWhichAction, 
								  const unsigned long &true_time, const unsigned long &dt ) {
	/*
	if (iWhichAction == MOVE) {
		if (pPlayer->PType() == HUMAN && pPlayer->m_pLongRange != NULL && 
			(pPlayer->m_pLongRange->WType() == BOW || pPlayer->m_pLongRange->WType() == BOW_LONG))
			iWhichAction = MOVEBOW;
	}
	*/
	if (m_iNumActions[iWhichAction] <= 0) return FALSE;

	pPlayer->m_iMovementType = iWhichAction;
	if (dt == 0)
		pPlayer->m_iImageUpdateTime = m_iSeqTime[ iWhichAction ] / m_iNumActions[iWhichAction];
	else 
		pPlayer->m_iImageUpdateTime = dt / m_iNumActions[iWhichAction];
	pPlayer->m_iImageNum = 0;
	unsigned long iTime = true_time;
	if (iTime == 0) iTime = GetMainFrame()->m_time;
	if (iWhichAction==STOP)
		pPlayer->event_queue->Add( ObjectEvent::CHANGE_IMAGE, iTime + m_iFigitPause );
	else {
		pPlayer->event_queue->ClearAll( ObjectEvent::CHANGE_IMAGE );
		pPlayer->event_queue->Add( ObjectEvent::CHANGE_IMAGE, iTime + pPlayer->m_iImageUpdateTime );
	}

	return TRUE;
}
