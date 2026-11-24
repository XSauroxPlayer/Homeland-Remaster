
#ifndef _UNUSED_NUMBER_H_
#define _UNUSED_NUMBER_H_

class UnusedNumber {
public:
	int m_iNum;
	UnusedNumber *m_pNext;
	UnusedNumber( const int &iNum ) { m_iNum = iNum; } 
};

class UnusedNumbers : public CObject {
	DECLARE_SERIAL( UnusedNumbers )
public:
	UnusedNumber *m_pFirst, *m_pLast;
	int m_iCount;
	UnusedNumbers( int iCount = 0, int iFirstIndex = 0, BOOL bFowardCount=TRUE );
	~UnusedNumbers();
	int Retrieve();
	void Reinsert( const int &iNum );
	virtual void Serialize( CArchive &ar );
};

#endif