#if !defined(AFX_MAGICPROP_H__18A626C4_4D79_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_MAGICPROP_H__18A626C4_4D79_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// MagicProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMagicProp dialog

class CMagicProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CMagicProp)

// Construction
public:
	CMagicProp();
	~CMagicProp();

// Dialog Data
	//{{AFX_DATA(CMagicProp)
	enum { IDD = IDD_MAGIC_PROP };
	int		m_iCharmed;
	int		m_iConfused;
	int		m_iEtheral;
	int		m_iFrozen;
	int		m_iGrounded;
	int		m_iHaste;
	int		m_iInvis;
	int		m_iLevitate;
	int		m_iLight;
	int		m_iMindSense;
	int		m_iMindShield;
	int		m_iPoison;
	int		m_iStr;
	BOOL	m_bMagic;
	int		m_iColdDam;
	int		m_iColdProt;
	int		m_iFireDam;
	int		m_iFireProt;
	int		m_iShockDam;
	int		m_iRegeneration;
	CString	m_szImageName;
	int		m_iMagicProt;
	int		m_iDex;
	int		m_iInt;
	int		m_iStoned;
	int		m_iEarthProt;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CMagicProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CMagicProp)
	afx_msg void OnMagic();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAGICPROP_H__18A626C4_4D79_11D3_AFD2_D46009C10000__INCLUDED_)
