#include "stdafx.h"
#include "Homeland.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include <afx.h> 
#include "Point3D.h"

void CPoint3D::Serialize( CArchive &ar ) {

	if (ar.IsStoring()) {
		ar << x << y << z;
	} else {
		ar >> x >> y >> z;
	}
}
