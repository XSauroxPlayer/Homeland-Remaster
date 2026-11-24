// TradeWnd.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "TradeWnd.h"
#include "Object.h"
#include "Objects.h"  // need it for gem comparisons... damn!
#include "Member.h"
#include "Group.h"
#include "Player.h"
#include "Useable.h"
#include "Armour.h"
#include "MainFrm.h"
#include "Globals.h"
#include "Store.h"
#include "ControlPanel.h"
#include "XferWnd.h"
#include "Money.h"
#include "DDEdit.h"
#include "MagicProperties.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IMPLEMENT_DYNAMIC( CTradeWnd, CWnd )

/////////////////////////////////////////////////////////////////////////////
// CTradeWnd

CTradeWnd::CTradeWnd(CWnd* pParent, Store *pStore, Player *pStoreOwner, Player *pPlayer)
{
	m_iMakingTransaction = 0;
	m_dMarkup = 1.0;
	m_iMoney = 0;
	m_pMoney = NULL;
	m_pItem = NULL;

	// create background image
	m_pBackgroundImage = new Image();
	//m_pBackgroundImage->SetColorKey( 9 );
	m_pBackgroundImage->UseSystemMemory();
	//m_pBackgroundImage->m_iNoColorKey = 1; 
	m_pBackgroundImage->Set( 520, 346, 0, 0, IDB_TRADE_FRAME, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();

	m_pForsale = &(pStore->m_ForSale);
	m_pToBuy = &(pStore->m_ToBuy);
	m_pPlayer = pPlayer;
	m_pStoreOwner = pStoreOwner;

	m_pPlayerImage = new Image();
	m_pPlayerImage->SetColorKey( -2 );
	m_pPlayerImage->UseSystemMemory();
	m_pPlayerImage->m_iNoColorKey = 1; 

	// setup player image
	if (m_pStoreOwner != NULL) {
		BOOL bFoundImage = false;
		if (m_pStoreOwner->m_szChatFileName != CString("")) {
			CString szFileName = GetMainFrame()->base_dir + CString("Images\\")+
				m_pStoreOwner->m_szChatFileName;
			CFileFind FindFile;
			bFoundImage = FindFile.FindFile( LPCTSTR( szFileName ), 0 );
			int iFoundFile = FindFile.FindFile( LPCTSTR( szFileName ), 0 );
			if (!bFoundImage) {
				CString szFileName2 = szFileName + CString(".bmp");
				bFoundImage = FindFile.FindFile( LPCTSTR( szFileName2 ), 0 );
				if (bFoundImage) szFileName = szFileName2;
			}
			if (!bFoundImage) {
				DDMessageBox(CString("Could not find ") + szFileName);
			} else {
			//	iFoundImage = 1;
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
		if (!bFoundImage) {
			m_pPlayerImage->Set( 66, 95, 0, 0, m_pStoreOwner->m_iChatImageNum, 1, 1 );
		}
		m_pPlayerImage->DirectDrawInit();
	}

	if (m_pPlayerImage) {
		Image FaceBackground;
		FaceBackground++;
		FaceBackground.SetCells( 1, 1 );
		FaceBackground.SetSurfaceCnt( 1 );
		FaceBackground.SetSize( 66, 96 );
		FaceBackground.SetHotPoint( 0, 0 );
		FaceBackground.SetShading( 0, 1 );
		//FaceBackground.SetColorKey( GetColor( 0x00FF0000, m_pBackgroundImage->m_pDIB[0] ) );
		FaceBackground.SetImageID( IDB_TRADE_PORTRAIT_BORDER, 0, 1, 0 );
		//FaceBackground.m_iNoColorKey = -1;
		FaceBackground.DirectDrawInit();
		FaceBackground.m_iNoColorKey = 0;

		// paste itemdesc onto itemimage
		CRect rcSrc( 0, 1, 66, 96 ), rcDest( 0, 0, 66, 95 );
		CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
		FaceBackground.put( m_pPlayerImage->m_pSurf[0].m_pDDSurface, ptDest, rcDest,
			rcSrc, 0, FaceBackground.m_iSysMem );

		// draw face
		CRect rcThis = CRect( 0, 0, m_pPlayerImage->width, m_pPlayerImage->height );
		rcDest = rcThis;
		rcDest.OffsetRect( CPoint(245, 55) );
		ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
		m_pPlayerImage->put( m_pBackgroundImage->m_pSurf[0].m_pDDSurface, ptDest, rcDest, rcThis, 
			0, m_pBackgroundImage->m_iSysMem );
	}

	m_pBox = new Image();
	m_pBox->UseSystemMemory();
	m_pBox->Set( 43, 40, 0, 0, IDB_EQUIP_BOX, 1, 1 );
	m_pBox->DirectDrawInit();

	m_pItemDesc = new Image();
	m_pItemDesc->UseSystemMemory();
	m_pItemDesc->Set( 195, 214, 0, 0, IDB_ITEM_PROPERTIES, 1, 1 );
	m_pItemDesc->DirectDrawInit();

	m_pItemImage = new Image();
	m_pItemImage->UseSystemMemory();
	m_pItemImage->Set( 195, 214, 0, 0, IDB_ITEM_PROPERTIES, 1, 1 );
	m_pItemImage->DirectDrawInit();

	m_pChatBarImage = new Image();
	m_pChatBarImage->SetColorKey( 233 );
	m_pChatBarImage->UseSystemMemory();
	m_pChatBarImage->m_iNoColorKey = 1; 
	m_pChatBarImage->Set( 10, 245, 0, 0, IDB_CHATBAR, 1, 1 );
	m_pChatBarImage->DirectDrawInit();
	
	m_pSellBarImage = new Image();
	//m_pChatBarImage->SetColorKey( 233 );
	m_pSellBarImage->UseSystemMemory();
	m_pSellBarImage->m_iNoColorKey = 1; 
	m_pSellBarImage->Set( 23, 122, 0, 0, IDB_TRADE_SELL_SCROLLBAR, 1, 1 );
	m_pSellBarImage->DirectDrawInit();

	m_pBar = new Image();
	//m_pChatBarImage->SetColorKey( 233 );
	m_pBar->UseSystemMemory();
	m_pBar->Set( 23, 18, 0, 0, IDB_CHAT_SLIDER, 8, 1 );
	m_pBar->DirectDrawInit();
	
	m_pBuyBarImage = new Image();
	//m_pResponsesBarImage->SetColorKey( 233 );
	m_pBuyBarImage->UseSystemMemory();
	//m_pResponsesBarImage->m_iNoColorKey = 1; 
	m_pBuyBarImage->Set( 23, 122, 0, 0, IDB_TRADE_BUY_SCROLLBAR, 1, 1 );
	m_pBuyBarImage->DirectDrawInit();

	// set flag to keep main frame from updating
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bTrading = TRUE;
	pMainFrame->m_pTradeWnd = this;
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

	// list of responses
	CRect rcForsale( 21, 51, 203, 169 );
	m_Forsale.Create( LBS_NOINTEGRALHEIGHT | LBS_NOTIFY | WS_VISIBLE | WS_CHILD | LBS_OWNERDRAWVARIABLE,
		rcForsale, this, IDC_FORSALE );
	m_Forsale.SetBackground( m_pBackgroundImage, rcForsale );
	m_Forsale.m_iType = 1; // this sets the items to be highlighted even after you release the mouse
	m_ForsaleBar.Create( this, CRect( 212, 51, 212 + 23, 51 + 122 ), m_pBuyBarImage, 1, m_pBar );
	m_ForsaleBar.Link( &m_Forsale );

	CRect rcPlayerItems( 21, 208, 203, 327 );
	m_PlayerItems.Create( LBS_NOINTEGRALHEIGHT | LBS_NOTIFY | WS_VISIBLE | WS_CHILD | LBS_OWNERDRAWVARIABLE,
		rcPlayerItems, this, IDC_PLAYER_ITEMS );
	m_PlayerItems.SetBackground( m_pBackgroundImage, rcPlayerItems );
	m_PlayerItems.m_iType = 1; // this sets the items to be highlighted even after you release the mouse
	m_PlayerItemsBar.Create( this, CRect( 212, 208, 212 + 23, 208 + 122 ), m_pSellBarImage, 1, m_pBar );
	m_PlayerItemsBar.Link( &m_PlayerItems );

	// exit button
	CPoint ptExit( 243, 231 );
	m_Done.UseSystemMemory();
	//m_Done.m_bHighlightOnMouseMovement = TRUE;
	m_Done.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptExit.x, ptExit.y, ptExit.x+72, ptExit.y+33), this, IDC_DONE ) ;
	m_Done.LoadBitmaps( IDB_TRADE_DONE_UP, IDB_TRADE_DONE_DOWN );

	// buy button
	CPoint ptBuy( 243, 159 );
	m_Buy.UseSystemMemory();
	//m_Buy.m_bHighlightOnMouseMovement = TRUE;
	m_Buy.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptBuy.x, ptBuy.y, ptBuy.x+72, ptBuy.y+33), this, IDC_BUY ) ;
	m_Buy.LoadBitmaps( IDB_TRADE_BUY_UP, IDB_TRADE_BUY_DOWN, 0, IDB_TRADE_BUY_INACTIVE );

	// sell button
	CPoint ptSell( 243, 195 );
	m_Sell.UseSystemMemory();
	//m_Sell.m_bHighlightOnMouseMovement = TRUE;
	m_Sell.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptSell.x, ptSell.y, ptSell.x+72, ptSell.y+33), this, IDC_SELL ) ;
	m_Sell.LoadBitmaps( IDB_TRADE_SELL_UP, IDB_TRADE_SELL_DOWN, 0, IDB_TRADE_SELL_INACTIVE );

	m_Desc.m_iDrawWhileFlipping = 1; // draw quickly
	m_Desc.Create(this, CRect( 323, 84, 488, 250 ), 0 );
	m_Desc.SetBackground( m_pItemDesc, CRect( 11, 34, 176, 204 ) );
	m_DescBar.Create( this, CRect( 488, 84, 488+10, 250), m_pChatBarImage );
	m_DescBar.Link( &m_Desc );

	GetMoney(); // set m_iNewGold
	SetPlayer( m_pPlayer );
}

