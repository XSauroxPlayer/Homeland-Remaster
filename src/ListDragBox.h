// ListDragBox.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CListDragBox window

#ifndef LISTDRAGBOX
#define LISTDRAGBOX

#define CAN_RECEIVE 0x1
#define REMOVE_ON_XFER 0x2
#define CANNOT_MOVE 0x4

class Object;

#include "DDListBox.h"

class CListDragBox : public CListBox
{
	DECLARE_DYNAMIC( CListDragBox )
// Construction
public:
	CListDragBox();
	CObList *pList;
	virtual void InitialEntries( CObList *pList0 = NULL, unsigned int acc=0x0 );
	unsigned int access;
	virtual int CanAdd( Object *m_ob );
	virtual int CanRemove( Object *m_ob );
	virtual int Add( Object *m_ob, int iNum=1, int state=1 );
	virtual int Remove( Object *m_ob, int iNum=1 );

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListDragBox)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CListDragBox();

	// Generated message map functions
protected:
	//{{AFX_MSG(CListDragBox)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};


class Player;

class CListPlayerItems : public CListDragBox
{
	DECLARE_DYNAMIC( CListPlayerItems )
// Construction
public:
	CListPlayerItems() : CListDragBox() {};
	Player *player; // need this to test whether things can be added
	int CanAdd( Object *m_ob );
	int CanRemove( Object *m_ob );
	int Add( Object *m_ob, int iNum=1, int state=1 );
	int Remove( Object *m_ob, int iNum=1 );

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListPlayerItems)
	//}}AFX_VIRTUAL


// Implementation
public:
	virtual ~CListPlayerItems() {};

	// Generated message map functions
protected:
	//{{AFX_MSG(CListPlayerItems)
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};



class CListPlayerInUse : public CListDragBox
{
	DECLARE_DYNAMIC( CListPlayerInUse )
// Construction
public:
	CListPlayerInUse() : CListDragBox() {};
	Player *player; // need this to test whether things can be added
	int CanAdd( Object *m_ob );
	int CanRemove( Object *m_ob );
	int Add( Object *m_ob, int iNum=1, int state=1 );
	int Remove( Object *m_ob, int iNum=1 );

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListPlayerInUse)
	//}}AFX_VIRTUAL


// Implementation
public:
	virtual ~CListPlayerInUse() {};

	// Generated message map functions
protected:
	//{{AFX_MSG(CListPlayerInUse)
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};


#endif
/////////////////////////////////////////////////////////////////////////////
