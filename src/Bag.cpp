// Bag.cpp: implementation of the CBag class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Homeland.h"
#include "Bag.h"
#include "Money.h"

IMPLEMENT_SERIAL( CBag, Object, VERSIONABLE_SCHEMA|3 )

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CBag::CBag( CString szName ) : Object( szName ), m_pParent( NULL ), m_iBagType( SACK )
{
	moveable = 1;
 	image =  &m_DDImage;
	m_iWeight = 8;
	Images = 1;
	m_iValue = 5;
	CreateBitmap();
	m_iCnt = 0;
	m_iMax = 10;
}

CBag &CBag::operator=(const CBag &bag) {
	POSITION POS = bag.m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pObject = (Object *) bag.m_Items.GetNext( POS );
		// create duplicate object
		Object *pNewObject = pObject->Duplicate();

		// don't need to set duplicate equal to original
		m_Items.AddTail( pNewObject );
	}

	return *this;
}

Object *CBag::Duplicate() {
	CBag *pBag = (CBag *) Object::Duplicate();
	*pBag = *this;

	return pBag;
}

CBag::~CBag()
{
	while (!m_Items.IsEmpty()) delete m_Items.RemoveTail();
}

void CBag::EmptyBag() {
	while (!m_Items.IsEmpty()) m_Items.RemoveTail();
	m_iCnt = 0;
}

Image CBag::m_DDImage;
Image CBag::m_DDInventoryImage;

int CBag::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 27, 17 );
		m_DDImage.SetHotPoint( 13, 14 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BAG, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
		m_DDInventoryImage++;
		m_DDInventoryImage.SetCells( 1, 1 );
		m_DDInventoryImage.SetSurfaceCnt( 1 );
		m_DDInventoryImage.SetSize( 36, 32 );
		m_DDInventoryImage.SetHotPoint( 0, 0 );
		m_DDInventoryImage.SetShading( 0, 1 );
		m_DDInventoryImage.SetImageID( IDB_INV_SACK_SMALL, 0, 1, 0 ); 
		m_DDInventoryImage.DirectDrawInit();
	}

	return 1;
}

Image *CBag::GetInventoryImage() {
	m_iWhichImageX = m_iWhichImageY = 0;
	return &m_DDInventoryImage;
}

void CBag::EliminateDuplicates() {
	POSITION POS = m_Items.GetHeadPosition(), POS2;
	while ( (POS2=POS) != NULL) {
		Object *pObj = (Object *) m_Items.GetNext( POS );
		POSITION POSDUP = m_Items.Find( pObj, POS2 );
		while (POSDUP != NULL) {
			m_Items.RemoveAt( POSDUP );
			POSDUP = m_Items.Find( pObj, POS2 );
		}
	}
}

void CBag::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	if (ar.IsStoring()) EliminateDuplicates();
	m_Items.Serialize( ar );
	if (!ar.IsStoring()) EliminateDuplicates();

	if (ar.IsStoring()) {
		ar << m_iCnt << m_iMax;
		ar << m_iBagType;
	} else {
		ar >> m_iCnt ;
		if (nVersion > 2) ar >> m_iMax;
		if (nVersion > 1) ar >> m_iBagType;
		// go thru and set parents
		POSITION POS = m_Items.GetHeadPosition();
		while (POS != NULL) {
			Object *pObject = (Object *) m_Items.GetNext( POS );
			if (pObject->Type() == BAG) {
				CBag *pBag = (CBag *) pObject;
				pBag->SetParent( this );
			}
		}
	}
}

void CBag::AddToThisBag( Object *pNewObject ) {
	int iTaken[20];
	for (int i=0; i<20; i++) iTaken[i] = 0;

	POSITION POS = m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pOldObject = (Object *) m_Items.GetNext( POS );
		int &iInvNum = pOldObject->m_iInventoryNum;
		if (iInvNum >= 0) iTaken[ iInvNum ]++;
	}

	int iNewInvNum = -1;
	for (i=0; i<20 && iNewInvNum == -1; i++) {
		if (!iTaken[i]) iNewInvNum = i;
	}

	app_assert( iNewInvNum >= 0 );

	pNewObject->m_iInventoryNum = iNewInvNum;
	m_Items.AddTail( pNewObject );
	EliminateDuplicates();
}

