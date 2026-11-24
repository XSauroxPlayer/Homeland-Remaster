#if !defined(AFX_MISSILEPROP_H__AA1A0522_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_MISSILEPROP_H__AA1A0522_4DF3_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// MissileProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMissileProp dialog

class CMissileProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CMissileProp)

// Construction
public:
	CMissileProp();
	~CMissileProp();

// Dialog Data
	//{{AFX_DATA(CMissileProp)
	enum { IDD = IDD_MISSILE_SHOOTER };
	UINT	m_iTimeInterval;
	BOOL	m_bActive;
	int		m_iType;
	int		m_iMissileType;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CMissileProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CMissileProp)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MISSILEPROP_H__AA1A0522_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
