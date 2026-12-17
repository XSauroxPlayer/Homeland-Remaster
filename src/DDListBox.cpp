// DDListBox.cpp : implementation file
//

#include "stdafx.h"
#include "Homeland.h"
#include "DDListBox.h"
#include "Translate.h"
#include "Globals.h"
#include "Object.h"
#include "Colors.h"
#include "DDScrollBar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDDListBox

IMPLEMENT_DYNAMIC( CDDListBox, CListBox )

CDDListBox::CDDListBox() : CListBox (), m_pImage( NULL ), m_pBackground( NULL ),
    m_iAllowRedraw( 1 ), m_bPainting( FALSE ), m_pScrollBar( NULL ), m_iValid( 0 ),
	m_iTempValid( 0 )
{
    m_iItemWidth = 13 * 25;
    m_iItemHeight = CDDString::m_iCharHeight;
    m_iNumRows = 0;
    m_iLetterColor=CSTRINGCOLOR;
    m_iOutlineColor=CSTRINGOUTLINE;
    SetBackgroundColor();
    SetSelectColor();
	m_iTotPixLen = 100;
	m_iLBDown = 0;
	m_iType = 0;
}

CDDListBox::~CDDListBox()
{
    m_pScrollBar = NULL;

    if (m_pImage != NULL) {
        delete m_pImage;
        m_pImage = NULL;
    }

    CDDLBItem *pDDLBItem = NULL;
    int iSize = m_pDDLBItem.GetSize();
    for (int i=iSize-1; i>=0; i--) {
        pDDLBItem = m_pDDLBItem[i];
        m_pDDLBItem.RemoveAt( i );
        if (pDDLBItem != NULL) {
            for (int j=0; j< pDDLBItem->m_iNumLines; j++) 
                delete pDDLBItem->m_pString[j];
            delete pDDLBItem;
        }
    }
}

BOOL CDDListBox::Create( DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID ) {

    CRect rcThis( rect );
    BOOL ret = CListBox::Create( dwStyle, rect, pParentWnd, nID );

    // create background ddsurf
    m_pImage = new Image();
    m_pImage->UseSystemMemory();
    m_pImage->Set( rcThis.Width(), rcThis.Height(), 0, 0, 0, 1, 1 );

    m_iNumRows = rcThis.Height() / CDDString::m_iCharHeight;
    m_iTotPixLen = rcThis.Width();

    return ret;
}

BOOL CDDListBox::SubclassDlgItem( UINT nID, CWnd* pParent ) {
    BOOL ret = CListBox::SubclassDlgItem( nID, pParent );

    CRect rcThis;
    GetClientRect( rcThis );
    m_iNumRows = rcThis.Height() / CDDString::m_iCharHeight;
    m_iTotPixLen = rcThis.Width();

    // create background ddsurf
    if (m_pImage != NULL) {
        delete m_pImage;
        m_pImage = NULL;
    }
    // create background ddsurf
    m_pImage = new Image();
    m_pImage->UseSystemMemory();
    m_pImage->Set( rcThis.Width(), rcThis.Height(), 0, 0, 0, 1, 1 );

    return ret;
}

BEGIN_MESSAGE_MAP(CDDListBox, CListBox)
    //{{AFX_MSG_MAP(CDDListBox)
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
	ON_WM_MOUSEMOVE()
	ON_WM_KILLFOCUS()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_CAPTURECHANGED()
	ON_WM_KEYDOWN()
	ON_WM_KEYUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDDListBox message handlers

void CDDListBox::SetBackground( Image *pBackground, CRect rcBack ) {
    m_pBackground = pBackground;
    m_rcBack = rcBack;
}

