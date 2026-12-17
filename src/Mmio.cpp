//-----------------------------------------------------------------
// MMIO Objects
// C++ Source - MMIO.cpp
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Inclusions
//-----------------------------------------------------------------
#include "stdafx.h"
#include "Homeland.h"
//-----------------------------------------------------------------
#include "MMIO.h"

//-----------------------------------------------------------------
// MFC Debugging Support
//-----------------------------------------------------------------
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


//-----------------------------------------------------------------
// CMMIO Public Methods
//-----------------------------------------------------------------
void
CMMIO::Open(const char* pszFileName, DWORD dwOpenFlags)
{
	app_assert(AfxIsValidString(pszFileName));
	m_hmmio = ::mmioOpen((char*)pszFileName, NULL, dwOpenFlags);
}

void
CMMIO::Open(CMMMemoryIOInfo &mmioinfo)
{
	app_assert( &mmioinfo != NULL );

	m_hmmio = ::mmioOpen(NULL, &mmioinfo, MMIO_READ | MMIO_COMPAT );

	if (m_hmmio != NULL) return;

	char msg[80];
	sprintf(msg, " Error loading resource: %p %ld", mmioinfo.pchBuffer, mmioinfo.cchBuffer );
	AfxMessageBox( msg );

	// report on error type
	switch( mmioinfo.wErrorRet ) {
	case MMIOERR_ACCESSDENIED :
		app_assert( FALSE /*MMIOERR_ACCESSDENIED*/ );
		break;
	case MMIOERR_INVALIDFILE :
		app_assert( FALSE /*MMIOERR_INVALIDFILE*/ );
		break;
	case MMIOERR_NETWORKERROR :
		app_assert( FALSE /*MMIOERR_NETWORKERROR*/ );
		break;
	case MMIOERR_PATHNOTFOUND :
		app_assert( FALSE /*MMIOERR_PATHNOTFOUND*/ );
		break;
	case MMIOERR_SHARINGVIOLATION :
		app_assert( FALSE /*MMIOERR_SHARINGVIOLATION*/ );
		break;
	case MMIOERR_TOOMANYOPENFILES :
		app_assert( FALSE /*MMIOERR_TOOMANYOPENFILES*/ );
		break;
	default:
		app_assert( FALSE );
	}

}
