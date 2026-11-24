// MoveLand.h : header file
//

class Group;
class MapMaster;

/////////////////////////////////////////////////////////////////////////////
// CMoveLand dialog

class Land;
#include "ListDragBox.h"

class CMoveLand : public CDialog
{
// Construction
public:
	CMoveLand(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CMoveLand)
	enum { IDD = IDD_MOVE_LAND };
	CComboBox	m_CSongCombat;
	CComboBox	m_CSongExploring;
	CListDragBox	m_ListEncounters;
	CEdit	m_NameControl;
	int		m_YPos;
	int		m_XPos;
	int		m_iLandType;
	//}}AFX_DATA

	BOOL m_bSetName, m_bSetTitle;
	CString m_szTitle, m_Name;
	int m_iSongExploring, m_iSongCombat;
	Land *m_pLand;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMoveLand)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMoveLand)
	virtual BOOL OnInitDialog();
	afx_msg void OnAddEncounter();
	afx_msg void OnDeleteEncounter();
	afx_msg void OnDblclkListEncounter();
	afx_msg void OnSelchangeSongCombat();
	afx_msg void OnSelchangeSongExploring();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	void OnOK();

};
