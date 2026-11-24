#ifndef _MEMBER_H_
#define _MEMBER_H_

#include "Point3D.h"
#include "Object.h"

enum AttackModeOptions { ASSAULT_AMO, MOVE_AMO, DEFEND_AMO };

class Group;
class Player;
class Info;
class ObjectEvent;
class MapMaster;

// attack goals
#define KILL 0
#define CAPTURE 1


class Member:public Object {
	DECLARE_SERIAL( Member )
public:
	//int RootGroup; // Locals, LocalFriends, LocalEnemies, etc...
	Group *Parent;
	int m_iInGroup;
	int m_iHPTot, m_iHPRem;
	CPoint3D pos;
	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	int attack_goal, incapacitated;
	BOOL m_bRandomEncounter;

	// hostile is bool, attack options are defined above
	int attack_option, hostile;
	Member *prisoner;
	Member(CString name="Member") ;
	virtual ~Member();
	virtual ObjectType Type() { return Object::Type(); }
	virtual double Attack(Group *) { return 0.0; }
	virtual double Evaluate(Member *) { return 0.0; }
	virtual int Do(unsigned long int, MapMaster * ) { return 0; }
	virtual int CheckStatus() { return 0; }
	virtual int Amount() { return 0; }
	virtual double Experience() { return 0.0; }
	virtual void Serialize(CArchive &ar);
private:
};


#endif
