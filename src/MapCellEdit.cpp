// MapCellEdit.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "MapCellEdit.h"
#include "Object.h"
#include "MapCell.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMapCellEdit dialog


CMapCellEdit::CMapCellEdit(MapCellTerrain *im, CWnd* pParent /*=NULL*/)
	: CDialog(CMapCellEdit::IDD, pParent)
{
	images = im;
	//{{AFX_DATA_INIT(CMapCellEdit)
	m_Supercell = 0;
	m_XPos = 0;
	m_YPos = 0;
	//}}AFX_DATA_INIT
}


void CMapCellEdit::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMapCellEdit)
	DDX_Control(pDX, IDC_IMAGE_TYPE, m_ImageType);
	DDX_Text(pDX, IDC_SUPERCELL, m_Supercell);
	DDX_Text(pDX, IDC_XPOS, m_XPos);
	DDX_Text(pDX, IDC_YPOS, m_YPos);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMapCellEdit, CDialog)
	//{{AFX_MSG_MAP(CMapCellEdit)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMapCellEdit message handlers

BOOL CMapCellEdit::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// add list to ListBox
	for (int i=0; i<11; i++) {
		int which = m_ImageType.AddString( images[i].name );
	}
	m_ImageType.SetCurSel( m_itype );
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CMapCellEdit::OnOK() 
{
	m_itype = m_ImageType.GetCurSel();
	
	CDialog::OnOK();
}
