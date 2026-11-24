#ifndef _DDRECT_TRACKER_
#define _DDRECT_TRACKER_

/////////////////////////////////////////////////////////////////////////////
// CDDRectTracker
class Image;

class CDDRectTracker : public CRectTracker {
public:
	Image *m_pImage;
	CRect m_rcOld, m_rcCurrent, m_rcSrc; // need to store previous image
	Image *m_pOldImage, *m_pTmpImage;
	CDDRectTracker(LPCRECT lpSrcRect, UINT nStyle, Image *pImage);
	virtual ~CDDRectTracker();
	virtual void DrawTrackerRect( LPCRECT lpRect, CWnd* pWndClipTo, CDC* pDC, CWnd* pWnd );
	virtual void EndTrack();
	void DrawOld();
	void CopyScreen( const CRect &rcIntersect );
	void DrawToScreen();
};

#endif