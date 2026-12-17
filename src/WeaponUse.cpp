#include "stdafx.h"
#include "Homeland.h"

#include "Globals.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "object.h"
#include "bitmap.h"

#include "manip.h"
#include "useable.h"
#include "weapon.h"
#include <math.h>
#include "Group.h"
#include "Player.h"
#include "Map.h"
#include "Line.h"
#include "CombatDefs.h"
#include "MagicProperties.h"

int Weapon::ChanceToHit( Player *pAtt, Player *pDef, int iMindSense ) {
	float fRangeSkillAtt, fRangeSkillDef;
	if (Range() == SHORT_RANGE) {
		fRangeSkillAtt = (float) pAtt->m_dLevelSR;
		fRangeSkillDef = (float) pDef->m_dLevelSR;
	} else {
		if (pAtt!=NULL) fRangeSkillAtt = (float) pAtt->m_dLevelLR;
		else fRangeSkillAtt = 2.0;
		fRangeSkillDef = (float) pDef->m_dLevelLR;
	}

	float fAttDex = ( pAtt != NULL) ? (float) pAtt->m_iDexterityTemp : (float) 50 ;
	float fDefDex = (float) pDef->m_iDexterityTemp;

	// modify for combat method
	if (pAtt != NULL) fAttDex += 10.0f * ( (float) pAtt->m_iCombatMethod - 1.0f );
	fDefDex -= 10.0f * ( (float) pDef->m_iCombatMethod - 1.0f );

	float fChance = (fRangeSkillAtt - fRangeSkillDef) * (float) 1.2 + (fAttDex - fDefDex) * (float) 0.05;
	//float fDenom = fNumer + fRangeSkillDef + (float) pDef->m_iDexterityTemp;
	//int iChance = (int) ( fNumer * (float) 100.0 / fDenom ) ;
	int iChance = (int) ( 50.0 + 10.0 * fChance );
	if (pDef->m_pMagicProp->m_iInvisible && !iMindSense) iChance -= 30;
	if (pAtt!=NULL && pAtt->m_pMagicProp->m_iInvisible && !iMindSense) iChance += 30;
	if (pDef->m_pMagicProp->m_iConfused) iChance += 20;
	if (pAtt!=NULL && pAtt->m_pMagicProp->m_iConfused) iChance -= 20;
	if (pDef->m_pMagicProp->m_iEthereal) iChance -= 40;  // remaster: the Etherealize spell

	if (pDef->m_pMagicProp->m_iHaste < 0) iChance += 2000 / (-pDef->m_pMagicProp->m_iHaste);
	else if (pDef->m_pMagicProp->m_iHaste > 0) iChance -= 2000 / (pDef->m_pMagicProp->m_iHaste);
	if (pAtt!=NULL && pAtt->m_pMagicProp->m_iHaste < 0) iChance -= 2000 / (-pAtt->m_pMagicProp->m_iHaste);
	else if (pAtt!=NULL && pAtt->m_pMagicProp->m_iHaste > 0) iChance += 2000 / (pAtt->m_pMagicProp->m_iHaste);

	// add in bonus to hit
	iChance += m_iToHit;

	if (iChance > 95) iChance = 95;
	if (iChance < 5) iChance = 5;
	return iChance;
};

int Weapon::DamageIfHit( Player *pAtt, Player *pDef, int iEval ) {
	double dDam = (double) m_iDamBase;
	if (Range() == SHORT_RANGE && pAtt != NULL) 
		dDam += (double) (pAtt->m_iStrengthTemp - 50.0) * 0.05;

	// modify for combat method
	if (pAtt != NULL) dDam *= ( 0.5 + 0.5 * pAtt->m_iCombatMethod );
	if (pDef != NULL) dDam *= ( 0.5 + 0.5 * pDef->m_iCombatMethod );

	if (iEval) {
		dDam += (((double) m_iDamRange) * 0.5);
		if (pDef != NULL) dDam *= ( 1.0 - (double) pDef->m_fDamageAbsorbed );
		return (int) dDam;
	}
	else if (m_iDamRange != 0) {
		dDam += (double) (rand() % m_iDamRange);
		if (pDef != NULL) dDam *= ( 1.0 - (double) pDef->m_fDamageAbsorbed );
		return (int) dDam;
	}
	else return (int) dDam;
};


