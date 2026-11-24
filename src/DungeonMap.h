#if !defined(AFX_DUNGEONMAP_H__B149B0C1_C23B_11D0_85FB_444553540000__INCLUDED_)
#define AFX_DUNGEONMAP_H__B149B0C1_C23B_11D0_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DungeonMap.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDungeonMap dialog

class CDungeonMap : public CDialog
{
// Construction
public:
	CDungeonMap(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDungeonMap)
	enum { IDD = IDD_DUNGEON_MAP };
	CString	m_szDungeonMap;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDungeonMap)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDungeonMap)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DUNGEONMAP_H__B149B0C1_C23B_11D0_85FB_444553540000__INCLUDED_)