static int iGoneToTop;
static CBag *pBagNotFull;

int CBag::AddItem( Object *pNewObject, int iTopLayer ) {
	if (iTopLayer == 1) {
		iGoneToTop = 0;
		pBagNotFull = NULL;
	}

	/*
	if (pNewObject->IsKindOf( RUNTIME_CLASS( Gold ) )) {
		// replace it with Money
		Gold *pGold = (Gold *) pNewObject;
		Money *pMoney = new Money();
		pMoney->m_iBulkNum = pGold->m_iAmount;
		delete pGold;
		pNewObject = pMoney;
	}
	*/

	// first see if this item is bulkable, if not, try adding it
	if (!pNewObject->m_bBulkable) {
		if (!IsFull()) {
			AddToThisBag( pNewObject );
			m_iCnt++;
			if (pNewObject->Type() == BAG) {
				// set its parent
				CBag *pBag = (CBag *) pNewObject;
				pBag->SetParent( this );
				pBag->ConsolidateItems( this );
			}
			return 1;
		} else {
			// search items for another bag in which to search
			POSITION POS = m_Items.GetHeadPosition();
			while (POS != NULL) {
				Object *pObject = (Object *) m_Items.GetNext( POS );
				if (pObject->Type() == BAG) {
					CBag *pBag = (CBag *) pObject;
					if (pBag->AddItem( pNewObject, 0 )) return 1;
				}
			}
			return 0;
		}
	}

	// ok, so item is bulkable... 
	// first go thru and see if a similar item is in this bag
	POSITION POS = m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pOldObject = (Object *) m_Items.GetNext( POS );
		if (*pOldObject == *pNewObject) {
			// found it... remove old and add new(+old)
			int iOldInventoryNum = pOldObject->m_iInventoryNum;
			pNewObject->m_iBulkNum += pOldObject->m_iBulkNum;

			POSITION POS2 = m_Items.Find( pOldObject );
			m_Items.RemoveAt( POS2 );
			m_Items.AddTail( pNewObject );
			delete pOldObject;
			pNewObject->m_iInventoryNum = iOldInventoryNum;
			if (iOldInventoryNum == pNewObject->m_iInventoryNum) return 2;
			else return 1;
		}
	}

	// search items for another bag in which to search
	POS = m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pObject = (Object *) m_Items.GetNext( POS );
		if (pObject->Type() == BAG) {
			CBag *pBag = (CBag *) pObject;
			if (pBag->AddItem( pNewObject, 0 )) return 1;
		}
	}

	// search in upper bags
	if (m_pParent != NULL && iTopLayer == 1 && !iGoneToTop) {
		iGoneToTop = 1;
		int iRet = m_pParent->AddItem( pNewObject, 0 );
		if (iRet) return 1;
	}

	// no duplicates... make a new one in top layer if space available
	if (!iTopLayer) {
		if (!IsFull()) pBagNotFull = this;
		return 0;
	}

	if (!IsFull()) {
		AddToThisBag( pNewObject );
		m_iCnt++;
		return 1;
	}

	// go back to bagnotfull
	if (pBagNotFull != NULL) {
		pBagNotFull->AddToThisBag( pNewObject );
		pBagNotFull->m_iCnt++;
		return 1;
	}

	// no space for item
	return 0;
}

int CBag::RemoveItem( Object *pFindObject, int iAmount ) {
	POSITION POS = m_Items.Find( pFindObject );
	if (POS != NULL) {
		if (iAmount < pFindObject->m_iBulkNum) {
		} else {
			m_Items.RemoveAt( POS );
			m_iCnt--;
		}
		if (pFindObject->m_bBulkable && pFindObject->m_iBulkNum > 1) 
			pFindObject->m_iBulkNum -= iAmount;
		return 1;
	}

	// search items for another bag in which to search
	POS = m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pObject = (Object *) m_Items.GetNext( POS );
		if (pObject->Type() == BAG) {
			CBag *pBag = (CBag *) pObject;
			if (pBag->RemoveItem( pFindObject, iAmount )) return 1;
		}
	}

	return 0;
}

