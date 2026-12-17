// Journal.cpp : the remaster's quest journal (J key).
//
// Journal.txt (in the game folder, Lang\<language>\Journal.txt for a translation) lists
// chapters ("== name") and entries ("condition | text"); an entry is shown when its
// condition holds on the script variables (CMainFrame::m_MessageVars, set by SET in the
// scripts and saved with the game). Conditions: Var=N, Var>=N, Var<N, joined by &; a
// variable never set is 0. "{Var}" in a text is the value. "@key = text" lines are the window's words.
// The journal opens as a book: the entries now true are written into Journal.smb, in the
// scrambled script format CMessageNode reads, and a CTalkWnd shows it.

#include "stdafx.h"
#include "Homeland.h"
#include "MainFrm.h"
#include "Object.h"
#include "Sign.h"
#include "TalkWnd.h"
#include "Globals.h"
#include "Settings.h"

char ran0( long &idum );  // Message.cpp: the scripts' scrambling

namespace {

int VarValue( CObList &vars, const CString &szName )
{
	for (POSITION pos = vars.GetHeadPosition(); pos != NULL; ) {
		Object *pVar = (Object *) vars.GetNext( pos );
		if (pVar->GetName() == szName) return pVar->GetValue();
	}
	return 0;
}

// "A>=1 & B=2"
bool Holds( CObList &vars, CString szCond )
{
	while (!szCond.IsEmpty()) {
		CString szOne = szCond.SpanExcluding( "&" );
		szCond = szCond.Mid( min( szCond.GetLength(), szOne.GetLength() + 1 ) );
		szOne.Trim();
		if (szOne.IsEmpty()) continue;
		int iOp = szOne.FindOneOf( "<>=" );
		if (iOp <= 0) return false;
		CString szVar = szOne.Left( iOp ), szOp, szVal;
		szVar.Trim();
		szOp = szOne.Mid( iOp, szOne.Mid( iOp, 2 ) == ">=" || szOne.Mid( iOp, 2 ) == "<=" ? 2 : 1 );
		szVal = szOne.Mid( iOp + szOp.GetLength() );
		const int v = VarValue( vars, szVar ), n = atoi( szVal );
		bool b = szOp == "=" ? v == n : szOp == ">=" ? v >= n : szOp == "<=" ? v <= n
			: szOp == ">" ? v > n : v < n;
		if (!b) return false;
	}
	return true;
}

// Text as script lines of at most 70 bytes, broken at spaces (UTF-8 stays whole).
void AddWrapped( CStringArray &lines, const CString &szText )
{
	CString sz = szText;
	while (sz.GetLength() > 70) {
		int i = 70;
		while (i > 0 && sz[i] != ' ') i--;
		if (i == 0) i = 70;
		lines.Add( sz.Left( i ) );
		sz = sz.Mid( i );
		sz.TrimLeft();
	}
	if (!sz.IsEmpty()) lines.Add( sz );
}

bool WriteScript( const CString &szPath, const CStringArray &lines )
{
	FILE *f = NULL;
	if (fopen_s( &f, szPath, "wb" ) != 0 || f == NULL) return false;
	for (int i = 0; i < lines.GetSize(); i++) {
		const CString &sz = lines[i];
		long iRand = i;
		fputc( (unsigned char) (min( sz.GetLength(), 255 ) ^ ran0( iRand )), f );
		for (int j = 0; j < sz.GetLength() && j < 255; j++)
			fputc( (unsigned char) (sz[j] ^ ran0( iRand )), f );
	}
	fclose( f );
	return true;
}

}  // namespace

