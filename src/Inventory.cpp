// Inventory.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "Inventory.h"
#include "MainFrm.h"
#include "Bitmap.h"
#include "Globals.h"
#include "Colors.h"
#include "Player.h"
#include "Bag.h"
#include "DDRectTracker.h"
#include "Obj_Hold.h"
#include "DMouse.h"
#include "DSound.h"
#include "XferWnd.h"
#include "Magic.h"
#include "Spells.h"
#include "EquipWnd.h"
#include "TradeWnd.h"
#include "ControlPanel.h"
#include "Useable.h"
#include "Weapon.h"
#include "MagicProperties.h"
#include "Map.h"
#include "MapCell.h"
#include "List.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CInventory

IMPLEMENT_DYNAMIC( CInventory, CWnd )

CDSound *CInventory::m_pSoundNoRoom;
Image *CInventory::m_pBack;
Image *CInventory::m_pItemButton;
Image *CInventory::m_pBagImages;

CInventory::CInventory( int iExternal ) : m_pPlayer( NULL ), m_pBackgroundImage( NULL ),
	m_iWhichItem( 0 ), m_iFocus( -1 ), m_iMode( 0 ), m_iSpellPage( 0 ), 
	m_pCurrentBag( NULL ), m_iLBClicked( 0 ),
	m_pMoveItem( NULL ), m_pTopLevelBag( NULL )
{
	m_iExternal = iExternal;
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	m_pMouse = ((CHomelandApp *) AfxGetApp())->m_pMouse;

	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | 
		CS_OWNDC | CS_DBLCLKS );
	// the party's inventory sits at the top of the right column, which keeps
	// to the right edge of the screen
	int dx = m_iExternal ? 0 : ScreenDX();
	CRect rcThis( 547+dx, 2, 634+dx, 257 );
	if (m_iExternal) {
		pMainFrame->m_pControlPanel->TurnOff();
		rcThis = CRect( 10, 10, 520+10, 346+10 );
		rcThis.OffsetRect( OverlayDX(), OverlayDY() );
		if (pMainFrame->m_iTargetMode >= 2 ) { // stuck on target for spellcasting?
			if (pMainFrame->paused) pMainFrame->paused = 0;
			ReleaseCapture();
			CDMouse *pMouse = GetMouse();
			if (pMouse != NULL) {
				pMouse->UnsetTempCursor();
				if (pMouse != NULL) pMouse->m_iRClickNum = 1;
			}
			pMainFrame->m_iTargetMode = 0;
		}
	}

	m_ptTopLeft = rcThis.TopLeft();
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_CHILD | WS_VISIBLE,
		rcThis.left, 
		rcThis.top, 
		rcThis.Width(), 
		rcThis.Height(), 
		pMainFrame->GetSafeHwnd(),0)) return;

	if (m_iExternal) 
		m_pBackgroundImage = CEquipWnd::m_pBackgroundImage;
	else {
		m_pBackgroundImage = pMainFrame->m_pBackgroundImage;
		m_pBackgroundImage->m_iNoColorKey = 1;
	}


	// setup rectangles for items
	CPoint ptItems( 553+dx, 79 );
	if (!m_iExternal) {
		m_iTotItems = 10;
		for (int i=0; i<10; i++) {
			m_rcItem[i].left = ptItems.x + (i / 5) * 38;
			m_rcItem[i].right = m_rcItem[i].left + 36;
			m_rcItem[i].top = ptItems.y + (i - (i / 5) * 5) * 35;
			m_rcItem[i].bottom = m_rcItem[i].top + 33;
		}
	} else {
		m_iTotItems = 20;
		ptItems = CPoint( 45, 160 );
		for (int i=0; i<5; i++) {
			for (int j=0; j<4; j++) {
				m_rcItem[i+j*5].left = ptItems.x + i * 44;
				m_rcItem[i+j*5].right = m_rcItem[i+j*5].left + 36;
				m_rcItem[i+j*5].top = ptItems.y + j * 40;
				m_rcItem[i+j*5].bottom = m_rcItem[i+j*5].top + 33;
			}
		}
	}
	// this will probably be off the edge for now 
	m_rcBag = CRect( 553+dx, 8, 625+dx, 74 );
	if (m_iExternal) {
		m_rcBag = CRect( 110, 80, 72+110, 66+80 );
		// the window is centred over the map: its slots and bag go with it (they are drawn and hit in
		// screen coordinates; a chest's contents showed on the map, at the top left of a wide screen)
		for (int i=0; i<m_iTotItems; i++) m_rcItem[i].OffsetRect( OverlayDX(), OverlayDY() );
		m_rcBag.OffsetRect( OverlayDX(), OverlayDY() );
	}

	if (m_iExternal) {
		m_Desc.m_iDrawWhileFlipping = 1; // draw quickly
		m_Desc.Create(this, CRect( 300 + 11, 72 + 34, 300+176, 72+204 ), 0 );
		m_Desc.SetBackground( CEquipWnd::m_pItemDesc, CRect( 11, 34, 176, 204 ) );
		m_DescBar.Create( this, CRect( 300+176, 72+34, 300+176+10, 72+204), CEquipWnd::m_pChatBarImage );
		m_DescBar.Link( &m_Desc );

		CPoint ptOK( 467, 293 );
		m_OK.UseSystemMemory();
		m_OK.m_iNoColorKey = 1; 
		m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptOK.x, ptOK.y, ptOK.x+41, ptOK.y+40), this, IDC_OK ) ;
		m_OK.LoadBitmaps( IDB_NEWGAME_OK, IDB_NEWGAME_OKDOWN, 0, IDB_NEWGAME_OKINACTIVE );
		m_OK.m_pTargetSurf = Image::m_pCommonSurf;

		CPoint ptNext( 195, 90 );
		m_Next.UseSystemMemory();
		//m_Next.SetTransparency( -1 );
		//m_Next.m_iNoColorKey = 1; 
		m_Next.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
			CRect( ptNext.x, ptNext.y, ptNext.x+41, ptNext.y+40), this, IDC_NEXT ) ;
		m_Next.LoadBitmaps( IDB_NEXT, IDB_NEXT_DOWN, 0, 0 );
		m_Next.m_pTargetSurf = Image::m_pCommonSurf;
	}

}

