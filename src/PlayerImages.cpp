// PlayerImages.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "PlayerImages.h"
#include "Colors.h"
#include "RandList.h"
#include "FileIO.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


int IsImageSpecified( CString szNodeName, CString &szLine ) { 
 
	// open file in text mode 
	try
	{
		CString szFileName = GetBasePath() + CString("Images\\") + PlayerImages::m_szFileName;
		CFile cfile( szFileName, CFile::modeRead );
		CArchive ar( &cfile, CArchive::load );

		// find node
		int found = 0, done = 0; 
		while (!done && !found) { 
			CString Line; 
			done = !ar.ReadString( Line );
			int iLineLength = Line.GetLength(); 
			if (Line.Left(4) == CString("NODE")) { 
				// Remove Node 
				Line = Line.Right( iLineLength - 5 ); 
				// clear white space 
				Line.TrimRight(); 
				if (Line == szNodeName) found = 1; 
			} 
			if (Line.Left(3) == CString("END")) { 
				done = 1;
			} 
		} 

		if (!found) return 0;

		// now put all the lines until the next node into one CString
		szLine = CString("");
		found = done = 0;
		while (!done && !found) {
			CString Line; 
			done = !ar.ReadString( Line );
			int iLineLength = Line.GetLength(); 
			if (Line.Left(4) == CString("NODE")) { 
				found = 1; 
			} else if (Line.Left(3) == CString("END")) { 
				done = 1;
			} else {
				szLine += (Line + CString(" "));
			}
		}

		// go ahead an clip the left and right before returning
		szLine.TrimLeft(); 
		szLine.TrimRight(); 

		// close archive & file
		ar.Close();
		cfile.Close();

		CString szDebug;
		szDebug.Format( "Found NODE %s: %s", szNodeName, szLine );
		app_comment( szDebug );

		return 1;
	}
	catch( CFileException *e )
	{
		// this file error is just ignored
		e->Delete();
		return 0;
	}
 	catch( CArchiveException *e )
	{
		// this archive error is just ignored
		e->Delete();
		return 0;
	}
	catch( CException *e )
	{
		// this archive error is just ignored
		e->Delete();
		return 0;
	}

} 

Image PlayerImages::m_ColorImage;

PlayerImages::PlayerImages() { 
	for (int i=0; i<TOT_IMAGES; i++) {
		m_iNumActions[i] = 0;
		m_iNumDir[i] = 8;
		m_iPointer[i] = -1;
	}
	m_szNode = CString("");
	m_iBaseSpeed = -1;  
	m_dRunFactor = -1.0;
	m_iRecolorable = 0;
	m_iLoaded = 0;
}

int PlayerImages::ClearImages() {
	if (!m_iLoaded) return 0;

	for (int i=0; i<TOT_IMAGES; i++) {
		m_Image[i].CleanupDirectDraw();
	}
	m_iLoaded = 0;
	return 1;
}

PlayerImages::~PlayerImages() {
	ClearImages();
}


int PlayerImages::IsLoaded( const CString &szNode ) {
	if (m_iLoaded) return 1;
	else return 0;
}

int PlayerImages::LoadImages( const CString &szNode, CString &szLine ) {
	// set node name, so it won't be read in again
	m_szNode = szNode;

	// any loaded images must have 8 directions
	//SetNumDir( 8 );

	// get recolorable flag
	GetInt( szLine, m_iRecolorable );

	// first get walk and run times
	GetInt( szLine, m_iBaseSpeed );
	GetDouble( szLine, m_dRunFactor );
	
	// first get size using hot point routine
	CPoint ptSize;
	if (!GetHotPoint( szLine, ptSize )) {
		// report error
	}
	CString szDebug;
	szDebug.Format( "Size %d %d", ptSize.x, ptSize.y );
	app_comment( szDebug );

	// now get hot point
	CPoint ptHot;
	if (!GetHotPoint( szLine, ptHot )) {
		// report error
	}
	szDebug.Format( "Hotpoint %d %d", ptHot.x, ptHot.y );
	app_comment( szDebug );

	// now loop through images
	while( szLine.GetLength() > 0) {
		// get which images 
		szLine.TrimLeft(); 
		szLine.TrimRight(); 
		int iWhiteSpace = szLine.Find(' '); 
		CString szType;
		szType = szLine.Left( iWhiteSpace ); 
		szLine = szLine.Right( szLine.GetLength() - iWhiteSpace - 1 ); 
		int iType = -1;
		//enum { MOVE, ATTACK, WOUNDED, CAST, DEAD, TOT_IMAGES };
		if (szType == CString("MOVE")) {
			iType = MOVE;
		} else if (szType == CString("MOVEBOW")) {
			iType = MOVEBOW;
		} else if (szType == CString("RUN")) {
			iType = RUN;
		} else if (szType == CString("FIGIT")) {
			iType = FIGIT;
			// now get time for figit
			GetInt( szLine, m_iFigitPause );
		} else if (szType == CString("ATTACK1")) {
			iType = ATTACK1;
		} else if (szType == CString("ATTACK2")) {
			iType = ATTACK2;
		} else if (szType == CString("ATTACK3")) {
			iType = ATTACK3;
		} else if (szType == CString("ATTACK4")) {
			iType = ATTACK4;
		} else if (szType == CString("ATTACK5")) {
			iType = ATTACK5;
		} else if (szType == CString("STOP")) {
			iType = STOP;
			// now get time for figit
			GetInt( szLine, m_iFigitPause );
		} else if (szType == CString("WOUNDED")) {
			iType = WOUNDED;
		} else if (szType == CString("CAST")) {
			iType = CAST;
		} else if (szType == CString("DEAD")) {
			iType = DEAD;
		}
		CString szDebug;
		szDebug.Format( "Type %s", szType );
		app_comment( szDebug );

		if (iType == -1) {
			AfxMessageBox( "Unrecognized image action" );
			return 0;
		}

		// now get method of loading...
		// 0 is directions in one file and sequence in different files
		// 1 is sequence in one file and directions in different files
		int iLoadType;
		GetInt( szLine, iLoadType );
		
		// now get number of directions
		int iNumDir;
		GetInt( szLine, iNumDir );
		m_iNumDir[ iType ] = iNumDir;

		// now get number of images
		int iNum;
		GetInt( szLine, iNum );
		szDebug.Format( "NumActions %d", iNum );
		app_comment( szDebug );

		// now get time
		GetInt( szLine, m_iSeqTime[ iType ] );

		m_Image[iType].CleanupDirectDraw();

		if (iType == WOUNDED) {
			// wounded doesn't have directions
			m_Image[iType].SetSurfaceCnt( iNum );
			m_Image[iType].SetHotPoint( ptHot.x, ptHot.y );
			m_Image[iType].SetSize( ptSize.x, ptSize.y );
			m_iNumActions[iType] = iNum;
			// loop thru and read files
			CString szFileName;
			GetBMPFileName( szLine, szFileName );
			CFileFind FindFile;
			int iFoundFile = FindFile.FindFile( LPCTSTR( szFileName ), 0 );
			if (!iFoundFile) {
				m_iNumActions[iType] = 0;
				continue;
			} 

			// read in images from file
			m_Image[iType].m_iNumInUse = 1;
			m_Image[iType].SetImageFile( szFileName, 0, iNum, 0 );
			m_Image[iType].DirectDrawInit();
		} else {
			if (iLoadType==0) {
				m_Image[iType].SetSurfaceCnt( iNumDir * iNum );
				m_Image[iType].SetHotPoint( ptHot.x, ptHot.y );
				m_Image[iType].SetSize( ptSize.x, ptSize.y );
				m_iNumActions[iType] = iNum;
				// loop thru and read files
				for (int i=0; i<iNum; i++) {
					CString szFileName;
					GetBMPFileName( szLine, szFileName );
					CFileFind FindFile;
					int iFoundFile = FindFile.FindFile( LPCTSTR( szFileName ), 0 );
					if (!iFoundFile) {
						m_iNumActions[iType] = 0;
						continue;
					} 

					// read in images from file
					m_Image[iType].m_iNumInUse = 1;
					m_Image[iType].m_iTransColor = -1; // reset transparency color
					m_Image[iType].SetImageFile( szFileName, 0, iNumDir, i*iNumDir );
				}
				m_Image[iType].DirectDrawInit();
			} else if (iLoadType == 1) {
				// get local size of image
				CPoint ptSizeLoc;
				if (!GetHotPoint( szLine, ptSizeLoc )) {
					// report error
				}

				// now get hot point
				CPoint ptHotLoc;
				if (!GetHotPoint( szLine, ptHotLoc )) {
					// report error
				}
				m_Image[iType].SetSurfaceCnt( iNumDir * iNum );
				m_Image[iType].SetHotPoint( ptHotLoc.x, ptHotLoc.y );
				m_Image[iType].SetSize( ptSizeLoc.x, ptSizeLoc.y );
				m_iNumActions[iType] = iNum;

				// loop thru and read files
				CString *szFileNames = new CString [ iNumDir ];
				int j;
				for (j=0; j<iNumDir; j++) { // get file names
					GetBMPFileName( szLine, szFileNames[j] );
					CString szFileName = szFileNames[j];
					CFileFind FindFile;
					int iFoundFile = FindFile.FindFile( LPCTSTR( szFileName ), 0 );
					if (!iFoundFile) {
						m_iNumActions[iType] = 0;
						continue;
					} 

					// read in images from file
					m_Image[iType].m_iNumInUse = 1;
					m_Image[iType].m_iTransColor = -1; // reset transparency color
					m_Image[iType].SetImageFile( szFileName, 0, iNum, j, iNumDir );
				}
				m_Image[iType].DirectDrawInit();

				delete[] szFileNames;
			} else if (iLoadType == 2) {
				// get local size of image
				CPoint ptSizeLoc;
				if (!GetHotPoint( szLine, ptSizeLoc )) {
					// report error
				}

				// now get hot point
				CPoint ptHotLoc;
				if (!GetHotPoint( szLine, ptHotLoc )) {
					// report error
				}
				m_Image[iType].SetSurfaceCnt( iNumDir * iNum );
				m_Image[iType].SetHotPoint( ptHotLoc.x, ptHotLoc.y );
				m_Image[iType].SetSize( ptSizeLoc.x, ptSizeLoc.y );
				m_iNumActions[iType] = iNum;

				// loop thru and read files
				CString *szFileNames = new CString [ iNumDir ];
				int j;
				for (j=0; j<iNumDir; j++) { // get file names
					GetBMPFileName( szLine, szFileNames[j], SUBDIR );
					CString szFileName = szFileNames[j];
					for (int k=0; k<iNum; k++) {
						CString szSubDirFileName = szFileName;
						GetSubDir( k, szSubDirFileName );

						// read in images from file
						m_Image[iType].m_iNumInUse = 1;
						m_Image[iType].m_iTransColor = -1; // reset transparency color
						m_Image[iType].SetImageFile( szSubDirFileName, 0, 1, j + iNumDir*k, iNumDir );
					}
				}
				m_Image[iType].DirectDrawInit();

				delete[] szFileNames;
			} else if (iLoadType == 3) {
				szLine.TrimLeft(); 
				szLine.TrimRight(); 
				iWhiteSpace = szLine.Find(' '); 
				CString szType;
				szType = szLine.Left( iWhiteSpace ); 
				szLine = szLine.Right( szLine.GetLength() - iWhiteSpace - 1 ); 
				int iPointerType = -1;
				//enum { MOVE, ATTACK, WOUNDED, CAST, DEAD, TOT_IMAGES };
				if (szType == CString("MOVE")) {
					iPointerType = MOVE;
				} else if (szType == CString("MOVEBOW")) {
					iPointerType = MOVEBOW;
				} else if (szType == CString("RUN")) {
					iPointerType = RUN;
				} else if (szType == CString("FIGIT")) {
					iPointerType = FIGIT;
					// now get time for figit
					GetInt( szLine, m_iFigitPause );
				} else if (szType == CString("ATTACK1")) {
					iPointerType = ATTACK1;
				} else if (szType == CString("ATTACK2")) {
					iPointerType = ATTACK2;
				} else if (szType == CString("ATTACK3")) {
					iPointerType = ATTACK3;
				} else if (szType == CString("ATTACK4")) {
					iPointerType = ATTACK4;
				} else if (szType == CString("ATTACK5")) {
					iPointerType = ATTACK5;
				} else if (szType == CString("STOP")) {
					iPointerType = STOP;
					// now get time for figit
					GetInt( szLine, m_iFigitPause );
				} else if (szType == CString("WOUNDED")) {
					iPointerType = WOUNDED;
				} else if (szType == CString("CAST")) {
					iPointerType = CAST;
				} else if (szType == CString("DEAD")) {
					iPointerType = DEAD;
				}

				m_iPointer[ iType ] = iPointerType;
			}
		}
	}

	m_iLoaded = 1;
	return 1;
}


