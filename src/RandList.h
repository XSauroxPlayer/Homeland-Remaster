// RandList.h: interface for the CRandList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_RANDLIST_H__939D2D21_AEFF_11D1_AFD2_D46009C10000__INCLUDED_)
#define AFX_RANDLIST_H__939D2D21_AEFF_11D1_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

class CRand {
public:
   CRand() {};
   ~CRand() {};
   long rand();
   void Seed( const long &iSeed ) { idum = iSeed; }
   void Seed();
   long GetSeed() { return idum; }
   int Eval( const int &iRng ) { return rand() % iRng; }
   static long idum;
};

class CRandList : public CRand
{
public:
	CRandList( int iCount );
	virtual ~CRandList();
	int *m_iVal;
	int m_iCount;
private:
	void MakeRandomList( const int &iCount, int *&iList );

};

#endif // !defined(AFX_RANDLIST_H__939D2D21_AEFF_11D1_AFD2_D46009C10000__INCLUDED_)
