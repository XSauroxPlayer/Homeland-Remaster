#ifndef _OBJ_HOLD_H_
#define _OBJ_HOLD_H_

#include "Point3D.h"
#include "Object.h"

class Object;
class MapMaster;
class Player;


class ObjectHolder : public CObject {
	// ObjectHolder contains a pointer to an object and the position
	// of that object.  This allows the creation of an object once,
	// i.e. a Sword, but muliple positions for it.
	DECLARE_SERIAL( ObjectHolder )
public:
	// position of object
	CPoint3D pos;

	// pointer to the object being held
	Object *ob;

	CPoint m_ptSplitTL, m_ptSplitBR, m_ptSplitTR, m_ptSplitBL;
	int m_bDrawn;
	// list of players trying to activate
	CObList m_ThoseActivating;
	void SetAsTarget( Player *pPlayer );
	void UnsetAsTarget( Player *pPlayer );
	void Activate();

	// constructor
	ObjectHolder(CPoint3D p = CPoint3D(0,0, 0), Object *obj = NULL); 

	// destructor
	~ObjectHolder() ;

	// return a pointer to the object being held
	Object *operator()() { return ob; }

	// get the Type of the item being held
	ObjectType Type() ;
	int SearchType() { return (int) Type(); }

	// operators used for ordering a sorted list in order to
	// have the screen printing performed properly
	int Proceeds(ObjectHolder &oh, const int &iCellx, const int &iCelly, int iIgnoreIndependent=1 );
	int Preceeds(ObjectHolder &oh, const int &iCellx, const int &iCelly, int iIgnoreIndependent=1 );
	long int & x() { return pos.x; }
	long int x(const long int &y);
	long int & y() { return pos.y; }

	// pass the Do() onto the object
	virtual int Do(unsigned long int time, MapMaster *map_master);
	virtual void Serialize(CArchive& ar);
};

#endif
