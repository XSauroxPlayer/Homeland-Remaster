// GroupTree.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CGroupTree dialog
#include "GroupTreeCtrl.h"

class Player;
class Group;

class CGroupTree : public CDialog
{
// Construction
public:
	CGroupTree(Group *pGroup, CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CGroupTree)
	enum { IDD = IDD_GROUPTREE };
	CComboBox	m_PlayerType;
	CButton	m_Reset;
	CEdit	m_PlayerLinked;
	CButton	m_PlayerLink;
	CButton	m_Modify;
	CGroupTreeCtrl	m_GroupTree;
	CButton	m_AddGroup;
	CString	m_GroupName;
	int		m_EncounterTime;
	int		m_iNumberOfPlayers;
	//}}AFX_DATA

	CString Title;
	Group *m_pGroup, *m_pOpenGroup;
	BOOL m_bInsertIntoMap;
	CPoint m_ptInsert;
	BOOL OnInitDialog();
	BOOL m_bControlPlayer;
	CRuntimeClass *m_pRuntimeClass;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGroupTree)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CGroupTree)
	afx_msg void OnAddGroup();
	afx_msg void OnModify();
	afx_msg void OnPlayerLink();
	afx_msg void OnReset();
	afx_msg void OnAddPlayer();
	afx_msg void OnDelete();
	afx_msg void OnDblclkGrouptree(NMHDR* pNMHDR, LRESULT* pResult);
	virtual void OnOK();
	afx_msg void OnSetLeader();
	afx_msg void OnClearLeader();
	afx_msg void OnRclickGrouptree(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeleteAll();
	afx_msg void OnSelchangePlayerType();
	afx_msg void OnChangeNumberOfPlayers();
	afx_msg void OnSelchangedGrouptree(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeleteRandom();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
