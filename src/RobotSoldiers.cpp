//-----------------------------------------------------------
//  program FOR Genetic algorithm Experimentation (FORGE)
//-----------------------------------------------------------
//
//      forgera.cpp     v1.00
//
//      Evolving robots
//
//-----------------------------------------------------------
//  Copyright 1995 by Scott Robert Ladd. All rights reserved.
//-----------------------------------------------------------
#include "stdafx.h"
#include "Homeland.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include <afx.h> 

#include "strstrea.h" // strstream definitions
#include "iomanip.h"  // stream manipulators
#include "randdev.h"  // uniform random deviate generator
#include "roulette.h" // RouletteWheel class
#include "float.h"    // floating-point dimensions
#include "fsm.h"      // finite state machines
#include "NPC.h"      // Non-Player Characters
#include "FSMDialog.h"

#include "object.h"
#include "Group.h"
#include "player.h"
#include "players.h"
#include "Pevent.h"
#include "MainFrm.h"
#include "Map.h"


BOOL PointPath::IsTileFree(const int &x, const int &y, const int &xprev, const int &yprev)
{
    CPoint3D point(x, y, 0);  
    
	int deltaX = abs( x - origin.x );
	int deltaY = abs( y - origin.y );
	if (deltaX > 400 || deltaY > 400) return 0;
    if (m_pMapMaster == NULL) return 1;
	CObList Ignore;  Ignore.AddHead( m_pTo );
    return m_pMapMaster->GetCollisionPartner( m_pFrom, point, Ignore ) == NULL;
}


//		SoldierMoveSet[0] = 'A';    // Attack
//		SoldierMoveSet[1] = 'E';    // Evaluate
//		SoldierMoveSet[2] = 'M';    // Move Toward
 
//		SoldierViewSet[0] = 'S';    // stuck
//		SoldierViewSet[1] = 'I';    // in-range
//		SoldierViewSet[2] = 'O';    // out-of-range 
//		SoldierViewSet[3] = 'H';    // hit
char Player::Interpret( char &move, const UINT &time ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	Soldier *pSoldier = (Soldier *) pNPCWrapper;
	if (move == 'A') {
		event_queue->Add( CAST_ATTACK );
		event_queue->Add(NONE, time + int(attack_time));
		return 'A'; //attack
	}
	if (move == 'M' && pSoldier->iAlongPath >= 10) {  // re-evaluate after a while
		move = 'E';
	}
	if (move == 'E') {  // evaluate
		Attack( (Group *) pDefGroup );
		if (defender != NULL) moveto = defender->pos;
		move = 'M';
		pSoldier->path.Init( pos.x, pos.y, moveto.x, moveto.y, 
			this, pMainFrame->map_master, defender );
		pSoldier->iAlongPath = 0;
	}

	if (defender == NULL) return move;

	if ( !(!pSoldier->path) ) {
		pSoldier->iAlongPath = 10;	
		return move;
	}

	moveto = (pSoldier->path)++;
	pSoldier->iAlongPath++;
	AddMove( time, moveto );
	return move;
}
        

void Soldier::CheckSelfConsistency() {
	for (int n = 0; n < pFSM->N; ++n) {
		for (int i = 0; i < SoldierViewSz; ++i)	{
			if (i == 0) pFSM->TranTable[n][i].Osym = 'E';
			if (i == 1) pFSM->TranTable[n][i].Osym = 'A';
			if (i == 2 && pFSM->TranTable[n][i].Osym == 'A') 
				pFSM->TranTable[n][i].Osym = 'M';
		}
	}
}


//---------------------------
// Test evolving robotic soldiers
//---------------------------

