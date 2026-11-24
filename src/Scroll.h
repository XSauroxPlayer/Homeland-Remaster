#ifndef _SCROLL_H_
#define _SCROLL_H_

class CDSound;

class Scroll : public Useable {
	DECLARE_SERIAL( Scroll )
public:
	Scroll();
	virtual ~Scroll() { RemoveBitmap(); };
	virtual void Serialize( CArchive &ar );
	virtual int Use( Player *pPlayer = NULL, int iVal = 1  );
	virtual int CanUseOn( Object *pObject );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	int m_iType;
	int m_iGroup;
	enum { EMPTY, HEAL, RESTORE_MANA, STRENGTH, SPEED, TOUGHSKIN, SUNLIGHT, INVISIBLE };
	void SetType( const int &iType );
	virtual int UseOn( Player *pUsing = NULL, Object *pUsedOn = NULL );
	virtual Object *Duplicate();
	static CDSound *m_pSound;
private:
	static Image m_DDImage;
	friend class CMainFrame;
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
}; 

#endif