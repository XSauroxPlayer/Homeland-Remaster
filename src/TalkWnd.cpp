// TalkWnd.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "TalkWnd.h"
#include "MainFrm.h"
#include "Bitmap.h"
#include "GameEvent.h"
#include "Globals.h"
#include "Player.h"
#include "ControlPanel.h"
#include "Group.h"
#include "Sign.h"
#include "obj_hold.h"
#include "avisurface.h"
#include "Map.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTalkWnd

CTalkWnd::CTalkWnd(Player *pMain, Object *pOther, CWnd* pParent) : 
	m_pOtherPlayer( NULL ), m_pBook( NULL ), m_iDestroyBook( 0 )
{
	m_iStoreNum = -1;
	m_pMainPlayer = pMain;
	m_szLoadWorld = CString("");
	if ( pOther->IsKindOf( RUNTIME_CLASS( Player ) ) ) {
		m_pOtherPlayer = (Player *) pOther;
		m_pPlayerImage = new Image();
		m_pPlayerImage->SetColorKey( -2 );
		m_pPlayerImage->UseSystemMemory();
		m_pPlayerImage->m_iNoColorKey = 1; 
		int iFoundImage = 0;
		if (m_pOtherPlayer->m_szChatFileName != CString("")) {
			CString szFileName = GetMainFrame()->base_dir + CString("Images\\")+
				m_pOtherPlayer->m_szChatFileName;
			CFileFind FindFile;
			int iFoundFile = FindFile.FindFile( LPCTSTR( szFileName ), 0 );
			if (!iFoundFile) {
				CString szFileName2 = szFileName + CString(".bmp");
				iFoundFile = FindFile.FindFile( LPCTSTR( szFileName2 ), 0 );
				if (iFoundFile) szFileName = szFileName2;
			}
			if (!iFoundFile) {
				DDMessageBox(CString("Could not find ") + szFileName);
			} else {
				iFoundImage = 1;
				(*m_pPlayerImage)++;
				m_pPlayerImage->SetCells( 1, 1 );
				m_pPlayerImage->SetSurfaceCnt( 1 );
				m_pPlayerImage->SetSize( 66, 95 );
				m_pPlayerImage->SetHotPoint( 0, 0 );
				m_pPlayerImage->SetShading( 0, 1 );
				m_pPlayerImage->SetImageFile( szFileName, 0, 1, 0 ); 
				m_pPlayerImage->DirectDrawInit();
			}
		}
		if (!iFoundImage) {
			m_pPlayerImage->Set( 66, 95, 0, 0, m_pOtherPlayer->m_iChatImageNum, 1, 1 );
		}
		m_pPlayerImage->DirectDrawInit();
	}
	else if ( pOther->IsKindOf( RUNTIME_CLASS( Book ) ) )  {
		m_pBook = (Book *) pOther;
		m_pPlayerImage = new Image();
		m_pPlayerImage->SetColorKey( -2 );
		m_pPlayerImage->UseSystemMemory();
		m_pPlayerImage->m_iNoColorKey = 1; 
		int iFoundImage = 0;
		if (m_pBook->m_szBitmapFileName != CString("")) {
			CString szFileName = GetMainFrame()->base_dir + CString("Images\\")+
				m_pBook->m_szBitmapFileName;
			CFileFind FindFile;
			int iFoundFile = FindFile.FindFile( LPCTSTR( szFileName ), 0 );
			if (!iFoundFile) {
				CString szFileName2 = szFileName + CString(".bmp");
				iFoundFile = FindFile.FindFile( LPCTSTR( szFileName2 ), 0 );
				if (iFoundFile) szFileName = szFileName2;
			}
			if (!iFoundFile) {
				DDMessageBox(CString("Could not find ") + szFileName);
			} else {
				iFoundImage = 1;
				(*m_pPlayerImage)++;
				m_pPlayerImage->SetCells( 1, 1 );
				m_pPlayerImage->SetSurfaceCnt( 1 );
				m_pPlayerImage->SetSize( 66, 95 );
				m_pPlayerImage->SetHotPoint( 0, 0 );
				m_pPlayerImage->SetShading( 0, 1 );
				m_pPlayerImage->SetImageFile( szFileName, 0, 1, 0 ); 
				m_pPlayerImage->DirectDrawInit();
			}
		}
		if (!iFoundImage) {
			m_pPlayerImage->Set( 66, 95, 0, 0, IDB_BOOK_TALK, 1, 1 );
		}
		m_pPlayerImage->DirectDrawInit();
	}

	// create background image
	m_pBackgroundImage = new Image();
	//m_pBackgroundImage->SetColorKey( 9 );
	m_pBackgroundImage->SetCommon();
	m_pBackgroundImage->UseSystemMemory();
	//m_pBackgroundImage->m_iNoColorKey = 1; 
	m_pBackgroundImage->Set( 520, 346, 0, 0, IDB_CHAT, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();

	if (m_pPlayerImage) {
		Image FaceBackground;
		FaceBackground++;
		FaceBackground.SetCells( 1, 1 );
		FaceBackground.SetSurfaceCnt( 1 );
		FaceBackground.SetSize( 67, 95 );
		FaceBackground.SetHotPoint( 0, 0 );
		FaceBackground.SetShading( 0, 1 );
		//FaceBackground.SetColorKey( GetColor( 0x00FF0000, m_pBackgroundImage->m_pDIB[0] ) );
		FaceBackground.SetImageID( IDB_PORTRAIT_BORDER, 0, 1, 0 );
		//FaceBackground.m_iNoColorKey = -1;
		FaceBackground.DirectDrawInit();
		FaceBackground.m_iNoColorKey = 0;

		// paste itemdesc onto itemimage
		CRect rcSrc( 1, 0, 67, 95 ), rcDest( 0, 0, 66, 95 );
		CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
		FaceBackground.put( m_pPlayerImage->m_pSurf[0].m_pDDSurface, ptDest, rcDest,
			rcSrc, 0, FaceBackground.m_iSysMem );

		// draw face
		CRect rcThis = CRect( 0, 0, m_pPlayerImage->width, m_pPlayerImage->height );
		rcDest = rcThis;
		rcDest.OffsetRect( CPoint(7, 241) );
		ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
		m_pPlayerImage->put( m_pBackgroundImage->m_pSurf[0].m_pDDSurface, ptDest, rcDest, rcThis, 
			0, m_pBackgroundImage->m_iSysMem );
	}

	m_pChatBarImage = new Image();
	//m_pChatBarImage->SetColorKey( 233 );
	m_pChatBarImage->UseSystemMemory();
	m_pChatBarImage->m_iNoColorKey = 1; 
	m_pChatBarImage->Set( 23, 220, 0, 0, IDB_CHAT_SCROLLBAR, 1, 1 );
	m_pChatBarImage->DirectDrawInit();

	m_pBar = new Image();
	//m_pChatBarImage->SetColorKey( 233 );
	m_pBar->UseSystemMemory();
	m_pBar->Set( 23, 18, 0, 0, IDB_CHAT_SLIDER, 8, 1 );
	m_pBar->DirectDrawInit();
	
	m_pResponsesBarImage = new Image();
	//m_pResponsesBarImage->SetColorKey( 233 );
	m_pResponsesBarImage->UseSystemMemory();
	//m_pResponsesBarImage->m_iNoColorKey = 1; 
	m_pResponsesBarImage->Set( 23, 99, 0, 0, IDB_CHAT_SCROLLBAR2, 1, 1 );
	m_pResponsesBarImage->DirectDrawInit();

	CString szFile;
	if (m_pOtherPlayer != NULL) {
		m_szFirstNode = m_pOtherPlayer->MessageNodeName;
		m_iStoreNum = m_pOtherPlayer->m_iStoreNum;
		m_szNewNodeName = m_pOtherPlayer->MessageNodeName;
		m_pOtherPlayer->MessageFileName.MakeLower();
		CString szFileName( m_pOtherPlayer->MessageFileName );
		if (m_pOtherPlayer->MessageFileName == CString("lauriston.smb") ||
			m_pOtherPlayer->MessageFileName == CString("lauriston.dat")) 
			szFileName = CString("lauriston.smb");
		if (m_pOtherPlayer->MessageFileName == CString("Talk.smb") ||
			m_pOtherPlayer->MessageFileName == CString("Talk.dat")) 
			szFileName = CString("Talk.smb");
		if (m_pOtherPlayer->MessageFileName == CString("waterdeep.smb") ||
			m_pOtherPlayer->MessageFileName == CString("waterdeep.dat") 
			) 
			szFileName = CString("harbordale.smb");
		if (m_pOtherPlayer->MessageFileName == CString("afol.smb") ||
			m_pOtherPlayer->MessageFileName == CString("afol.dat") 
			) 
			szFileName = CString("afol.smb");
		if (m_pOtherPlayer->MessageFileName == CString("buolkaloch.smb") ||
			m_pOtherPlayer->MessageFileName == CString("buolkaloch.dat") 
			) 
			szFileName = CString("buolkaloch.smb");
		if (m_pOtherPlayer->MessageFileName == CString("winds.smb") ||
			m_pOtherPlayer->MessageFileName == CString("winds.dat") 
			) 
			szFileName = CString("winds.smb");
		szFile = szFileName;
		m_pOtherPlayer->SlowDown();
		GetMainFrame()->traveller->m_iFollowingNPC = -1;
	}
	if (m_pBook != NULL) {
		m_szFirstNode = m_pBook->MessageNodeName;
		m_iStoreNum = -1;
		m_szNewNodeName = m_pBook->MessageNodeName;
		m_pBook->m_szMessageFileName.MakeLower();
		CString szFileName( m_pBook->m_szMessageFileName );
		if (m_pBook->m_szMessageFileName == CString("lauriston.smb") || 
			m_pBook->m_szMessageFileName == CString("lauriston.dat"))
			szFileName = CString("lauriston.smb");
		if (m_pBook->m_szMessageFileName == CString("Talk.smb") || 
			m_pBook->m_szMessageFileName == CString("Talk.dat"))
			szFileName = CString("Talk.smb");
		if (m_pBook->m_szMessageFileName == CString("waterdeep.smb") ||
			m_pBook->m_szMessageFileName == CString("waterdeep.dat") 
			) 
			szFileName = CString("harbordale.smb");
		if (m_pBook->m_szMessageFileName == CString("afol.smb") ||
			m_pBook->m_szMessageFileName == CString("afol.dat") 
			) 
			szFileName = CString("afol.smb");
		if (m_pBook->m_szMessageFileName == CString("buolkaloch.smb") ||
			m_pBook->m_szMessageFileName == CString("buolkaloch.dat") 
			) 
			szFileName = CString("buolkaloch.smb");
		szFile = szFileName;
	}

	// set flag to keep main frame from updating
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bTalking = TRUE;
	pMainFrame->m_pTalkWnd = this;
	if (pMainFrame->m_pControlPanel != NULL) {
		pMainFrame->m_pControlPanel->TurnOff();
	}

	// create window
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_CHILD | WS_VISIBLE,
		10 + OverlayDX(),
		10 + OverlayDY(),
		520,
		346,
		pParent->GetSafeHwnd(),0)) return;

	// chat window
	m_Chat.m_iDrawWhileFlipping = 1; // draw quickly
	m_Chat.Create(this, CRect( 19, 31, 483, 230 ), 0 );
	m_Chat.SetBackground( m_pBackgroundImage, CRect( 19, 31, 483, 230 ) );
	m_ChatBar.Create( this, CRect( 493, 16, 493 + 23, 16 + 220 ), m_pChatBarImage, 1, m_pBar );
	m_ChatBar.Link( &m_Chat );

	// list of responses
	CRect rcResponses( 91, 251, 485, 330 );
	m_Responses.Create( LBS_NOINTEGRALHEIGHT | LBS_NOTIFY | WS_VISIBLE | WS_CHILD | LBS_OWNERDRAWVARIABLE,
		rcResponses, this, IDC_RESPONSES );
	m_Responses.SetBackground( m_pBackgroundImage, rcResponses );
	CRect rcResponseBar( 493, 238, 493 + 23, 238 + 94 );
	m_ResponsesBar.Create( this, rcResponseBar, m_pResponsesBarImage, 1, m_pBar );
	m_ResponsesBar.Link( &m_Responses );

	/*
	// trade button
	CPoint ptTrade( 7, 113 );
	m_Trade.UseSystemMemory();
	m_Trade.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptTrade.x, ptTrade.y, ptTrade.x+24, ptTrade.y+61), this, IDC_TRADE ) ;
	m_Trade.LoadBitmaps( IDB_TRADE_UP, IDB_TRADE_DOWN );
	if (m_iStoreNum < 0) {
		m_Trade.ShowWindow( SW_HIDE ); 
		m_Trade.EnableWindow( FALSE );
	}
	*/

	CString szFileName = pMainFrame->base_dir + szFile;
	m_Message.Init( this, szFileName, m_szFirstNode );
	int iSuccess = m_Message.MessageLoad();
	m_pCurrentMessage = &m_Message;

	if (iSuccess) {
		OnPaint();
		m_iTopLine = 0;
		UpdateMessages();
		SetFocus();
	} else {
		delete this;
	}

}

