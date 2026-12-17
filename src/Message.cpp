// Message.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "MainFrm.h"
#include "message.h" 
#include "Object.h"
#include "TalkWnd.h"
#include "Player.h"
#include "FileErrors.h"
#include "Money.h"
#include "Walls.h"
#include "Settings.h"
#include "Sign.h"
#include "Spells.h"
#include "TimeOfDay.h"
#include "obj_hold.h"
#include "GameEvent.h"
#include "Globals.h"
#include "Map.h"
#include "PEvent.h"
#include "Group.h"
#include "Magic.h"
#include "RandomMessage.h"
#include "MonsterGenerator.h"
#include "Var.h"
#include "Objects.h"
#include "Useables.h"
#include "PlayerMove.h"
#include "MapCell.h"
#include "Dragon.h"
#include "MagicProperties.h"
#include "Keys.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern void MakeSpellList ();

#define IA 16807
#define IM 2147483647
#define AM (1.0/IM)
#define IQ 127773
#define IR 2836
#define MASK 123459876

char ran0(long &idum) {
	long k;

	idum ^= MASK;
	k = (idum)/IQ;
	idum = IA*(idum-k*IQ) - IR*k;
	if (idum < 0) idum += IM;
	idum ^= MASK;

	return char ( idum );
}

extern CObList weaponlist, armourlist, scenerylist, SpellList, MagicList, TrapList, MiscList;
extern void SetFamiliar( int iP1, int iP2 );

// remaster: script lines saved as UTF-8 (the Italian Talk.smb) become Windows-1252, the
// game's one byte per letter (CDDString::LetterIndex then maps accents to plain letters).
// Lines that are not valid UTF-8 (the original scripts' own 8-bit text) stay as they are.
static void Utf8ToAnsi( char *psz ) {
	bool bHigh = false;
	for (const char *p = psz; *p; p++) if ((unsigned char) *p >= 0x80) { bHigh = true; break; }
	if (!bHigh) return;
	WCHAR wsz[ 512 ];
	const int n = ::MultiByteToWideChar( CP_UTF8, MB_ERR_INVALID_CHARS, psz, -1, wsz, 512 );
	if (n > 0) ::WideCharToMultiByte( 1252, 0, wsz, -1, psz, (int) strlen( psz ) + 1, "?", NULL );
}

int CMessageNode::ReadLineUnscrambled( const int &iLine, CString &szRead ) {
	CArchive &ar = *m_pArchive;

	unsigned char size;
	long iRand = iLine;
	char crand = ran0( iRand );

	int iDone = !ar.Read( &size, 1 );
	if (!iDone) {
		size ^= crand;
		ar.Read( m_str, size );
		m_str[size] = '\n'; // end of string
		m_str[size+1] = '\0'; // end of string
		for (int i=0; i<size; i++) {
			crand = ran0( iRand );
			m_str[i] ^= crand; // 10010010
		}
		Utf8ToAnsi( m_str );
		szRead = CString( m_str );
	}

	m_iLineNum++;

	return iDone;
}

int CMessageNode::MessageLoad() { 

	m_iLineNum = 0;

	// open file in text mode 
	if (m_pArchive != NULL) delete m_pArchive, m_pArchive = NULL;
	if (m_pFile != NULL) delete m_pFile, m_pFile = NULL;

	try
	{
		m_pFile = new CFile( LangFile( m_szFileName ), CFile::modeRead | CFile::shareDenyNone );
 
		m_pArchive = new CArchive ( m_pFile, CArchive::load );

		// find node
		if (!FindNode( m_szNodeName )) return 0;
 
		m_szMessage = CString("");
		FlagValue = -1;

		// parse commands
		int iGotoUsed = ParseCommands( 0 /*ignore*/ );
		if (iGotoUsed == -1) return 0; // error

		if (!iGotoUsed) { // if GOTO used, these will be closed elsewhere
			// get next options (nodes)
			if (!GetNextNodes( 0 /*ignore*/ )) return 0;

		}

		// close stream and file
		m_pArchive->Close();
		m_pFile->Close(); 

		return 1; 
	}
	catch( CFileException *e )
	{
		if (e->m_cause == CFileException::fileNotFound) {
			CString msg;
			msg.Format( "%s not found.", (LPCSTR) e->m_strFileName );
			AfxMessageBox( msg );
		} else {
			CString msg;
			msg.Format( "Problems with file %s", (LPCSTR) e->m_strFileName );
			AfxMessageBox( msg );
		}
		e->Delete();
	}
	return 0;
} 
 
CMessageNode::~CMessageNode() {
	while (!node.IsEmpty()) {
		delete node.RemoveHead();
	}

	if (m_pArchive != NULL) delete m_pArchive, m_pArchive = NULL;
	if (m_pFile != NULL) delete m_pFile, m_pFile = NULL;
}

int CMessageNode::PullOffInt( CString &szString ) {
	szString.TrimLeft();
	szString.TrimRight();
	int iWhiteSpace = szString.Find(' '); 
	int iVal = -1;
	if (iWhiteSpace < 0 && szString.GetLength()>0) {
		iVal = atoi( szString );
	} else {
		CString szVal = szString.Left( iWhiteSpace ); 
		szString = szString.Right( szString.GetLength() - iWhiteSpace - 1  );
		szString.TrimLeft();
		szString.TrimRight();
		iVal = atoi( szVal );
	}

	return iVal;
}

CString CMessageNode::PullOffString( CString &szIn ) {
	szIn.TrimLeft();
	szIn.TrimRight();
	CString szOut;
	int iWhiteSpace = szIn.Find(' '); 

	if (iWhiteSpace < 0) szOut = szIn; 
	else {
		szOut = szIn.Left( iWhiteSpace ); 
		szIn = szIn.Right( szIn.GetLength() - iWhiteSpace - 1 ); 
	}

	return szOut;
}

CString CMessageNode::PullOffMarkedString( CString &szIn ) {
	szIn.TrimLeft();
	szIn.TrimRight();

	int iDollar = szIn.Find('$');
	CString szOut = szIn.Right( szIn.GetLength() - iDollar - 1 );
	szIn = szOut;
	iDollar = szOut.Find('$');
	szOut = szOut.Left( iDollar );
	szIn = szIn.Right( szIn.GetLength() - iDollar - 1 );

	return szOut;
}

int CMessageNode::FindNode( const CString &szNodeName ) {
	CArchive &ar = *m_pArchive;

	// read from file 
	int line_size = 2000; 
	int found = 0, done = 0; 
	while (!done && !found) { 
		CString Line; 
		done = ReadLineUnscrambled( m_iLineNum, Line );
		int iLineLength = Line.GetLength(); 
		if (iLineLength < 6) continue; 
		if (Line.Left(4) == CString("NODE")) { 
			// Remove Node 
			Line = Line.Right( iLineLength - 5 ); 
			// clear white space 
			Line.TrimRight(); 
			if (Line == szNodeName) found = 1; 
		} 
	} 

	if (!found) {
		char msg[120]; 
		sprintf(msg, "NODE %s not found in %s", (const char *) szNodeName, 
			(const char *) m_szFileName); 
		DDMessageBox( msg ); 
	}

	return found;
}

