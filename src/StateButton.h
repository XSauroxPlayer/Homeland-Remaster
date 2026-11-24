// StateButton.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CStateButton window

class CStateButton : public CBitmapButton
{
// Construction
public:
	CStateButton( BOOL disabled, CPoint &pt, CWnd *pParentWnd, UINT nID, 
		UINT bm1, UINT bm2=0, UINT bm3=0, UINT bm4=0);
	int m_iSaveState;

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStateButton)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CStateButton();
	void Set( const int &iState ) { 
		if (iState == 0) SetState( iState );
		else SetState( 2 );
		m_iSaveState = iState; 
	}

	// Generated message map functions
protected:
	//{{AFX_MSG(CStateButton)
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