int CDDListBox::DrawBackground( CRect rcDraw, CPoint ptDraw ) {
    if (m_pImage == NULL) return 0;

    // first renormalize
    while (rcDraw.top > m_rcBack.bottom) {
        rcDraw.top -= m_rcBack.Height();
        rcDraw.bottom -= m_rcBack.Height();
    }
    if (rcDraw.top < 0) {
        rcDraw.top += m_rcBack.Height();
        rcDraw.bottom += m_rcBack.Height();
    }

    // get client rect
    CRect rcThis;
    GetClientRect( rcThis );

    // easy case is if its all in the one background image
    if (rcDraw.bottom < m_rcBack.bottom) {
        int iX = ptDraw.x, iY = ptDraw.y;
        GetWindowRect( rcThis );
        CRect rcDest(rcThis.left, iY, rcThis.right, iY + rcDraw.Height() );
		/*
        if (rcDest.left < rcThis.left)
        {
            rcDraw.left -= (rcDest.left - rcThis.left);
            iX = rcDest.left = rcThis.left;
        } else if (rcDest.left >= rcThis.right) return FALSE;
        if (rcDest.right >= rcThis.right) 
        {
            rcDraw.right -= rcDest.right - (rcThis.right-1);
            rcDest.right = rcThis.right-1;
        } else if (rcDest.right < rcThis.left) return FALSE;
        if (rcDest.top < rcThis.top)
        {
            rcDraw.top -= (rcDest.top - rcThis.top);
            iY = rcDest.top = rcThis.top;
        } else if (rcDest.top >= rcThis.bottom) return FALSE;
        if (rcDest.bottom >= rcThis.bottom)
        {
            rcDraw.bottom -= rcDest.bottom - (rcThis.bottom-1);
            rcDest.bottom = rcThis.bottom - 1;
        } else if (rcDest.bottom < rcThis.top) return FALSE;

        rcDest = CRect( iX, iY, iX+rcDraw.Width(), iY+rcDraw.Height() );
		*/
		CRect rcSrc = rcDraw;
		rcSrc.OffsetRect( m_rcBack.TopLeft() );
        CPoint3D ptDest( rcDraw.left, rcDraw.top, 0 );
  		int iSaveColorKey = m_pBackground->m_iNoColorKey;
		m_pBackground->m_iNoColorKey = 1;
		m_pBackground->put( m_pImage->m_pSurf[0].m_pDDSurface, ptDest, rcDraw,
            rcSrc, 0, 0 );
		m_pBackground->m_iNoColorKey = iSaveColorKey;

        JustRedrew( rcDest ); // for mouse

        return 1;
    }               

    // harder case is when its split between two... gotta draw twice
    {
        int iX = ptDraw.x, iY = ptDraw.y;
        CRect rcTop( rcDraw.left, rcDraw.top, rcDraw.right, m_rcBack.Height() );
        GetWindowRect( rcThis );
        CRect rcDest(rcThis.left, iY, rcThis.right, iY + rcTop.Height() );
        if (rcDest.left < rcThis.left)
        {
            rcTop.left -= (rcDest.left - rcThis.left);
            iX = rcDest.left = rcThis.left;
        } else if (rcDest.left >= rcThis.right) return FALSE;
        if (rcDest.right >= rcThis.right) 
        {
            rcTop.right -= rcDest.right - (rcThis.right-1);
            rcDest.right = rcThis.right-1;
        } else if (rcDest.right < rcThis.left) return FALSE;
        if (rcDest.top < rcThis.top)
        {
            rcTop.top -= (rcDest.top - rcThis.top);
            iY = rcDest.top = rcThis.top;
        } else if (rcDest.top >= rcThis.bottom) return FALSE;
        if (rcDest.bottom >= rcThis.bottom)
        {
            rcTop.bottom -= rcDest.bottom - (rcThis.bottom-1);
            rcDest.bottom = rcThis.bottom - 1;
        } else if (rcDest.bottom < rcThis.top) return FALSE;
        rcDest = CRect( iX, iY, iX+rcTop.Width(), iY+rcTop.Height() );
        CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
        m_pImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
            rcTop, 0, 0 );

        JustRedrew( rcDest ); // for mouse

    }

    int iX = ptDraw.x, iY = ptDraw.y + m_rcBack.Height() - rcDraw.top;
    int iBotHeight = rcDraw.bottom - m_rcBack.Height();
    CRect rcBot( rcDraw.left, 0, rcDraw.right, iBotHeight );
    GetWindowRect( rcThis );
    CRect rcDest(rcThis.left, iY, rcThis.right, iY + iBotHeight );
    if (rcDest.left < rcThis.left)
    {
        rcBot.left -= (rcDest.left - rcThis.left);
        iX = rcDest.left = rcThis.left;
    } else if (rcDest.left >= rcThis.right) return FALSE;
    if (rcDest.right >= rcThis.right) 
    {
        rcBot.right -= rcDest.right - (rcThis.right-1);
        rcDest.right = rcThis.right-1;
    } else if (rcDest.right < rcThis.left) return FALSE;
    if (rcDest.top < rcThis.top)
    {
        rcBot.top -= (rcDest.top - rcThis.top);
        iY = rcDest.top = rcThis.top;
    } else if (rcDest.top >= rcThis.bottom) return FALSE;
    if (rcDest.bottom >= rcThis.bottom)
    {
        rcBot.bottom -= rcDest.bottom - (rcThis.bottom-1);
        rcDest.bottom = rcThis.bottom - 1;
    } else if (rcDest.bottom < rcThis.top) return FALSE;
    rcDest = CRect( iX, iY, iX+rcBot.Width(), iY+rcBot.Height() );
    CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
    m_pImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
        rcBot, 0, 0 );

    JustRedrew( rcDest ); // for mouse

    return 1;
}

