// FSMInfoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "strstrea.h" // strstream definitions
#include "iomanip.h"  // stream manipulators
#include "FSMInfoDlg.h"
#include "FSM.h"
#include "NPC.h"

extern void TestRoboticAnts( HWND      wdw, strstream & buffer );
//extern void TestRoboticSoldiers( HWND      wdw, strstream & buffer,
				//void *fsmSave, size_t &iNin );

/////////////////////////////////////////////////////////////////////////////
// CFSMInfoDlg dialog


CFSMInfoDlg::CFSMInfoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFSMInfoDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFSMInfoDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	pSoldier = NULL;
}


void CFSMInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFSMInfoDlg)
	DDX_Control(pDX, IDC_EDIT, m_iEdit);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFSMInfoDlg, CDialog)
	//{{AFX_MSG_MAP(CFSMInfoDlg)
	ON_BN_CLICKED(IDC_START, OnStart)
	ON_BN_CLICKED(IDC_LOAD_FSM, OnLoadFsm)
	ON_BN_CLICKED(IDC_SAVE_FSM, OnSaveFsm)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFSMInfoDlg message handlers

void CFSMInfoDlg::OnStart() 
{
	const size_t strbufsz = 100000;

	char * strbuf = new char [strbufsz];

	if (strbuf == NULL)	return;

	strstream buffer(strbuf,strbufsz,ios::out);

	HCURSOR cursor = SetCursor( AfxGetApp()->LoadCursor( IDC_WAIT_CURSOR ) );

	// display buffer in edit control
	//TestRoboticAnts(GetSafeHwnd(), buffer);

	if (pSoldier == NULL) pSoldier = new Soldier();
	pSoldier->TrainRoboticSoldiers( GetSafeHwnd(), &buffer );

	// terminate buffer
	buffer << ends;

	m_iEdit.SendMessage(WM_SETTEXT,0,(LPARAM)(LPSTR)buffer.str());
	m_iEdit.SendMessage(EM_SETSEL,0,0);

	// restore cursor and set focus to edit window
	SetCursor(cursor);

	// delete stream buffer
	delete [] strbuf;
	
}

void CFSMInfoDlg::OnLoadFsm() 
{
	// try to save data
	CString ext = _T("fsm");
	CString name = CString("");
	CString szFilter = CString("Finite State Machine Files (*.fsm) | *.fsm;*.fsm ||");

	CFileDialog load_dlg(TRUE, ext, name, 
		OFN_HIDEREADONLY | OFN_LONGNAMES | OFN_PATHMUSTEXIST, 
		szFilter, NULL );
	if (load_dlg.DoModal() == IDOK) {

		CString filename = load_dlg.GetFileName();

		CFile desc_file;
		TRY
		{
			desc_file.Open( filename, CFile::modeRead );
		}
		CATCH( CFileException, e )
		{
			#ifdef _DEBUG
				afxDump << "File could not be opened " << e->m_cause << "\n";
			#endif
		}
		END_CATCH
		CArchive ar( &desc_file, CArchive::load );

		if (pSoldier != NULL) delete pSoldier;
		// cast data
		ar >> pSoldier;
		ar.Close();
		desc_file.Close();
	}

}

void CFSMInfoDlg::OnSaveFsm() 
{
	// try to save data
	CString ext = _T("fsm");
	CString name = CString("");
	CString szFilter = CString("Finite State Machine Files (*.fsm) | *.fsm;*.fsm ||");

	CFileDialog save_dlg(FALSE, ext, name, 
		OFN_HIDEREADONLY | OFN_LONGNAMES | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST, 
		szFilter, NULL );
	if (save_dlg.DoModal() == IDOK) {

		CString filename = save_dlg.GetFileName();

		CFile desc_file;
		TRY
		{
			desc_file.Open( filename, CFile::modeCreate | CFile::modeWrite );
		}
		CATCH( CFileException, e )
		{
			#ifdef _DEBUG
				afxDump << "File could not be opened " << e->m_cause << "\n";
			#endif
		}
		END_CATCH
		CArchive ar( &desc_file, CArchive::store );

		// cast data
		ar << pSoldier;
		ar.Close();
		desc_file.Close();
	}

	
}

BOOL CFSMInfoDlg::DestroyWindow() 
{
	if (pSoldier != NULL) delete pSoldier;
	
	return CDialog::DestroyWindow();
}
