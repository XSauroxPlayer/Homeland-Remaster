#ifndef _CDSOUND_H_
#define _CDSOUND_H_

#include <MMSystem.h>
#include <DSound.h>
class CMainFrame;

class CDSound {
public:
	CDSound();
	CDSound( const int &iWaveID );
	CDSound( const CString &szFileName );

	~CDSound();
	void Restore();
	BOOL Verify();
	BOOL SetWave();
	BOOL SetWave( const int &iWaveID );
	BOOL SetWave( const CString &szFileName );
	int Play( int Pan=0, int Vol=0, int iLooping=0 );
	int Play( CPoint ptSrc, int iLooping=0 );
	int IsPlaying();
	int GetVolume();
	int Stop();
	friend CMainFrame;
	static BOOL m_bDirectSound, m_bSoundOn;
	static int m_iVolume;
	static double m_VolMult[11];
private:
	LPDIRECTSOUNDBUFFER m_pDSBuffer;
	int m_ID;
	CString m_szFileName;
};

extern int PlaySound( CDSound **pSound, int iSound, const int &iNumTries );

#endif