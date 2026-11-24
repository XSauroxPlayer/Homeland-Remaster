#ifndef _PLAYER_IMAGES_H_
#define _PLAYER_IMAGES_H_

#include "Bitmap.h"
#include "RGB.h"

class Player;
class Human;

class PlayerImages {
public:
	enum { MOVE, MOVEBOW, RUN, STOP, FIGIT, ATTACK1, ATTACK2, ATTACK3, ATTACK4, ATTACK5, 
		WOUNDED, CAST, DEAD, TOT_IMAGES };
	Image m_Image[TOT_IMAGES];
	int m_iNumActions[TOT_IMAGES];
	int m_iNumDir[TOT_IMAGES];
	int m_iSeqTime[TOT_IMAGES];
	int m_iPointer[TOT_IMAGES];
	int m_iFigitPause;
	int m_iBaseSpeed;
	double m_dRunFactor;
	PlayerImages();
	~PlayerImages();
	int ClearImages();
	int LoadImages( const CString &szNode, CString &szLine );
	int GetInt( CString &szLine, int &iNum );
	int GetDouble( CString &szLine, double &dNum );
	enum { NOSUBDIR, SUBDIR };
	int GetBMPFileName( CString &szLine, CString &szFileName, int iSubDir = NOSUBDIR);
	int GetSubDir( int iIter, CString &szFileName );
	int IsLoaded( const CString &szNode );
	int GetHotPoint( CString &szLine, CPoint &pt );
	void SetNumDir( const int &iNumDir, const int &iAction ) { m_iNumDir[ iAction ] = iNumDir; }
	BOOL SetImageAction( Player *pPlayer, int iWhichAction, 
		const unsigned long &true_time, const unsigned long &dt );
	const int & GetNumDir( const int &iAction ) { return m_iNumDir[ iAction ]; }
	Image *GetImage( const int &iMovementType, const int &iDirection, int &iImageNum );
	int IsRecolorable() { return m_iRecolorable; }
	void SetRecolorable( const int &iRec ) { m_iRecolorable = iRec; }
	Image *ColorImage( Image *pImage, int iDarken, 
		const CRGB &iShirt, const CRGB &iPants, const CRGB &iHair);
	Image *ColorRat( Image *pImage, int iDarken, const CRGB &iHair);
	static Image *DarkenImage( Image *pImage, int iDarken, int iWhichX, int iWhichY );
	static Image *BlurImage( Image *pImage, int iWhichX, int iWhichY );
	static Image *ColorSpider( Image *pImage, int iDarken, const CRGB &iHair );
	static Image *InvisImage( Image *pImage, int iWhichX, int iWhichY );
	static Image *FreezeImage( Image *pImage, int iStoned );
	static Image m_ColorImage;
	static int m_iCnt;
	static CString m_szFileName;
	CString m_szNode;
	int m_iLoaded;
private:
	int m_iRecolorable;
};

#endif