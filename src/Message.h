#ifndef _MESSAGE_H_ 
#define _MESSAGE_H_ 
 
class CTalkWnd;

class CMessageNode : public CObject { 
public: 
	CObList node; 
	CMessageNode() : m_pFile( NULL ), m_pArchive( NULL ) {} 
	void Init(CTalkWnd *pTalkWnd, CString szFileName, CString szNodeName, CString szQuery = CString("")) { 
		m_pTalk = pTalkWnd;
		m_szFileName = szFileName;
		m_szNodeName = szNodeName; 
		m_szQuery = szQuery; 
		bye = 1; 
	} 
	~CMessageNode();
	CString m_szFileName;
	CString m_szNodeName;
	CString m_szNewNodeName;
	CString m_szMessage; 
	CString m_szQuery; 
	CString m_szFlagName; 
	CTalkWnd *m_pTalk;
	int m_iLineNum;
	char m_str[1000];
	int FlagValue; 
	int noptions; 
	int bye; 
	int MessageLoad(); 
	CFile *m_pFile;
	CArchive *m_pArchive;
	int FindNode( const CString &szNodeName );
	int ReadLineUnscrambled( const int &iLine, CString &szRead );
	int PullOffInt( CString &szString );
	CString PullOffString( CString &szString );
	CString PullOffMarkedString( CString &szString );
	int ParseCommands( const int &ignore );
	int GetNextNodes( const int &ignore );
	int Conditional( CString &szPhrase );
	int Set( CString &szPhrase );
	int Goto( CString &szPhrase );
	void ScanMessage( CString &szMessage );
}; 
 
#endif 