void CTradeWnd::SetMakingTransaction( int iSet ) {
	m_iMakingTransaction = iSet;
}

void CTradeWnd::SetPlayer( Player *pPlayer, int iExternal ) {
	if (m_iMakingTransaction && iExternal) return;

	if (pPlayer == m_pPlayer) {
		if (m_pMoney != NULL && m_pMoney->m_iBulkNum == 0) { // traded it away
			delete m_pMoney;
		}
		m_pMoney = NULL;
		SetMoney();
	} else {
		SetMoney(); // for old player
		m_pPlayer = pPlayer;
	}
	UpdateLists();
	m_Forsale.SetCurSel( -1 );
	m_PlayerItems.SetCurSel( -1 );

	// figure out amount of gold
	GetMoney();
}

CTradeWnd::~CTradeWnd()
{
	SetMoney(); // in order to delete properly

	if (m_pBackgroundImage != NULL) delete m_pBackgroundImage, 	m_pBackgroundImage = NULL;
    if (m_pPlayerImage != NULL) {delete m_pPlayerImage, m_pPlayerImage = NULL;}
	if (m_pBox != NULL) delete m_pBox, m_pBox = NULL;
	if (m_pItemDesc != NULL) delete m_pItemDesc, m_pItemDesc = NULL;
	if (m_pItemImage != NULL) delete m_pItemImage, m_pItemImage = NULL;
	if (m_pChatBarImage != NULL) delete m_pChatBarImage, m_pChatBarImage = NULL;
	if (m_pSellBarImage != NULL) delete m_pSellBarImage, m_pSellBarImage = NULL;
	if (m_pBuyBarImage != NULL) delete m_pBuyBarImage, m_pBuyBarImage = NULL;
	if (m_pBar != NULL) delete m_pBar, m_pBar = NULL;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bTrading = FALSE;
	pMainFrame->m_pTradeWnd = NULL;
	pMainFrame->m_iBackgroundRedrawn = 1;
	if (pMainFrame->m_pControlPanel != NULL) {
		pMainFrame->m_pControlPanel->TurnOn();
	}

}


