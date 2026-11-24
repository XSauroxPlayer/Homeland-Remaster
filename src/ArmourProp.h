#if !defined(AFX_ARMOURPROP_H__AA1A0521_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_ARMOURPROP_H__AA1A0521_4DF3_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// ArmourProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CArmourProp dialog

class CArmourProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CArmourProp)

// Construction
public:
	CArmourProp();
	~CArmourProp();

// Dialog Data
	//{{AFX_DATA(CArmourProp)
	enum { IDD = IDD_ARMOUR };
	int		m_iAbsorb;
	int		m_iSpeed;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CArmourProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CArmourProp)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ARMOURPROP_H__AA1A0521_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
