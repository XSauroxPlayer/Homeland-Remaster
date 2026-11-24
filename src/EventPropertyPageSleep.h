#if !defined(AFX_EVENTPROPERTYPAGESLEEP_H__D313D7C1_F7FB_11D1_AFD2_D46009C10000__INCLUDED_)
#define AFX_EVENTPROPERTYPAGESLEEP_H__D313D7C1_F7FB_11D1_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// EventPropertyPageSleep.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageSleep dialog
class CEventPropertySheet;

class CEventPropertyPageSleep : public CPropertyPage
{
	DECLARE_DYNCREATE(CEventPropertyPageSleep)

// Construction
public:
	CEventPropertyPageSleep();
	~CEventPropertyPageSleep();

// Dialog Data
	//{{AFX_DATA(CEventPropertyPageSleep)
	enum { IDD = IDD_PROPPAGE_EVENT_SLEEP };
	int		m_iPlayerNum;
	int		m_iSleepLevel;
	//}}AFX_DATA
	CEventPropertySheet *m_pSheet;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CEventPropertyPageSleep)
	public:
	virtual LRESULT OnWizardBack();
	virtual BOOL OnWizardFinish();
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CEventPropertyPageSleep)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EVENTPROPERTYPAGESLEEP_H__D313D7C1_F7FB_11D1_AFD2_D46009C10000__INCLUDED_)