int CDDListBox::GetRows() {
    int iRows = 0;
    for (int i=0; i<m_pDDLBItem.GetSize(); i++) {
        if (m_pDDLBItem[i] != NULL) 
            iRows += m_pDDLBItem[i]->m_iNumLines;
    }
    return iRows;
}

void CDDListBox::OnPaint() 
{
    if (m_pImage == NULL) return;
    if (!(GetStyle() & LBS_OWNERDRAWFIXED) && !(GetStyle() & LBS_OWNERDRAWVARIABLE)) {
        CListBox::OnPaint();
        return;
    }

    if (!m_iAllowRedraw) return;
    //CPaintDC dc(this); // device context for painting

    // Retrieve Invalid Rect for use throughout paint handler
    CRect rcInvalid, rcThis;
    GetUpdateRect( rcInvalid ); 
    GetClientRect( rcThis );
    
    int iDone = 0;
    int iWhich = GetTopIndex();

    // set m_bPainting so that buttons won't redraw in DrawItem
    m_bPainting = TRUE;
    while (!iDone && iWhich-GetTopIndex() < m_iNumRows && iWhich < GetCount()) {
        CRect rcItem, rcTemp;
        GetItemRect( iWhich, rcItem );

        if (rcTemp.IntersectRect( rcItem, rcThis)) {
            // If the item falls inside of our original invalid rect then redraw it
            // by calling the overidable virtual function DrawItem()
            if( rcTemp.IntersectRect( rcItem, rcInvalid ) )
            {
                DRAWITEMSTRUCT drawitem;
                ::ZeroMemory(&drawitem, sizeof(drawitem));
                drawitem.itemID = iWhich;
                drawitem.rcItem = rcItem;
                if (iWhich == GetCurSel()) drawitem.itemState |= ODS_SELECTED;
                DrawItem( &drawitem ) ;
            }
        } else iDone = 1;
        iWhich++;
    }

    CRect rcBottom;
    if (iWhich==0) rcBottom = CRect( 0, 0, rcThis.Width() , 0 );
    else GetItemRect( iWhich-1, rcBottom );
    if (rcBottom.bottom < rcThis.bottom) {
        // fill in background at bottom
        if (m_pBackground != NULL) {
            CRect rcDraw( 0, rcBottom.bottom, rcBottom.Width(), rcThis.bottom );
            DrawBackground( rcDraw, rcDraw.TopLeft() );
        } else {
            rcBottom.top = rcBottom.bottom;
            rcBottom.bottom = rcThis.bottom;
            DDBLTFX ddbltfx;
            ddbltfx.dwSize = sizeof(DDBLTFX);
            ddbltfx.dwFillColor = GetColor( m_iBackgroundColor );
            HRESULT hresult;
            if ((hresult=m_pImage->m_pSurf[0].m_pDDSurface->Blt( rcBottom, NULL, NULL, DDBLT_WAIT |
                DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
                if (hresult == DDERR_SURFACELOST) {
                    m_pImage->m_pSurf[0].m_pDDSurface->Restore();
                    if ((hresult=m_pImage->m_pSurf[0].m_pDDSurface->Blt( rcBottom, NULL, NULL, DDBLT_WAIT |
                        DDBLT_COLORFILL, &ddbltfx)) != DD_OK) return;
                }
            }
        }
	}

    // now send to screen 
    CRect rcWindow;
    GetWindowRect( rcWindow );
    CRect rcDest( rcWindow.left, rcWindow.top, 
        rcWindow.left+rcThis.Width(), rcWindow.top+rcThis.Height() );
    CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
    m_pImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
        rcThis, 0, 0 );
    m_pImage->put( GetPrimaryDDSurface( 1 ), ptDest, rcDest,
        rcThis, 0, 0 );

    JustRedrew( rcDest, 1 ); // for mouse

    // reset painting so buttons will redraw in DrawItem
    m_bPainting = FALSE;
    ValidateRect( NULL );

    if (m_pScrollBar != NULL) {
        m_pScrollBar->SetBarPos();
    }
   // Do not call CListDragBox::OnPaint() for painting messages
}

void CDDListBox::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct) {
    if (!(GetStyle() & LBS_OWNERDRAWFIXED) && !(GetStyle() & LBS_OWNERDRAWVARIABLE)) return;
    int iItemID = lpMeasureItemStruct->itemID;

    // looks like list boxes ignore the itemWidth, but here it is anyway
    lpMeasureItemStruct->itemWidth = m_iTotPixLen ;
    if (GetStyle() & LBS_OWNERDRAWFIXED) {
        lpMeasureItemStruct->itemHeight = m_iItemHeight;
        return;
    }

    // get item height
    LPCTSTR szItem = (LPCTSTR) lpMeasureItemStruct->itemData;

    CString szSplit( Tr( szItem ) );
    int iNumLines = 0;
    // parse the lines and add them in
    while (szSplit.GetLength() > 0) {

        // first look for a carriage return in first n characters
        int iPixelLength = 0, iLastSpace = -1, iExtraChar = 0;
        for (int i=0; i < szSplit.GetLength(); i++) {
            if (szSplit[i] == '\r' || szSplit[i] == '\n') {
                iLastSpace = i;
                iExtraChar = 1;
                break;
            } else {
				// accumulate pixel length... mark each space as the
				// potential cutoff
				int iTotPixelLength;
				int iCharWidth = CDDString::CharSize( szSplit[i] );
				if (iNumLines > 0) 
					iTotPixelLength = m_iTotPixLen - CDDString::CharSize( ' ' );
				else
					iTotPixelLength = m_iTotPixLen;
				if (iPixelLength + iCharWidth > iTotPixelLength) {
					// get out... iLastSpace will be the split point
					break;
				}
				iPixelLength += iCharWidth;
				if (szSplit[i] == ' ') iLastSpace = i;
            }
        }
        if (i==szSplit.GetLength()) iLastSpace = i;
        app_assert( iLastSpace >= 0 );

        iNumLines++;

        // iExtraChar knocks out the '\r', etc.
        szSplit = szSplit.Right( szSplit.GetLength() - iLastSpace - iExtraChar ); 
        szSplit.TrimLeft();
        szSplit.TrimRight();
    }

    lpMeasureItemStruct->itemHeight = m_iItemHeight * iNumLines;

/*
typedef struct tagMEASUREITEMSTRUCT {
    UINT   CtlType;
    UINT   CtlID;
    UINT   itemID;
    UINT   itemWidth;
    UINT   itemHeight;
    DWORD  itemData
} MEASUREITEMSTRUCT;
*/
}

