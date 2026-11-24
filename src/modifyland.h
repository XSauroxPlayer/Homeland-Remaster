// ModifyLand.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CModifyLand dialog

class LandGraph;
class LandInfo;

class CModifyLand : public CDialog
{
// Construction
public:
	CModifyLand(LandGraph *lg, CWnd* pParent = NULL);   // standard constructor

	// access to controls is through inline helpers
	LandGraph *land_graph;
	LandInfo *land_info;
	BOOL OnInitDialog();
	void OnOK();
	void MoveLandInfo( Land *land, const int &newx, const int &newy,
		CString &szFileName );

// Dialog Data
	//{{AFX_DATA(CModifyLand)
	enum { IDD = IDD_MODIFY_LAND };
	CListBox	m_landchoices;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CModifyLand)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CModifyLand)
	afx_msg void OnDblclkAvailableland();
	afx_msg void OnDeleteLand();
	afx_msg void OnAddFromFile();
	afx_msg void OnMoveLand();
	afx_msg void OnAddBitmapLand();
	afx_msg void OnAddWallsFromFile();
	afx_msg void OnCreateDungeon();
	afx_msg void OnLight();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
