// DDialog.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "DDialog.h"
#include "DMouse.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDDialog

static UINT uMessageAutoPlay;
CDDialog::CDDialog(): m_pMouse( NULL )
{
	m_pMouse = ((CHomelandApp *) AfxGetApp())->m_pMouse;
	TRACE("CDDialog ->SyncAcquire()\n");
	m_pMouse->SyncAcquire();
	//m_pMouse->Release();
	uMessageAutoPlay = RegisterWindowMessage("QueryCancelAutoPlay");
}

int CDDialog::DoModal() {
	/*
	if (!m_pMouse->DIInit( AfxGetApp()->m_hInstance, m_hWnd )) {
		AfxMessageBox( "Error Initiating DirectInput");
		return FALSE;
	}
	PostMessage( WM_ACTIVATE, WA_ACTIVE, 0 );
	m_pMouse->Release();
	*/

	return TRUE;
}

CDDialog::~CDDialog()
{
	/*
	if (m_pMouse!= NULL) {
		m_pMouse->Release();

		if (!m_pMouse->DIInit( AfxGetApp()->m_hInstance, hwnd_prev )) {
			AfxMessageBox( "Error Initiating DirectInput");
			app_assert( FALSE );
		}
		PostMessage( WM_ACTIVATE, WA_ACTIVE, 0 );
	}
	*/
}


BEGIN_MESSAGE_MAP(CDDialog, CWnd)
	//{{AFX_MSG_MAP(CDDialog)
	ON_WM_ACTIVATE()
	ON_WM_SYSCOMMAND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CDDialog message handlers

BOOL CDDialog::PreTranslateMessage(MSG* pMsg) 
{
	if (m_pMouse != NULL && m_pMouse->m_bActive) {
		m_pMouse->OnMouseInput();
	}

	if (pMsg != NULL && pMsg->message == uMessageAutoPlay) {
		// return 1 to cancel AutoPlay
		// return 0 to allow AutoPlay
		return 1L;
	}
	
	return CWnd::PreTranslateMessage(pMsg);
}

LRESULT CDDialog::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if (m_pMouse != NULL && m_pMouse->m_bActive) {
		m_pMouse->OnMouseInput();
	}
	
	if (message == uMessageAutoPlay) {
		// return 1 to cancel AutoPlay
		// return 0 to allow AutoPlay
		return 1L;
	}
	return CWnd::DefWindowProc(message, wParam, lParam);
}

void CDDialog::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized) 
{
	CWnd::OnActivate(nState, pWndOther, bMinimized);
	
	if (m_pMouse) {
		m_pMouse->m_bActive = nState == WA_ACTIVE || nState == WA_CLICKACTIVE;
		TRACE("CDDialog::OnActivate ->SyncAcquire()\n");
		m_pMouse->SyncAcquire();
	}
}

void CDDialog::OnSysCommand(UINT nID, LPARAM lParam) 
{
	UINT nModID = nID & 0xFFF0;
    switch (nModID) {
    //  Eat the screen-saver notification.
    case SC_SCREENSAVE:
		nModID = nModID;
    //case SC_KEYMENU:
    //case SC_MOUSEMENU:
    case SC_MONITORPOWER:		
		return;
        break;
    default:
        break;
    }

	CWnd::OnSysCommand(nID, lParam);
}