BEGIN_MESSAGE_MAP(CTradeWnd, CWnd)
	//{{AFX_MSG_MAP(CTradeWnd)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_BUY, OnBuy)
	ON_BN_CLICKED(IDC_SELL, OnSell)
	ON_LBN_DBLCLK(IDC_FORSALE, OnDblclkForsale)
	ON_LBN_SELCHANGE( IDC_FORSALE, OnClickForsale )
	ON_LBN_DBLCLK(IDC_PLAYER_ITEMS, OnDblclkPlayerItems)
	ON_LBN_SELCHANGE( IDC_PLAYER_ITEMS, OnClickPlayerItems )
	ON_BN_CLICKED(IDC_DONE, OnExit)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CTradeWnd message handlers

BOOL CTradeWnd::OnEraseBkgnd(CDC* pDC) 
{
	CRect rcThis, rcDest;
	GetWindowRect( rcDest );
	GetClientRect( rcThis );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );

	return 1;
}

void CTradeWnd::OnPaint() 
{
	// CPaintDC dc(this); // device context for painting
	if (m_pBackgroundImage == NULL) return;

	CRect rcThis, rcDest;
	GetWindowRect( rcDest );  
	GetClientRect( rcThis );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );
	JustRedrew( rcDest );

	DrawItem();
	/*
	// draw face
	rcThis = CRect( 0, 0, m_pPlayerImage->width, m_pPlayerImage->height );
	rcDest = rcThis;
	rcDest.OffsetRect( 245, 55 );
	ptDest = CPoint3D(rcDest.left, rcDest.top, 0);
	m_pPlayerImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );
	JustRedrew( rcDest );
	*/

	// draw total
	CPoint ptTotAmt( 390+10, 290+10 );
	CString szTmp;
	szTmp.Format( "%d", m_iMoney );
	CDDString szTotAmt( szTmp, CWHITE );
	szTotAmt.DrawString( ptTotAmt );

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	ValidateRect( NULL );
	// Do not call CWnd::OnPaint() for painting messages
}