void Soldier::TrainRoboticSoldiers (
    HWND      wdw,
    strstream *pbuf,
	int mode
    )
	{
	strstream &buffer = *pbuf;
	buffer << "Evolving Robotic Ants\r\n"
              "---------------------\r\n";

	// create configuration and verify it
	CFSMDialog dlg;
	
	dlg.m_iPop = 10;
	dlg.m_iMinState = 2;
	dlg.m_iMaxState = 15;
	dlg.m_iMaxMoves = 250;
	dlg.m_iMutationRate = 50;
	dlg.m_iAddStateWt = 10;
	dlg.m_iDeleteStateWt = 10;
	dlg.m_iNewStateWt = 10;
	dlg.m_iOutputSymbolWt = 10;
	dlg.m_iTransitionWt = 10;
	dlg.m_iFitLinBase = 100;
	dlg.m_iFitLinDec = 5;
	dlg.m_iFitLinMin = 1;
	dlg.m_iGenerations = 10;
	dlg.m_iFitScale = FALSE;
	dlg.m_iReportFreq = 1;
	dlg.m_FromLoaded = (pFSM != NULL);

	if (dlg.DoModal()!=IDOK) return;

	// gonna need pointer to mainframe
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->ShowWindow( SW_MINIMIZE );

	// display parameters
	buffer << "\r\n      Population: " << dlg.m_iPop;
	buffer << "\r\n       Test Size: " << dlg.m_iGenerations;
	buffer << "\r\n       Min State: " << dlg.m_iMinState;
	buffer << "\r\n       Max State: " << dlg.m_iMaxState;
	buffer << "\r\n       Max Moves: " << dlg.m_iMaxMoves;
	buffer << "\r\n   Mutation Rate: " << dlg.m_iMutationRate;
	buffer << "\r\n";
	buffer << "\r\nOutput Symbol Wt: " << dlg.m_iOutputSymbolWt;
	buffer << "\r\n   Transition Wt: " << dlg.m_iTransitionWt;
	buffer << "\r\n    Add State Wt: " << dlg.m_iAddStateWt;
	buffer << "\r\n Delete State Wt: " << dlg.m_iDeleteStateWt;
	buffer << "\r\nNew InitState Wt: " << dlg.m_iNewStateWt;

	if (dlg.m_iFitScale) {
		buffer << "\r\n";
		buffer << "\r\n    Fitness Base: " << dlg.m_iFitLinBase;
		buffer << "\r\n    Fitness  Dec: " << dlg.m_iFitLinDec;
		buffer << "\r\n    Fitness  Min: " << dlg.m_iFitLinMin;
	}

	buffer << "\r\n";

	// data arrays
	const int StatSz = dlg.m_iMinState;
	const int POP_SZ = dlg.m_iPop;

	// variables
	int n, i, j, inc;
	char buf[64];
	double vf, minf;

	EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz> * vm;

	RouletteWheel<double> * rw;

	RandDev devgen;
	// reset this 
	devgen.SetSeed();

	// FSM_TranData<char> td[3][3];
	FSM_TranData<char> (* td)[SoldierViewSz];
	if (pFSM != NULL) {
		int iSavedStateSz = pFSM->N;
		td = new FSM_TranData<char> [iSavedStateSz][SoldierViewSz];
	} else {
		td = new FSM_TranData<char> [StatSz][SoldierViewSz];
	}

	if (td == NULL) {
        	buffer << "Memory allocation failed\r\n";
        	return;
        }

    EVFSM_MuteWts wts =
        {
        float( dlg.m_iOutputSymbolWt ),
        float( dlg.m_iTransitionWt ),
        float( dlg.m_iAddStateWt ),
        float( dlg.m_iDeleteStateWt ),
        float( dlg.m_iNewStateWt )
        };

	// allocate buffers
	EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz> ** pop
		= new EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz> * [POP_SZ];

	if (pop == NULL) {
		buffer << "Memory allocation failed\r\n";
		return;
	}

	EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz> ** newpop
		= new EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz> * [POP_SZ];

	if (newpop == NULL) {
		buffer << "Memory allocation failed\r\n";
		return;
	}

	double * fit = new double [POP_SZ];

	if (fit == NULL) {
		buffer << "Memory allocation failed\r\n";
		return;
	}

	// pointers for shell sort
	EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz> * * ptrm = pop - 1;
	double * ptrf = fit - 1;

	if (!dlg.m_FromLoaded) {
		// create an initial population of FSMs randomly
		for (j = 0; j < POP_SZ; ++j) {
			for (n = 0; n < StatSz; ++n) {
				for (i = 0; i < SoldierViewSz; ++i)	{
					td[n][i].NextState = int(devgen() * float(StatSz));

					if (i == 1)	td[n][i].Osym = 'A';
					else td[n][i].Osym = SoldierMoveSet[int(devgen()
							 * float(SoldierMoveSz))];
				}
			}

			pop[j] = new EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz>
						(StatSz,&td[0][0],SoldierViewSet,SoldierMoveSet,
						 int(devgen() * float(StatSz)),wts);

			Soldier *tmp = new Soldier( pop[j] );
			tmp->CheckSelfConsistency();
			tmp->pFSM = NULL;
			delete tmp;
			if (pop[j] == NULL)	{
				buffer << "Memory allocation failed\r\n";
				return;
			}
		}
	} else {
		// create an initial population of FSMs from pFSM
		int iSavedStateSz = pFSM->N;
		for (j = 0; j < POP_SZ; ++j) {
			for (n = 0; n < iSavedStateSz; ++n) {
				for (i = 0; i < SoldierViewSz; ++i)	{
					td[n][i].NextState = pFSM->TranTable[n][i].NextState;
					td[n][i].Osym = pFSM->TranTable[n][i].Osym;
				}
			}

			pop[j] = new EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz>
						(iSavedStateSz,&td[0][0],SoldierViewSet,SoldierMoveSet,
						 pFSM->InitState,wts);
            if (devgen() < dlg.m_iMutationRate) pop[j]->Mutate(2,dlg.m_iMaxState);

			if (pop[j] == NULL)	{
				buffer << "Memory allocation failed\r\n";
				return;
			}
		}
	}

	int g = 0;

	while (1) {
		//display progress in app header
		wsprintf(buf,"Forge (loop: %u of %u)", g, dlg.m_iGenerations);

		SetWindowText(wdw,buf);
		SetWindowText( pMainFrame->GetSafeHwnd(), buf );

		minf = DBL_MAX;

		// fitness testing 
		for (j = 0; j < POP_SZ; ++j) {
			fit[j] = TrainingRun( pop[j], dlg.m_iMaxMoves );
			if (fit[j] < minf) minf = fit[j];
        }

        // sort for selecting best
        for (inc = 1; inc <= POP_SZ / 9; inc = 3 * inc + 1) ;

		for (i=0; i<POP_SZ; i++) {
			fit[i] = fit[i];
		}
        for ( ; inc > 0; inc /= 3) {
            for (i = inc + 1; i <= POP_SZ; i += inc) {
                vf = ptrf[i];
                vm = ptrm[i];

                j  = i;

                while ((j > inc) && (ptrf[j - inc] < vf)) {
                    ptrf[j] = ptrf[j - inc];
                    ptrm[j] = ptrm[j - inc];

                    j -= inc;
                }

				ptrf[j] = vf;
				ptrm[j] = vm;
            }
        } 
		for (i=0; i<POP_SZ; i++) {
			fit[i] = fit[i];
		}

        // display best machine
        if (((g % dlg.m_iReportFreq) == 0) ||  (g == dlg.m_iGenerations)) {
            buffer << "\r\nGeneration " << g
                   << "\r\n----------------\r\n";

            pop[0]->DumpStructure(buffer);

            buffer << "      Fitness: " << fit[0] << "\r\n";
        }

        // exit, if it's time
        if (g == dlg.m_iGenerations) break;

        // fitness scaling (linear normalization)
        if (dlg.m_iFitScale) {
            fit[0] = dlg.m_iFitLinBase;
            i      = 1;

            while ((i < POP_SZ) && (fit[i-1] <= dlg.m_iFitLinDec)) {
                fit[i] = fit[i-1] - dlg.m_iFitLinDec;
                ++i;
            }

            for (; i < POP_SZ; ++i) fit[i] = dlg.m_iFitLinMin;
        }

        // elitist selection
        newpop[0] = pop[0];

        // reproduce new members
        rw = new RouletteWheel<double> (POP_SZ,fit);

        if (rw == NULL) {
            buffer << "Memory allocation failed\r\n";
            return;
        }

        for (j = 1; j < POP_SZ; ++j) {
            i = rw->GetIndex();

            newpop[j] = new EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz>
                                             (*(pop[i]));

            if (newpop[j] == NULL) {
                buffer << "Memory allocation failed\r\n";
                return;
            }

            if (devgen() < dlg.m_iMutationRate)
				newpop[j]->Mutate(dlg.m_iMinState, dlg.m_iMaxState);

			Soldier *tmp = new Soldier( newpop[j] );
			tmp->CheckSelfConsistency();
			tmp->pFSM = NULL;
			delete tmp;

		}

		delete rw;

		// copy next generation and repeat!
		for (j = 1; j < POP_SZ; ++j)
			delete pop[j];

		memcpy(pop,newpop,POP_SZ * sizeof(EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz> *));

		++g;
    }

	// view best
	pMainFrame->ShowWindow( SW_RESTORE );
	TrainingRun( pop[0], dlg.m_iMaxMoves, 1);
	
	// save best
	if (pFSM == NULL) 
		pFSM = new EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz> ( *(pop[0]) );
	else *pFSM = ( *(pop[0]) );
	
	// delete buffers
	for (j = 0; j < POP_SZ; ++j) delete pop[j];

	delete [] pop;
	delete [] newpop;
	delete [] fit;
	delete [] td;

	// restore window text
	SetWindowText(wdw,"Forge");
}