void CInventory::ShiftX( int ddx ) {
	m_ptTopLeft.x += ddx;
	for (int i=0; i<m_iTotItems; i++) m_rcItem[i].OffsetRect( ddx, 0 );
	m_rcBag.OffsetRect( ddx, 0 );
	SetWindowPos( NULL, m_ptTopLeft.x, m_ptTopLeft.y, 0, 0,
		SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW );
}

int CInventory::MakeInventoryImages() {
	m_pBack = new Image();
	m_pBack->SetColorKey( -2 );
	m_pBack->UseSystemMemory();
	m_pBack->m_iNoColorKey = 1; 
	m_pBack->Set( 95, 269, 0, 0, IDB_INV_BACKGROUND, 1, 1 );
	m_pBack->DirectDrawInit();


	m_pBagImages = new Image();
	m_pBagImages->m_iNumInUse = 1;
	m_pBagImages->SetCells( 1, 1 );
	m_pBagImages->SetSurfaceCnt( CBag::ALLBAGS );
	m_pBagImages->SetSize( 73, 67 );
	m_pBagImages->SetHotPoint( 0, 0 );
	//m_pBagImages->SetShading( 0, 0 );
	//enum { SACK, BACKPACK, DOGPACK, DEAD, CHEST, BARREL, SPELLS_FIRE, SPELLS_EARTH, SPELLS_AIR, SPELLS_WATER, ALLBAGS };
	m_pBagImages->SetImageID( IDB_INV_SACK, 0, 1, CBag::SACK ); 
	m_pBagImages->SetImageID( IDB_INV_BACKPACK, 0, 1, CBag::BACKPACK ); 
	m_pBagImages->SetImageID( IDB_INV_BACKPACK, 0, 1, CBag::DOGPACK ); 
	m_pBagImages->SetImageID( IDB_INV_DEAD, 0, 1, CBag::DEAD ); 
	m_pBagImages->SetImageID( IDB_INV_CHEST, 0, 1, CBag::CHEST ); 
	m_pBagImages->SetImageID( IDB_INV_BARREL, 0, 1, CBag::BARREL ); 
	m_pBagImages->SetImageID( IDB_INV_COFFIN, 0, 1, CBag::COFFIN ); 
	m_pBagImages->SetImageID( IDB_INV_DRAKE_NEST, 0, 1, CBag::DRAKE_NEST ); 
	m_pBagImages->SetImageID( IDB_INV_SPELLS_FIRE, 0, 1, CBag::SPELLS_FIRE ); 
	m_pBagImages->SetImageID( IDB_INV_SPELLS_EARTH, 0, 1, CBag::SPELLS_EARTH ); 
	m_pBagImages->SetImageID( IDB_INV_SPELLS_AIR, 0, 1, CBag::SPELLS_AIR ); 
	m_pBagImages->SetImageID( IDB_INV_SPELLS_WATER, 0, 1, CBag::SPELLS_WATER ); 
	m_pBagImages->DirectDrawInit();
	//enum { SACK, BACKPACK, DOGPACK, DEAD, CHEST, ALLBAGS };

	m_pItemButton = new Image();
	m_pItemButton->m_iNumInUse = 1;
	m_pItemButton->SetCells( 1, 1 );
	m_pItemButton->SetSurfaceCnt( 2 );
	m_pItemButton->SetSize( 45, 32 );
	m_pItemButton->SetHotPoint( 0, 0 );
	//m_pItemButton->SetShading( 0, 0 );
	m_pItemButton->SetColorKey( 0 );
	m_pItemButton->SetImageID( IDB_INV_BUTTON, 0, 1, 0 );
	m_pItemButton->SetImageID( IDB_INV_BUTTON1, 0, 1, 1 );
	m_pItemButton->m_iWhichSurf = 0;

	m_pSoundNoRoom = new CDSound( "NoRoom.wav" );

	return 1;
}

int CInventory::DestroyInventoryImages() {
	if (m_pBack != NULL) delete m_pBack, m_pBack = NULL;
	if (m_pSoundNoRoom != NULL) delete m_pSoundNoRoom, m_pSoundNoRoom = NULL;
	if (m_pItemButton != NULL) delete m_pItemButton, m_pItemButton = NULL;
	if (m_pBagImages != NULL) delete m_pBagImages, m_pBagImages = NULL;

	return 1;
}

CInventory::~CInventory()
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (m_iExternal) {
		pMainFrame->m_pControlPanel->TurnOn();
		pMainFrame->m_pInventory->RestoreMode();
	} 
	m_pBackgroundImage = NULL;
}

void CInventory::RestoreMode() {
	if (m_iSaveMode == SPELLS) {
		SetSpells( m_pSavePlayer, m_iSaveSpellType );
		GetMainFrame()->m_pControlPanel->m_iSpells = 1;
	}
}

BEGIN_MESSAGE_MAP(CInventory, CWnd)
	//{{AFX_MSG_MAP(CInventory)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_SETCURSOR()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_BN_CLICKED(IDC_NEXT, OnNext)
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_KILLFOCUS()
	ON_WM_KEYDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CInventory message handlers

void CInventory::OnOK() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bOpenContainer = 0;
	pMainFrame->m_pTempInventory = NULL;
	delete this;
	return;
}

