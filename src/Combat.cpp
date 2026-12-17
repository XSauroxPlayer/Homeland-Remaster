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
#include "Group.h" 
#include "player.h" 
#include "pevent.h"
#include "useable.h"
#include "weapon.h"
#include "missile.h"
#include "armour.h"
#include "bitmap.h"
#include "map.h"
#include "UnusedNumber.h"
#include "Spells.h"
#include "PlayerImages.h"
#include "DSound.h"
#include "Bag.h"
#include "DMouse.h"
#include "Globals.h"
#include "TalkWnd.h"

#include "Line.h"
#include "Combat.h"
#include "Story.h"
#include "MagicProperties.h"
#include "Settings.h"


/*
void Player::PlaySound( const int &nIndex ) {
	CMainFrame *m_pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (m_pHolder != NULL) 
		m_pMainFrame->m_pSound[nIndex]->Play( m_pHolder->pos ); 
}
*/

int PlaySound( CDSound **pSound, int iSound, const int &iNumTries ) {
	if (pSound != NULL) {
		int iDone = 0;
		int iCnt = 0;
		while (!iDone && iNumTries > iCnt) {
			if (!pSound[iSound+iCnt]->IsPlaying()) {
				pSound[iSound+iCnt]->Play( 0, 0, 0 ); 
				iDone = 1;
			} else iCnt++;
		}
		if (!iDone) return 0;
	} else return 0;

	return 1;
}

int Object::PlaySound( int iSound, const int &iNumTries, int iLoop ) {
	CDSound **pSound = GetSound();
	if (m_pHolder != NULL && pSound != NULL) {
		int iDone = 0;
		int iCnt = 0;
		while (!iDone && iNumTries > iCnt) {
			if (!pSound[iSound+iCnt]->IsPlaying() || iLoop) {
				pSound[iSound+iCnt]->Play( m_pHolder->pos, iLoop ); 
				iDone = 1;
			} else iCnt++;
		}
		if (!iDone) return 0;
	} else return 0;

	return 1;
}

int Object::PlaySound( Object *pCaster, int iSound, const int &iNumTries, int iLoop ) {
	if (pCaster == NULL) return 0;
	ObjectHolder *pHolder = pCaster->m_pHolder;

	CDSound **pSound = GetSound();
	if (pHolder != NULL && pSound != NULL) {
		int iDone = 0;
		int iCnt = 0;
		while (!iDone && iNumTries > iCnt) {
			if (!pSound[iSound+iCnt]->IsPlaying() || iLoop) {
				pSound[iSound+iCnt]->Play( pHolder->pos, iLoop ); 
				iDone = 1;
			} else iCnt++;
		}
	} else return 0;

	return 1;
}

int Object::PlaySound( int iType, int iNumTries, int &iSoundIndex, Object **pObject, int *pVol ) {
	CDSound **pSound = GetSound();
	if (m_pHolder != NULL && pSound != NULL) {
		int iCnt = 0;
		if (iSoundIndex >= 0) {
			int iPlay = pSound[iSoundIndex]->Play( m_pHolder->pos, 1 );
			if (iPlay == 4) { // stopped
				pVol[iSoundIndex] = -10001;
				pObject[iSoundIndex] = NULL;
				iSoundIndex = -1;
			} else {
				pVol[iSoundIndex] = pSound[iSoundIndex]->GetVolume();
				pObject[iSoundIndex] = this;
			}
			return 1;
		}
		int iDone = 0;
		while (!iDone && iNumTries > iCnt) {
			iDone = (pObject[iType+iCnt] == NULL); //!(pSound[iType+iCnt]->IsPlaying());
			if (iDone) {
				iSoundIndex = iType+iCnt;
				int iPlay = pSound[iSoundIndex]->Play( m_pHolder->pos, 1 );
				if (iPlay == 4) { // stopped
					pVol[iSoundIndex] = -10001;
					pObject[iSoundIndex] = NULL;
					iSoundIndex = -1;
				} else {
					pVol[iSoundIndex] = pSound[iSoundIndex]->GetVolume();
					pObject[iSoundIndex] = this;
				}
			}
			iCnt++;
		}
		if (!iDone) {
			// pick one with lowest volume
			int iWhich = -1, iLowest = 1;
			for (int i=iType; i<=iType+10; i++) {
				if (pVol[i] < iLowest) {
					iLowest = pVol[i];
					iWhich = i;
				}
			}
			if (iWhich == -1) return 0;
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			if (pMainFrame->traveller == NULL) return 0;

			CPoint3D ptOffset = pMainFrame->map_master->Offset( pMainFrame->m_ptMap, CPoint3D(m_pHolder->pos.x, m_pHolder->pos.y, 0) );
			double dRadSqr = (double) (ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y);

			int iStop = 0;
			int iVol = (int) (-dRadSqr / 100.0 );
			iVol = iVol + int( CDSound::m_VolMult[CDSound::m_iVolume] );
			if (iLowest < iVol) {
				iSoundIndex = iWhich;
				pVol[ iSoundIndex ] = -10001;
				pSound[iSoundIndex]->Stop();
				pObject[iSoundIndex]->StopPlaying();

				int iPlay = pSound[iSoundIndex]->Play( m_pHolder->pos, 1 );
				if (iPlay == 4) { // stopped
					pVol[iSoundIndex] = -10001;
					pObject[iSoundIndex] = NULL;
					iSoundIndex = -1;
				} else {
					pVol[iSoundIndex] = iVol;
					pObject[iSoundIndex] = this;
				}
			}
		}
	} else return 0;

	return 1;
}