void CMainFrame::OpenJournal()
{
	if (traveller == NULL || m_bTalking || m_bTrading || m_bStatusing || m_bOpenContainer
		|| m_bEquiping || m_bSkillsing) return;

	FILE *f = NULL;
	if (fopen_s( &f, LangFile( base_dir + "Journal.txt" ), "rb" ) != 0 || f == NULL) return;
	CMapStringToString words;
	CStringArray chapters;  // names
	CArray<CStringArray *> texts;  // the true entries of each chapter
	char szLine[2048];
	while (fgets( szLine, sizeof(szLine), f )) {
		CString sz( szLine );
		sz.Trim();
		if (sz.IsEmpty() || sz[0] == '#') continue;
		if (sz[0] == '@') {
			int i = sz.Find( '=' );
			if (i > 0) {
				CString k = sz.Mid( 1, i - 1 ), v = sz.Mid( i + 1 );
				k.Trim(); v.Trim();
				words[k] = v;
			}
		} else if (sz.Left( 2 ) == "==") {
			CString szName = sz.Mid( 2 );
			szName.Trim();
			chapters.Add( szName );
			texts.Add( new CStringArray );
		} else if (texts.GetSize() > 0) {
			int i = sz.Find( '|' );
			if (i > 0 && Holds( m_MessageVars, sz.Left( i ) )) {
				CString szText = sz.Mid( i + 1 );
				szText.Trim();
				// {Var}: the variable's value
				for (int iOpen; (iOpen = szText.Find( '{' )) >= 0; ) {
					const int iClose = szText.Find( '}', iOpen );
					if (iClose < 0) break;
					CString szValue;
					szValue.Format( "%d", VarValue( m_MessageVars, szText.Mid( iOpen + 1, iClose - iOpen - 1 ) ) );
					szText = szText.Left( iOpen ) + szValue + szText.Mid( iClose + 1 );
				}
				texts[texts.GetSize() - 1]->Add( szText );
			}
		}
	}
	fclose( f );

	// NODE JOURNAL: the intro, then the chapters as answers; each chapter's node shows its
	// entries and goes back to the list
	CStringArray lines;
	CString szW;
	lines.Add( "NODE JOURNAL" );
	int iFull = 0;
	for (int c = 0; c < texts.GetSize(); c++) iFull += texts[c]->GetSize() > 0;
	AddWrapped( lines, (iFull ? (words.Lookup( "intro", szW ) ? szW : CString( "Journal" ))
		: (words.Lookup( "empty", szW ) ? szW : CString( "-" ))) + " $LINE" );
	lines.Add( "GOTO JOURNAL_LIST" );
	lines.Add( "" );
	lines.Add( "NODE JOURNAL_LIST" );
	lines.Add( "OPTIONS" );
	lines.Add( "BYE " + (words.Lookup( "close", szW ) ? szW : CString( "Close." )) );
	for (int c = (int) texts.GetSize() - 1; c >= 0; c--)  // the list shows them bottom up
		if (texts[c]->GetSize() > 0) {
			CString sz;
			sz.Format( "JOURNAL_%d %s", c, (LPCSTR) chapters[c] );
			lines.Add( sz );
		}
	for (int c = 0; c < texts.GetSize(); c++) {
		if (texts[c]->GetSize() == 0) continue;
		CString sz;
		sz.Format( "NODE JOURNAL_%d", c );
		lines.Add( "" );
		lines.Add( sz );
		for (int e = 0; e < texts[c]->GetSize(); e++)
			AddWrapped( lines, texts[c]->GetAt( e ) + " $LINE" );
		lines.Add( "GOTO JOURNAL_LIST" );
	}
	for (int c = 0; c < texts.GetSize(); c++) delete texts[c];

	if (!WriteScript( base_dir + "Journal.smb", lines )) return;
	Book *pBook = new Book();
	pBook->MessageNodeName = CString( "JOURNAL" );
	pBook->m_szMessageFileName = CString( "Journal.smb" );
	pBook->special_name = words.Lookup( "title", szW ) ? szW : CString( "Journal" );
	CTalkWnd *pTalk = new CTalkWnd( traveller, pBook, this );
	pTalk->m_iDestroyBook = 1;
}