void CInventory::OnNext() 
{
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	MapMaster *mm = pMainFrame->map_master;

	CObList AlreadyDone;
	// first get ptCell to be the correct entry in cellarray
	CPoint ptCell = mm->cell;
	if (ptCell.x < mm->tx) ptCell.x += mm->worldcellx;
	if (ptCell.y < mm->ty) ptCell.y += mm->worldcelly;
	ptCell.x -= mm->tx;
	ptCell.y -= mm->ty;

	// the cells on screen, as in DrawPlayscreen
	int iExtraX = mm->m_iExtraX + mm->m_iExtraY, iExtraY = mm->m_iExtraY;
	int iDrawXMin = ptCell.x - 3 - iExtraX;
	int iDrawXMax = ptCell.x + 3 + iExtraX;
	int iDrawYMin = ptCell.y - 2 - iExtraY;
	int iDrawYMax = ptCell.y + 3 + iExtraY;
	int iDone = 0;
	CBag *pPresentBag = NULL, *pNextBag = m_pTopLevelBag, *pFirstBag = NULL;
	for (int iY=iDrawYMin; iY<=iDrawYMax && !iDone; iY++) {
		for (int iX=iDrawXMin; iX<=iDrawXMax && !iDone; iX++) {
			SortedOHList &ploh = mm->cellarray[iX][iY].celllist;
			POSITION POS = ploh.GetHeadPosition();
			while (POS != NULL) {
				ObjectHolder *pOH = ploh.GetNext( POS );
				if (AlreadyDone.Find( pOH )) continue; // already done it once
				Object *pObj = (*pOH)();
				if (!pObj->IsContainer()) continue;  // only containers
				CBag *pBag = pObj->GetBag();

				int iHidden = pObj->m_iHidden;
				if (iHidden) continue;
				if (pFirstBag == NULL) pFirstBag = pBag;
				AlreadyDone.AddHead( pOH );

				if (pObj->CanInteract()) {
					if (pPresentBag != NULL) {
						pNextBag = pBag;
						POS = NULL;
						iDone = 1;
						continue;
					}
					//Clickables.AddHead( pOH );
					if (m_pTopLevelBag == pBag) pPresentBag = pBag;
				}
			}
		}
	}

	// we were at the last bag
	if (pPresentBag != NULL && !iDone) pNextBag = pFirstBag;
	
	m_pTopLevelBag = pNextBag;
	SetInventory( m_pTopLevelBag );
	SetFocus();
}

BOOL CInventory::OnEraseBkgnd(CDC* pDC) 
{
	if (m_pBackgroundImage == NULL) return 0;

	// don't update while saving/loading
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->m_bMajorLoad || pMainFrame->m_bMajorSave) return 0; 

	return 1;
}

void CInventory::ClearItems() {
	for (int i=0; i<20; i++) {
		m_pItem[i] = NULL;
	}

	// reset focus
	m_iFocus = -1;
	RedrawWindow();
}

void CInventory::SetItems() {
	// pick which kind of list
	CObList *pList = NULL;
	switch( m_iMode ) {
	case PLAYER_ITEMS:
		app_assert( m_pCurrentBag != NULL );
		pList = &(m_pCurrentBag->Items());
		break;
	case INVENTORY_ITEMS:
		pList = &(m_pCurrentBag->Items());
		break;
	case SPELLS:
		if (m_pPlayer->magic == NULL) break;
		m_pCurrentBag = m_pPlayer->magic->GetSpells( m_iSpellType ) ;
		pList = &(m_pCurrentBag->Items());
		break;
	default:
		app_assert( FALSE /*Inventory*/ );
	}

	if (pList == NULL) return;

	POSITION POS = pList->GetHeadPosition();
	int i;
	for (i=0; i<m_iTotItems; i++) m_pItem[i] = NULL;
	CObList TempList;
	i=0;
	// remaster: more spells than slots: they go in order, a page at a time (PageSpells)
	if (m_iMode == SPELLS && pList->GetCount() > m_iTotItems) {
		int iPages = (pList->GetCount() + m_iTotItems - 1) / m_iTotItems;
		if (m_iSpellPage >= iPages || m_iSpellPage < 0) m_iSpellPage = 0;
		POS = pList->FindIndex( m_iSpellPage * m_iTotItems );
		for (i = 0; i < m_iTotItems && POS != NULL; i++) {
			m_pItem[i] = (Object *) pList->GetNext( POS );
			m_pItem[i]->m_iInventoryNum = i;
		}
		POS = NULL;
	}
	while (POS != NULL && i < m_iTotItems) {
		Object *pObject = (Object *) pList->GetNext( POS );
		int &iInvNum = pObject->m_iInventoryNum;
		if (iInvNum >= 0) m_pItem[ iInvNum ] = pObject;
		else if (iInvNum != -2) { // store for now to put in empty space in a moment
			TempList.AddHead( pObject );
		}
		//m_pItem[i] = pObject;
		i++;
	}

	// now old items are in... put new ones in empty spaces
	POS = TempList.GetHeadPosition();
	while (POS != NULL) {
		Object *pObject = (Object *) TempList.GetNext( POS );
		for (i=0; i<m_iTotItems; i++) {
			if (m_pItem[ i ] == NULL) {
				m_pItem[ i ] = pObject;
				pObject->m_iInventoryNum = i;
				i = m_iTotItems;
			}
		}
	}

	//m_iTotItems = i;
	//for (i=m_iTotItems; i<m_iTotItems; i++) m_pItem[i] = NULL;

	// reset focus
	m_iFocus = -1;
	CDMouse *pMouse = GetMouse();
	if (pMouse != NULL)
		ExternalMouseMove( 0, CPoint( pMouse->m_xPos, pMouse->m_yPos ) );
	RedrawWindow();
}

// remaster: the next (iDelta 1) or previous (-1) page of spells, when they are more than the slots
void CInventory::PageSpells( int iDelta ) {
	if (m_iMode != SPELLS || m_pCurrentBag == NULL) return;
	int iCount = (int) m_pCurrentBag->Items().GetCount();
	int iPages = (iCount + m_iTotItems - 1) / m_iTotItems;
	if (iPages <= 1) return;
	m_iSpellPage = (m_iSpellPage + iDelta + iPages) % iPages;
	SetItems();
	CString sz;
	sz.Format( "Spells: page %d of %d", m_iSpellPage + 1, iPages );
	DisplayInfoText( sz );
}

