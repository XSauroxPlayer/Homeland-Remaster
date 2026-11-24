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
#include "globals.h"
#include "Group.h"
#include "MagicProperties.h"

int Group::IsInvisible() {
	int iInvisible = 1;

	POSITION lpos = member.GetHeadPosition();
	for (; lpos!=NULL; member.GetNext( lpos )) {
		Member *mem = (Member *) member.GetAt( lpos );
		if (mem->Type() == GROUP) {
			Group *grp = (Group *) mem;
			if (!grp->IsInvisible()) iInvisible = 0;
		}
		else if (mem->Type() == PLAYER) {
			Player *pl = (Player *) mem;
			if (!pl->m_pMagicProp->m_iInvisible) iInvisible = 0;
		}
	}
	return iInvisible;
}

int Group::CanSeeInvisible() {

	return GetMainFrame()->m_iMindSense;
}


int Group::SetHostile(const int &h, Member *to_attack) {
	CMainFrame *pMainFrame = GetMainFrame();
	if (pMainFrame->traveller != NULL) { 
		// trigger button on screen if traveller is fighting
		if (h == 0) { // shutting off hostile
			int hosh = 0; // for debug
		}
		if (pMainFrame->traveller->Parent == this) pMainFrame->Fight( h );
	}
	POSITION lpos = member.GetHeadPosition();
	for (; lpos!=NULL; member.GetNext( lpos )) {
		Member *mem = (Member *) member.GetAt( lpos );
		if (mem->Type() == GROUP) {
			Group *grp = (Group *) mem;
			grp->SetHostile( h, to_attack );
		}
		else if (mem->Type() == PLAYER) {
			Player *pPlayer = (Player *) mem;
			pPlayer->hostile = h;
			if (h == 1) pPlayer->m_iAlertedAction = Player::ATTACK;
			if ( h ) pPlayer->FightingInfo();
			if (h==0) pPlayer->defender = NULL;

			// set image to non-combat too
			if (pPlayer->living > 0) pPlayer->image->whichx = 0;

			if (h==0) {
				while (!pPlayer->m_Defenders.IsEmpty()) {
					Player *pPlayer2 = (Player *) pPlayer->m_Defenders.RemoveHead();
					POSITION POS = pPlayer2->m_Defenders.Find( pPlayer );
					if (POS != NULL) pPlayer2->m_Defenders.RemoveAt( POS );
				}
			}
		}
	}
	return 1;
}
   

enum GroupAttackType { NO_PLAN, CIRCLE };

#define PI 3.1415926

double Group::Attack(Group *pGroup) { 
   double val = 0.0;
   POSITION POS = member.GetHeadPosition();
   for (; POS!=NULL; member.GetNext( POS )) {
		Member *mem = (Member *) member.GetAt( POS );
		//message( GetSpecialName() + ":  " + member()->GetSpecialName() );

		/*
		// at strategies for groups
		if (mem->Type() == GROUP) {
			Group *gr = (Group *) mem;
			int count = gr->Count();         
			char msg[80];
			sprintf(msg, "strategy %d", strategy);
			//message( msg );
			switch (strategy) {
				case NO_PLAN: {
					break;
							  }
				case CIRCLE:{
					double size = 9.0;
					double circum = size * count;
					double rad = double(circum) / 2 / PI;
					CObList &ml = gr->member;
					double d=0.0;
					double dangle = 2.0 * PI / double( count );
					POSITION lpos2 = ml.GetHeadPosition();
					for (; lpos2!=NULL; ml.GetNext( lpos2 )) {
						Member *mem2 = (Member *) ml.GetAt( lpos2 );
						if (mem2->Type() != PLAYER) continue;
						Player *pl = (Player *) mem2;
						int x = int( rad * cos ( d * dangle ) );
						int y = int( rad * sin ( d * dangle ) );
						d += 1.0;
						if (gr->Parent==NULL) ; //message("Parent == NULL");
						else if (gr->Parent->m_pLeader==NULL) ;//message("Leader == NULL");
						else {
							pl->move->pos = gr->Parent->m_pLeader->pos + CPoint( x, y );
							pl->move->action = MOVE;
						}
					}
					break;
							}
			}
		}
		*/

		val = mem->Attack( pGroup ); 

		/*
		if (mem->Type() == PLAYER) {
			Player *pl = (Player *) mem;
			//if (pl->defender != NULL) message( String("Attacking ") +
			//   pl->defender->GetSpecialName() );
			//else message( "No defender" );
		}
		*/
	}
	return val; 
} 
 
double Group::Evaluate(Member *m) { 
	double val = 0.0; 
	POSITION lpos = member.GetHeadPosition();
	for (; lpos!=NULL; member.GetNext( lpos ) ) {
		Member *mem = (Member *) member.GetAt( lpos );
		val+=mem->Evaluate(m); 
		// could have something in here for long/short range 
	}
	return val; 
} 
 
