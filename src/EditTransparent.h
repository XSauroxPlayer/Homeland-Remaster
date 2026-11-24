// EditTransparent.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CEditTransparent window

class CEditTransparent : public CEdit
{
// Construction
public:
	CEditTransparent();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEditTransparent)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CEditTransparent();

	// Generated message map functions
protected:
	//{{AFX_MSG(CEditTransparent)
	afx_msg void OnPaint();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
