#include "stdafx.h"
#include "Homeland.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "UnusedNumber.h"


int UnusedNumbers::Retrieve() {
	if (m_iCount == 0) return 0;
	UnusedNumber *pFirst = m_pFirst;
	m_pFirst = m_pFirst->m_pNext;
	int iRet = pFirst->m_iNum;
	delete pFirst;
	m_iCount--;
	return iRet;
}

void UnusedNumbers::Reinsert( const int &iNum ) {
	m_iCount++;

	UnusedNumber *pNum = m_pFirst;
	if (pNum == NULL || iNum < pNum->m_iNum) { // go on, its first
		UnusedNumber *pFirst = new UnusedNumber( iNum );
		pFirst->m_pNext = m_pFirst;
		m_pFirst = pFirst;
		if (m_pLast == NULL) m_pLast = m_pFirst;
		return;
	} 

	while ( pNum->m_pNext != NULL && iNum > pNum->m_pNext->m_iNum) {
		pNum = pNum->m_pNext;
	}

	// insert here
	if (pNum->m_pNext == NULL) { // at end
		m_pLast->m_pNext = new UnusedNumber( iNum );
		m_pLast = m_pLast->m_pNext;
		m_pLast->m_pNext = NULL;
	} else { // in middle
		//pNum = pNum->m_pNext;
		UnusedNumber *pNumNew = new UnusedNumber( iNum );
		pNumNew->m_pNext = pNum->m_pNext;
		pNum->m_pNext = pNumNew;
	}
}

UnusedNumbers::UnusedNumbers( int iCount, int iFirstIndex, BOOL bForwardCount ) {
	m_pFirst = m_pLast = NULL;
	m_iCount = 0;
	if (iCount == 0) return;
	int iIndex = iFirstIndex;
	for (int i=0; i<iCount; i++) {
		Reinsert( iIndex );
		if (bForwardCount) iIndex++;
		else iIndex--;
	}

}

UnusedNumbers::~UnusedNumbers() {
	UnusedNumber *pNum = m_pFirst;
	while (pNum != NULL) {
		UnusedNumber *pNext = pNum->m_pNext;
		delete pNum;
		pNum = pNext;
	}
}

IMPLEMENT_SERIAL( UnusedNumbers, CObject, 1 );

void UnusedNumbers::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	CObject::Serialize( ar );
	
	if (ar.IsStoring()) {
		ar << m_iCount;
		UnusedNumber *pNum = m_pFirst;
		while (pNum != NULL) {
			ar << pNum->m_iNum;
			pNum = pNum->m_pNext;
		}

	} else {
		int iCount;
		ar >> iCount;
		for (int i=0; i<iCount; i++) {
			int iNum;
			ar >> iNum;
			Reinsert( iNum );
		}
	}
}

