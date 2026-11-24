// TimeOfDay.h: interface for the CTimeOfDay class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TIMEOFDAY_H__BE955CA1_8A88_11D1_85FD_444553540000__INCLUDED_)
#define AFX_TIMEOFDAY_H__BE955CA1_8A88_11D1_85FD_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

class CTimeOfDay : public CObject  
{
	DECLARE_SERIAL( CTimeOfDay )
public:
	int m_iUpdated;
	CTimeOfDay();
	virtual ~CTimeOfDay();
	short m_iHour, m_iMinute;
	void Update( const unsigned long int &iTime );
	void ForwardHours( int iHours );
	long unsigned int m_iLastTime;
	CString m_szTimeOfDay;
	void MakeString();
	void Serialize( CArchive &ar );
};

#endif // !defined(AFX_TIMEOFDAY_H__BE955CA1_8A88_11D1_85FD_444553540000__INCLUDED_)
