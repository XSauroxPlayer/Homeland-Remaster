#ifndef _USEABLE_H_
#define _USEABLE_H_

class Useable : public Object { 
	DECLARE_SERIAL( Useable )
public: 
	CObList manipulators; 
	Useable(CString name="Useable"):Object(name) { moveable = 1; }
	virtual ~Useable() {
		while (!manipulators.IsEmpty()) delete manipulators.RemoveTail();
	} 
	virtual ObjectType Type() { return USEABLE; } 
	virtual ObjectType UType() { return USEABLE; } 
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
}; 

#endif


