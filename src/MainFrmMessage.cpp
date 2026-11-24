// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include <math.h>
#include <direct.h>
#include "Homeland.h"
#include "FileErrors.h"

#include "MainFrm.h"
#include "afxwin.h"

#include "object.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

void CMainFrame::ParseMessageFile() {

	// empty out old variables
	while (!m_MessageVars.IsEmpty()) delete m_MessageVars.RemoveHead();

	// read in save file descriptions
	CString filename = base_dir + load_dir + CString("MessageFile.h");

	try {
		CFile desc_file( filename, CFile::modeRead );
		CArchive ar( &desc_file, CArchive::load );

		int done = 0;
		while (!done) { 
			CString Line; 
			done = !ar.ReadString( Line );

			if (!done) {
				Line.TrimLeft(); 
				Line.TrimRight(); 
				int iWhiteSpace = Line.Find(' '); 
				CString szValue = Line.Right( Line.GetLength() - iWhiteSpace - 1 ); 
				CString szVarName = Line.Left( iWhiteSpace );
				int iValue = atoi( szValue ); 

				Object *pVar = new Object( szVarName );
				pVar->SetValue( iValue );
				m_MessageVars.AddHead( pVar );

				/*
				char msg[80];
				sprintf(msg, "%s %d", szVarName, iValue );
				AfxMessageBox( msg );
				*/
			}
		} 

		ar.Close();
		desc_file.Close();
	}
	catch( CFileException *e )
	{
		FileError( e );
	}


}