CTalkWnd::~CTalkWnd()
{
	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage, 	m_pBackgroundImage = NULL;
	if (m_pChatBarImage != NULL) delete m_pChatBarImage, m_pChatBarImage = NULL;
	if (m_pResponsesBarImage != NULL) delete m_pResponsesBarImage, m_pResponsesBarImage = NULL;
	if (m_pPlayerImage != NULL) delete m_pPlayerImage, m_pPlayerImage = NULL;
	if (m_pBar != NULL) delete m_pBar, m_pBar = NULL;

	if (m_iDestroyBook && m_pBook!=NULL) delete m_pBook, m_pBook = NULL;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bTalking = FALSE;
	pMainFrame->m_pTalkWnd = NULL;
	pMainFrame->m_iBackgroundRedrawn = 1;
	if (pMainFrame->m_pControlPanel != NULL && !pMainFrame->m_bTrading) {
		pMainFrame->m_pControlPanel->TurnOn();
	}

}


BEGIN_MESSAGE_MAP(CTalkWnd, CWnd)
	//{{AFX_MSG_MAP(CTalkWnd)
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_LBN_SELCHANGE(IDC_RESPONSES, OnSelchangeResponses)
	ON_BN_CLICKED(IDC_TRADE, OnTrade)
	ON_WM_KEYDOWN()
	ON_WM_KEYUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CTalkWnd message handlers