int CDDListBox::CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct) {
    // TODO: Add your code to determine the sorting order of the specified items
    // return -1 = item 1 sorts before item 2
    // return 0 = item 1 and item 2 sort the same
    // return 1 = item 1 sorts after item 2
    
    return -1;
}

void CDDListBox::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) {
    if (m_pImage == NULL) return;
    if (!(GetStyle() & LBS_OWNERDRAWFIXED) && !(GetStyle() & LBS_OWNERDRAWVARIABLE)) return;
    if (!m_iAllowRedraw) return;
/*
typedef struct tagDRAWITEMSTRUCT {
    UINT   CtlType;
    UINT   CtlID;
    UINT   itemID;
    UINT   itemAction;
    UINT   itemState;
    HWND   hwndItem;
    HDC    hDC;
    RECT   rcItem;
    DWORD  itemData;
} DRAWITEMSTRUCT;
*/
    // blit this rectangle to the screen
    DDBLTFX ddbltfx;
    ddbltfx.dwSize = sizeof(DDBLTFX);

    int iWhich = lpDrawItemStruct->itemID;
    if (iWhich < 0 || iWhich >= m_pDDLBItem.GetSize()) return;

    int iSelected = ( lpDrawItemStruct->itemState & ODS_SELECTED );

    CRect rcWhere( lpDrawItemStruct->rcItem );
    //rcWhere.right -= 23;
    //ClientToScreen( rcWhere );
    CRect rcClipRect;
    //GetWindowRect( rcClipRect );
    GetClientRect( rcClipRect );
    if (m_pDDLBItem.GetSize() <= iWhich) return;

    // fill in background
    CRect rcTemp;
    if (rcTemp.IntersectRect( rcClipRect, rcWhere)) {
		int iMouseOver = rcTemp.PtInRect( m_ptMousePos );
		if (m_iType == 0) iSelected = rcTemp.PtInRect( m_ptMouseLBDown );
		if (m_iLBDown) {
			if (iMouseOver) {
				if (rcTemp.PtInRect( m_ptMouseLBDown )) m_iTempValid = 1;
				else m_iTempValid = 0;
			}
		}
		enum { NATURAL, MOUSE_OVER, SELECTED, SELECTED_NOT_OVER };
		int iBackground = NATURAL;
		if (iSelected && iMouseOver) iBackground = SELECTED;
		if (iSelected && !iMouseOver && m_iType==0) iBackground = SELECTED_NOT_OVER;
		if (iSelected && m_iType==1) iBackground = SELECTED;
		if (!iSelected && iMouseOver && !m_iLBDown) iBackground = MOUSE_OVER;
		if (!iSelected && !iMouseOver) iBackground = NATURAL;
        if (m_pBackground != NULL && iBackground == NATURAL ) {
            CRect rcDraw( 0, (iWhich-GetTopIndex())*rcWhere.Height(), 
				rcTemp.Width(), (iWhich+1-GetTopIndex())*rcWhere.Height() );
            //DrawBackground( rcDraw, rcTemp.TopLeft() );
            DrawBackground( rcTemp, rcTemp.TopLeft() );
        } else {
            if (iBackground == SELECTED) ddbltfx.dwFillColor = GetColor( m_iSelectColor );
			else if (iBackground == MOUSE_OVER || iBackground == SELECTED_NOT_OVER)
				ddbltfx.dwFillColor = GetColor( CRED );
			else ddbltfx.dwFillColor = GetColor( m_iBackgroundColor );
            HRESULT hresult;
            if ((hresult=m_pImage->m_pSurf[0].m_pDDSurface->Blt( rcTemp, NULL, NULL, DDBLT_WAIT |
                DDBLT_COLORFILL, &ddbltfx)) != DD_OK) {
                if (hresult == DDERR_SURFACELOST) {
                    m_pImage->m_pSurf[0].m_pDDSurface->Restore();
                    if ((hresult=m_pImage->m_pSurf[0].m_pDDSurface->Blt( rcTemp, NULL, NULL, DDBLT_WAIT |
                        DDBLT_COLORFILL, &ddbltfx)) != DD_OK) return;
                }
            }
        }
    }

    if (m_pDDLBItem[iWhich] == NULL) return;

    for (int i=0; i<m_pDDLBItem[iWhich]->m_iNumLines; i++) {
        CDDString *pDDString = (m_pDDLBItem[iWhich])->m_pString[i];
        if (pDDString != NULL) {
            CPoint pt = rcWhere.TopLeft();
            pt.y += i * CDDString::m_iCharHeight;
            pDDString->DrawString( m_pImage, pt, rcClipRect );
        }
    }

    if (!m_bPainting) {
        // now send to screen 
        CRect rcWindow;
        GetWindowRect( rcWindow );
        LPDDSURFACEVERSION pDDPSurf = GetPrimaryDDSurface();
        CRect rcDest( rcWindow.left, rcWindow.top, 
            rcWindow.left+rcClipRect.Width(), rcWindow.top+rcClipRect.Height() );
        CPoint3D ptDest( rcDest.left, rcDest.top, 0 );
        m_pImage->put( GetPrimaryDDSurface(), ptDest, rcDest,
            rcClipRect, 0, 0 );

        JustRedrew( rcDest ); // for mouse

    }

}