int CMessageNode::ParseCommands( const int &ignore ) {

	CArchive &ar = *m_pArchive;

	// get main frame
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// parse next line... could be SET, OPTIONS, GOTO
	CString Line; 
	int done = 0;
	noptions = 0; 

	while (!done) { // done after reading OPTIONS or GOTO
		CString Line; 
		done = ReadLineUnscrambled( m_iLineNum, Line );

		Line.TrimLeft(); 
		Line.TrimRight(); 
		// ignore comments
		if (Line.GetLength() < 1) continue;
		if (Line[0] == '#') continue;

		int iWhiteSpace = Line.Find(' '); 

		CString szCommand, szRemainder;
		if (iWhiteSpace < 0) szCommand = Line; 
		else {
			szCommand = Line.Left( iWhiteSpace ); 
			szRemainder = Line.Right( Line.GetLength() - iWhiteSpace - 1 ); 
		}
		if (szCommand == CString("OPTIONS")) {
			// get number of options 
			noptions = atoi(szRemainder); 
			done = 1;
		} else if (szCommand == CString("SET") && !ignore ) {
			Set( szRemainder );
		} else if (szCommand == CString("NODE") && !ignore ) {
			// ignore this line
		} else if (szCommand == CString("SLEEP") && !ignore ) {

			int iSleep = PullOffInt( szRemainder ); 
			m_pTalk->m_pOtherPlayer->m_iSleepLevel = iSleep;

		} else if (szCommand == CString("GOTO") ) {
			int iGoto = Goto( szRemainder );
			if (iGoto == -1) return -1;
			done = 2;
		} else if (szCommand == CString("NEWNODE") && !ignore) {
			// set NewNodeName
			szRemainder.TrimLeft(); 
			szRemainder.TrimRight(); 
			m_szNewNodeName = szRemainder;
		} else if (szCommand == CString("FLAG") && !ignore) {
			int iWhiteSpace = szRemainder.Find(' '); 
			m_szFlagName = szRemainder.Left( iWhiteSpace ); 
			szRemainder = szRemainder.Right( Line.GetLength() - iWhiteSpace - 1 ); 
			FlagValue = atoi( szRemainder ); 
		} else if (szCommand == CString("TIMETRIGGER") && !ignore) {
			int iWhiteSpace = szRemainder.Find(' '); 
			CString szVarName = szRemainder.Left( iWhiteSpace ); 
			szRemainder = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
			int iTime = PullOffInt( szRemainder ); 

			// see if there's a match between szVarName and one of the Variables
			Object *pVarFound = NULL;
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			POSITION POS = pMainFrame->m_MessageVars.GetHeadPosition();
			while (POS!=NULL) {
				Object *pVar = (Object *) pMainFrame->m_MessageVars.GetNext( POS );
				if (pVar->GetName() == szVarName) { // we have a match!
					POS = NULL;
					pVarFound = pVar;
				}
			}
			if (pVarFound != NULL) {
				// convert szValue
				int iValue = 1;

				// set equal to new value
				pVarFound->SetValue( iValue );
				pVarFound->m_iBulkNum = iTime + 1;

			} else {
				// create it
				Object *pVar = new Object( szVarName );
				int iValue = 1;
				pVar->SetValue( iValue );
				pVar->m_iBulkNum = iTime + 1;
				pMainFrame->m_MessageVars.AddHead( pVar );
			}
		} else if (szCommand == CString("TAKEITEM") && !ignore) {
			// the player takes an item from other
			szRemainder.TrimLeft();
			szRemainder.TrimRight();
			// clip the dollar signs
			szRemainder = szRemainder.Left( szRemainder.GetLength() - 1 );
			szRemainder = szRemainder.Right( szRemainder.GetLength() - 1 );
			// whatever is left is the item's special name
			
			// search for item amongst other's items
			CObList Items;  
			if (m_pTalk->m_pOtherPlayer != NULL) {
				m_pTalk->m_pOtherPlayer->GetAllItems( Items );
			} else {
				Items.AddHead( &(m_pTalk->m_pBook->m_Items) );
			}
			POSITION POS = Items.GetHeadPosition();
			Object *pFoundObject = NULL;
			while (POS != NULL && pFoundObject == NULL) {
				Object *pObj = (Object *) Items.GetNext( POS );
				if (pObj->GetSpecialName() == szRemainder) 
					pFoundObject = pObj; // we have a match
				else if (pObj->special_name == szRemainder && szRemainder == CString("Sextant"))
					pFoundObject = pObj; // a match for a sextant
			}

			int iAllPlayersFull = 1;
			if (pFoundObject != NULL) {
				// try removing it and adding it

				// first try main player, then go thru other players
				int iIter = 0, iDone = 0;
				while (!iDone) {
					Player *pPlayer = NULL;
					if (iIter == 0) pPlayer = m_pTalk->m_pMainPlayer;
					else {
						Group *pGroup = m_pTalk->m_pMainPlayer->Parent;
						POSITION POS = pGroup->GetHeadPosition();
						int iWhich = 0;
						while (POS != NULL) {
							Member *pMem = (Member *) pGroup->GetNext( POS );
							if (pMem->Type() != PLAYER) continue;
							Player *pP2 = (Player *) pMem;
							if (pP2 != m_pTalk->m_pMainPlayer) {
								iWhich++;
								if (iWhich == iIter) {
									pPlayer = pP2;
									POS = NULL;
								}
							}
						}
					}

					iIter++;

					if (pPlayer == NULL) iDone = 1;
					if (iDone) continue; // get out

					int iSucRemove;
					if (m_pTalk->m_pOtherPlayer != NULL) 
						iSucRemove = m_pTalk->m_pOtherPlayer->CanRemoveItem( pFoundObject );
					else 
						iSucRemove = 1;
					int iSucAdd = (pPlayer->CanAddItem( pFoundObject ) > 0);
					// if sucessful, try giving it to other guy
					if (iSucRemove && iSucAdd) {
						if (m_pTalk->m_pOtherPlayer != NULL) 
							m_pTalk->m_pOtherPlayer->RemoveItem( pFoundObject );
						if (m_pTalk->m_pBook != NULL) {
							POSITION POS = m_pTalk->m_pBook->m_Items.Find( pFoundObject );
							if (POS != NULL) m_pTalk->m_pBook->m_Items.RemoveAt( POS );
						}
						pPlayer->AddItem( pFoundObject );
						pMainFrame->UpdatePlayerControls();
						pMainFrame->SetPlayer( pMainFrame->m_pPlayer );
						iAllPlayersFull = 0;
						iDone = 1;
					} else if (!iSucAdd) {
						//DDMessageBox( pPlayer->GetSpecialName() + " cannot add " + szRemainder );
					} else {
						if (m_pTalk->m_pOtherPlayer != NULL) 
							DDMessageBox( m_pTalk->m_pOtherPlayer->GetSpecialName() + " cannot remove " + szRemainder );
						else 
							DDMessageBox( m_pTalk->m_pBook->GetSpecialName() + " cannot remove " + szRemainder );
						iAllPlayersFull = 0;
						iDone = 1;
					}
				}
				if (iAllPlayersFull) {
					DDMessageBox( "All player's full.\n  Cannot add " + szRemainder );
				}
			} else {
				if (m_pTalk->m_pOtherPlayer != NULL) 
					DDMessageBox( m_pTalk->m_pOtherPlayer->GetSpecialName() + " does not have " + szRemainder );
				else 
					DDMessageBox( m_pTalk->m_pBook->GetSpecialName() + " does not have " + szRemainder );
			}
		} else if (szCommand == CString("RECEIVEPAY") && !ignore) {
			// the player takes money from other
			szRemainder.TrimLeft();
			szRemainder.TrimRight();
			// get the type -- COPPER, GOLD, SILVER...
			int iWhiteSpace = szRemainder.Find(' '); 
			CString m_szMoneyName = szRemainder.Left( iWhiteSpace ); 
			szRemainder = szRemainder.Right( Line.GetLength() - iWhiteSpace - 1 ); 
			int iAmount = atoi( szRemainder );
			if (iAmount < 1) continue;
			
			// make a gold item
			Money *pMoney = new Money();
			pMoney->m_iBulkNum = iAmount;

			// first try main player, then go thru other players
			Player *pPlayerReceivePay = NULL;
			int iIter = 0, iDone = 0;
			while (!iDone) {
				Player *pPlayer = NULL;
				if (iIter == 0) pPlayer = m_pTalk->m_pMainPlayer;
				else {
					Group *pGroup = m_pTalk->m_pMainPlayer->Parent;
					POSITION POS = pGroup->GetHeadPosition();
					int iWhich = 0;
					while (POS != NULL) {
						Member *pMem = (Member *) pGroup->GetNext( POS );
						if (pMem->Type() != PLAYER) continue;
						Player *pP2 = (Player *) pMem;
						if (pP2 != m_pTalk->m_pMainPlayer) {
							iWhich++;
							if (iWhich == iIter) {
								pPlayer = pP2;
								POS = NULL;
							}
						}
					}
				}

				iIter++;

				if (pPlayer == NULL) iDone = 1;
				if (iDone) continue; // get out
				if (pPlayer->CanAddItem( pMoney, iAmount ) > 0) {
					pPlayerReceivePay = pPlayer;
					iDone = 1;
				}
			}

			if (pPlayerReceivePay != NULL && pPlayerReceivePay->CanAddItem( pMoney, iAmount ) > 0) {
				pPlayerReceivePay->AddItem( pMoney );
				pMainFrame->UpdatePlayerControls();
				pMainFrame->SetPlayer( m_pTalk->m_pMainPlayer );
			} else {
				delete pMoney;
				DDMessageBox( "Your party cannot carry that much money!" );
			}

		} else if (szCommand == CString("RECEIVEPAYTOKEN") && !ignore) {
			// the player takes money from other
			szRemainder.TrimLeft();
			szRemainder.TrimRight();
			// get the type -- COPPER, GOLD, SILVER...
			int iWhiteSpace = szRemainder.Find(' '); 
			CString m_szMoneyName = szRemainder.Left( iWhiteSpace ); 
			szRemainder = szRemainder.Right( Line.GetLength() - iWhiteSpace - 1 ); 
			int iAmount = atoi( szRemainder );
			if (iAmount < 1) continue;
			
			// make a gold item
			Token *pToken = new Token();
			pToken->m_iBulkNum = iAmount;

			// first try main player, then go thru other players
			Player *pPlayerReceivePay = NULL;
			int iIter = 0, iDone = 0;
			while (!iDone) {
				Player *pPlayer = NULL;
				if (iIter == 0) pPlayer = m_pTalk->m_pMainPlayer;
				else {
					Group *pGroup = m_pTalk->m_pMainPlayer->Parent;
					POSITION POS = pGroup->GetHeadPosition();
					int iWhich = 0;
					while (POS != NULL) {
						Member *pMem = (Member *) pGroup->GetNext( POS );
						if (pMem->Type() != PLAYER) continue;
						Player *pP2 = (Player *) pMem;
						if (pP2 != m_pTalk->m_pMainPlayer) {
							iWhich++;
							if (iWhich == iIter) {
								pPlayer = pP2;
								POS = NULL;
							}
						}
					}
				}

				iIter++;

				if (pPlayer == NULL) iDone = 1;
				if (iDone) continue; // get out
				if (pPlayer->CanAddItem( pToken, iAmount ) > 0) {
					pPlayerReceivePay = pPlayer;
					iDone = 1;
				}
			}

			if (pPlayerReceivePay != NULL && pPlayerReceivePay->CanAddItem( pToken, iAmount ) > 0) {
				pPlayerReceivePay->AddItem( pToken );
				pMainFrame->UpdatePlayerControls();
				pMainFrame->SetPlayer( m_pTalk->m_pMainPlayer );
			} else {
				delete pToken;
				DDMessageBox( "Your party cannot carry that many tokens!" );
			}

		} else if (szCommand == CString("RECEIVESULFUR") && !ignore) {
			// the player takes money from other
			szRemainder.TrimLeft();
			szRemainder.TrimRight();
			// get the type -- COPPER, GOLD, SILVER...
		
			// make a gold item
			SulpherChunk *pSulpher = new SulpherChunk();

			// first try main player, then go thru other players
			Player *pPlayerReceivePay = NULL;
			int iIter = 0, iDone = 0;
			while (!iDone) {
				Player *pPlayer = NULL;
				if (iIter == 0) pPlayer = m_pTalk->m_pMainPlayer;
				else {
					Group *pGroup = m_pTalk->m_pMainPlayer->Parent;
					POSITION POS = pGroup->GetHeadPosition();
					int iWhich = 0;
					while (POS != NULL) {
						Member *pMem = (Member *) pGroup->GetNext( POS );
						if (pMem->Type() != PLAYER) continue;
						Player *pP2 = (Player *) pMem;
						if (pP2 != m_pTalk->m_pMainPlayer) {
							iWhich++;
							if (iWhich == iIter) {
								pPlayer = pP2;
								POS = NULL;
							}
						}
					}
				}

				iIter++;

				if (pPlayer == NULL) iDone = 1;
				if (iDone) continue; // get out
				if (pPlayer->CanAddItem( pSulpher ) > 0) {
					pPlayerReceivePay = pPlayer;
					iDone = 1;
				}
			}

			if (pPlayerReceivePay != NULL && pPlayerReceivePay->CanAddItem( pSulpher ) > 0) {
				pPlayerReceivePay->AddItem( pSulpher );
				pMainFrame->UpdatePlayerControls();
				pMainFrame->SetPlayer( m_pTalk->m_pMainPlayer );
			} else {
				delete pSulpher;
				DDMessageBox( "Your party cannot carry the sulpher!" );
			}

		} else if (szCommand == CString("JOIN") && !ignore) {
			// remove from old group and add to new one
			Group *pParent = m_pTalk->m_pMainPlayer->Parent;
			Group *pOtherParent = m_pTalk->m_pOtherPlayer->Parent;
			m_pTalk->m_pOtherPlayer->m_iStayInCell = 0;
			pOtherParent->RemoveMember( m_pTalk->m_pOtherPlayer );
			pParent->AddMemberLast( m_pTalk->m_pOtherPlayer );
			m_pTalk->m_pOtherPlayer->m_pLand = NULL;
//			pMainFrame->LinkPlayerControls(); // re-link players
			pMainFrame->ShowPlayerControls(); // gotta re-show them too
			pMainFrame->SetOffsetVectors();
		} else if (szCommand == CString("NPC_JOIN") && !ignore) {
			int iPlayerNum = PullOffInt( szRemainder );;
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_JOIN.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Loaded in NPC_JOIN.");
				continue;
			}
			// remove from old group and add to new one
			Group *pParent = m_pTalk->m_pMainPlayer->Parent;
			Group *pOtherParent = pPlayer->Parent;
			pPlayer->m_iStayInCell = 0;
			pOtherParent->RemoveMember( pPlayer );
			pParent->AddMemberLast( pPlayer );
//			pMainFrame->LinkPlayerControls(); // re-link players
			pMainFrame->ShowPlayerControls(); // gotta re-show them too
			pMainFrame->SetOffsetVectors();
		} else if (szCommand == CString("LEAVE") && !ignore) {
			// remove from old group and add to new one
			int iPlayerNum = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in LEAVE.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Loaded in LEAVE.");
				continue;
			}

			int iGroupNumFrom = PullOffInt( szRemainder );
			if (iGroupNumFrom < 0) {
				DDMessageBox("Invalid Group Number (From) in LEAVE.");
				continue;
			}
			
			if (iGroupNumFrom >= pMainFrame->GroupArray.GetSize()) continue;
			Group *pGroupFrom = (Group *) pMainFrame->GroupArray[ iGroupNumFrom ];
			if (pGroupFrom == NULL) continue;

			int iGroupNumTo = PullOffInt( szRemainder );
			if (iGroupNumTo < 0) {
				DDMessageBox("Invalid Group Number (To) in LEAVE.");
				continue;
			}
			
			if (iGroupNumTo >= pMainFrame->GroupArray.GetSize()) continue;
			Group *pGroupTo = (Group *) pMainFrame->GroupArray[ iGroupNumTo ];
			if (pGroupTo == NULL) continue;

			pGroupFrom->RemoveMember( pPlayer );
			pGroupTo->AddMemberLast( pPlayer );
			pPlayer->hostile = 0;
			pPlayer->m_iAlertedAction = Player::NO_ACTION;
			if (pMainFrame->m_pPlayer == pPlayer) pMainFrame->SetPlayer( pMainFrame->traveller );
//			pMainFrame->LinkPlayerControls(); // re-link players
			pMainFrame->ShowPlayerControls(); // gotta re-show them too
			pMainFrame->SetOffsetVectors();
		} else if (szCommand == CString("UNGROUP") && !ignore) {
			// move everyone but traveller over to temp group
			pMainFrame->UnGroup();

		} else if (szCommand == CString("REGROUP") && !ignore) {
			// move everyone but traveller back from temp group
			pMainFrame->ReGroup();

		} else if (szCommand == CString("TELEPORT") && !ignore) {
			int iX = PullOffInt( szRemainder );
			int iY = PullOffInt( szRemainder );

			CPoint ptNew( iX, iY );
			pMainFrame->Teleport( ptNew );
		} else if (szCommand == CString("LOADWORLD") && !ignore) {
			int iX = PullOffInt( szRemainder );
			int iY = PullOffInt( szRemainder );

			m_pTalk->m_ptLoadWorld = CPoint( iX, iY );
			m_pTalk->m_szLoadWorld = szRemainder;
		} else if (szCommand == CString("INVUL") && !ignore) {
			// make other player invulnerable
			m_pTalk->m_pOtherPlayer->m_iInvulnerable = 1;
		} else if (szCommand == CString("NPC_INVUL") && !ignore) {
			int iPlayerNum = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_INVUL.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Loaded in NPC_INVUL.");
				continue;
			}

			pPlayer->m_iInvulnerable = 1;
		} else if (szCommand == CString("FAMILIAR") && !ignore) {
			int iPlayerNum1 = PullOffInt( szRemainder );
			if (iPlayerNum1 < 0) {
				DDMessageBox("Invalid Player Number 1 in FAMILIAR.");
				continue;
			}

			int iPlayerNum2 = PullOffInt( szRemainder );
			if (iPlayerNum2 < 0) {
				DDMessageBox("Invalid Player Number 2 in FAMILIAR.");
				continue;
			}

			SetFamiliar( iPlayerNum1, iPlayerNum2 );

		} else if (szCommand == CString("IMMOBILIZE") && !ignore) {
			// make player immobile
			GetMainFrame()->m_iImmobile = 1;
		} else if (szCommand == CString("MOBILIZE") && !ignore) {
			// make player mobile
			GetMainFrame()->m_iImmobile = 0;
		} else if (szCommand == CString("NPCKILL") && !ignore) {
			// kill off an NPC
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );;
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPCKILL.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
				CDeathEvent *pEvent = new CDeathEvent( "NPCKill", 0, -1, iPlayerNum );
				pEvent->m_iOn = 1;
				pMainFrame->m_EventList.AddHead( pEvent );
			} else {
				pPlayer->Dead();
			}

		} else if (szCommand == CString("NPCMOVE") && !ignore) {
			// kill off an NPC
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );;
			int iX = PullOffInt( szRemainder );
			int iY = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPCMOVE.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Loaded in NPCMOVE.");
				continue;
			}

			pPlayer->m_ptStayInCell = CPoint( iX, iY );
			pPlayer->m_iStayInCell = 1;
			pPlayer->move->action = ObjectEvent::MOVE; // override figiting
		} else if (szCommand == CString("NPC_TELEPORT") && !ignore) {
			// kill off an NPC
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );;
			int iX = PullOffInt( szRemainder );
			int iY = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_TELEPORT.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Loaded in NPC_TELEPORT.");
				continue;
			}

			MapMaster *pMapMaster = GetMapMaster();
			if (iX == -1 && iY == -1) { // teleport to player's position
				app_assert( pMainFrame->traveller != NULL );
				CPoint ptCell = pMapMaster->SetCell( pMainFrame->traveller->pos );
				iX = ptCell.x, iY = ptCell.y;
			}
			CPoint ptPos = pMapMaster->CelltoMap( CPoint( iX, iY) );

			int iSuccess = pMapMaster->UpdateCell( pPlayer->pos, CPoint3D( ptPos.x, ptPos.y, 0), pPlayer->m_pHolder );
			if (!iSuccess) {
				DDMessageBox("Player Not Loaded in NPC_TELEPORT.");
				continue;
			}
		} else if (szCommand == CString("NPC_WAIT") && !ignore) {
			// kill off an NPC
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );;
			int iX = PullOffInt( szRemainder );
			int iY = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_WAIT.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Loaded in NPC_WAIT.");
				continue;
			}

			pPlayer->m_ptStayInCell = CPoint( iX, iY );
			pPlayer->m_iStayInCell = -1;
			pPlayer->move->action = ObjectEvent::MOVE; // override figiting
		} else if (szCommand == CString("NPC_FOLLOW") && !ignore) {
			// kill off an NPC
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );;
			int iX = PullOffInt( szRemainder );
			int iY = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_FOLLOW.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Loaded in NPC_FOLLOW.");
				continue;
			}

			pPlayer->m_ptStayInCell = CPoint( iX, iY );
			pPlayer->m_iStayInCell = 1;
			pPlayer->move->action = ObjectEvent::MOVE; // override figiting
			GetMainFrame()->traveller->m_iFollowingNPC = iPlayerNum;
			pPlayer->m_iFollowingNPC = -2; // the followee

			// NPC_FOLLOW is aloways followed by NPC_TALK
			// get the player number... 34 is main player
			pPlayer->m_iFollowingNPCTalk = PullOffInt( szRemainder );
			pPlayer->m_szFollowingNPCTalkNode = szRemainder;
		} else if (szCommand == CString("NPC_MOVE_TO_PLAYER") && !ignore) {
			// kill off an NPC
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );;
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_MOVE_TO_PLAYER.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Loaded in NPC_MOVE_TO_PLAYER.");
				continue;
			}

			pPlayer->m_ptStayInCell = GetMapMaster()->SetCell( GetMainFrame()->m_ptMap );
			pPlayer->m_iStayInCell = 1;
			pPlayer->SpeedUp();
			pPlayer->move->action = ObjectEvent::MOVE; // override figiting
		} else if (szCommand == CString("NPCTALK") && !ignore) {
			// kill off an NPC
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPCTALK.");
				continue;
			}
			CString szNode = szRemainder;

			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				CTalkEvent *pEvent = new CTalkEvent( "NPCTalk", 0, -1, iPlayerNum, szNode );
				pEvent->m_iOn = 1;
				pMainFrame->m_EventList.AddHead( pEvent );
			} else {
				pPlayer->m_iAlertedAction = Player::TALK;
				pPlayer->MessageNodeName = szNode;
			}
		} else if (szCommand == CString("NPC_VANISH") && !ignore) {
			// kill off an NPC
			szRemainder.TrimRight();
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );;
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_VANISH.");
				continue;
			}
			// now find the player
			CMainFrame *pMainFrame = GetMainFrame();
			CVanishEvent *pEvent = new CVanishEvent( "VanishNPC", 0, -1, iPlayerNum );
			pEvent->m_iOn = 1;
			if (pEvent->Do() != -1) // could not do it... add it to the list
				pMainFrame->m_EventList.AddHead( pEvent );
			else delete pEvent;

		} else if (szCommand == CString("NPC_FIGHT_NPC") && !ignore) {
			// kill off an NPC
			szRemainder.TrimRight();
			// get the player number... 34 is main player
			int iPlayerNum1 = PullOffInt( szRemainder );;
			if (iPlayerNum1 < 0) {
				DDMessageBox("Invalid Player Number #1 in NPC_FIGHT_NPC.");
				continue;
			}
			// get the player number... 34 is main player
			int iPlayerNum2 = PullOffInt( szRemainder );;
			if (iPlayerNum2 < 0) {
				DDMessageBox("Invalid Player Number #2 in NPC_FIGHT_NPC.");
				continue;
			}

			// now find the player
			Player *pPlayer1 = (Player *) FindPlayer( iPlayerNum1 );
			Player *pPlayer2 = (Player *) FindPlayer( iPlayerNum2 );
			if (pPlayer1 == NULL || pPlayer2 == NULL) {
				DDMessageBox("One of the player's not loaded in NPC_FIGHT_NPC");
				continue;
			} else {
				Group *pGrp1 = pPlayer1->Parent, *pGrp2 = pPlayer2->Parent;
				if (pGrp1 == NULL || pGrp2 == NULL || pGrp1 == pGrp2 ) {
					DDMessageBox("One of the player's has no Parent Group in NPC_FIGHT_NPC");
					continue;
				}
				pGrp1->SetHostile( 2, pGrp2 );
				pGrp2->SetHostile( 2, pGrp1 );
				pGrp1->Attack( pGrp2 );
			}
			
		} else if ((szCommand == CString("LOCKDOOR") || szCommand == CString("UNLOCKDOOR")) && !ignore) {
			// get the KeyNumber...
			int iKeyNum = PullOffInt( szRemainder );
			if (iKeyNum < 0) {
				DDMessageBox("Invalid Key Number in LOCKDOOR.");
				continue;
			}

			// now create the event
			CMainFrame *pMainFrame = (CMainFrame *) GetMainFrame();
			CChangeDoorEvent *pEvent = new CChangeDoorEvent( "LOCKDOOR", 0, -1, iKeyNum, 3 );
			pEvent->m_iOn = 1;
			pMainFrame->m_EventList.AddHead( pEvent );

		} else if (szCommand == CString("SIGNAL_EVENT") && !ignore) {
			// get the KeyNumber...
			int iKeyNum = PullOffInt( szRemainder );
			if (iKeyNum < 0) {
				DDMessageBox("Invalid Key Number in SIGNAL_EVENT.");
				continue;
			}
			int iSignal = PullOffInt( szRemainder );

			// now create the event
			CMainFrame *pMainFrame = (CMainFrame *) GetMainFrame();
			CChangeDoorEvent *pEvent = new CChangeDoorEvent( "SIGNAL_EVENT", 0, -1, iKeyNum, iSignal );
			pEvent->m_iOn = 1;
			pMainFrame->m_EventList.AddHead( pEvent );

		} else if (szCommand == CString("NPC_MOVE_PATTERN") && !ignore) {
			// set the Quasi-Random movement of a player
			// get the player number... 234 is main player
			int iPlayerNum = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_MOVE_PATTERN.");
				continue;
			}

			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			CMovePatternEvent *pEvent = new CMovePatternEvent( "NPC Move Pattern", 0, -1, iPlayerNum );
			int iDone = 0;
			while (!iDone) {
				int iX = PullOffInt( szRemainder );
				int iY = PullOffInt( szRemainder );
				if (iX == -1) iDone = 1;
				else pEvent->AddPosition( CPoint(iX, iY) );
			}

			pEvent->m_iOn = 1;
			int iRet = pEvent->Do();
			if (iRet == -1) {
				delete pEvent; 
			} else {
				pMainFrame->m_EventList.AddHead( pEvent );
			}

		} else if (szCommand == CString("NPC_MOVE_SEQUENCE") && !ignore) {
			// set the Quasi-Random movement of a player
			// get the player number... 234 is main player
			int iPlayerNum = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_MOVE_SEQUENCE.");
				continue;
			}

			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Invalid Player Number in NPC_MOVE_SEQUENCE.");
				continue;
			}

			// get list of moves
			CObList &Moves = pPlayer->m_MovesList;
			// delete old moves
			while (!Moves.IsEmpty()) {
				delete Moves.RemoveHead();
			}

			// put in new moves
			int iDone = 0;
		/*	while (!iDone) {
				int iX = PullOffInt( szRemainder );
				int iY = PullOffInt( szRemainder );
				if (iX == -1) iDone = 1;
				else {
					PlayerMoveTo *pMove = new PlayerMoveTo( iX, iY );
					Moves.AddTail( pMove );
				}
			}*/
			while (true) {
				int iX = PullOffInt( szRemainder );
                if (iX == -1) {
                    break;
                }
                int iY = PullOffInt( szRemainder );
			
                PlayerMoveTo *pMove = new PlayerMoveTo( iX, iY );
				Moves.AddTail( pMove );
			}

			PlayerMoveTo *pMove = (PlayerMoveTo *) Moves.RemoveHead();

			pPlayer->m_ptStayInCell = CPoint( pMove->x, pMove->y );
			pPlayer->m_iStayInCell = -2;
			pPlayer->SpeedUp();
			pPlayer->move->action = ObjectEvent::MOVE; // override figiting
		} else if (szCommand == CString("NPC_ACTIVATE") && !ignore) {
			// set the Quasi-Random movement of a player
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_ACTIVATE.");
				continue;
			}
			int iActivate = PullOffInt( szRemainder );

			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				// set up event
				CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
				CActivateEvent *pEvent = new CActivateEvent( "NPCActivate", 0, -1, iPlayerNum, iActivate );
				pEvent->m_iOn = 1;
				pMainFrame->m_EventList.AddHead( pEvent );
			} else
				pPlayer->Activate( iActivate );

		} else if (szCommand == CString("NPC_SLEEP") && !ignore ) {
			// set the Quasi-Random movement of a player
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_SLEEP.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Invalid Player Number in NPC_SLEEP.");
				continue;
			}

			int iSleep = PullOffInt( szRemainder ); 
			pPlayer->m_iSleepLevel = iSleep;

		} else if (szCommand == CString("NPC_ETHEREALIZE") && !ignore ) {
			// set the Quasi-Random movement of a player
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_ETHEREALIZE.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Invalid Player Number in NPC_ETHEREALIZE.");
				continue;
			}

			int iEthereal = PullOffInt( szRemainder ); 
			pPlayer->m_pMagicProp->m_iEthereal = iEthereal;

		} else if (szCommand == CString("NPC_MOVE_TO") && !ignore) {
			// move an NPC
			szRemainder.TrimRight();
			// get the player number... 34 is main player
			int iWhiteSpace = szRemainder.Find(' '); 
			CString m_szPlayerNum = szRemainder.Left( iWhiteSpace ); 
			szRemainder = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
			int iPlayerNum = atoi( m_szPlayerNum );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_MOVE_TO.");
				continue;
			}

			int iX = PullOffInt( szRemainder );
			int iY = PullOffInt( szRemainder );
			
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			CMoveToEvent *pEvent = new CMoveToEvent( "NPC Move To", 0, -1, iPlayerNum, 0, CPoint( iX, iY), 1 );
			pEvent->m_iOn = 1;
			pMainFrame->m_EventList.AddHead( pEvent );

		} else if (szCommand == CString("NPC_STAY") && !ignore) {
			// move an NPC
			int iPlayerNum = PullOffInt( szRemainder );
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Loaded in NPC_STAY.");
				continue;
			}
	
			int iImmobile = PullOffInt( szRemainder );

			if (pPlayer != NULL) {
				pPlayer->m_iImmobile = iImmobile;
			}

		} else if (szCommand == CString("GENERATE_RANDOM_MESSAGE") && !ignore) {
			// create a missive
			RandomMessage rm;
			Letter *pLetter = new Letter();
			pLetter->MessageNodeName = PullOffString( szRemainder );
			pLetter->m_szMessageFileName = CString("Buolkaloch.smb");
			pLetter->m_iRandSeed = ::rand() % 1000;
			pLetter->special_name = CString("Letter to ") + PullOffString( szRemainder );

			// first try main player, then go thru other players
			Object *pFoundObject = pLetter;
			int iIter = 0, iDone = 0;
			int iAllPlayersFull = 1;
			while (!iDone) {
				Player *pPlayer = NULL;
				if (iIter == 0) pPlayer = m_pTalk->m_pMainPlayer;
				else {
					Group *pGroup = m_pTalk->m_pMainPlayer->Parent;
					POSITION POS = pGroup->GetHeadPosition();
					int iWhich = 0;
					while (POS != NULL) {
						Member *pMem = (Member *) pGroup->GetNext( POS );
						if (pMem->Type() != PLAYER) continue;
						Player *pP2 = (Player *) pMem;
						if (pP2 != m_pTalk->m_pMainPlayer) {
							iWhich++;
							if (iWhich == iIter) {
								pPlayer = pP2;
								POS = NULL;
							}
						}
					}
				}

				iIter++;

				if (pPlayer == NULL) iDone = 1;
				if (iDone) continue; // get out

				int iSucRemove;
				if (m_pTalk->m_pOtherPlayer != NULL) 
					iSucRemove = m_pTalk->m_pOtherPlayer->CanRemoveItem( pFoundObject );
				else 
					iSucRemove = 1;
				int iSucAdd = (pPlayer->CanAddItem( pFoundObject ) > 0);
				// if sucessful, try giving it to other guy
				if (iSucRemove && iSucAdd) {
					if (m_pTalk->m_pOtherPlayer != NULL) 
						m_pTalk->m_pOtherPlayer->RemoveItem( pFoundObject );
					if (m_pTalk->m_pBook != NULL) {
						POSITION POS = m_pTalk->m_pBook->m_Items.Find( pFoundObject );
						if (POS != NULL) m_pTalk->m_pBook->m_Items.RemoveAt( POS );
					}
					pPlayer->AddItem( pFoundObject );
					pMainFrame->UpdatePlayerControls();
					pMainFrame->SetPlayer( pMainFrame->m_pPlayer );
					iAllPlayersFull = 0;
					iDone = 1;
				} else if (!iSucAdd) {
					//DDMessageBox( pPlayer->GetSpecialName() + " cannot add " + szRemainder );
				} else {
					if (m_pTalk->m_pOtherPlayer != NULL) 
						DDMessageBox( m_pTalk->m_pOtherPlayer->GetSpecialName() + " cannot remove " + szRemainder );
					else 
						DDMessageBox( m_pTalk->m_pBook->GetSpecialName() + " cannot remove " + szRemainder );
					iAllPlayersFull = 0;
					iDone = 1;
				}
			}
			if (iAllPlayersFull) {
				DDMessageBox( "All player's full.\n  Cannot add " + szRemainder );
			}

		} else if (szCommand == CString("CREATEBOOK") && !ignore) {
			// create a missive
			Book *pBook = new Book();
			pBook->special_name = PullOffMarkedString( szRemainder );
			pBook->MessageNodeName = PullOffString( szRemainder );
			pBook->m_szMessageFileName = PullOffString( szRemainder );

			// first try main player, then go thru other players
			Object *pFoundObject = pBook;
			int iIter = 0, iDone = 0;
			int iAllPlayersFull = 1;
			while (!iDone) {
				Player *pPlayer = NULL;
				if (iIter == 0) pPlayer = m_pTalk->m_pMainPlayer;
				else {
					Group *pGroup = m_pTalk->m_pMainPlayer->Parent;
					POSITION POS = pGroup->GetHeadPosition();
					int iWhich = 0;
					while (POS != NULL) {
						Member *pMem = (Member *) pGroup->GetNext( POS );
						if (pMem->Type() != PLAYER) continue;
						Player *pP2 = (Player *) pMem;
						if (pP2 != m_pTalk->m_pMainPlayer) {
							iWhich++;
							if (iWhich == iIter) {
								pPlayer = pP2;
								POS = NULL;
							}
						}
					}
				}

				iIter++;

				if (pPlayer == NULL) iDone = 1;
				if (iDone) continue; // get out

				int iSucRemove;
				if (m_pTalk->m_pOtherPlayer != NULL) 
					iSucRemove = m_pTalk->m_pOtherPlayer->CanRemoveItem( pFoundObject );
				else 
					iSucRemove = 1;
				int iSucAdd = (pPlayer->CanAddItem( pFoundObject ) > 0);
				// if sucessful, try giving it to other guy
				if (iSucRemove && iSucAdd) {
					if (m_pTalk->m_pOtherPlayer != NULL) 
						m_pTalk->m_pOtherPlayer->RemoveItem( pFoundObject );
					if (m_pTalk->m_pBook != NULL) {
						POSITION POS = m_pTalk->m_pBook->m_Items.Find( pFoundObject );
						if (POS != NULL) m_pTalk->m_pBook->m_Items.RemoveAt( POS );
					}
					pPlayer->AddItem( pFoundObject );
					pMainFrame->UpdatePlayerControls();
					pMainFrame->SetPlayer( pMainFrame->m_pPlayer );
					iAllPlayersFull = 0;
					iDone = 1;
				} else if (!iSucAdd) {
					//DDMessageBox( pPlayer->GetSpecialName() + " cannot add " + szRemainder );
				} else {
					if (m_pTalk->m_pOtherPlayer != NULL) 
						DDMessageBox( m_pTalk->m_pOtherPlayer->GetSpecialName() + " cannot remove " + szRemainder );
					else 
						DDMessageBox( m_pTalk->m_pBook->GetSpecialName() + " cannot remove " + szRemainder );
					iAllPlayersFull = 0;
					iDone = 1;
				}
			}
			if (iAllPlayersFull) {
				DDMessageBox( "All player's full.\n  Cannot add " + szRemainder );
			}

		} else if (szCommand == CString("SIGNAL") && !ignore) {
			// send a signal to the KeyNum
			int iKeyNum = PullOffInt( szRemainder );
			int iSignal = PullOffInt( szRemainder );

			// find KeyStorage
			CObList &KeyList = pMainFrame->m_KeyList;
			KeyStorage *pKeyFound = NULL;
			POSITION POS = KeyList.GetHeadPosition();
			while (POS != NULL) {
				KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
				if (pKeyStorage->m_iKeyNum == iKeyNum) {
					pKeyFound = pKeyStorage;
					POS = NULL;
				}
			}
			if (pKeyFound != NULL) { // found key
				CObList &Effected = pKeyFound->Attachments;
				POSITION pos = Effected.GetHeadPosition();
				while (pos != NULL) {
					Object *pEffected = (Object *) Effected.GetNext( pos );
					pEffected->ReceiveSignal( iSignal );
				}
			}
		} else if (szCommand == CString("CHANGEOWNER") && !ignore) {
			// send a signal to the KeyNum
			int iKeyNum = PullOffInt( szRemainder );
			int iPlayerNum = PullOffInt( szRemainder );

			// find KeyStorage
			CObList &KeyList = pMainFrame->m_KeyList;
			KeyStorage *pKeyFound = NULL;
			POSITION POS = KeyList.GetHeadPosition();
			while (POS != NULL) {
				KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
				if (pKeyStorage->m_iKeyNum == iKeyNum) {
					pKeyFound = pKeyStorage;
					POS = NULL;
				}
			}
			if (pKeyFound != NULL) { // found key
				CObList &Effected = pKeyFound->Attachments;
				POSITION pos = Effected.GetHeadPosition();
				while (pos != NULL) {
					Object *pEffected = (Object *) Effected.GetNext( pos );
					pEffected->SetOwner( iPlayerNum );
				}
			}
		} else if (szCommand == CString("RENAME") && !ignore) {
			// the player learns a spell
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in RENAME.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) pMainFrame->PlayerArray[ iPlayerNum ];
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Found in RENAME.");
				continue;
			}

			pPlayer->special_name = szRemainder;
			pMainFrame->UpdatePlayerControls();	
		} else if (szCommand == CString("TIMEDELAY") && !ignore) {
			// delay time by X hours
			int iHours = PullOffInt( szRemainder );
			if (iHours < 1) continue;

			pMainFrame->m_pTimeOfDay->ForwardHours( iHours );
		} else if (szCommand == CString("TEACHSPELL") && !ignore) {
			// the player learns a spell
			// get the player number... 34 is main player
			int iPlayerNum = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in TEACHSPELL.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) pMainFrame->PlayerArray[ iPlayerNum ];
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Found in TEACHSPELL.");
				continue;
			}

			// now get the spell
			szRemainder.TrimLeft(); 
			szRemainder.TrimRight(); 
			CString szSpellName = szRemainder;
			szSpellName.TrimLeft();
			szSpellName.TrimRight();
			Spell *pSpell = NULL;
            if (SpellList.IsEmpty ()) {
              MakeSpellList ();
            }
			POSITION POS = SpellList.GetHeadPosition();
			while (POS != NULL) {
				Spell *pTempSpell = (Spell *) SpellList.GetNext( POS );
				if (pTempSpell->GetSpecialName() == szSpellName) {
					pSpell = pTempSpell;
					POS = NULL;
				}
			}
			if (pSpell == NULL) {
				CString szError;
				szError.Format("Spell %s not found in TEACHSPELL.", szSpellName );
				DDMessageBox( szError );
				continue;
			}

			// now give the spell to the player
			if (pPlayer->AddSpell( pSpell )) {

				// now add some experience for learning the spell
				pPlayer->ReceiveExperience( 250.0, Player::MAGIC );
				pPlayer->magic->ReceiveSkill( pSpell->SpellType(), 5.0 );

				pPlayer->CalculateLevels();
			}
		} else if (szCommand == CString("GAINEXP") && !ignore) {
			szRemainder.TrimLeft(); 
			szRemainder.TrimRight(); 
			CString szSpellName = szRemainder;
			DDMessageBox("GAINEXP not implemented yet!");
		} else if (szCommand == CString("NPC_SETLEVEL") && !ignore) {
			int iPlayerNum = PullOffInt( szRemainder );
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in NPC_SETLEVEL.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) pMainFrame->PlayerArray[ iPlayerNum ];
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Found in NPC_SETLEVEL.");
				continue;
			}

			int iLevel = PullOffInt( szRemainder );
			if ( pPlayer->GetLevel() < (double) iLevel) {
				pPlayer->SetLevel( iLevel );
			}
		} else if (szCommand == CString("GIVEITEM") && !ignore) {
			// the player takes an item from other
			szRemainder.TrimLeft();
			szRemainder.TrimRight();
			// clip the dollar signs
			szRemainder = szRemainder.Left( szRemainder.GetLength() - 1 );
			szRemainder = szRemainder.Right( szRemainder.GetLength() - 1 );
			CString &ItemName = szRemainder;
			// whatever is left is the item's special name
			
			// search for item amongst other's items
			Object *pFoundObject = NULL;
			Player *pFoundPlayer = NULL;

			// first try main player, then go thru other players
			int iIter = 0, iDone = 0;
			while (!iDone) {
				Player *pPlayer = NULL;
				if (iIter == 0) pPlayer = m_pTalk->m_pMainPlayer;
				else {
					Group *pGroup = m_pTalk->m_pMainPlayer->Parent;
					POSITION POS = pGroup->GetHeadPosition();
					int iWhich = 0;
					while (POS != NULL) {
						Member *pMem = (Member *) pGroup->GetNext( POS );
						if (pMem->Type() != PLAYER) continue;
						Player *pP2 = (Player *) pMem;
						if (pP2 != m_pTalk->m_pMainPlayer) {
							iWhich++;
							if (iWhich == iIter) {
								pPlayer = pP2;
								POS = NULL;
							}
						}
					}
				}

				iIter++;

				if (pPlayer == NULL) iDone = 1;
				if (iDone) continue; // get out

				CObList Items;  pPlayer->GetAllItems( Items );
				POSITION POS = Items.GetHeadPosition();
				while (POS != NULL && pFoundObject == NULL) {
					Object *pObj = (Object *) Items.GetNext( POS );
					if (pObj->GetSpecialName() == ItemName) {
						pFoundObject = pObj; // we have a match
						pFoundPlayer = pPlayer;
						iDone = 1;
					}
				}
			}

			if (pFoundObject != NULL) {
				// try removing it and adding it 
				int iSucRemove = pFoundPlayer->CanRemoveItem( pFoundObject );
				int iSucAdd = (m_pTalk->m_pOtherPlayer->CanAddItem( pFoundObject ) > 0);
				// if sucessful, try giving it to other guy
				if (iSucRemove && iSucAdd) {
					pFoundPlayer->RemoveItem( pFoundObject );
					m_pTalk->m_pOtherPlayer->AddItem( pFoundObject );
					pMainFrame->UpdatePlayerControls();
					pMainFrame->SetPlayer( pMainFrame->m_pPlayer );
				} else if (!iSucAdd) {
					DDMessageBox( m_pTalk->m_pOtherPlayer->GetSpecialName() + " cannot add " + szRemainder );
				} else {
					DDMessageBox( pFoundPlayer->GetSpecialName() + " cannot remove " + szRemainder );
				}
			} else {
				if (pFoundPlayer != NULL) 
					DDMessageBox( pFoundPlayer->GetSpecialName() + " does not have " + szRemainder );
				else 
					DDMessageBox( "No one has " + szRemainder );
			}
		} else if (szCommand == CString("DELETEITEM") && !ignore) {
			// the player takes an item from other
			szRemainder.TrimLeft();
			szRemainder.TrimRight();
			// clip the dollar signs
			szRemainder = szRemainder.Left( szRemainder.GetLength() - 1 );
			szRemainder = szRemainder.Right( szRemainder.GetLength() - 1 );
			CString &ItemName = szRemainder;
			// whatever is left is the item's special name
			
			// search for item amongst other's items
			Object *pFoundObject = NULL;
			Player *pFoundPlayer = NULL;

/*			// first try main player, then go thru other players
			int iIter = 0, iDone = 0;
			while (!iDone) {
				Player *pPlayer = NULL;
				if (iIter == 0) pPlayer = m_pTalk->m_pMainPlayer;
				else {
					Group *pGroup = m_pTalk->m_pMainPlayer->Parent;
					POSITION POS = pGroup->GetHeadPosition();
					int iWhich = 0;
					while (POS != NULL) {
						Member *pMem = (Member *) pGroup->GetNext( POS );
						if (pMem->Type() != PLAYER) continue;
						Player *pP2 = (Player *) pMem;
						if (pP2 != m_pTalk->m_pMainPlayer) {
							iWhich++;
							if (iWhich == iIter) {
								pPlayer = pP2;
								POS = NULL;
							}
						}
					}
				}

				iIter++;

				if (pPlayer == NULL) iDone = 1;
				if (iDone) continue; // get out

				CObList Items;  pPlayer->GetAllItems( Items );
				POSITION POS = Items.GetHeadPosition();
				while (POS != NULL && pFoundObject == NULL) {
					Object *pObj = (Object *) Items.GetNext( POS );
					if (pObj->GetSpecialName() == ItemName) {
						pFoundObject = pObj; // we have a match
						pFoundPlayer = pPlayer;
						iDone = 1;
					}
				}
			}
*/
			if (/*pFoundObject != NULL*/
                m_pTalk->m_pMainPlayer->Parent->FindItem (pFoundObject,
                                            pFoundPlayer, ItemName, 1) ) {
				// try removing it and adding it 
				int iSucRemove = pFoundPlayer->CanRemoveItem( pFoundObject );
				// if sucessful, try giving it to other guy
				if (iSucRemove) {
					pFoundPlayer->RemoveItem( pFoundObject );
					delete pFoundObject;
					pMainFrame->UpdatePlayerControls();
					pMainFrame->SetPlayer( pMainFrame->m_pPlayer );
				} else {
					DDMessageBox( pFoundPlayer->GetSpecialName() + " cannot remove " + szRemainder );
				}
			} else {
				DDMessageBox( pFoundPlayer->GetSpecialName() + " does not have " + szRemainder );
			}
		} else if (szCommand == CString("DELETEITEM") && !ignore) {
			// the player takes an item from other
			szRemainder.TrimLeft();
			szRemainder.TrimRight();
			// clip the dollar signs
			szRemainder = szRemainder.Left( szRemainder.GetLength() - 1 );
			szRemainder = szRemainder.Right( szRemainder.GetLength() - 1 );
			CString &ItemName = szRemainder;
			// whatever is left is the item's special name
			
			// search for item amongst other's items
			Object *pFoundObject = NULL;
			Player *pFoundPlayer = NULL;

			// first try main player, then go thru other players
			int iIter = 0, iDone = 0;
			while (!iDone) {
				Player *pPlayer = NULL;
				if (iIter == 0) pPlayer = m_pTalk->m_pMainPlayer;
				else {
					Group *pGroup = m_pTalk->m_pMainPlayer->Parent;
					POSITION POS = pGroup->GetHeadPosition();
					int iWhich = 0;
					while (POS != NULL) {
						Member *pMem = (Member *) pGroup->GetNext( POS );
						if (pMem->Type() != PLAYER) continue;
						Player *pP2 = (Player *) pMem;
						if (pP2 != m_pTalk->m_pMainPlayer) {
							iWhich++;
							if (iWhich == iIter) {
								pPlayer = pP2;
								POS = NULL;
							}
						}
					}
				}

				iIter++;

				if (pPlayer == NULL) iDone = 1;
				if (iDone) continue; // get out

				CObList Items;  pPlayer->GetAllItems( Items );
				POSITION POS = Items.GetHeadPosition();
				while (POS != NULL && pFoundObject == NULL) {
					Object *pObj = (Object *) Items.GetNext( POS );
					if (pObj->GetSpecialName() == ItemName) {
						pFoundObject = pObj; // we have a match
						pFoundPlayer = pPlayer;
						iDone = 1;
					}
				}
			}

			if (pFoundObject != NULL) {
				// try removing it and adding it 
				int iSucRemove = pFoundPlayer->CanRemoveItem( pFoundObject );
				// if sucessful, try giving it to other guy
				if (iSucRemove) {
					pFoundPlayer->RemoveItem( pFoundObject );
					delete pFoundObject;
					pMainFrame->UpdatePlayerControls();
					pMainFrame->SetPlayer( pMainFrame->m_pPlayer );
				} else {
					DDMessageBox( pFoundPlayer->GetSpecialName() + " cannot remove " + szRemainder );
				}
			} else {
				DDMessageBox( pFoundPlayer->GetSpecialName() + " does not have " + szRemainder );
			}
		} else if (szCommand == CString("DELETE_OBJECT") && !ignore) {
			int iKeyNum = PullOffInt( szRemainder );

			// find KeyStorage
			CObList &KeyList = pMainFrame->m_KeyList;
			KeyStorage *pKeyFound = NULL;
			POSITION POS = KeyList.GetHeadPosition();
			while (POS != NULL) {
				KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
				if (pKeyStorage->m_iKeyNum == iKeyNum) {
					pKeyFound = pKeyStorage;
					POS = NULL;
				}
			}
			int iDeleted = 0;
			if (pKeyFound != NULL) { // found key
				CObList &Effected = pKeyFound->Attachments;
				POSITION pos = Effected.GetHeadPosition();
				while (pos != NULL) {
					Object *pEffected = (Object *) Effected.GetNext( pos );
					ObjectHolder *pHolder = pEffected->m_pHolder;
					if (pHolder != NULL)
						GetMapMaster()->Remove( pHolder->pos, pHolder );
					delete pEffected;
					if (pHolder != NULL) delete pHolder;
					iDeleted = 1;
				}
			}

			if (!iDeleted) DDMessageBox("Error deleting item.");

		} else if (szCommand == CString("BOARD") && !ignore) {

			// board (0,1)
			int iBoard = PullOffInt( szRemainder );

			// find KeyStorage
			int iKeyNum = PullOffInt( szRemainder );
			CObList &KeyList = pMainFrame->m_KeyList;
			KeyStorage *pKeyFound = NULL;
			POSITION POS = KeyList.GetHeadPosition();
			while (POS != NULL) {
				KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
				if (pKeyStorage->m_iKeyNum == iKeyNum) {
					pKeyFound = pKeyStorage;
					POS = NULL;
				}
			}
			
			Object *pTarget = NULL;
			if (pKeyFound != NULL) { // found key
				CObList &Effected = pKeyFound->Attachments;
				POSITION pos = Effected.GetHeadPosition();
				while (pos != NULL && pTarget==NULL ) {
					Object *pEffected = (Object *) Effected.GetNext( pos );
					if (pEffected->Type() == TRAVERSABLE || pEffected->Type() == PLAYER /*dragon*/) {
						pTarget = (Object *) pEffected;
					}
				}
			}

			// got traversable... now get group
			int iPlayerNum = PullOffInt( szRemainder );;
			if (iPlayerNum < 0) {
				DDMessageBox("Invalid Player Number in BOARD.");
				continue;
			}
			// now find the player
			Player *pPlayer = (Player *) FindPlayer( iPlayerNum );
			if (pPlayer == NULL) {
				DDMessageBox("Player Not Loaded in BOARD.");
				continue;
			}

			app_assert( pTarget != NULL /*in board*/ );
			if (iBoard) pTarget->SetOwner( iPlayerNum );
			if (!iBoard) { // disembarking (up the wrong tree)
				// be sure you're not over water
				CPoint ptCell = GetMapMaster()->SetCell( pPlayer->pos );
				if (!GetMapMaster()->RelativeCell( ptCell, ptCell )) continue;
				MapCell &cell = GetMapMaster()->cellarray[ptCell.x][ptCell.y];

				const int &iWhichImage = cell.WhichImage();
				if (iWhichImage == MapCell::WATER) continue;
			}
			pTarget->ReceiveSignal( iBoard, pPlayer );			

		} else if (szCommand == CString("IF") && !ignore) {
			int iIsTrue = Conditional( Line );
			if (iIsTrue) {
				Line.TrimLeft(); 
				Line.TrimRight(); 
				int iWhiteSpace = Line.Find(' '); 
				szCommand = Line.Left( iWhiteSpace ); 
				szRemainder = Line.Right( Line.GetLength() - iWhiteSpace - 1 ); 
				if (szCommand == CString("SET") && !ignore ) {
					Set( szRemainder );
				} else if (szCommand == CString("GOTO") ) {
					Goto( szRemainder );
					done = 2;
				} else if (szCommand == CString("PAY") && !ignore) {
					// the player takes money from other
					szRemainder.TrimLeft();
					szRemainder.TrimRight();
					// get the type -- COPPER, GOLD, SILVER...
					int iWhiteSpace = szRemainder.Find(' '); 
					CString m_szMoneyName = szRemainder.Left( iWhiteSpace ); 
					szRemainder = szRemainder.Right( Line.GetLength() - iWhiteSpace - 1 ); 
					int iAmount = atoi( szRemainder );
					if (iAmount < 1) continue;
					
					// search for money amongst other's items
					Money *pMoney = m_pTalk->m_pMainPlayer->GetMoney();

					int iFail = 0;
					if (pMoney == NULL) { 
						iFail = 1;
					}

					if (!iFail) {
						if (pMoney->m_iBulkNum >= iAmount) {
							if (m_pTalk->m_pMainPlayer->CanRemoveItem( pMoney, iAmount )) 
								m_pTalk->m_pMainPlayer->RemoveItem( pMoney, iAmount);
							else iFail = 1;
						} else iFail = 1;
					}

					if (iFail) {
						DDMessageBox( m_pTalk->m_pMainPlayer->GetSpecialName() + " cannot affort that!" );
					} else {
						pMainFrame->ShowPlayerControls(); // gotta re-show them too
					}
				}
			}
		} else if (!ignore) {
			Line.TrimRight(); 
			int end = Line.GetLength() - 1; 
			if (end > 0) // two spaces for end of sentence 
				if (Line[end] == '.') Line = Line + CString(" "); 
			Line = Line + CString(" "); 
 
			m_szMessage = m_szMessage + Line; 
		}
	}

	// lets scan the message for replacement words, such as $PLAYER
	ScanMessage( m_szMessage );

	return done-1;  // GOTO returns 1, OPTIONS returns 0
}