int Object::StopSound( int iSound, const int &iNumTries ) {
	CDSound **pSound = GetSound();
	if (m_pHolder != NULL && pSound != NULL) {
		int iCnt = 0;
		while (iNumTries > iCnt) {
			pSound[iSound++]->Stop(); 
			iCnt++;
		}
	} else return 0;

	return 1;
}

void Player::ReceiveExperience(double dExper, const int &iType, int iGroup) {
	if (dExper <=0.0) return;

	switch (iType) {
	case SHORT_RANGE:
		m_dExpShortRange += dExper;
		break;
	case LONG_RANGE:
		m_dExpLongRange += dExper;
		break;
	case MAGIC:
		m_dExpMagic += dExper;
		break;
	}

	if (!iGroup && Parent!=NULL) { // pass back to group
		POSITION POS = Parent->GetHeadPosition();
		while (POS != NULL) {
			Member *pMem = (Member *) Parent->GetNext( POS );
			if (pMem->Type() != PLAYER) continue;
			Player *pPlayer = (Player *) pMem;
			if (pPlayer != this)
				pPlayer->ReceiveExperience( dExper * 0.1, iType, 1 );
		}
	}
	FightingInfo();

	SetPlayer();
}


void AddToDefenders( Player *pPlayer, Group *pDefenders ) {
	POSITION POS = pDefenders->GetHeadPosition();
	while (POS != NULL) {
		Member *pMem = (Member *) pDefenders->GetNext( POS );
		if (pMem->Type() == PLAYER) {
			// add each to the other's defender list
			Player *pPlayer2 = (Player *) pMem;
			if ( pPlayer2->living > 0 && pPlayer->m_Defenders.Find( pPlayer2 ) == NULL ) {
				pPlayer->m_Defenders.AddHead( pPlayer2 );
				pPlayer2->m_Defenders.AddHead( pPlayer );
			}
		} else if (pMem->Type() == GROUP ) {
			AddToDefenders( pPlayer, (Group *) pMem );
		}
	}
}


double Player::Attack(Group *pDefenders) { 

	// add each to the other's defender list
	if (living > 0) AddToDefenders( this, pDefenders );

	/*
	switch( attack_option ) {
		case ASSAULT_AMO: 
			{
			if (attackee == NULL) attackee = to_attack;
			double max_val = 0.0; 
			defender = NULL;
			if (attackee->Type() == GROUP) {
				Group *grp = (Group *) attackee;
				POSITION pos = grp->GetHeadPosition();
				for (; pos!=NULL;  grp->GetNext( pos ) ) { 
					Member *save = defender;
					Member *mem = (Member *) grp->GetAt( pos );
					double val = 0.0; 
					val = Attack(map_master, (Group *) mem, true_time); 
					if (val > max_val) max_val = val;
					else defender = save;
				}
			} else if (attackee->Type() == PLAYER) {
				max_val = Evaluate( attackee, map_master );
				defender = attackee;
			}
			return max_val;
			break;
		}
		case MOVE_AMO: 	{
			break;
		}
		//AddMove( true_time, move->pos );
		//break;
		case DEFEND_AMO: {
			break;
		}
	}
	return 0.0;
	*/
	return 0.0;
}
 
 
double Player::Evaluate(Member *m, MapMaster *map_master) {
	if (m->Type() != PLAYER) return 0.0;
	Player *pl = (Player *) m;
	if (pl->living < 1) return 0.0;

	double val = 0.0;
	double sqrdist = map_master->sqrdist_visual( pos, m->pos );
	double inv_dist = 1.0 / double(1 + sqrdist);
	val = inv_dist;
	return val;
}

