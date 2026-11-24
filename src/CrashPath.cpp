#include "stdafx.h"
#include "Homeland.h"

#include "Object.h"
#include "Member.h"
#include "Player.h"
#include "CrashPath.h"
#include "Map.h"
#include "Walls.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include <afx.h> 

///////////////////////////////////////////////////////////////////////////
// CrashPath
///////////////////////////////////////////////////////////////////////////
CrashPath::CrashPath( MapMaster *pMapMaster) { 
	m_pMapMaster = pMapMaster; 
	which = 0;
	m_pCrashHolder = NULL;
	m_iLastTurn = TURN_LEFT;
}

CrashPath::~CrashPath() {};

void CrashPath::TurnRight( CPoint &moveto ) {
	CPoint temp = moveto;
	moveto = CPoint( -temp.y, temp.x );
}

void CrashPath::TurnLeft( CPoint &moveto ) {
	CPoint temp = moveto;
	moveto = CPoint( temp.y, -temp.x );
}

void MixItUp( CPoint &moveto ) {
	if (moveto.x != 0) {
		moveto.x = 0;
		if (moveto.y == 0) moveto.y = 2;
	} else if (moveto.x == 0) {
		moveto.x = moveto.y;
		app_assert( moveto.x != 0 );
	}
}

void CrashPath::TurnAround( CPoint &moveto ) {
	moveto = CPoint( -moveto.x, -moveto.y );
}

#include "Line.h"

