// MainFrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "Homeland.h"

#include "MainFrm.h"
#include "afxwin.h"
#include "Wave.h"
#include "object.h"
#include "Player.h"
#include "Players.h"
#include "Spells.h"
#include "DSound.h"
#include "DirectDrawButton.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainFrame


//-----------------------------------------------------------------
// Protected Methods
//-----------------------------------------------------------------


BOOL
CMainFrame::InitDirectSound()
{
	// HOMELAND_MUTE=1 (tests): play as on a PC without a sound card
	if (::GetEnvironmentVariableA( "HOMELAND_MUTE", NULL, 0 ) != 0) {
		CDSound::m_bDirectSound = FALSE;
		return FALSE;
	}

	// Create the DS object
	CDSound::m_bDirectSound = TRUE;
	HRESULT hResult;
	if (hResult = ::DirectSoundCreate(NULL, &m_pDirectSound, NULL) != DS_OK)
	{
		CString szMsg( "DirectSound Error:  \n" );

		switch (hResult) {
		case DSERR_ALLOCATED:
			szMsg += CString("DSERR_ALLOCATED\n");
			break;
		case DSERR_INVALIDPARAM:
			szMsg += CString("DSERR_INVALIDPARAM\n");
			break;
		case DSERR_NOAGGREGATION:
			szMsg += CString("DSERR_NOAGGREGATION\n");
			break;
		case DSERR_NODRIVER:
			szMsg += CString("DSERR_NODRIVER\n");
			break;
		case DSERR_OUTOFMEMORY:
			szMsg += CString("DSERR_OUTOFMEMORY\n");
			break;
		}
		szMsg += CString( "(Probably no soundcard!)\n Click on the check-mark to continue.\n" );
	    DDMessageBox(szMsg);
		CleanupDirectSound();
		CDSound::m_bDirectSound = FALSE;
		return FALSE;
	}

	// Set the cooperation level for the DS object
	if (m_pDirectSound->SetCooperativeLevel(GetSafeHwnd(),
		DSSCL_EXCLUSIVE) != DS_OK)
	{
	    DDMessageBox("DirectSound Error: Could not set cooperative level!" );
		CleanupDirectSound();
		CDSound::m_bDirectSound = FALSE;
		return FALSE;
	}

	// Initialize the DS buffers
	if (!InitDSBuffers())
	{
	    DDMessageBox("DirectSound Error: Could not initialize DirectSound buffers!" );
		CleanupDirectSound();
		CDSound::m_bDirectSound = FALSE;
		return FALSE;
	}

	return TRUE;
}

void
CMainFrame::CleanupDirectSound()
{
	// Cleanup the DS object
	if (m_pDirectSound)
	{
	    m_pDirectSound->Release();
	    m_pDirectSound = NULL;
	}
}

BOOL
CMainFrame::InitDSBuffers()
{
	return TRUE;
}

BOOL CMainFrame::InitMIDI( const int &iWhich )
{
	if (!m_bmidi) return TRUE;
	if (!midi_on) return TRUE;
	if (iWhich == m_iWhichMidiSong) return TRUE;
	if (iWhich == -1) {
		if (m_pmidiStream != NULL) m_pmidiStream->Pause();
		return TRUE;
	}

	m_iWhichMidiSong = iWhich;
	// Create and initialize MIDI stream
	if (m_pmidiStream != NULL) delete m_pmidiStream;
	switch( m_iWhichMidiSong ) {
	case 0:
		m_pmidiStream = new CMIDIStream( IDMS_INTRO );
		break;
	case 1:
		m_pmidiStream = new CMIDIStream( IDMS_TOWN );
		break;
	case 2:
		m_pmidiStream = new CMIDIStream( IDMS_TEMPLE );
		break;
	case 3:
		m_pmidiStream = new CMIDIStream( IDMS_STEEL );
		break;
	case 4:
		m_pmidiStream = new CMIDIStream( IDMS_FREE );
		break;
	case 5:
		m_pmidiStream = new CMIDIStream( IDMS_WOL );
		break;
	case 6:
		m_pmidiStream = new CMIDIStream( IDMS_MAJHILLS );
		break;
	case 7:
		m_pmidiStream = new CMIDIStream( IDMS_CALLING );
		break;
	case 8:
		m_pmidiStream = new CMIDIStream( IDMS_DEADSEIGE );
		break;
	case 9:
		m_pmidiStream = new CMIDIStream( IDMS_TOWN2 );
		break;
	case 10:
		m_pmidiStream = new CMIDIStream( IDMS_LIBRARY );
		break;
	case 11:
		m_pmidiStream = new CMIDIStream( IDMS_SEWER );
		break;
	case 12:
		m_pmidiStream = new CMIDIStream( IDMS_WATER );
		break;
	case 13:
		m_pmidiStream = new CMIDIStream( IDMS_LAURISTON );
		break;
	case 14:
		m_pmidiStream = new CMIDIStream( IDMS_CASTLE );
		break;
	case 15:
		m_pmidiStream = new CMIDIStream( IDMS_TOWER );
		break;
	case 16:
		m_pmidiStream = new CMIDIStream( IDMS_BUOLKALOCH );
		break;
	case 17:
		m_pmidiStream = new CMIDIStream( IDMS_DESERT );
		break;
	case 18:
		m_pmidiStream = new CMIDIStream( IDMS_WINDS );
		break;
	case 19:
		m_pmidiStream = new CMIDIStream( IDMS_VOLCANO );
		break;
	case 20:
		m_pmidiStream = new CMIDIStream( IDMS_CREDITS );
		break;
	default:
		m_pmidiStream = new CMIDIStream( IDMS_WOL );
		break;
	}
 
	// Play the stream looped
	if (!m_pmidiStream->Play( TRUE )) {
	    DDMessageBox("Midi Error: Could not Play Midi!" );
		return m_bmidi = FALSE;
	}
	StartStopMIDI( 1 );

	return TRUE;
}

void
CMainFrame::CleanupMIDI()
{
	// Cleanup MIDI stream
	if (m_pmidiStream)
	{
	    delete m_pmidiStream;
	    m_pmidiStream = NULL;
	}
}

void CMainFrame::StartStopMIDI( const int &iPlay ) 
{
	if (m_pmidiStream == NULL) InitMIDI( 0 );
	if (m_pmidiStream == NULL) return;

	m_pmidiStream->SetVol( CMIDIStream::m_iVolume );
	if (midi_on && iPlay) m_pmidiStream->Restart();
	else m_pmidiStream->Pause();
}