void Player::CalcBurden() {
	m_iWeightCarried = 0;
	POSITION POS = Using.GetHeadPosition();
	while (POS != NULL) {
		Object *pObj = (Object *) Using.GetNext( POS );
		m_iWeightCarried += pObj->GetWeight();
	}
	CObList Items;
	GetAllItems( Items );
	POS = Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pObj = (Object *) Items.GetNext( POS );
		m_iWeightCarried += pObj->GetWeight();
	}

	// 5 "burden points" for each strength point... so its 100 * m_iWeightCarried / ( 5 * m_iStrengthTemp )
	int iPercent = 100 * m_iWeightCarried / (7 * m_iStrengthTemp);

	if (iPercent < 10) {
		m_iBurden = 0;
		iPercent = 100;
	} else if (iPercent < 50) {
		m_iBurden = 1;
		iPercent = 90;
	} else if (iPercent < 75) {
		m_iBurden = 2;
		iPercent = 75;
	} else if (iPercent < 85) {
		m_iBurden = 3;
		iPercent = 50;
	} else if (iPercent < 95) {
		m_iBurden = 4;
		iPercent = 25;
	} else {
		m_iBurden = 5;
		iPercent = 0;
	}

	//m_iBurden = int( fBurden * 100.0 );
	m_iCurrentSpeed = ( m_iBaseSpeed * iPercent ) / 100;
	if (m_iCurrentSpeed == 0) m_iCurrentSpeed = 1;

}

void Player::FightingInfo() { 
	CalcBurden();

	// first set stats to zero, then calculate 'em
	ResetStats();
	ModifyPlayer(); // take into account any base characteristics for character type

	// go thru spells and let 'em do their thing
	{
		CObList &Spells = GetMainFrame()->m_SpellsInUse;

		POSITION POS = Spells.GetHeadPosition();
		while (POS != NULL) {
			Spell *pSpell = (Spell *) Spells.GetNext( POS );
			// see if there's a player match
			for (int i=0; i<pSpell->m_RecipientNums.GetSize(); i++) {
				DWORD iPlayerNum = pSpell->m_RecipientNums[i];
				Player *pPlayerFound = FindPlayer( iPlayerNum );
				if (this == pPlayerFound) {
					pSpell->ModifyPlayer( this );
				}
			}
		}

	}
	

	// get contributions from all armour and Weapons
	int iSpeedModifier = 0;
	int iDamageAbsorption = m_iBaseDamageAbsorption;
	POSITION pos = Using.GetHeadPosition();
	while (pos != NULL) {
		Object *pObject = (Object *) Using.GetNext( pos );

		// first get its magic abilities
		pObject->ModifyPlayerMagic( this );

		// now for the more mundane stuff
		if (pObject->Type() != USEABLE) continue;
		Useable *pUseable = (Useable *) pObject;
		if (pUseable->UType() == WEAPON) {
			Weapon *pWeapon = (Weapon *) pUseable;
			iSpeedModifier += (100 - pWeapon->m_iSpeed) / 2;
		} else if (pUseable->UType() == ARMOUR) {
			Armour *pArmour = (Armour *) pUseable;
			iSpeedModifier += (100 - pArmour->m_iSpeed) / 2;
			iDamageAbsorption += pArmour->m_iDamageAbsorption;
		}
		
		// now let it slap on damage modifiers
		pUseable->PlayerEquip( this );
	}
	// add in magic damage absorption
	iDamageAbsorption += m_pMagicProp->m_iDamageAbs;

	m_iStrengthTemp = m_iStrength + m_pMagicProp->m_iStr;
	if (m_iStrengthTemp < 1) m_iStrengthTemp = 1;
	if (m_iStrengthTemp > 100) m_iStrengthTemp = 100;
	m_iIntelligenceTemp = m_iIntelligence + m_pMagicProp->m_iInt;
	if (m_iIntelligenceTemp < 1) m_iIntelligenceTemp = 1;
	if (m_iIntelligenceTemp > 100) m_iIntelligenceTemp = 100;
	m_iDexterityTemp = m_iDexterity + m_pMagicProp->m_iDex;
	if (m_iDexterityTemp < 1) m_iDexterityTemp = 1;
	if (m_iDexterityTemp > 100) m_iDexterityTemp = 100;

	// do modifiers for magic
	if (m_pMagicProp->m_iHaste > 0) {
		m_iCurrentSpeed = m_iCurrentSpeed * (100 + m_pMagicProp->m_iHaste) / 100;
	}
	if (m_pMagicProp->m_iHaste < 0) {
		m_iCurrentSpeed = m_iCurrentSpeed * 100 / (100 - m_pMagicProp->m_iHaste);
	}

	move_time = 5000 / m_iCurrentSpeed;
	attack_time = 70000 / m_iCurrentSpeed;

	m_fDamageAbsorbed = (float) ( (double) iDamageAbsorption * 0.01 ) ;
	if (m_fDamageAbsorbed > 1.0) m_fDamageAbsorbed = 1.0;
	//m_iDexterityTemp = m_iDexterity - iSpeedModifier;

} 
 
