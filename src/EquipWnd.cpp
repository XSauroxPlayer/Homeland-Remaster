// EquipWnd.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "EquipWnd.h"
#include "MainFrm.h"
#include "Bitmap.h"
#include "Globals.h"
#include "Player.h"
#include "Bag.h"
#include "DDRectTracker.h"
#include "Obj_Hold.h"
#include "DMouse.h"
#include "DSound.h"
#include "XferWnd.h"
#include "DDEdit.h"
#include "Inventory.h"
#include "Useable.h"
#include "Weapon.h"
#include "Armour.h"
#include "LightSource.h"
#include "CombatButtons.h"
#include "MagicProperties.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEquipWnd

IMPLEMENT_DYNAMIC( CEquipWnd, CWnd )

Image *CEquipWnd::m_pBackgroundImage;
Image *CEquipWnd::m_pPlayerImage;
Image *CEquipWnd::m_pBox;
Image *CEquipWnd::m_pItemDesc;
Image *CEquipWnd::m_pItemImage;
Image *CEquipWnd::m_pChatBarImage;

CEquipWnd::CEquipWnd(Player *pPlayer, CWnd* pParent) : 
	m_iLBClicked( 0 ), m_pMoveItem( NULL ), m_iPlayerType ( 0 )
{
	// set flag to keep main frame from updating
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bEquiping = TRUE;
	pMainFrame->m_pEquipWnd = this;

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

	// OK button
	// OK button
	m_ptTopLeft = CPoint( 10 + OverlayDX(), 10 + OverlayDY() );
	CPoint ptOK( 467, 293 );
	m_OK.UseSystemMemory();
	m_OK.m_iNoColorKey = 1; 
	m_OK.Create("", WS_CHILD | WS_VISIBLE | WS_GROUP | BS_OWNERDRAW | BS_PUSHBUTTON, 
		CRect( ptOK.x, ptOK.y, ptOK.x+41, ptOK.y+40), this, IDC_OK ) ;
	m_OK.LoadBitmaps( IDB_NEWGAME_OK, IDB_NEWGAME_OKDOWN, 0, IDB_NEWGAME_OKINACTIVE );
	m_OK.m_pTargetSurf = Image::m_pCommonSurf;

	m_Desc.m_iDrawWhileFlipping = 1; // draw quickly
	m_Desc.Create(this, CRect( 300 + 11, 72 + 34, 300+176, 72+204 ), 0 );
	m_Desc.SetBackground( m_pItemDesc, CRect( 11, 34, 176, 204 ) );
	m_DescBar.Create( this, CRect( 300+176, 72+34, 300+176+10, 72+204), m_pChatBarImage );
	m_DescBar.Link( &m_Desc );

	SetPlayer( pPlayer );
}

int CEquipWnd::MakeEquipWnd() {
	//m_OK.EnableWindow( FALSE );

	// create background image
	m_pBackgroundImage = new Image();
	//m_pBackgroundImage->SetColorKey( 9 );
	m_pBackgroundImage->SetCommon();
	m_pBackgroundImage->UseSystemMemory();
	//m_pBackgroundImage->m_iNoColorKey = 1; 
	//m_pBackgroundImage[0]->Set( 460, 345, 0, 0, IDB_EQUIP_BACKGROUND, 1, 1 );
	m_pBackgroundImage->Set( 520, 346, 0, 0, IDB_OPTIONS, 1, 1 );
	m_pBackgroundImage->DirectDrawInit();

	m_pBox = new Image();
	m_pBox->UseSystemMemory();
	//m_pBox->m_iNoColorKey = 1;
	m_pBox->Set( 43, 40, 0, 0, IDB_EQUIP_BOX, 1, 1 );
	m_pBox->DirectDrawInit();

	m_pChatBarImage = new Image();
	m_pChatBarImage->SetColorKey( 233 );
	m_pChatBarImage->UseSystemMemory();
	m_pChatBarImage->m_iNoColorKey = 1; 
	m_pChatBarImage->Set( 10, 245, 0, 0, IDB_CHATBAR, 1, 1 );
	m_pChatBarImage->DirectDrawInit();
	
	m_pItemDesc = new Image();
	m_pItemDesc->UseSystemMemory();
	m_pItemDesc->m_iNoColorKey = 1;
	m_pItemDesc->Set( 195, 214, 0, 0, IDB_ITEM_PROPERTIES, 1, 1 );
	m_pItemDesc->DirectDrawInit();

	m_pItemImage = new Image();
	m_pItemImage->UseSystemMemory();
	m_pItemImage->Set( 195, 214, 0, 0, IDB_ITEM_PROPERTIES, 1, 1 );
	m_pItemImage->DirectDrawInit();

	return 1;
}

