// GroupTreeCtrl.h : header file
//

#ifndef _GROUP_TREE_CTRL_H_
#define _GROUP_TREE_CTRL_H_
/////////////////////////////////////////////////////////////////////////////
// CGroupTreeCtrl window

class Group;

class CGroupTreeCtrl : public CTreeCtrl
{
// Construction
public:
	CGroupTreeCtrl();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGroupTreeCtrl)
	//}}AFX_VIRTUAL

	CImageList *m_pDragImage;
	CObject *m_pChosenObject, *m_pDoubleClick;
	CPoint DragPoint;
	HTREEITEM h_DragItem;
	CObList *m_pList;
	int m_iProcessing, m_iReset;
	void Initialize( CObList &m_ObList );
	void Reset( CObList &m_ObList );
	void MemberLoop(CObList &m_pMember, const HTREEITEM &hParentItem );
	void AddGroup( Group *pGroup, Group *pAddToGroup );
	void DeleteTreeChildren( const HTREEITEM &m_Item );

// Implementation
public:
	virtual ~CGroupTreeCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(CGroupTreeCtrl)
	afx_msg void OnBegindrag(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

#endif
/////////////////////////////////////////////////////////////////////////////
