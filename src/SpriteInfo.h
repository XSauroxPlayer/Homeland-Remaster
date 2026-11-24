#if !defined(AFX_SPRITEINFO_H__868556C2_AF22_11D2_AFD2_D46009C10000__INCLUDED_)
#define AFX_SPRITEINFO_H__868556C2_AF22_11D2_AFD2_D46009C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// SpriteInfo.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSpriteInfo dialog

class CSpriteInfo : public CDialog
{
// Construction
public:
	CSpriteInfo(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSpriteInfo)
	enum { IDD = IDD_SPRITE };
	int		m_iCellsWide;
	CString	m_szFileName;
	//}}AFX_DATA
	CString m_szFullPath;


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSpriteInfo)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSpriteInfo)
	afx_msg void OnLoadFile();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SPRITEINFO_H__868556C2_AF22_11D2_AFD2_D46009C10000__INCLUDED_)
