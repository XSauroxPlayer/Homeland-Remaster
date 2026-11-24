// PlayerMoves.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "PlayerMoves.h"
#include "PointDialog.h"
#include "Player.h"
#include "PlayerMove.h"
#include "MainFrm.h"
#include "Map.h"
#include "AStar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPlayerMoves dialog


CPlayerMoves::CPlayerMoves(Player *pPlayer, CWnd* pParent /*=NULL*/)
	: CDialog(CPlayerMoves::IDD, pParent)
{
	//{{AFX_DATA_INIT(CPlayerMoves)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_pPlayer = pPlayer;
}


void CPlayerMoves::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPlayerMoves)
	DDX_Control(pDX, IDC_AVAILABLE_MOVES, m_MoveList);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPlayerMoves, CDialog)
	//{{AFX_MSG_MAP(CPlayerMoves)
	ON_BN_CLICKED(IDC_NEW_MOVE, OnNewMove)
	ON_BN_CLICKED(IDC_DELETE_MOVE, OnDeleteMove)
	ON_LBN_DBLCLK(IDC_AVAILABLE_MOVES, OnDblclkAvailableMoves)
	ON_BN_CLICKED(IDC_RANDOM, OnRandom)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPlayerMoves message handlers

BOOL CPlayerMoves::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	CObList &MovesList = m_pPlayer->m_MovesList;

	POSITION POS = MovesList.GetHeadPosition();
	while (POS != NULL) {
		PlayerMove *pMove = (PlayerMove *) MovesList.GetNext( POS );
		CString szMove = pMove->GetDesc();
		int which = m_MoveList.AddString( szMove );
		m_MoveList.SetItemDataPtr( which, pMove );
	}
	
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CPlayerMoves::OnNewMove() 
{
	CPointDialog dlg;
	int iX = 0, iY = 0;
	dlg.m_iX = iX, dlg.m_iY = iY;

	if (dlg.DoModal()==IDOK) {
		iX = dlg.m_iX;
		iY = dlg.m_iY;
	}

	PlayerMoveTo *pMove = new PlayerMoveTo( iX, iY );

	// add it to mainframe list
	m_pPlayer->m_MovesList.AddHead( pMove );

	// add it to screen list
	CString szMove;
	szMove.Format( "Move to:  %d, %d", pMove->x, pMove->y );
	int which = m_MoveList.AddString( szMove );
	m_MoveList.SetItemDataPtr( which, pMove );
}

void CPlayerMoves::OnDeleteMove() 
{
	int iWhich = m_MoveList.GetCurSel();
	if (iWhich != LB_ERR) {
		PlayerMoveTo *pMove = (PlayerMoveTo *) m_MoveList.GetItemData( iWhich );

		// remove key from listbox list
		m_MoveList.DeleteString( iWhich );

		// remove key from pMainFrame list
		CObList &MoveList = m_pPlayer->m_MovesList;
		POSITION POS = MoveList.Find( pMove );
		if (POS != NULL) MoveList.RemoveAt( POS );

		delete pMove;
	}
}

void CPlayerMoves::OnDblclkAvailableMoves() 
{
	int iWhich = m_MoveList.GetCurSel();
	if (iWhich != LB_ERR) {
		PlayerMoveTo *pMove = (PlayerMoveTo *) m_MoveList.GetItemData( iWhich );
		CPointDialog dlg;
		dlg.m_iX = pMove->x;
		dlg.m_iY = pMove->y;

		if (dlg.DoModal() == IDOK) {
			pMove->x = dlg.m_iX;
			pMove->y = dlg.m_iY;

			// remove key from listbox list
			m_MoveList.DeleteString( iWhich );

			// add it to screen list
			CString szMove;
			szMove.Format( "Move to:  %d, %d", pMove->x, pMove->y );
			int which = m_MoveList.AddString( szMove );
			m_MoveList.SetItemDataPtr( which, pMove );

		}
	}
}


void CPlayerMoves::OnRandom() 
{
	// first get current position
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();

	CPoint ptCell = pMainFrame->map_master->SetCell( m_pPlayer->pos );

	// add it to mainframe list
	PlayerMoveTo *pMove0 = new PlayerMoveTo( ptCell.x, ptCell.y );
	m_pPlayer->m_MovesList.AddHead( pMove0 );

	// add it to screen list
	CString szMove;
	szMove.Format( "Move to:  %d, %d", pMove0->x, pMove0->y );
	int which = m_MoveList.AddString( szMove );
	m_MoveList.SetItemDataPtr( which, pMove0 );

	// pick a number of points to add
	int iRand = 2 + ::rand() % 3, iCnt1 = 0, iCnt2 = 0;
	while (iCnt1 < iRand && iCnt2 < 2000) {
		iCnt2++;
		// pick a nearby point
		CPoint ptNearby( ptCell.x - 4 + ::rand()%8, ptCell.y - 4 + ::rand()%8 );

		// test to see if there is a path to this point
		Path pPath;
		pPath.Init( ptCell.x, ptCell.y, ptNearby.x, ptNearby.y, 
			pMainFrame->map_master );

		if (pPath.IsValidPath()) {
			// see if its already in the list
			CObList &Moves = m_pPlayer->m_MovesList;
			POSITION POS = Moves.GetHeadPosition();
			int iFound = 0;
			while (POS != NULL) {
				PlayerMoveTo *pMoveTo = (PlayerMoveTo *) Moves.GetNext( POS );
				if (pMoveTo->x == ptNearby.x && pMoveTo->y == ptNearby.y) iFound = 1;
			}

			if (!iFound) {
				// add it to the list
				iCnt1++;
				PlayerMoveTo *pMove = new PlayerMoveTo( ptNearby.x, ptNearby.y );

				// add it to mainframe list
				m_pPlayer->m_MovesList.AddHead( pMove );

				// add it to screen list
				CString szMove;
				szMove.Format( "Move to:  %d, %d", pMove->x, pMove->y );
				int which = m_MoveList.AddString( szMove );
				m_MoveList.SetItemDataPtr( which, pMove );
			}

		}
	}

}