void CInventory::DrawItem( int iWhich ) {

	if (iWhich < 0 || iWhich > m_iTotItems) return;

	Object *pObject = m_pItem[ iWhich ];
	if (pObject == NULL) return;

	//CRect &rcDestItem = m_rcItem[ iWhich ];
	CRect rcDestItem = CRect( m_rcItem[ iWhich ].TopLeft(), 
		m_rcItem[ iWhich ].TopLeft() + CPoint(36, 33));

	Image *pImage = pObject->GetInventoryImage();
	CPoint3D ptDraw( rcDestItem.left, rcDestItem.top, 0 );
	CPoint3D ptOffset( pImage->hotx, pImage->hoty , 0);
	pImage->whichx = pObject->m_iWhichImageX;
	pImage->whichy = pObject->m_iWhichImageY;
	CRect rcSrcItem(
		pImage->whichx*pImage->width, pImage->whichy*pImage->height, 
		(pImage->whichx+1)*pImage->width, (pImage->whichy+1)*pImage->height );
	//CRect rcSrcItem(0, 0, 41, 38); // just show part of the item for now
	int iOutline = (iWhich == m_iFocus);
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

	if (m_iExternal && CEquipWnd::m_pBox != NULL) {
		CPoint ptOffset( ptDraw.x-3, ptDraw.y-2 );
		CRect rcDest, rcThis;
		rcDest = CRect( ptOffset.x, ptOffset.y, ptOffset.x+43, ptOffset.y+40);
		rcThis = CRect( 0, 0, 43, 40);
		CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
		CEquipWnd::m_pBox->put( GetPrimaryDDSurface(), ptDest, rcDest,	rcThis, 0, 0 );
	}

	// redraw background
	HRESULT hresult;
	if ((hresult = GetPrimaryDDSurface()->Blt( rcDestItem, m_pBackgroundImage->m_pSurf[0].m_pDDSurface,
		rcDestItem, DDBLT_WAIT, NULL)) != DD_OK) {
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

void CInventory::OnPaint() 
{
	if (m_pBackgroundImage == NULL) return;

	// don't update while saving/loading
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->m_bMajorLoad || pMainFrame->m_bMajorSave) return; 

	CRect rcThis, rcDest;
	GetWindowRect( rcDest );
	if (m_iExternal) GetClientRect( rcThis );
	else rcThis = rcDest;
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,	rcThis, 0, 0 );
	JustRedrew( rcDest );

	/*
	{
		CRect rcThis, rcDest;
		//GetClientRect( rcThis );
		GetWindowRect( rcDest );
		if (m_iExternal) GetClientRect( rcThis );
		else rcThis = rcDest;
		HRESULT hresult;
		if ((hresult = GetPrimaryDDSurface()->Blt( rcDest, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcThis, 
			DDBLT_WAIT, NULL)) != DD_OK) {
			if (hresult == DDERR_SURFACELOST) {
				m_pBackgroundImage->m_pSurf[0].m_pDDSurface->Restore();
				if ((hresult = GetPrimaryDDSurface()->Blt( rcDest, m_pBackgroundImage->m_pSurf[0].m_pDDSurface, rcThis, 
					DDBLT_WAIT, NULL)) != DD_OK) return;
			}
		}
		JustRedrew( rcDest );
	}
	*/

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	//if (m_pPlayer != NULL) {
		// draw items
		for (int i=0; i<m_iTotItems; i++) {
			DrawItem( i );
		}
	//}

		/*
	if (pMainFrame->m_bOpenContainer) {
		CRect rcThis(0, 0, 404, 346), rcDest(119, 8, 119+404, 8+346);
		CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	}
	*/

	{
		CRect rcDest(m_rcBag);
		CRect rcThis(0, 0, rcDest.Width(), rcDest.Height());
		CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
		m_pBagImages->m_iWhichSurf = m_pCurrentBag->m_iBagType;
		m_pBagImages->put( GetPrimaryDDSurface(), ptDest, rcDest, rcThis, 0, 0 );
		JustRedrew( rcDest );
	}
	ValidateRect( NULL );
	// Do not call CWnd::OnPaint() for painting messages
}

void CInventory::SetPlayer( Player *pPlayer, int iForced ) {
	if (m_pPlayer != pPlayer || iForced) {
		m_iMode = PLAYER_ITEMS;
		m_pPlayer = pPlayer;
		m_pTopLevelBag = m_pCurrentBag = m_pPlayer->m_pBag;
		GetMainFrame()->m_pControlPanel->m_iSpells = 0;
	}
	SetItems();
	//CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	//pMainFrame->m_bOpenContainer = 0;
}

void CInventory::SetInventory( CBag *pBag ) {
	m_pTopLevelBag = m_pCurrentBag = pBag;
	m_iMode = INVENTORY_ITEMS;
	SetItems();
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bOpenContainer = 1;
}

void CInventory::SetSpells( Player *pPlayer, int iSpellType ) {
	if (iSpellType != m_iSpellType || pPlayer != m_pPlayer) m_iSpellPage = 0;
	m_iSpellType = iSpellType;
	m_pTopLevelBag = m_pCurrentBag = m_pPlayer->magic->GetSpells( m_iSpellType ) ;
	m_pPlayer = pPlayer;
	m_iMode = SPELLS;
	SetItems();
}

void CInventory::ExternalMouseMove(UINT nFlags, CPoint point) {
	OnMouseMove( nFlags, point - m_ptTopLeft );
}

