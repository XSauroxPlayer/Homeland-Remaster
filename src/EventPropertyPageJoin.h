#if !defined(AFX_EVENTPROPERTYPAGEJOIN_H__4FD03B82_9EF4_11D0_85FB_444553540000__INCLUDED_)
#define AFX_EVENTPROPERTYPAGEJOIN_H__4FD03B82_9EF4_11D0_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// EventPropertyPageJoin.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CEventPropertyPageJoin dialog
class CEventPropertySheet;

class CEventPropertyPageJoin : public CPropertyPage
{
	DECLARE_DYNCREATE(CEventPropertyPageJoin)

// Construction
public:
	CEventPropertyPageJoin();
	~CEventPropertyPageJoin();

// Dialog Data
	//{{AFX_DATA(CEventPropertyPageJoin)
	enum { IDD = IDD_PROPPAGE_EVENT_JOIN };
	int		m_iGroupNum;
	int		m_iPlayerNum;
	//}}AFX_DATA
	CEventPropertySheet *m_pSheet;


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CEventPropertyPageJoin)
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
	//{{AFX_MSG(CEventPropertyPageJoin)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EVENTPROPERTYPAGEJOIN_H__4FD03B82_9EF4_11D0_85FB_444553540000__INCLUDED_)