void CTradeWnd::GetMoney() {
	// search item list for gold
	Object *pMoneyFound = m_pPlayer->GetMoney();
	m_iMoney = 0;
	if (pMoneyFound != NULL) {
		Money *pMoney = (Money *) pMoneyFound;
		m_iMoney = pMoney->m_iBulkNum;
		m_pMoney = (Money *) pMoney;
		m_iNewGold = 0;
	} else {
		if (m_pMoney != NULL) delete m_pMoney, m_pMoney = NULL;
		m_pMoney = new Money();
		m_iMoney = 0;
		m_iNewGold = 1;
	}
}

static int iSettingMoney;
void CTradeWnd::SetMoney() {
	if (iSettingMoney) return;
	iSettingMoney = 1;
	if (m_iNewGold && m_iMoney < 1) {
		if (m_pMoney != NULL) delete m_pMoney, m_pMoney = NULL;
	} else if (m_iNewGold && m_iMoney > 0) {
		// add it to player's list
		if (m_pMoney != NULL) {
			m_pMoney->m_iBulkNum = m_iMoney;
			m_pPlayer->AddItem( m_pMoney );
		}
	} else if (!m_iNewGold && m_iMoney < 1) {
		m_pPlayer->RemoveItem( m_pMoney, m_pMoney->m_iBulkNum );
		if (m_pMoney != NULL) delete m_pMoney, m_pMoney = NULL;
	} else {
		if (m_pMoney != NULL && m_pMoney->m_iBulkNum == 0) { // traded it away
			delete m_pMoney;
			m_pMoney = NULL;
		} else if (m_pMoney != NULL) {
			m_pMoney->m_iBulkNum = m_iMoney;
		}
		m_pMoney = NULL;
	}
	iSettingMoney = 0;
}