void CInventory::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (!DMouseMove( nFlags )) return;

	// see if mouse is over any of the rects
	int m_iOldFocus = m_iFocus;
	m_iFocus = -1;
	point += m_ptTopLeft;
	for (int i=0; i<m_iTotItems; i++) {
		if (m_rcItem[i].PtInRect( point )) m_iFocus = i;
	}

	if (m_iFocus != -1 && m_pItem[m_iFocus] == NULL) m_iFocus = -1;

	if (m_iFocus != m_iOldFocus) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (m_iFocus > -1) {
			CString szInfo = m_pItem[m_iFocus]->GetDesc();
			CString szMore;
			Object *pItem = m_pItem[m_iFocus];

			if (m_iExternal) {
				if (pItem->m_pMagicProp && pItem->m_pMagicProp->m_szImageName != CString("")) {
					int iFoundImage = 0;
					CString szFileName = GetMainFrame()->base_dir + CString("Images\\")+
						pItem->m_pMagicProp->m_szImageName;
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
						CEquipWnd::m_pItemDesc->put( CEquipWnd::m_pItemImage->m_pSurf[0].m_pDDSurface, ptDest, rcDest,
							rcSrc, 0, CEquipWnd::m_pItemImage->m_iSysMem );

						// now put item picture on itemimage
						rcSrc = CRect( 0, 0, 170, 170 );
						ptDest = CPoint3D( 10, 35, 0);
						ItemImage.put( CEquipWnd::m_pItemImage->m_pSurf[0].m_pDDSurface, ptDest, rcDest,
							rcSrc, 0, CEquipWnd::m_pItemImage->m_iSysMem );

						// now set background of itemdesc using this
						m_Desc.SetBackground( CEquipWnd::m_pItemImage, CRect( 11, 34, 176, 204 ) );
					}
				} else {
						// now set background of itemdesc using this
						m_Desc.SetBackground( CEquipWnd::m_pItemDesc, CRect( 11, 34, 176, 204 ) );
				}
			}

			switch( m_iMode ) {
			case PLAYER_ITEMS: {
				if (pItem->Type() == BAG) {
					szMore.Format( "\n<Right-click to view Contents>" );
				} else {
					CCanUse CanUse = m_pPlayer->CanAddUseable( pItem );
					switch( CanUse.m_iError ) {
						case CCanUse::CAN_USE:
							szMore.Format( "\n<Right-click to Use>");
							break;
						case CCanUse::CONFLICT:
							szMore.Format( "\n<Conflict with %s>", 
								CanUse.m_pConflict->GetSpecialName() );
							break;
						case CCanUse::NOT_ABLE:
							szMore.Format( "\n<%s cannot Use>", m_pPlayer->GetSpecialName() );
							break;
						case CCanUse::UNUSEABLE:
							szMore.Format( "\n<Not Useable Item>" );
							break;
					}
				}
				szInfo += szMore;
				break;
							   }
			case INVENTORY_ITEMS:
				szMore.Format( "\n<To Take: Drag-and-drop on portrait>" );
				szInfo += szMore;
				break;
			case SPELLS:
				//szMore.Format("\nNo info yet...\n--the Mgmt");
				//szInfo += szMore;
				break;
			default:
				app_assert( FALSE /*Inventory*/ );
			}
			pMainFrame->m_pInfoWnd->SetText( szInfo );
			szInfo = m_pItem[m_iFocus]->GetDesc();
			szInfo += m_pItem[m_iFocus]->GetMagicDesc();
			if (m_iExternal) {
				m_Desc.ClearAll();
				m_Desc.AddLines( szInfo, CWHITE, CWHITE );
			}
		}
		pMainFrame->m_pInfoWnd->RedrawWindow();
		if (m_iExternal) m_Desc.RedrawWindow();
		DrawItem( m_iOldFocus );
		DrawItem( m_iFocus );
		//RedrawWindow();
	}

	if (m_rcBag.PtInRect( point )) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		CString szInfo;
		szInfo.Format( "<Right-click> to go up a bag." );
		pMainFrame->m_pInfoWnd->SetText( szInfo );
		SetFocus();
	}

	CWnd::OnMouseMove(nFlags, point);
}

BOOL CInventory::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	// All children get sword cursor
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == pWnd->GetTopLevelFrame() /*&& pWnd != this*/) {
		SetCursor( AfxGetApp()->LoadCursor( IDC_CURSOR ) );
		return TRUE; 
	}
	
	return CWnd::OnSetCursor(pWnd, nHitTest, message);
}

int CInventory::CanAddItem( Object *pObj, CBag *pBag ) {
	int iMoveAmount = 1;
	if (pObj->m_iBulkNum > 1 ) {
		CXferWnd dlg( pObj->m_iBulkNum, 0, pObj );

		if (dlg.DoModal() == IDOK) {
			iMoveAmount = dlg.m_iNum;
		}
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		pMainFrame->m_iBackgroundRedrawn = 1;
	}

	if (pBag != NULL) {
		// see if bag is full
		if (pBag->CanAddItem( pObj )) return iMoveAmount;
		else return 0;
	}

	return 0;
}