int DemonSlayer::ChanceToHit( Player *pAtt, Player *pDef, int iMindSense ) {
	if (pDef == NULL || 
		(pDef->PType() != FIRE_SISTER &&
		pDef->PType() != GUARDIAN &&
		pDef->PType() != MASKIM) ) 
		return Weapon::ChanceToHit( pAtt, pDef, iMindSense );

	int iChance = Weapon::ChanceToHit( pAtt, pDef, iMindSense ) + 20;

	if (iChance > 95) iChance = 95;
	if (iChance < 5) iChance = 5;
	return iChance;
};

int DemonSlayer::DamageIfHit( Player *pAtt, Player *pDef, int iEval ) {
	if (pDef == NULL || 
		(pDef->PType() != FIRE_SISTER &&
		pDef->PType() != GUARDIAN &&
		pDef->PType() != MASKIM) ) 
		return Weapon::DamageIfHit( pAtt, pDef, iEval );

	return Weapon::DamageIfHit( pAtt, pDef, iEval ) + 15 + ::rand()%10;
};


Player *EvaluateUsePref( Player *pUser, const UINT &iWhom, Weapon *pWeap, BOOL &bPathClear ) {
	Player *pChosen = NULL;
	if (pUser->m_iCombatMode == RANDOM) {
		// just pick one
		// first count the total number of options
		int iCnt = 0;
		POSITION pos = pUser->m_Defenders.GetHeadPosition();
		while ( pos != NULL) {
			Member *mem = (Member *) pUser->m_Defenders.GetNext( pos );
			if (mem->Type() == PLAYER) {
				Player *pDef = (Player *) mem;
				if (pDef->living < 1) continue;
				if (iWhom==2 || pDef->m_iCombatPref == iWhom) iCnt++;
			}
		}

		// now pull out the selected one
		int iWhich = rand() % iCnt;
		iCnt = 0;
		pos = pUser->m_Defenders.GetHeadPosition();
		while ( pos != NULL) {
			Member *mem = (Member *) pUser->m_Defenders.GetNext( pos );
			if (mem->Type() == PLAYER) {
				Player *pDef = (Player *) mem;
				if (pDef->living < 1) continue;
				if (iWhom!=2 && pDef->m_iCombatPref != iWhom) continue;
				if (iCnt == iWhich) {
					pChosen = pDef;
					pos = NULL;
				}
				else iCnt++;
			}
		}

				
	} else {
		int iMeasure;
		// initialize iMeasure
		switch (pUser->m_iCombatMode) {
		case WEAKEST: 
			iMeasure = 100000;
			break;
		case STRONGEST:
			iMeasure = 0;
			break;
		case NEAREST:
			iMeasure = 1000000;
			break;
		default:
			app_assert( FALSE );
		}

		POSITION pos = pUser->m_Defenders.GetHeadPosition();
		while ( pos != NULL) {
			Member *mem = (Member *) pUser->m_Defenders.GetNext( pos );
			if (mem->Type() == PLAYER) {
				Player *pDef = (Player *) mem;
				if (pDef->living < 1) continue;
				if (iWhom!=2 && pDef->m_iCombatPref != iWhom) continue;

				// check distance
				int iDistance = (int) sqrt( (float) GetMapMaster()->sqrdist( pUser->pos, pDef->pos ) );
				if (iDistance > 400) bPathClear = FALSE;
				else {
					// check path
					MapMaster *pMapMaster = (MapMaster *) GetMapMaster();
					CPoint ptTarget = pDef->pos;
					if (ptTarget.x - pUser->pos.x >= pMapMaster->halfworldx) ptTarget.x -= pMapMaster->worldx;
					if (ptTarget.y - pUser->pos.y >= pMapMaster->halfworldy) ptTarget.y -= pMapMaster->worldy;
					if (ptTarget.x - pUser->pos.x < -pMapMaster->halfworldx) ptTarget.x += pMapMaster->worldx;
					if (ptTarget.y - pUser->pos.y < -pMapMaster->halfworldy) ptTarget.y += pMapMaster->worldy;

					Line line( pUser->pos, ptTarget  );
					while (!line.Done()) {
						CPoint point = line.Iterate();
						CPoint3D p3D(point.x, point.y, 0);
						CObList Ignore;  Ignore.AddHead( pUser );  Ignore.AddHead( pDef );
						if ( GetMapMaster()->GetCollisionPartner( pWeap, p3D, Ignore) != NULL ) { 
							bPathClear = FALSE;
							break;
						}
					}
				}

				switch (pUser->m_iCombatMode) {
				case WEAKEST: 
					if (pDef->m_iHPRem < iMeasure) {
						if (pWeap->Range() == Weapon::SHORT_RANGE ) {
							iMeasure = pDef->m_iHPRem;
							pChosen = pDef;
						} else {
							//if (bPathClear) {
								iMeasure = pDef->m_iHPRem;
								pChosen = pDef;
							//}
						}
					}
					break;
				case STRONGEST:
					if (pDef->m_iHPRem > iMeasure) {
						if (pWeap->Range() == Weapon::SHORT_RANGE ) {
							iMeasure = pDef->m_iHPRem;
							pChosen = pDef;
						} else {
							//if (bPathClear) {
								iMeasure = pDef->m_iHPRem;
								pChosen = pDef;
							//}
						}
					}
					break;
				case NEAREST: {
					if (iDistance < iMeasure) {
						if (pWeap->Range() == Weapon::SHORT_RANGE ) {
							iMeasure = iDistance;
							pChosen = pDef;
						} else {
							//if (bPathClear) {
								iMeasure = iDistance;
								pChosen = pDef;
							//}
						}
					}
					break;
							  }
				default:
					app_assert( FALSE );
				}
			}
		}
	}
	return pChosen;

}