void CTalkWnd::OnPaint() 
{
	// CPaintDC dc(this); // device context for painting
	
	if (m_pBackgroundImage == NULL) return;

	CRect rcThis, rcDest;
	GetClientRect( rcThis );
	GetWindowRect( rcDest );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(1), ptDest, rcDest,
		rcThis, 0, 0 );

	JustRedrew( rcDest );

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	//CPoint ptName( 100+119, 20+8 );
	CString szLabel;
	if (m_pOtherPlayer != NULL) {
		szLabel = m_pOtherPlayer->GetSpecialName();
	}
	if (m_pBook != NULL) {
		szLabel = m_pBook->GetSpecialName();
	}
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pInfoWnd->SetText( szLabel );

	//CDDString DDString( szLabel );
	// move it up a little
	//DDString.DrawString( ptName, rcThis );


	ValidateRect( NULL );
	// Do not call CWnd::OnPaint() for painting messages
}

BOOL CTalkWnd::OnEraseBkgnd(CDC* pDC) 
{
	if (m_pBackgroundImage == NULL) return 0;

	// the window's own place (this used to be the group ordering window's)
	CRect rcThis, rcDest;
	GetClientRect( rcThis );
	GetWindowRect( rcDest );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );

	return 1;
}

void CTalkWnd::UpdateMessages() {

	// Put first entry in conversation box
	CString szMessage = m_pCurrentMessage->m_szMessage;
	szMessage.TrimLeft();
	szMessage.TrimRight();
	if (szMessage.GetLength() > 0) {
		szMessage = szMessage + CString("\r\n");
		m_Chat.AddLines( szMessage, CWHITE, CWHITE );
		m_Chat.SetTopIndex( m_iTopLine ); // put response at top
	}
	
	// Put possible responses in response box
	CObList &node = m_pCurrentMessage->node;
	int num = 1;
	m_Responses.ResetContent();
	POSITION pos = node.GetHeadPosition();
	for (; pos!=NULL; node.GetNext( pos ) ) {
		CMessageNode *pNode = (CMessageNode *) node.GetAt( pos );
		char msg[5];
		sprintf(msg, "%d) ", num);
		num++;
		CString szQuery = CString( msg ) + pNode->m_szQuery;
		int which = m_Responses.Insert( szQuery, -1, CLIGHTGREEN );
		m_Responses.SetItemDataPtr( which, pNode );
	}

	if (m_pCurrentMessage->m_szNewNodeName.GetLength() > 0) 
		m_szNewNodeName = m_pCurrentMessage->m_szNewNodeName;

	if (m_pCurrentMessage->FlagValue >=0 ) {
		// loop thru flags and trigger it
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		POSITION POS = pMainFrame->m_EventList.GetHeadPosition();
		CGameEvent *pEvent = NULL;
		while (POS != NULL) {
			pEvent = (CGameEvent *) pMainFrame->m_EventList.GetNext( POS );
			if (pEvent->m_iEventNum == m_pCurrentMessage->FlagValue) {
				int iRet = pEvent->Do();
				//if (iRet == -1) delete pEvent;
				POS = NULL;
			}
		}
	}

}