int CEquipWnd::DestroyEquipWnd() {
	if (m_pBackgroundImage != NULL) {
		if (m_pBackgroundImage != NULL) delete m_pBackgroundImage, m_pBackgroundImage = NULL;
		if (m_pPlayerImage != NULL) delete m_pPlayerImage, m_pPlayerImage = NULL;
		if (m_pBox != NULL) delete m_pBox, m_pBox = NULL;
		if (m_pChatBarImage != NULL) delete m_pChatBarImage, m_pChatBarImage = NULL;
		if (m_pItemDesc != NULL) delete m_pItemDesc, m_pItemDesc = NULL;
		if (m_pItemImage != NULL) delete m_pItemImage, m_pItemImage = NULL;
	}

	return 1;
}

CEquipWnd::~CEquipWnd()
{

	//m_OK.SetBitmaps( NULL, NULL );  // gotta clear these out so they're not deleted
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_bEquiping = FALSE;
	pMainFrame->m_pEquipWnd = NULL;
	pMainFrame->m_iBackgroundRedrawn = 1;  // for flipping

}

int CEquipWnd::DoModal() {

	CDDialog::DoModal();

    return RunModalLoop( MLF_SHOWONIDLE );
}


BEGIN_MESSAGE_MAP(CEquipWnd, CDDialog)
	//{{AFX_MSG_MAP(CEquipWnd)
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_OK, OnOK)
	ON_WM_NCMOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_KILLFOCUS()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CEquipWnd message handlers

void CEquipWnd::OnPaint() 
{
	// CPaintDC dc(this); // device context for painting
	
	if (m_pBackgroundImage == NULL) return;

	CRect rcThis, rcDest;
	GetClientRect( rcThis );
	GetWindowRect( rcDest );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_pBackgroundImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
		rcThis, 0, 0 );

	if (m_pPlayerImage != NULL ) {
		CPoint ptOffset( m_ptTopLeft );
		rcDest = CRect( ptOffset.x+31, ptOffset.y+64, ptOffset.x+31+252, ptOffset.y+64+266);
		rcThis = CRect( 0, 0, 252, 266);
		ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
		m_pPlayerImage->put( GetPrimaryDDSurface(), ptDest, rcDest,	rcThis, 0, 0 );
	}

	if (m_pItemDesc != NULL ) {
		CPoint ptOffset( m_ptTopLeft );
		rcDest = CRect( ptOffset.x+300, ptOffset.y+72, ptOffset.x+300+195, ptOffset.y+214+72);
		rcThis = CRect( 0, 0, 195, 214 );
		ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
		m_pItemDesc->put( GetPrimaryDDSurface(), ptDest, rcDest, rcThis, 0, 0 );
	}

	JustRedrew( rcDest );

	CWnd *pWnd = GetWindow( GW_CHILD );
	while (pWnd != NULL) {
		pWnd->RedrawWindow();
		pWnd = pWnd->GetNextWindow();
	}

	for (int i=0; i<20; i++) {
		DrawItem( i );
	}

	ValidateRect( NULL );
	//SetFocus();
	// Do not call CWnd::OnPaint() for painting messages
}

