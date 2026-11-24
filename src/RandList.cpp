// RandList.cpp: implementation of the CRandList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Homeland.h"
#include "RandList.h"
#include <time.h>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

#define IA 16807
#define IM 2147483647
#define IQ 127773
#define IR 2836

long CRand::idum;

CRandList::CRandList( int iCount ): m_iVal( NULL )
{
   MakeRandomList( m_iCount = iCount, m_iVal );

   //for (int i=0; i<iCount; i++)
   //   cout << i << " " << m_iVal[i] << endl;
}

CRandList::~CRandList()
{
   if (m_iVal != NULL) delete[] m_iVal;
}

void CRand::Seed() {
	idum = (int) time( NULL );
}

long CRand::rand() {
   long k;
   
   k = idum / IQ;
   idum = IA * ( idum - k * IQ) - IR * k;
   if (idum < 0) idum += IM;
   return idum;
}
  
void CRandList::MakeRandomList( const int &iCount, int *&iList ) {
   int *iOrdered = new int [ iCount ];
   int *iRandom = new int [ iCount ];

   // seed ordered
   for (int i=0; i<iCount; i++) iOrdered[i] = i;

   int iRnd = 0, iOrd = iCount, iHalf = iCount;
   //while (iRnd < iCount) {
   while (iRnd < iHalf) {
      int iPick = rand() % iOrd;
      iRandom[iRnd] = iOrdered[ iPick ];
      iOrdered[ iPick ] = iOrdered[iOrd-1];
      iRnd++;
      iOrd--;
   }
   while(iRnd < iCount) {
      iRandom[iRnd] = iOrdered[iOrd-1];
      iRnd++;
      iOrd--;
   }

   /*
   for (i=0; i<iCount; i++) iOrdered[i] = 0;
   for (i=0; i<iCount; i++) iOrdered[ iRandom[i]]++;

   for (i=0; i<iCount; i++) 
      if (iOrdered[i] != 1)
         cout << "Error:" << i << " " << iOrdered[i] << endl;

   for (i=0; i<iCount; i++)
      cout << i << " " << iRandom[i] << endl;
   */

   delete [] iOrdered;
   iList = iRandom;
}