int Player::DeliverAttack(Player *defender, Weapon *pWeapon) {

	// lose some alertness
	UseAlertness( 0.1, ALERT_COMBAT );

	//**************************************************************
	//  Missile Attack from Player
	//**************************************************************

	if ( pWeapon->WType()==MISSILE && defender!= NULL) { // hit with missile
		/*
		int iHitProb = 5; // 5% base probability
		iHitProb += pWeapon->ChanceToHit( this, defender, GetMainFrame()->m_iMindSense );
			
		if (rand()%100 > iHitProb) { 
			// missed 
			return 0; 
		} 
   
		// now figure out damage
		defender->event_queue->Delay( (unsigned long) (((defender->move_time * pWeapon->m_iStun) / 100) * 0.5) );
		int iDamage = pWeapon->DamageIfHit( this, defender );

		double fDamage = (double) iDamage / (double) defender->m_iHPTot;

		ReceiveExperience( 0.01 * fDamage * defender->m_dExpTot * defender->m_dExpKludge, 
			Player::LONG_RANGE);
		defender->Hit( iDamage, pWeapon->m_iDamageType ); 
		return 1;
		*/

	} 
	
	//**************************************************************
	//  Missile Attack from Object
	//**************************************************************


	else if ( pWeapon->WType()==MISSILE && defender== NULL) { 
		// hit with missile fired from machine
		int iHitProb  = 5;
		iHitProb += pWeapon->ChanceToHit( this, defender, GetMainFrame()->m_iMindSense );
			
		if (rand()%100 > iHitProb) { 
			// missed 
			return 0; 
		} 
   
		// now figure out damage
		defender->event_queue->Delay( (unsigned long) (((defender->move_time * pWeapon->m_iStun) / 100) * 0.5) );
		int iDamage = pWeapon->DamageIfHit( this, defender );

		defender->Hit( iDamage, pWeapon->m_iDamageType, pWeapon ); 
		return 1;

	}

	//**************************************************************
	//  Short-Range Attack from Player
	//**************************************************************

	// first, see if attacker hits
	if(living < 1) return 0;

	// make sure there's no obstructions
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	MapMaster *pMapMaster = (MapMaster *) GetMapMaster();
	CPoint ptTarget = defender->pos;
	if (ptTarget.x - pos.x >= pMapMaster->halfworldx) ptTarget.x -= pMapMaster->worldx;
	if (ptTarget.y - pos.y >= pMapMaster->halfworldy) ptTarget.y -= pMapMaster->worldy;
	if (ptTarget.x - pos.x < -pMapMaster->halfworldx) ptTarget.x += pMapMaster->worldx;
	if (ptTarget.y - pos.y < -pMapMaster->halfworldy) ptTarget.y += pMapMaster->worldy;

	Line line( pos, ptTarget );
	int empty_space = 1, iDone = 0;
	CObList Ignore;  Ignore.AddHead( this );  //Ignore.AddHead( attacker );
	while (!line.Done() && !iDone) {
		CPoint point = line.Iterate();
		CPoint3D p3D(point.x, point.y, 0);
		ObjectHolder *pCollide = NULL;
		if ( pCollide = pMainFrame->map_master->GetCollisionPartner( this, p3D, Ignore, 1 | WATER_OBJECT ) )  {
			iDone = 1; // reached something
			if (pCollide->ob != defender) empty_space = 0; // its not the defender
		}
	}
	if (!empty_space) {
		return 0;
	}

	int iHitProb = 0; 
	switch( attack_goal ) {
		case KILL: {
			iHitProb += pWeapon->ChanceToHit( this, defender, GetMainFrame()->m_iMindSense );
			break;
				   }
		case CAPTURE: {
			/*
			iHitProb += ( 95 ) * ( m_iExperienceShortRange ) /
			    max( 1 , ( m_iExperienceShortRange + 5 * defender->m_iExperienceShortRange ) );
				*/
			app_assert( FALSE );
			break;
					  }
	}


	if (rand()%100 > iHitProb) { 
		// missed 
		return 0; 
	} 
   

	// now figure out damage
	switch( attack_goal ) {
		case KILL: 
			defender->event_queue->Delay( (unsigned long) (((defender->move_time * pWeapon->m_iStun) / 100) * 0.5) );
			break;
		case CAPTURE:
			if ( drand() > 0.5 ) {
				prisoner = this;
				defender->incapacitated = 1;
			} 
			break;
	}
	//int iDamage = int( max(TwoWayGauss(base, spread) , 0.0) );
	int iDamage = pWeapon->DamageIfHit( this, defender );
	double dDamage = (double) iDamage / (double) defender->m_iHPTot;

	ReceiveExperience( 0.01 * dDamage * defender->m_dExpTot * defender->m_dExpKludge, 
		Player::SHORT_RANGE );
	int iDamMagic = m_pMagicProp->m_iShockDamage + m_pMagicProp->m_iFireDamage + m_pMagicProp->m_iColdDamage;
	if (!iDamMagic) {
		defender->Hit( iDamage, pWeapon->m_iDamageType, pWeapon );
	} else if (iDamMagic < 100) {
		defender->Hit( iDamage * ( 100 - iDamMagic) / 100, pWeapon->m_iDamageType, pWeapon );
		if (m_pMagicProp->m_iShockDamage)  // extra shock damage
			defender->Hit( iDamage * m_pMagicProp->m_iShockDamage / 100, AIR_HIT, pWeapon );
		if (m_pMagicProp->m_iFireDamage) // extra fire damage
			defender->Hit( iDamage * m_pMagicProp->m_iFireDamage / 100, FIRE_HIT, pWeapon );
		if (m_pMagicProp->m_iColdDamage) // extra fire damage
			defender->Hit( iDamage * m_pMagicProp->m_iColdDamage / 100, WATER_HIT, pWeapon );
	} else {
		if (m_pMagicProp->m_iShockDamage)  // extra shock damage
			defender->Hit( iDamage * m_pMagicProp->m_iShockDamage / iDamMagic, AIR_HIT, pWeapon );
		if (m_pMagicProp->m_iFireDamage) // extra fire damage
			defender->Hit( iDamage * m_pMagicProp->m_iFireDamage / iDamMagic, FIRE_HIT, pWeapon );
		if (m_pMagicProp->m_iColdDamage) // extra fire damage
			defender->Hit( iDamage * m_pMagicProp->m_iColdDamage / iDamMagic, WATER_HIT, pWeapon );
	}

	return 1;
}


   
int Player::CastAttack(unsigned long true_time, Player *pDefender, Weapon *pWeapon) { 
	int ret = 1;
	if (!pDefender) return 0;
	else if (incapacitated || pDefender->incapacitated) return 0;
	else if (pDefender->m_iHPRem < 1) return 0;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	int iImageType = PlayerImages::ATTACK1;
	PlayerImages *pPI = GetPlayerImages();

	if (pWeapon->Range() == Weapon::LONG_RANGE) {
		LRWeapon *lrw = (LRWeapon *) pWeapon;

		// make sure there's no obstructions
		MapMaster *pMapMaster = (MapMaster *) GetMapMaster();
		CPoint ptTarget = defender->pos;
		if (ptTarget.x - pos.x >= pMapMaster->halfworldx) ptTarget.x -= pMapMaster->worldx;
		if (ptTarget.y - pos.y >= pMapMaster->halfworldy) ptTarget.y -= pMapMaster->worldy;
		if (ptTarget.x - pos.x < -pMapMaster->halfworldx) ptTarget.x += pMapMaster->worldx;
		if (ptTarget.y - pos.y < -pMapMaster->halfworldy) ptTarget.y += pMapMaster->worldy;
		Line line( pos, ptTarget );
		int empty_space = 1, iDone = 0;
		CObList Ignore;  Ignore.AddHead( this );  //Ignore.AddHead( defender );
		while (!line.Done() && !iDone) {
			CPoint point = line.Iterate();
			CPoint3D p3D(point.x, point.y, 0);
			ObjectHolder *pCollide = NULL;
			if ( pCollide = pMainFrame->map_master->GetCollisionPartner( this, p3D, Ignore, 1 | WATER_OBJECT ) )  {
				iDone = 1; // reached something
				if (pCollide->ob != defender) empty_space = 0; // its not the defender
			}
		}
		if (!empty_space) return 0;

		AttackSound( pWeapon );

		// put ObjectHolder in map for drawing
		Missile *pMissile = lrw->CreateMissile( this );
		ObjectHolder *pOH = new ObjectHolder( pos, pMissile );
		CObList Ignore2;

		// put FiredMissile in AllGroups for updating position
		FiredMissile *pFired = new FiredMissile( pMissile, m_iPlayerNum, pDefender->m_iPlayerNum, 
			pos, pDefender->pos, true_time, 10, pOH );
		pMainFrame->DoObjects.AddHead( pFired );
		pMainFrame->map_master->Insert( pOH->pos, pOH, Ignore2 );
		
		// change image to fire
		// make sound
		//FireMissile();

		if (pPI != NULL) {
			if (pPI->m_iNumActions[PlayerImages::ATTACK2] > 0) iImageType = PlayerImages::ATTACK2;
		} 
		
	} else { // short-range

 		// make sure they're close enough
		int iDistSqr = pMainFrame->map_master->sqrdist_visual( pDefender->pos, pos ) ;
		iDistSqr -= (m_iRadius * m_iRadius + pDefender->m_iRadius * pDefender->m_iRadius) * 2;
		if (iDistSqr > SHORT_RANGE_DIST) return 0;

		if (pDefender->Type() != PLAYER) return 0; 
		if (pDefender->living > 0) {
			if (!event_queue->Add(
				ObjectEvent::RECEIVE_ATTACK, true_time+int(attack_time), pDefender, pWeapon )) {
				char msg[80];
				sprintf(msg, "%s (%d) attacking %s (%d)", GetSpecialName(), m_iHPRem, 
					pDefender->GetSpecialName(), pDefender->m_iHPRem );
				AfxMessageBox( msg );
			}
		}
		image->whichx = 1;
		//PlaySound( AttackSound() );
		AttackSound( pWeapon );
	}
	
	// calculate time for image changes
	int iDirection = iGetDirection( pos, defender->pos );
	SetDirection( iDirection );

	if (pPI != NULL) {
		pPI->SetImageAction( this, iImageType, true_time, attack_time );
	} else { // old style
		event_queue->Add( ObjectEvent::NONE, true_time+int(attack_time) );
	}

	// become less alert
	UseAlertness( 0.1, ALERT_COMBAT );

	return ret;
} 

