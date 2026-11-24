#ifndef _ARMOUR_H_
#define _ARMOUR_H_

enum PartType {NOPART, ALL, MANIPULATOR, HUMANOIDHEAD, HUMANOIDNECK, HUMANOIDCHEST,
   HUMANOIDHANDS, HUMANOIDLEGS, HUMANOIDFEET, 
   HUMANOIDBACK, HUMANOIDSHIELD, HUMANOIDFINGERL, HUMANOIDFINGERR, DOGHEAD, DOGBODY};

class BodyPart : public CObject {
public:
	PartType part;
	BodyPart( PartType pt = NOPART ) { part = pt; }
};

extern Object * GetArmour( int atype );


class Armour : public Useable {
	DECLARE_SERIAL( Armour )
public:
	enum { CLOTH, LEATHER, SNAKESKIN, SCALE, CHAIN, PLATE, ALL_ARMOURS };

	enum {NOARMOUR, IA1, IA2, IA3, IA4, IA5,
		SHIRT, LEGGINGS, BOOTS, GLOVES, HELM, CAPE,
		SHIELD, DOGGIE, AMULET, RING };

	Armour(int iSpeed = 100, int iDamageAbsorption = 1, PartType pt = ALL, 
		CString n=CString("Armour"), int iMat = 0) ;
	Armour &operator=(const Armour &armour);
	~Armour() {}
	virtual PartType Covers() { return part; }
	virtual ObjectType UType() { return ARMOUR; }
	virtual int AType() { return NOARMOUR; }
	virtual int SearchType() { return (int) AType(); }
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize( CArchive &ar );
	virtual Object *Duplicate();
	virtual void SetValue( const int &iValue ) { m_iModified = 1;  m_iValue = iValue; }
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
	int m_iSpeed;
	int m_iDamageAbsorption;
	PartType part;
	int m_iMaterial;
	int m_iModified;
	virtual CString GetDesc();
	virtual void GetImageNum( int &iNumx, int &iNumy );
};

class IntrinsicArmour : public Armour {
	DECLARE_SERIAL( IntrinsicArmour )
	int atype;
public:
	IntrinsicArmour(int at=IA1, int s = 100, int d = 100, 
		PartType pt = ALL, CString n=CString("Armour") ) ;
	virtual int AType() { return atype; }
	virtual void Serialize( CArchive &ar );
};

class Shield : public Armour {
	DECLARE_SERIAL( Shield )
public:
	Shield( int iMat = 0 ) ;
	virtual ~Shield() { RemoveBitmap(); }
	enum { SMALL_WOOD, LARGE_WOOD, SNAKESKIN, SMALL_METAL, LARGE_METAL };
	virtual ObjectType Type() { return USEABLE; }
	virtual ObjectType UType() { return ARMOUR; }
	virtual int AType() { return SHIELD; }
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
private:
	static Image m_DDImage, m_DDInventoryImage[ ALL_ARMOURS ];
};

class Shirt : public Armour {
	DECLARE_SERIAL( Shirt )
public:
	Shirt( int iMat = 0 ) ; 
	virtual ~Shirt() { RemoveBitmap(); }
	virtual int AType() { return SHIRT; }
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
	static Image m_DDImage, m_DDInventoryImage[ ALL_ARMOURS ];
private:
};

class HeartOfIce : public Shirt {
	DECLARE_SERIAL( HeartOfIce )
public:
	HeartOfIce() ; 
	virtual void Serialize( CArchive &ar );
	virtual void SetMaterial( const int &iMat );
};

class Leggings : public Armour {
	DECLARE_SERIAL( Leggings )
public:
	Leggings( int iMat = 0 ) ; 
	virtual ~Leggings() { RemoveBitmap(); }
	virtual int AType() { return LEGGINGS; }
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
	static Image m_DDImage, m_DDInventoryImage[ ALL_ARMOURS ];
private:
};

class HotPants : public Leggings {
	DECLARE_SERIAL( HotPants )
public:
	HotPants() ; 
	virtual void Serialize( CArchive &ar );
	virtual void SetMaterial( const int &iMat );
};

