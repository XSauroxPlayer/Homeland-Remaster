
#include "stdafx.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "NeuralNet.h"

NNMoveSet NNOptions, NNStoredOptions;

SinglePlayerAttack SinglePlayerAttackInfo::m_SinglePlayerAttack;
SinglePlayerAttack SinglePlayerAttackInfo::m_SPASave;
DefenseSpell DefenseSpellInfo::m_DefenseSpell;
DefenseSpell DefenseSpellInfo::m_DSSave;
Evade EvadeInfo::m_Evade;
Evade EvadeInfo::m_EvadeSave;

IMPLEMENT_SERIAL( InputInfo, CObject, 1 );
void InputInfo::Serialize( CArchive &ar ) {
	ar.SerializeClass(RUNTIME_CLASS(CObject));
	CObject::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_fSR << m_fLR << m_fM ;
		ar << m_iHP ;
		ar << m_iPercentUsed << m_iPercentChance << m_iPercentDamage;
		ar << m_iWeight << m_iWhichTeam ;
	} else {
		ar >> m_fSR >> m_fLR >> m_fM ;
		ar >> m_iHP ;
		ar >> m_iPercentUsed >> m_iPercentChance >> m_iPercentDamage;
		ar >> m_iWeight >> m_iWhichTeam ;
	} 
}



SinglePlayerAttack::~SinglePlayerAttack() {
	while (!NNOptions.IsEmpty()) {
		delete NNOptions.RemoveHead();
	}
}

int SinglePlayerAttackInfo::Type() {
	if (m_iWhich==1) return DEFENSE_SPELL;
	return SINGLE;
 }

void SinglePlayerAttackInfo::ForwardProp(const int &iWhich) {
	SinglePlayerAttack *pSPA;
	if (iWhich==1) pSPA = &m_SinglePlayerAttack;
	else pSPA = &m_SPASave;

	pSPA->pInputLayer->orig_outputs[0] = m_fSR;
	pSPA->pInputLayer->orig_outputs[1] = m_fLR;
	pSPA->pInputLayer->orig_outputs[2] = m_fM;
	pSPA->pInputLayer->orig_outputs[3] = (float) m_iHP;
	pSPA->pInputLayer->orig_outputs[4] = m_fSR2;
	pSPA->pInputLayer->orig_outputs[5] = m_fLR2;
	pSPA->pInputLayer->orig_outputs[6] = m_fM2;
	pSPA->pInputLayer->orig_outputs[7] = (float) m_iHP2;
	pSPA->pInputLayer->orig_outputs[8] = (float) m_iPercentUsed;
	pSPA->pInputLayer->orig_outputs[9] = (float) m_iPercentChance;
	pSPA->pInputLayer->orig_outputs[10] = (float) m_iPercentDamage;
	pSPA->pInputLayer->orig_outputs[11] = (float) m_iDistance;
	pSPA->pInputLayer->orig_outputs[12] = (float) m_iClearPath;

	//pSPA->forward_prop();

	//m_iWeight = 1 + int( 100.0 * pSPA->pOutputLayer->outputs[0]) ;
	m_iWeight = m_iPercentDamage * m_iPercentChance * m_iHP2;
	m_iWeight = 1+int( float( m_iWeight ) / ( 100.0 * 100.0 ) );

}
	
void SinglePlayerAttackInfo::BackPropogate( const float &fTrueValue ) {
	m_SinglePlayerAttack.pOutputLayer->expected_values[0] = fTrueValue;
	float fNewError;
	m_SinglePlayerAttack.backward_prop( fNewError );

	m_SinglePlayerAttack.update_weights( (float) 0.02, (float) 0.0 );
	
};

IMPLEMENT_SERIAL( SinglePlayerAttackInfo, InputInfo, 1 );
void SinglePlayerAttackInfo::Serialize( CArchive &ar ) {
	ar.SerializeClass(RUNTIME_CLASS(InputInfo));
	InputInfo::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iDistance;
		ar << m_iClearPath;
	} else {
		ar >> m_iDistance;
		ar >> m_iClearPath;
	}
};