int CDDListBox::Insert( const CString &szItem, int iWhere, int iColor, int iOutlineColor ) {

    // make sure its created -- need the sizing
    if (iColor==-1) iColor = m_iLetterColor;
    if (iOutlineColor==-1) iOutlineColor = m_iOutlineColor;
    int iWhich;
    if (iWhere==-1) iWhich = CListBox::AddString( szItem );
    else iWhich = CListBox::InsertString( iWhere, szItem );

    // split string onto several lines
    // need this height before the string can be inserted
    CString szSplit( Tr( szItem ) );
    CDDLBItem *pDDLBItem = new CDDLBItem();
    pDDLBItem->m_iNumLines = 0;

    // parse the lines and add them in
    while (szSplit.GetLength() > 0) {

        // first look for a carriage return in first n characters
        int iPixelLength = 0, iLastSpace = -1, iExtraChar = 0;
        for (int i=0; i < szSplit.GetLength(); i++) {
            if (szSplit[i] == '\r' || szSplit[i] == '\n') {
                iLastSpace = i;
                iExtraChar = 1;
                break;
            } else {
                // accumulate pixel length... mark each space as the
                // potential cutoff
				int iTotPixelLength;
                int iCharWidth = CDDString::CharSize( szSplit[i] );
                if (pDDLBItem->m_iNumLines > 0) 
                    iTotPixelLength = m_iTotPixLen - CDDString::CharSize( ' ' );
                else
                    iTotPixelLength = m_iTotPixLen;
                if (iPixelLength + iCharWidth > iTotPixelLength) {
                    // get out... iLastSpace will be the split point
                    break;
                }
                iPixelLength += iCharWidth;
                if (szSplit[i] == ' ') iLastSpace = i;
            }
        }
        if (i==szSplit.GetLength()) iLastSpace = i;
        app_assert( iLastSpace >= 0 );

        CString szLeft = szSplit.Left( iLastSpace );
        szLeft.TrimLeft();
        szLeft.TrimRight();
        if (pDDLBItem->m_iNumLines > 0) szLeft = CString(" ") + szLeft;

        CDDString *pDDString = new CDDString( szLeft, iColor, iOutlineColor );
        pDDLBItem->m_pString.SetAtGrow( pDDLBItem->m_iNumLines, pDDString );
        pDDLBItem->m_iNumLines++;

        // iExtraChar knocks out the '\r', etc.
        szSplit = szSplit.Right( szSplit.GetLength() - iLastSpace - iExtraChar ); 
        szSplit.TrimLeft();
        szSplit.TrimRight();
    }

    m_pDDLBItem.SetAtGrow( iWhich, pDDLBItem );

    if (m_pScrollBar != NULL) {
        m_pScrollBar->m_iHiddenMax = GetRows() - m_iNumRows;
		m_pScrollBar->Reset(); // set it back at top
		m_pScrollBar->SetBarPos();
    }

    return iWhich;
}