int CMessageNode::GetNextNodes( const int &ignore ) {
	CArchive &ar = *m_pArchive;

	if (ignore) return 1;

	CString Line; 
	// get next nodes 
	int iDone = 0;
	noptions = 0;
	while (!iDone) {
		CString Line; 
		iDone = ReadLineUnscrambled( m_iLineNum, Line );

		Line.TrimLeft(); 
		Line.TrimRight(); 
		if (Line.GetLength() < 1) continue;
		if (Line[0] == '#') continue;

		int iWhiteSpace = Line.Find(' '); 

		CString szCommand = Line.Left( iWhiteSpace );
		int iAddOption = 1;
		if (szCommand == CString("IF")) {
			iAddOption = Conditional( Line );
		} else if (szCommand == CString("NODE")) {
			iAddOption = 0;
			iDone = 1;
		}

		if (iAddOption) {
			noptions++;
			iWhiteSpace = Line.Find(' '); 
			CString szNextNodeName = Line.Left( iWhiteSpace ); 
			CString szNextQuery = Line.Right( Line.GetLength() - iWhiteSpace - 1); 
			ScanMessage( szNextQuery ); // replace key words, like $PLAYER
			CMessageNode *pNewNode = new CMessageNode();
			pNewNode->Init(m_pTalk, m_szFileName, szNextNodeName, szNextQuery) ;
			node.AddHead( pNewNode ); 
		}
	} 
	return 1;
}

