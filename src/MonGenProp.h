#if !defined(AFX_MONGENPROP_H__AA1A052C_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_MONGENPROP_H__AA1A052C_4DF3_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// MonGenProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMonGenProp dialog
class MonsterGenerator;

class CMonGenProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CMonGenProp)

// Construction
public:
	CMonGenProp();
	~CMonGenProp();

// Dialog Data
	//{{AFX_DATA(CMonGenProp)
	enum { IDD = IDD_MONSTER_CREATOR };
	CComboBox	m_KeyList;
	BOOL	m_bResetTeleport;
	int		m_iNormal;
	int		m_iXTele;
	int		m_iYTele;
	int		m_iRelative;
	int		m_dLevel;
	//}}AFX_DATA
	MonsterGenerator *m_pGen;
	enum {NORMAL, RESETABLE};
	enum {RELAT, ABSOL};
	void GetKeys();
	int m_iKeyNum;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CMonGenProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CMonGenProp)
	afx_msg void OnPlayers();
	afx_msg void OnNormal();
	afx_msg void OnResetable();
	afx_msg void OnResetTeleport();
	afx_msg void OnNewKey();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnAbsolute();
	afx_msg void OnRelative();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MONGENPROP_H__AA1A052C_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