void CInventory::OnLButtonDown(UINT nFlags, CPoint point) 
{

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (!m_iLBClicked) {
		// spells interface is different
		point += m_ptTopLeft;
		if (m_rcBag.PtInRect( point )) {
			ClickInBag( point );
			return;
		}

		if (m_iMode == SPELLS) return;

		// get out if no item is under mouse
		if (m_iFocus < 0) return;
		if (m_pItem[m_iFocus] == NULL) return;

		// m_iFocus should be set from OnMouseMove
		pMainFrame->paused = 1;
		m_pMoveItem = (Object *) m_pItem[m_iFocus];

		// now for mouse
		Image *pImage = m_pMoveItem->GetInventoryImage();
		pImage->whichx = m_pMoveItem->m_iWhichImageX;
		pImage->whichy = m_pMoveItem->m_iWhichImageY;
		CRect rcSrcItem( m_rcItem[m_iFocus] );
		if (pImage->width < 32) rcSrcItem.right = rcSrcItem.left + pImage->width;
		if (pImage->height < 32) rcSrcItem.bottom = rcSrcItem.top + pImage->height;
		pImage->m_iWhichSurf = 0;

		m_iLBClicked = 1;
		CDMouse *pMouse = GetMouse();
		if (pMouse != NULL) {
			CPoint ptRel = point - m_rcItem[m_iFocus].TopLeft();
			pMouse->SetTempCursor( pImage, ptRel.x - pImage->hotx, ptRel.y - pImage->hoty );
			pMouse->m_pDownInWnd = this; // Capture the mouse until button up
		}
		SetCapture(); // same thing
	} else {
		// spells interface is different
		if (m_iMode == SPELLS) return;

		//CRect &m_rect = m_rect_tracker.m_rect;
		//CPoint relpt = m_rect.TopLeft() - m_rcItem[m_iFocus].TopLeft()  + point;
		//ClientToScreen( &relpt );
		if (GetCapture() == this) ReleaseCapture();
		m_iLBClicked = 0;

		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		pMainFrame->paused = 0;
		CDMouse *pMouse = GetMouse();
		if (pMouse == NULL) return;
		if (!pMouse->m_bTempCursor) return;
		if (pMainFrame->m_pUseOnTarget != NULL) return;
		pMouse->UnsetTempCursor();
		pMouse->m_pDownInWnd = NULL; // Capture the mouse until button up

		CPoint relpt( pMouse->m_xPos, pMouse->m_yPos );
		//relpt += m_ptTopLeft
		CWnd *pWnd = pMainFrame->WindowFromPoint( relpt );

		// not in a window
		if (pWnd == NULL) return;

		if( pWnd->IsKindOf( RUNTIME_CLASS( CMainFrame ) ) )
		{
			CBag *pSaveBag = m_pCurrentBag;
			Player *pPlayer = NULL;
			for (int i=0; i<4; i++) {
				if ( pMainFrame->m_rcPlayers[i].PtInRect( relpt ) ) {
					pPlayer = pMainFrame->m_pWhichPlayer[i];
				}
			}
			if (pPlayer == NULL) {
				if (!pMainFrame->m_bTalking && !pMainFrame->m_bTrading && 
					!pMainFrame->m_bStatusing && !pMainFrame->m_bEquiping &&
					!pMainFrame->m_bSkillsing) 
					DropOnScreen( m_pMoveItem );
			} else {
				int iAmount;
				if (pMainFrame->m_bTrading) pMainFrame->m_pTradeWnd->SetMakingTransaction( 1 );
				if ((iAmount = pPlayer->CanAddItem( m_pMoveItem )) > 0) {
					int iRemove = 1;
					if (iAmount < m_pMoveItem->m_iBulkNum) {
						iRemove = 0;
						Object *pNewObject = m_pMoveItem->Duplicate();
						pNewObject->m_iBulkNum = iAmount;
						m_pMoveItem->m_iBulkNum -= iAmount;
						m_pMoveItem = pNewObject;
					}

					if (iRemove) {
						if (m_iMode == PLAYER_ITEMS) {
							m_pPlayer->RemoveItem( m_pMoveItem, iAmount );
						} else {
							m_pCurrentBag->RemoveItem( m_pMoveItem, iAmount );
						}
					}
					m_pMoveItem->m_iInventoryNum = -1;
					if (iRemove && iAmount > 1) {
						m_pMoveItem->m_iBulkNum += iAmount; // add 'em back in
					}
					pPlayer->AddItem( m_pMoveItem );
					pMainFrame->m_pInventory->SetItems();
				} else if (iAmount < 0) {
					m_pSoundNoRoom->Play();
				}
				if (pMainFrame->m_bTrading) pMainFrame->m_pTradeWnd->SetMakingTransaction( 0 );
			}

			// update items
			pMainFrame->SetPlayer( m_pPlayer );
			m_pCurrentBag = pSaveBag;
			SetItems();

		} else if( pWnd->IsKindOf( RUNTIME_CLASS( CInventory ) ) ) {
			CInventory *pInv = (CInventory *) pWnd;
			// spells interface is different
			if (pInv->m_iMode == SPELLS) return;

			// set pInv->m_iFocus
			int iWhich = -1;
			for (int i=0; i<m_iTotItems; i++) {
				if (pInv->m_rcItem[i].PtInRect( relpt )) 
					iWhich = pInv->m_iFocus = i;
			}

			// see if there's an item already there
			Object *pOldObject = NULL;
			if (iWhich >=0) pOldObject = pInv->m_pItem[ iWhich ];

			// see if mouse is over any of the rects
			Player *pToPlayer = pInv->m_pPlayer;
			CBag *pToBag = NULL, *pFromBag = NULL;
			if (pInv->m_iFocus != -1 && pInv->m_pItem[pInv->m_iFocus] != NULL) {
				Object *pObject = (Object *) pInv->m_pItem[pInv->m_iFocus];
				if (pObject->Type() == BAG && pObject != pInv->m_pMoveItem ) {
					pToBag = (CBag *) pObject;
					pFromBag = m_pCurrentBag;
					pOldObject = NULL;
				} else /*if (pInv != this)*/ {
					pToBag = pInv->m_pCurrentBag;
					pFromBag = m_pCurrentBag;
				}
			} else if (pInv->m_rcBag.PtInRect( relpt )) {
				pToBag = pInv->m_pCurrentBag->GetParent();
				if (pToBag == NULL) pToBag = pInv->m_pCurrentBag;
				pFromBag = m_pCurrentBag;
			} else /*if (pInv != this)*/ {
				pToBag = pInv->m_pCurrentBag;
				pFromBag = m_pCurrentBag;
			}

			if (pToBag == pFromBag) {
				m_pMoveItem->m_iInventoryNum = iWhich;  // -1 (no slot under the mouse): SetItems finds one
				if (iWhich >= 0) pInv->m_pItem[ iWhich ] = m_pMoveItem;  // was written at [-1] too
			} else if (pToBag != NULL && pFromBag != NULL) {
				int iAmount;
				if ((iAmount = CanAddItem( m_pMoveItem, pToBag )) > 0 ) {
					int iRemove = 1;
					if (iAmount < m_pMoveItem->m_iBulkNum) {
						iRemove = 0;
						Object *pNewObject = m_pMoveItem->Duplicate();
						pNewObject->m_iBulkNum = iAmount;
						m_pMoveItem->m_iBulkNum -= iAmount;
						m_pMoveItem = pNewObject;
					}

					if (iRemove) pFromBag->RemoveItem( m_pMoveItem, iAmount );
					m_pMoveItem->m_iInventoryNum = -1;
					if (iRemove && iAmount > 1) {
						m_pMoveItem->m_iBulkNum += iAmount; // add 'em back in
					}
					m_pMoveItem->m_iInventoryNum = iWhich;
					if (pToBag->AddItem( m_pMoveItem ) == 2) {
						// deleted old object... and it was in the same place as new one
						pOldObject = NULL;
					}
				} else if (iAmount < 0) {
					m_pSoundNoRoom->Play();
				}
			}
			if ( iWhich >=0 && pOldObject != NULL && m_pMoveItem != pOldObject) {
				// move old item
				pInv->SetCapture();
				pInv->m_pMoveItem = (Object *) pOldObject;
				pInv->m_pMoveItem->m_iInventoryNum = -2;
				if (pInv != this) m_pMoveItem = NULL;

				// now for mouse
				Image *pImage = pInv->m_pMoveItem->GetInventoryImage();
				pImage->whichx = pInv->m_pMoveItem->m_iWhichImageX;
				pImage->whichy = pInv->m_pMoveItem->m_iWhichImageY;
				CRect rcSrcItem( pInv->m_rcItem[iWhich] );
				if (pImage->width < 32) rcSrcItem.right = rcSrcItem.left + pImage->width;
				if (pImage->height < 32) rcSrcItem.bottom = rcSrcItem.top + pImage->height;
				pImage->m_iWhichSurf = 0;

				pInv->m_iLBClicked = 1;
				CDMouse *pMouse = GetMouse();
				if (pMouse != NULL) {
					CPoint ptRel = relpt - pInv->m_rcItem[pInv->m_iFocus].TopLeft();
					pMouse->SetTempCursor( pImage, ptRel.x - pImage->hotx, ptRel.y - pImage->hoty );
					pMouse->m_pDownInWnd = this; // Capture the mouse until button up
				}
				//SetCapture(); // same thing
			} else {
				m_pMoveItem = NULL;
			}

			// update items
			CBag *pSaveBag = m_pCurrentBag;
			CBag *pSaveBag2 = pInv->m_pCurrentBag;
			pMainFrame->SetPlayer( m_pPlayer );
			m_pCurrentBag = pSaveBag;
			pInv->m_pCurrentBag = pSaveBag2;
			pInv->SetItems();
			SetItems();
		}

	}

	CWnd::OnLButtonDown(nFlags, point);
}

