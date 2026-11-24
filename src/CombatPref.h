// CombatPref.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCombatPref dialog

class CCombatPref : public CDialog
{
// Construction
public:
	CCombatPref(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CCombatPref)
	enum { IDD = IDD_COMBAT_PREF };
	CComboBox	m_WhichPlayer;
	CButton	m_Whom;
	CButton	m_Protect;
	CButton	m_Flee;
	CButton	m_Weakest;
	CButton	m_Evade;
	//}}AFX_DATA
	UINT m_iCombatPref;
	UINT m_iCombatMode;
	UINT m_iCombatFlee;
	UINT m_iCombatSpell;
	UINT m_iCombatCommand;
	UINT m_iCombatWhom;
	UINT m_iCombatMethod;
	CObList *m_pPlayers;
	CObject *m_pPlayer;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCombatPref)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CCombatPref)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnCloseCombat();
	afx_msg void OnEvade();
	afx_msg void OnNearsestOther();
	afx_msg void OnAnyone();
	afx_msg void OnNearest();
	afx_msg void OnRandom();
	afx_msg void OnStrongest();
	afx_msg void OnWeakest();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