void CTradeWnd::UpdateLists() {
	int iLength = 30;

	// we need a modified ToBuy list based on the items the player actually has
	CObList ToBuy;
	POSITION pos = m_pToBuy->GetHeadPosition();
	CObList PlayerItems;
	m_pPlayer->GetAllItems( PlayerItems );

	while (pos != NULL) {
		Object *pObject = (Object *) m_pToBuy->GetNext( pos );

		POSITION pos2 = PlayerItems.GetHeadPosition();
		while (pos2 != NULL) {
			Object *pTravObject = (Object *) PlayerItems.GetNext( pos2 );
			if (pTravObject->IsKindOf( pObject->GetRuntimeClass() ) && 
				pObject->IsKindOf( pTravObject->GetRuntimeClass() )) {
				int iAdd = 0;
				if (pTravObject->IsKindOf( RUNTIME_CLASS( Armour ) )) {
					Armour *pA1 = (Armour *) pTravObject;
					Armour *pA2 = (Armour *) pObject;
					iAdd = (pA1->m_iMaterial == pA2->m_iMaterial);
				} else if (pTravObject->IsKindOf( RUNTIME_CLASS( Gem ) )) {
					Gem *pG1 = (Gem *) pTravObject;
					Gem *pG2 = (Gem *) pObject;
					iAdd = (pG1->m_iMaterial == pG2->m_iMaterial);
                } 
                // things like potions are all of the same "runtime class"
                // need to check more specifc info
                else {
                  iAdd = (pTravObject->special_name == pObject->special_name);
                }
				if (iAdd) {
					pTravObject->m_iValue = pObject->m_iValue;
					ToBuy.AddHead( pTravObject );
				}
			} 
		}
	}

	m_PlayerItems.ResetContent();
	pos = ToBuy.GetHeadPosition();
	for (; pos!=NULL; m_pToBuy->GetNext( pos ) ) {
		Object *pObj = (Object *) ToBuy.GetAt( pos );
		CString szName = pObj->GetPriceName( iLength, 1.0/m_dMarkup );
		int which = m_PlayerItems.Insert( szName, -1, CWHITE );
		m_PlayerItems.SetItemDataPtr( which, pObj );
	}

	m_Forsale.ResetContent();
	pos = m_pForsale->GetHeadPosition();
	for (; pos!=NULL; m_pForsale->GetNext( pos ) ) {
		Object *pObj = (Object *) m_pForsale->GetAt( pos );
		CString szName = pObj->GetPriceName( iLength, m_dMarkup );
		int which = m_Forsale.Insert( szName, -1, CWHITE );
		m_Forsale.SetItemDataPtr( which, pObj );
	}

	InvalidateRect( NULL );
}

void CTradeWnd::OnBuy() 
{
	int sel;
	if ( (sel = m_Forsale.GetCurSel()) == LB_ERR ) {
		// should probably make a beep or something
		return;
	}

	Object *pObject = (Object *) m_Forsale.GetItemData( sel );
	int cost = int( double( pObject->GetValue() ) * m_dMarkup ); 
	GetMoney();

	if ( m_iMoney >= cost ) {
		if ( m_pPlayer->CanAddItem( pObject ) > 0 ) {
			// create duplicate object
			Object* pNewObject = pObject->Duplicate();

			m_pPlayer->AddItem( pNewObject );

			// reduce funds
			m_iMoney -= cost;
		}
	} else {
		DDMessageBox( m_pPlayer->GetSpecialName() + " cannot afford it." );
	}

	SetMoney();
	// update outside player controls as well
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->SetPlayer(); // set player will also call UpdateLists

	m_Forsale.SetCurSel( sel );

	OnClickForsale();
}

