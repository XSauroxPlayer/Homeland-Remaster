#if !defined(AFX_STAIRSPROP_H__AA1A0524_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_STAIRSPROP_H__AA1A0524_4DF3_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// StairsProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CStairsProp dialog

class CStairsProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CStairsProp)

// Construction
public:
	CStairsProp();
	~CStairsProp();

// Dialog Data
	//{{AFX_DATA(CStairsProp)
	enum { IDD = IDD_STAIRS };
	CString	m_szWorldFileName;
	int		m_iXPos;
	int		m_iYPos;
	BOOL	m_bUp;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CStairsProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CStairsProp)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STAIRSPROP_H__AA1A0524_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
