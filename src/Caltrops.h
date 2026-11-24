#if !defined(AFX_CALTROPS_H__43E07E21_622A_11D2_AFD2_D46009C10000__INCLUDED_)
#define AFX_CALTROPS_H__43E07E21_622A_11D2_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Caltrops.h : header file
//

#include "Traps.h"

class Caltrops : public Trap {
	DECLARE_SERIAL( Caltrops )
public:
	Caltrops();
	virtual ~Caltrops() { }
	virtual void Serialize( CArchive &ar );
	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL );
	virtual int CreateBitmap();
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
private:
	int m_iPoisoned;
	int m_iNum;
	static Image m_DDImage;
	static Image m_DDObstacle;
};

class CDSound;
class WeightTrigger : public Trap {
	DECLARE_SERIAL( WeightTrigger )
public:
	WeightTrigger();
	virtual ~WeightTrigger();
	virtual void Serialize( CArchive &ar );
	virtual int WalkUpon( CPoint3D &ptNewPos, Object *pObject = NULL );
	virtual int CreateBitmap();
	virtual int DrawObject(LPDDSURFACEVERSION pDDSurface, CPoint3D &pt, 
		CRect &rScreen, const CPoint3D &ptTrue, int iOpaque = 0 );
	void Reset();
	virtual int CreatePages( CPropertySheet &propSheet );
	virtual int InfoFromPages( CPropertySheet &propSheet );
private:
	int m_iTriggered;
	int m_iKeyTriggerNum, m_iSignal;
	static Image m_DDObstacle;
	static CDSound *m_pSound;
	static int m_iCnt;
};


#endif // !defined(AFX_CALTROPS_H__43E07E21_622A_11D2_AFD2_D46009C10000__INCLUDED_)
