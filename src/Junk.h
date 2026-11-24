#ifndef _JUNK_H_
#define _JUNK_H_

#include "object.h"

class Blocks: public Object {
	DECLARE_SERIAL( Blocks )
public:
	Blocks() ;
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int ReceiveSignal( const int &iSignal, Player *pPlayer = NULL  );
private:
	static Image m_DDImage;
};


#endif