void CTalkWnd::OnSelchangeResponses() 
{
	if ( m_Responses.GetCurSel() == LB_ERR ) return;
	if ( !m_Responses.m_iValid ) return;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	CMessageNode *pMessageNode = (CMessageNode *) 
		m_Responses.GetItemData( m_Responses.GetCurSel() );
	m_pCurrentMessage = pMessageNode;

	if (pMessageNode->m_szNodeName == CString("BYE")) {
		// check to see if new world is loaded
		if (m_szLoadWorld != CString("")) {
			pMainFrame->ChangeWorld( m_szLoadWorld, m_ptLoadWorld );
			m_pOtherPlayer = NULL; // cannot set new nodes from here
			m_pBook = NULL;
		}
		DestroyWindow();
		return;
	} else if (pMessageNode->m_szNodeName == CString("DIE")) {
		if (pMainFrame->traveller != NULL) pMainFrame->traveller->living = -10;
		DestroyWindow();
		return;
	} else if (pMessageNode->m_szNodeName == CString("TRADE")) {
		OnTrade();
		return;
	} else if (pMessageNode->m_szNodeName == CString("QUITMOVIE")) {
		//if (pMainFrame->traveller != NULL) pMainFrame->traveller->living = -10;
		pMainFrame->StartStopMIDI( 0 );
		pMainFrame->StopAllSounds();
		pMainFrame->PlayMovie( "Final.avi", 1, 0 );
		pMainFrame->m_bGameOver = 1;
		Sleep( 3000 );
		DestroyWindow();
		return;
	} else if (pMessageNode->m_szNodeName == CString("BYEFIGHT") && m_pOtherPlayer != NULL) {
		Group *pGrp1 = m_pMainPlayer->Parent, *pGrp2 = m_pOtherPlayer->Parent;
		m_szNewNodeName = CString("HELLO"); // keep 'em from talking again
		if (pGrp1 == NULL || pGrp2 == NULL) return;
		if ( pGrp1 == pGrp2 ) return;
		pGrp1->SetHostile( 2, pGrp2 );
		pGrp2->SetHostile( 1, pGrp1 );
		pGrp1->Attack( pGrp2 );
		DestroyWindow();
		return;
	} else if (pMessageNode->m_szNodeName == CString("DESTROY_BOOK")) {
		m_pMainPlayer->RemoveItem( m_pBook );
		ObjectHolder *pHolder = m_pBook->m_pHolder;
		if (pHolder != NULL)
			GetMapMaster()->Remove( pHolder->pos, pHolder );
		if (pHolder != NULL) delete pHolder;
		delete m_pBook, m_pBook = NULL;
		DestroyWindow();
		return;
	} else if (pMessageNode->m_szNodeName == CString("VANISH") && m_pOtherPlayer != NULL) {
		// make other player go away
		Group *pOtherParent = m_pOtherPlayer->Parent;
		pOtherParent->RemoveMember( m_pOtherPlayer );
		ObjectHolder *pOH = m_pOtherPlayer->m_pHolder;
		pMainFrame->RemoveFromMap( m_pOtherPlayer->m_pHolder );
		delete m_pOtherPlayer;
		delete pOH;
		m_pOtherPlayer = NULL;
		DestroyWindow();
		return;
	}

	m_pCurrentMessage->MessageLoad();

	// Put previous response in conversation box
	CString szQuery = m_pCurrentMessage->m_szQuery ;
	m_Chat.AddLines( szQuery, CLIGHTGREEN, CLIGHTGREEN );
	m_iTopLine = m_Chat.GetNumLines() - 1;  // put response at top
	
	UpdateMessages();
	
}

