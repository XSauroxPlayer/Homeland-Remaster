// FSMDialog.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "FSMDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CFSMDialog dialog


CFSMDialog::CFSMDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CFSMDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFSMDialog)
	m_iPop = 0;
	m_iMinState = 0;
	m_iMaxState = 0;
	m_iMaxMoves = 0;
	m_iMutationRate = 0;
	m_iAddStateWt = 0;
	m_iDeleteStateWt = 0;
	m_iNewStateWt = 0;
	m_iOutputSymbolWt = 0;
	m_iTransitionWt = 0;
	m_iFitLinBase = 0;
	m_iFitLinDec = 0;
	m_iGenerations = 0;
	m_iFitScale = FALSE;
	m_iReportFreq = 0;
	m_iFitLinMin = 0;
	m_FromLoaded = FALSE;
	//}}AFX_DATA_INIT
}


void CFSMDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFSMDialog)
	DDX_Text(pDX, IDD_RAOPTCFG_POP, m_iPop);
	DDX_Text(pDX, IDD_RAOPTCFG_MINSTATE, m_iMinState);
	DDX_Text(pDX, IDD_RAOPTCFG_MAXSTATE, m_iMaxState);
	DDX_Text(pDX, IDD_RAOPTCFG_MAXMOVES, m_iMaxMoves);
	DDX_Text(pDX, IDD_RAOPTCFG_MRATE, m_iMutationRate);
	DDX_Text(pDX, IDD_RAOPTCFG_WTA, m_iAddStateWt);
	DDX_Text(pDX, IDD_RAOPTCFG_WTD, m_iDeleteStateWt);
	DDX_Text(pDX, IDD_RAOPTCFG_WTN, m_iNewStateWt);
	DDX_Text(pDX, IDD_RAOPTCFG_WTO, m_iOutputSymbolWt);
	DDX_Text(pDX, IDD_RAOPTCFG_WTT, m_iTransitionWt);
	DDX_Text(pDX, IDD_RAOPTCFG_LNBASE, m_iFitLinBase);
	DDX_Text(pDX, IDD_RAOPTCFG_LNDEC, m_iFitLinDec);
	DDX_Text(pDX, IDD_RAOPTCFG_GEN, m_iGenerations);
	DDX_Check(pDX, IDD_RAOPTCFG_FSCALE, m_iFitScale);
	DDX_Text(pDX, IDD_RAOPTCFG_FREQ, m_iReportFreq);
	DDX_Text(pDX, IDD_RAOPTCFG_LNMIN, m_iFitLinMin);
	DDX_Check(pDX, IDC_FROM_LOADED, m_FromLoaded);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFSMDialog, CDialog)
	//{{AFX_MSG_MAP(CFSMDialog)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFSMDialog message handlers

//-----------------------------------------------------------
//  Finite State Machines
//-----------------------------------------------------------
//
//      fsm.cpp           v1.00
//
//      A template defining finite state machine types.
//
//-----------------------------------------------------------
//  Copyright 1995 by Scott Robert Ladd. All rights reserved.
//-----------------------------------------------------------

#include "fsm.h"

void FSM_Ex::Explain
    (
    DiagOutput & out
    )
    {
    out.DisplayMsg("Finite State Machine exception",DIAG_ERROR);
    }
