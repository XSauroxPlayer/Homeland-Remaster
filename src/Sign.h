#ifndef _SIGNS_H_
#define _SIGNS_H_

class Sign : public Object {
	DECLARE_SERIAL( Sign )
public:
	Sign(CString n="Sign");
	virtual ~Sign() ;
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Book : public Object {
	DECLARE_SERIAL( Book )
public:
	//CString m_szMessage;
	CString MessageNodeName;
	CString m_szMessageFileName;
	CObList m_Items;
	CString m_szBitmapFileName;
	int m_iRandSeed;
	Book(CString n="Book");
	virtual ~Book();
	virtual int Use( Player *pPlayer = NULL, int iVal = 1  );
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	//properties
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );

	virtual Image *GetInventoryImage();
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
	static Image m_DDImage[2], m_DDInventoryImage;
private:
};

class Letter : public Book {
	DECLARE_SERIAL( Letter )	
public:
	Letter(CString n="Letter");
	virtual ~Letter();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	friend Book;
};

class Whistle : public Book {
	DECLARE_SERIAL( Whistle )
public:
	Whistle(CString n="Whistle");
	virtual ~Whistle();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual Image *GetInventoryImage();
private:
	static Image m_DDImage, m_DDInventoryImage;
	friend class CMainFrame;
};


class Picture : public Book {
	DECLARE_SERIAL( Picture )
public:
	Picture(CString n="Picture");
	Picture &operator=(const Picture &picture);
	virtual ~Picture();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual Object *Duplicate();
	void SetImage( const int &iWhich );
private:
	int m_iWhichImage;
	static Image m_DDImage[7];
	friend class CMainFrame;
};


class Altar: public Book {
	DECLARE_SERIAL( Altar )
public:
	Altar() ;
	virtual ~Altar() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	void SetImageNum( const int &iNumx, const int &iNumy );
	void GetImageNum( int &iNumx, int &iNumy );
	virtual int RemoveBitmap();
private:
	enum { LOL, DEAD, DRUID, EGG, TREE };
	int m_iAltarType;
	static Image m_DDImageLOL, m_DDImageDead, m_DDImageDruid, m_DDImageEgg, m_DDImageTree;
	friend class CMainFrame;
};


class Gong: public Book {
	DECLARE_SERIAL( Gong )
public:
	Gong() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};


class StatueBow: public Book {
	DECLARE_SERIAL( StatueBow )
public:
	StatueBow() ;
	virtual ~StatueBow() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual void Hit(int iDamage, int iHitType=NON_MAGIC, Weapon *pWeapon = NULL);
	virtual void SetImageNum( const int &iNumx, const int &iNumy );
	virtual int RemoveBitmap();
private:
	int m_iStatueType;
	enum { HUMAN, REAP, LOL };
	static Image m_DDImage, m_DDImageReap, m_DDImageLOL;
	friend class CMainFrame;
};


class StatueDragon: public Book {
	DECLARE_SERIAL( StatueDragon )
public:
	StatueDragon() ;
	~StatueDragon() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};

class StatueChangeling: public Book {
	DECLARE_SERIAL( StatueChangeling )
public:
	StatueChangeling() ;
	~StatueChangeling() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};


class StatueArcher: public Book {
	DECLARE_SERIAL( StatueArcher )
public:
	StatueArcher() ;
	~StatueArcher() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};


class StatueUg: public Book {
	DECLARE_SERIAL( StatueUg )
public:
	StatueUg() ;
	~StatueUg() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};


class StatueIceBrother: public Book {
	DECLARE_SERIAL( StatueIceBrother )
public:
	StatueIceBrother() ;
	~StatueIceBrother() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};


class StatueSnowCat: public Book {
	DECLARE_SERIAL( StatueSnowCat )
public:
	StatueSnowCat() ;
	~StatueSnowCat() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};


class StatueAxeor: public Book {
	DECLARE_SERIAL( StatueAxeor )
public:
	StatueAxeor() ;
	~StatueAxeor() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};


class StatueDancer: public Book {
	DECLARE_SERIAL( StatueDancer )
public:
	StatueDancer() ;
	~StatueDancer() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};


class StatueMelcor: public Book {
	DECLARE_SERIAL( StatueMelcor )
public:
	StatueMelcor() ;
	~StatueMelcor() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual void Hit(int iDamage, int iHitType=NON_MAGIC, Weapon *pWeapon = NULL);
private:
	static Image m_DDImage;
};


class StatueSacrifice: public Book {
	DECLARE_SERIAL( StatueSacrifice )
public:
	StatueSacrifice() ;
	~StatueSacrifice() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};


class ComputerDesk: public Book {
	DECLARE_SERIAL( ComputerDesk )
public:
	ComputerDesk() ;
	~ComputerDesk() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
};


class Fountain: public Book {
	DECLARE_SERIAL( Fountain )
public:
	Fountain() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	static Image m_DDObstacle;
	friend class CMainFrame;
};


class Forge: public Book {
	DECLARE_SERIAL( Forge )
public:
	Forge() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};


class Sulpher: public Book {
	DECLARE_SERIAL( Sulpher )
public:
	Sulpher() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};


class Clock: public Object {
	DECLARE_SERIAL( Clock )
public:
	Clock() ;
	~Clock() ;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	virtual CString GetSpecialName();

	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	virtual int Do(unsigned long int, MapMaster * ) { ClockSound(); return 0; }
	virtual int ClockSound( Weapon *pWeap = NULL ) { return PlaySound( st_Clock, 1, 1 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Clock, st_AllSounds }; // SOUNDS
	CDSound *m_pSound[st_AllSounds];
private:
	static Image m_DDImage;
	static Image m_DDObstacle;
	friend class CMainFrame;
};


class Hourglass: public Object {
	DECLARE_SERIAL( Hourglass )
public:
	Hourglass() ;
	virtual void Serialize( CArchive &ar );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual CString GetSpecialName();
	virtual Image *GetInventoryImage() { return &m_DDInventoryImage; }
private:
	static Image m_DDImage;
	static Image m_DDInventoryImage;
	friend class CMainFrame;
};


class Void: public Book {
	DECLARE_SERIAL( Void )
public:
	Void() ;
	~Void() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor

	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	virtual int Do(unsigned long int, MapMaster * ) ;
	virtual int VoidSound( Weapon *pWeap = NULL ) { return PlaySound( st_Void, 1, 1 ); }
	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Void, st_AllSounds }; // SOUNDS
	CDSound *m_pSound[st_AllSounds];
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

#endif
