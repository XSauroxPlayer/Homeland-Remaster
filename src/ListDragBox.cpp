// ListDragBox.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "ListDragBox.h"
#include "MainFrm.h"
#include "afx.h"
#include "object.h"
#include "bitmap.h"
#include "member.h"
#include "player.h"
#include "Walls.h" // I don't like having this here, but I need it for duplicating walls
#include "Useable.h"
#include "Armour.h"
#include "Spells.h"
#include "MainFrmDialog.h"
#include "Inventory.h"
#include "Bag.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CListDragBox

IMPLEMENT_DYNAMIC( CListDragBox, CListBox )

CListDragBox::CListDragBox() : CListBox()
{
	access = 0x0;
	pList = NULL;
}

CListDragBox::~CListDragBox()
{
}


BEGIN_MESSAGE_MAP(CListDragBox, CListBox)
	//{{AFX_MSG_MAP(CListDragBox)
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CListDragBox message handlers

void CListDragBox::InitialEntries( CObList *pList0, unsigned int acc ) {
	ResetContent();
	if (pList0 != NULL) pList = pList0;
	if (pList == NULL) return;
	POSITION pos = pList->GetHeadPosition();
	for (; pos!=NULL; pList->GetNext( pos ) ) {
		Object *pObj = (Object *) pList->GetAt( pos );
		int which = AddString( pObj->GetSpecialName() );
		SetItemDataPtr( which, pObj );
	}
	access = acc;
}

void CListDragBox::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	CListBox::OnLButtonDown(nFlags, point);

	if (access & CANNOT_MOVE) return;
	if ( GetCurSel() == LB_ERR ) return;

	CRect box;
	GetItemRect( GetCurSel(), box );
	Object *pObject = (Object *) GetItemData( GetCurSel() );
	CRectTracker m_rect_tracker( box, CRectTracker::solidLine );

	ReleaseCapture();
	CWnd *cwnd0 = AfxGetMainWnd();
	int ret = m_rect_tracker.Track( this, point, FALSE, cwnd0 );
	if (ret) {
		CRect m_rect = m_rect_tracker.m_rect;
		CRect w_rect;
		GetWindowRect( w_rect );
		CPoint relpt = m_rect.TopLeft() - box.TopLeft() + point;
		ClientToScreen( &relpt );


		CWnd *cwnd = cwnd0->WindowFromPoint( relpt );

		if (cwnd!=NULL) {

			if( cwnd->IsKindOf( RUNTIME_CLASS( CListDragBox ) ) )
			{
				if (cwnd == this) return;
				//if IsKindOf is true, then cast is all right
				CListDragBox* m_listbox = (CListDragBox *) cwnd;
				int state = CanRemove( pObject );
				int iAmount;
				if (iAmount = m_listbox->CanAdd( pObject )) {
					Object *pNewObject = pObject;
					if (pObject->m_iBulkNum > 1)
						pNewObject = pObject->Duplicate();
					m_listbox->Add( pNewObject, iAmount, state );
					Remove( pObject, iAmount );
				}
			} 
			else if( cwnd->IsKindOf( RUNTIME_CLASS( CInventory ) ) )
			{
				CInventory *pInv = (CInventory *) cwnd;
				int iAmount;
				if (iAmount = pInv->m_pCurrentBag->CanAddItem( pObject )) {
					int iRemove = 1;
					Object *pNewObject = pObject->Duplicate();
					if (iAmount < pObject->m_iBulkNum) {
						iRemove = 0;
						pNewObject->m_iBulkNum = iAmount;
						pObject->m_iBulkNum -= iAmount;
					} 

					if (iRemove) Remove( pObject, iAmount );
					pInv->m_pCurrentBag->AddItem( pNewObject );
				} 
				pInv->SetItems();
			}
			else if( cwnd->IsKindOf( RUNTIME_CLASS( CMainFrame ) ) )
			{
				CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
				Player *pPlayer = NULL;
				for (int i=0; i<4; i++) {
					if ( pMainFrame->m_rcPlayers[i].PtInRect( relpt ) ) {
						pPlayer = pMainFrame->m_pWhichPlayer[i];
					}
				}
				if (pPlayer == NULL) {
					// map point back to view window
					//cwnd->ScreenToClient( &relpt );
					// make sure its in view window
					relpt -= pMainFrame->ptTopLeft;
					CRect rView( 0, 0, pMainFrame->sw, pMainFrame->sh);
					if ( !rView.PtInRect( relpt ) ) return;

					// check if its ok
					int state = CanRemove( pObject );
					Object *pNewObject;
					if (state == 2) {
						pNewObject = pObject->Duplicate();
					} else {
						// just move it over
						pNewObject = pObject;
					}

					ObjectHolder *new_oh = pMainFrame->Add( pNewObject, relpt );
					if (new_oh != NULL) { 
						// remove from list
						Remove( pObject, pNewObject->m_iBulkNum );
					} else { 
						// delete duplicate
						delete pNewObject;
					}
				} else {
					int iAmount;
					if (((iAmount = pPlayer->CanAddItem( pObject )) > 0) && CanRemove( pObject ) ) {
						Object *pOldObject = pObject;
						if (pObject->m_iBulkNum > 1) {
							Object *pNewObject = pObject->Duplicate();
							pNewObject->m_iBulkNum = iAmount;
							pObject = pNewObject;
						}

						pPlayer->AddItem( pObject );
						Remove( pOldObject, iAmount );
						// update the list box if its had a member added or removed
						pMainFrame->SetPlayer();
						//pMainFrame->ShowPlayerControls();
					} else {
						SetCursor( LoadCursor( NULL, IDC_NO ) );
						MessageBeep( 0xFFFFFFFF );
					}
				}
			}
		}
	}	
}

