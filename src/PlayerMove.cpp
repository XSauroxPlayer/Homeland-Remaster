#include "stdafx.h"
#include "Homeland.h"

#include "PlayerMove.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


IMPLEMENT_SERIAL( PlayerMove, CObject, VERSIONABLE_SCHEMA|1 );
void PlayerMove::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	CObject::Serialize( ar );
}


IMPLEMENT_SERIAL( PlayerMoveTo, PlayerMove, VERSIONABLE_SCHEMA|1 );

void PlayerMoveTo::Serialize(CArchive& ar) {
	int nVersion;
	if (ar.IsLoading()) nVersion = ar.GetObjectSchema();
	ar.SerializeClass(RUNTIME_CLASS(PlayerMove));
	PlayerMove::Serialize( ar );

	if (ar.IsStoring()) {
		ar << x << y;
	} else {
		ar >> x >> y;
	}
}

CString PlayerMoveTo::GetDesc() {
	CString szMove;
	szMove.Format( "Move to:  %d, %d", x, y );
	return szMove;
}
