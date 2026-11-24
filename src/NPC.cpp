//-----------------------------------------------------------
//  Non Player Character Wrappers for Finite State Machines
//-----------------------------------------------------------
#include "stdafx.h"
#include "Homeland.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include <afx.h> 

#include "randdev.h"  // uniform random deviate generator
#include "roulette.h" // RouletteWheel class
#include "float.h"    // floating-point dimensions
#include "fsm.h"      // finite state machines
#include "NPC.h"      // Non-Player Characters

Soldier::~Soldier() { 
	if (pFSM != NULL) delete pFSM; 
}
