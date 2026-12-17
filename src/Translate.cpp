// Translate.cpp : see Translate.h

#include "stdafx.h"
#include "Translate.h"
#include "Settings.h"

#include <algorithm>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

// One piece of a pattern: literal text, or a printf field.
struct Piece {
	std::string szText;  // literal text, or the field as written ("%5.1f")
	char cConv = 0;      // 0 = literal; 's', 'd' (also i, u, x, ld...), 'f', 'c'
};

struct Pattern {
	std::vector<Piece> en;  // English, split into pieces
	std::vector<Piece> tr;  // the translation, split the same way
	size_t iLiteral = 0;    // letters of literal text: longer patterns are tried first
};

struct Table {
	std::unordered_map<std::string, std::string> exact;
	std::vector<Pattern> patterns;
	std::unordered_map<std::string, std::string> cache;
	std::unordered_set<std::string> logged;
	std::unordered_set<std::string> values;  // translated lines: drawn again, they are not missing
	FILE *pLog = NULL;
	bool bLoaded = false;
	std::mutex lock;
};

Table &GetTable()
{
	static Table s_Table;
	return s_Table;
}

// Splits a printf format into pieces; "%%" becomes a literal "%".
std::vector<Piece> SplitFormat( const std::string &sz )
{
	std::vector<Piece> pieces;
	std::string lit;
	for (size_t i = 0; i < sz.size(); i++) {
		if (sz[i] != '%') { lit += sz[i]; continue; }
		if (i + 1 < sz.size() && sz[i+1] == '%') { lit += '%'; i++; continue; }
		size_t j = i + 1;
		while (j < sz.size() && strchr( "-+ #0123456789.lh", sz[j] )) j++;
		if (j >= sz.size() || !strchr( "sdiuxXfgecp", sz[j] )) { lit += sz[i]; continue; }
		if (!lit.empty()) { pieces.push_back( { lit, 0 } ); lit.clear(); }
		char c = sz[j];
		if (strchr( "iuxXp", c )) c = 'd';
		if (strchr( "ge", c )) c = 'f';
		pieces.push_back( { sz.substr( i, j - i + 1 ), c } );
		i = j;
	}
	if (!lit.empty()) pieces.push_back( { lit, 0 } );
	return pieces;
}

bool IsField( const std::vector<Piece> &pieces )
{
	for (const Piece &p : pieces) if (p.cConv) return true;
	return false;
}

// Matches text[pos..] against pieces[k..], filling values; backtracks on %s.
bool MatchFrom( const std::string &text, size_t pos, const std::vector<Piece> &pieces,
	size_t k, std::vector<std::string> &values )
{
	if (k == pieces.size()) return pos == text.size();
	const Piece &p = pieces[k];
	if (!p.cConv) {
		if (text.compare( pos, p.szText.size(), p.szText ) != 0) return false;
		return MatchFrom( text, pos + p.szText.size(), pieces, k + 1, values );
	}
	if (p.cConv == 's') {
		// shortest value first; a value is never empty
		for (size_t end = pos + 1; end <= text.size(); end++) {
			values.push_back( text.substr( pos, end - pos ) );
			if (MatchFrom( text, end, pieces, k + 1, values )) return true;
			values.pop_back();
		}
		return false;
	}
	size_t end = pos;
	while (end < text.size() && text[end] == ' ') end++;  // %3d pads with spaces
	if (end < text.size() && (text[end] == '-' || text[end] == '+')) end++;
	size_t iDigits = end;
	if (p.cConv == 'c') end = pos < text.size() ? pos + 1 : pos;
	else {
		while (end < text.size() && (isdigit( (unsigned char) text[end] )
			|| (p.cConv == 'f' && text[end] == '.'))) end++;
		if (end == iDigits) return false;
	}
	if (end == pos) return false;
	values.push_back( text.substr( pos, end - pos ) );
	if (MatchFrom( text, end, pieces, k + 1, values )) return true;
	values.pop_back();
	return false;
}

std::string TrLine( const std::string &szLine, int iDepth );

// The translated pattern with the values put back in order.
std::string Fill( const Pattern &pat, const std::vector<std::string> &values, int iDepth )
{
	std::string out;
	size_t v = 0;
	for (const Piece &p : pat.tr) {
		if (!p.cConv) out += p.szText;
		else if (v < values.size()) {
			out += p.cConv == 's' ? TrLine( values[v], iDepth + 1 ) : values[v];
			v++;
		}
	}
	return out;
}

void LogMissing( Table &t, const std::string &szLine )
{
	if (!t.pLog || t.values.count( szLine ) || !t.logged.insert( szLine ).second) return;
	fprintf( t.pLog, "%s\n", szLine.c_str() );
	fflush( t.pLog );
}

// One line, without its leading and trailing blanks.
std::string TrCore( const std::string &szLine, int iDepth )
{
	Table &t = GetTable();
	auto it = t.exact.find( szLine );
	if (it != t.exact.end()) return it->second;
	if (iDepth < 3) {
		std::vector<std::string> values;
		for (const Pattern &pat : t.patterns) {
			bool bFits = true;  // every literal piece must be in the line
			for (const Piece &p : pat.en)
				if (!p.cConv && szLine.find( p.szText ) == std::string::npos) { bFits = false; break; }
			if (!bFits) continue;
			values.clear();
			if (MatchFrom( szLine, 0, pat.en, 0, values )) return Fill( pat, values, iDepth );
		}
		// a pile of items: "Arrow (20)"
		size_t open = szLine.rfind( " (" );
		if (open != std::string::npos && open > 0 && szLine.back() == ')'
			&& szLine.find_first_not_of( "0123456789", open + 2 ) == szLine.size() - 1
			&& szLine.size() > open + 3) {
			std::string szName = szLine.substr( 0, open );
			std::string szTr = TrCore( szName, iDepth + 1 );
			if (szTr != szName) return szTr + szLine.substr( open );
		}
	}
	if (iDepth == 0) LogMissing( t, szLine );
	return szLine;
}