void CMessageNode::ScanMessage( CString &szMessage ) {
	int iWhere;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	CString szName("Oops"), szDogName("Oops");
	if (pMainFrame->traveller != NULL) {
		szName = pMainFrame->m_szName;
		szDogName = pMainFrame->m_szDogName;
	}

	// replace all occurances of $PLAYER
	while ((iWhere=szMessage.Find( "$PLAYER" )) != -1 ) {
		CString szLeft = szMessage.Left( iWhere );
		CString szRight = szMessage.Right( szMessage.GetLength() - (iWhere+7) );

		szMessage = szLeft + szName + szRight;
	}

	// replace all occurances of $DOG
	while ((iWhere=szMessage.Find( "$DOG" )) != -1 ) {
		CString szLeft = szMessage.Left( iWhere );
		CString szRight = szMessage.Right( szMessage.GetLength() - (iWhere+4) );

		szMessage = szLeft + szDogName + szRight;
	}

	// replace all occurances of $HE
	while ((iWhere=szMessage.Find( "$he" )) != -1 ) {
		CString szLeft = szMessage.Left( iWhere );
		CString szRight = szMessage.Right( szMessage.GetLength() - (iWhere+3) );
		CString szHe;
		if (m_pTalk->m_pOtherPlayer->m_iGender == Player::MALE) szHe = CString("he");
		else szHe = CString("she");

		szMessage = szLeft + szHe + szRight;
	}

	while ((iWhere=szMessage.Find( "$his" )) != -1 ) {
		CString szLeft = szMessage.Left( iWhere );
		CString szRight = szMessage.Right( szMessage.GetLength() - (iWhere+4) );
		CString szHe;
		if (m_pTalk->m_pOtherPlayer->m_iGender == Player::MALE) szHe = CString("his");
		else szHe = CString("her");

		szMessage = szLeft + szHe + szRight;
	}

	while ((iWhere=szMessage.Find( "$CALL" )) != -1 ) {
		CString szLeft = szMessage.Left( iWhere );
		CString szRight = szMessage.Right( szMessage.GetLength() - (iWhere+5) );
		CString szNode = PullOffString( szRight );
		szRight.TrimLeft();
		szRight.TrimRight();

		CMessageNode CallNode;
		CallNode.Init( m_pTalk, m_szFileName, szNode );
		int iSuccess = CallNode.MessageLoad();
		CString szCallMessage = CallNode.m_szMessage;
		szCallMessage.TrimLeft();
		szCallMessage.TrimRight();

		szMessage = szLeft + szCallMessage + szRight;
	}

	// replace all occurances of $LINE
	while ((iWhere=szMessage.Find( "$LINE" )) != -1 ) {
		CString szLeft = szMessage.Left( iWhere );
		CString szRight = szMessage.Right( szMessage.GetLength() - (iWhere+5) );

		szMessage = szLeft + CString("\r") + szRight;
	}

	// replace all occurances of RANDOM_MESSAGE
	while ((iWhere=szMessage.Find( "RANDOM_MESSAGE" )) != -1 ) {
		RandomMessage rm( m_pTalk->m_pBook->m_iRandSeed );
		CString szMsg = rm.GenerateMessage();
		CString szLeft = szMessage.Left( iWhere );
		CString szRight = szMessage.Right( szMessage.GetLength() - (iWhere+14) );

		szMessage = szLeft + szMsg + szRight;
	}
}

