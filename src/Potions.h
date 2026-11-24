#ifndef _POTIONS_H_
#define _POTIONS_H_

class CDSound;

class Potion : public Useable {
	DECLARE_SERIAL( Potion )
public:
	Potion();
	virtual ~Potion();
	virtual void Serialize( CArchive &ar );
	virtual int Use( Player *pPlayer = NULL, int iVal = 1  );
	virtual int CanUseOn( Object *pObject );
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	int m_iType;
	enum { EMPTY, HEAL, RESTORE_MANA, STRENGTH, SPEED, TOUGHSKIN, CURE_POISON,
		ELIXIR_STR, ELIXIR_INT, ELIXIR_DEX, ELIXIR_POWER, RESTORE_ALERTNESS, ALL_POTIONS };
	void SetType( const int &iType );
	virtual int UseOn( Player *pUsing = NULL, Object *pUsedOn = NULL );
	virtual Object *Duplicate();
	virtual Image *GetInventoryImage();

	virtual CDSound **GetSound() { return m_pSound; }
	enum { st_Drink, st_Drink2, st_AllSounds }; // SOUNDS
	static CDSound *m_pSound[st_AllSounds];
private:
	static int m_iCnt;
	static Image m_DDImage, m_DDInventoryImage;
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
}; 

#endif