std::string TrLine( const std::string &szLine, int iDepth )
{
	size_t a = szLine.find_first_not_of( " \t" );
	if (a == std::string::npos) return szLine;
	size_t b = szLine.find_last_not_of( " \t" ) + 1;
	std::string core = szLine.substr( a, b - a );
	bool bLetter = false;
	for (char c : core) if (isalpha( (unsigned char) c )) { bLetter = true; break; }
	if (!bLetter) return szLine;
	return szLine.substr( 0, a ) + TrCore( core, iDepth ) + szLine.substr( b );
}

void Load( Table &t )
{
	t.bLoaded = true;
	char szLog[MAX_PATH];
	DWORD n = ::GetEnvironmentVariableA( "HOMELAND_TRLOG", szLog, MAX_PATH );
	if (n != 0 && n < MAX_PATH) fopen_s( &t.pLog, szLog, "a" );

	const CString szPath = GetGameDir() + "Strings.txt";
	const CString szFile = LangFile( szPath );
	if (szFile == szPath) return;  // no table: English
	FILE *f = NULL;
	if (fopen_s( &f, szFile, "rb" ) != 0 || !f) return;
	std::string szKey, szText;
	bool bInEntry = false;
	auto Add = [&]() {
		if (!bInEntry) return;
		while (!szText.empty() && (szText.back() == '\n' || szText.back() == '\r')) szText.pop_back();
		if (!szKey.empty() && !szText.empty()) {
			std::vector<Piece> en = SplitFormat( szKey );
			if (IsField( en )) {
				Pattern pat;
				pat.en = en;
				pat.tr = SplitFormat( szText );
				for (const Piece &p : en) if (!p.cConv) for (char c : p.szText) if (isalpha( (unsigned char) c )) pat.iLiteral++;
				if (pat.iLiteral >= 2) t.patterns.push_back( pat );
			} else t.exact[szKey] = szText;
			t.values.insert( szText );
		}
		bInEntry = false;
	};
	char szBuf[4096];
	while (fgets( szBuf, sizeof(szBuf), f )) {
		std::string line( szBuf );
		while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) line.pop_back();
		if (line.compare( 0, 3, "== " ) == 0) {
			Add();
			szKey = line.substr( 3 );
			szText.clear();
			bInEntry = true;
		} else if (bInEntry && !line.empty()) {
			if (!szText.empty()) szText += ' ';
			szText += line;
		}
	}
	Add();
	fclose( f );
	std::stable_sort( t.patterns.begin(), t.patterns.end(),
		[]( const Pattern &a, const Pattern &b ) { return a.iLiteral > b.iLiteral; } );
}

// HOMELAND_TRTEST=<file>: each line of <file> (\n written as \\n) is translated
// once at start, "line => translation" into <file>.out.
void SelfTest()
{
	char szIn[MAX_PATH];
	DWORD n = ::GetEnvironmentVariableA( "HOMELAND_TRTEST", szIn, MAX_PATH );
	if (n == 0 || n >= MAX_PATH) return;
	FILE *fi = NULL, *fo = NULL;
	if (fopen_s( &fi, szIn, "rb" ) != 0 || !fi) return;
	if (fopen_s( &fo, CString( szIn ) + ".out", "wb" ) != 0 || !fo) { fclose( fi ); return; }
	char szBuf[4096];
	while (fgets( szBuf, sizeof(szBuf), fi )) {
		CString sz( szBuf );
		sz.TrimRight( "\r\n" );
		CString szText( sz );
		szText.Replace( "\\n", "\n" );
		CString szOut = Tr( szText );
		szOut.Replace( "\n", "\\n" );
		fprintf( fo, "%s => %s\r\n", (LPCSTR) sz, (LPCSTR) szOut );
	}
	fclose( fi );
	fclose( fo );
}

}  // namespace

CString Tr( const CString &szText )
{
	static bool s_bTested = false;
	if (!s_bTested) { s_bTested = true; SelfTest(); }
	Table &t = GetTable();
	std::lock_guard<std::mutex> guard( t.lock );
	if (!t.bLoaded) Load( t );
	if ((t.exact.empty() && t.patterns.empty() && !t.pLog) || szText.IsEmpty()) return szText;

	std::string text( (LPCSTR) szText );
	auto c = t.cache.find( text );
	if (c != t.cache.end()) return c->second.c_str();

	std::string out;
	size_t pos = 0;
	while (true) {  // the game breaks lines at \n and at \r ($LINE)
		size_t nl = text.find_first_of( "\r\n", pos );
		out += TrLine( text.substr( pos, nl == std::string::npos ? std::string::npos : nl - pos ), 0 );
		if (nl == std::string::npos) break;
		out += text[nl];
		pos = nl + 1;
	}
	if (t.cache.size() > 8192) t.cache.clear();
	t.cache[text] = out;
	return out.c_str();
}