int CMessageNode::Conditional( CString &szPhrase ) {
	
	// peel the IF off first
	int iWhiteSpace = szPhrase.Find(' '); 
	CString szRemainder = szPhrase.Right( szPhrase.GetLength() - iWhiteSpace - 1 ); 

	// do a quick check to see if this is a HAVEITEM check
	CString szHaveItem("HAVEITEM");
	int iPhrase = szPhrase.Find(szHaveItem);
	if (iPhrase >= 0) {
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iPhrase - szHaveItem.GetLength() + 2 );
		// szRemainder is now everything after the HAVEITEM

		CString szName = PullOffMarkedString( szRemainder );
		/*
		int iDollar = szRemainder.Find('$');
		CString szName = szRemainder.Right( szRemainder.GetLength() - iDollar - 1 );
		szRemainder = szName;
		iDollar = szName.Find('$');
		szName = szName.Left( iDollar );
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iDollar - 1 );
		// szName is now the item
		*/
		szRemainder.TrimLeft();
		szPhrase = szRemainder;
		// szRemainder is everthing after the item

		// check if player has item
		Object *pFoundObject = NULL;
/*		// first try main player, then go thru other players
		int iIter = 0, iDone = 0;
		while (!iDone) {
			Player *pPlayer = NULL;
			if (iIter == 0) pPlayer = m_pTalk->m_pMainPlayer;
			else {
				Group *pGroup = m_pTalk->m_pMainPlayer->Parent;
				POSITION POS = pGroup->GetHeadPosition();
				int iWhich = 0;
				while (POS != NULL) {
					Member *pMem = (Member *) pGroup->GetNext( POS );
					if (pMem->Type() != PLAYER) continue;
					Player *pP2 = (Player *) pMem;
					if (pP2 != m_pTalk->m_pMainPlayer) {
						iWhich++;
						if (iWhich == iIter) {
							pPlayer = pP2;
							POS = NULL;
						}
					}
				}
			}

			iIter++;

			if (pPlayer == NULL) iDone = 1;
			if (iDone) continue; // get out
			CObList Items;
			pPlayer->GetAllItems( Items );
			POSITION POS = Items.GetHeadPosition();
			while (POS != NULL && pFoundObject == NULL) {
				Object *pObj = (Object *) Items.GetNext( POS );
				if (pObj->GetSpecialName() == szName) {
					pFoundObject = pObj; // we have a match
					iDone = 1;
				}
			}
		}

		if (pFoundObject != NULL) return 1;
		else return 0;*/

        Player* pPlayer = NULL;
        return m_pTalk->m_pMainPlayer->Parent->
                        FindItem (pFoundObject, pPlayer, szName, 1 | 2);
	}
	CString szObjectExists("OBJECT_EXISTS");
	iPhrase = szPhrase.Find(szObjectExists);
	if (iPhrase >= 0) {
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iPhrase - szObjectExists.GetLength() + 2 );
		// szRemainder is now everything after the HAVEITEM

		szRemainder.TrimLeft();
		szRemainder.TrimRight();
		int iWhiteSpace = szRemainder.Find(' '); 
		CString m_szKeyNum = szRemainder.Left( iWhiteSpace );
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
		int iKeyNum = atoi( m_szKeyNum );
		szPhrase = szRemainder;
		
		// find KeyStorage
		CMainFrame *pMainFrame = GetMainFrame();
		CObList &KeyList = pMainFrame->m_KeyList;
		KeyStorage *pKeyFound = NULL;
		POSITION POS = KeyList.GetHeadPosition();
		while (POS != NULL) {
			KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
			if (pKeyStorage->m_iKeyNum == iKeyNum) {
				pKeyFound = pKeyStorage;
				POS = NULL;
			}
		}
		if (pKeyFound == NULL) return 0;

		CObList &Effected = pKeyFound->Attachments;
		if (Effected.GetCount() > 0) return 1;
		else return 0;
	}
	CString szCanPay("CANPAY");
	iPhrase = szPhrase.Find(szCanPay);
	if (iPhrase >= 0) {
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iPhrase - szCanPay.GetLength() + 2 );
		// szRemainder is now everything after the CANPAY

		// the player takes money from other
		szRemainder.TrimLeft();
		szRemainder.TrimRight();
		// get the type -- COPPER, GOLD, SILVER...
		int iWhiteSpace = szRemainder.Find(' '); 
		CString m_szMoneyName = szRemainder.Left( iWhiteSpace ); 
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
		iWhiteSpace = szRemainder.Find(' ');
		CString m_szAmount = szRemainder.Left( iWhiteSpace );
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
		int iAmount = atoi( m_szAmount );
		if (iAmount < 1) return 1;
		szPhrase = szRemainder;
		
		// search for money amongst other's items
		Money *pMoney = m_pTalk->m_pMainPlayer->GetMoney();

		int iSucceed = 1;
		if (pMoney == NULL) { 
			iSucceed = 0;
		}

		if (iSucceed) {
			if (pMoney->m_iBulkNum >= iAmount) {
				if (!m_pTalk->m_pMainPlayer->CanRemoveItem( pMoney, iAmount )) 
					iSucceed = 0;
			} else iSucceed = 0;
		}

		return iSucceed;
	}
	CString szGroupDead("GROUPDEAD");
	iPhrase = szPhrase.Find(szGroupDead);
	if (iPhrase >= 0) {
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iPhrase - szGroupDead.GetLength() + 2 );
		// szRemainder is now everything after the GROUPDEAD

		szRemainder.TrimLeft();
		szRemainder.TrimRight();
		// get the group number
		int iWhiteSpace = szRemainder.Find(' '); 
		CString m_szGroupNum = szRemainder.Left( iWhiteSpace );
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
		int iGroupNum = atoi( m_szGroupNum );
		szPhrase = szRemainder;
		
		CMainFrame *pMainFrame = GetMainFrame();
		if (iGroupNum >= pMainFrame->GroupArray.GetSize()) return 0;
		Group *pGroup = (Group *) pMainFrame->GroupArray[ iGroupNum ];
		if (pGroup == NULL) return 0;

		POSITION POS = pGroup->GetHeadPosition();
		while (POS != NULL) {
			Member *pMem = (Member *) pGroup->GetNext( POS );
			if (pMem->Type() != PLAYER) continue;
			Player *pPlayer = (Player *) pMem;
			if (pPlayer->living) return 0;
		}

		return 1;
	}
	CString szOnBoard("ONBOARD");
	iPhrase = szPhrase.Find(szOnBoard);
	if (iPhrase >= 0) {
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iPhrase - szOnBoard.GetLength() + 2 );
		// szRemainder is now everything after the ONBOARD

		szRemainder.TrimLeft();
		szRemainder.TrimRight();
		CMainFrame *pMainFrame = GetMainFrame();
	
		// find KeyStorage
		int iKeyNum = PullOffInt( szRemainder );
		szPhrase = szRemainder;
		CObList &KeyList = pMainFrame->m_KeyList;
		KeyStorage *pKeyFound = NULL;
		POSITION POS = KeyList.GetHeadPosition();
		while (POS != NULL) {
			KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
			if (pKeyStorage->m_iKeyNum == iKeyNum) {
				pKeyFound = pKeyStorage;
				POS = NULL;
			}
		}
		
		Object *pTarget = NULL;
		if (pKeyFound != NULL) { // found key
			CObList &Effected = pKeyFound->Attachments;
			POSITION pos = Effected.GetHeadPosition();
			while (pos != NULL && pTarget==NULL ) {
				Object *pEffected = (Object *) Effected.GetNext( pos );
				if (pEffected->Type() == TRAVERSABLE || pEffected->Type() == PLAYER /*dragon*/) {
					pTarget = (Object *) pEffected;
				}
			}
		}

		if (pTarget == NULL) return 0;

		// found the target... is it ship or Dragon
		if (pTarget->Type() == TRAVERSABLE) { // ship
			Ship *pShip = (Ship *) pTarget;
			if (pMainFrame->traveller == NULL) return 0;
			if (pShip->m_Traversing.Find( pMainFrame->traveller->m_pHolder )) return 1;
			else return 0;
		} else {
			Dragon *pDragon = (Dragon *) pTarget;
			if (pMainFrame->traveller == NULL) return 0;
			if (pDragon->m_pTraversable->m_Traversing.Find( pMainFrame->traveller->m_pHolder)) return 1;
			else return 0;
		}

		return 1;
	}
	CString szIsDoorOpen("ISDOOROPEN"), szIsDoorClosed("ISDOORCLOSED");
	iPhrase = szPhrase.Find(szIsDoorOpen);
	int iPhrase2 = szPhrase.Find(szIsDoorClosed);
	if (iPhrase >= 0 || iPhrase2 >= 0) {
		int iState;
		if (iPhrase >= 0) {
			iState = 1;
			szRemainder = szRemainder.Right( szRemainder.GetLength() - iPhrase - szIsDoorOpen.GetLength() + 2 );
		} else {
			iState = 2;
			szRemainder = szRemainder.Right( szRemainder.GetLength() - iPhrase2 - szIsDoorClosed.GetLength() + 2 );
		}
		// szRemainder is now everything after the GROUPDEAD

		szRemainder.TrimLeft();
		szRemainder.TrimRight();
		int iWhiteSpace = szRemainder.Find(' '); 
		CString m_szKeyNum = szRemainder.Left( iWhiteSpace );
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
		int iKeyNum = atoi( m_szKeyNum );
		szPhrase = szRemainder;
		
		// find KeyStorage
		CMainFrame *pMainFrame = GetMainFrame();
		CObList &KeyList = pMainFrame->m_KeyList;
		KeyStorage *pKeyFound = NULL;
		POSITION POS = KeyList.GetHeadPosition();
		while (POS != NULL) {
			KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
			if (pKeyStorage->m_iKeyNum == iKeyNum) {
				pKeyFound = pKeyStorage;
				POS = NULL;
			}
		}
		if (pKeyFound == NULL) return 0;

		CObList &Effected = pKeyFound->Attachments;
		POSITION pos = Effected.GetHeadPosition();
		while (pos != NULL) {
			Object *pEffected = (Object *) Effected.GetNext( pos );
			if (pEffected->Type() == WALL) {
				Wall *pWall = (Wall *) pEffected;
				if (pWall->m_iState == Wall::OPEN && iState == Wall::OPEN) return 1;
				if ((pWall->m_iState == Wall::CLOSED || pWall->m_iState == Wall::LOCKED) && iState == Wall::CLOSED) 
					return 1;
			}
		}

		return 0;
	}
	CString szState("STATE");
	iPhrase = szPhrase.Find(szState);
	if (iPhrase >= 0) {
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iPhrase - szState.GetLength() + 2 );
		// szRemainder is now everything after the GROUPDEAD

		szRemainder.TrimLeft();
		szRemainder.TrimRight();

		int iKeyNum = PullOffInt( szRemainder );
		int iState = PullOffInt( szRemainder );
		szPhrase = szRemainder;
		
		// find KeyStorage
		CMainFrame *pMainFrame = GetMainFrame();
		CObList &KeyList = pMainFrame->m_KeyList;
		KeyStorage *pKeyFound = NULL;
		POSITION POS = KeyList.GetHeadPosition();
		while (POS != NULL) {
			KeyStorage *pKeyStorage = (KeyStorage *) KeyList.GetNext( POS );
			if (pKeyStorage->m_iKeyNum == iKeyNum) {
				pKeyFound = pKeyStorage;
				POS = NULL;
			}
		}
		if (pKeyFound == NULL) return 0;

		CObList &Effected = pKeyFound->Attachments;
		POSITION pos = Effected.GetHeadPosition();
		while (pos != NULL) {
			Object *pEffected = (Object *) Effected.GetNext( pos );
			if (pEffected->m_iValue == iState) return 1;
		}

		return 0;
	}
	CString szIsInCell("ISINCELLS");
	iPhrase = szPhrase.Find(szIsInCell);
	if (iPhrase >= 0 || iPhrase2 >= 0) {
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iPhrase - szIsInCell.GetLength() + 2 );
		// szRemainder is now everything after the GROUPDEAD

		szRemainder.TrimLeft();
		szRemainder.TrimRight();
		int iX1, iX2, iY1, iY2;
		int iWhiteSpace = szRemainder.Find(' '); 
		CString szX = szRemainder.Left( iWhiteSpace ); 
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
		szRemainder.TrimLeft();
		iWhiteSpace = szRemainder.Find(' ');
		if (iWhiteSpace < 0 && szRemainder.GetLength()>0) {
			iY1 = atoi( szRemainder );
		} else {
			CString szY = szRemainder.Left( iWhiteSpace ); 
			iY1 = atoi( szY );
			szRemainder = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
			szRemainder.TrimLeft();
		}
		iX1 = atoi( szX );

		iWhiteSpace = szRemainder.Find(' '); 
		szX = szRemainder.Left( iWhiteSpace ); 
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
		szRemainder.TrimLeft();
		iWhiteSpace = szRemainder.Find(' ');
		if (iWhiteSpace < 0 && szRemainder.GetLength()>0) {
			iY2 = atoi( szRemainder );
		} else {
			CString szY = szRemainder.Left( iWhiteSpace ); 
			iY2 = atoi( szY );
		}
		iX2 = atoi( szX );
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
		szRemainder.TrimLeft();
		szPhrase = szRemainder;

		CPoint ptCell = GetMapMaster()->SetCell( m_pTalk->m_pMainPlayer->pos );
		if (ptCell.x >= iX1 && ptCell.x <= iX2 && ptCell.y >= iY1 && ptCell.y <= iY2) return 1;
		else return 0;
	}



	// checking a value of a variable
	// the operator must be: 
	// ==  0
	// !=  1
	// <   2
	// >   3
	int iEquals = -1, iOperator;
	if ((iEquals = szRemainder.Find("==")) != -1) iOperator = 0;
	else if ((iEquals = szRemainder.Find("!=")) != -1 ) iOperator = 1;
	else if ((iEquals = szRemainder.Find(">")) != -1 ) iOperator = 2;
	else if ((iEquals = szRemainder.Find("<")) != -1 ) iOperator = 3;

	if (iEquals == -1) {  // no operator found
		CString szMsg;
		szMsg.Format("Error parsing %s", szPhrase);
		DDMessageBox( szMsg );
		return 0;
	}

	CString szVarName, szValue;

	if (iOperator < 2) {  // get left and right based on size of operator
		szVarName = szRemainder.Left( iEquals );
		szVarName.TrimLeft();
		szVarName.TrimRight();
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iEquals - 2 );
		szRemainder.TrimLeft();
		szRemainder.TrimRight();
		iWhiteSpace = szRemainder.Find(' '); 
		szValue = szRemainder.Left( iWhiteSpace );
		szPhrase = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
	} else {
		szVarName = szRemainder.Left( iEquals );
		szVarName.TrimLeft();
		szVarName.TrimRight();
		szRemainder = szRemainder.Right( szRemainder.GetLength() - iEquals - 1 );
		szRemainder.TrimLeft();
		szRemainder.TrimRight();
		iWhiteSpace = szRemainder.Find(' '); 
		szValue = szRemainder.Left( iWhiteSpace );
		szPhrase = szRemainder.Right( szRemainder.GetLength() - iWhiteSpace - 1 ); 
	}

	// see if there's a match between szVarName and one of the Variables

	Object *pVarFound = NULL;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	POSITION POS = pMainFrame->m_MessageVars.GetHeadPosition();
	while (POS!=NULL) {
		Object *pVar = (Object *) pMainFrame->m_MessageVars.GetNext( POS );
		if (pVar->GetName() == szVarName) { // we have a match!
			POS = NULL;
			pVarFound = pVar;
		}
	}

	int iValue = atoi( szValue );

	if (pVarFound == NULL) { // not found... create it
		pVarFound = new Object( szVarName );
		pVarFound->SetValue( 0 ); // default value is zero
		pMainFrame->m_MessageVars.AddHead( pVarFound );
	}

	if (pVarFound != NULL) {  // found it!!!
		// turn this off and then lets see if its true
		int iIsTrue = 0; 

		// convert szValue
		int iOldValue = pVarFound->GetValue();

		// perform operator
		switch (iOperator) {
		case 0: // ==
			if (iOldValue == iValue) iIsTrue = 1;
			break;
		case 1: // !=
			if (iOldValue != iValue) iIsTrue = 1;
			break;
		case 2: // >
			if (iOldValue > iValue) iIsTrue = 1;
			break;
		case 3: // <
			if (iOldValue < iValue) iIsTrue = 1;
			break;
		default:
			break;
		}

		/*
		char msg[80];
		sprintf(msg, "%s was %d, now %d", pVar->GetName(), iOldValue, pVar->GetValue() );
		DDMessageBox( msg );
		*/
		return iIsTrue;
	} else {
		CString szMsg;
		szMsg.Format( "Variable %s not found", szVarName );
		DDMessageBox( szMsg );
	}

	return 0;
}

