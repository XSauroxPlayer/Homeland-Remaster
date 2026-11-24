#include "stdafx.h"
#include "Homeland.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 

#include "object.h"
#include "bitmap.h"

#include "member.h"
#include "pevent.h"


IMPLEMENT_SERIAL( ObjectEvent, CObject, 1 );

void ObjectEvent::Serialize( CArchive &ar ) {
	CObject::Serialize( ar );

	if (ar.IsStoring()) {
	} else {
	}
}

int ObjectEventQueue::Add(const ObjectEvent &ob_ev) {
	for (int i=0; i<=num; i++) {
		if (ob_ev.end_time < buffer[i].end_time || i==num) {
			num++;
			if (num > buffer_size) {
				num = buffer_size;
				char msg[80];
				sprintf(msg, "Surpassed event buffer of size %d", buffer_size);
				AfxMessageBox( msg );
				for (int k=0; k<num-1; k++) {
					char msg[80];
					sprintf(msg, "%d %d I%u", k, int(buffer[k].action), int(buffer[i].end_time) );
					AfxMessageBox( msg );
				}
				return 0;
			}
			for (int j=num-1; j>i; j--)
				buffer[j] = buffer[j-1];
			buffer[i] = ob_ev;
			break;
		}
	}
	return 1;
}
	    
int ObjectEventQueue::Next(unsigned long time) {
	if (buffer[0].end_time < time && num) return 1;
	else return 0;
}
	    
ObjectEvent ObjectEventQueue::Get() {
	ObjectEvent ob_ev = buffer[0];
	for (int i=0; i<num; i++)
		buffer[i] = buffer[i+1];
	num--;
	return ob_ev;
}

ObjectEvent ObjectEventQueue::Peek() {
	return buffer[0];
}

void ObjectEventQueue::Delay(const unsigned long &time) {
	for (int i=0; i<num; i++)
		if (buffer[i].end_time > 0)
			buffer[i].end_time += time;
}

ObjectEvent ObjectEventQueue::Get(ObjectEvent oe) {
	ObjectEvent ob_ev;
	for (int i=0; i<num; i++) {
		if (buffer[i] == oe) {
			ob_ev = buffer[i];
			break;
		}
	}
	for (; i<num; i++) buffer[i] = buffer[i+1];
	num--;
	return ob_ev;
}

unsigned long ObjectEventQueue::Clear(int ac) {
	unsigned long latest_time = 0;
	for (int i=0; i<num; i++) {
		if (buffer[i].action == ac) {
			latest_time = max(buffer[i].end_time, latest_time) ;
		for (int j=i; j<num; j++)
		    buffer[j] = buffer[j+1];
		num--;
		break;
		}
	}
	return latest_time;
}
    
unsigned long ObjectEventQueue::ClearAll(int ac) {
	unsigned long latest_time = 0;
	for (int i=0; i<num; i++) {
		if (buffer[i].action == ac) {
			latest_time = max(buffer[i].end_time, latest_time);
			for (int j=i; j<num; j++)
				buffer[j] = buffer[j+1];
			num--;
		}
	}
	return latest_time;
}

unsigned long ObjectEventQueue::ClearAll(int ac, Player *pPlayer) {
	unsigned long latest_time = 0;
	for (int i=0; i<num; i++) {
		if (buffer[i].action == ac && buffer[i].player == pPlayer) {
			latest_time = max(buffer[i].end_time, latest_time);
			for (int j=i; j<num; j++)
				buffer[j] = buffer[j+1];
			num--;
		}
	}
	return latest_time;
}

void ObjectEventQueue::ClearAll() {
	num = 0;
}

ObjectEventQueue::~ObjectEventQueue() {
	// spells are duplicated, so we'd better delete them upon death
	for (int i=0; i<num; i++) {
		/*
		if (buffer[i].action == ObjectEvent::CAST_SPELL) {
			delete buffer[i].pObject; 
		}
		*/
	}
	
	// delete the buffer too
	delete[] buffer;
}



