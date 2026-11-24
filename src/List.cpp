#include "stdafx.h"
#include "Homeland.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#include <afx.h> 
#include "list.h"

void SortedOHList::Serialize( CArchive &ar ) {
	CObject::Serialize( ar );

	if (ar.IsStoring()) {
		// output list
	} else {
		// input list
	}
}