Object *CBag::FindMatch( Object *pNewObject ) {
	if (!pNewObject->m_bBulkable) return NULL;

	POSITION POS = m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pOldObject = (Object *) m_Items.GetNext( POS );
		if (*pOldObject == *pNewObject && pOldObject != pNewObject) // found it
			return pOldObject;
		if (pOldObject->Type() == BAG) {
			CBag *pBag = (CBag *) pOldObject;
			Object *pFound = pBag->FindMatch( pNewObject );
			if (pFound != NULL) return pFound;
		}
	}

	return NULL;
}

void CBag::ConsolidateItems( CBag *pParent ) {
	if (pParent->m_pParent != NULL) {
		ConsolidateItems( pParent->m_pParent );
		return;
	}

	// this is the 'top level' bag
	// go thru and find matching items
	POSITION POS = m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pNewObject = (Object *) m_Items.GetNext( POS );
		Object *pOldObject = pParent->FindMatch( pNewObject );
		if (pOldObject != NULL) {
			pOldObject->m_iBulkNum += pNewObject->m_iBulkNum;

			POSITION POS2 = m_Items.Find( pNewObject );
			m_Items.RemoveAt( POS2 );
			delete pNewObject;

			return;
		}
	}
}

int CBag::CanAddItem( Object *pNewObject, int iTopLayer ) {

	// first see if this item is bulkable, if not, try adding it
	if (!pNewObject->m_bBulkable) {
		if (!IsFull()) return 1;
		else {
			// search items for another bag in which to search
			POSITION POS = m_Items.GetHeadPosition();
			while (POS != NULL) {
				Object *pObject = (Object *) m_Items.GetNext( POS );
				if (pObject->Type() == BAG) {
					CBag *pBag = (CBag *) pObject;
					if (pBag->CanAddItem( pNewObject, 0 )) return 1;
				}
			}

			return 0;
		}
	}

	// ok, so item is bulkable... 
	// first go thru and see if a similar item is in this bag
	POSITION POS = m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pOldObject = (Object *) m_Items.GetNext( POS );
		if (*pOldObject == *pNewObject) // found it
			return 1;
	}

	// search items for another bag in which to search
	POS = m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pObject = (Object *) m_Items.GetNext( POS );
		if (pObject->Type() == BAG) {
			CBag *pBag = (CBag *) pObject;
			if (pBag->CanAddItem( pNewObject, 0 )) return 1;
		}
	}

	if (!IsFull()) return 1;
	//DDMessageBox("No room");
	return 0;
}

int CBag::Find( Object *pObject ) {
	if (m_Items.Find( pObject ) != NULL) return 1;

	// search items for another bag in which to search
	POSITION POS = m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pObject = (Object *) m_Items.GetNext( POS );
		if (pObject->Type() == BAG) {
			CBag *pBag = (CBag *) pObject;
			if (pBag->Find( pObject )) return 1;
		}
	}

	return 0;
}

Money *CBag::FindMoney() {
	POSITION POS = m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pObject = (Object *) m_Items.GetNext( POS );
		if (pObject->Type() == GOLD) return (Money *) pObject;
	}

	// search items for another bag in which to search
	POS = m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pObject = (Object *) m_Items.GetNext( POS );
		if (pObject->Type() == BAG) {
			CBag *pBag = (CBag *) pObject;
			if (pBag->FindMoney()) return pBag->FindMoney();
		}
	}

	return NULL;
}

void CBag::ItemsSubBags( CObList &m_AllItems ) {
	// search items for another bag in which to search
	POSITION POS = m_Items.GetHeadPosition();
	while (POS != NULL) {
		Object *pObject = (Object *) m_Items.GetNext( POS );
		if (pObject->Type() == BAG) {
			CBag *pBag = (CBag *) pObject;
			CObList m_SubItems;
			pBag->ItemsSubBags( m_SubItems );
			m_AllItems.AddTail( &m_SubItems );
		} else {
			m_AllItems.AddTail( pObject );
		}
	}

}

int CBag::Use( Player *pPlayer, int iVal ) {
	return 0;
}