void CTalkWnd::OnTrade() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (m_iStoreNum < 0) DDMessageBox("Not a Store");
	else pMainFrame->Shop( m_iStoreNum, m_pOtherPlayer );
	DestroyWindow();
	return;
}

void CTalkWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// put in options for selecting numbers to go on	
	//CDialog::OnKeyDown(nChar, nRepCnt, nFlags);
	if (nChar == 17) m_iCtrlDown = 1;
	else if (nChar == 118 && m_iCtrlDown) { // <Ctrl-F3> get out
		DestroyWindow();
		return;
	}

	// remaster: 1-9 (top row or keypad) choose the answer with that number
	int iAnswer = -1;
	if (nChar >= '1' && nChar <= '9') iAnswer = nChar - '1';
	else if (nChar >= VK_NUMPAD1 && nChar <= VK_NUMPAD9) iAnswer = nChar - VK_NUMPAD1;
	if (iAnswer >= 0 && iAnswer < m_Responses.GetCount()) {
		m_Responses.SetCurSel( iAnswer );
		m_Responses.m_iValid = 1;
		HWND hWnd = m_hWnd;
		OnSelchangeResponses();  // may close the window and delete this
		if (::IsWindow( hWnd ))
			::RedrawWindow( hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW );
	}
}

void CTalkWnd::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar==17) m_iCtrlDown = 0;
	
	CWnd::OnKeyUp(nChar, nRepCnt, nFlags);
}

void CTalkWnd::OnCancel() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	AfxMessageBox(" Cancelling Talk -- this will be overriden soon..." );
	
	//CDialog::OnCancel();
}


void CTalkWnd::PostNcDestroy() 
{
	if (m_pOtherPlayer != NULL) {
		m_pOtherPlayer->MessageNodeName = m_szNewNodeName;
	} 
	if (m_pBook != NULL) {
		m_pBook->MessageNodeName = m_szNewNodeName;
	}

	delete this;
	
	CWnd::PostNcDestroy();
}





int Book::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	int iDriving = 0;
	if (pPlayer!=NULL) {
		if (pPlayer->Parent != NULL) {
			POSITION POS = pPlayer->Parent->GetHeadPosition();
			while (POS != NULL) {
				Member *pMem = (Member *) pPlayer->Parent->GetNext( POS );
				if (pMem->Type() != PLAYER) continue;
				Player *pPlayer2 = (Player *) pMem;
				if (pPlayer2->m_pDriving != NULL) iDriving = 1;
			}
		}
	}
	if (!iDriving) Use();
	else {
		DDMessageBox("Cannot use from here.");
	}

	return -3; // break out of group Dos
}


