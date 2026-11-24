// GameEvent.h : header file
//

#include "Object.h"

enum {UNDEFINED_EVENT, GIVE_EVENT, LEARN_SPELL_EVENT, 
	JOIN_EVENT, ATTACK_EVENT, TALK_EVENT, MOVE_TO_EVENT, 
	CHANGE_DOOR_EVENT, SLEEP_EVENT, DEATH_EVENT, MOVE_PATTERN_EVENT,
	VANISH_EVENT, ACTIVATE_EVENT };

class CGameEvent : public Object {
	DECLARE_SERIAL( CGameEvent )
public:
	int m_iEventNum;
	CString m_szDesc;
	int m_iNextEventNum;
	int m_iOn;
	CGameEvent(CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1 ) {
		m_iEventNum = iEventNum;
		special_name = szDesc;
		m_iNextEventNum = iNextEventNum;
		m_iOn = 0;
	}
	virtual ~CGameEvent();
	virtual CString GetSpecialName() {
		char msg[200];
		sprintf( msg, "[%d] %s", m_iEventNum, special_name );
		return CString( msg );
	}
	virtual int Do() ;
	virtual int EventType() { return UNDEFINED_EVENT; }
 	virtual void Serialize(CArchive &ar);
};

class CAttackEvent : public CGameEvent {
	DECLARE_SERIAL( CAttackEvent )
public:
	int m_iGroup1, m_iGroup2;
	CAttackEvent( CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1, 
		int iGroup1=0, int iGroup2=1 ) :
		CGameEvent( szDesc, iEventNum, iNextEventNum ) {
		m_iGroup1 = iGroup1;
		m_iGroup2 = iGroup2;
	}
	virtual int Do();
	virtual int EventType() { return ATTACK_EVENT; }
 	virtual void Serialize(CArchive &ar);
};


class CTalkEvent : public CGameEvent {
	DECLARE_SERIAL( CTalkEvent )
public:
	int m_iPlayerNum;
	CString m_szNodeName;
	int m_iNow;
	CTalkEvent( CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1,
		int iPlayerNum=0, CString szNodeName = CString(""), int iNow = 0) :
		CGameEvent( szDesc, iEventNum, iNextEventNum ) {
		m_iPlayerNum = iPlayerNum;
		m_szNodeName = szNodeName;
		m_iNow = iNow;
	}
	virtual int Do();
	virtual int EventType() { return TALK_EVENT; }
 	virtual void Serialize(CArchive &ar);
};

class CMoveToEvent : public CGameEvent {
	DECLARE_SERIAL( CMoveToEvent )
public:
	int m_iPlayerNum;
	int m_iTeleport;
	CPoint m_ptCell;
	int m_iStay;
	CMoveToEvent( CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1, 
		int iPlayerNum=0, int iStay=1, CPoint ptCell = CPoint(0,0), int iTeleport = 0 ) :
		CGameEvent( szDesc, iEventNum, iNextEventNum ) {
		m_iPlayerNum = iPlayerNum;
		m_iStay = iStay;
		m_ptCell = ptCell;
		m_iTeleport = iTeleport;
	}
	virtual int Do();
	virtual int EventType() { return MOVE_TO_EVENT; }
 	virtual void Serialize(CArchive &ar);
};

class CMovePatternEvent : public CGameEvent {
	DECLARE_SERIAL( CMovePatternEvent )
public:
	int m_iPlayerNum;
	CMovePatternEvent( CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1, 
		int iPlayerNum=0 ) :
		CGameEvent( szDesc, iEventNum, iNextEventNum ) {
		m_iPlayerNum = iPlayerNum;
	}
	CList<CPoint, CPoint> m_MovePoints;
	virtual int Do();
	int AddPosition( const CPoint &pt );
	virtual int EventType() { return MOVE_PATTERN_EVENT; }
 	virtual void Serialize(CArchive &ar);
};

class CSleepEvent : public CGameEvent {
	DECLARE_SERIAL( CSleepEvent )
public:
	int m_iPlayerNum;
	int m_iSleepLevel;
	CSleepEvent( CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1, 
		int iPlayerNum=0, int iSleepLevel=1 ) :
		CGameEvent( szDesc, iEventNum, iNextEventNum ) {
		m_iPlayerNum = iPlayerNum;
		m_iSleepLevel = iSleepLevel;
	}
	virtual int Do();
	virtual int EventType() { return SLEEP_EVENT; }
 	virtual void Serialize(CArchive &ar);
};