double Soldier::TrainingRun( EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz> *pop,
						   const int &iMaxMoves, int mode) {
	// reset fsm
	pop->Reset();
	double fit = 0.0;
	int iBadGuys = 3, iGoodGuys = 2, i, k;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	// need 2 groups inserted into the main lists
	Group grpGood, grpBad;
	pMainFrame->AllGroups->AddMember( &grpGood );
	pMainFrame->AllGroups->AddMember( &grpBad );
	CWnd *wndSave;
	if (mode==1) {
		wndSave = pMainFrame->SetActiveWindow();
		AfxMessageBox( "Ready to View???" );
	}

	// set up good guy within screen area	
	Player **pGoodGuys = new Player * [iGoodGuys];
	for (i=0; i<iGoodGuys; i++) {
		/*
		CPoint ptRand(-pMainFrame->sw2 + rand()%pMainFrame->sw,
				-pMainFrame->sh2 + rand()%pMainFrame->sh );
		ptRand.x += ptRand.y;
		*/
		CPoint ptRand( 50 + i*30, 0 );
		CPoint ptGood = pMainFrame->m_ptMap + ptRand;
		pGoodGuys[i] = new Human( ptGood );
		grpGood.AddMember( pGoodGuys[i] );
		// Insert into map_master list
		ObjectHolder *pHolder = new ObjectHolder( pGoodGuys[i]->pos, pGoodGuys[i] );
		pGoodGuys[i]->m_pHolder = pHolder;
		pMainFrame->map_master->UpdateCell( 
			pGoodGuys[i]->pos, pGoodGuys[i]->m_pHolder->pos, pGoodGuys[i]->m_pHolder );
		pGoodGuys[i]->pDefGroup = &grpBad;
	}


	Player **pBadGuys = new Player * [iBadGuys];
	double *dExper = new double [iBadGuys];

	for (i=0; i<iBadGuys; i++) {
		/*
		CPoint ptRand(-pMainFrame->sw2 + rand()%pMainFrame->sw,
				-pMainFrame->sh2 + rand()%pMainFrame->sh );
		ptRand.x += ptRand.y;
		*/
		CPoint ptRand( -50 - i*30, 0 );
		CPoint ptBad = pMainFrame->m_ptMap + ptRand;
		pBadGuys[i] = new Dog( ptBad );
		grpBad.AddMember( pBadGuys[i] );
		// Insert into map_master list
		ObjectHolder *pHolder = new ObjectHolder( pBadGuys[i]->pos, pBadGuys[i] );
		pBadGuys[i]->m_pHolder = pHolder;
		pMainFrame->map_master->UpdateCell( 
			pBadGuys[i]->pos, pBadGuys[i]->m_pHolder->pos, pBadGuys[i]->m_pHolder );
		EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz> *pEFSM = 
			new EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz> (*pop);
		Soldier *pSoldier = new Soldier( pEFSM );
		pSoldier->CheckSelfConsistency();
		pBadGuys[i]->pNPCWrapper = pSoldier;
		pBadGuys[i]->pDefGroup = &grpGood;
		dExper[i] = pBadGuys[i]->m_iExperienceShortRange;

	}
		
	// initialize time
	UINT time = 0;
	// make 'em mad
	grpGood.SetHostile( 1, &grpBad );
	grpBad.SetHostile( 1, &grpGood );
	// do the moves
	for (k = 0; k < iMaxMoves; ++k) {

		if (mode == 1) {
			pMainFrame->Update( time );
		}
		else pMainFrame->UpdateMembers( time );
		time+=100;
		int count = 0;
		for (i=0; i<iBadGuys; i++) {
			Soldier *pSoldier = (Soldier *) pBadGuys[i]->pNPCWrapper;
			fit += int( (pBadGuys[i]->m_iExperienceShortRange - dExper[i])*10000.0);
			count++;
			dExper[i] = pBadGuys[i]->m_iExperienceShortRange;
		}
		/*
		for (i=0; i<iGoodGuys; i++) {
			pGoodGuys[i]->living = 1;
			pGoodGuys[i]->hp = 1.0;
		}
		*/
		
	}
	for (i=0; i<iGoodGuys; i++)
		if (pGoodGuys[i]->living == 0) fit += 1000;


	//fit += ( 100 - int(pGoodGuy->hp*100.0)) * iMaxMoves;

	for (i=0; i<iBadGuys; i++) {
		pMainFrame->map_master->Remove( pBadGuys[i]->pos, pBadGuys[i]->m_pHolder );
		grpBad.RemoveMember( pBadGuys[i] );
		delete pBadGuys[i]->m_pHolder;
		delete pBadGuys[i];
	}
	delete [] pBadGuys;
	delete [] dExper;

	for (i=0; i<iGoodGuys; i++) {
		pMainFrame->map_master->Remove( pGoodGuys[i]->pos, pGoodGuys[i]->m_pHolder );
		grpGood.RemoveMember( pGoodGuys[i] );
		delete pGoodGuys[i]->m_pHolder;
		delete pGoodGuys[i];
	}
	delete [] pGoodGuys;
	// remove groups
	pMainFrame->AllGroups->RemoveMember( &grpGood );
	pMainFrame->AllGroups->RemoveMember( &grpBad );
	if (mode==1) wndSave->SetActiveWindow();

	return fit;
}

