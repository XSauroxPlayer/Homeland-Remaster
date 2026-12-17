// Translate.h : the interface texts in the chosen language
//
// The game builds its interface texts in English (item, spell and creature names,
// messages, descriptions) and draws them with CDDString, CDDEdit and CDDListBox.
// Those three pass every text through Tr() just before drawing, so the texts stay
// English everywhere else (saves, comparisons, the world files).
//
// The table is Lang\<language>\Strings.txt (cp1252): blocks of "== <English line>"
// followed by the translated line, built by tools/lang.py from the "English =
// translation" lines of lang/<language>/glossary.txt and strings.txt. Tr() works line by line: a line with an entry is replaced; an
// English line with printf fields (%s, %d, %5.1f...) is a pattern, and a text that
// fits it takes the translated line with the same fields in the same order, the
// %s values translated in their turn. Lines without an entry stay as they are.
// No table (English) means no change.
//
// HOMELAND_TRLOG=<file> appends every line drawn without an entry to <file>, once.
// HOMELAND_TRTEST=<file> translates the lines of <file> at start into <file>.out.

#pragma once

CString Tr( const CString &szText );
