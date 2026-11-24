// DSound.cpp : implementation of the CDSound class
//

#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"
#include "afxwin.h"
#include "Wave.h"
#include "DSound.h"
#include "FileIO.h"
#include <math.h>

// Removed from dsound.h after DirectX 5; this is its original value.
#ifndef DSBCAPS_CTRLDEFAULT
#define DSBCAPS_CTRLDEFAULT (DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRLPAN | DSBCAPS_CTRLVOLUME)
#endif

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDSound

BOOL CDSound::m_bDirectSound, CDSound::m_bSoundOn;
int CDSound::m_iVolume;
double CDSound::m_VolMult[11];

static CPtrList SoundList;

CDSound::CDSound() : m_pDSBuffer( NULL ) {
	SoundList.AddHead( this );
	m_ID = -1;
}

CDSound::CDSound( const int &iWaveID ) : m_pDSBuffer( NULL ), m_szFileName("") {
	SoundList.AddHead( this );
	int iOK = SetWave( iWaveID );
	app_assert( iOK );
}

CDSound::CDSound( const CString &szFileName ) : m_pDSBuffer( NULL ), m_ID( -1 ) {
	SoundList.AddHead( this );
	int iOK = SetWave( szFileName );
	//app_assert( iOK );
}

CDSound::~CDSound() {
	POSITION POS = SoundList.Find( this );
	if (POS != NULL) SoundList.RemoveAt( POS );

	// get DirectSound from mainfram
	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame == NULL) return;
	if (pMainFrame->m_pDirectSound == NULL) return;

	if (m_pDSBuffer != NULL) {
		m_pDSBuffer->Stop();
		m_pDSBuffer->Release();
	}
	m_pDSBuffer = NULL;
}

void CMainFrame::StopAllSounds() {
	POSITION POS = SoundList.GetHeadPosition();
	while (POS != NULL) {
		CDSound *pSound = (CDSound *) SoundList.GetNext( POS );
		pSound->Stop();
	}
}

void CDSound::Restore() {
	if (m_pDSBuffer != NULL)
		m_pDSBuffer->Restore();
}

BOOL CDSound::Verify() {
	DWORD dwStatus;
	if (m_pDSBuffer == NULL) return FALSE;

	m_pDSBuffer->GetStatus( &dwStatus );
	if (dwStatus == DSBSTATUS_BUFFERLOST) {
		Restore();
		SetWave( m_ID );
		m_pDSBuffer->GetStatus( &dwStatus );
		if (dwStatus == DSBSTATUS_BUFFERLOST) return FALSE;
	}
	return TRUE;
}

BOOL CDSound::SetWave( const CString &szFileName ) {
	m_szFileName = szFileName;
	m_ID = -1;
	return SetWave();
}

BOOL CDSound::SetWave( const int &iWaveID ) {
	m_ID = iWaveID;
	m_szFileName = CString("");
	return SetWave();
}

BOOL CDSound::SetWave() {

	if (!m_bDirectSound) return TRUE;

	// get DirectSound from mainfram
	LPDIRECTSOUND pDirectSound = ((CMainFrame *) AfxGetMainWnd())->m_pDirectSound;
	if (pDirectSound == NULL) {
		TRACE("DirectSound is NULL in SetWave()\n");
		return TRUE;
	}

	// Create wave
	CWave wav;
	int iCreate = 0;
	if (m_ID != -1) iCreate = wav.Create( m_ID );
	else {
		CString szFileName = GetBasePath() + CString("Sounds\\") + m_szFileName;
		iCreate = wav.Create( szFileName );
	}
	//app_assert( iCreate != FALSE );
	if (!iCreate) return FALSE;

	// Get the wave information
	DWORD         dwDataLen = wav.GetDataLen();
	WAVEFORMATEX  wfFormat;
	wav.GetFormat(wfFormat);

	// Setup the DS buffer description
	DSBUFFERDESC  dsbdDesc;
	ZeroMemory(&dsbdDesc, sizeof(DSBUFFERDESC));
	dsbdDesc.dwSize = sizeof(DSBUFFERDESC);
	dsbdDesc.dwFlags = DSBCAPS_CTRLDEFAULT | DSBCAPS_STATIC | DSBCAPS_LOCSOFTWARE;
	dsbdDesc.dwBufferBytes = dwDataLen;
	dsbdDesc.lpwfxFormat = &wfFormat;

	// Create the DS buffer
	if (pDirectSound->CreateSoundBuffer(&dsbdDesc,
		&m_pDSBuffer, NULL) != DS_OK)	return FALSE;

	// Lock the DS buffer
	BYTE* pDSBuffData;
	if (m_pDSBuffer->Lock(0, dwDataLen, (LPVOID *)&pDSBuffData,
		&dwDataLen, NULL, 0, 0) != DS_OK) return FALSE;

	// Write wave data to the DS buffer
	dwDataLen = wav.GetData(pDSBuffData, dwDataLen);

	// Unlock the DS buffer
	if (m_pDSBuffer->Unlock(pDSBuffData, dwDataLen, NULL, 0) !=
		DS_OK) return FALSE;

	return TRUE;
}