void DefenseSpellInfo::ForwardProp(const int &iWhich) {
	DefenseSpell *pDS;
	if (iWhich==1) pDS = &m_DefenseSpell;
	else pDS = &m_DSSave;

	pDS->pInputLayer->orig_outputs[0] = m_fSR;
	pDS->pInputLayer->orig_outputs[1] = m_fLR;
	pDS->pInputLayer->orig_outputs[2] = m_fM;
	pDS->pInputLayer->orig_outputs[3] = (float) m_iHP;
	pDS->pInputLayer->orig_outputs[4] = (float) m_iPercentUsed;
	pDS->pInputLayer->orig_outputs[5] = (float) m_iPercentChance;
	pDS->pInputLayer->orig_outputs[6] = (float) m_iPercentDamage;
	pDS->pInputLayer->orig_outputs[7] = (float) m_iDamageTaken;

	//pDS->forward_prop();

	//m_iWeight = 1 + int( 100.0 * pDS->pOutputLayer->outputs[0]) ;
	if (m_iDamageTaken == 0) { // Heal Spell
		m_iWeight = (100-m_iHP) * m_iPercentChance * m_iPercentUsed;
		m_iWeight = int( float( m_iWeight ) / ( 100.0 * 100.0 ) );
	} else if (m_iDamageTaken == 1) { // Haste Spell
		m_iWeight = m_iPercentChance * m_iPercentUsed;
		m_iWeight = int( float( m_iWeight ) / ( 100.0 ) );
	}

}

void DefenseSpellInfo::BackPropogate( const float &fTrueValue ) {
	m_DefenseSpell.pOutputLayer->expected_values[0] = 
		( float(m_iWeight) / float(100.0) ) - fTrueValue;
	float fNewError;
	m_DefenseSpell.backward_prop( fNewError );

	m_DefenseSpell.update_weights( (float) 0.02, (float) 0.0 );
	
};


IMPLEMENT_SERIAL( DefenseSpellInfo, InputInfo, 1 );
void DefenseSpellInfo::Serialize( CArchive &ar ) {
	ar.SerializeClass(RUNTIME_CLASS(InputInfo));
	InputInfo::Serialize( ar );

	if (ar.IsStoring()) {
		ar << m_iDamageTaken;
	} else {
		ar >> m_iDamageTaken;
	}
};

DefenseSpell::~DefenseSpell() {
	// don't delete these, cause they're duplicates of some in NNOptions
	while (!NNStoredOptions.IsEmpty()) 
		delete NNStoredOptions.RemoveHead();

	while (!NNOptions.IsEmpty()) 
		delete NNOptions.RemoveHead();
}


void EvadeInfo::ForwardProp(const int &iWhich) {
	Evade *pE;
	if (iWhich==1) pE = &m_Evade;
	else pE = &m_EvadeSave;

	pE->pInputLayer->orig_outputs[0] = m_fSR;
	pE->pInputLayer->orig_outputs[1] = m_fLR;
	pE->pInputLayer->orig_outputs[2] = m_fM;
	pE->pInputLayer->orig_outputs[3] = (float) m_iHP;

	pE->forward_prop();

	m_iWeight = 1 + int( 100.0 * pE->pOutputLayer->outputs[0]) ;

}

void EvadeInfo::BackPropogate( const float &fTrueValue ) {
	m_Evade.pOutputLayer->expected_values[0] = 
		( float(m_iWeight) / float(100.0) ) - fTrueValue;
	float fNewError;
	m_Evade.backward_prop( fNewError );

	m_Evade.update_weights( (float) 0.02, (float) 0.0 );
	
};


IMPLEMENT_SERIAL( EvadeInfo, InputInfo, 1 );

void EvadeInfo::Serialize( CArchive &ar ) {
	ar.SerializeClass(RUNTIME_CLASS(InputInfo));
	InputInfo::Serialize( ar );

};

Evade::~Evade() {
	// don't delete these, cause they're duplicates of some in NNOptions
	while (!NNStoredOptions.IsEmpty()) 
		delete NNStoredOptions.RemoveHead();

	while (!NNOptions.IsEmpty()) 
		delete NNOptions.RemoveHead();
}