void CTradeWnd::OnSell() 
{
	int sel;
	if ( (sel = m_PlayerItems.GetCurSel()) == LB_ERR ) {
		// should probably make a beep or something
		return;
	}

	Object *pObject = (Object *) m_PlayerItems.GetItemData( sel );
	int cost = int( double( pObject->GetValue() ) / m_dMarkup ); 
	GetMoney();

	// find Player's item
	Object *pFound = pObject;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// see if its a bulk item
	int iMoveAmount = 1;
	int iValue = pFound->m_iValue;
	int bBulk = FALSE;
	if (pFound->m_iBulkNum > 1 ) {
		bBulk = TRUE;
		CXferWnd dlg( pFound->m_iBulkNum, 0, pFound );
		iValue = pFound->m_iValue;
		if (dlg.DoModal() == IDOK) {
			iMoveAmount = dlg.m_iNum;
		} else iMoveAmount = 0;
		pMainFrame->m_iBackgroundRedrawn = 1;
	}

	if (iMoveAmount > 0 && m_pPlayer->CanRemoveItem( pFound, iMoveAmount )) {
		m_pPlayer->RemoveItem( pFound, iMoveAmount );

		cost = iMoveAmount * iValue;
		if ((pFound->m_bBulkable && pFound->m_iBulkNum < 1) || (!pFound->m_bBulkable)) delete pFound;
		m_iMoney += cost;
	}

	SetMoney();
	// update outside player controls as well
	pMainFrame->SetPlayer(); // set player will also call UpdateLists

	// update currect selection
	if (m_PlayerItems.SetCurSel( sel ) == LB_ERR)
		m_PlayerItems.SetCurSel( sel - 1 );

	OnClickPlayerItems();
}

void CTradeWnd::OnExit() {
	DestroyWindow();
}

void CTradeWnd::OnDblclkForsale() 
{
	OnBuy();
}

void CTradeWnd::OnClickForsale() 
{
	m_PlayerItems.SetCurSel( -1 );

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	int sel;
	if ( (sel = m_Forsale.GetCurSel()) == LB_ERR ) {
		// should probably make a beep or something
		m_pItem = NULL;
		return;
	}

	m_pItem = (Object *) m_Forsale.GetItemData( sel );
	CString szInfo = m_pItem->GetDesc();
	pMainFrame->m_pInfoWnd->SetText( szInfo );
	UpdateDesc();
	OnPaint();
}

void CTradeWnd::OnDblclkPlayerItems() 
{
	OnSell();
}

void CTradeWnd::OnClickPlayerItems() 
{
	m_Forsale.SetCurSel( -1 );

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	int sel;
	if ( (sel = m_PlayerItems.GetCurSel()) == LB_ERR ) {
		// should probably make a beep or something
		m_pItem = NULL;
		return;
	}

	m_pItem = (Object *) m_PlayerItems.GetItemData( sel );
	CString szInfo = m_pItem->GetDesc();
	pMainFrame->m_pInfoWnd->SetText( szInfo );
	UpdateDesc();
	OnPaint();
}

void CTradeWnd::PostNcDestroy() 
{
	delete this;
	
	CWnd::PostNcDestroy();
}

void CTradeWnd::OnMouseMove(UINT nFlags, CPoint point) 
{
	SetFocus();

	if (!DMouseMove( nFlags )) return;
	
	CWnd::OnMouseMove(nFlags, point);
}