void CEquipWnd::DrawItem( int iWhich ) {

	if (iWhich < 0 || iWhich > 20) return;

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

	// redraw background
	HRESULT hresult;
	CRect rcBackground( rcDestItem );
	rcBackground.OffsetRect( -m_ptTopLeft );

	if (m_pBox != NULL) {
		CPoint ptOffset( ptDraw.x-3, ptDraw.y-2 );
		CRect rcDest, rcThis;
		rcDest = CRect( ptOffset.x, ptOffset.y, ptOffset.x+43, ptOffset.y+40);
		rcThis = CRect( 0, 0, 43, 40);
		CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
		m_pBox->put( GetPrimaryDDSurface(), ptDest, rcDest,	rcThis, 0, 0 );
	}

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

int CEquipWnd::CanAddItem( Object *pObj, CBag *pBag ) {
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

void CEquipWnd::SetItems() {
	// pick which kind of list
	CObList *pList = NULL;
	if (m_pPlayer->living > 0) {  // living people list
		pList = &(m_pPlayer->Using);

		if (pList == NULL) return;

		POSITION POS = pList->GetHeadPosition();
		int i;
		for (i=0; i<20; i++) m_pItem[i] = NULL;
		CObList TempList;
		i=0;
		while (POS != NULL && i < 20) {
			//  0: head
			// 1: melee
			// 2: ranged
			// 3: torso
			// 4: belt
			// 5: gloveL
			// 6: ringR
			// 7: legs
			// 8: feet
			// 9: light
			// 10: jewelry
			int iWhich = i;
			Object *pObject = (Object *) pList->GetNext( POS );
			if (pObject->Type() == USEABLE) {
				Useable *pUseable = (Useable *) pObject;
				if (pUseable->UType() == WEAPON) {
					Weapon *pWeapon = (Weapon *) pObject;
					if (pWeapon->Range() == Weapon::SHORT_RANGE) m_pItem[ 1 ] = pObject;
					else m_pItem[ 2 ] = pObject;
				} else if (pUseable->UType() == ARMOUR) {
					Armour *pArmour = (Armour *) pObject;
					switch( pArmour->Covers() ) {
					case HUMANOIDHEAD:
						m_pItem[ 0 ] = pObject;
						break;
					case HUMANOIDCHEST:
						m_pItem[ 3 ] = pObject;
						break;
					case DOGBODY:
						m_pItem[ 3 ] = pObject;
						break;
					case HUMANOIDHANDS:
						m_pItem[ 5 ] = pObject;
						break;
					case HUMANOIDFINGERL:
						m_pItem[ 6 ] = pObject;
						break;
					case HUMANOIDFINGERR:
						m_pItem[ 11 ] = pObject;
						break;
					case HUMANOIDSHIELD:
						m_pItem[ 12 ] = pObject;
						break;
					case HUMANOIDNECK:
						m_pItem[ 10 ] = pObject;
						break;
					case HUMANOIDLEGS:
						m_pItem[ 7 ] = pObject;
						break;
					case HUMANOIDFEET:
						m_pItem[ 8 ] = pObject;
						break;
					}
				}
			} else if (pObject->GetLightSource() == pObject) {
				LightSource *pLightSource = (LightSource *) pObject;
				m_pItem[ 9 ] = pObject;
			}
			i++;
		}
	} else { // dead people list

		app_assert( FALSE );
		/*
		// clear out old list
		while (!m_ItemList.IsEmpty()) m_ItemList.RemoveTail();

		// get current list
		m_pPlayer->m_pBag->ItemsSubBags( m_ItemList );
		pList = &(m_ItemList);
		//pList = &(m_pPlayer->Using);

		if (pList == NULL) return;

		POSITION POS = pList->GetHeadPosition();
		int i;
		for (i=0; i<20; i++) m_pItem[i] = NULL;
		CObList TempList;
		i=0;
		while (POS != NULL && i < 20) {
			Object *pObject = (Object *) pList->GetNext( POS );
			m_pItem[ i ] = pObject;
			i++;
		}
		*/
	}

	/*
	// now old items are in... put new ones in empty spaces
	POS = TempList.GetHeadPosition();
	while (POS != NULL) {
		Object *pObject = (Object *) TempList.GetNext( POS );
		for (i=0; i<11; i++) {
			if (m_pItem[ i ] == NULL) {
				m_pItem[ i ] = pObject;
				pObject->m_iInventoryNum = i;
				i = 11;
			}
		}
	}
	*/

	//m_iTotItems = i;
	//for (i=m_iTotItems; i<11; i++) m_pItem[i] = NULL;

	// reset focus
	m_iFocus = -1;
	RedrawWindow();
}

void CEquipWnd::OnOK() 
{
	EndModalLoop( IDOK );
}

void CEquipWnd::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	if (nChar == VK_ESCAPE || nChar == 'Q') {
		OnOK();
		return;
	}
	
	CDDialog::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CEquipWnd::SetPlayer( Player *pPlayer ) {
	if (IsBuildMode()) return;

	m_pPlayer = pPlayer;
	m_iPlayerType = 20;

	if (m_pPlayer) {
		if (m_pPlayer->m_iPlayerNum == 235) m_iPlayerType = 1;
		else if (m_pPlayer->m_iPlayerNum == 234) m_iPlayerType = 0;
		else if (m_pPlayer->m_iPlayerNum == 203) m_iPlayerType = 2;
		else if (m_pPlayer->m_iPlayerNum == 205) m_iPlayerType = 3;
		else if (m_pPlayer->m_iPlayerNum == 2381) m_iPlayerType = 4;
		else if (m_pPlayer->m_iPlayerNum == 2768) m_iPlayerType = 5;
		else if (m_pPlayer->m_iPlayerNum == 2383) m_iPlayerType = 6;
		else if (m_pPlayer->m_iPlayerNum == 2379) m_iPlayerType = 7;
		else if (m_pPlayer->m_iPlayerNum == 2385) m_iPlayerType = 8;
		else if (m_pPlayer->m_iPlayerNum == 2428) m_iPlayerType = 9;
	}

	if (m_pPlayerImage != NULL) delete m_pPlayerImage, m_pPlayerImage = NULL;
	// setup rectangles for items... have to do each individually
	for (int i=0; i<20; i++) m_rcItem[i] = CRect( 0, 0, 0, 0);
	if (m_iPlayerType == 0 || m_iPlayerType == 2 || m_iPlayerType == 3 || m_iPlayerType == 5
		|| m_iPlayerType == 7 || m_iPlayerType == 8 || m_iPlayerType == 9) {
		m_rcItem[0] = CRect( 139, 58, 139+36, 58 + 33 ); // head
		m_rcItem[1] = CRect( 216, 213, 216+36, 213 + 33 ); // melee
		m_rcItem[2] = CRect( 216, 262, 216+36, 262 + 33 ); // ranged
		m_rcItem[3] = CRect( 139, 113, 139+36, 113 + 33 ); // torso
		m_rcItem[4] = CRect( 209, 158, 209+36, 158 + 33 ); // belt
		m_rcItem[5] = CRect( 31, 95, 31+36, 95 + 33 ); // glove
		m_rcItem[6] = CRect( 65, 213, 65+36, 213 + 33 ); // ringL
		m_rcItem[7] = CRect( 139, 180, 139+36, 180 + 33 ); // legs
		m_rcItem[8] = CRect( 139, 285, 139+36, 285 + 33 ); // feet
		m_rcItem[9] = CRect( 215, 150, 215+36, 150 + 33 ); // light
		m_rcItem[10] = CRect( 65, 150, 65+36, 150 + 33 ); // jewelry
		m_rcItem[11] = CRect( 65, 262, 65+36, 262 + 33 ); // ringR
		m_rcItem[12] = CRect( 249, 95, 249+36, 95 + 33 ); // ringR
		m_pPlayerImage = new Image();
		m_pPlayerImage->UseSystemMemory();
		if (m_iPlayerType == 0)
			m_pPlayerImage->Set( 252, 266, 0, 0, IDB_KORR_EQUIP, 1, 1 );
		else if (m_iPlayerType == 2)
			m_pPlayerImage->Set( 252, 266, 0, 0, IDB_MW_EQUIP, 1, 1 );
		else if (m_iPlayerType == 3)
			m_pPlayerImage->Set( 252, 266, 0, 0, IDB_KEEGAN_EQUIP, 1, 1 );
		else if (m_iPlayerType == 5)
			m_pPlayerImage->Set( 252, 266, 0, 0, IDB_REAP_EQUIP, 1, 1 );
		else if (m_iPlayerType == 7)
			m_pPlayerImage->Set( 252, 266, 0, 0, IDB_SHANTRA_EQUIP, 1, 1 );
		else if (m_iPlayerType == 8)
			m_pPlayerImage->Set( 252, 266, 0, 0, IDB_DARIEN_EQUIP, 1, 1 );
		else if (m_iPlayerType == 9)
			m_pPlayerImage->Set( 252, 266, 0, 0, IDB_VENDEL_EQUIP, 1, 1 );
		m_pPlayerImage->DirectDrawInit();
	} else if (m_iPlayerType == 1 || m_iPlayerType == 4 || m_iPlayerType == 6) {
		m_rcItem[1] = CRect( 102, 208, 102+36, 208 + 33 ); // melee
		m_rcItem[3] = CRect( 100, 76, 100+36, 76 + 33 ); // torso
		m_rcItem[9] = CRect( 37, 208, 37+36, 208 + 33 ); // light
		m_rcItem[10] = CRect( 161, 208, 161+36, 208 + 33 ); // jewelry
		m_pPlayerImage = new Image();
		m_pPlayerImage->UseSystemMemory();
		if (m_iPlayerType == 1 || m_iPlayerType == 6)
			m_pPlayerImage->Set( 252, 266, 0, 0, IDB_KALEB_EQUIP, 1, 1 );
		else 
			m_pPlayerImage->Set( 252, 266, 0, 0, IDB_SNOWCAT_EQUIP, 1, 1 );
		m_pPlayerImage->DirectDrawInit();
	} else { // 20
		for (int j=0; j<5; j++) {
			for (i=0; i<4; i++) {
				m_rcItem[j*4+i] = CRect( 20+i*46, 60+j*43, 20+i*46+36, 60+j*43+33 );
			}
		}
	}
	for (i=0; i<20; i++) m_rcItem[i].OffsetRect( m_ptTopLeft );

	m_pCurrentBag = m_pPlayer->m_pBag;
	SetItems();
	//CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	//pMainFrame->m_bOpenContainer = 0;
}

void CEquipWnd::OnMouseMove(UINT nFlags, CPoint point) 
{
	//SetFocus();
	
	if (!DMouseMove( nFlags )) return;

	// see if mouse is over any of the rects
	int m_iOldFocus = m_iFocus;
	m_iFocus = -1;
	point += m_ptTopLeft;
	for (int i=0; i<20; i++) {
		if (m_rcItem[i].PtInRect( point )) m_iFocus = i;
	}

	if (m_iFocus != -1 && m_pItem[m_iFocus] == NULL) m_iFocus = -1;

	if (m_iFocus != m_iOldFocus) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (m_iFocus > -1) {

			CString szInfo = m_pItem[m_iFocus]->GetDesc();
			CString szMore;
			Object *pItem = m_pItem[m_iFocus];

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
			/*
			if (m_pPlayer->CanRemoveUseable( pItem ) && (m_pPlayer->CanAddItem( pItem ) > 0))
				szMore.Format( "\n<Right-click to stop Using>" );
			else
				szMore.Format( "\n<Inventory full... cannot stop Using>" );
			szInfo += szMore;
			*/
			pMainFrame->m_pInfoWnd->SetText( szInfo );

			szInfo = m_pItem[m_iFocus]->GetDesc();
			szInfo += m_pItem[m_iFocus]->GetMagicDesc();
			m_Desc.ClearAll();
			m_Desc.AddLines( szInfo, CWHITE, CWHITE );
		}
		pMainFrame->m_pInfoWnd->RedrawWindow();
		m_Desc.RedrawWindow();
		DrawItem( m_iOldFocus );
		DrawItem( m_iFocus );
		//RedrawWindow();
	}

	CWnd::OnMouseMove(nFlags, point);
}


void CEquipWnd::OnNcMouseMove(UINT nHitTest, CPoint point) 
{
	//SetFocus();
	
	CDDialog::OnNcMouseMove(nHitTest, point);
}

void CEquipWnd::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_pPlayer->living > 0) return; // only use for dead people

	if (!m_iLBClicked) {

		// get out if no item is under mouse
		if (m_iFocus < 0) return;
		if (m_pItem[m_iFocus] == NULL) return;

		// m_iFocus should be set from OnMouseMove
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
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
			CPoint ptRel = point + m_ptTopLeft - m_rcItem[m_iFocus].TopLeft();
			pMouse->SetTempCursor( pImage, ptRel.x - pImage->hotx, ptRel.y - pImage->hoty );
			pMouse->m_pDownInWnd = this; // Capture the mouse until button up
		}
		SetCapture(); // same thing
	} else {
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
			Player *pPlayer = NULL;
			for (int i=0; i<4; i++) {
				if ( pMainFrame->m_rcPlayers[i].PtInRect( relpt ) ) {
					pPlayer = pMainFrame->m_pWhichPlayer[i];
				}
			}
			if (pPlayer == NULL) {
				DropOnScreen( m_pMoveItem );
			} else {
				int iAmount;
				if ((iAmount = pPlayer->CanAddItem( m_pMoveItem ) > 0)) {
					int iRemove = 1;
					if (iAmount < m_pMoveItem->m_iBulkNum) {
						iRemove = 0;
						Object *pNewObject = m_pMoveItem->Duplicate();
						pNewObject->m_iBulkNum = iAmount;
						m_pMoveItem->m_iBulkNum -= iAmount;
						m_pMoveItem = pNewObject;
					}

					if (iRemove) {
						m_pCurrentBag->RemoveItem( m_pMoveItem, iAmount );
					}
					m_pMoveItem->m_iInventoryNum = -1;
					if (iRemove && iAmount > 1) {
						m_pMoveItem->m_iBulkNum += iAmount; // add 'em back in
					}
					pPlayer->AddItem( m_pMoveItem );
					pMainFrame->m_pInventory->SetItems();
				}
			}

		} else if( pWnd->IsKindOf( RUNTIME_CLASS( CInventory ) ) ) {
			CInventory *pInv = (CInventory *) pWnd;
			// set pInv->m_iFocus
			int iWhich = -1;
			for (int i=0; i<20; i++) {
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
				m_pMoveItem->m_iInventoryNum = iWhich;
				pInv->m_pItem[ iWhich ] = m_pMoveItem;
			} else if (pToBag != NULL && pFromBag != NULL) {
				int iAmount;
				if (iAmount = CanAddItem( m_pMoveItem, pToBag ) ) {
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
				} else {
					//m_pSoundNoRoom->Play();
				}
			}
			if ( iWhich >=0 && pOldObject != NULL && m_pMoveItem != pOldObject) {
				// move old item
				m_pMoveItem = (Object *) pOldObject;
				m_pMoveItem->m_iInventoryNum = -2;

				// now for mouse
				Image *pImage = m_pMoveItem->GetInventoryImage();
				pImage->whichx = m_pMoveItem->m_iWhichImageX;
				pImage->whichy = m_pMoveItem->m_iWhichImageY;
				CRect rcSrcItem( m_rcItem[iWhich] );
				if (pImage->width < 32) rcSrcItem.right = rcSrcItem.left + pImage->width;
				if (pImage->height < 32) rcSrcItem.bottom = rcSrcItem.top + pImage->height;
				pImage->m_iWhichSurf = 0;

				m_iLBClicked = 1;
				CDMouse *pMouse = GetMouse();
				if (pMouse != NULL) {
					CPoint ptRel = relpt - m_rcItem[m_iFocus].TopLeft();
					pMouse->SetTempCursor( pImage, ptRel.x - pImage->hotx, ptRel.y - pImage->hoty );
					pMouse->m_pDownInWnd = this; // Capture the mouse until button up
				}
				SetCapture(); // same thing
			}
			pInv->SetItems();
		}

		// update items
		SetItems();
	}

	CWnd::OnLButtonDown(nFlags, point);
}

