#ifndef _CRASHPATH_H_
#define _CRASHPATH_H_

#include <afxtempl.h>

class ObjectHolder;
class Object;
class Player;
class MapMaster;

class CrashPath {
public:
	MapMaster *m_pMapMaster;
	Player *m_pFrom;
	Object *m_pTo;
	ObjectHolder *m_pCrashHolder;
	int m_iLastTurn;
	int which;
	CArray< CPoint, CPoint &> path;
	CrashPath( MapMaster *pMapMaster = NULL);
	~CrashPath();
	void Init(const int &x1, const int &y1, const int &x2, const int &y2, 
		Player *pFrom, MapMaster *pMapMaster = NULL, Object *pTo = NULL, int iForce = 0, int iNumStep = 10 );
	void TurnLeft( CPoint &p );
	void TurnRight( CPoint &p );
	void TurnAround( CPoint &p );
	void Clear() { path.RemoveAll(); }
    int operator!();
    CPoint operator++(int);
	enum { TURN_LEFT, TURN_RIGHT };
};


#endif