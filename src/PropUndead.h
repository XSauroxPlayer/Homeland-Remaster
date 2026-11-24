#if !defined(AFX_PROPUNDEAD_H__0C7B5361_8344_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_PROPUNDEAD_H__0C7B5361_8344_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// PropUndead.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPropUndead dialog

class CPropUndead : public CPropertyPage
{
	DECLARE_DYNCREATE(CPropUndead)

// Construction
public:
	CPropUndead();
	~CPropUndead();

// Dialog Data
	//{{AFX_DATA(CPropUndead)
	enum { IDD = IDD_PROP_UNDEAD };
	int		m_iResistFire;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPropUndead)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPropUndead)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPUNDEAD_H__0C7B5361_8344_11D3_AFD2_D46009C10000__INCLUDED_)
