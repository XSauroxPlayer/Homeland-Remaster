#if !defined(AFX_PROPDRAGON_H__50A302A1_1688_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_PROPDRAGON_H__50A302A1_1688_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// PropDragon.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPropDragon dialog
class Dragon;

class CPropDragon : public CPropertyPage
{
	DECLARE_DYNCREATE(CPropDragon)

// Construction
public:
	CPropDragon();
	~CPropDragon();
	void GetKeys();
	Dragon *m_pDragon;
	int m_iTransportNum;

// Dialog Data
	//{{AFX_DATA(CPropDragon)
	enum { IDD = IDD_PROP_DRAGON };
	CComboBox	m_KeyList;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CPropDragon)
	public:
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPropDragon)
	afx_msg void OnNewKey();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROPDRAGON_H__50A302A1_1688_11D3_AFD2_D46009C10000__INCLUDED_)