int Weapon::EvaluateUse( Player *pUser ) {
	return 1;
	/*
	if (pUser->m_iCombatPref == EVADE_ATTACK && Range() == SHORT_RANGE) return 1;
	if (pUser->m_iCombatPref == CLOSE_ATTACK && Range() == LONG_RANGE) return 1;
	BOOL bPathClear = TRUE;


	Player *pChosen = NULL;

	// lets first try to find a target out of those whom you prefer to attack
	UINT iWhom = pUser->m_iCombatWhom;
	pChosen = EvaluateUsePref( pUser, iWhom, this, bPathClear );
	if (pChosen == NULL && iWhom < 2) {  // didn't find one, lets look in those we don't prefer
		pChosen = EvaluateUsePref( pUser, !iWhom, this, bPathClear );
	}


	Player *pDef = pChosen;
	if (pDef == NULL) {
		// try just picking the first one
		POSITION pos = pUser->m_Defenders.GetHeadPosition();
		while ( pos != NULL) {
			Member *mem = (Member *) pUser->m_Defenders.GetNext( pos );
			if (mem->Type() == PLAYER) {
				Player *pCheck = (Player *) mem;
				if (pCheck->living < 1) continue;
				pDef = pCheck;
			}
		}
	}
	if (pDef == NULL) return 1;
	int iChance = ChanceToHit( pUser, pDef, 1 );
	int iDamage = DamageIfHit( pUser, pDef, 1 );
	int iDistance;

	// See if Player info is already in list
	CObList &PCI = pUser->m_CombatPlayerInfo;
	POSITION pos = PCI.GetHeadPosition();
	POSITION pos2 = pos;
	int done = 0;
	if (pos==NULL) done = 2;
	while (!done) {
		PlayerCombatInfo *pPCI = (PlayerCombatInfo *) PCI.GetNext( pos );
		if (pPCI->m_pPlayer == pDef) {
			pPCI->m_iCurrentCnt++;
			if (pPCI->m_iCurrentCnt > pPCI->m_iMaxCnt) {
				PCI.RemoveAt( pos2 );
				delete pPCI;
				done=2;						
			} else {
				iDistance = pPCI->m_iDistance;
				bPathClear = (BOOL) pPCI->m_iPathClear;
				done = 1;
			}
		}
		pos2 = pos;
		if (pos == NULL && !done) done = 2;
	}
	if (done==2) {
		// need to add it
		iDistance = (int) sqrt( (float) GetMapMaster()->sqrdist( pUser->pos, pDef->pos ) );
		PlayerCombatInfo *pPCI = new PlayerCombatInfo( pDef, iDistance, (int) bPathClear );
		pPCI->m_iCurrentCnt = 0;
		pPCI->m_iMaxCnt = 5 + rand() % 10;
		PCI.AddHead( pPCI );
	}


	InputInfo *pInputInfo = new SinglePlayerAttackInfo( 
		(float) pDef->m_dLevelSR,
		(float) pDef->m_dLevelLR,
		(float) pDef->m_dLevelM,
		int( float(pDef->m_iHPRem) / float(pDef->m_iHPTot) * 100.0 ),
		(float) pUser->m_dLevelSR,
		(float) pUser->m_dLevelLR,
		(float) pUser->m_dLevelM,
		int( float(pUser->m_iHPRem) / float(pUser->m_iHPTot) * 100.0 ),
		pUser,
		pDef,
		this,
		0,
		iChance,
		int( float(iDamage) / float(pDef->m_iHPTot) * 100.0 ),
		iDistance,
		(int) bPathClear );


	NNOptions.AddHead( pInputInfo );
	return 1;
	*/
}