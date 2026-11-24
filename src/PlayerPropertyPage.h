// PlayerPropertyPage.h : header file
//

#ifndef __PLAYERPROPERTYPAGE_H__
#define __PLAYERPROPERTYPAGE_H__

#include "ListDragBox.h"

class Player;
/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageAttributes dialog

class CPlayerPropertyPageStats;
class CPlayerPropertyPageAttributes : public CPropertyPage
{
	DECLARE_DYNCREATE(CPlayerPropertyPageAttributes)

// Construction
public:
	CPlayerPropertyPageAttributes();
	~CPlayerPropertyPageAttributes();

// Dialog Data
	//{{AFX_DATA(CPlayerPropertyPageAttributes)
	enum { IDD = IDD_PROPPAGE1 };
	CBitmapButton	m_CombatPref;
	BOOL	m_bCanNamePlayer;
	int		m_iHPTot;
	int		m_iHPRem;
	BOOL	m_bLiving;
	CString	m_szName;
	CString	m_szType;
	int		m_iXPos;
	int		m_iYPos;
	int		m_iPlayerNum;
	int		m_iManaTot;
	int		m_iManaRem;
	double	m_dAlertness;
	BOOL	m_bHostileByMagic;
	BOOL	m_iInactive;
	BOOL	m_bGhost;
	BOOL	m_bEthereal;
	int		m_iDex;
	int		m_iInt;
	int		m_iStr;
	int		m_iGender;
	//}}AFX_DATA
	Player *m_pPlayer;
	CPlayerPropertyPageStats *m_pPlayerStats;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPlayerPropertyPageAttributes)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPlayerPropertyPageAttributes)
	virtual BOOL OnInitDialog();
	afx_msg void OnCombatPref();
	afx_msg void OnLiving();
	afx_msg void OnChangeHitpoints();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageStats dialog

class CPlayerPropertyPageStats : public CPropertyPage
{
	DECLARE_DYNCREATE(CPlayerPropertyPageStats)

// Construction
public:
	CPlayerPropertyPageStats();
	~CPlayerPropertyPageStats();

// Dialog Data
	//{{AFX_DATA(CPlayerPropertyPageStats)
	enum { IDD = IDD_PROPPAGE2 };
	double		m_dLongRange;
	double		m_dMagic;
	double		m_dShortRange;
	int		m_iFightSpeed;
	int		m_iSpeed;
	int		m_iHPTot;
	int		m_iHP;
	double		m_dLevel;
	//}}AFX_DATA
	Player *m_pPlayer;
	CPlayerPropertyPageAttributes *m_pPlayerAttributes;

// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPlayerPropertyPageStats)
	public:
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPlayerPropertyPageStats)
	afx_msg void OnSetLevel();
	afx_msg void OnChangeHitpoints();
	afx_msg void OnChangeExperienceLr();
	afx_msg void OnChangeExperienceM();
	afx_msg void OnChangeExperienceSr();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageEquipment dialog

class CPlayerPropertyPageEquipment : public CPropertyPage
{
	DECLARE_DYNCREATE(CPlayerPropertyPageEquipment)

// Construction
public:
	CPlayerPropertyPageEquipment();
	~CPlayerPropertyPageEquipment();

// Dialog Data
	//{{AFX_DATA(CPlayerPropertyPageEquipment)
	enum { IDD = IDD_PROPPAGE3 };
	CComboBox	m_ListChoice;
	CListPlayerItems	m_PlayerItems;
	CListDragBox	m_ItemList;
	CListPlayerInUse	m_PlayerInUse;
	//}}AFX_DATA
	Player *m_pPlayer;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPlayerPropertyPageEquipment)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPlayerPropertyPageEquipment)
	virtual BOOL OnInitDialog();
	afx_msg void OnDblclkInuse2();
	afx_msg void OnDblclkItemlist();
	afx_msg void OnDblclkItems2();
	afx_msg void OnSetfocusInuse2();
	afx_msg void OnSetfocusItemlist();
	afx_msg void OnSetfocusItems2();
	afx_msg void OnDel();
	afx_msg void OnSelchangeListChoice();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageSpells dialog

class CPlayerPropertyPageSpells : public CPropertyPage
{
	DECLARE_DYNCREATE(CPlayerPropertyPageSpells)

// Construction
public:
	CPlayerPropertyPageSpells();
	~CPlayerPropertyPageSpells();

// Dialog Data
	//{{AFX_DATA(CPlayerPropertyPageSpells)
	enum { IDD = IDD_PROPPAGE4 };
	CListDragBox	m_SpellsKnown;
	CListDragBox	m_SpellsAvailable;
	float	m_fAir;
	float	m_fEarth;
	float	m_fFire;
	float	m_fWater;
	//}}AFX_DATA
	Player *m_pPlayer;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPlayerPropertyPageSpells)
	public:
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPlayerPropertyPageSpells)
	virtual BOOL OnInitDialog();
	afx_msg void OnDelete();
	afx_msg void OnDblclkSpellsAvailable();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageBuild dialog

class CPlayerPropertyPageBuild : public CPropertyPage
{
	DECLARE_DYNCREATE(CPlayerPropertyPageBuild)

// Construction
public:
	CPlayerPropertyPageBuild();
	~CPlayerPropertyPageBuild();
	void GetKeys();

// Dialog Data
	//{{AFX_DATA(CPlayerPropertyPageBuild)
	enum { IDD = IDD_PROPPAGE5 };
	CButton	m_NoAction;
	CString	m_szActionDesc;
	int		m_iActionNum;
	CString	m_szNodeName;
	int		m_iStoreNum;
	BOOL	m_bAttackRandoms;
	int		m_iDefendX;
	int		m_iDefendY;
	CString	m_szDeathNode;
	CString	m_szFileName;
	BOOL	m_bStayInPlace;
	int		m_iStayX;
	int		m_iStayY;
	int		m_iDeathKey;
	CString	m_szDeathKeyDesc;
	int		m_iDeathKeyVal;
	//}}AFX_DATA
	Player	*m_pPlayer;
	void	UpdateButtons();
	int		m_iBitmapsTot;
	int		m_iAlertedAction;

// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPlayerPropertyPageBuild)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPlayerPropertyPageBuild)
	afx_msg void OnAttackAction();
	afx_msg void OnNoAction();
	afx_msg void OnNonstandardAction();
	afx_msg void OnTalkAction();
	afx_msg void OnAddAction();
	virtual BOOL OnInitDialog();
	afx_msg void OnSetPosition();
	afx_msg void OnPlayerMoves();
	afx_msg void OnChangeDeathKey();
	afx_msg void OnDeathKeyNew();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

// PlayerPropertyPageCombat.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPlayerPropertyPageCombat dialog

class CPlayerPropertyPageCombat : public CPropertyPage
{
	DECLARE_DYNCREATE(CPlayerPropertyPageCombat)

// Construction
public:
	CPlayerPropertyPageCombat();
	~CPlayerPropertyPageCombat();

// Dialog Data
	//{{AFX_DATA(CPlayerPropertyPageCombat)
	enum { IDD = IDD_PROPPAGE6 };
		// NOTE - ClassWizard will add data members here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPlayerPropertyPageCombat)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPlayerPropertyPageCombat)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};


#endif // __PLAYERPROPERTYPAGE_H__
