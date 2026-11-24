#ifndef _PEVENT_H_
#define _PEVENT_H_

class Player;
class Object;



class ObjectEvent : public CObject {
	DECLARE_SERIAL( ObjectEvent )
public:
	enum {NONE, MOVE, NOTICE, CAST_ATTACK, RECEIVE_ATTACK, CAST_SPELL,
	   CHANGE_IMAGE, TALK, DELAY, SPECIAL };
	// the action which will be performed
	int action;

	// the time the action should be performed
	unsigned long end_time;

	Player *player;
	CPoint pos;
	Object *pObject;

	// compare operator
	int operator==(ObjectEvent &oe) {
      int same = 1;
      if (action != oe.action) same = 0;
      else if (end_time != oe.end_time) same = 0;
      else if (player != oe.player) same = 0;
      else if (pos != oe.pos) same = 0;
      else if (pObject != oe.pObject) same = 0;
      return same;
	}

	// constructors
	ObjectEvent(int ac = NONE, unsigned long t = 0, Player *p = NULL, 
      Object *o = NULL, CPoint po = CPoint(0,0)) { 
      action = ac;  end_time = t;  player = p;  pObject = o;  pos = po;
	}
	ObjectEvent( const ObjectEvent &ob_ev ) { *this = ob_ev; }
	ObjectEvent &operator=(const ObjectEvent &ob_ev) {
      action = ob_ev.action;
      end_time = ob_ev.end_time;
      player = ob_ev.player;
      pObject = ob_ev.pObject;
      pos = ob_ev.pos;
      return *this;
	}
	virtual void Serialize( CArchive &ar );
};

class ObjectEventQueue {
public:

   // number of ObjectEvents which will be stored
   int buffer_size;

   // number of present entries
   int num;

   // pointer to the actual buffer
   ObjectEvent *buffer;

   // constructor
   ObjectEventQueue(int size = 50) {
      num = 0;
      buffer_size = size;
      buffer = new ObjectEvent [ buffer_size ];
   }

   // destructor
   ~ObjectEventQueue();

   // add a new ObjectEvent to the buffer
	int Add(const ObjectEvent &ob_ev);
	int Add(int ac = ObjectEvent::NONE, unsigned long t = 0, Player *p = NULL, 
		Object *o = NULL, CPoint pos = CPoint(0,0)) {
		return Add( ObjectEvent(ac, t, p, o, pos) );
	}

   // get the next event based on time
   int Next(unsigned long time);
   BOOL Empty() { if (num==0) return TRUE; else return FALSE; }

   // Get the next event off the buffer or the next specified event.
   // This could probably be rewritten to be one action with a default.
   // I'm not sure this is being used anywhere.  Think about deleting it.
   ObjectEvent Get();
   ObjectEvent Peek();
   ObjectEvent Get(ObjectEvent);

   // Clear the next of a specified action or all of a specified action.
   // I don't think this is being used anywhere.  Think about deleting it.
   unsigned long Clear(int);
   unsigned long ClearAll(int);
   unsigned long ClearAll(int, Player *pPlayer);

   void ClearAll();

   // Postpone the occurrences of all events in the buffer.  This is
   // used to postpone attacks if one is hit.  
   // it is also being used for the 'pause' effect, but should not be.
   void Delay(const unsigned long &time);
};

#endif
