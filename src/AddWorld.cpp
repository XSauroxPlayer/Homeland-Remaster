// AddWorld.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "AddWorld.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAddWorld dialog


CAddWorld::CAddWorld(CWnd* pParent /*=NULL*/)
	: CDialog(CAddWorld::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAddWorld)
	m_XSize = 0;
	m_YSize = 0;
	m_WorldName = _T("");
	//}}AFX_DATA_INIT
}


void CAddWorld::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAddWorld)
	DDX_Text(pDX, IDC_XSize, m_XSize);
	DDX_Text(pDX, IDC_YSIZE, m_YSize);
	DDX_Text(pDX, IDC_WORLDNAME, m_WorldName);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAddWorld, CDialog)
	//{{AFX_MSG_MAP(CAddWorld)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAddWorld message handlers