int PlayerImages::GetHotPoint( CString &szLine, CPoint &pt ) {
	szLine.TrimLeft(); 
	szLine.TrimRight(); 
	// first x, then y
	int iWhiteSpace = szLine.Find(' '); 
	CString szX, szY;
	if (iWhiteSpace < 0) {
		AfxMessageBox("Could not find HotPoint(x) for Image File");
		return 0;
	}
	else {
		szX= szLine.Left( iWhiteSpace ); 
		szLine = szLine.Right( szLine.GetLength() - iWhiteSpace - 1 ); 
		pt.x = atoi( szX );
	}

	iWhiteSpace = szLine.Find(' '); 
	if (iWhiteSpace < 0) {
		AfxMessageBox("Could not find HotPoint(y) for Image File");
		return 0;
	}
	else {
		szY= szLine.Left( iWhiteSpace ); 
		szLine = szLine.Right( szLine.GetLength() - iWhiteSpace - 1 ); 
		pt.y = atoi( szY );
	}

	return 1;
}

int PlayerImages::GetInt( CString &szLine, int &iNum ) {
	szLine.TrimLeft(); 
	szLine.TrimRight(); 
	// first x, then y
	int iWhiteSpace = szLine.Find(' '); 
	CString szNum;
	if (iWhiteSpace < 0) {
		AfxMessageBox("Could not find Number of Actions for Image File");
		return 0;
	}
	else {
		szNum= szLine.Left( iWhiteSpace ); 
		szLine = szLine.Right( szLine.GetLength() - iWhiteSpace - 1 ); 
		iNum = atoi( szNum );
	}

	return 1;
}

int PlayerImages::GetDouble( CString &szLine, double &dNum ) {
	szLine.TrimLeft(); 
	szLine.TrimRight(); 
	// first x, then y
	int iWhiteSpace = szLine.Find(' '); 
	CString szNum;
	if (iWhiteSpace < 0) {
		AfxMessageBox("Could not find Number of Actions for Image File");
		return 0;
	}
	else {
		szNum= szLine.Left( iWhiteSpace ); 
		szLine = szLine.Right( szLine.GetLength() - iWhiteSpace - 1 ); 
		dNum = atof( szNum );
	}

	return 1;
}

int PlayerImages::GetBMPFileName( CString &szLine, CString &szFileName, int iSubDir ) {
	szLine.TrimLeft(); 
	szLine.TrimRight(); 
	// first x, then y
	int iWhiteSpace = szLine.Find(' '); 
	if (iWhiteSpace < 0) {
		// last entry
		iWhiteSpace = szLine.GetLength();
	}
	szFileName = szLine.Left( iWhiteSpace ); 
	szLine = szLine.Right( szLine.GetLength() - iWhiteSpace - 1 ); 

	if (iSubDir) {
		// leave path off
		return 1;
	} else {
		// now tack on path
		szFileName = GetBasePath() + CString("Images\\") + szFileName;
	}

	return 1;
}

int PlayerImages::GetSubDir( int iIter, CString &szFileName ) {
	app_assert( iIter != -1 );
	iIter++;
	app_assert( iIter < 10000 );
	CString szNum;
	if (iIter < 10) {
		szNum.Format("_000%d", iIter);
	} else if (iIter < 100) {
		szNum.Format("_00%d", iIter);
	} else if (iIter < 1000) {
		szNum.Format("_0%d", iIter);
	} else {
		szNum.Format("_%d", iIter);
	}

	szFileName = GetBasePath() + CString("Images\\") + szFileName + 
		CString("\\") + szFileName + szNum + CString(".bmp");

	return 1;
}

