#ifndef _H_PLAYER_MOVE_
#define _H_PLAYER_MOVE_

enum PlayerMoveType { PLAYER_MOVE, PLAYER_MOVE_TO };

class PlayerMove : public CObject {
	DECLARE_SERIAL( PlayerMove )
public:
	virtual int Type() { return PLAYER_MOVE; };
	virtual CString GetDesc() { return CString("PlayerMove"); }
	virtual void Serialize( CArchive &ar );
};

class PlayerMoveTo : public PlayerMove {
	DECLARE_SERIAL( PlayerMoveTo )
public:
	int x, y;
	PlayerMoveTo( int iX=0, int iY=0 ) { x = iX, y = iY; }
	virtual CString GetDesc() ;
	virtual int Type() { return PLAYER_MOVE_TO; };
	virtual void Serialize( CArchive &ar );
};

#endif