#define COMBAT_DEBUG
// remaster: Homeland.ini Difficulty (0 easy, 1 normal, 2 hard) weighs every blow, spell and
// poison: on the party's people 60, 100 or 140 percent, on everyone else 125, 100 or 90.
static int DifficultyDamage( Player *pPlayer, int iDamage )
{
	static int s_iLevel = -1;
	if (s_iLevel < 0) s_iLevel = max( 0, min( 2, GetSetting( "Difficulty" ) ) );
	if (s_iLevel == 1 || iDamage <= 0) return iDamage;
	static const int s_iOnParty[3] = { 60, 100, 140 }, s_iOnOthers[3] = { 125, 100, 90 };
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	const bool bParty = pMainFrame != NULL && pMainFrame->GetPlayerNum( pPlayer ) != -1;
	return max( 1, iDamage * (bParty ? s_iOnParty[s_iLevel] : s_iOnOthers[s_iLevel]) / 100 );
}

void Player::Hit(int iDamage, int iHitType, Weapon *pWeapon, int iFamiliar ) { 
	if (living < 1) return;
	if (iDamage == 0) return;
	if (!iFamiliar) iDamage = DifficultyDamage( this, iDamage );  // a share passed on is weighed already

	if (iHitType == RANDOM_HIT) {
		iHitType = ::rand() % RANDOM_HIT; // sets type of hit
	}
	if (iHitType == FIRE_HIT && m_pMagicProp->m_iFireProt ){
		int iPFF = m_pMagicProp->m_iFireProt;
		if (iPFF > 100) iPFF = 100;
		iDamage = iDamage * (100 - iPFF) / 100;  
	};

	if (iHitType == AIR_HIT && m_pMagicProp->m_iGrounded ){
		int iG = m_pMagicProp->m_iGrounded;
		if (iG > 100) iG = 100;
		iDamage = iDamage * (100 - iG) / 100;  
	};

	if (iHitType == WATER_HIT && m_pMagicProp->m_iColdProt ){
		int iC = m_pMagicProp->m_iColdProt;
		if (iC > 100) iC = 100;
		iDamage = iDamage * (100 - iC) / 100;  
	};

	if (iHitType == POISON_HIT) {
		int iProt = 50 + m_pMagicProp->m_iPoison / 2;
		if (::rand()%100 < iProt) { // poisoned
			m_iPoison+=iDamage;
			if (m_iPoison > 100) m_iPoison = 100;
			FightingInfo();
		}
	}
	
	if (iHitType == LIFE_FORCE_HIT) {
		if (::rand()%4 == 0) {
			int iLevel = (int) GetLevel();
			if (iLevel > 1) SetLevel( iLevel - 1 );
		}
	}

#ifdef COMBAT_DEBUG
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->m_iInvulnerable && pMainFrame->GetPlayerNum(this) != -1) return;
	if (m_iInvulnerable) return;
