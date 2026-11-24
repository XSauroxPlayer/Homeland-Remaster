#ifndef _SKILL_H_
#define _SKILL_H_

enum SkillType { NO_SKILL, FARM_SKILL, SMITH_SKILL, SOLDIER_SKILL, OTHER };

class Skill : public CObject {
	DECLARE_SERIAL( Skill )
public:
	double experience;
	int skill_type;
	CString name;
	Skill(SkillType st=NO_SKILL, double e = 1.0);
	int operator==(const Skill &sk) { 
		if (sk.skill_type == skill_type) return 1;
		else return 0;
	}
	virtual ~Skill() {};
	int Type() { return skill_type; }
	int SearchType() { return (int) skill_type; }
	double GetSkill();
	virtual double Experience(double e=0.0);
	virtual CString GetName() { return name; }
	virtual CString GetSpecialName() ;
	virtual void Serialize(CArchive &ar);
};

inline CString Skill::GetSpecialName() {
   CString ret = name;
   double s = GetSkill() ;

   if (s < 0.25) ret += " Beginner";
   else if (s < 0.5) ret += " Novice";
   else if (s < 0.75) ret += " Master";
   else ret += " Expert";

   return ret;
}   


inline Skill::Skill(SkillType st, double e) {
   skill_type = st;
   switch( skill_type ) {
      case FARM_SKILL:
         name = "Farming";
         break;
      case SMITH_SKILL:
         name = "Smithing";
         break;
      case SOLDIER_SKILL:
         name = "Soldiering";
         break;
   }
   experience = e;
}

extern Skill * GetSkill( CObList &sl, const int &stype );

class SkillList {
private:
   CObList skill;
   Skill *active_skill;
public:
   void Activate( const SkillType &st );
   Skill *GetActiveSkill() { return active_skill; }
   //Skill *operator()() { return skill(); }
};

inline void SkillList::Activate( const SkillType &st ) {
	POSITION pos = skill.GetHeadPosition();
	int done = 0;
	while (!done && pos!=NULL) {
		Skill *sk = (Skill *) skill.GetAt( pos );
		if ( st == sk->Type() ) done = 1;
		if (!done) skill.GetNext( pos );
   }
   if (!done) { // must add this skill type to the list
      Skill *sk = new Skill( st );
      skill.AddHead( sk );
      skill.Find( sk, pos );
   }

   active_skill = (Skill *) skill.GetAt( pos );
}

#endif