int CDSound::Play( int Pan, int iVol, int iLooping ) {

	// is sound on?
	if (!m_bDirectSound) return 0;
	if (!m_bSoundOn) return 0;  

	iVol = iVol + int( m_VolMult[m_iVolume] );
	if (m_pDSBuffer != NULL)
    {
		if (!Verify()) return 0;
		DWORD dwStatus;
        m_pDSBuffer->GetStatus(&dwStatus);

        // Check to make sure the buffer hasn't been lost
        if (dwStatus & DSBSTATUS_BUFFERLOST) Restore();

		if (dwStatus & DSBSTATUS_PLAYING) return 2;

        // Check to make sure the sound isn't already playing
        //if (!(dwStatus & DSBSTATUS_PLAYING))
        {
			// Set the panning of the sound
			m_pDSBuffer->SetPan( Pan );

			// Set the volume of the sound
			m_pDSBuffer->SetVolume( iVol );

			// Play the sound
			m_pDSBuffer->Play(0, 0, (iLooping)?DSBPLAY_LOOPING:0);
		}
	}

	return 1;
}

int CDSound::IsPlaying() {
	if (m_pDSBuffer == NULL) return 0;

	if (!Verify()) return 0;

	DWORD dwStatus;
    m_pDSBuffer->GetStatus(&dwStatus);

	if (dwStatus & DSBSTATUS_PLAYING) return 1;

	return 0;
}

int CDSound::GetVolume() {
	if (m_pDSBuffer == NULL) return -10001;

	if (!Verify()) return -10001;

	DWORD dwStatus;
    m_pDSBuffer->GetStatus(&dwStatus);

	if (dwStatus & DSBSTATUS_PLAYING) {
		long iVol = 0;
		m_pDSBuffer->GetVolume( &iVol );
		return iVol;
	}

	return -10001;
}

#include "Map.h"

int CDSound::Play( CPoint ptSrc, int iLooping  ) { // set panning and volume based on position

	// is sound on?
	if (!m_bDirectSound) return 0;
	if (!m_bSoundOn) return 0;  

	CMainFrame *pMainFrame = (CMainFrame *) AfxGetMainWnd();
	if (pMainFrame->traveller == NULL) return 0;

	CPoint3D ptOffset = pMainFrame->map_master->Offset( pMainFrame->m_ptMap, CPoint3D(ptSrc.x, ptSrc.y, 0) );
	double dRadSqr = (double) (ptOffset.x * ptOffset.x + ptOffset.y * ptOffset.y);

	int iStop = 0;
	int iVol = (int) (-dRadSqr / 100.0 );
	iVol = iVol + int( m_VolMult[m_iVolume] );
	if (iVol < -10000) iStop = 1;
	int iPan = ptOffset.x * ptOffset.x / 10;
	if (iPan > 10000) iPan = 10000;
	if (ptOffset.x < 0) iPan = -iPan;

	if (m_pDSBuffer != NULL)
    {
		if (!Verify()) return 0;
		DWORD dwStatus;
        m_pDSBuffer->GetStatus(&dwStatus);

        // Check to make sure the buffer hasn't been lost
        if (dwStatus & DSBSTATUS_BUFFERLOST) Restore();

  		//if (dwStatus & DSBSTATUS_PLAYING) return 2;
        // Check to make sure the sound isn't already playing
		if (iStop) {
			m_pDSBuffer->Stop();
			return 4;
		}

        if (!(dwStatus & DSBSTATUS_PLAYING))
        {
			// Set the panning of the sound
			m_pDSBuffer->SetPan( iPan );

			// Set the volume of the sound
			m_pDSBuffer->SetVolume( iVol );

			// Play the sound
			m_pDSBuffer->Play(0, 0, (iLooping)?DSBPLAY_LOOPING:0);
		} else if (iLooping) {
			// Set the panning of the sound
			m_pDSBuffer->SetPan( iPan );

			// Set the volume of the sound
			m_pDSBuffer->SetVolume( iVol );

			return 3;
		} 
	}

	return 1;
}

int CDSound::Stop() {

	// is sound on?
	if (!m_bDirectSound) return 0;
	if (!m_bSoundOn) return 0;  

	if (m_pDSBuffer != NULL) {
		m_pDSBuffer->Stop();
	}

	return 1;
}