void CDDListBox::ResetContent( ) {
    CDDLBItem *pDDLBItem = NULL;
    int iSize = m_pDDLBItem.GetSize();
    for (int i=iSize-1; i>=0; i--) {
        pDDLBItem = m_pDDLBItem[i];
        if (pDDLBItem == NULL) continue;
        for (int j=0; j< pDDLBItem->m_iNumLines; j++) 
            delete pDDLBItem->m_pString[j];
        delete pDDLBItem;
        m_pDDLBItem[i] = NULL;
    }
    m_pDDLBItem.RemoveAll();

    if (m_pScrollBar != NULL) {
        m_pScrollBar->m_iHiddenMax = 0;
		m_pScrollBar->SetBarPos();
    }

    CListBox::ResetContent();
    
}

int CDDListBox::AddString( LPCTSTR lpszItem ) {
    return Insert( CString(lpszItem) );
}

BOOL CDDListBox::OnEraseBkgnd(CDC* pDC) 
{
    //BOOL ret = CListDragBox::OnEraseBkgnd(pDC);

    //need to redraw the items
    InvalidateRect( NULL, FALSE );
    OnPaint();
    return 1;
}


void CDDListBox::DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct) 
{
    int iWhich = lpDeleteItemStruct->itemID;

    if (iWhich < m_pDDLBItem.GetSize()) {
        CDDLBItem *pDDLBItem = NULL;
        pDDLBItem = m_pDDLBItem[iWhich];
        if (pDDLBItem != NULL) {
            m_pDDLBItem.RemoveAt( iWhich );
            for (int j=0; j< pDDLBItem->m_iNumLines; j++) 
                delete pDDLBItem->m_pString[j];
            if (pDDLBItem != NULL) delete pDDLBItem;
        }
    }
    
    CListBox::DeleteItem(lpDeleteItemStruct);
}


