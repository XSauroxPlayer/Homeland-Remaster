#ifndef _FSKILL_H_
#define _FSKILL_H_

#include "skill.h"

#define OBJECT_SCROLL 0
#define SKILL_SCROLL 1
class Useable;

class FightSkill:public Skill {
	DECLARE_SERIAL( FightSkill )
public:
	double battle_experience, training_experience;
	int m_iSkillType;
	Useable *u;
	FightSkill(int iSkillType=0, double e = 1.0) : Skill( OTHER, e ) {
		m_iSkillType = iSkillType;
		experience = e;
		battle_experience = training_experience = 0.0;
	}
	~FightSkill() {}
	int operator==(const FightSkill &sk) { if (sk.m_iSkillType == m_iSkillType) return 1;
		else return 0;
	}
	double Experience(double e=0.0);
	double Convert(double e=0.0); 
	virtual CString GetName();
	virtual CString GetSpecialName();
	virtual void Serialize( CArchive &ar );
};

extern FightSkill * GetFightSkill( CObList &fsl, FightSkill *fs2);


#endif
