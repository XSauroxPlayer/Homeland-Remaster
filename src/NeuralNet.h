#ifndef _NEURAL_NET_H_
#define _NEURAL_NET_H_

class Player;
class Object;
class SinglePlayerAttack;
class DefenseSpell;
class Evade;

class PlayerCombatInfo : public CObject {
public:
	int m_iMaxCnt, m_iCurrentCnt;
	Player *m_pPlayer;
	int m_iDistance;
	int m_iPathClear;
	PlayerCombatInfo( Player *pPlayer, int iDistance, int iPathClear ) {
		m_pPlayer = pPlayer;
		m_iDistance = iDistance;
		m_iPathClear = iPathClear;
	}
};


enum InfoType { INPUT, SINGLE, DEFENSE_SPELL, EVADE };

class InputInfo : public CObject {
	DECLARE_SERIAL( InputInfo )
public:
	InputInfo() {
		m_fSR = m_fLR = m_fM = (float) 0.0;
		m_iHP = 0;
		m_pAttacker = m_pDefender = NULL;
		m_iPercentUsed = m_iPercentChance = m_iPercentDamage = 0;
	}
	InputInfo( const float &fSR, const float &fLR, const float &fM, const UINT &iHP,
		Player *pAttacker, Player *pDefender, Object *pObject, const UINT &iPUsed, 
		const UINT &iPChance, const UINT &iPDamage ) {
		m_fSR = fSR;
		m_fLR = fLR;
		m_fM = fM;
		m_iHP = iHP;
		m_pAttacker = pAttacker;
		m_pObject = pObject;
		m_pDefender = pDefender;
		m_iPercentUsed = iPUsed;
		m_iPercentChance = iPChance;
		m_iPercentDamage = iPDamage;
	}
	virtual void ForwardProp(const int &iWhich) { m_iWeight = 1; };
	float m_fSR, m_fLR, m_fM; // Player's skill in LR, SR, M
	UINT m_iHP; // Target's hit points
	Player *m_pAttacker; // Temporarily Stores the Player.  Cannot be used for Learning
	Player *m_pDefender;
	Object *m_pObject; // Temporarily stores the item he's trying to use
	UINT m_iPercentUsed;
	UINT m_iPercentChance;
	UINT m_iPercentDamage;
	int m_iWeight;
	int m_iWhichTeam;
	virtual int Type() { return INPUT; };
	virtual void BackPropogate( const float &fTrueValue ) {};
	virtual void Serialize( CArchive &ar );
};

class SinglePlayerAttackInfo : public InputInfo {
	DECLARE_SERIAL( SinglePlayerAttackInfo )
public:
	SinglePlayerAttackInfo() {
		m_iDistance = 0;
		m_iClearPath = 0;
	}
	SinglePlayerAttackInfo( const float &fSR, const float &fLR, const float &fM, const UINT &iHP,
	const float &fSR2, const float &fLR2, const float &fM2, const UINT &iHP2,
	Player *pAttacker, Player *pDefender, Object *pObject, const UINT &iPUsed, const UINT &iPChance, const UINT &iPDamage, 
	const UINT &iDistance, const UINT &iClearPath, UINT iWhich=0 ) :
	InputInfo( fSR, fLR, fM, iHP, pAttacker, pDefender, pObject, iPUsed, iPChance, iPDamage ) {
		m_iDistance = iDistance;
		m_iClearPath = iClearPath;
		m_fSR2 = fSR2;
		m_fLR2 = fLR2;
		m_fM2 = fM2;
		m_iHP2 = iHP2;
		m_iWhich = iWhich;
	}
	float m_fSR2, m_fLR2, m_fM2; // Player's skill in LR, SR, M
	UINT m_iHP2; // Target's hit points
	UINT m_iDistance; // distance from Target (squared)
	UINT m_iClearPath;  // is the path clear
	UINT m_iWhich;
	virtual int Type();
	virtual void ForwardProp(const int &iWhich);
	virtual void BackPropogate( const float &fTrueValue );
	virtual void Serialize( CArchive &ar );
public:
	static SinglePlayerAttack m_SinglePlayerAttack;
	static SinglePlayerAttack m_SPASave;
};

class DefenseSpellInfo : public InputInfo {
	DECLARE_SERIAL( DefenseSpellInfo )
public: 
	DefenseSpellInfo() { m_iDamageTaken = 0; }
	DefenseSpellInfo( const float &iSR, const float &iLR, const float &iM, const UINT &iHP,
	Player *pAttacker, Player *pDefender, Object *pObject, const UINT &iPUsed, const UINT &iPChance, const UINT &iPDamage, 
	const UINT &iDamageTaken ) :
	InputInfo( iSR, iLR, iM, iHP, pAttacker, pDefender, pObject, iPUsed, iPChance, iPDamage ) {
		m_iDamageTaken = iDamageTaken;
	}
	UINT m_iDamageTaken; // Damage taken that this could help
	virtual void ForwardProp(const int &iWhich);
	virtual void BackPropogate( const float &fTrueValue );
	virtual int Type() { return DEFENSE_SPELL; };
	virtual void Serialize( CArchive &ar );
public:
	static DefenseSpell m_DefenseSpell;
	static DefenseSpell m_DSSave;
};

class EvadeInfo : public InputInfo {
	DECLARE_SERIAL( EvadeInfo )
public:
	EvadeInfo() {
	}
	EvadeInfo( float &fSR, float &fLR, float &fM, const UINT &iHP,
	Player *pAttacker, Player *pDefender, Object *pObject, const UINT &iPUsed, const UINT &iPChance, const UINT &iPDamage
	) :
	InputInfo( fSR, fLR, fM, iHP, pAttacker, pDefender, pObject, iPUsed, iPChance, iPDamage ) {
	}
	virtual int Type() { return EVADE; }
	virtual void ForwardProp(const int &iWhich);
	virtual void BackPropogate( const float &fTrueValue );
	virtual void Serialize( CArchive &ar );
public:
	static Evade m_Evade;
	static Evade m_EvadeSave;
};

class NNMoveSet : public CObject {
public:
	CObList NNOptions; // list of NNMove
	POSITION GetHeadPosition() { return NNOptions.GetHeadPosition(); }
	CObject *GetNext( POSITION &pos ) { return NNOptions.GetNext( pos ); }
	void AddHead( CObject *pOb ) { NNOptions.AddHead( pOb ); }
	int IsEmpty() { return NNOptions.IsEmpty(); }
	CObject *RemoveHead() { return NNOptions.RemoveHead(); }
	POSITION Find( CObject *pOb ) { return NNOptions.Find( pOb ); }
	void RemoveAt( POSITION &pos ) { NNOptions.RemoveAt( pos ); }
	int m_iTot;
};

#include "layer.h"

class NeuralNetMaster : public CObject {
public:
	network m_SinglePlayerAttack;
	network m_DefenseSpell;
	NeuralNetMaster();
	~NeuralNetMaster();
};

#endif
