// FSMDialog.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFSMDialog dialog

class CFSMDialog : public CDialog
{
// Construction
public:
	CFSMDialog(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CFSMDialog)
	enum { IDD = IDD_FSMOPTCFG };
	int		m_iPop;
	int		m_iMinState;
	int		m_iMaxState;
	int		m_iMaxMoves;
	int		m_iMutationRate;
	int		m_iAddStateWt;
	int		m_iDeleteStateWt;
	int		m_iNewStateWt;
	int		m_iOutputSymbolWt;
	int		m_iTransitionWt;
	int		m_iFitLinBase;
	int		m_iFitLinDec;
	int		m_iGenerations;
	BOOL	m_iFitScale;
	int		m_iReportFreq;
	int		m_iFitLinMin;
	BOOL	m_FromLoaded;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFSMDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CFSMDialog)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
