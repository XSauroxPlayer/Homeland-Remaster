#include "stdafx.h"
#include "Homeland.h"

#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "bitmap.h"
#include "junk.h"

IMPLEMENT_SERIAL( Blocks, Object, 1 );

void Blocks::Serialize(CArchive& ar) {
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );
}

Blocks::Blocks() : Object("Blocks") {
	moveable = 0;
 	Images = 1;
	image = &m_DDImage;
	CreateBitmap();
}
  
Image Blocks::m_DDImage;
int Blocks::CreateBitmap() {
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		m_iShades = STD_NUM_SHADES;
		m_DDImage.SetCells( 2, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 25, 15 );
		m_DDImage.SetHotPoint( 11, 11 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_BLOCKS, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}

	return 1;
}

int Blocks::ReceiveSignal( const int &iSignal, Player *pPlayer ) {
	m_iWhichImageX = !m_iWhichImageX;

	return 1;
}

