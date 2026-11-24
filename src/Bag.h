// Bag.h: interface for the CBag class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BAG_H__49F8E221_9DA4_11D1_85FD_444553540000__INCLUDED_)
#define AFX_BAG_H__49F8E221_9DA4_11D1_85FD_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
#include "Object.h"
class Money;

class CBag : public Object  
{
	DECLARE_SERIAL( CBag )
public:
	CBag(CString n=CString("Bag"));
	CBag &operator=(const CBag &bag);
	virtual Object *Duplicate();
	virtual ~CBag();
	virtual void Serialize( CArchive &ar );
	virtual int CreateBitmap();
	void EliminateDuplicates();
	CObList &Items() { return m_Items; }
	void ItemsSubBags( CObList &List );
	int AddItem( Object *pObject, int iTopLayer = 1 );
	void AddToThisBag( Object *pNewObject );
	int RemoveItem( Object *pObject, int iAmount );
	int CanAddItem( Object *pObject, int iTopLayer = 1 );
	int CanRemoveItem( Object * ) { return 1;};
	void ConsolidateItems( CBag *pParent );
	Object *FindMatch( Object *pNewObject );
	void EmptyBag();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int Use( Player *pPlayer = NULL, int iVal = 1  );
	int IsFull() { return (m_iCnt >= m_iMax); }
	void SetMaxSize( const int &iSize ) { m_iMax = iSize; }
	int Find( Object *pObject );
	Money *FindMoney();
	virtual ObjectType Type() { return BAG; }
	CBag *GetParent() { return m_pParent; }
	CBag *SetParent( CBag *pParent );
	enum { SACK, BACKPACK, DOGPACK, DEAD, CHEST, BARREL, COFFIN, DRAKE_NEST, SPELLS_FIRE, SPELLS_EARTH, SPELLS_AIR, SPELLS_WATER, ALLBAGS };
	int m_iBagType;
	virtual Image *GetInventoryImage();
private:
	CObList m_Items;
	CBag *m_pParent;
	int m_iCnt, m_iMax;
	static Image m_DDImage, m_DDInventoryImage;
	friend class CMainFrame;
};
inline CBag *CBag::SetParent( CBag *pParent ) { 
	CBag *pOldParent = m_pParent;
	m_pParent = pParent; 
	return pOldParent;
}
#endif // !defined(AFX_BAG_H__49F8E221_9DA4_11D1_85FD_444553540000__INCLUDED_)
