// LightSource.h  Light Source class


#ifndef _LIGHTSOURCE_H_
#define _LIGHTSOURCE_H_

#include "Point3D.h"
#include "Object.h"

class CDSound;

class LightSource : public Object {
	DECLARE_SERIAL( LightSource )
public:
	enum { LIGHT_SOURCE, TORCH, MAGELIGHT };
	int m_iIntensity, m_iTempIntensity;
	int m_bFlicker;
	int m_iLifetime;  // how long it lasts
	int m_iDerived;
	int m_iBurning;
	int m_iMinRad, m_iMaxRad;
	int m_iCanInteract;
	unsigned long int m_iLastTime;
	virtual int LType() { return LIGHT_SOURCE; }
	enum { NORMAL, LESS_FLICKER, RINGS, SWIRL, STAR };
	int m_iType;
	double m_dFrequency, m_dTime, m_dDecayLength;
	int m_iOn;
	int m_iDelTime;
	CPoint3D m_ptCell, m_ptPos, m_ptTempPos;
	LightSource(CString szName = CString("LightSource"));
	~LightSource();
	LightSource &operator=(const LightSource &ls);
	virtual Object *Duplicate();
	virtual LightSource *GetLightSource() { return this; }
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	//properties
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );

	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos );
	float Intensity( const CPoint3D &pt );
	virtual int UpdateFlicker( const unsigned long int &iTime );
	virtual void Serialize(CArchive& ar);
	virtual int NPCInteract( Player * );
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
		CRect &rScreen, const CPoint3D &ptTrue, int iOpaque = 0 );
	static short int m_iNormal[100][100];
	static void SetNormal();
};

class Torch: public LightSource {
	DECLARE_SERIAL( Torch )
public:
	Torch();
	~Torch();
	virtual int LType() { return TORCH; }
	virtual void Serialize(CArchive& ar);
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	int UpdateFlicker( const unsigned long int &iTime );
	virtual int CreateBitmap();
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
	virtual Image *GetInventoryImage();
	virtual CString GetDesc();

	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Torch, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
private:
	static int m_iCnt;
	static Image m_DDImage, m_DDInventoryImage[2];
	friend class CMainFrame;
};

class MageLight: public LightSource {
	DECLARE_SERIAL( MageLight )
public:
	MageLight( int iSpellNum=0 );
	~MageLight();
	virtual int LType() { return MAGELIGHT; }
	virtual void Serialize(CArchive& ar);
	virtual int CreateBitmap();
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
	virtual Image *GetInventoryImage();
	unsigned long int m_iSpellNum;
	int m_iRemoving;
private:
	static Image m_DDInventoryImage;
	friend class CMainFrame;
};

class Candle: public LightSource {
	DECLARE_SERIAL( Candle )
public:
	Candle();
	~Candle();
	virtual void Serialize(CArchive& ar);
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	int UpdateFlicker( const unsigned long int &iTime );
	virtual int CreateBitmap();
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
	virtual Image *GetInventoryImage();
	virtual CString GetDesc();
private:
	static Image m_DDImage, m_DDInventoryImage[2];
	friend class CMainFrame;
};

class Hearth: public LightSource {
	DECLARE_SERIAL( Hearth )
public:
	Hearth();
	~Hearth();
	virtual void Serialize(CArchive& ar);
	int UpdateFlicker( const unsigned long int &iTime );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor

	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Hearth, st_AllSounds }; // SOUNDS
	CDSound *m_pSound[st_AllSounds];
private:
	static Image m_DDImage;
	static Image m_DDObstacle;
	friend class CMainFrame;
};

class FloatingLight: public LightSource {
	DECLARE_SERIAL( FloatingLight )
public:
	FloatingLight();
	~FloatingLight();
	virtual void Serialize(CArchive& ar);
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	int UpdateFlicker( const unsigned long int &iTime );

	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_FloatLight, st_AllSounds=4 }; // SOUNDS
	static int m_pVol[st_AllSounds];
	static CDSound *m_pSound[st_AllSounds];
	static Object *m_pSoundObject[st_AllSounds];
	static int m_iCnt;
	virtual int StopPlaying() { return m_iSoundIndex = -1;}
	int m_iSoundIndex;
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class CampFire: public LightSource {
	DECLARE_SERIAL( CampFire )
public:
	CampFire();
	~CampFire();
	virtual void Serialize(CArchive& ar);
	int UpdateFlicker( const unsigned long int &iTime );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor

	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Campfire, st_AllSounds }; // SOUNDS
	CDSound *m_pSound[st_AllSounds];
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Brazier: public LightSource {
	DECLARE_SERIAL( Brazier )
public:
	Brazier();
	~Brazier();
	virtual void Serialize(CArchive& ar);
	virtual int CreateBitmap();
	int UpdateFlicker( const unsigned long int &iTime );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor

	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Brazier, st_AllSounds=4 }; // SOUNDS
	static int m_pVol[st_AllSounds];
	static CDSound *m_pSound[st_AllSounds];
	static Object *m_pSoundObject[st_AllSounds];
	static int m_iCnt;
	virtual int StopPlaying() { return m_iSoundIndex = -1;}
	int m_iSoundIndex;
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class DarkPillar: public LightSource {
	DECLARE_SERIAL( DarkPillar )
public:
	DarkPillar();
	~DarkPillar();
	virtual void Serialize(CArchive& ar);
	int UpdateFlicker( const unsigned long int &iTime );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class WallTorch: public LightSource {
	DECLARE_SERIAL( WallTorch )
public:
	WallTorch();
	~WallTorch();
	virtual void Serialize(CArchive& ar);
	int UpdateFlicker( const unsigned long int &iTime );
	virtual int CreateBitmap();
	virtual int CanInteract() { return m_iCanInteract; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Lightning: public LightSource {
	DECLARE_SERIAL( Lightning )
public:
	Lightning();
	~Lightning();
	virtual void Serialize(CArchive& ar);
	int UpdateFlicker( const unsigned long int &iTime );
	virtual int CreateBitmap();
	unsigned long int m_iInitTime;

	virtual int BoomSound() { return PlaySound( 0, 5 ); }
	static CDSound *m_pSound[5];
	virtual CDSound **GetSound() { return m_pSound; }
	void ScrambleSounds();
	static int m_iCnt;
private:
	CObList m_PlayersHit;
	static Image m_DDImage;
	friend class CMainFrame;

};

class Candelabra: public LightSource {
	DECLARE_SERIAL( Candelabra )
public:
	Candelabra();
	~Candelabra();
	virtual void Serialize(CArchive& ar);
	int UpdateFlicker( const unsigned long int &iTime );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

class Candelabra2: public LightSource {
	DECLARE_SERIAL( Candelabra2 )
public:
	Candelabra2();
	~Candelabra2();
	virtual void Serialize(CArchive& ar);
	int UpdateFlicker( const unsigned long int &iTime );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
private:
	static Image m_DDImage;
	friend class CMainFrame;
};

#endif