#if !defined(AFX_CALTROPPROP_H__18A626C2_4D79_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_CALTROPPROP_H__18A626C2_4D79_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CaltropProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCaltropProp dialog

class CCaltropProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CCaltropProp)

// Construction
public:
	CCaltropProp();
	~CCaltropProp();

// Dialog Data
	//{{AFX_DATA(CCaltropProp)
	enum { IDD = IDD_CALTROPS };
	BOOL	m_bPoisoned;
	int		m_iKeyNum;
	int		m_iSignal;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CCaltropProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CCaltropProp)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CALTROPPROP_H__18A626C2_4D79_11D3_AFD2_D46009C10000__INCLUDED_)