IMPLEMENT_SERIAL( Soldier, CObject, 1);

void Soldier::Serialize( CArchive &ar ) {

	if (ar.IsStoring()) {
		// The save format holds these as 32-bit values (size_t is 64-bit on x64).
		ar << (UINT)pFSM->InitState ;
		ar << (UINT)pFSM->State     ;
		ar << (UINT)pFSM->N         ;

		for (size_t i = 0; i < SoldierViewSz; ++i) {
			ar << pFSM->InSymSet[i];
			for (size_t s = 0; s < pFSM->N; ++s) {
				ar << pFSM->TranTable[s][i].Osym;
				ar << (UINT)pFSM->TranTable[s][i].NextState;
			}
		}
	} else {

		UINT InitState, State, N;
		ar >> InitState ;
		ar >> State     ;
		ar >> N         ;
		
		if (pFSM == NULL) {
			pFSM = new FiniteStateMachine<char,SoldierViewSz,char>;
			pFSM->TranTable = new FSM_TranData<char>[N][SoldierViewSz];
		}
		pFSM->InitState = InitState;
		pFSM->State = State;
		pFSM->N = N;
		for (size_t i = 0; i < SoldierViewSz; ++i) {
			ar >> pFSM->InSymSet[i];
			for (size_t s = 0; s < pFSM->N; ++s) {
				ar >> pFSM->TranTable[s][i].Osym;
				UINT NextState;
				ar >> NextState;
				pFSM->TranTable[s][i].NextState = NextState;
			}
		}
	}

}
