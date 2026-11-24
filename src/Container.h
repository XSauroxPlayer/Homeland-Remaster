#ifndef _CONTAINERS_H_
#define _CONTAINERS_H_

#include "Objects.h"
#include "Bitmap.h"

class CBag;

class Container : public Scenery {
	DECLARE_SERIAL( Container )
public:
	CBag *m_pBag;
	int m_iLocked;
	Container(CString n="Container");
	virtual ~Container();
	virtual void Serialize( CArchive &ar );
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	CObList &GetItems();
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	virtual int IsContainer() { return 1; } // whether the item acts as a container
	virtual CBag *GetBag() { return m_pBag; }

	virtual int LockedSound() { return PlaySound( st_Locked, 1 ); }
	virtual int UnlockSound() { return PlaySound( st_Unlock, 1 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { 	st_Locked, st_Unlock, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
	static int m_iCnt;
};


class Chest : public Container {
	DECLARE_SERIAL( Chest )
public:
	Chest();
	virtual ~Chest() { }
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	static Image m_DDObstacle;
	friend class CMainFrame;
};


class Coffin : public Container {
	DECLARE_SERIAL( Coffin )
public:
	Coffin();
	virtual ~Coffin() { }
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	static Image m_DDObstacle;
	friend class CMainFrame;
};

class Barrel : public Container {
	DECLARE_SERIAL( Barrel )
public:
	int m_bRainBarrel;
	Barrel();
	virtual ~Barrel() { }
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class DrakeNest : public Container {
	DECLARE_SERIAL( DrakeNest )
public:
	DrakeNest();
	virtual ~DrakeNest() { }
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class HighBoy : public Container {
	DECLARE_SERIAL( HighBoy )
public:
	HighBoy();
	virtual ~HighBoy() { }
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

#endif