Image *PlayerImages::GetImage( const int &iMovementType, const int &iDirection, int &iImageNum ) {

	Image *pImage = &m_Image[ iMovementType ] ;
	if (m_iPointer[ iMovementType ] != -1) pImage = &m_Image[ m_iPointer[ iMovementType ] ];

	//if (iMovementType != PlayerImages::DEAD ) {
		int iWhichDir;
		const int &iNumDir = GetNumDir( iMovementType );

		if (iNumDir == 4) {
			if (iDirection==0 || iDirection==1 ) { // up-left 
				iWhichDir = 0;
			} else if (iDirection==2 || iDirection==3) { // up-right
				iWhichDir = 1;
			} else if (iDirection==4 || iDirection==5 || iDirection==6) { // down-right 
				iWhichDir = 2;
			} else if (iDirection==7) { // down-left
				iWhichDir = 3;
			}
		} else if (iNumDir == 2) {
			if ((iDirection>=0 && iDirection<=1) || (iDirection>=6 && iDirection<=7)) { // left 
				iWhichDir = 0;
			} else { // right
				iWhichDir = 1;
			}
		} else if (iNumDir == 1) iWhichDir = 0;
		else iWhichDir = iDirection;

		// temporary fix
		if (iImageNum >= m_iNumActions[iMovementType]) 
			iImageNum = m_iNumActions[iMovementType] - 1;
		// app_assert( m_iImageNum < pPI->m_iNumActions[m_iMovementType] && m_iImageNum >= 0 );
		if ( iImageNum < 0 ) return 0;
		pImage->m_iWhichSurf = iNumDir * iImageNum + iWhichDir;
	//} else { // dead
	//	pImage->m_iWhichSurf = 0;
	//}
	app_assert( pImage->m_iWhichSurf < pImage->m_iSurfaceCnt );

	return pImage;
}