#endif

	int change = min( iDamage, m_iHPRem); 
	if (!iFamiliar && m_Familiars.GetCount() ) { // possibly distribute damage
		int iHPTot = m_iHPRem;
		POSITION POS = m_Familiars.GetHeadPosition();
		while (POS != NULL) {
			Player *pPlayer = FindPlayer( m_Familiars.GetNext( POS ) );
			if (pPlayer != NULL) iHPTot += pPlayer->m_iHPRem;
		}
		POS = m_Familiars.GetHeadPosition();
		int delchange = 0;
		while (POS != NULL) {
			Player *pPlayer = FindPlayer( m_Familiars.GetNext( POS ) );
			int locchange = (change * pPlayer->m_iHPRem) / iHPTot;
			delchange += locchange;
			pPlayer->Hit( locchange, NON_MAGIC, pWeapon, 1 );
		}
		change -= delchange;
	}

	m_iHPRem = m_iHPRem - change;
	if (Parent != NULL) Parent->PassBack(change);
	/*
	if (m_stats != NULL) { // update player status
		m_stats->Update();
	}
	*/
	if (m_iHPRem == 0 && Revive::SaveFromDeath( this )) return;  // remaster: the Revive spell
	if (m_iHPRem == 0) Dead(); 
	//PlaySound( HitSound() );
	HitSound();

	// for images
	PlayerImages *pPI = GetPlayerImages();
	if (pPI != NULL && pPI->m_iNumActions[PlayerImages::WOUNDED] > 0) {
		m_iWounded = ::rand() % pPI->m_iNumActions[PlayerImages::WOUNDED];
		m_iWoundedTimeCnt = 0;
	}
} 