int SetVar( const CString &szVarName, const int &iValue, const int &iOperator, 
		   Player *pPlayer /*= NULL*/) {
	// see if there's a match between szVarName and one of the Variables
	Object *pVarFound = NULL;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	POSITION POS = pMainFrame->m_MessageVars.GetHeadPosition();
	while (POS!=NULL) {
		Object *pVar = (Object *) pMainFrame->m_MessageVars.GetNext( POS );
		if (pVar->GetName() == szVarName) { // we have a match!
			POS = NULL;
			pVarFound = pVar;
		}
	}

	if (pVarFound != NULL) {
		// convert szValue
		int iOldValue = pVarFound->GetValue();

		// either add in new value or set equal to new value
		if (iOperator == PLUSEQUALS) pVarFound->SetValue( iOldValue + iValue );
		else pVarFound->SetValue( iValue );

		/*
		char msg[80];
		sprintf(msg, "%s was %d, now %d", pVar->GetName(), iOldValue, pVar->GetValue() );
		DDMessageBox( msg );
		*/
	} else {
		// first see if its one of the 3 key attributes
		if (szVarName == CString("INT") && pPlayer) {
			pPlayer->m_iIntelligence += iValue;
			pPlayer->m_iIntelligenceTemp += iValue;
		} else if (szVarName == CString("STR") && pPlayer) {
			pPlayer->m_iStrength += iValue;
			pPlayer->m_iStrengthTemp += iValue;
		} else if (szVarName == CString("DEX") && pPlayer) {
			pPlayer->m_iDexterity += iValue;
			pPlayer->m_iDexterityTemp += iValue;
		} else {
			// create it
			Object *pVar = new Object( szVarName );
			pVar->SetValue( iValue );
			pMainFrame->m_MessageVars.AddHead( pVar );
		}
	}

	return 1;
}

