#ifndef _KEYS_H_
#define _KEYS_H_

class KeyStorage: public CObject {
	DECLARE_SERIAL( KeyStorage )
public:
	int m_iKeyNum;
	CString m_szDesc;
	CObList Attachments;
	virtual void Serialize(CArchive& ar);
};

#include "Object.h" 

class Key: public Object {
	DECLARE_SERIAL( Key )
public:
	// name gets passed on from Object
	Key( CString n="Key" );
	virtual ~Key();
	virtual void Serialize(CArchive& ar);
	virtual int Use( Player *pPlayer = NULL, int iVal = 1  );
	virtual int UseOn( Player *pUsing = NULL, Object *pUsedOn = NULL );
	//properties
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	virtual int CanUseOn( Object *pObject );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();

	virtual int LockedSound() { return PlaySound( st_Locked, 1 ); }
	virtual int UnlockSound() { return PlaySound( st_Unlock, 1 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { 	st_Locked, st_Unlock, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	static int m_iCnt;
private:
	static Image m_DDImage, m_DDInventoryImage;
};

class Lever: public Key {
	DECLARE_SERIAL( Lever )
public:
	enum { DOWN=0, UP=1, FLIP=2 };
	Lever( CString n="Lever" );
	virtual ~Lever() {};
	int m_iState, m_iUpSignal, m_iDownSignal;
	int m_iKeyTriggerNum; // this is whom gets triggered
	BOOL m_bJammed; // whether its jammed
	int m_iAccumulator, m_iAccumulatorTrigger; // lever won't trigger until accumulator is at correct value
	int ChangeState( const int &s );
	virtual void Serialize(CArchive& ar);
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	//properties
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};


#define MAX_SIGNAL 20
class StateMachine: public Key {
	DECLARE_SERIAL( StateMachine )
public:
	StateMachine( CString n="StateMachine" );
	virtual ~StateMachine() {};
	int m_iState;
	int m_iKeyTriggerNum; // this is whom gets triggered
	int m_iResetKey;
	int m_iResetSignal;
	int m_iNextSignal[ MAX_SIGNAL ]; // a sequence of up to 20
	virtual void Serialize(CArchive& ar);
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	//properties
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	//virtual int CreateBitmap();
private:
	int m_iResetting;
	//static Image m_DDImage;
};

#endif
