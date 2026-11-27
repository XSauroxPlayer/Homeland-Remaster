// GroupTreeCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "Group.h"
#include "MainFrm.h"
#include "GroupTreeCtrl.h"

#include "Object.h"
#include "member.h"
#include "player.h"
#include "Globals.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGroupTreeCtrl

CGroupTreeCtrl::CGroupTreeCtrl()
{
	m_pDragImage = NULL;
	m_pDoubleClick = m_pChosenObject = NULL;
	m_iProcessing = 0;
}

CGroupTreeCtrl::~CGroupTreeCtrl()
{
}


BEGIN_MESSAGE_MAP(CGroupTreeCtrl, CTreeCtrl)
	//{{AFX_MSG_MAP(CGroupTreeCtrl)
	ON_NOTIFY_REFLECT(TVN_BEGINDRAG, OnBegindrag)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_DESTROY()
	ON_WM_RBUTTONDOWN()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGroupTreeCtrl message handlers

void CGroupTreeCtrl::MemberLoop(CObList &m_pMember, const HTREEITEM &hParentItem ) {
	POSITION pos = m_pMember.GetHeadPosition();
	CImageList *pImageList = GetImageList( TVSIL_NORMAL );
	CWinApp *pWinApp = AfxGetApp();
	while( pos != NULL ) {
		Object *pObj = (Object *) m_pMember.GetNext( pos );
		UINT mask = TVIF_HANDLE | TVIF_SELECTEDIMAGE | TVIF_IMAGE | TVIF_PARAM | TVIF_STATE | TVIF_TEXT ;
		HTREEITEM hItem;
		if (pObj->Type() == PLAYER) {
			int index = pImageList->Add( pWinApp->LoadIcon( IDI_PLAYER ) );
			Player *pPlayer = (Player *) pObj;
			char name[200];
			sprintf(name, "%s [%d]", pObj->GetSpecialName(), pPlayer->m_iPlayerNum );
			hItem = InsertItem( mask, name, 
				index, index, 0, 0, 0, hParentItem, TVI_FIRST );
		} else if (pObj->Type() == GROUP) {
			Group *grp = (Group *) pObj;
			int index = pImageList->Add( pWinApp->LoadIcon( IDI_GROUP ) );
			char name[200];
			if (grp->m_pLeader == NULL) {
				sprintf(name, "%s [%d][No Leader]", pObj->GetSpecialName(), grp->m_iGroupNum);
			} else {
				sprintf(name, "%s [%d][%s]", pObj->GetSpecialName(), grp->m_iGroupNum, grp->m_pLeader->GetSpecialName() );
			}
			hItem = InsertItem( mask | TVIF_SELECTEDIMAGE | TVIF_CHILDREN, 
				name, index, index, 0, TVIS_DROPHILITED, 0, hParentItem, TVI_FIRST );
			MemberLoop( grp->member, hItem );
		}
		SetItemData( hItem, (DWORD_PTR) pObj );
	}
}

void CGroupTreeCtrl::DeleteTreeChildren(const HTREEITEM &m_Item ) {
	int done = 0;
	if ( ItemHasChildren( m_Item ) ) {
		for ( HTREEITEM m_ChildItem = GetChildItem( m_Item ); m_ChildItem != NULL;
			m_ChildItem = GetChildItem( m_Item ) ) {
				DeleteTreeChildren( m_ChildItem );
				DeleteItem( m_ChildItem );
		}
	}
}

void CGroupTreeCtrl::Initialize( CObList &m_ObList ) {
	m_pList = &m_ObList;
	CImageList *pImageList = new CImageList();
	pImageList->Create( 32, 32, FALSE, 0, 1 );

	CImageList *pOldImageList = SetImageList( pImageList, TVSIL_NORMAL );
	if (pOldImageList != NULL) delete pOldImageList;
	MemberLoop( m_ObList, TVI_ROOT );
}

void CGroupTreeCtrl::Reset( CObList &m_ObList ) {
	m_pList = &m_ObList;
	m_iReset = 1;
}


void CGroupTreeCtrl::AddGroup( Group *pGroup, Group *pAddToGroup ) {

	CWinApp *pWinApp = AfxGetApp();
	CImageList *pImageList = GetImageList( TVSIL_NORMAL );

	pAddToGroup->AddMember( pGroup );
	UINT mask = TVIF_HANDLE | TVIF_IMAGE | TVIF_PARAM | TVIF_STATE | TVIF_TEXT ;
	int index = pImageList->Add( pWinApp->LoadIcon( IDI_GROUP ) );
	HTREEITEM hItem = InsertItem( mask | TVIF_SELECTEDIMAGE | TVIF_CHILDREN, 
		pGroup->GetSpecialName(), 
		index, index, 0, TVIS_DROPHILITED, 0, NULL, TVI_FIRST );
	SetItemData( hItem, (DWORD_PTR) pGroup );

}
	


void CGroupTreeCtrl::OnBegindrag(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;

	HTREEITEM m_Item = GetSelectedItem();
	if (m_Item != NULL) {
		CRect box;
		GetItemRect( m_Item, &box, 1 );

		m_pDragImage = CreateDragImage( m_Item );
		m_pDragImage->BeginDrag( 0, CPoint(DragPoint - box.TopLeft()+CPoint(32,0)) );
		m_pDragImage->DragEnter( this, CPoint(DragPoint - box.TopLeft()+CPoint(32,0)) );
	}
	
	*pResult = 0;
}