int CMessageNode::Set( CString &szPhrase ) {
	// setting a variable to a value
	// the operator must be either "=" or "+="
	int iEquals = szPhrase.Find('=');
	int iPlusEquals = szPhrase.Find("+=");
	CString szVarName, szValue;

	if (iPlusEquals != -1 ) {
		szVarName = szPhrase.Left( iPlusEquals );
		szVarName.TrimLeft();
		szVarName.TrimRight();
		szValue = szPhrase.Right( szPhrase.GetLength() - iPlusEquals - 2 );
		szValue.TrimLeft();
		szValue.TrimRight();
	} else {
		szVarName = szPhrase.Left( iEquals );
		szVarName.TrimLeft();
		szVarName.TrimRight();
		szValue = szPhrase.Right( szPhrase.GetLength() - iEquals - 1 );
		szValue.TrimLeft();
		szValue.TrimRight();
	}

	int iValue = atoi( szValue );
	int iOperator = (iPlusEquals != -1) ? PLUSEQUALS : EQUALS;
	SetVar( szVarName, iValue, iOperator, m_pTalk->m_pMainPlayer);

	return 1;
}

int CMessageNode::Goto( CString &szPhrase ) {

	// skip down and read appropriate set of options

	// first, get GOTO node
	CString szGotoNode = szPhrase;
	szGotoNode.TrimLeft(); 
	szGotoNode.TrimRight(); 

	// go ahead and close old CFile and CArchive
	m_pArchive->Close();
	m_pFile->Close(); 

	if (m_pArchive != NULL) delete m_pArchive, m_pArchive = NULL;
	if (m_pFile != NULL) delete m_pFile, m_pFile = NULL;

	// open file in text mode 
	m_iLineNum = 0;
	try
	{
		m_pFile = new CFile( LangFile( m_szFileName ), CFile::modeRead | CFile::shareDenyNone );
 
		m_pArchive = new CArchive ( m_pFile, CArchive::load );

		// find node
		if (!FindNode( szGotoNode )) return -1;
 
		//m_szMessage = CString("");
		//FlagValue = -1;

		// parse commands
		int iGotoUsed = ParseCommands( 0 /*ignore*/ );
		if (iGotoUsed == -1) return -1; // error

		if (!iGotoUsed) { // if GOTO used, these will be closed elsewhere
			// get next options (nodes)
			if (!GetNextNodes( 0 /*ignore*/ )) return -1;

		}

		return 1; 
	}
	catch( CFileException *e )
	{
		FileError( e );
	}

	return 1;
}