int Player::Dead() { 
	// convert bag type
	m_pBag->m_iBagType = CBag::DEAD;
	m_pBag->SetMaxSize( 1000 ); // can have all items go Items bag

	// go thru and remove from defender's list 
	while (!m_Defenders.IsEmpty()) {
		Player *pPlayer = (Player *) m_Defenders.RemoveHead();
		pPlayer->event_queue->ClearAll( ObjectEvent::RECEIVE_ATTACK, this );
		pPlayer->event_queue->ClearAll( ObjectEvent::CAST_ATTACK, this );
		event_queue->ClearAll( ObjectEvent::RECEIVE_ATTACK, pPlayer );
		event_queue->ClearAll( ObjectEvent::CAST_ATTACK, pPlayer );
		POSITION POS = pPlayer->m_Defenders.Find( this );
		if (POS != NULL) pPlayer->m_Defenders.RemoveAt( POS );

		// if he's attacking this guy, reset him to no defender
		if (pPlayer->defender == this) pPlayer->defender = NULL;
	}
	defender = NULL;

	// kill spells cast by and cast on this player
	KillSpellCastBy( Spell::ALL );
	KillSpellCastOn( Spell::ALL );

	if (!control_player) {
		// put Using in Items list
		POSITION POS = Using.GetHeadPosition(), POS2;
		while (POS != NULL) {
			Object *pObject = (Object *) Using.GetAt( POS );
			if (RemoveUseable( pObject )) 
				AddItem( pObject );
			POS = Using.GetHeadPosition();
		}

		// clear out can ever use
		POS = CanEverUse.GetHeadPosition();
		while ((POS2=POS) != NULL) {
			Object *pObj = (Object *) CanEverUse.GetNext( POS );
			int iMark = 1;
			if (pObj->Type() == USEABLE) {
				Useable *u = (Useable *) pObj;
				if (u->UType() == WEAPON) {
					Weapon *w = (Weapon *) u;
					if (w->WType() == IW1) iMark = 0;
				} else if (u->UType() == ARMOUR) {
					 Armour *a = (Armour *) u;
					 if (a->AType() == Armour::IA1) iMark = 0;
				}
			}
			if (iMark) CanEverUse.RemoveAt( POS2 );
		}
	}


	// remaster: only the numbers the pool gave out (-1 to -1000) go back to it; the Depths number
	// their monsters below (RemasterDepths.cpp), and a guardian falling there is noted
	if (m_bRandomEncounter && m_iPlayerNum >= -1000 && m_iPlayerNum <= -1) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		pMainFrame->m_pRandomPlayerNums->Reinsert( m_iPlayerNum );
	}
	extern void RemasterDepthsDied( Player * );
	RemasterDepthsDied( this );

	//PlaySound( DieSound() );
	DieSound();
	living=0;
	moveable = 1;
	m_iHPRem = 0;

	// see if player speaks when it dies
	if (m_szDeathNodeName != CString("HELLO")) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (pMainFrame->traveller != NULL) {
			MessageNodeName = m_szDeathNodeName;
			CTalkWnd *pTalk = new CTalkWnd( pMainFrame->traveller, this, pMainFrame );
		}
	}

	// clear out all events
	event_queue->ClearAll( );

	// calculate time for image changes
	PlayerImages *pPI = GetPlayerImages();
	if (pPI != NULL) {
		pPI->SetImageAction( this, PlayerImages::DEAD, 0, 0 );
	} else { // old style
		event_queue->Add( ObjectEvent::CHANGE_IMAGE, 0 );
	}

	if (m_iSignalKey > 0) Signal( m_iSignalKey, m_iSignalVal, this );

	return living; 
}

int Player::Activate( int iActivate ) { 
	m_iInactive = !iActivate;

	if (m_iInactive) {
		// go thru and remove from defender's list 
		while (!m_Defenders.IsEmpty()) {
			Player *pPlayer = (Player *) m_Defenders.RemoveHead();
			POSITION POS = pPlayer->m_Defenders.Find( this );
			if (POS != NULL) pPlayer->m_Defenders.RemoveAt( POS );

			// if he's attacking this guy, reset him to no defender
			if (pPlayer->defender == this) pPlayer->defender = NULL;
		}

		// kill spells cast by and cast on this player
		KillSpellCastBy( Spell::ALL );
		KillSpellCastOn( Spell::ALL );
	}

	if (!m_iInactive && m_iPlayerNum == 3010) {
		BraccusActivated( this ); // see Story.cpp
	}

	return !m_iInactive;
}

