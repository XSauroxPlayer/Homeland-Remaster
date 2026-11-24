#if !defined(AFX_WEAPONPROP_H__18A626C3_4D79_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_WEAPONPROP_H__18A626C3_4D79_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WeaponProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CWeaponProp dialog

class CWeaponProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CWeaponProp)

// Construction
public:
	CWeaponProp();
	~CWeaponProp();

// Dialog Data
	//{{AFX_DATA(CWeaponProp)
	enum { IDD = IDD_WEAPON };
	int		m_iDamBase;
	int		m_iDamRange;
	int		m_iSpeed;
	int		m_iStun;
	int		m_iToHit;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CWeaponProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CWeaponProp)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WEAPONPROP_H__18A626C3_4D79_11D3_AFD2_D46009C10000__INCLUDED_)
