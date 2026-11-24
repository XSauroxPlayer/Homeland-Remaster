#if !defined(AFX_EVENTPROPERTYPAGELEARNSPELL_H__BA55FD41_A080_11D0_85FB_444553540000__INCLUDED_)
#define AFX_EVENTPROPERTYPAGELEARNSPELL_H__BA55FD41_A080_11D0_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// EventPropertyPageLearnSpell.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageLearnSpell dialog
class CEventPropertySheet;
class Object;

class CEventPropertyPageLearnSpell : public CPropertyPage
{
	DECLARE_DYNCREATE(CEventPropertyPageLearnSpell)

// Construction
public:
	CEventPropertyPageLearnSpell();
	~CEventPropertyPageLearnSpell();

// Dialog Data
	//{{AFX_DATA(CEventPropertyPageLearnSpell)
	enum { IDD = IDD_PROPPAGE_EVENT_LEARN_SPELL };
	CComboBox	m_Spell;
	int		m_iPlayerNum;
	//}}AFX_DATA
	CEventPropertySheet *m_pSheet;
	Object *m_pSpell;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CEventPropertyPageLearnSpell)
	public:
	virtual BOOL OnSetActive();
	virtual LRESULT OnWizardBack();
	virtual BOOL OnWizardFinish();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CEventPropertyPageLearnSpell)
	afx_msg void OnSelchangeSpell();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EVENTPROPERTYPAGELEARNSPELL_H__BA55FD41_A080_11D0_85FB_444553540000__INCLUDED_)