void CInventory::OnLButtonUp(UINT nFlags, CPoint point) 
{
	CWnd::OnLButtonUp(nFlags, point);
}

void CInventory::ClickInBag( CPoint point ) {
	if (m_iMode == SPELLS) {
		// figure out which quadrant its in...
		point -= m_rcBag.TopLeft();
		int iXHalf = ( point.x > m_rcBag.Width()/2 );
		int iYHalf = ( point.y > m_rcBag.Height()/2 );
		int iSpellType = 1 + iYHalf * 2 + iXHalf;
		if (iSpellType == m_iSpellType) {  // remaster: the open kind again: its next page
			PageSpells( 1 );
			return;
		}
		m_iSpellType = iSpellType;
		m_iSpellPage = 0;
		SetItems();
		return;
	}

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->m_bOpenContainer && 
		( m_pCurrentBag->m_iBagType == CBag::CHEST 
		|| m_pCurrentBag->m_iBagType == CBag::DEAD
		|| m_pCurrentBag->m_iBagType == CBag::BARREL
		|| m_pCurrentBag->m_iBagType == CBag::DRAKE_NEST
		|| m_pCurrentBag->m_iBagType == CBag::COFFIN) ) {
		pMainFrame->m_bOpenContainer = 0;
		pMainFrame->m_pTempInventory = NULL;
		delete this;
		return;
	}

	CBag *pBag = m_pCurrentBag->GetParent();
	if (pBag != NULL) m_pCurrentBag = pBag;

	SetItems();
}