void Player::FireMissile() {
}

int Player::ShortRangeAttack(unsigned long true_time, MapMaster *map_master) {
	if (defender == NULL) return 0;

	CPoint ptOffset = map_master->Offset( pos, defender->pos );
	long int iDistSqr = ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y;
	Player *pDef = (Player *) defender;
	iDistSqr -= (m_iRadius * m_iRadius + pDef->m_iRadius * pDef->m_iRadius) * 2;

	int iMoveFast = 0;
	if (iDistSqr > SHORT_RANGE_DIST) { // move closer
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		// no movement if holding position
		if (pMainFrame->m_iHoldFormation && pMainFrame->GetPlayerNum( this ) != -1) return 1;

		// speed it up
		if (m_iChasing > 0) {
			SpeedUp();
		}
		SetPath( defender->pos, map_master, true_time, iMoveFast, defender, 1 | WATER_OBJECT );
	} else { // try to strike
		// check if path is clear
		MapMaster *pMapMaster = (MapMaster *) GetMapMaster();
		CPoint ptTarget = defender->pos;
		if (ptTarget.x - pos.x >= pMapMaster->halfworldx) ptTarget.x -= pMapMaster->worldx;
		if (ptTarget.y - pos.y >= pMapMaster->halfworldy) ptTarget.y -= pMapMaster->worldy;
		if (ptTarget.x - pos.x < -pMapMaster->halfworldx) ptTarget.x += pMapMaster->worldx;
		if (ptTarget.y - pos.y < -pMapMaster->halfworldy) ptTarget.y += pMapMaster->worldy;

		Line line( pos, ptTarget );
		int empty_space = 1, iDone = 0;
		CObList Ignore;  Ignore.AddHead( this );  //Ignore.AddHead( defender );
		while (!line.Done() && !iDone) {
			CPoint point = line.Iterate();
			CPoint3D p3D(point.x, point.y, 0);
			ObjectHolder *pCollide = NULL;
			if ( pCollide = map_master->GetCollisionPartner( this, p3D, Ignore, 1 | WATER_OBJECT ) )  {
				iDone = 1; // reached something
				if (pCollide->ob != defender) empty_space = 0; // its not the defender
			}
		}

		if (empty_space) event_queue->Add( ObjectEvent::CAST_ATTACK, true_time, (Player *) defender, m_pShortRange );
		else {
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			// no movement if holding position
			if (pMainFrame->m_iHoldFormation && pMainFrame->GetPlayerNum( this ) != -1) return 1;

			SetPath( defender->pos, map_master, true_time, iMoveFast, defender, 1 );
		}
	}
	return 1;
}

int Player::LongRangeAttack(unsigned long true_time, MapMaster *map_master) {
	if (defender == NULL) return 0;
	//CPoint ptOffset = map_master->Offset( pos, defender->pos );
	//long int iDistSqr = ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y;

	int iMoveFast = 0;
	// check that path is clear
	MapMaster *pMapMaster = (MapMaster *) GetMapMaster();
	CPoint ptTarget = defender->pos;
	if (ptTarget.x - pos.x >= pMapMaster->halfworldx) ptTarget.x -= pMapMaster->worldx;
	if (ptTarget.y - pos.y >= pMapMaster->halfworldy) ptTarget.y -= pMapMaster->worldy;
	if (ptTarget.x - pos.x < -pMapMaster->halfworldx) ptTarget.x += pMapMaster->worldx;
	if (ptTarget.y - pos.y < -pMapMaster->halfworldy) ptTarget.y += pMapMaster->worldy;

	Line line( pos, ptTarget );
	int empty_space = 1, iDone = 0;
	CObList Ignore;  Ignore.AddHead( this );  //Ignore.AddHead( defender );
	Missile *m1 = new Missile();
	while ( !line.Done() ) {
		CPoint point = line.Iterate();
		CPoint3D p3D(point.x, point.y, 0);
		ObjectHolder *pCollide = NULL;
		if ( pCollide = map_master->GetCollisionPartner( m1, p3D, Ignore, 1 | WATER_OBJECT ) )  {
			if (pCollide->ob != defender) empty_space = 0; // its not the defender
            break;
        }
	}
delete m1;
	if (empty_space) event_queue->Add( ObjectEvent::CAST_ATTACK, true_time, (Player *) defender, m_pLongRange );
	else {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		// no movement if holding position
		if (pMainFrame->m_iHoldFormation && pMainFrame->GetPlayerNum( this ) != -1) return 1;
// mojo TODO get better angle rather than charging if in defensive mode
		SetPath( defender->pos, map_master, true_time, iMoveFast, defender, 1 | WATER_OBJECT );
	}

	return 1;
}

