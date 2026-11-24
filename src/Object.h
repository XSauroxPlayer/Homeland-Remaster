#ifndef _OBJECT_H_
#define _OBJECT_H_

#include <afx.h>
#include "bitmap.h"

#define LAND_OBJECT 0x01
#define WATER_OBJECT 0x02
#define MISSILE_OBJECT 0x04
#define ANYWHERE_OBJECT 0x0F

#define DRAWOPAQUE 0x01
#define DRAWTRANSPARENT 0x02
#define DRAWHIGHLIGHTED 0x04

#ifdef _DEBUG
//#define STD_NUM_SHADES 1
//#define RED_NUM_SHADES 1
#define STD_NUM_SHADES 4
#define RED_NUM_SHADES 2
#else
#define STD_NUM_SHADES 4
#define RED_NUM_SHADES 2
#endif

enum ObjectType {OBJECT, MEMBER, GROUP, PLAYER, 
	USEABLE, WEAPON, ARMOUR, GOLD, SCENERY, WALL, LAND, BAG, TRAVERSABLE, DRAWBRIDGE, SHIP, MAST, STAIRS,
	TOKEN, TOKEN_TAKER, MAGIC_ACTIVATOR, TELEPORTER, FIRED_MISSILE };
   
enum UseType { NOT_USEABLE, SR, LR, M };

class Image;
class MapMaster;
class Player;
class LightSource;
class ObjectHolder;
class MagicProperties;
class Weapon;
class CBag;
class CDSound;

extern int GetShadeNumber( const CPoint3D &ptTrue, const int &iShades );

class Object;

class CCanUse {
public:
	int m_iError;
	Object *m_pConflict;
	enum { CAN_USE, CONFLICT, NOT_ABLE, UNUSEABLE };
	CCanUse( int iError=CAN_USE, Object *pCon=NULL ) {
		m_iError = iError;
		m_pConflict = pCon;
	}
};

class Object : public CObject {
	DECLARE_SERIAL( Object )
public:
	// weight and value of the object
	// these values may need to be moved as it is not important
	// what the weight of a house is.
	int m_iWeight;
	int m_iValue;
	int m_iKeyNum;
	int m_iUseType;
	int m_iIsRemoveable;
	char m_cWhere;
	int m_iBulkNum;
	BOOL m_bBulkable;
	int m_iInventoryNum;
	ObjectHolder *m_pHolder; // for objects placed on the map... may need to ref. position.
	int m_iOwnedBy;
	virtual void SetOwner( int iOwner ) { m_iOwnedBy = iOwner; }

	MagicProperties *m_pMagicProp;
	int m_iMagicProp;
	void ModifyPlayerMagic( Player * );

	// is the item moveable
	int moveable;

	// the bitmap info
	Image *image, *obstacle;
	int m_iWhichImageX, m_iWhichImageY;
	int m_iHidden;  // a temporary used to mark if that item is hidden
	int Images;
	void SetImage( Image *im );
	void SetImages( Image *im1, Image *im2 );
	virtual int ResetDirectDrawImage();
	virtual void GetImageNum( int &iNumx, int &iNumy );
	virtual void SetImageNum( const int &iNumx, const int &iNumy );
	virtual int IsRemoveable() { return m_iIsRemoveable; }
	virtual void SetRemoveable( const int &iIsRemoveable ) { m_iIsRemoveable = iIsRemoveable; }
	virtual int CanInteract() { return 0; } // whether to highlight the item under mouse cursor
	virtual int IsContainer() { return 0; } // whether the item acts as a container
	virtual CBag *GetBag() { return NULL; }
	int m_iNPCInteract;
	virtual int NPCInteract( Player * );
	virtual void PlayerEquip( Player *pPlayer );

	virtual Image *GetInventoryImage();
	virtual CString GetDesc();
	virtual CString GetMagicDesc();

	// constructors
	Object(CString n="Object");

	// destructor
	virtual ~Object();

	// name of the object in general and this item's specific name
	CString name, special_name;
	virtual void SetName(CString n) { special_name = n; }
	virtual CString GetPriceName( const int &iLen, const double &dMarkup );
	CString GetName() { return name; }
	virtual CString GetSpecialName();
	virtual int GetValue() { return m_iValue; }
	virtual void SetValue( const int &iValue ) { m_iValue = iValue; }
	virtual int GetWeight() { return m_iWeight; }
	virtual void SetWeight( const int &iWeight ) { m_iWeight = iWeight; }
   
	// compare object operator
	virtual int operator==(Object &);
	virtual int operator+=(Object &);
	virtual int operator-=(Object &);
	Object &operator=(const Object &);

	// many, many items will Do things
	virtual int Do(unsigned long int time, MapMaster *map_master);
	virtual int Use( Player *pPlayer = NULL, int iVal = 1 ) { return 0; }
	virtual int UseOn( Player *pUsing = NULL, Object *pUsedOn = NULL ) { return 0; }
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::UNUSEABLE ); 
	}
	virtual int CanUseOn( Object *pObject ) { return 0; }
	virtual int EvaluateUse( Player *pUser ) { return 1; };
	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL ) { return 0; }
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL ) { return -1; }
	virtual int Properties();
	virtual void AddToMap( const CPoint &ptCell, const CPoint &ptPos ) { return; }
	virtual Object *Duplicate();

	// Type of object
	virtual ObjectType Type() { return OBJECT; }
	virtual int SearchType() { return (int) Type(); }

	// drawing & hit testing object
	int m_iShades;
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &ptScreen, 
		CRect &rScreen, const CPoint3D &ptTrue, int iOpaque = 0 );
	virtual int HitTest( CPoint3D &ptTest, int iObstacle = 0 );
	int m_iOnObject; // gives object the responsibility to draw 
	virtual int OnObject() { return m_iOnObject; }
	virtual LightSource *GetLightSource() { return NULL; }

	//properties
	virtual int OnProperties();
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );

	// hit for damage
	enum { NON_MAGIC, EARTH_HIT, FIRE_HIT, AIR_HIT, WATER_HIT, RANDOM_HIT, LIFE_FORCE_HIT, POISON_HIT };
	virtual void Hit(int iDamage, int iHitType=NON_MAGIC, Weapon *pWeapon = NULL);

	virtual void Serialize(CArchive& ar);

	int PlaySound( int iSound, const int &iNumTries, int iLoop=0 );
	int PlaySound( Object *pUser, int iSound, const int &iNumTries, int iLoop=0 );
	int StopSound( int iSound, const int &iNumTries );
	virtual CDSound **GetSound() { return NULL; }
	int PlaySound( int iType, int iNumTries, int &iSoundIndex, Object **pObject, int *pVol );
	virtual int StopPlaying() { return 1;}

protected:
	UINT m_iDelTime, m_iTimeOffset; // time to update image

private:
	static Image m_DDImage;

	friend class CMainFrame;
};

#endif
