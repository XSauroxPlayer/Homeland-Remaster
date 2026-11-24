// SpriteInfo.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "SpriteInfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSpriteInfo dialog


CSpriteInfo::CSpriteInfo(CWnd* pParent /*=NULL*/)
	: CDialog(CSpriteInfo::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSpriteInfo)
	m_iCellsWide = 0;
	m_szFileName = _T("");
	//}}AFX_DATA_INIT
	m_szFullPath = _T("");
}


void CSpriteInfo::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSpriteInfo)
	DDX_Text(pDX, IDC_CELLS_WIDE, m_iCellsWide);
	DDX_Text(pDX, IDC_FILENAME, m_szFileName);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSpriteInfo, CDialog)
	//{{AFX_MSG_MAP(CSpriteInfo)
	ON_BN_CLICKED(IDC_LOAD_FILE, OnLoadFile)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSpriteInfo message handlers

void CSpriteInfo::OnLoadFile() 
{
	CString ext = _T("bmp");
	CString szFilter = CString("Bitmap Files (*.bmp) | *.bmp;*.bmp ||");

	CFileDialog load_dlg(TRUE, ext, m_szFileName, 
			OFN_HIDEREADONLY | OFN_LONGNAMES | OFN_PATHMUSTEXIST, 
			szFilter, NULL );
	if (load_dlg.DoModal() == IDOK) {

		// get land info
		m_szFileName = load_dlg.GetFileName();
		m_szFullPath = load_dlg.GetPathName();
		UpdateData( FALSE );
	} 
}
