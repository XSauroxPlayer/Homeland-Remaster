// BuildWorld.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CBuildWorld dialog
#include "ListDragBox.h"
#include "MainFrmDialog.h"

class CBuildWorld : public CMainFrmDialog
{
// Construction
public:
	CBuildWorld(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CBuildWorld)
	enum { IDD = IDD_BUILD };
	CComboBox	m_ListChoice;
	CComboBox	m_WallMaterial;
	CComboBox	m_LabelCells;
	CBitmapButton	m_AddPlayer;
	CBitmapButton	m_World;
	CBitmapButton	m_NewLand;
	CListDragBox	m_PartList;
	BOOL	m_bBuildMode;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBuildWorld)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CBuildWorld)
	afx_msg void OnAddPegs();
	afx_msg void OnAddPlayer();
	afx_msg void OnNewLand();
	afx_msg void OnWorld();
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeLabelCells();
	afx_msg void OnSelchangeWallMaterial();
	afx_msg void OnNewStore();
	afx_msg void OnSelchangeListChoice();
	afx_msg void OnAddEvent();
	afx_msg void OnTeleport();
	afx_msg void OnParseMessageFile();
	afx_msg void OnKeys();
	afx_msg void OnBuildMode();
	afx_msg void OnTime();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	//}}AFX_MSG
	virtual BOOL PreTranslateMessage( MSG *pMsg );
	DECLARE_MESSAGE_MAP()
};