void CEquipWnd::OnLButtonUp(UINT nFlags, CPoint point) 
{
	CWnd::OnLButtonUp(nFlags, point);
}

void CEquipWnd::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if (m_pPlayer->living <= 0) return;

	if (m_iLBClicked) {
		CWnd::OnRButtonDown(nFlags, point); // process so the mainframe can't have it
		return;
	}

	SetCapture(); // grab capture so MainFrm can't have it
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// if its in bag-box, change bag
	point += m_ptTopLeft;

	// m_iFocus should be set from OnMouseMove
	if (m_iFocus > -1 && m_pItem[m_iFocus] != NULL) {
		Object *pObj = (Object *) m_pItem[m_iFocus];

		// pick which kind of action
		if (pMainFrame->m_bTalking) {
			DDMessageBox("Not an option while talking.");
			return;
		} else if (m_pPlayer->CanRemoveUseable( pObj )) {
			if (m_pPlayer->CanAddItem( pObj ) > 0) {
				if (m_pPlayer->RemoveUseable( pObj )) {
					pObj->m_iInventoryNum = -1;
					m_pPlayer->AddItem( pObj );
				}
				SetItems();
				if (pMainFrame->m_pInventory != NULL) {
					pMainFrame->m_pInventory->SetItems();
				}
				pMainFrame->m_CombatButtons[pMainFrame->GetPlayerNum( m_pPlayer )]->Draw();
			} else {
				//m_pSoundNoRoom->Play();
			}
		}
	}

	CWnd::OnRButtonDown(nFlags, point);
}

void CEquipWnd::OnRButtonUp(UINT nFlags, CPoint point) 
{
	CDMouse *pMouse = GetMouse();

	if (GetCapture() == this) ReleaseCapture();
	
	if (m_iLBClicked) {
		m_iLBClicked = 0;
		if (m_pMoveItem != NULL) m_pMoveItem = NULL;

		//if (m_pMoveItem != NULL) DropOnScreen( m_pMoveItem );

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

void CEquipWnd::DropOnScreen( Object *pDroppedObject ) {
	return;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	// check if its ok
	if (!m_pPlayer->CanRemoveUseable( pDroppedObject )) return;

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
		m_pPlayer->RemoveUseable( pDroppedObject, new_oh->ob->m_iBulkNum );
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

void CEquipWnd::OnKillFocus(CWnd* pNewWnd) 
{
	CWnd::OnKillFocus(pNewWnd);
	
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pInfoWnd->SetText( "" );
	
}

