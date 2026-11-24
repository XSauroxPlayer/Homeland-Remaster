// SpriteTest.h: interface for the SpriteTest class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SPRITETEST_H__868556C1_AF22_11D2_AFD2_D46009C10000__INCLUDED_)
#define AFX_SPRITETEST_H__868556C1_AF22_11D2_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "Object.h"

class SpriteTest : public Object  
{
	DECLARE_SERIAL( SpriteTest )
public:
	SpriteTest();
	virtual ~SpriteTest();
	virtual void Serialize( CArchive &ar );
	virtual int Properties();
	CString m_szFileName;
private:
	Image m_DDImage;
};

#endif // !defined(AFX_SPRITETEST_H__868556C1_AF22_11D2_AFD2_D46009C10000__INCLUDED_)
