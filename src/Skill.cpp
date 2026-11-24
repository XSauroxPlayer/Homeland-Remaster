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

#include <math.h>
#include <stdio.h>
#include "defs.h"
#include "manip.h"
#include "useable.h"
#include "fskill.h"

IMPLEMENT_SERIAL( Skill, CObject, 1 );

void Skill::Serialize( CArchive &ar ) {
	CObject::Serialize( ar );

	if (ar.IsStoring()) {
		ar << experience;
		ar << skill_type;
		ar << name;
	} else {
		ar >> experience ;
		ar >> skill_type;
		ar >> name;
	}
}


Skill * GetSkill( CObList &sl, const int &stype ) {

	for (POSITION pos = sl.GetHeadPosition(); pos!=NULL; sl.GetNext( pos )) {
		Skill *s = (Skill *) sl.GetAt( pos );
		if ( s->Type() == stype ) return s;
	}
	return NULL;
}

FightSkill * GetFightSkill( CObList &fsl, FightSkill *fs2 ) {
	for (POSITION pos = fsl.GetHeadPosition(); pos!=NULL; fsl.GetNext( pos )) {
		FightSkill *fs1 = (FightSkill *) fsl.GetAt( pos );
		return fs1;
	}
	return NULL;
}


double Skill::GetSkill() { 
   return min( 1.0 , 0.1*log10(experience)) ; 
}

double Skill::Experience(double e) { return experience += e; }

double FightSkill::Experience(double e) { return battle_experience += e; }

double FightSkill::Convert(double change) { 
   if (change > battle_experience) change = battle_experience;
   battle_experience -= change;
   experience += change;
   return change;
}

CString FightSkill::GetSpecialName() {
   CString first = GetName();
   char sec[40];  
   sprintf(sec, "%.4lf", GetSkill() );
   CString second = sec;
   int flen = min(10 , (int) first.GetLength()) ;
   CString whole = first.Left(flen) + " " + second;
   int wlen = min( 20 , (int) whole.GetLength()) ;
   return whole.Left(wlen);
}

CString FightSkill::GetName() { return ""; }

IMPLEMENT_SERIAL( FightSkill, Skill, VERSIONABLE_SCHEMA|2 );

void FightSkill::Serialize( CArchive &ar ) {
	int nVersion;
	if (ar.IsLoading()) nVersion= ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(Skill));
	Skill::Serialize( ar );

	if (ar.IsStoring()) {
		ar << battle_experience;
		ar << training_experience;
	} else {
		if (nVersion==1) {
			ar >> u;
			//delete u;
		}
		ar >> battle_experience ;
		ar >> training_experience ;
	}
}
