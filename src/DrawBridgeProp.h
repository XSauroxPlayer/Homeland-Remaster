#if !defined(AFX_DRAWBRIDGEPROP_H__AA1A0525_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_DRAWBRIDGEPROP_H__AA1A0525_4DF3_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DrawBridgeProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDrawBridgeProp dialog

class CDrawBridgeProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CDrawBridgeProp)

// Construction
public:
	CDrawBridgeProp();
	~CDrawBridgeProp();

// Dialog Data
	//{{AFX_DATA(CDrawBridgeProp)
	enum { IDD = IDD_DRAWBRIDGE };
	BOOL	m_iOpen;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CDrawBridgeProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CDrawBridgeProp)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DRAWBRIDGEPROP_H__AA1A0525_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
