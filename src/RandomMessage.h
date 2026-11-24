#ifndef RANDOM_MESSAGE_H
#define RANDOM_MESSAGE_H

#include <afxtempl.h>

class RandomMessage {
public:
	CArray<CString, CString> m_szNodeName;
	CArray<CString, CString> m_szCreatureName;
	CArray<CString, CString> m_szActionName;
	CArray<int, int> m_iNodeUsed;
	int m_iNumCreatures;
	int m_iNumActions;
	int m_iRandSeed;

	RandomMessage( int iRandSeed = 1 );
	~RandomMessage();
	CString GenerateMessage();
};

#endif