// SpriteTest.cpp: implementation of the SpriteTest class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Homeland.h"
#include "SpriteTest.h"
#include "Globals.h"
#include "SpriteInfo.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL( SpriteTest, Object, VERSIONABLE_SCHEMA|1 );

void SpriteTest::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	DDMessageBox( "Should not be saving/loading SpriteTest Object" );

	if (ar.IsStoring()) {
		ar << m_szFileName;
	} else {
		ar >> m_szFileName;
	}
}


SpriteTest::SpriteTest() : m_szFileName( "" )
{
	Images = 1;
	m_DDImage++;
	if (m_DDImage.m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		m_iShades = 1;
		m_DDImage.SetCells( 1, 1 );
		m_DDImage.SetSurfaceCnt( m_iShades );
		m_DDImage.SetSize( 64, 64 );
		m_DDImage.SetHotPoint( 32, 32 );
		for (int i=0; i<m_iShades; i++) {
			m_DDImage.SetShading( i, m_iShades );
			m_DDImage.SetImageID( IDB_OBJECT, 0, 1, i ); 
			//m_DDImage.SetColorKey( i, 0 );  // set transparent color
		}
		m_DDImage.DirectDrawInit();
	}
	image = obstacle = &m_DDImage;

}

SpriteTest::~SpriteTest()
{
	if (image != &m_DDImage) delete image;
	image = NULL; // regardless
}

int SpriteTest::Properties() {

	if (IsBuildMode()) {
		CSpriteInfo dlg;
		if ( image == &m_DDImage ) dlg.m_iCellsWide = 1;
		else dlg.m_iCellsWide = image->image_numx;
		dlg.m_szFileName = m_szFileName;
		if (dlg.DoModal() == IDOK) {
			if (image != &m_DDImage ) image->image_numx = dlg.m_iCellsWide;
			m_szFileName = dlg.m_szFullPath;
			if (image != NULL && image != &m_DDImage) delete image, image = NULL;
			if (m_szFileName == CString("")) image = &m_DDImage;
			else {
				image = new Image();
				(*image)++;
				image->SetSize( -1, -1 );
				image->SetCells( image->image_numx, 1 );
				image->SetSurfaceCnt( m_iShades );
				image->SetImageFile( m_szFileName, 0, image->image_numx, 0, 1 );
				for (int i=0; i<m_iShades; i++) {
					image->SetShading( i, m_iShades );
					image->SetImageFile( m_szFileName, 0, 1, i );
				}
				image->SetHotPoint( image->width/2, image->height/2 );
				image->DirectDrawInit();
			}
		}
	}

	return -1;
}

