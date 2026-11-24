#ifndef _GROUP_H_
#define _GROUP_H_

#include "member.h"
#include "Point3D.h"

enum GroupType {STANDARD, GOB_NIGHTRUN, MASS_GOBLIN_ASSAULT, 
   STANDARD_DEFENSE_ONE };

class Group;
class Player;
class ObjectEvent;
class MapMaster;

class Group: public Member {
	DECLARE_SERIAL( Group )
public:
	BOOL FindItem(Object *& pObj, Player *& pPlayer, CString& name, int iSearch);
	int strategy;
	Player *m_pLeader;
	int m_iLeader;
	CObList member;
	POSITION mem_pos;
	Group(CString name="Group");
	Group( const Group &grp );
	Group &operator=(const Group &grp );
	virtual Object *Duplicate();
	Group &AddMember(Member *mem);
	Group &AddMemberLast(Member *mem);
	Group &RemoveMember(Member *mem);
	void AddToMap( CPoint pt, int iFirst = 1 );
	virtual int PassBack(int change = 0);
	virtual ~Group();
	void MoveToGroup(Group &grp, Member *mem);
	virtual int GetCount();
	virtual int Status() { return m_iHPRem ; }
	virtual int CheckStatus();
	virtual ObjectType Type() { return GROUP;}
	virtual GroupType GType() { return STANDARD;}
	virtual double Attack(Group *grp);
	POSITION GetHeadPosition() { return member.GetHeadPosition();}
	Member * GetNext( POSITION &pos ) { return (Member *) member.GetNext( pos ); }
	Member * GetAt( POSITION &pos ) { return (Member *) member.GetAt( pos ); }
	Member * RemoveHead() { return (Member *) member.RemoveHead(); }
	int IsEmpty() { return member.IsEmpty(); }
	int Find( Member *m );
	void Delete_Entries();
	virtual double Evaluate(Member *);
	virtual int Do(unsigned long time, MapMaster *map_master);
	CPoint GetLeaderPosition(Player *pPlayer);
	virtual void Hit(const double &) { }
	virtual int Amount();
	virtual double Experience();
	int IsUsingVisibleMagic();
	int SetHostile(const int &h, Member *to_attack);
	int DistributeEvent(ObjectEvent &ob);
	int DistributeDefaultAction(int ac);

	void GetPlayers( CObList & );

	int IsInvisible();
	int CanSeeInvisible();

 	virtual void Serialize(CArchive &ar);

	CRect BoundingBox;
	void CalcBoundingBox();
	int m_iGroupNum;
	void AddToGroupArray( int which = -1 );

	int ActivelySearch(Player *pPlayerSearching); 
private:
};

#endif