class Boots : public Armour {
	DECLARE_SERIAL( Boots )
public:
	Boots( int iMat = 0 ) ;
	virtual ~Boots() { RemoveBitmap(); }
	virtual int AType() { return BOOTS; }
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
	static Image m_DDImage, m_DDInventoryImage[ ALL_ARMOURS ];
private:
};

class Grounders : public Boots {
	DECLARE_SERIAL( Grounders )
public:
	Grounders() ; 
	virtual void Serialize( CArchive &ar );
	virtual void SetMaterial( const int &iMat );
};

class DancingShoes : public Boots {
	DECLARE_SERIAL( DancingShoes )
public:
	DancingShoes() ; 
	virtual void Serialize( CArchive &ar );
	virtual void SetMaterial( const int &iMat );
};

class Helm : public Armour {
	DECLARE_SERIAL( Helm )
public:
	Helm( int iMat = 0 ) ;
	virtual ~Helm() { RemoveBitmap(); }
	virtual int AType() { return HELM; }
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
	static Image m_DDImage, m_DDInventoryImage[ ALL_ARMOURS ];
};

class HelmOfInsightMinor : public Helm {
	DECLARE_SERIAL( HelmOfInsightMinor )
public:
	HelmOfInsightMinor() ; 
	virtual void Serialize( CArchive &ar );
	virtual void SetMaterial( const int &iMat );
};

class HelmOfInsightMajor : public Helm {
	DECLARE_SERIAL( HelmOfInsightMajor )
public:
	HelmOfInsightMajor() ; 
	virtual void Serialize( CArchive &ar );
	virtual void SetMaterial( const int &iMat );
};

class Gloves : public Armour {
 	DECLARE_SERIAL( Gloves )
public:
	Gloves( int iMat = 0 ) ;
	virtual ~Gloves() { RemoveBitmap(); }
	virtual int AType() { return GLOVES; }
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
	static Image m_DDImage, m_DDInventoryImage[ ALL_ARMOURS ];
private:
};

class GlovesOfPower : public Gloves {
	DECLARE_SERIAL( GlovesOfPower )
public:
	GlovesOfPower() ; 
	virtual void Serialize( CArchive &ar );
	virtual void SetMaterial( const int &iMat );
};

class Doggie : public Armour {
 	DECLARE_SERIAL( Doggie )
public:
	Doggie( int iMat = 0 ) ;
	virtual int AType() { return DOGGIE; }
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	static Image m_DDImage;
};

class DragonArmour : public Doggie {
	DECLARE_SERIAL( DragonArmour )
public:
	DragonArmour() ; 
	virtual void Serialize( CArchive &ar );
	virtual void SetMaterial( const int &iMat );
};

class Cape : public Armour {
	DECLARE_SERIAL( Cape )
public:
	Cape( int iMat = 0 ) ;
	virtual int AType() { return CAPE; }
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
private:
	static Image m_DDImage;
};

class Amulet : public Armour {
	DECLARE_SERIAL( Amulet )
public:
	enum { NECKLACE, AMULET_OF_PROTECTION, NECKLACE2, NECKLACE3, ALL_AMULETS };
	Amulet( int iMat = 0 ) ;
	virtual ~Amulet() { RemoveBitmap(); }
	virtual int AType() { return AMULET; }
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
private:
	static Image m_DDImage, m_DDInventoryImage[ ALL_AMULETS ];
};

class Ring : public Armour {
	DECLARE_SERIAL( Ring )
public:
	enum { RING, RING_OF_PROTECTION, ALL_RINGS };
	Ring( int iMat = 0 ) ;
	virtual ~Ring() { RemoveBitmap(); }
	virtual int AType() { return Armour::RING; }
	virtual void SetMaterial( const int &iMat );
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual Image *GetInventoryImage();
	virtual int RemoveBitmap();
private:
	static Image m_DDImage, m_DDInventoryImage[ ALL_RINGS ];
};

#endif