void CListDragBox::OnRButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	
	CListBox::OnRButtonDown(nFlags, point);

	if ( GetCurSel() == LB_ERR ) return;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (!pMainFrame->build_mode) return;

	// ok, lets alter the properties of this Objects
	Object *pObject = (Object *) GetItemData( GetCurSel() );
	pObject->Properties();

}


int CListDragBox::CanAdd( Object *m_ob ) {
	if (access & CAN_RECEIVE) return 1;
	else return 0;
}

int CListDragBox::CanRemove( Object *m_ob ) {
	if (!(access & REMOVE_ON_XFER)) return 2;
	return 1;
}

int CListDragBox::Add( Object *pObj, int iNum, int state ) {

	if (state==2) {
		Object* pObject = pObj->Duplicate();
		int which = AddString( pObject->GetSpecialName() );
		SetItemDataPtr( which, pObject );
		pList->AddHead( pObject );
	} else {
		int which = AddString( pObj->GetSpecialName() );
		SetItemDataPtr( which, pObj );
		pList->AddHead( pObj );
	}

	return 1;
}

int CListDragBox::Remove( Object *pObj, int iNum ) {
	if (!(access & REMOVE_ON_XFER)) {
		/*
		Object* pObject = DuplicateObject( pObj );
		int which = FindString( 0, m_ob->GetSpecialName() );
		SetItemDataPtr( which, pObject );
		pList->AddHead( pObject );
		*/
		if (pObj->m_bBulkable) {
			// they've been subtracted out, so add 'em back in
			pObj->m_iBulkNum += iNum;
		}
	} else {

		// not creating new one, just removing
		int iRemove = 1;
		if (pObj->m_iBulkNum > 1) {
			if (iNum < pObj->m_iBulkNum) {
				pObj->m_iBulkNum -= iNum;
				iRemove = 0;
				InitialEntries( pList, access );
			}
		}
		if (iRemove) {
			DeleteString( GetCurSel() );
			// remove from original list
			POSITION pos = pList->Find( pObj );
			pList->RemoveAt( pos );
		}
	}

	return 1;
}


/////////////////////////////////////////////////////////////////////////////
// CListPlayerItems

IMPLEMENT_DYNAMIC( CListPlayerItems, CListDragBox )

BEGIN_MESSAGE_MAP(CListPlayerItems, CListDragBox)
	//{{AFX_MSG_MAP(CListPlayerItems)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

int CListPlayerItems::CanAdd( Object *pObj ) {
	return player->CanAddItem( pObj ) > 0;
}

int CListPlayerItems::CanRemove( Object *pObj ) {
	return player->CanRemoveItem( pObj );
}

int CListPlayerItems::Add( Object *pObj, int iNum, int state) {
	int iRet = 1;
	if (pObj->m_iBulkNum > 1) {
		if (iNum < pObj->m_iBulkNum) {
			iRet = 0;
			Object *pNewObject = pObj->Duplicate();
			pNewObject->m_iBulkNum = iNum;
			pObj = pNewObject;
		}
	}

	Object *pNewObject;
	if (state == 2) {
		pNewObject = pObj->Duplicate();
	} else {
		pNewObject = pObj; 
	}

	player->AddItem( pNewObject );
	InitialEntries( pList, access );

	return iRet;
}

int CListPlayerItems::Remove( Object *m_ob, int iNum ) {
	player->RemoveItem( m_ob, iNum );

	//int which = FindString( 0, m_ob->GetSpecialName() );
	//DeleteString( which );
	DeleteString( GetCurSel() );

	// removed from original list in RemoveItem
	return 1;
}


/////////////////////////////////////////////////////////////////////////////
// CListPlayerInUse


IMPLEMENT_DYNAMIC( CListPlayerInUse, CListDragBox )

BEGIN_MESSAGE_MAP(CListPlayerInUse, CListDragBox)
	//{{AFX_MSG_MAP(CListPlayerInUse)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

int CListPlayerInUse::CanAdd( Object *m_ob ) {
	return !(player->CanAddUseable( m_ob )).m_iError;
}

int CListPlayerInUse::CanRemove( Object *m_ob ) {
	return player->CanRemoveUseable( m_ob );
}

int CListPlayerInUse::Add( Object *pObj, int iNum, int state) {
	Object *pNewObject;
	if (state == 2) {
		pNewObject = pObj->Duplicate();
	} else {
		pNewObject = pObj; 
	}

	player->Use( pNewObject );

	InitialEntries( pList, access );

	return 1;
	// added to list in AddUseable
}

int CListPlayerInUse::Remove( Object *m_ob, int iNum ) {
	player->RemoveUseable( m_ob, iNum );

	//int which = FindString( 0, m_ob->GetSpecialName() );
	//DeleteString( which );
	
	DeleteString( GetCurSel() );

	return 1;
	// removed from original list in RemoveUseable
}