void CrashPath::Init(const int &x1, const int &y1, const int &x2, const int &y2, 
					 Player *pFrom, MapMaster *pMapMaster, Object *pTo, int iForce, int iNum) {
	m_pMapMaster = pMapMaster;
	m_pFrom = pFrom;
	m_pTo = pTo;

	Clear();
	CPoint start(x1, y1), end(x2, y2), next, last;
	Line line( start, end );
	end = line.GetEnd();  // get the modified endpoint based on the line increment of 2
	last = start;
	which = 0;

	ObjectHolder *pCrashHolder = NULL;

	int cnt = 0;
	CObList Ignore;  Ignore.AddHead( m_pTo );
	if (pFrom->m_pDriving) {
		Ignore.AddHead( pFrom->m_pDriving );
	}
	CList<CPoint, CPoint> StraightPoints;
	ObjectHolder *pTargetHolder = NULL;

	// check if end of path is blocked
	{
		CPoint3D p3D(end.x, end.y, 0);
		if ( pTargetHolder = m_pMapMaster->GetCollisionPartner( m_pFrom, p3D, Ignore, 1 ) ) {
			// path is blocked
			if (!iForce) return;
		}
	}

	while (!line.Done() && cnt < iNum) {
		CPoint point = line.Iterate();
		CPoint3D p3D(point.x, point.y, 0);
		if ( pCrashHolder=m_pMapMaster->GetCollisionPartner( m_pFrom, p3D, Ignore, 1 ) ) {
			Object *pCrashObject = (*pCrashHolder)();
			if (pCrashObject->IsKindOf( RUNTIME_CLASS( FrontDoorBrick ) ) ||
				pCrashObject->IsKindOf( RUNTIME_CLASS( SideDoorBrick ) )){
				Wall *pWall = (Wall *) pCrashObject;
				if (pWall->m_iState == Wall::CLOSED && !pWall->m_bLocked) { // its closed, but not locked, so barge thru
					cnt++;
					last = point;
					StraightPoints.AddTail( point );
					continue;
				}
			}
			next = point;
			if (pCrashHolder == pTargetHolder && 
				pCrashHolder != m_pMapMaster->pCrashHolder) cnt = iNum;
			break;
		}
		cnt++;
		last = point;
		StraightPoints.AddTail( point );
		//path.Add( point );
	}

	// copy the straight part of the path over
	{
		POSITION POS = StraightPoints.GetHeadPosition();
		while (POS != NULL) {
			CPoint pt = StraightPoints.GetNext( POS );
			path.Add( pt );
		}
	}

	if (line.Done() || cnt >= iNum || last == end) {
		return;
	}

	/*
	// go three
	int iCnt2 = 0, iCnt2Max = 3;
	CPoint dir = next - last;
	while (iCnt2 < iCnt2Max) {
		iCnt2++;
		int open = 0;
		int num_turns = 0;
		while (!open && num_turns < 5) {
			num_turns++;
			// turn right
			TurnRight( dir );
			// move
			CPoint3D p3D( last.x + dir.x, last.y + dir.y, 0 );
			if ( m_pMapMaster->GetCollisionPartner( m_pFrom, p3D, m_pTo, NULL, 1 ) == NULL ) {
				open = 1;
			}
		}
		CPoint add_pt = last + dir;
		path.Add( add_pt );
		last = add_pt;
		TurnAround( dir );
	}
	*/

	/*
	// end of path is clear... start turning, check 20 forward, then try the other way
	int iCnt2 = 0;

	CArray< CPoint, CPoint &> LeftTurnPath;
	CPoint OrigDir = next - last, OrigLast = last;
	CPoint dir = OrigDir;
	while (iCnt2 < 20) {
		iCnt2++;
		int open = 0;
		int num_turns = 0;
		while (!open && num_turns < 5) {
			num_turns++;
			// turn left
			TurnLeft( dir );
			// move
			CPoint3D p3D( last.x + dir.x, last.y + dir.y, 0 );
			if ( m_pMapMaster->GetCollisionPartner( m_pFrom, p3D, m_pTo, NULL, 1 ) == NULL) {
				open = 1;
			}
		}
		CPoint add_pt = last + dir;
		LeftTurnPath.Add( add_pt );
		last = add_pt;
		TurnAround( dir );
		// see if this path is clear
		Line NewLine( add_pt, end );
		int empty_space = 1;
		while (!NewLine.Done()) {
			CPoint point = NewLine.Iterate();
			CPoint3D p3D(point.x, point.y, 0);
			if ( m_pMapMaster->GetCollisionPartner( m_pFrom, p3D, m_pTo, NULL, 1 ) != NULL )  empty_space = 0;
		}

		if (empty_space) iCnt2 == 21;
	}

	if (iCnt2==21) { // successful... map over points
		int iNumPts = LeftTurnPath.GetSize();
		for (int i=0; i<iNumPts; i++) path.Add( LeftTurnPath[ i ] );
		return;
	}

	// didn't work... try right hand turn
	CArray< CPoint, CPoint &> RightTurnPath;
	dir = OrigDir;
	last = OrigLast;
	iCnt2 = 0;
	while (iCnt2 < 20) {
		iCnt2++;
		int open = 0;
		int num_turns = 0;
		while (!open && num_turns < 5) {
			num_turns++;
			// turn right
			TurnRight( dir );
			// move
			CPoint3D p3D( last.x + dir.x, last.y + dir.y, 0 );
			if ( m_pMapMaster->GetCollisionPartner( m_pFrom, p3D, m_pTo, NULL, 1 ) == NULL) {
				open = 1;
			}
		}
		CPoint add_pt = last + dir;
		RightTurnPath.Add( add_pt );
		last = add_pt;
		TurnAround( dir );
		// see if this path is clear
		Line NewLine( add_pt, end );
		int empty_space = 1;
		while (!NewLine.Done()) {
			CPoint point = NewLine.Iterate();
			CPoint3D p3D(point.x, point.y, 0);
			if ( m_pMapMaster->GetCollisionPartner( m_pFrom, p3D, m_pTo, NULL, 1 ) != NULL )  empty_space = 0;
		}

		if (empty_space) iCnt2 == 21;
	}

	if (iCnt2==21) { // successful... map over points
		int iNumPts = RightTurnPath.GetSize();
		for (int i=0; i<iNumPts; i++) path.Add( RightTurnPath[ i ] );
		return;
	}

  */

/*
	// special check for open doors
	if (pCrashHolder != NULL) {
		if (pCrashHolder->IsKindOf( RUNTIME_CLASS( FrontDoorBrick ) )){

		}
	}
*/
	int iTurn;
	int iSameCrash = 0;
	if (m_pCrashHolder == pCrashHolder) { // keep turning same way
		iTurn = m_iLastTurn;
		iSameCrash = 1;
	} else {
		if (rand()%2) iTurn = TURN_LEFT;
		else iTurn = TURN_RIGHT;
	}

	// special check for open doors
	int iDoor = 0;
	if (pCrashHolder != NULL) {
		// get direction
		CPoint ptDel = end - start;

		// get position in cell
		CPoint ptCellPos( next.x - (next.x/CELLX)*CELLX, next.y - (next.y/CELLY)*CELLY);
		if (ptCellPos.x < 0) ptCellPos.x += CELLX;
		if (ptCellPos.y < 0) ptCellPos.y += CELLY;

		Object *pCrashObject = (*pCrashHolder)();
		if (pCrashObject->IsKindOf( RUNTIME_CLASS( FrontDoorBrick ) )){
			Wall *pWall = (Wall *) pCrashObject;
			if (pWall->m_iState == Wall::CLOSED) { // its closed
				if (pFrom->m_pTargetHolder == NULL) {
					pFrom->SetAsTarget( pCrashHolder );
					cnt = iNum;
				}
			}
			if (ptDel.y < 0) { // north
				if (ptCellPos.x > CELLXHALF) iTurn = TURN_LEFT;
				else iTurn = TURN_RIGHT;
			} else { // south
				if (ptCellPos.x > CELLXHALF) iTurn = TURN_RIGHT;
				else iTurn = TURN_LEFT;
			}
			iDoor = 1;
		} else if (pCrashObject->IsKindOf( RUNTIME_CLASS( SideDoorBrick ) )){
			Wall *pWall = (Wall *) pCrashObject;
			if (pWall->m_iState == Wall::CLOSED) { // its closed
				if (pFrom->m_pTargetHolder == NULL) {
					pFrom->SetAsTarget( pCrashHolder );
					cnt = iNum;
				}
			}
			if (ptDel.x < 0) { // west
				if (ptCellPos.y > CELLYHALF) iTurn = TURN_RIGHT;
				else iTurn = TURN_LEFT;
			} else { // east
				if (ptCellPos.y > CELLYHALF) iTurn = TURN_LEFT;
				else iTurn = TURN_RIGHT;
			}
			iDoor = 1;
		} 
	}

	// save values for next time
	m_pCrashHolder = pCrashHolder;
	m_iLastTurn = iTurn;

	CPoint OrigDir = next - last;
	// restrict magnitude of OrigDir
	if (OrigDir.x*OrigDir.x + OrigDir.y*OrigDir.y >= 4) {
		//OrigDir.x /= 2;
		//OrigDir.y = 0;
	}
	CList<CPoint, CPoint> LeftPts, RightPts;

	if (iSameCrash) cnt = 0;
	else { // add in straight points
		POSITION POS = StraightPoints.GetHeadPosition();
		while (POS != NULL) {
			CPoint pt = StraightPoints.GetNext( POS );
			path.Add( pt );
		}
	}

	int iSaveCnt = cnt;
	CPoint ptSaveLast = last;
	if (iTurn == TURN_LEFT || !iSameCrash) 
	{ // try left
		// start loop - doesn't really matter if we finish it
		CPoint dir = OrigDir;
		int iDone = 0;
		while (cnt < iNum && !iDone) {
			cnt++;
			int open = 0;
			int num_turns = 0;
			while (!open && num_turns < 8) {
				num_turns++;
				// turn left
				TurnLeft( dir );
				if (num_turns==4) MixItUp( dir );
				// move
				CPoint3D p3D( last.x + dir.x, last.y + dir.y, 0 );
				if ( (pCrashHolder=
					m_pMapMaster->GetCollisionPartner( m_pFrom, p3D, Ignore, 1 )) == NULL) {
					open = 1;
				} else {
					if (pCrashHolder == pTargetHolder) { 
						iDone = 1;
					}
					m_pCrashHolder = pCrashHolder;
				}
			}
			if (!iDone) {
				CPoint add_pt = last + dir;
				LeftPts.AddTail( add_pt );
				//path.Add( add_pt );
				last = add_pt;
				if (dir == OrigDir) TurnRight( dir ); // try forcing along original direction
				else TurnAround( dir );
			}
		}
	} 

	cnt = iSaveCnt;
	last = ptSaveLast;

	if (iTurn == TURN_RIGHT || !iSameCrash) 
	{
		// start loop - doesn't really matter if we finish it
		CPoint dir = OrigDir;
		int iDone = 0;
		while (cnt < iNum && !iDone) {
			cnt++;
			int open = 0;
			int num_turns = 0;
			while (!open && num_turns < 8) {
				num_turns++;
				// turn right
				TurnRight( dir );
				if (num_turns==4) MixItUp( dir );
				// move
				CPoint3D p3D( last.x + dir.x, last.y + dir.y, 0 );
				if ( (pCrashHolder=
					m_pMapMaster->GetCollisionPartner( m_pFrom, p3D, Ignore, 1 )) == NULL ) {
					open = 1;
				} else {
					if (pCrashHolder == pTargetHolder) { 
						iDone = 1;
					}
					m_pCrashHolder = pCrashHolder;
				}
			}
			if (!iDone) {
				CPoint add_pt = last + dir;
				RightPts.AddTail( add_pt );
				//path.Add( add_pt );
				last = add_pt;
				if (dir == OrigDir) TurnLeft( dir ); // try forcing along original direction
				else TurnAround( dir );
			}
		}
	}

	// should really use map_Master->offset for these... but how often is 
	// that really important
	CPoint ptLastR(100, 100), ptLastL(100, 100);
	int iRDist, iLDist;
	if (!iSameCrash) {
		if (!RightPts.IsEmpty())
			ptLastR = RightPts.GetTail() - end;
		if (!LeftPts.IsEmpty())
			ptLastL = LeftPts.GetTail() - end;
		// see which one is closer
		iRDist = ptLastR.x * ptLastR.x + ptLastR.y * ptLastR.y;
		iLDist = ptLastL.x * ptLastL.x + ptLastL.y * ptLastL.y;
		if (!iDoor) {
			if (iRDist < iLDist) iTurn = TURN_RIGHT;
			else iTurn = TURN_LEFT;
		}
	}

	if (iTurn == TURN_RIGHT) {
		POSITION POS = RightPts.GetHeadPosition();
		while (POS != NULL) {
			CPoint ptRight = RightPts.GetNext( POS );
			path.Add( ptRight );
		}
		m_iLastTurn = TURN_RIGHT;
	} else {
		POSITION POS = LeftPts.GetHeadPosition();
		while (POS != NULL) {
			CPoint ptLeft = LeftPts.GetNext( POS );
			path.Add( ptLeft );
		}
		m_iLastTurn = TURN_LEFT;
	}

}

int CrashPath::operator!() {
	if (which >= path.GetSize() ) return 0;
	return 1;
}
 
CPoint CrashPath::operator++(int) {
	CPoint &p = path[which];
	which++;
	return p;
}

