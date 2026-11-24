// TimeOfDay.cpp: implementation of the CTimeOfDay class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Homeland.h"
#include "TimeOfDay.h"
#include "MainFrm.h"
#include "Object.h"
#include "Story.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CTimeOfDay::CTimeOfDay()
{
	m_iHour = 12;
	m_iMinute = 0;
	m_iLastTime = 0;
	MakeString();
}

CTimeOfDay::~CTimeOfDay()
{

}

void CTimeOfDay::Update( const unsigned long int &iTime ) {
	int iDelMinute = (int) ( (iTime - m_iLastTime) / 75000 );
	m_iUpdated = 0;

	while (iDelMinute > 0) {
		m_iUpdated = 1;
		m_iLastTime += 75000;
		iDelMinute--;
		m_iMinute += 5;
		if (m_iMinute > 59) {
			m_iMinute -= 60; m_iHour++;
			if (m_iHour > 23) {
				m_iHour = 0; 
			}

			// flip any time triggers
			CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
			CObList &VarList = pMainFrame->m_MessageVars;
			POSITION POS = VarList.GetHeadPosition();
			while (POS != NULL) {
				Object *pObject = (Object *) VarList.GetNext( POS );
				if (pObject->m_iBulkNum > 1) {
					pObject->m_iBulkNum--;
					if (pObject->m_iBulkNum == 1) {
						pObject->m_iValue = 0;
						if (pObject->GetSpecialName() == CString("BraccusEther")) { // key to free up Braccus
							BraccusFreed();
						}
					}
				}
			}
		}
	}
	MakeString();
}

void CTimeOfDay::ForwardHours( int iHours ) {
	while (iHours > 0) {
		iHours--;
		m_iHour++;
		if (m_iHour > 23) {
			m_iHour = 0; 
		}

		// flip any time triggers
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		CObList &VarList = pMainFrame->m_MessageVars;
		POSITION POS = VarList.GetHeadPosition();
		while (POS != NULL) {
			Object *pObject = (Object *) VarList.GetNext( POS );
			if (pObject->m_iBulkNum > 1) {
				pObject->m_iBulkNum--;
				if (pObject->m_iBulkNum == 1) {
					pObject->m_iValue = 0;
					if (pObject->GetSpecialName() == CString("BraccusEther")) { // key to free up Braccus
						BraccusFreed();
					}
				}
			}
		}
	}
	MakeString();
}

void CTimeOfDay::MakeString() {
	CString szHour;
	if (m_iHour < 10) szHour.Format( "0%d", m_iHour );
	else szHour.Format( "%d", m_iHour );

	CString szMinute;
	if (m_iMinute < 10) szMinute.Format( ":0%d", m_iMinute );
	else szMinute.Format( ":%d", m_iMinute );

	m_szTimeOfDay = szHour + szMinute;
}

IMPLEMENT_SERIAL( CTimeOfDay, CObject, VERSIONABLE_SCHEMA|1 );

void CTimeOfDay::Serialize( CArchive &ar ) {
	CObject::Serialize( ar );

	if ( ar.IsStoring() ) {
		ar << m_iHour << m_iMinute;
	} else {
		int nVersion = ar.GetObjectSchema();
		ar >> m_iHour >> m_iMinute;
	}
}

