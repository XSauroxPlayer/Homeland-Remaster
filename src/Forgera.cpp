//-----------------------------------------------------------
//  program FOR Genetic algorithm Experimentation (FORGE)
//-----------------------------------------------------------
//
//      forgera.cpp     v1.00
//
//      Evolving robotic ants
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
#include "FSMDialog.h"

//#include "raoptcfg.h" // configuration dialog box

//---------------------------
// Test evolving robotic ants
//---------------------------

void TestRoboticAnts
    (
    HWND      wdw,
    strstream & buffer
    )
    {
    buffer << "Evolving Robotic Ants\r\n"
              "---------------------\r\n";

    // create configuration and verify it
    CFSMDialog dlg;
	
	dlg.m_iPop = 50;
	dlg.m_iMinState = 3;
	dlg.m_iMaxState = 5;
	dlg.m_iMaxMoves = 100;
	dlg.m_iMutationRate = 50;
	dlg.m_iAddStateWt = 10;
	dlg.m_iDeleteStateWt = 10;
	dlg.m_iNewStateWt = 10;
	dlg.m_iOutputSymbolWt = 10;
	dlg.m_iTransitionWt = 10;
	dlg.m_iFitLinBase = 100;
	dlg.m_iFitLinDec = 5;
	dlg.m_iFitLinMin = 1;
	dlg.m_iGenerations = 100;
	dlg.m_iFitScale = TRUE;
	dlg.m_iReportFreq = 1;

	if (dlg.DoModal()!=IDOK) return;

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

    if (dlg.m_iFitScale)
        {
        buffer << "\r\n";
        buffer << "\r\n    Fitness Base: " << dlg.m_iFitLinBase;
        buffer << "\r\n    Fitness  Dec: " << dlg.m_iFitLinDec;
        buffer << "\r\n    Fitness  Min: " << dlg.m_iFitLinMin;
        }

    buffer << "\r\n";

    // data arrays
    const int MoveSz = 3;
    const int ViewSz = 3;
    const int StatSz = dlg.m_iMinState;
    const int POP_SZ = dlg.m_iPop;

    char MoveSet[3] =
        {
        'A',    // ahead
        'L',    // left
        'R'     // right
        };

    char ViewSet[3] =
        {
        'F',    // sees food
        'E',    // sees empty square
        'C'     // sees a cliff
        };

    static const int GridLen = 40;
    static const int GridWid = 11;

    static const int MasterGrid[GridLen][GridWid] =
        {
        {0,0,0,0,0,1,0,0,0,0,0},
        {0,0,0,0,0,1,0,0,0,0,0},
        {0,0,0,0,0,1,0,0,0,0,0},
        {0,0,0,0,0,0,1,0,0,0,0},
        {0,0,0,0,0,0,1,0,0,0,0},
        {0,0,0,0,0,1,0,0,0,0,0},
        {0,0,0,0,0,1,0,0,0,0,0},
        {0,0,0,0,1,0,0,0,0,0,0},
        {0,0,0,0,1,0,0,0,0,0,0},
        {0,0,0,1,0,0,0,0,0,0,0},
        {0,0,1,0,0,0,0,0,0,0,0},
        {0,0,1,0,0,0,0,0,0,0,0},
        {0,0,1,0,0,0,0,0,0,0,0},
        {0,0,0,1,0,0,0,0,0,0,0},
        {0,0,0,0,1,0,0,0,0,0,0},
        {0,0,0,0,1,0,0,0,0,0,0},
        {0,0,0,0,1,0,0,0,0,0,0},
        {0,0,0,0,0,1,0,0,0,0,0},
        {0,0,0,0,0,0,1,0,0,0,0},
        {0,0,0,0,0,0,1,0,0,0,0},
        {0,0,0,0,0,0,0,1,0,0,0},
        {0,0,0,0,0,0,0,1,0,0,0},
        {0,0,0,0,0,0,1,0,0,0,0},
        {0,0,0,0,0,0,1,0,0,0,0},
        {0,0,0,0,0,0,0,1,0,0,0},
        {0,0,0,0,0,0,0,1,0,0,0},
        {0,0,0,0,0,0,0,1,0,0,0},
        {0,0,0,0,0,0,0,0,1,0,0},
        {0,0,0,0,0,0,0,1,0,0,0},
        {0,0,0,0,0,0,0,1,0,0,0},
        {0,0,0,0,0,0,1,0,0,0,0},
        {0,0,0,0,0,1,0,0,0,0,0},
        {0,0,0,0,0,1,0,0,0,0,0},
        {0,0,0,0,1,0,0,0,0,0,0},
        {0,0,0,0,1,0,0,0,0,0,0},
        {0,0,0,0,0,1,0,0,0,0,0},
        {0,0,0,0,0,0,1,0,0,0,0},
        {0,0,0,0,0,0,1,0,0,0,0},
        {0,0,0,0,0,0,0,1,0,0,0},
        {0,0,0,0,0,0,1,0,0,0,0}
        };

    static const int Offset[4][2] =
        {
        {  0, -1 },
        {  1,  0 },
        {  0,  1 },
        {  -1, 0 }
        };

    static const int Lturn[4] = { 3, 0, 1, 2 };
    static const int Rturn[4] = { 1, 2, 3, 0 };

    // variables
    int Grid[GridLen][GridWid];
    int n, i, d, j, k, inc;
    int viewx, viewy, x, y;
    char move, view, buf[64];
    double vf, minf;

    EvolvingFSM<char,ViewSz,char,MoveSz> * vm;

    RouletteWheel<double> * rw;

    RandDev devgen;

    // FSM_TranData<char> td[3][3];
	FSM_TranData<char> (* td)[MoveSz] = new FSM_TranData<char> [StatSz][MoveSz];

    if (td == NULL)
        {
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
    EvolvingFSM<char,ViewSz,char,MoveSz> ** pop
        = new EvolvingFSM<char,ViewSz,char,MoveSz> * [POP_SZ];

    if (pop == NULL)
        {
        buffer << "Memory allocation failed\r\n";
        return;
        }

    EvolvingFSM<char,ViewSz,char,MoveSz> ** newpop
        = new EvolvingFSM<char,ViewSz,char,MoveSz> * [POP_SZ];

    if (newpop == NULL)
        {
        buffer << "Memory allocation failed\r\n";
        return;
        }

    double * fit = new double [POP_SZ];

    if (fit == NULL)
        {
        buffer << "Memory allocation failed\r\n";
        return;
        }

    // pointers for shell sort
    EvolvingFSM<char,ViewSz,char,MoveSz> * * ptrm = pop - 1;
    double * ptrf = fit - 1;

    // create an initial population of FSMs
    for (j = 0; j < POP_SZ; ++j)
        {
        for (n = 0; n < StatSz; ++n)
            {
            for (i = 0; i < ViewSz; ++i)
                {
                td[n][i].NextState = int(devgen()
                                       * float(StatSz));

                if (i == 0)
                    td[n][i].Osym = 'A';
                else
                    td[n][i].Osym = MoveSet[int(devgen()
                                         * float(MoveSz))];
                }
            }

        pop[j] = new EvolvingFSM<char,ViewSz,char,MoveSz>
                    (StatSz,&td[0][0],ViewSet,MoveSet,
                     int(devgen() * float(StatSz)),wts);

        if (pop[j] == NULL)
            {
            buffer << "Memory allocation failed\r\n";
            return;
            }
        }

    int g = 0;

    while (1)
        {
        // display progress in app header
        wsprintf(buf,"Forge (loop: %u of %u)",
                     g,dlg.m_iGenerations);

        SetWindowText(wdw,buf);

        minf = DBL_MAX;

        // fitness testing by examining the trail
        for (j = 0; j < POP_SZ; ++j)
            {
            // reset fsm
            pop[j]->Reset();
            fit[j] = 0.0;

            // initialize search grid
            memcpy(&(Grid[0][0]),
                   &(MasterGrid[0][0]),
                   sizeof(Grid));

            // start at beginning, in center, heading south
            y = 0;
            x = 5;
            d = 2;

            // do the moves
            for (k = 0; k < dlg.m_iMaxMoves; ++k)
                {
                // eat any food found in current location
                if (Grid[y][x])
                    {
                    fit[j] += 1.0;
                    Grid[y][x] = 0;
                    }

                // look ahead at next location
                viewx = x + Offset[d][0];
                viewy = y + Offset[d][1];

                // looking past end of grid -- done!
                if (viewy == GridLen)
                    break;

                // what does the ant see?
                if ((viewx < 0)
                ||  (viewx >= GridWid)
                ||  (viewy < 0))
                    {
                    view = 'C'; // cliff
                    }
                else
                    {
                    if (Grid[viewy][viewx])
                        view = 'F'; // food
                    else
                        view = 'E'; // empty
                    }

                // get move from state transition
                move = pop[j]->Transition(view);

                // apply move
                switch (move)
                    {
                    case 'L': // turn left
                        d = Lturn[d];
                        viewx = x + Offset[d][0];
                        viewy = y + Offset[d][1];
                        break;
                    case 'R': // turn right
                        d = Rturn[d];
                        viewx = x + Offset[d][0];
                        viewy = y + Offset[d][1];
                    }

                if ((viewx >= 0)
                &&  (viewx < GridWid)
                &&  (viewy >= 0))
                    {
                    x = viewx;
                    y = viewy;
                    }
                }

            if (fit[j] < minf)
                minf = fit[j];
            }

        // sort for selecting best
        for (inc = 1; inc <= POP_SZ / 9; inc = 3 * inc + 1) ;

        for ( ; inc > 0; inc /= 3)
            {
            for (i = inc + 1; i <= POP_SZ; i += inc)
                {
                vf = ptrf[i];
                vm = ptrm[i];

                j  = i;

                while ((j > inc) && (ptrf[j - inc] < vf))
                    {
                    ptrf[j] = ptrf[j - inc];
                    ptrm[j] = ptrm[j - inc];

                    j -= inc;
                    }

                ptrf[j] = vf;
                ptrm[j] = vm;
                }
            }

        // display best machine
        if (((g % dlg.m_iReportFreq) == 0)
          ||  (g == dlg.m_iGenerations))
            {
            buffer << "\r\nGeneration " << g
                   << "\r\n----------------\r\n";

            pop[0]->DumpStructure(buffer);

            buffer << "      Fitness: " << fit[0] << "\r\n";
            }

        // exit, if it's time
        if (g == dlg.m_iGenerations)
            break;

        // fitness scaling (linear normalization)
        if (dlg.m_iFitScale)
            {
            fit[0] = dlg.m_iFitLinBase;
            i      = 1;

            while ((i < POP_SZ)
                    && (fit[i-1] <= dlg.m_iFitLinDec))
                {
                fit[i] = fit[i-1] - dlg.m_iFitLinDec;
                ++i;
                }

            for (; i < POP_SZ; ++i)
                fit[i] = dlg.m_iFitLinMin;
            }

        // elitist selection
        newpop[0] = pop[0];

        // reproduce new members
        rw = new RouletteWheel<double> (POP_SZ,fit);

        if (rw == NULL)
            {
            buffer << "Memory allocation failed\r\n";
            return;
            }

        for (j = 1; j < POP_SZ; ++j)
            {
            i = rw->GetIndex();

            newpop[j] = new EvolvingFSM<char,ViewSz,char,MoveSz>
                                             (*(pop[i]));

            if (newpop[j] == NULL)
                {
                buffer << "Memory allocation failed\r\n";
                return;
                }

            if (devgen() < dlg.m_iMutationRate)
                newpop[j]->Mutate(2,dlg.m_iMaxState);
            }

        delete rw;

        // copy next generation and repeat!
        for (j = 1; j < POP_SZ; ++j)
            delete pop[j];

        memcpy(pop,newpop,POP_SZ * sizeof(EvolvingFSM<char,ViewSz,char,MoveSz> *));

        ++g;
        }

    // delete buffers
    for (j = 0; j < POP_SZ; ++j)
         delete pop[j];

    delete [] pop;
    delete [] newpop;
    delete [] fit;
    delete [] td;

    // restore window text
    SetWindowText(wdw,"Forge");
    }

