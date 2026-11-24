#include "stdafx.h"
#include "Homeland.h"

#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "Money.h"


IMPLEMENT_SERIAL( Money, Object, 1 );

void Money::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	m_bBulkable = TRUE;
}

Money::Money(CString szName) : Object( szName ) {
	Images = 1;
	moveable = 1;
	m_iValue = 1;
	m_iWeight = 0;
	m_bBulkable = TRUE;
	m_iBulkNum = 0;
	//obstacle = &m_DDObstacle;
	CreateBitmap();
 	image = &m_DDImage;
}

// MONEY ... replace gold

Image Money::m_DDImage;

int Money::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 16, 16 );
		m_DDImage.SetHotPoint( 8, 8 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_GOLD, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

/*
int Money::Properties() {
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	if (!IsBuildMode()) return -3;

	CMoneyDlg dlg;
	dlg.m_iCopper = m_iCopper;
	dlg.m_iCopper = m_iCopper;
	dlg.m_iCopper = m_iCopper;
	if( dlg.DoModal() == IDOK) {
		m_iCopper = dlg.m_iCopper;
		m_iCopper = dlg.m_iCopper;
		m_iCopper = dlg.m_iCopper;
	}
	
	return -3;
}

void Money::Consolidate() {
	int iSilver = m_iCopper / 10;
	m_iCopper %= 10;
	m_iSilver += iSilver;
	int iGold = m_iSilver / 10;
	m_iSilver %= 10;
	m_iGold += iGold;
}

void Money::Add( int iCopper, int iSilver, int iGold ) {
	m_iCopper += iCopper;
	m_iSilver += iSilver;
	m_iGold += iGold;
}

void Money::Subtract( int iCopper, int iSilver, int iGold ) {
	m_iCopper -= iCopper;
	m_iSilver -= iSilver;
	m_iGold -= iGold;

	app_assert( m_iCopper>=0 && m_iSilver>=0 && m_iGold>=0 );
}

int Money::GetValue() {
	return m_iCopper + m_iSilver * 10 + m_iGold * 100;y
}

*/