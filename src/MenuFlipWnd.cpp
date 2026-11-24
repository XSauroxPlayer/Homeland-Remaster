// MenuFlipWnd.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "MenuFlipWnd.h"
#include "Globals.h"
#include "MainFrm.h"
#include "DMouse.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMenuFlipWnd
Image CMenuFlipWnd::m_DDImage[26];

CMenuFlipWnd::CMenuFlipWnd( CWnd *pParent )
{
	m_iMode = 0;

	m_DDImage[0]++;
	if (m_DDImage[0].m_iNumInUse == 1) {
		//if (!m_DDImage.Set( 64, 80, 32, 70, IDB_PINE, 2, 1) ) return 0;
		for (int i=0; i<26; i++) {
			m_DDImage[i].UseSystemMemory();
			//m_DDImage[i].m_iNoColorKey = 1; 
			switch( i ) {
			case 0:
				m_DDImage[i].m_iNoColorKey = 1;
				m_DDImage[i].Set( 640, 480, 0, 0, IDB_BACKGROUND_MENU_CLEAR, 1, 1 );
				break;
			case 1:
				m_DDImage[i].Set( 334, 424, 0, 0, IDB_MENU1, 1, 1 );
				break;
			case 2:
				m_DDImage[i].Set( 321, 444, 0, 0, IDB_MENU2, 1, 1 );
				break;
			case 3:
				m_DDImage[i].Set( 274, 467, 0, 0, IDB_MENU3, 1, 1 );
				break;
			case 4:
				m_DDImage[i].Set( 197, 480, 0, 0, IDB_MENU4, 1, 1 );
				break;
			case 5:
				m_DDImage[i].Set( 108, 480, 0, 0, IDB_MENU5, 1, 1 );
				break;
			case 6:
				m_DDImage[i].Set( 80, 480, 0, 0, IDB_MENU6, 1, 1 );
				break;
			case 7:
				m_DDImage[i].Set( 172, 480, 0, 0, IDB_MENU7, 1, 1 );
				break;
			case 8:
				m_DDImage[i].Set( 257, 470, 0, 0, IDB_MENU8, 1, 1 );
				break;
			case 9:
				m_DDImage[i].Set( 314, 446, 0, 0, IDB_MENU9, 1, 1 );
				break;
			case 10:
				m_DDImage[i].Set( 334, 423, 0, 0, IDB_MENU10, 1, 1 );
				break;
			default:
				break;
			}
			if (i<11) m_DDImage[i].DirectDrawInit();
		}
	}

	m_iCount = 0;
	// create window
	/*
	CString szClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_OWNDC); 
	if(!CreateEx(NULL,
		szClassName,
		NULL,
		WS_CHILD,
		0, //16
		0, //16
		640,
		480,
		pParent->m_hWnd,0)) return;

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	pMainFrame->m_pDialogWnd = this;
	*/
}

CMenuFlipWnd::~CMenuFlipWnd()
{
	m_DDImage[0]--;
}

UINT MenuThreadProc( LPVOID pParam ) {
	CMenuFlipWnd *pFlipWnd = (CMenuFlipWnd *) pParam;

	// Construct lists of items - must be after DirectDraw 'cause I use pointers to
	// the images in the lists
	if (pFlipWnd->m_iMode == 0) {
		pFlipWnd->m_iCount=1;
		for (int i=1; i<11; i++) {
			Sleep( 80 );
			pFlipWnd->OnPaint();
			pFlipWnd->m_iCount++;
		}
	} else if (pFlipWnd->m_iMode == 1) {
		pFlipWnd->m_iCount=10;
		for (int i=10; i>0; i--) {
			Sleep( 80 );
			pFlipWnd->OnPaint();
			pFlipWnd->m_iCount--;
		}
	}

	return 0; // thread completed sucessfully
}

int CMenuFlipWnd::DoModal() {
	CDDialog::DoModal();

	m_iCount = 1;
	// start a thread for image creation
	CWinThread *pThread = AfxBeginThread( MenuThreadProc, this, 
		THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED );
	pThread->m_bAutoDelete = FALSE;
	pThread->m_pMainWnd = AfxGetMainWnd();
	pThread->SetThreadPriority( THREAD_PRIORITY_BELOW_NORMAL );
	pThread->ResumeThread();

	pThread->SetThreadPriority( THREAD_PRIORITY_HIGHEST );

	// now catch up the thread
	DWORD dwExitCode = STILL_ACTIVE;
	while (dwExitCode == STILL_ACTIVE) {
		::GetExitCodeThread( pThread->m_hThread, &dwExitCode);
	}

	delete pThread;

	return 1;
}

BEGIN_MESSAGE_MAP(CMenuFlipWnd, CDDialog)
	//{{AFX_MSG_MAP(CMenuFlipWnd)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CMenuFlipWnd message handlers

void CMenuFlipWnd::OnPaint() {

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	int iFlip = (pMainFrame->screen_mode == EXCLUSIVE) ? 1 : 0;
	int iY = 240, iX = 320;

	int &iWidth = m_DDImage[m_iCount].width;
	int &iHeight = m_DDImage[m_iCount].height;
	iX -= iWidth / 2;
	iY -= iHeight / 2;


	CRect rcThis( 0, 0, 640, 480 );
	CRect rcDest( 0, 0, 640, 480 );
	CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
	m_DDImage[0].put( GetPrimaryDDSurface( -iFlip ), ptDest, rcDest,
		rcThis, 0, 0 );

	rcThis = CRect( 0, 0, iWidth, iHeight );
	rcDest = CRect( iX, iY, iX + iWidth, iY + iHeight );

	ptDest = CPoint3D( rcDest.left, rcDest.top, 0 );
	m_DDImage[m_iCount].put( GetPrimaryDDSurface( -iFlip ), ptDest, rcDest,
		rcThis, 0, 0 );

	GetMouse()->DrawFlipped();
	if (iFlip) {
		while(1) 
		{ 
			HRESULT hresult = pMainFrame->m_pDDSPrimaryFlip->Flip(NULL, 0); 
			if (hresult == DDERR_SURFACELOST) 
			{ 
				hresult = pMainFrame->m_pDDSPrimary->Restore(); 
				if(hresult != DD_OK) 
				{ 
					break; 
				} 
			} 
			if (hresult != DDERR_WASSTILLDRAWING) 
			{ 
				break; 
			}
 		}
		pMainFrame->m_iFlip = !(pMainFrame->m_iFlip);
	}

	//GetMouse()->DrawAfterFlipped();

}

