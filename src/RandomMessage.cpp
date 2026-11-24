#include "stdafx.h"
#include "Homeland.h"

#include "RandomMessage.h"
#include "RandList.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

RandomMessage::RandomMessage( int iRandSeed ) {
	m_iRandSeed = iRandSeed;

	// make a list of random messages
	m_szNodeName.Add( "BuolkaMessage1" );
	m_iNodeUsed.Add( 0 );

	// make a list of creatures and actions
	m_iNumCreatures = 4;
	m_szCreatureName.Add( "Ugs" );
	m_szCreatureName.Add( "Snow Puffs" );
	m_szCreatureName.Add( "Ice Cats" );
	m_szCreatureName.Add( "Ice Brothers" );

	m_iNumActions = 6;
	m_szActionName.Add( "are moving west." );
	m_szActionName.Add( "are moving east." );
	m_szActionName.Add( "are moving north." );
	m_szActionName.Add( "are moving south." );
	m_szActionName.Add( "are gathering." );
	m_szActionName.Add( "are dispersing." );
}

RandomMessage::~RandomMessage() {
}

CString RandomMessage::GenerateMessage() {
	CString szMsg("");
	CRand rand;
	rand.Seed( m_iRandSeed );

	if (rand.Eval(10) == 0) {
		// go thru list of specific messages
		// mark it when you're thru
	} 
	
	if (szMsg == CString("")) { // generate random
		szMsg.Format("The %s %s", 
			m_szCreatureName[ rand.Eval (m_iNumCreatures ) ],
			m_szActionName[ rand.Eval( m_iNumActions ) ] );
	}

	return szMsg;
}

