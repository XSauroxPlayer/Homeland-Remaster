#if !defined(AFX_DDPROGRESS_H__7AE116C1_20BB_11D1_85FB_444553540000__INCLUDED_)
#define AFX_DDPROGRESS_H__7AE116C1_20BB_11D1_85FB_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DDProgress.h : header file
//

#define DIRECTDRAW_VERSION 0x0300
#include <DDraw.h>

/////////////////////////////////////////////////////////////////////////////
// CDDProgress window
// CDDProgress class header file
// Copyright 1996 CustomSoft (http://www.concentric.net/~cgalbrai)
// Cecil A. Galbraith
// 3217 Linden Parkway
// Harrisburg, Pennsylvania 17110 USA
// cgalbrai@concentric.net


class CDDProgress : public CWnd
{
// Construction
public:
	CString csClassName; // holds the Windows class name returned by AfxRegister....
	
	DWORD m_dwLeftColor; // color of the progressing rectangle - no default
	DWORD m_dwRightColor; // color of the regressing rectangle - no default
	
	CRect Meterrectangle; // rectangle to hold indicator (both left and right rect) Fixed in size
	CRect leftrectangle;  // the progressing side of the meter
	CRect rightrectangle; // the regressing side of the meter
	
	CPoint point; // upper left corner of meter rectangle - used only to create meter window
		
	long m_iVarnum; // counter variable used in the Meter class member
	long m_iVarnumMax;
	int m_iVertical;

	BOOL m_bWindowCreated; // flag to prevent two window creations
	
	int SetForeColor(DWORD dwLeftColor);
	int SetBackColor(DWORD dwRightColor); 
	
	void SetMeterSize(int width, int height); 
	void SetMeterLocation(int x, int y);

	CDDProgress(); // only constructor
	~CDDProgress(); // destructor	
	
	void Meter(long varnumber, long maxnumber, int redraw=0);
	void MeterBlocks(long varnumber, long maxnumber, int blocks);
	void ClearMeter(void);
	int DrawBar();
	void SetBackground( LPDDSURFACEVERSION pDDBackSurf = NULL, CRect rcBack = CRect(0,0,0,0) );

	int Create(CWnd * ptr, CRect rcWin, 
		int fore, int back, int iVertical = 0);

	protected:
	LPDDSURFACEVERSION m_pDDSurf, m_pDDBackSurf;
	CRect m_rcBack;

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDDProgress)
	public:
	virtual BOOL DestroyWindow();
	//}}AFX_VIRTUAL

// Implementation
public:

	// Generated message map functions
protected:
	//{{AFX_MSG(CDDProgress)
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DDPROGRESS_H__7AE116C1_20BB_11D1_85FB_444553540000__INCLUDED_)
