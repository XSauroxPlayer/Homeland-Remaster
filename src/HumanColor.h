#if !defined(AFX_HUMANCOLOR_H__2FB8FF81_B6FD_11D2_AFD2_D46009C10000__INCLUDED_)
#define AFX_HUMANCOLOR_H__2FB8FF81_B6FD_11D2_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// HumanColor.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CHumanColor dialog

class CHumanColor : public CPropertyPage
{
	DECLARE_DYNCREATE(CHumanColor)

// Construction
public:
	CHumanColor();
	~CHumanColor();

// Dialog Data
	//{{AFX_DATA(CHumanColor)
	enum { IDD = IDD_PROPHUMAN };
	int		m_iHairBlue;
	int		m_iHairGreen;
	int		m_iHairRed;
	int		m_iPantsBlue;
	int		m_iPantsGreen;
	int		m_iPantsRed;
	int		m_iShirtBlue;
	int		m_iShirtGreen;
	int		m_iShirtRed;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CHumanColor)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CHumanColor)
	afx_msg void OnHairBlack();
	afx_msg void OnHairBlond();
	afx_msg void OnHairBrown();
	afx_msg void OnPantsBlack();
	afx_msg void OnPantsBrown();
	afx_msg void OnHairRed();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HUMANCOLOR_H__2FB8FF81_B6FD_11D2_AFD2_D46009C10000__INCLUDED_)
