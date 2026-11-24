#if !defined(AFX_LIGHTSOURCEPROP_H__AA1A0527_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_LIGHTSOURCEPROP_H__AA1A0527_4DF3_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// LightSourceProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CLightSourceProp dialog

class CLightSourceProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CLightSourceProp)

// Construction
public:
	CLightSourceProp();
	~CLightSourceProp();

// Dialog Data
	//{{AFX_DATA(CFloorChangeProp)
	enum { IDD = IDD_LSOURCE };
	int		m_iType;
	double	m_dDecayLength;
	double	m_dFrequency;
	int		m_iLifetime;
	int		m_iIntensity;
	BOOL	m_bOn;
	BOOL	m_bUseable;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CLightSourceProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CLightSourceProp)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LIGHTSOURCEPROP_H__AA1A0527_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