void CDDListBox::OnMouseMove(UINT nFlags, CPoint point) 
{
	SetFocus();
	m_ptMousePos = point;
	
	CListBox::OnMouseMove(nFlags, point);
	RedrawWindow();
}

void CDDListBox::OnKillFocus(CWnd* pNewWnd) 
{
	CListBox::OnKillFocus(pNewWnd);
	
	m_ptMousePos = CPoint(-1,-1);
	RedrawWindow();
	
}

void CDDListBox::OnLButtonDown(UINT nFlags, CPoint point) 
{
	m_iLBDown = 1;
	m_ptMouseLBDown = point;
	
	CListBox::OnLButtonDown(nFlags, point);
	RedrawWindow();
}

void CDDListBox::OnLButtonUp(UINT nFlags, CPoint point) 
{
	m_iTempValid = m_iValid = 0;
	RedrawWindow();
	m_iLBDown = 0;
	m_ptMouseLBDown = CPoint(-1,-1);
	if (m_iTempValid) m_iValid = 1;
	CRect rcClient;
	GetClientRect( rcClient );
	
	CListBox::OnLButtonUp(nFlags, point);
}


void CDDListBox::OnCaptureChanged(CWnd *pWnd) 
{
	m_ptMousePos = CPoint(-1,-1);
	RedrawWindow();
	
	CListBox::OnCaptureChanged(pWnd);
}

void CDDListBox::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
		WPARAM wParam;
		LPARAM lParam;
		wParam = nChar;
		lParam = (LPARAM) nFlags;
		CWnd *pParent = GetParent();
		if (pParent != NULL) 
			pParent->PostMessage( WM_KEYDOWN, wParam, lParam );
	
	CListBox::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CDDListBox::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
		WPARAM wParam;
		LPARAM lParam;
		wParam = nChar;
		lParam = (LPARAM) nFlags;
		CWnd *pParent = GetParent();
		if (pParent != NULL) 
			pParent->PostMessage( WM_KEYUP, wParam, lParam );
	
	CListBox::OnKeyUp(nChar, nRepCnt, nFlags);
}
