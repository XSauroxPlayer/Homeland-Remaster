#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "object.h"
#include "bitmap.h"

#include "member.h" 
#include "Group.h"
#include "map.h"
 
Member::Member(CString name) : Object(name) {
	hostile = 0;
	attack_option = ASSAULT_AMO;
	Parent = NULL;  
	prisoner = NULL;
	attack_goal = KILL;
	incapacitated = 0;
	m_iHPTot = m_iHPRem = 10;
	m_iInGroup = -1;
	m_bRandomEncounter = FALSE;
}

Member::~Member() { 
	// unlink from Document
	/*
	if (m_iInGroup != -1) {
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		Group *pGroup = (Group *) pMainFrame->GroupArray.GetAt( m_iInGroup );
		if (pGroup != NULL) pGroup->RemoveMember( this );
	}
	*/
	if (Parent != NULL) Parent->RemoveMember( this );

}

IMPLEMENT_SERIAL( Member, Object, VERSIONABLE_SCHEMA|7 );

void Member::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Object));
	Object::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iHPRem << m_iHPTot << pos ;
		ar << attack_goal << incapacitated ;
		ar << attack_option << hostile;
		//ar << RootGroup;
		ar << m_iInGroup;
		ar << m_bRandomEncounter;
	} else {
		if (nVersion < 3) {
			double hp;
			ar >> hp;
			m_iHPRem = m_iHPTot = 10;
			if (nVersion < 2) {
				CPoint p2d;
				ar >> p2d;
				pos = p2d;
			} else ar >> pos;
		} else {
			ar >> m_iHPRem >> m_iHPTot ;
			if (m_iHPRem > m_iHPTot) m_iHPRem = m_iHPTot;
			ar >> pos;
		}

		if (nVersion < 5) {
			pos.x *= 140;  pos.x /= 67;  
			pos.y *= 100;  pos.y /= 47;  
		}
		if (nVersion < 6) {
			pos.x *= 165; pos.x /= 140;
			pos.y *= 104; pos.y /= 100;
		}
		if (nVersion < 7) {
			pos.x *= 160; pos.x /= 165;
			pos.y *= 96; pos.y /= 104;
		}

		ar >> attack_goal >> incapacitated;
		ar >> attack_option >> hostile;
		//ar >> RootGroup;
		ar >> m_iInGroup;
		if (nVersion > 3) ar >> m_bRandomEncounter;

		// ONLY add it to Do lists if it is within the loaded map borders
		// otherwise, we'll waste time tracking things that can't move
		// plus, they can die and be deleted, but their ObjectHolder's in Land::part
		// won't be removed.
		CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
		if (this->Type() == GROUP ) {
			Group *pThisGroup = (Group *) this;
			if (m_iInGroup >= 0) {
				if ( pMainFrame->GroupArray.GetSize() <= m_iInGroup ) {
					pMainFrame->AllGroups->AddMember( this );
				} else {
					Group *pGroup = (Group *) pMainFrame->GroupArray.GetAt( m_iInGroup );
					pGroup->AddMember( this );
				}
			} else if (m_iInGroup < -1 ) { // a random encounter
				pMainFrame->RandomEncounters->AddMember( this );
			} else if (m_iInGroup == -1) {
				if (!pThisGroup->m_bRandomEncounter) {
					// oops
					pMainFrame->AllGroups->AddMember( this );
				}
			}
		}



	}
}

void Member::AddToMap( const CPoint &ptCell, const CPoint &ptPos ) {
	pos = ptPos;
}
