#if !defined(AFX_FLOORCHANGEPROP_H__AA1A0526_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
#define AFX_FLOORCHANGEPROP_H__AA1A0526_4DF3_11D3_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// FloorChangeProp.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CFloorChangeProp dialog

class CFloorChangeProp : public CPropertyPage
{
	DECLARE_DYNCREATE(CFloorChangeProp)

// Construction
public:
	CFloorChangeProp();
	~CFloorChangeProp();

// Dialog Data
	//{{AFX_DATA(CFloorChangeProp)
	enum { IDD = IDD_FLOORCHANGE };
	int		m_iFloor;
	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CFloorChangeProp)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CFloorChangeProp)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FLOORCHANGEPROP_H__AA1A0526_4DF3_11D3_AFD2_D46009C10000__INCLUDED_)