class CActivateEvent : public CGameEvent {
	DECLARE_SERIAL( CActivateEvent )
public:
	int m_iPlayerNum;
	int m_iActivate;
	CActivateEvent( CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1, 
		int iPlayerNum=0, int iActivate=1 ) :
		CGameEvent( szDesc, iEventNum, iNextEventNum ) {
		m_iPlayerNum = iPlayerNum;
		m_iActivate = iActivate;
	}
	virtual int Do();
	virtual int EventType() { return ACTIVATE_EVENT; }
 	virtual void Serialize(CArchive &ar);
};

class CDeathEvent : public CGameEvent {
	DECLARE_SERIAL( CDeathEvent )
public:
	int m_iPlayerNum;
	CDeathEvent( CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1, 
		int iPlayerNum=0 ) :
		CGameEvent( szDesc, iEventNum, iNextEventNum ) {
		m_iPlayerNum = iPlayerNum;
	}
	virtual int Do();
	virtual int EventType() { return DEATH_EVENT; }
 	virtual void Serialize(CArchive &ar);
};

class CVanishEvent : public CGameEvent {
	DECLARE_SERIAL( CVanishEvent )
public:
	int m_iPlayerNum;
	CVanishEvent( CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1, 
		int iPlayerNum=0 ) :
		CGameEvent( szDesc, iEventNum, iNextEventNum ) {
		m_iPlayerNum = iPlayerNum;
	}
	virtual int Do();
	virtual int EventType() { return VANISH_EVENT; }
 	virtual void Serialize(CArchive &ar);
};

class CChangeDoorEvent : public CGameEvent {
	DECLARE_SERIAL( CChangeDoorEvent )
public:
	int m_iKeyNum;
	int m_iSignal;
	CChangeDoorEvent( CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1, 
		int iKeyNum=0, int iSignal=0 ) :
		CGameEvent( szDesc, iEventNum, iNextEventNum ) {
		m_iKeyNum = iKeyNum;
		m_iSignal = iSignal;
	}
	virtual int Do();
	virtual int EventType() { return CHANGE_DOOR_EVENT; }
 	virtual void Serialize(CArchive &ar);
};

class CGiveEvent : public CGameEvent {
	DECLARE_SERIAL( CGiveEvent )
public:
	int m_iKeyNum; // number for object
	int m_iGivePlayerNum; // number for player who has object
	int m_iReceivePlayerNum; // number for player who gets object
	CGiveEvent( CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1, 
		int iKeyNum=-1, int iGivePlayerNum=0, int iReceivePlayerNum=0 ) :
		CGameEvent( szDesc, iEventNum, iNextEventNum ) {
		m_iKeyNum = iKeyNum;
		m_iGivePlayerNum = iGivePlayerNum;
		m_iReceivePlayerNum = iReceivePlayerNum;
	}
	virtual int Do();
	virtual int EventType() { return GIVE_EVENT; }
 	virtual void Serialize(CArchive &ar);
};

class CJoinEvent : public CGameEvent {
	DECLARE_SERIAL( CJoinEvent )
public:
	int m_iPlayerNum; 
	int m_iGroupNum; 
	CJoinEvent( CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1, 
		int iPlayerNum=0, int iGroupNum=0 ) :
		CGameEvent( szDesc, iEventNum, iNextEventNum ) {
		m_iPlayerNum = iPlayerNum;
		m_iGroupNum = iGroupNum;
	}
	virtual int Do();
	virtual int EventType() { return JOIN_EVENT; }
 	virtual void Serialize(CArchive &ar);
};

class CLearnSpellEvent : public CGameEvent {
	DECLARE_SERIAL( CLearnSpellEvent )
public:
	int m_iPlayerNum; 
	Object *m_pSpell;
	CLearnSpellEvent( CString szDesc = CString(""), int iEventNum=0, int iNextEventNum=-1, 
		int iPlayerNum=0, Object *pSpell=NULL ) ;
	~CLearnSpellEvent() { if (m_pSpell != NULL) delete m_pSpell; }
	virtual int Do();
	virtual int EventType() { return LEARN_SPELL_EVENT; }
 	virtual void Serialize(CArchive &ar);
};


