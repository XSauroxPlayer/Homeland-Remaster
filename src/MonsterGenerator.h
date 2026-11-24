#ifndef _MONSTER_GENERATOR_H_
#define _MONSTER_GENERATOR_H_

#include "object.h"
#include "Keys.h" // for lever

class Group;
class CDSound;

class MonsterGenerator : public Object {
	DECLARE_SERIAL( MonsterGenerator )
public:
	//CString m_szMessage;
	MonsterGenerator(CString n="MonsterGenerator");
	virtual ~MonsterGenerator();
	enum {NORMAL, RESETABLE};
	enum {RELAT, ABSOL};
	int m_iType;
	CPoint m_ptResetTeleport;
	int m_iResetKeyNum;
	int m_iResetTeleport;
	int m_dLevel, m_iRelative;
	int m_iWin, m_iLose;
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	//properties
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );

	virtual int CanInteract() { return 0; } // whether to highlight the item under mouse cursor
	virtual void Serialize( CArchive &ar );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
		CRect &rScreen, const CPoint3D &ptTrue, int iOpaque = 0 );
	Group *m_pGroup;
	Group *m_pNewGroup;
	void Reset( Group *pGrp );
	int PlayerDie( Group *pGrp );
	void Update( Group *pGrp );
private:
	enum { st_Victory, st_Lose, st_AllSounds }; // SOUNDS
	CDSound *m_pSound[st_AllSounds];
};

class Token : public Object {
	DECLARE_SERIAL( Token )
public:
	Token(CString szName = "Token");
	virtual ~Token() {}
	virtual ObjectType Type() { return TOKEN; }
	virtual void Serialize( CArchive &ar );
	virtual int GetWeight() { return m_iWeight * m_iBulkNum; }
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	virtual int Use( Player *pPlayer = NULL, int iVal = 1  );
	virtual int CanUseOn( Object *pObject );
	virtual int UseOn( Player *pUsing = NULL, Object *pUsedOn = NULL );
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
	virtual Image *GetInventoryImage();
private:
	static Image m_DDImage, m_DDInventoryImage;
};

class TokenTaker : public Lever {
	DECLARE_SERIAL( TokenTaker )
public:
	TokenTaker(CString szName = "TokenTaker");
	virtual ~TokenTaker() {}
	virtual ObjectType Type() { return TOKEN_TAKER; }
	virtual void Serialize( CArchive &ar );
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	virtual void SetImageNum( const int &iNumx, const int &iNumy ) {} //override so lever doesn't change images when flipped
private:
	static Image m_DDImage;
};

#endif