void CGroupTreeCtrl::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (!DMouseMove( nFlags )) return;

	if (m_pDragImage != NULL) {
		m_pDragImage->DragMove( point );
	}
	
	CTreeCtrl::OnMouseMove(nFlags, point);
}

void CGroupTreeCtrl::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (m_pDragImage != NULL) {
		m_pDragImage->EndDrag( );
		delete m_pDragImage;
		m_pDragImage = NULL;
		UINT hit_result;
		HTREEITEM h_DropItem = HitTest( point, &hit_result);

		int move = 1;
		Member *mem = NULL;
		UINT mask = TVIF_HANDLE | TVIF_PARAM ;
		if (h_DropItem != NULL) {
			TV_ITEM h_TVDropItem;
			h_TVDropItem.hItem = h_DropItem;
			h_TVDropItem.mask = mask;
			int get_item = GetItem( &h_TVDropItem );
			mem = (Member *) h_TVDropItem.lParam;
			if (mem->Type() != GROUP) move = 0;
		}
		if (move) { // children possible

			Group *pDropGroup = (Group *) mem;
			if (pDropGroup == NULL) return;

			TV_ITEM h_TVDragItem;
			h_TVDragItem.hItem = h_DragItem;
			
			//mask |= TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_STATE | TVIF_TEXT ;
			h_TVDragItem.mask = mask;
			GetItem( &h_TVDragItem );

			Member *pMemDrag = (Member *) h_TVDragItem.lParam;

			// don't allow groups to be added to themselves
			if (pDropGroup == pMemDrag ) return;
			if (pMemDrag == NULL) return;

			// don't allow groups to be moved to thier children
			if ( pMemDrag->Type() == GROUP ) {
				Group *pGroup = (Group *) pMemDrag;
				if (pGroup->Find( pDropGroup )) return;
			}

			// remove Dragged Member from old Group
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			pMainFrame->AllGroups->RemoveMember( pMemDrag );

			// add Dragged Member to DropGroup
			pDropGroup->AddMember( pMemDrag );

			// delete tree list entries from DropGroup on down
			DeleteTreeChildren( h_DragItem );
			DeleteItem( h_DragItem );
			DeleteTreeChildren( h_DropItem );

			// Put in new entries
			MemberLoop( pDropGroup->member, h_DropItem );
		} 
	}

	
	CTreeCtrl::OnLButtonUp(nFlags, point);
}

void CGroupTreeCtrl::OnLButtonDown(UINT nFlags, CPoint point) 
{
	DragPoint = point;
	UINT hit_result;
	h_DragItem = HitTest( point, &hit_result );
	Select( h_DragItem, TVGN_CARET );

	UINT mask = TVIF_HANDLE | TVIF_PARAM ;
	if (h_DragItem != NULL) {
		TV_ITEM h_TVDragItem;
		h_TVDragItem.hItem = h_DragItem;
		h_TVDragItem.mask = mask;
		int get_item = GetItem( &h_TVDragItem );
		m_pChosenObject = (CObject *) h_TVDragItem.lParam;
	} else m_pChosenObject = NULL;

	m_iProcessing = 1;
	CTreeCtrl::OnLButtonDown(nFlags, point);
	m_iProcessing = 0;
	if (m_iReset) {
		DeleteAllItems();
		Initialize( *m_pList );
		m_iReset = 0;
	}
}


void CGroupTreeCtrl::OnRButtonDown(UINT nFlags, CPoint point) 
{
	DragPoint = point;
	UINT hit_result;
	h_DragItem = HitTest( point, &hit_result );
	Select( h_DragItem, TVGN_CARET );

	UINT mask = TVIF_HANDLE | TVIF_PARAM ;
	if (h_DragItem != NULL) {
		TV_ITEM h_TVDragItem;
		h_TVDragItem.hItem = h_DragItem;
		h_TVDragItem.mask = mask;
		int get_item = GetItem( &h_TVDragItem );
		m_pChosenObject = (CObject *) h_TVDragItem.lParam;
	} else m_pChosenObject = NULL;

	
	CTreeCtrl::OnRButtonDown(nFlags, point);
}

void CGroupTreeCtrl::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	DragPoint = point;
	UINT hit_result;
	HTREEITEM h_DoubleClick = HitTest( point, &hit_result );

	UINT mask = TVIF_HANDLE | TVIF_PARAM ;
	if (h_DoubleClick != NULL) {
		TV_ITEM h_TVDoubleClick;
		h_TVDoubleClick.hItem = h_DoubleClick;
		h_TVDoubleClick.mask = mask;
		int get_item = GetItem( &h_TVDoubleClick );
		m_pDoubleClick = (CObject *) h_TVDoubleClick.lParam;
	} else m_pDoubleClick = NULL;

	CTreeCtrl::OnLButtonDblClk(nFlags, point);
}

void CGroupTreeCtrl::OnDestroy() 
{
	CImageList *pImageList = GetImageList( TVSIL_NORMAL );
	if (pImageList != NULL) {
		pImageList->DeleteImageList();
		delete pImageList;
	}
	DeleteAllItems();

	CTreeCtrl::OnDestroy();
	
	// TODO: Add your message handler code here
	
}

