// PowerCube.h: interface for the PowerCube class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PowerCube_H__043BBE41_E810_11D1_AFD2_D46009C10000__INCLUDED_)
#define AFX_PowerCube_H__043BBE41_E810_11D1_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "Object.h"

class CDSound;

class PowerCube : public Object  
{
	DECLARE_SERIAL( PowerCube )
public:
	enum { OFF, STANDARD, CHILDS };
  	PowerCube();
	virtual ~PowerCube();
	PowerCube &operator=(const PowerCube &bag);
	int m_iType; // how it responds to stands
	int m_iCharge, m_iChargeNum;
	void Reset( int iPlay = 1 );
	void Set( const int &iCharge, int iChargeNum = 1 );
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual CCanUse CanUse( Player *pPlayer = NULL ) { 
		return CCanUse( CCanUse::CAN_USE ); 
	}
	virtual Object *Duplicate();
 	virtual int CanUseOn( Object *pObject );
	virtual int UseOn( Player *pUsing = NULL, Object *pUsedOn = NULL );
	virtual int Use( Player *pPlayer = NULL, int iVal = 1  );
	virtual void Serialize(CArchive& ar);
	virtual int CreateBitmap();
	virtual int RemoveBitmap();
	virtual CString GetSpecialName();
	static CDSound *m_pSoundCharged, *m_pSoundDischarged;
private:
	static Image m_DDImage;
};

class PowerCubeStand : public Object {
	DECLARE_SERIAL( PowerCubeStand )
public:
	enum { OFF, HEAL, STRENGTH, SPEED, TOUGHSKIN, RESTORE_MANA };
	int m_iType; // how it responds to cubes
	PowerCubeStand();
	virtual ~PowerCubeStand();
	PowerCubeStand &operator=(const PowerCubeStand &bag);
	virtual void Serialize(CArchive& ar);
	virtual Object *Duplicate();
	virtual int CanInteract() { return 1; } // whether to highlight the item under mouse cursor
	virtual int CreateBitmap();
	virtual CString GetSpecialName();
private:
	static Image m_DDImage;
};

#endif // !defined(AFX_PowerCube_H__043BBE41_E810_11D1_AFD2_D46009C10000__INCLUDED_)
