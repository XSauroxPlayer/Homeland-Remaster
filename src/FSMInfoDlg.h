// FSMInfoDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFSMInfoDlg dialog
class Soldier;

class CFSMInfoDlg : public CDialog
{
// Construction
public:
	CFSMInfoDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CFSMInfoDlg)
	enum { IDD = IDD_FSM_INFO_DLG };
	CEdit	m_iEdit;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFSMInfoDlg)
	public:
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	Soldier *pSoldier; // pointer to Solder NPC

	// Generated message map functions
	//{{AFX_MSG(CFSMInfoDlg)
	afx_msg void OnStart();
	afx_msg void OnLoadFsm();
	afx_msg void OnSaveFsm();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
