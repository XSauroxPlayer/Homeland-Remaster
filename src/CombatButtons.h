// CombatButtons.h: interface for the CCombatButtons class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_COMBATBUTTONS_H__27EF54A1_2E60_11D2_AFD2_D46009C10000__INCLUDED_)
#define AFX_COMBATBUTTONS_H__27EF54A1_2E60_11D2_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

class Image;
class Player;

class CCombatButtons  
{
public:
	enum { MELEE, RANGED, BOTH };
	enum { RANDOM, LARGEST, SMALLEST };
	enum { MOVE, STAY };
	enum { DEFENSIVE, NORMAL, BERSERK };
	int m_iRange;
	int m_iSize;
	int m_iStay;
	int m_iAggresiveness;
	Player *m_pPlayer;
	void SetPlayer( Player *pPlayer );

	CRect m_rcIcon[ 9 ];
	static Image *m_pIcon[ 9 ];

	CPoint m_ptTopLeft;
	void Draw();
	void SetHighlight( CPoint point );
	int LBDown( CPoint point );
	int m_iHighlight;

	CCombatButtons( const CPoint &ptTopLeft );
	virtual ~CCombatButtons();

};

#endif // !defined(AFX_COMBATBUTTONS_H__27EF54A1_2E60_11D2_AFD2_D46009C10000__INCLUDED_)