void CInventory::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if (m_iLBClicked) {
		CWnd::OnRButtonDown(nFlags, point); // process so the mainframe can't have it
		return;
	}

	SetCapture(); // grab capture so MainFrm can't have it
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// if its in bag-box, change bag
	point += m_ptTopLeft;
	if (m_rcBag.PtInRect( point )) {
		ClickInBag( point );
		return;
	}

	// m_iFocus should be set from OnMouseMove
	if (m_iFocus > -1 && m_pItem[m_iFocus] != NULL) {
		Object *pObj = (Object *) m_pItem[m_iFocus];

		// pick which kind of action
		switch( m_iMode ) {
		case PLAYER_ITEMS:
			if (pObj->Type() == BAG) {
				// go into bag
				m_pCurrentBag = (CBag *) pObj;
				SetItems();
			} else if (pMainFrame->m_bTalking || pMainFrame->m_bTrading  
				|| pMainFrame->m_bDialog ) {
				DDMessageBox("Cannot use here.");
				return;
			} else if (m_pPlayer->m_pMagicProp->m_iFrozen > 0 || m_pPlayer->m_pMagicProp->m_iStoned > 0) {
				CString szMsg;
				szMsg.Format("%s cannot use that while frozen.", (LPCSTR) m_pPlayer->GetSpecialName());
				DDMessageBox(szMsg);
				return;
			} else 
			{
				CCanUse CanUse = m_pPlayer->CanAddUseable( pObj );
				Object *pConflict = NULL;
                bool bCombatOverride = false;
                int iRange = m_pPlayer->m_iRange;
				while (CanUse.m_iError == CCanUse::CONFLICT) {
                    pConflict = CanUse.m_pConflict;
                    if (pConflict->Type() == USEABLE && ((Useable*)pConflict)->UType() == WEAPON) {

                      bCombatOverride = (((Weapon*)pConflict)->Range() == Weapon::LONG_RANGE);
                    }
					m_pPlayer->RemoveUseable( pConflict );
					pConflict->m_iInventoryNum = -1;
					//pConflict = pUseable;
					CanUse = m_pPlayer->CanAddUseable( pObj );
				}
				if (!CanUse.m_iError) {
					m_pPlayer->Use( pObj );
                    if (bCombatOverride) m_pPlayer->m_iRange = iRange;
					if (pConflict != NULL) m_pPlayer->AddItem( pConflict );
					SetItems();
                    ((CMainFrame*)AfxGetMainWnd())->ShowPlayerControls();
				}
			}
			break;
		case INVENTORY_ITEMS:
			if (pObj->Type() == BAG) {
				// go into bag
				m_pCurrentBag = (CBag *) pObj;
				SetItems();
			} 
			if (pMainFrame->build_mode) {
				pObj->Use(); // to set properties
			}
			break;
		case SPELLS: {
			Spell *pSpell = (Spell *) pObj;
			if (m_pPlayer->m_pMagicProp->m_iFrozen <= 0 && m_pPlayer->m_pMagicProp->m_iStoned <= 0)
				pSpell->Use( m_pPlayer );
			break;
					 }
		default:
			app_assert( FALSE /*Inventory*/ );
		}

	}

	// update equipment
	if (pMainFrame->m_pEquipWnd != NULL) 
		pMainFrame->m_pEquipWnd->SetItems();

	CWnd::OnRButtonDown(nFlags, point);
}

void CInventory::OnRButtonUp(UINT nFlags, CPoint point) 
{
	CDMouse *pMouse = GetMouse();

	if (GetCapture() == this) ReleaseCapture();
	
	if (m_iLBClicked) {
		m_iLBClicked = 0;
		if (m_pMoveItem != NULL) DropOnScreen( m_pMoveItem );

		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		pMainFrame->paused = 0;
		if (pMouse == NULL) return;
		if (!pMouse->m_bTempCursor) return;
		if (pMainFrame->m_pUseOnTarget != NULL) return;
		pMouse->UnsetTempCursor();
		pMouse->m_iRClickNum = 1;
		pMouse->m_pDownInWnd = NULL; // Capture the mouse until button up
		return;
	}

	CWnd::OnRButtonUp(nFlags, point);
}

LRESULT CInventory::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if (m_pMouse != NULL && m_pMouse->m_bActive) {
		m_pMouse->OnMouseInput();
	}
	
	return CWnd::DefWindowProc(message, wParam, lParam);
}

BOOL CInventory::PreTranslateMessage(MSG* pMsg) 
{
	if (m_pMouse != NULL && m_pMouse->m_bActive) {
		m_pMouse->OnMouseInput();
	}
	
	return CWnd::PreTranslateMessage(pMsg);
}


void CInventory::OnKillFocus(CWnd* pNewWnd) 
{
	CWnd::OnKillFocus(pNewWnd);
	
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pInfoWnd->SetText( "" );
	
}

void CInventory::DropOnScreen( Object *pDroppedObject ) {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// check if its ok
	if (m_iMode == PLAYER_ITEMS) {
		if (!m_pPlayer->CanRemoveItem( pDroppedObject )) return;
	}
	

	// bulk items might get duplicated
	int iBulk = (pDroppedObject->m_iBulkNum > 1); 

	// translate into screen coordinates
	Player *pPlayer = ( m_pPlayer != NULL ) ? m_pPlayer : pMainFrame->traveller;
	CPoint ptDrop;
	if (pPlayer != NULL) {
		ptDrop = pPlayer->pos - pMainFrame->m_ptMap;
		ptDrop.x -= ptDrop.y;
		ptDrop += CPoint( pMainFrame->sw2, pMainFrame->sh2 );
	} else {
		ptDrop = CPoint( 270, 184);
	}
	if (!pMainFrame->rcScreen.PtInRect( ptDrop )) return;
	ObjectHolder *new_oh = pMainFrame->Add( pDroppedObject, ptDrop );
	if (new_oh != NULL) { // successfully added 
		if (m_iMode == PLAYER_ITEMS) {
			m_pPlayer->RemoveItem( pDroppedObject, new_oh->ob->m_iBulkNum );
		} else {
			m_pCurrentBag->RemoveItem( pDroppedObject, new_oh->ob->m_iBulkNum );
		}
		pDroppedObject->m_iInventoryNum = -1;
		if (iBulk && pDroppedObject->m_iBulkNum < 1) {
			// if it was a bulk item and all was transfered, delete
			// b/c it was duplicated
			delete pDroppedObject;
		}
	} else { // no room to drop it
		DDMessageBox( "No space to drop that." );
	}
}

void CInventory::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar == VK_ESCAPE ) {
		OnOK();
		return;
	}
	
	CWnd::OnKeyDown(nChar, nRepCnt, nFlags);

	/*
	// put in options for selecting numbers to go on	
	//CDialog::OnKeyDown(nChar, nRepCnt, nFlags);
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame) { // feed the ESC onward
		WPARAM wParam;
		LPARAM lParam;
		wParam = nChar;
		lParam = (LPARAM) nFlags;
		if (pMainFrame != NULL) 
			pMainFrame->PostMessage( WM_KEYDOWN, wParam, lParam );
		return;
	}
	*/
}