void CTradeWnd::DrawItem() {

	Object *pObject = m_pItem;
	if (pObject == NULL) return;

	//CRect &rcDestItem = m_rcItem[ iWhich ];
	CRect rcItem( 273, 294, 273+36, 294+33);
	CRect rcDestItem = CRect( rcItem.TopLeft(), 
		rcItem.TopLeft() + CPoint(36, 33));

	Image *pImage = pObject->GetInventoryImage();
	CPoint3D ptDraw( rcDestItem.left, rcDestItem.top, 0 );
	CPoint3D ptOffset( pImage->hotx, pImage->hoty , 0);
	pImage->whichx = pObject->m_iWhichImageX;
	pImage->whichy = pObject->m_iWhichImageY;
	CRect rcSrcItem(
		pImage->whichx*pImage->width, pImage->whichy*pImage->height, 
		(pImage->whichx+1)*pImage->width, (pImage->whichy+1)*pImage->height );
	//CRect rcSrcItem(0, 0, 41, 38); // just show part of the item for now
	int iOutline = 0;
	//if (iWhich == m_iFocus) m_pItemButton->m_iWhichSurf = 1;
	//else m_pItemButton->m_iWhichSurf = 0;
	//m_pItemButton->put( GetPrimaryDDSurface(), ptDraw, rcDestItem, rcSrcItem, 0, 0, 0);

	/*
	if (pImage->width < 41) rcSrcItem.right = pImage->width;
	if (pImage->height < 38) rcSrcItem.bottom = pImage->height;
	*/
	if (rcSrcItem.Width() > 36) rcSrcItem.right = rcSrcItem.left + 36;
	if (rcSrcItem.Height() > 33) rcSrcItem.bottom = rcSrcItem.top + 33;

	pImage->m_iWhichSurf = 0;

	// redraw background
	HRESULT hresult;
	CRect rcBackground( rcDestItem );
	rcBackground.OffsetRect( -CPoint(10, 10) );

	if ((hresult = GetPrimaryDDSurface()->Blt( rcDestItem, m_pBackgroundImage->m_pSurf[0].m_pDDSurface,
		rcBackground, DDBLT_WAIT, NULL)) != DD_OK) {
		if (hresult == DDERR_SURFACELOST) {
			m_pBackgroundImage->m_pSurf[0].m_pDDSurface->Restore();
			if ((hresult = GetPrimaryDDSurface()->Blt( rcDestItem, 
				m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcDestItem, 
				DDBLT_WAIT, NULL)) != DD_OK) return;
		}
	}

	pImage->put( GetPrimaryDDSurface(), 
		ptDraw + ptOffset, rcDestItem, rcSrcItem, iOutline, 0 );
	
	JustRedrew( rcDestItem );
}

void CTradeWnd::UpdateDesc() {
	if (m_pItem == NULL) return;

	if (m_pItem->m_pMagicProp && m_pItem->m_pMagicProp->m_szImageName != CString("")) {
		int iFoundImage = 0;
		CString szFileName = GetMainFrame()->base_dir + CString("Images\\")+
			m_pItem->m_pMagicProp->m_szImageName;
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
			Image ItemImage;
			ItemImage++;
			ItemImage.SetCells( 1, 1 );
			ItemImage.SetSurfaceCnt( 1 );
			ItemImage.SetSize( 170, 170 );
			ItemImage.SetHotPoint( 0, 0 );
			ItemImage.SetShading( 0, 1 );
			ItemImage.SetImageFile( szFileName, 0, 1, 0 ); 
			ItemImage.DirectDrawInit();

			// paste itemdesc onto itemimage
			CRect rcSrc( 0, 0, 195, 214 ), rcDest( 0, 0, 195, 214 );
			CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
			m_pItemDesc->put( m_pItemImage->m_pSurf[0].m_pDDSurface, ptDest, rcDest,
				rcSrc, 0, m_pItemImage->m_iSysMem );

			// now put item picture on itemimage
			rcSrc = CRect( 0, 0, 170, 170 );
			ptDest = CPoint3D( 10, 35, 0);
			ItemImage.put( m_pItemImage->m_pSurf[0].m_pDDSurface, ptDest, rcDest,
				rcSrc, 0, m_pItemImage->m_iSysMem );

			// now set background of itemdesc using this
			m_Desc.SetBackground( m_pItemImage, CRect( 11, 34, 176, 204 ) );
		}
	} else {
		// now set background of itemdesc using this
		m_Desc.SetBackground( m_pItemDesc, CRect( 11, 34, 176, 204 ) );
	}
	CString szInfo;
	szInfo = m_pItem->GetDesc();
	szInfo += m_pItem->GetMagicDesc();

	m_Desc.ClearAll();
	m_Desc.AddLines( szInfo, CWHITE, CWHITE );
}