Image *PlayerImages::ColorImage( Image *pImage, int iDarken,
		const CRGB &iShirt, const CRGB &iPants, const CRGB &iHair) {

	if (pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->IsLost() == DDERR_SURFACELOST) {
		pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->Restore();
		pImage->DirectDrawInit();
	} 

	CRect rcSrc(0, 0, pImage->width, pImage->height );
	int iWidth = rcSrc.Width();
	int iHeight = rcSrc.Height();
	app_assert( iWidth <= 320 );
	app_assert( iHeight <= 300 );
	//TRACE3("SystemMem %d %d %d\n", m_ColorImage.m_iSysMem, m_iSysMem, iSysMem );

	DDSURFACEDESC ddsdDesc;
	ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
	ddsdDesc.dwFlags = DDSD_PIXELFORMAT;
	if (m_ColorImage.m_pSurf[ 0 ].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
		m_ColorImage.m_pSurf[ 0 ].m_pDDSurface->Restore();
		if (m_ColorImage.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
			app_assert( FALSE );
			return FALSE;
		}
	}

	DWORD dwBackground = m_ColorImage.m_dwBackgroundColor;
	HRESULT hResult;
	if (pImage != &m_ColorImage) {
		DDCOLORKEY ddck;
		int &iDIB = pImage->m_pSurf[ pImage->m_iWhichSurf ].m_iWhichDIB;
		if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
			if (pImage->m_pDIB.GetSize() > 0)	{
				dwBackground = ddck.dwColorSpaceHighValue = 
					ddck.dwColorSpaceLowValue = m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex();
			} else {
				ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
			}
		} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
			if (pImage->m_pDIB.GetSize() > 0)	{
				if (pImage->m_pDIB[iDIB]->GetBitCount() == 24) {
					int i = 0;
				}
				DWORD dwColor = GetColor( m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex(), 
					pImage->m_pDIB[iDIB] );
				m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = dwColor;
			} else {
				m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
			}
		}

		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
			if (hResult != DD_OK) {
				m_ColorImage.m_pSurf[0].m_pDDSurface->Restore();
				hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck);
			}
			if (hResult != DD_OK) {
				app_assert( FALSE );
				return FALSE;
			}
		}

		// blit image onto new memory
		CRect rcDest( 0, 0, iWidth, iHeight );

		int iSaveNoColorKey = pImage->m_iNoColorKey;
		pImage->m_iNoColorKey = 1; // for blit to new surface
		HRESULT hrOutline = pImage->put( m_ColorImage.m_pSurf[0].m_pDDSurface,
			CPoint3D(pImage->hotx,pImage->hoty,-pImage->hotz), rcDest, rcSrc, 
			0, m_ColorImage.m_iSysMem );
		//TRACE1("putting orig surface on outline surface %d\n", hrOutline );
		pImage->m_iNoColorKey = iSaveNoColorKey;
	}

	if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
	} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
		DDSURFACEDESC ddsdDesc2;
		ddsdDesc2.dwSize = sizeof(DDSURFACEDESC);
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc2, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		WORD *pPixelsTemp = (WORD *) ddsdDesc2.lpSurface;
		int iLineSize2 = ddsdDesc2.lPitch >> 1;

		// allocate memory
		WORD *pSave2 = new WORD [ iWidth * iHeight ];

		// copy to temp memory
		WORD *pPixelLine = pPixelsTemp;
		WORD *pSaveLine = pSave2;
		for (int i=0; i<iHeight; i++) {
			::CopyMemory( pSaveLine, pPixelLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pSave2, pPixelsTemp, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;

		WORD wBackground = (WORD) dwBackground;
		int jquarter = iHeight /4;
		int jthird = iHeight / 3;
		int rgbRed = rgb16.Amount2.rgbRed;
		int rgbGreen = rgb16.Amount2.rgbGreen;
		int rgbBlue = rgb16.Amount2.rgbBlue;
		RGBQUAD rgb;
		int iSize = iWidth * iHeight;
		WORD *pWhich = pSave2;
		for (i=0; i<iSize; i++) {
			WORD &b = *pWhich;
			if (b!=wBackground) {
				// this is an opaque bit, so try recoloring it
				GetRGB( rgb, b );
				int iFoundShirt = 0;  // see if its brown
				int iFoundPants = 0;  // see if its pants
				int iFoundHair = 0;

				int iRed = rgb.rgbRed >> rgbRed;
				int iGreen = rgb.rgbGreen >> rgbGreen;
				int iBlue = rgb.rgbBlue >> rgbBlue;
				/*
				if ( (iRed > (iGreen << 1) - 4 && iRed < (iGreen << 1)+4) &&
					 (iGreen > (iBlue << 1) - 2 && iGreen < (iBlue << 1)+2))
					 iFoundShirt = 1;
				*/
				if ( iGreen && !iRed && !iBlue ) iFoundShirt = 1;

				if ( !iFoundShirt /*&& (j > jquarter)*/ && (iRed > (iGreen << 1) - 4 && iRed < (iGreen << 1)+4) &&
					 (iGreen > (iBlue << 1) - 2 && iGreen < (iBlue << 1)+2))
					 iFoundPants = 1;
				/*
				if ( (j > 30) && (iRed > iGreen) &&
					 (iGreen > iBlue) &&
					 (iRed > 9 && iRed < GetRedMax()-1) )
					 iFoundPants = 1;
					 */


				if ( !iFoundPants && !iFoundShirt /*&& (j < jthird)*/ && (iRed+10 > (iBlue << 2)) &&
					(iGreen+10 > (iBlue << 2)) ) {
					 iFoundHair = 1;
				}

				if (iFoundShirt) {
					int iShade = iGreen; //  + rand.Eval( 2 );
					if (iShade == 0) iShade = 1;
					iRed = iShirt.red * iShade;  if (iRed > rgb16.depth.rgbRed) iRed = rgb16.depth.rgbRed;
					iGreen = iShirt.green * iShade;  if (iGreen > rgb16.depth.rgbGreen) iGreen = rgb16.depth.rgbGreen;
					iBlue = iShirt.blue * iShade;  if (iBlue > rgb16.depth.rgbBlue) iBlue = rgb16.depth.rgbBlue;
				}
				else if (iFoundPants) {
					iRed += iPants.red;  if (iRed < 0) iRed = 0;
					iGreen += iPants.green; if (iGreen < 0) iGreen = 0;
					iBlue += iPants.blue;  if (iBlue < 0) iBlue = 0;
				}
				else if (iFoundHair) {
					iRed += iHair.red;  if (iRed < 0) iRed = 0;
					iGreen += iHair.green;  if (iGreen < 0) iGreen = 0;
					iBlue += iHair.blue;  if (iBlue < 1) iBlue = 1;
				}
				iRed = ( iRed * iDarken ) >> 7;  iRed <<= rgbRed;
				iGreen = ( iGreen * iDarken ) >> 7;  iGreen <<= rgbGreen;
				iBlue = ( iBlue * iDarken ) >> 7;  iBlue <<= rgbBlue;
				WORD wAlterColor = (iRed << rgb16.Position.rgbRed)|
					   (iGreen << rgb16.Position.rgbGreen)|
					   (iBlue << rgb16.Position.rgbBlue);
				//WORD wAlterColor = (WORD) GetColor( iRed, iGreen, iBlue );

				if (wAlterColor == wBackground) wAlterColor += 1;
				b = wAlterColor;
			} 
			pWhich++;
		}

		// lock image
		DDSURFACEDESC ddsdDesc3;
		::ZeroMemory(&ddsdDesc3, sizeof(ddsdDesc3));
		ddsdDesc3.dwSize = sizeof(DDSURFACEDESC);
		ddsdDesc3.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
#ifdef DXDEBUG
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
#else
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
#endif
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc3, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		pPixelsTemp = (WORD *) ddsdDesc3.lpSurface;
		iLineSize2 = ddsdDesc3.lPitch >> 1;
		// copy to temp memory
		pPixelLine = pPixelsTemp;
		pSaveLine = pSave2;
		for (i=0; i<iHeight; i++) {
			::CopyMemory( pPixelLine, pSaveLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pPixelsTemp, pSave2, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;
		// delete allocated memory.. should do this for the return FALSES above too
		delete [] pSave2;
	
	} else {
		// other bit counts
	}

	CRect rcSrcOutline( 0, 0, rcSrc.Width(), rcSrc.Height() );
	m_ColorImage.width = pImage->width;
	m_ColorImage.height = pImage->height;
	m_ColorImage.hotx = pImage->hotx;
	m_ColorImage.hoty = pImage->hoty;
	m_ColorImage.hotz = pImage->hotz;

	return &m_ColorImage;
}


Image *PlayerImages::ColorRat( Image *pImage, int iDarken, const CRGB &iHair) {

	if (pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->IsLost() == DDERR_SURFACELOST) {
		pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->Restore();
		pImage->DirectDrawInit();
	} 

	CRect rcSrc(0, 0, pImage->width, pImage->height );
	int iWidth = rcSrc.Width();
	int iHeight = rcSrc.Height();
	app_assert( iWidth <= 320 );
	app_assert( iHeight <= 300 );
	//TRACE3("SystemMem %d %d %d\n", m_ColorImage.m_iSysMem, m_iSysMem, iSysMem );

	DDSURFACEDESC ddsdDesc;
	ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
	ddsdDesc.dwFlags = DDSD_PIXELFORMAT;
	if (m_ColorImage.m_pSurf[ 0 ].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
		m_ColorImage.m_pSurf[ 0 ].m_pDDSurface->Restore();
		if (m_ColorImage.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
			app_assert( FALSE );
			return FALSE;
		}
	}

	DWORD dwBackground = m_ColorImage.m_dwBackgroundColor;
	HRESULT hResult;
	if (pImage != &m_ColorImage) {
		DDCOLORKEY ddck;
		int &iDIB = pImage->m_pSurf[ pImage->m_iWhichSurf ].m_iWhichDIB;
		if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
			if (pImage->m_pDIB.GetSize() > 0)	{
				dwBackground = ddck.dwColorSpaceHighValue = 
					ddck.dwColorSpaceLowValue = m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex();
			} else {
				ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
			}
		} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
			if (pImage->m_pDIB.GetSize() > 0)	{
				if (pImage->m_pDIB[iDIB]->GetBitCount() == 24) {
					int i = 0;
				}
				DWORD dwColor = GetColor( m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex(), 
					pImage->m_pDIB[iDIB] );
				m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = dwColor;
			} else {
				m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
			}
		}

		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
			if (hResult != DD_OK) {
				m_ColorImage.m_pSurf[0].m_pDDSurface->Restore();
				hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck);
			}
			if (hResult != DD_OK) {
				app_assert( FALSE );
				return FALSE;
			}
		}

		// blit image onto new memory
		CRect rcDest( 0, 0, iWidth, iHeight );

		int iSaveNoColorKey = pImage->m_iNoColorKey;
		pImage->m_iNoColorKey = 1; // for blit to new surface
		HRESULT hrOutline = pImage->put( m_ColorImage.m_pSurf[0].m_pDDSurface,
			CPoint3D(pImage->hotx,pImage->hoty,-pImage->hotz), rcDest, rcSrc, 
			0, m_ColorImage.m_iSysMem );
		//TRACE1("putting orig surface on outline surface %d\n", hrOutline );
		pImage->m_iNoColorKey = iSaveNoColorKey;
	}

	if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
	} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
		DDSURFACEDESC ddsdDesc2;
		ddsdDesc2.dwSize = sizeof(DDSURFACEDESC);
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc2, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		WORD *pPixelsTemp = (WORD *) ddsdDesc2.lpSurface;
		int iLineSize2 = ddsdDesc2.lPitch >> 1;

		// allocate memory
		WORD *pSave2 = new WORD [ iWidth * iHeight ];

		// copy to temp memory
		WORD *pPixelLine = pPixelsTemp;
		WORD *pSaveLine = pSave2;
		for (int i=0; i<iHeight; i++) {
			::CopyMemory( pSaveLine, pPixelLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pSave2, pPixelsTemp, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;

		int jquarter = iHeight /4;
		int jthird = iHeight / 3;
		RGBQUAD rgb;
		int iSize = iWidth * iHeight;
		WORD *pWhich = pSave2;
		for (i=0; i<iSize; i++) {
			WORD &b = *pWhich;
			if (b!=(WORD)dwBackground) {
				// this is an opaque bit, so try recoloring it
				GetRGB( rgb, b );
				int iFoundHair = 0;

				int iRed = rgb.rgbRed >> rgb16.Amount2.rgbRed;
				int iGreen = rgb.rgbGreen >> rgb16.Amount2.rgbGreen;
				int iBlue = rgb.rgbBlue >> rgb16.Amount2.rgbBlue;
				//if ( (iRed > (iGreen << 1) - 4 && iRed < (iGreen << 1)+4) &&
				//	 (iGreen > (iBlue << 1) - 2 && iGreen < (iBlue << 1)+2))
				//	 iFoundHair = 1;

				//if (iFoundHair) {
					iRed += iHair.red;  if (iRed < 0) iRed = 0;
					iGreen += iHair.green;  if (iGreen < 0) iGreen = 0;
					iBlue += iHair.blue;  if (iBlue < 0) iBlue = 0;
				//}
				iRed = ( iRed * iDarken ) >> 7;  iRed <<= rgb16.Amount2.rgbRed;
				iGreen = ( iGreen * iDarken ) >> 7;  iGreen <<= rgb16.Amount2.rgbGreen;
				iBlue = ( iBlue * iDarken ) >> 7;  iBlue <<= rgb16.Amount2.rgbBlue;
				WORD wAlterColor = (iRed << rgb16.Position.rgbRed)|
					   (iGreen << rgb16.Position.rgbGreen)|
					   (iBlue << rgb16.Position.rgbBlue);

				if (wAlterColor == (WORD) dwBackground) wAlterColor += 1;
				b = wAlterColor;
			} 
			pWhich++;
		}

		// lock image
		DDSURFACEDESC ddsdDesc3;
		::ZeroMemory(&ddsdDesc3, sizeof(ddsdDesc3));
		ddsdDesc3.dwSize = sizeof(DDSURFACEDESC);
		ddsdDesc3.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
#ifdef DXDEBUG
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
#else
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
#endif
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc3, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		pPixelsTemp = (WORD *) ddsdDesc3.lpSurface;
		iLineSize2 = ddsdDesc3.lPitch >> 1;
		// copy to temp memory
		pPixelLine = pPixelsTemp;
		pSaveLine = pSave2;
		for (i=0; i<iHeight; i++) {
			::CopyMemory( pPixelLine, pSaveLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pPixelsTemp, pSave2, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;
		// delete allocated memory.. should do this for the return FALSES above too
		delete [] pSave2;
	
	} else {
		// other bit counts
	}

	CRect rcSrcOutline( 0, 0, rcSrc.Width(), rcSrc.Height() );
	m_ColorImage.width = pImage->width;
	m_ColorImage.height = pImage->height;
	m_ColorImage.hotx = pImage->hotx;
	m_ColorImage.hoty = pImage->hoty;
	m_ColorImage.hotz = pImage->hotz;

	return &m_ColorImage;
}


Image *PlayerImages::DarkenImage( Image *pImage, int iDarken, int iWhichX, int iWhichY ) {

	CRect rcSrc(iWhichX*pImage->width, iWhichY*pImage->height, 
		(iWhichX+1)*pImage->width, (iWhichY+1)*pImage->height );
	int iWidth = rcSrc.Width();
	int iHeight = rcSrc.Height();
	app_assert( iWidth <= 320 );
	app_assert( iHeight <= 300 );
	//TRACE3("SystemMem %d %d %d\n", m_ColorImage.m_iSysMem, m_iSysMem, iSysMem );

	if (pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->IsLost() == DDERR_SURFACELOST) {
		pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->Restore();
		pImage->DirectDrawInit();
	} 

	DDSURFACEDESC ddsdDesc;
	ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
	ddsdDesc.dwFlags = DDSD_PIXELFORMAT;
	if (m_ColorImage.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
		m_ColorImage.m_pSurf[ 0 ].m_pDDSurface->Restore();
		if (m_ColorImage.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
			app_assert( FALSE );
			return FALSE;
		}
	}

	DDCOLORKEY ddcksrc;
	int &iDIB = pImage->m_pSurf[ pImage->m_iWhichSurf ].m_iWhichDIB;
	if (pImage->m_pSurf[ pImage->m_iWhichSurf ].m_pDDSurface->GetColorKey(DDCKEY_SRCBLT, &ddcksrc) != DD_OK ) {
		pImage->m_pSurf[ pImage->m_iWhichSurf ].m_pDDSurface->Restore();
		if (pImage->m_pSurf[ pImage->m_iWhichSurf ].m_pDDSurface->GetColorKey(DDCKEY_SRCBLT, &ddcksrc) != DD_OK ) {
			app_assert( FALSE );
			return FALSE;
		}
	}


	HRESULT hResult;
	DWORD dwBackground = m_ColorImage.m_dwBackgroundColor;
	if (pImage != &m_ColorImage) {
		DDCOLORKEY ddck;
		if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
			if (pImage->m_pDIB.GetSize() > 0)	{
				dwBackground = ddck.dwColorSpaceHighValue = 
					ddck.dwColorSpaceLowValue = m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex();
			} else {
				ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
			}
		} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
			if (pImage->m_pDIB.GetSize() > 0)	{
				//DWORD dwColor = GetColor( m_ColorImage.m_iTransColor = 
				//	pImage->m_pDIB[iDIB]->GetTransColorIndex(), pImage->m_pDIB[iDIB] );
				m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = ddcksrc.dwColorSpaceLowValue;
			} else {
				m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
			}
		}

		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
			if (hResult != DD_OK) {
				m_ColorImage.m_pSurf[0].m_pDDSurface->Restore();
				hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck);
			}
			if (hResult != DD_OK) {
				app_assert( FALSE );
				return FALSE;
			}
		}

		// blit image onto new memory
		CRect rcDest( 0, 0, iWidth, iHeight );

		int iSaveNoColorKey = pImage->m_iNoColorKey;
		pImage->m_iNoColorKey = 1; // for blit to new surface
		HRESULT hrOutline = pImage->put( m_ColorImage.m_pSurf[0].m_pDDSurface,
			CPoint3D(pImage->hotx,pImage->hoty,-pImage->hotz), rcDest, rcSrc, 
			0, m_ColorImage.m_iSysMem );
		//TRACE1("putting orig surface on outline surface %d\n", hrOutline );
		pImage->m_iNoColorKey = iSaveNoColorKey;
	}

	if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
	} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
		DDSURFACEDESC ddsdDesc2;
		ddsdDesc2.dwSize = sizeof(DDSURFACEDESC);
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc2, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		WORD *pPixelsTemp = (WORD *) ddsdDesc2.lpSurface;
		int iLineSize2 = ddsdDesc2.lPitch >> 1;

		// allocate memory
		WORD *pSave2 = new WORD [ iWidth * iHeight ];

		// copy to temp memory
		WORD *pPixelLine = pPixelsTemp;
		WORD *pSaveLine = pSave2;
		for (int i=0; i<iHeight; i++) {
			::CopyMemory( pSaveLine, pPixelLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pSave2, pPixelsTemp, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;

		RGBQUAD rgb;
		int iSize = iWidth * iHeight;
		WORD *pWhich = pSave2;
		for (i=0; i<iSize; i++) {
			WORD &b = *pWhich;
			if (b!=(WORD)dwBackground) {
				// this is an opaque bit, so try recoloring it
				GetRGB( rgb, b );
				int iRed = rgb.rgbRed;
				int iGreen = rgb.rgbGreen;
				int iBlue = rgb.rgbBlue;

				iRed = ( iRed * iDarken ) >> 7;
				iGreen = ( iGreen * iDarken ) >> 7;
				iBlue = ( iBlue * iDarken ) >> 7;
				WORD wAlterColor = (iRed << rgb16.Position.rgbRed)|
					   (iGreen << rgb16.Position.rgbGreen)|
					   (iBlue << rgb16.Position.rgbBlue);

				if (wAlterColor == (WORD) dwBackground) wAlterColor += 1;
				b = wAlterColor;
			} 
			pWhich++;
		}

		// lock image
		DDSURFACEDESC ddsdDesc3;
		::ZeroMemory(&ddsdDesc3, sizeof(ddsdDesc3));
		ddsdDesc3.dwSize = sizeof(DDSURFACEDESC);
		ddsdDesc3.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
#ifdef DXDEBUG
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
#else
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
#endif
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc3, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		pPixelsTemp = (WORD *) ddsdDesc3.lpSurface;
		iLineSize2 = ddsdDesc3.lPitch >> 1;
		// copy to temp memory
		pPixelLine = pPixelsTemp;
		pSaveLine = pSave2;
		for (i=0; i<iHeight; i++) {
			::CopyMemory( pPixelLine, pSaveLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pPixelsTemp, pSave2, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;
		// delete allocated memory.. should do this for the return FALSES above too
		delete [] pSave2;
	
	} else {
		// other bit counts
	}

	CRect rcSrcOutline( 0, 0, rcSrc.Width(), rcSrc.Height() );
	m_ColorImage.width = pImage->width;
	m_ColorImage.height = pImage->height;
	m_ColorImage.hotx = pImage->hotx;
	m_ColorImage.hoty = pImage->hoty;
	m_ColorImage.hotz = pImage->hotz;

	return &m_ColorImage;
}

Image *PlayerImages::InvisImage( Image *pImage, int iWhichX, int iWhichY ) {

	CRect rcSrc(iWhichX*pImage->width, iWhichY*pImage->height, 
		(iWhichX+1)*pImage->width, (iWhichY+1)*pImage->height );
	int iWidth = rcSrc.Width();
	int iHeight = rcSrc.Height();
	app_assert( iWidth <= 320 );
	app_assert( iHeight <= 300 );
	//TRACE3("SystemMem %d %d %d\n", m_ColorImage.m_iSysMem, m_iSysMem, iSysMem );

	if (pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->IsLost() == DDERR_SURFACELOST) {
		pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->Restore();
		pImage->DirectDrawInit();
	} 

	DDSURFACEDESC ddsdDesc;
	ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
	ddsdDesc.dwFlags = DDSD_PIXELFORMAT;
	if (m_ColorImage.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
		m_ColorImage.m_pSurf[ 0 ].m_pDDSurface->Restore();
		if (m_ColorImage.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
			app_assert( FALSE );
			return FALSE;
		}
	}

	DWORD dwBackground;
	DDCOLORKEY ddck;
	int &iDIB = pImage->m_pSurf[ pImage->m_iWhichSurf ].m_iWhichDIB;
	if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
		if (pImage->m_pDIB.GetSize() > 0)	{
			dwBackground = ddck.dwColorSpaceHighValue = 
				ddck.dwColorSpaceLowValue = m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex();
		} else {
			ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
		}
	} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
		if (pImage->m_pDIB.GetSize() > 0)	{
			DWORD dwColor = GetColor( m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex(), 
				pImage->m_pDIB[iDIB] );
			m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = dwColor;
		} else {
			m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
		}
	}

	HRESULT hResult;
	if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
		if (hResult != DD_OK) {
			m_ColorImage.m_pSurf[0].m_pDDSurface->Restore();
			hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck);
		}
		if (hResult != DD_OK) {
			app_assert( FALSE );
			return FALSE;
		}
	}

	// blit image onto new memory
	CRect rcDest( 0, 0, iWidth, iHeight );

	int iSaveNoColorKey = pImage->m_iNoColorKey;
	pImage->m_iNoColorKey = 1; // for blit to new surface
	HRESULT hrOutline = pImage->put( m_ColorImage.m_pSurf[0].m_pDDSurface,
		CPoint3D(pImage->hotx,pImage->hoty,-pImage->hotz), rcDest, rcSrc, 
		0, m_ColorImage.m_iSysMem );
	//TRACE1("putting orig surface on outline surface %d\n", hrOutline );
	pImage->m_iNoColorKey = iSaveNoColorKey;

	if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
	} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
		DDSURFACEDESC ddsdDesc2;
		ddsdDesc2.dwSize = sizeof(DDSURFACEDESC);
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc2, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		WORD *pPixelsTemp = (WORD *) ddsdDesc2.lpSurface;
		int iLineSize2 = ddsdDesc2.lPitch >> 1;

		// allocate memory
		WORD *pSave2 = new WORD [ iWidth * iHeight ];

		// copy to temp memory
		WORD *pPixelLine = pPixelsTemp;
		WORD *pSaveLine = pSave2;
		for (int i=0; i<iHeight; i++) {
			::CopyMemory( pSaveLine, pPixelLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pSave2, pPixelsTemp, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;

		/*
		// go thru and draw outline
		WORD wColor = (WORD) GetColor( CWHITE );
		if (wColor == dwBackground) wColor += 1;
		for (i=0; i<iWidth; i++) {
			for (int j=0; j<iHeight; j++) {
				WORD b = pSave2[i+j*iWidth];
				if (b!=(WORD)dwBackground && b!=wColor) {
					// this is an opaque bit, so try setting those around it
					for (int i2=i-1; i2<i+2; i2++) {
						int iDel=(i2<=i) ? i2-i+1 : i-i2+1;
						if (i2 < 0 || i2 >= iWidth) continue;
						for (int j2=j-iDel; j2<j+iDel+1; j2++) {
							if (j2 < 0 || j2 >= iHeight) continue;
							WORD b2 = pSave2[i2+j2*iWidth];
 							if (b2 == (WORD) dwBackground) b2 = wColor;
							pSave2[i2 + j2*iWidth] = b2;
						}
					}
				} 
			}
		}
		*/

		for (i=0; i<iWidth; i++) {
			for (int j=0; j<iHeight; j++) {
				WORD &b = pSave2[i+j*iWidth];
				if (b!=(WORD)dwBackground && (i+j)%2) {
					b = (WORD) dwBackground;
				} 
			}
		}

		// lock image
		DDSURFACEDESC ddsdDesc3;
		::ZeroMemory(&ddsdDesc3, sizeof(ddsdDesc3));
		ddsdDesc3.dwSize = sizeof(DDSURFACEDESC);
		ddsdDesc3.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
#ifdef DXDEBUG
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
#else
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
#endif
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc3, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		pPixelsTemp = (WORD *) ddsdDesc3.lpSurface;
		iLineSize2 = ddsdDesc3.lPitch >> 1;
		// copy to temp memory
		pPixelLine = pPixelsTemp;
		pSaveLine = pSave2;
		for (i=0; i<iHeight; i++) {
			::CopyMemory( pPixelLine, pSaveLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pPixelsTemp, pSave2, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;
		// delete allocated memory.. should do this for the return FALSES above too
		delete [] pSave2;
	
	} else {
		// other bit counts
	}

	CRect rcSrcOutline( 0, 0, rcSrc.Width(), rcSrc.Height() );
	m_ColorImage.width = pImage->width;
	m_ColorImage.height = pImage->height;
	m_ColorImage.hotx = pImage->hotx;
	m_ColorImage.hoty = pImage->hoty;
	m_ColorImage.hotz = pImage->hotz;

	return &m_ColorImage;
}

Image *PlayerImages::FreezeImage( Image *pImage, int iStoned  ) {

	CRect rcSrc(0, 0, pImage->width, pImage->height );
	int iWidth = rcSrc.Width();
	int iHeight = rcSrc.Height();
	app_assert( iWidth <= 320 );
	app_assert( iHeight <= 300 );
	//TRACE3("SystemMem %d %d %d\n", m_ColorImage.m_iSysMem, m_iSysMem, iSysMem );

	if (pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->IsLost() == DDERR_SURFACELOST) {
		pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->Restore();
		pImage->DirectDrawInit();
	} 

	DDSURFACEDESC ddsdDesc;
	ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
	ddsdDesc.dwFlags = DDSD_PIXELFORMAT;
	if (m_ColorImage.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
		m_ColorImage.m_pSurf[ 0 ].m_pDDSurface->Restore();
		if (m_ColorImage.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
			app_assert( FALSE );
			return FALSE;
		}
	}

	DWORD dwBackground;
	DDCOLORKEY ddck;
	int &iDIB = pImage->m_pSurf[ pImage->m_iWhichSurf ].m_iWhichDIB;
	if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
		if (pImage->m_pDIB.GetSize() > 0)	{
			dwBackground = ddck.dwColorSpaceHighValue = 
				ddck.dwColorSpaceLowValue = m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex();
		} else {
			ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
		}
	} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
		if (pImage->m_pDIB.GetSize() > 0)	{
			DWORD dwColor = GetColor( m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex(), 
				pImage->m_pDIB[iDIB] );
			m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = dwColor;
		} else {
			if (pImage == &m_ColorImage) 
				dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = m_ColorImage.m_dwBackgroundColor;
			else
				m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
		}
	}

	HRESULT hResult;
	if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
		if (hResult != DD_OK) {
			m_ColorImage.m_pSurf[0].m_pDDSurface->Restore();
			hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck);
		}
		if (hResult != DD_OK) {
			app_assert( FALSE );
			return FALSE;
		}
	}

	// blit image onto new memory
	CRect rcDest( 0, 0, iWidth, iHeight );

	int iSaveNoColorKey = pImage->m_iNoColorKey;
	pImage->m_iNoColorKey = 1; // for blit to new surface
	HRESULT hrOutline = pImage->put( m_ColorImage.m_pSurf[0].m_pDDSurface,
		CPoint3D(pImage->hotx,pImage->hoty,-pImage->hotz), rcDest, rcSrc, 
		0, m_ColorImage.m_iSysMem );
	//TRACE1("putting orig surface on outline surface %d\n", hrOutline );
	pImage->m_iNoColorKey = iSaveNoColorKey;

	if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
	} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
		DDSURFACEDESC ddsdDesc2;
		ddsdDesc2.dwSize = sizeof(DDSURFACEDESC);
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc2, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		WORD *pPixelsTemp = (WORD *) ddsdDesc2.lpSurface;
		int iLineSize2 = ddsdDesc2.lPitch >> 1;

		// allocate memory
		WORD *pSave2 = new WORD [ iWidth * iHeight ];

		// copy to temp memory
		WORD *pPixelLine = pPixelsTemp;
		WORD *pSaveLine = pSave2;
		for (int i=0; i<iHeight; i++) {
			::CopyMemory( pSaveLine, pPixelLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pSave2, pPixelsTemp, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;

		/*
		// go thru and draw outline
		WORD wColor = (WORD) GetColor( CWHITE );
		if (wColor == dwBackground) wColor += 1;
		for (i=0; i<iWidth; i++) {
			for (int j=0; j<iHeight; j++) {
				WORD b = pSave2[i+j*iWidth];
				if (b!=(WORD)dwBackground && b!=wColor) {
					// this is an opaque bit, so try setting those around it
					for (int i2=i-1; i2<i+2; i2++) {
						int iDel=(i2<=i) ? i2-i+1 : i-i2+1;
						if (i2 < 0 || i2 >= iWidth) continue;
						for (int j2=j-iDel; j2<j+iDel+1; j2++) {
							if (j2 < 0 || j2 >= iHeight) continue;
							WORD b2 = pSave2[i2+j2*iWidth];
 							if (b2 == (WORD) dwBackground) b2 = wColor;
							pSave2[i2 + j2*iWidth] = b2;
						}
					}
				} 
			}
		}
		*/

		//dwBackground = m_ColorImage.m_dwBackgroundColor;
		RGBQUAD rgb;
		int iSize = iWidth * iHeight;
		WORD *pWhich = pSave2;
		for (i=0; i<iSize; i++) {
			WORD &b = *pWhich;
			if (b!=(WORD)dwBackground) {
				// this is an opaque bit, so try recoloring it
				GetRGB( rgb, b );

				int iRed = rgb.rgbRed >> rgb16.Amount2.rgbRed;
				int iGreen = rgb.rgbGreen >> rgb16.Amount2.rgbGreen;
				int iBlue = rgb.rgbBlue >> rgb16.Amount2.rgbBlue;
				//if ( (iRed > (iGreen << 1) - 4 && iRed < (iGreen << 1)+4) &&
				//	 (iGreen > (iBlue << 1) - 2 && iGreen < (iBlue << 1)+2))
				//	 iFoundHair = 1;

				//if (iFoundHair) {
					//iRed += iHair.red;  if (iRed < 0) iRed = 0;
					//iGreen += iHair.green;  if (iGreen < 0) iGreen = 0;
				if (iStoned) {
					iBlue <<= 1; 
					iBlue = ddsdDesc.ddpfPixelFormat.dwBBitMask; 
					iRed <<= 1; 
					iRed = ddsdDesc.ddpfPixelFormat.dwRBitMask; 
					iGreen <<= 1; 
					iGreen = ddsdDesc.ddpfPixelFormat.dwGBitMask; 
				} else {
					iBlue = ddsdDesc.ddpfPixelFormat.dwBBitMask; 
				}
				//}
				iRed <<= rgb16.Amount2.rgbRed;
				iGreen <<= rgb16.Amount2.rgbGreen;
				iBlue <<= rgb16.Amount2.rgbBlue;
				WORD wAlterColor = (iRed << rgb16.Position.rgbRed)|
					   (iGreen << rgb16.Position.rgbGreen)|
					   (iBlue << rgb16.Position.rgbBlue);

				if (wAlterColor == (WORD) dwBackground) wAlterColor += 1;
				b = wAlterColor;
			} 
			pWhich++;
		}

		// lock image
		DDSURFACEDESC ddsdDesc3;
		::ZeroMemory(&ddsdDesc3, sizeof(ddsdDesc3));
		ddsdDesc3.dwSize = sizeof(DDSURFACEDESC);
		ddsdDesc3.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
#ifdef DXDEBUG
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
#else
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
#endif
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc3, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		pPixelsTemp = (WORD *) ddsdDesc3.lpSurface;
		iLineSize2 = ddsdDesc3.lPitch >> 1;
		// copy to temp memory
		pPixelLine = pPixelsTemp;
		pSaveLine = pSave2;
		for (i=0; i<iHeight; i++) {
			::CopyMemory( pPixelLine, pSaveLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pPixelsTemp, pSave2, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;
		// delete allocated memory.. should do this for the return FALSES above too
		delete [] pSave2;
	
	} else {
		// other bit counts
	}

	CRect rcSrcOutline( 0, 0, rcSrc.Width(), rcSrc.Height() );
	m_ColorImage.width = pImage->width;
	m_ColorImage.height = pImage->height;
	m_ColorImage.hotx = pImage->hotx;
	m_ColorImage.hoty = pImage->hoty;
	m_ColorImage.hotz = pImage->hotz;

	return &m_ColorImage;
}

Image *PlayerImages::BlurImage( Image *pImage, int iWhichX, int iWhichY ) {

	CRect rcSrc(iWhichX*pImage->width, iWhichY*pImage->height, 
		(iWhichX+1)*pImage->width, (iWhichY+1)*pImage->height );
	int iWidth = rcSrc.Width();
	int iHeight = rcSrc.Height();
	app_assert( iWidth <= 320 );
	app_assert( iHeight <= 300 );
	//TRACE3("SystemMem %d %d %d\n", m_ColorImage.m_iSysMem, m_iSysMem, iSysMem );

	if (pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->IsLost() == DDERR_SURFACELOST) {
		pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->Restore();
		pImage->DirectDrawInit();
	} 

	DDSURFACEDESC ddsdDesc;
	ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
	ddsdDesc.dwFlags = DDSD_PIXELFORMAT;
	if (m_ColorImage.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
		m_ColorImage.m_pSurf[ 0 ].m_pDDSurface->Restore();
		if (m_ColorImage.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
			app_assert( FALSE );
			return FALSE;
		}
	}

	HRESULT hResult;
	DWORD dwBackground = m_ColorImage.m_dwBackgroundColor;
	if (pImage != &m_ColorImage) {
		DDCOLORKEY ddck;
		int &iDIB = pImage->m_pSurf[ pImage->m_iWhichSurf ].m_iWhichDIB;
		if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
			if (pImage->m_pDIB.GetSize() > 0)	{
				dwBackground = ddck.dwColorSpaceHighValue = 
					ddck.dwColorSpaceLowValue = m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex();
			} else {
				ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
			}
		} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
			if (pImage->m_pDIB.GetSize() > 0)	{
				DWORD dwColor = GetColor( m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex(), 
					pImage->m_pDIB[iDIB] );
				m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = dwColor;
			} else {
				m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
			}
		}

		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
			if (hResult != DD_OK) {
				m_ColorImage.m_pSurf[0].m_pDDSurface->Restore();
				hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck);
			}
			if (hResult != DD_OK) {
				app_assert( FALSE );
				return FALSE;
			}
		}

		// blit image onto new memory
		CRect rcDest( 0, 0, iWidth, iHeight );

		int iSaveNoColorKey = pImage->m_iNoColorKey;
		pImage->m_iNoColorKey = 1; // for blit to new surface
		HRESULT hrOutline = pImage->put( m_ColorImage.m_pSurf[0].m_pDDSurface,
			CPoint3D(pImage->hotx,pImage->hoty,-pImage->hotz), rcDest, rcSrc, 
			0, m_ColorImage.m_iSysMem );
		//TRACE1("putting orig surface on outline surface %d\n", hrOutline );
		pImage->m_iNoColorKey = iSaveNoColorKey;
	}

	if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
	} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
		DDSURFACEDESC ddsdDesc2;
		ddsdDesc2.dwSize = sizeof(DDSURFACEDESC);
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc2, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		WORD *pPixelsTemp = (WORD *) ddsdDesc2.lpSurface;
		int iLineSize2 = ddsdDesc2.lPitch >> 1;

		// allocate memory
		WORD *pSave2 = new WORD [ iWidth * iHeight ];
		WORD *pSave3 = new WORD [ iWidth * iHeight ];

		// copy to temp memory
		WORD *pPixelLine = pPixelsTemp;
		WORD *pSaveLine = pSave2;
		for (int i=0; i<iHeight; i++) {
			::CopyMemory( pSaveLine, pPixelLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pSave2, pPixelsTemp, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;

		CPoint p1( ::rand() % iWidth, ::rand() % iHeight );
		CPoint p2( ::rand() % iWidth, ::rand() % iHeight );
		CPoint p3( ::rand() % iWidth, ::rand() % iHeight );
		RGBQUAD rgb;
		for (i=0; i<iWidth; i++) {
			for (int j=0; j<iHeight; j++) {
				WORD b = pSave2[i+j*iWidth];
				if (i == p1.x && j == p1.y) b = (WORD) GetColor( 5, 0, 0 );
				if (i == p2.x && j == p2.y) b = (WORD) GetColor( 0, 5, 0 );
				if (i == p3.x && j == p3.y) b = (WORD) GetColor( 0, 0, 5 );
				WORD wAlterColor = b;
				if (b!=(WORD)dwBackground) {
					int iCnt = 1;
					GetRGB( rgb, b );
					int iRed = rgb.rgbRed;
					int iGreen = rgb.rgbGreen;
					int iBlue = rgb.rgbBlue;

					WORD xm = (i > 0) ? pSave2[i-1+j*iWidth] : (WORD) dwBackground;
					if (xm != dwBackground) {
						iCnt++;
						GetRGB( rgb, xm );
						iRed += rgb.rgbRed;
						iGreen += rgb.rgbGreen;
						iBlue += rgb.rgbBlue;
					}
					WORD ym = (j > 0) ? pSave2[i+(j-1)*iWidth] : (WORD) dwBackground;
					if (ym != dwBackground) iCnt++;
					if (ym != dwBackground) {
						iCnt++;
						GetRGB( rgb, ym );
						iRed += rgb.rgbRed;
						iGreen += rgb.rgbGreen;
						iBlue += rgb.rgbBlue;
					}
					WORD xp = (i < iWidth-1) ? pSave2[i+1+j*iWidth] : (WORD) dwBackground;
					if (xp != dwBackground) iCnt++;
					if (xp != dwBackground) {
						iCnt++;
						GetRGB( rgb, xp );
						iRed += rgb.rgbRed;
						iGreen += rgb.rgbGreen;
						iBlue += rgb.rgbBlue;
					}
					WORD yp = (j < iHeight-1) ? pSave2[i+(j+1)*iWidth] : (WORD) dwBackground;
					if (yp != dwBackground) iCnt++;
					if (yp != dwBackground) {
						iCnt++;
						GetRGB( rgb, yp );
						iRed += rgb.rgbRed;
						iGreen += rgb.rgbGreen;
						iBlue += rgb.rgbBlue;
					}

					iRed /= iCnt;
					iGreen /= iCnt;
					iBlue /= iCnt;

					wAlterColor = (WORD) GetColor( iRed, iGreen, iBlue );

					if (wAlterColor == (WORD) dwBackground) wAlterColor += 1;
				} 
				pSave3[i + j*iWidth] = wAlterColor;
			}
		}

		// lock image
		DDSURFACEDESC ddsdDesc3;
		::ZeroMemory(&ddsdDesc3, sizeof(ddsdDesc3));
		ddsdDesc3.dwSize = sizeof(DDSURFACEDESC);
		ddsdDesc3.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
#ifdef DXDEBUG
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
#else
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
#endif
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc3, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		pPixelsTemp = (WORD *) ddsdDesc3.lpSurface;
		iLineSize2 = ddsdDesc3.lPitch >> 1;
		// copy to temp memory
		pPixelLine = pPixelsTemp;
		pSaveLine = pSave3;
		for (i=0; i<iHeight; i++) {
			::CopyMemory( pPixelLine, pSaveLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pPixelsTemp, pSave2, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;
		// delete allocated memory.. should do this for the return FALSES above too
		delete [] pSave2;
		delete [] pSave3;
	
	} else {
		// other bit counts
	}

	CRect rcSrcOutline( 0, 0, rcSrc.Width(), rcSrc.Height() );
	m_ColorImage.width = pImage->width;
	m_ColorImage.height = pImage->height;
	m_ColorImage.hotx = pImage->hotx;
	m_ColorImage.hoty = pImage->hoty;
	m_ColorImage.hotz = pImage->hotz;

	return &m_ColorImage;
}



Image *PlayerImages::ColorSpider( Image *pImage, int iDarken, const CRGB &iHair) {

	if (pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->IsLost() == DDERR_SURFACELOST) {
		pImage->m_pSurf[pImage->m_iWhichSurf].m_pDDSurface->Restore();
		pImage->DirectDrawInit();
	} 

	CRect rcSrc(0, 0, pImage->width, pImage->height );
	int iWidth = rcSrc.Width();
	int iHeight = rcSrc.Height();
	app_assert( iWidth <= 320 );
	app_assert( iHeight <= 300 );
	//TRACE3("SystemMem %d %d %d\n", m_ColorImage.m_iSysMem, m_iSysMem, iSysMem );

	DDSURFACEDESC ddsdDesc;
	ddsdDesc.dwSize = sizeof(DDSURFACEDESC);
	ddsdDesc.dwFlags = DDSD_PIXELFORMAT;
	if (m_ColorImage.m_pSurf[ 0 ].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
		m_ColorImage.m_pSurf[ 0 ].m_pDDSurface->Restore();
		if (m_ColorImage.m_pSurf[0].m_pDDSurface->GetSurfaceDesc ( &ddsdDesc ) != DD_OK ) {
			app_assert( FALSE );
			return FALSE;
		}
	}

	DWORD dwBackground = m_ColorImage.m_dwBackgroundColor;
	HRESULT hResult;
	if (pImage != &m_ColorImage) {
		DDCOLORKEY ddck;
		int &iDIB = pImage->m_pSurf[ pImage->m_iWhichSurf ].m_iWhichDIB;
		if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
			if (pImage->m_pDIB.GetSize() > 0)	{
				dwBackground = ddck.dwColorSpaceHighValue = 
					ddck.dwColorSpaceLowValue = m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex();
			} else {
				ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
			}
		} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
			if (pImage->m_pDIB.GetSize() > 0)	{
				if (pImage->m_pDIB[iDIB]->GetBitCount() == 24) {
					int i = 0;
				}
				DWORD dwColor = GetColor( m_ColorImage.m_iTransColor = pImage->m_pDIB[iDIB]->GetTransColorIndex(), 
					pImage->m_pDIB[iDIB] );
				m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = dwColor;
			} else {
				m_ColorImage.m_dwBackgroundColor = dwBackground = ddck.dwColorSpaceHighValue = ddck.dwColorSpaceLowValue = 0;
			}
		}

		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck)) != DD_OK) {
			if (hResult != DD_OK) {
				m_ColorImage.m_pSurf[0].m_pDDSurface->Restore();
				hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->SetColorKey(DDCKEY_SRCBLT, &ddck);
			}
			if (hResult != DD_OK) {
				app_assert( FALSE );
				return FALSE;
			}
		}

		// blit image onto new memory
		CRect rcDest( 0, 0, iWidth, iHeight );

		int iSaveNoColorKey = pImage->m_iNoColorKey;
		pImage->m_iNoColorKey = 1; // for blit to new surface
		HRESULT hrOutline = pImage->put( m_ColorImage.m_pSurf[0].m_pDDSurface,
			CPoint3D(pImage->hotx,pImage->hoty,-pImage->hotz), rcDest, rcSrc, 
			0, m_ColorImage.m_iSysMem );
		//TRACE1("putting orig surface on outline surface %d\n", hrOutline );
		pImage->m_iNoColorKey = iSaveNoColorKey;
	}

	if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 8) {
	} else if (ddsdDesc.ddpfPixelFormat.dwRGBBitCount == 16) {
		DDSURFACEDESC ddsdDesc2;
		ddsdDesc2.dwSize = sizeof(DDSURFACEDESC);
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc2, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		WORD *pPixelsTemp = (WORD *) ddsdDesc2.lpSurface;
		int iLineSize2 = ddsdDesc2.lPitch >> 1;

		// allocate memory
		WORD *pSave2 = new WORD [ iWidth * iHeight ];

		// copy to temp memory
		WORD *pPixelLine = pPixelsTemp;
		WORD *pSaveLine = pSave2;
		for (int i=0; i<iHeight; i++) {
			::CopyMemory( pSaveLine, pPixelLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pSave2, pPixelsTemp, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;

		RGBQUAD rgb;
		int iSize = iWidth * iHeight;
		WORD *pWhich = pSave2;
		for (i=0; i<iSize; i++) {
			WORD &b = *pWhich;
			if (b!=(WORD)dwBackground) {
				// this is an opaque bit, so try recoloring it
				GetRGB( rgb, b );
				int iFoundHair = 0;

				int iRed = rgb.rgbRed >> rgb16.Amount2.rgbRed;
				int iGreen = rgb.rgbGreen >> rgb16.Amount2.rgbGreen;
				int iBlue = rgb.rgbBlue >> rgb16.Amount2.rgbBlue;
				//if ( (iRed > (iGreen << 1) - 4 && iRed < (iGreen << 1)+4) &&
				//	 (iGreen > (iBlue << 1) - 2 && iGreen < (iBlue << 1)+2))
				//	 iFoundHair = 1;

				//if (iFoundHair) {
					iRed += iHair.red;  if (iRed < 0) iRed = 0;
					iGreen += iHair.green;  if (iGreen < 0) iGreen = 0;
					iBlue += iHair.blue;  if (iBlue < 0) iBlue = 0;
				//}
				iRed = ( iRed * iDarken ) >> 7;  iRed <<= rgb16.Amount2.rgbRed;
				iGreen = ( iGreen * iDarken ) >> 7;  iGreen <<= rgb16.Amount2.rgbGreen;
				iBlue = ( iBlue * iDarken ) >> 7;  iBlue <<= rgb16.Amount2.rgbBlue;
				WORD wAlterColor = (iRed << rgb16.Position.rgbRed)|
					   (iGreen << rgb16.Position.rgbGreen)|
					   (iBlue << rgb16.Position.rgbBlue);

				if (wAlterColor == (WORD) dwBackground) wAlterColor += 1;
				b = wAlterColor;
			}
			pWhich++;
		}

		// lock image
		DDSURFACEDESC ddsdDesc3;
		::ZeroMemory(&ddsdDesc3, sizeof(ddsdDesc3));
		ddsdDesc3.dwSize = sizeof(DDSURFACEDESC);
		ddsdDesc3.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
#ifdef DXDEBUG
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
#else
		ddsdDesc3.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
#endif
		if ((hResult=m_ColorImage.m_pSurf[0].m_pDDSurface->Lock( NULL, &ddsdDesc3, DDLOCK_WAIT, NULL)) != DD_OK) 
			return FALSE;
		pPixelsTemp = (WORD *) ddsdDesc3.lpSurface;
		iLineSize2 = ddsdDesc3.lPitch >> 1;
		// copy to temp memory
		pPixelLine = pPixelsTemp;
		pSaveLine = pSave2;
		for (i=0; i<iHeight; i++) {
			::CopyMemory( pPixelLine, pSaveLine, iWidth * 2 );  // *2 b/c bytes, not WORDS
			pSaveLine += iWidth;
			pPixelLine += iLineSize2;

		}
		//::CopyMemory( pPixelsTemp, pSave2, iLineSize2 * iHeight * 2 );

		// unlock surfaces
		if ((hResult = m_ColorImage.m_pSurf[0].m_pDDSurface->Unlock(NULL)) != DD_OK) return FALSE;
		// delete allocated memory.. should do this for the return FALSES above too
		delete [] pSave2;
	
	} else {
		// other bit counts
	}

	CRect rcSrcOutline( 0, 0, rcSrc.Width(), rcSrc.Height() );
	m_ColorImage.width = pImage->width;
	m_ColorImage.height = pImage->height;
	m_ColorImage.hotx = pImage->hotx;
	m_ColorImage.hoty = pImage->hoty;
	m_ColorImage.hotz = pImage->hotz;

	return &m_ColorImage;
}

