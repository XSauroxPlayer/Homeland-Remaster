#ifndef _FIREBOMB_H_
#define _FIREBOMB_H_

class MapMaster;

class FireBomb : public Useable {
	DECLARE_SERIAL( FireBomb )
public:
	FireBomb();
	virtual ~FireBomb() { RemoveBitmap(); };
	virtual void Serialize( CArchive &ar );
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
	virtual int Use( Player *pPlayer = NULL, int iVal = 1 );
	virtual int Do(unsigned long int time, MapMaster *map_master);
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual Image *GetInventoryImage();
	unsigned long m_iInitTime;
	int m_iPlayerNum;
private:
	static Image m_DDImage, m_DDInventoryImage;
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
}; 

#endif