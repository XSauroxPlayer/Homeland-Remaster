//-----------------------------------------------------------
//  Non Player Character Wrappers for Finite State Machines
//-----------------------------------------------------------

#ifndef NPC_H
#define NPC_H

#include "AStar.h"
#include "CrashPath.h"

class NPCWrapper : public CObject {
public:
	virtual void Reset()=0;
	virtual char Transition( char &view )=0;
	char view, move; // for fitness testing, lets store this
	CrashPath path;
	int iAlongPath;
};


const size_t SoldierViewSz = 4;
const int SoldierMoveSz = 3;
 
class strstream;
class Soldier : public NPCWrapper {
	DECLARE_SERIAL( Soldier );
public:
	Soldier(
		FiniteStateMachine< char, SoldierViewSz, char > *pfsm = NULL
	) { 
		pFSM = pfsm; 
		SoldierMoveSet[0] = 'A';    // Attack
		SoldierMoveSet[1] = 'E';    // Evaluate
		SoldierMoveSet[2] = 'M';    // Move Toward
 
		SoldierViewSet[0] = 'S';    // stuck
		SoldierViewSet[1] = 'I';    // in-range
		SoldierViewSet[2] = 'O';    // out-of-range 
		SoldierViewSet[3] = 'H';    // hit
	}
	~Soldier();
	virtual void Reset() { if (pFSM!=NULL) pFSM->Reset(); };
	virtual char Transition( char &view ) { 
		if (pFSM != NULL) return pFSM->Transition( view );
		else return '0';
	}
	void CheckSelfConsistency();
	void TrainRoboticSoldiers( HWND wdw, strstream *pbuf, int mode=0 );
	double TrainingRun( EvolvingFSM<char,SoldierViewSz,char,SoldierMoveSz> *pop, 
		const int &iMaxMoves, int mode = 0);

	virtual void Serialize( CArchive &ar );
protected:
	FiniteStateMachine< char, SoldierViewSz, char > *pFSM;
	char SoldierMoveSet[SoldierMoveSz];
	char SoldierViewSet[SoldierViewSz];
};

#endif
