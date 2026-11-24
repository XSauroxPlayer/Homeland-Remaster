#if !defined(AFX_WALLPROP_H__AF399602_5367_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_WALLPROP_H__AF399602_5367_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WallProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CWallProp dialog

class CWallProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CWallProp)

// Construction
public:
	CWallProp();
	~CWallProp();

// Dialog Data
	//{{AFX_DATA(CWallProp)
	enum { IDD = IDD_WALLIMAGE };
	CComboBox	m_KeyList;
	CComboBox	m_WallMaterial;
	int		m_iStoreNumber;
	BOOL	m_iIllusion;
	BOOL	m_iSecret;
	int		m_iNoDoor;
	//}}AFX_DATA
	int		m_iLockable;
	int		m_iMaterial;
	int		m_iKeyNum;
	void GetKeys();


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CWallProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CWallProp)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeWallMaterial();
	virtual void OnOK();
	afx_msg void OnImage();
	afx_msg void OnNewKey();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WALLPROP_H__AF399602_5367_11D3_AFD2_D46009C10000__INCLUDED_)
