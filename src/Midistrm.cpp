//-----------------------------------------------------------------
// MIDI Stream Object
// C++ Source - MIDIStrm.cpp
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// Inclusions
//-----------------------------------------------------------------
#include "stdafx.h"
#include "Homeland.h"
//-----------------------------------------------------------------
#include "MIDIStrm.h"
#include "MMIO.h"

//-----------------------------------------------------------------
// MFC Debugging Support
//-----------------------------------------------------------------
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//#define MIDI_DEBUG

//-----------------------------------------------------------------
// CMIDIStream Public Constructor(s)/Destructor
//-----------------------------------------------------------------
CMIDIStream::CMIDIStream()
  : m_hmidiStream(NULL), m_uiStreamID(MIDI_MAPPER),
    m_dwNumBuffs(0), m_pBuffers(NULL), m_bPlaying(FALSE),
    m_bLoop(FALSE)
{
}

CMIDIStream::CMIDIStream(const CString& sFileName)
  : m_hmidiStream(NULL), m_uiStreamID(MIDI_MAPPER),
    m_dwNumBuffs(0), m_pBuffers(NULL), m_bPlaying(FALSE),
    m_bLoop(FALSE)
{
  Create(sFileName);
}

CMIDIStream::CMIDIStream(UINT uiResID, HMODULE hmod)
  : m_hmidiStream(NULL), m_uiStreamID(MIDI_MAPPER),
    m_dwNumBuffs(0), m_pBuffers(NULL), m_bPlaying(FALSE),
    m_bLoop(FALSE)
{
  Create(uiResID, hmod);
}

CMIDIStream::~CMIDIStream()
{
  // Free the stream image data
  Free();
}

//-----------------------------------------------------------------
// CMIDIStream Public Methods
//-----------------------------------------------------------------
BOOL
CMIDIStream::Create(const CString& sFileName)
{
  // Free any previous stream data
  Free();

  // Open the stream file
  CFile fileMIDI;
  if (!fileMIDI.Open(sFileName, CFile::modeRead))
    return FALSE;

  // Get the stream image length
  DWORD dwImageLen = fileMIDI.GetLength();

  // Allocate and lock memory for the image data
  HGLOBAL hgImageData = ::GlobalAlloc(GMEM_MOVEABLE | GMEM_SHARE,
    dwImageLen);
  BYTE*   pImageData = (BYTE*)::GlobalLock(hgImageData);
  if (!pImageData)
    return FALSE;

  // Read the image data from the file
  fileMIDI.Read(pImageData, dwImageLen);

  // Initialize the stream format info
  InitFormat(pImageData, dwImageLen);

  // Initialize the buffer data
  InitBuffers(pImageData, dwImageLen);

  // Free the stream image data
  ::GlobalUnlock(hgImageData);
  ::GlobalFree(hgImageData);

  return TRUE;
}

static int iMIDIs;

BOOL CMIDIStream::Create(UINT uiResID, HMODULE hmod)
{
	// Free any previous stream data
	Free();

	// Find the stream resource
	HRSRC hresInfo;
	hresInfo = ::FindResource(hmod, MAKEINTRESOURCE(uiResID), "MIDS");
	if (!hresInfo) {
		DDMessageBox("CMIDIStream::Create - could not find Resource");
		return FALSE;
	}

	// Load the stream resource
	HGLOBAL hgImageData = ::LoadResource(hmod, hresInfo);
	if (!hgImageData) {
		DDMessageBox("CMIDIStream::Create - could not load Resource");
		return FALSE;
	}

#ifdef MIDI_DEBUG
		iMIDIs++;
		TRACE("++ MIDI: %d\n", iMIDIs );
#endif

	// Get pointer to and length of the stream image data
	BYTE* pImageData = (BYTE *)::LockResource(hgImageData);
	DWORD dwImageLen = ::SizeofResource(hmod, hresInfo);

	// Initialize the stream format info
	InitFormat(pImageData, dwImageLen);

	// Initialize the buffer data
	InitBuffers(pImageData, dwImageLen);

	// The stream image is part of the loaded module: Win32 resources need no freeing.
	// (The old FreeResource(GlobalHandle(pImageData)) passed GlobalHandle a pointer
	// into the image, which the heap reports as an invalid address.)

	return TRUE;
}

BOOL
CMIDIStream::Stop()
{
	MMRESULT mmResult = MMSYSERR_NOERROR;
	if (m_bPlaying)
	{
		m_bPlaying = FALSE;
		if ((mmResult=::midiStreamStop(m_hmidiStream)) == MMSYSERR_NOERROR)
		{
			Close();
			return TRUE;
		}
	}

	switch( mmResult ) {
	case MMSYSERR_INVALHANDLE:
		DDMessageBox("midiStreamStop - invalid handle");
		break;
	case MMSYSERR_NOERROR:
		break;
	default:
		DDMessageBox("midiStreamStop - huh?");
		break;
	}
	return FALSE;
}

int CMIDIStream::m_iVolume;

BOOL CMIDIStream::SetVol( const int &iVol ) {
	m_iVolume = iVol;
	int iVolume = 0;
	switch( iVol ) {
	case 0:
		iVolume = 0;
		break;
	case 1:
		iVolume = 0x0FFF;
		break;
	default:
		iVolume = iVol;
		iVolume <<= 12;
		iVolume |= 0xFFF;
		break;
	}
	int iVolume2 = iVolume << 16;
	iVolume2 |= iVolume;

	if (m_hmidiStream != NULL) 
		::midiOutSetVolume((HMIDIOUT)m_hmidiStream, iVolume2 );

	return TRUE;
}

BOOL
CMIDIStream::Play(BOOL bLoop)
{
	// Check validity
	if (!IsValid()) {
		DDMessageBox("CMIDIStream not Valid");
		return FALSE;
	}

	// Make sure it's not already playing
	if (m_bPlaying)
		return FALSE;

	// Set loop flag and buffer count
	m_bLoop = bLoop;
	m_uiCurBuffer = 0;

	// Open the stream for output
	if (!Open()) {
		DDMessageBox("CMIDIStream not Open");
		return FALSE;
	}

	MIDIHDR* pmhdr = (MIDIHDR*)m_pBuffers;
	MMRESULT mmResult;
	for (int i = m_dwNumBuffs; i; --i)
	{
		// Prepare the stream header
		if ((mmResult=::midiOutPrepareHeader((HMIDIOUT)m_hmidiStream,
		pmhdr, sizeof(MIDIHDR))) != MMSYSERR_NOERROR)
		{
			switch( mmResult) {
			case MMSYSERR_INVALHANDLE:
				DDMessageBox("midiOutPrepareHeader - invalid handle");
				break;
			case MMSYSERR_INVALPARAM :
				DDMessageBox("midiOutPrepareHeader - invalid param");
				break;
			case MMSYSERR_NOMEM :
				DDMessageBox("midiOutPrepareHeader - no memory");
				break;
			default:
				DDMessageBox("midiOutPrepareHeader - huh?");
				break;
			}
			Stop();
			return FALSE;
		}

		// Queue the stream to play
		if ((mmResult=::midiStreamOut(m_hmidiStream, pmhdr,
		sizeof(MIDIHDR))) != MMSYSERR_NOERROR)
		{
			switch( mmResult) {
			case MMSYSERR_NOMEM:
				DDMessageBox("midiStreamOut - no memory");
				break;
			case MIDIERR_STILLPLAYING :
				DDMessageBox("midiStreamOut - still playing");
				break;
			case MIDIERR_UNPREPARED :
				DDMessageBox("midiStreamOut - unprepared");
				break;
			case MMSYSERR_INVALHANDLE :
				DDMessageBox("midiStreamOut - invalid handle");
				break;
			case MMSYSERR_INVALPARAM :
				DDMessageBox("midiStreamOut - invalid param");
				break;
			default:
				DDMessageBox("midiStreamOut - huh?");
				break;
			}
			return FALSE;
		}

		// Move to the next stream
		pmhdr = (MIDIHDR*)(((BYTE*)pmhdr) + sizeof(MIDIHDR) +
		pmhdr->dwBufferLength);
	}       

	// Restart play so it will actually start playing
	if ((mmResult=::midiStreamRestart(m_hmidiStream)) != MMSYSERR_NOERROR)
	{
		switch( mmResult) {
		case MMSYSERR_INVALHANDLE:
			DDMessageBox("midiStreamRestart - invalid handle");
			break;
		default:
			DDMessageBox("midiStreamRestart - huh?");
			break;
		}
		Stop();
		return FALSE;
	}

	// Set playing flag
	m_bPlaying = TRUE;

	return TRUE;
}

BOOL
CMIDIStream::Pause()
{
	if (m_hmidiStream == NULL) return 0;
	MMRESULT mmResult = ::midiStreamPause(m_hmidiStream);
	if (mmResult != MMSYSERR_NOERROR) {
		switch( mmResult ) {
		case MMSYSERR_INVALHANDLE:
			DDMessageBox("midiStreamPause - invalid handle");
			break;
		default:
			DDMessageBox("midiStreamPause - huh?");
			break;
		}
		return 1;
	}
	return 0;
}

BOOL
CMIDIStream::Restart()
{
	if (m_hmidiStream == NULL) return 0;

	MMRESULT mmResult = ::midiStreamRestart(m_hmidiStream);
	if (mmResult != MMSYSERR_NOERROR) {
		switch( mmResult ) {
		case MMSYSERR_INVALHANDLE:
			DDMessageBox("midiStreamRestart - invalid handle");
			break;
		default:
			DDMessageBox("midiStreamRestart - huh?");
			break;
		}
		return 1;
	}
	return 0;
}

//-----------------------------------------------------------------
// CMIDIStream Protected Methods
//-----------------------------------------------------------------
BOOL
CMIDIStream::Open()
{
	// Close the existing stream, if necessary
	if (m_hmidiStream)
		Close();

	// Open the stream
	MMRESULT mmResult;
	if ((mmResult=::midiStreamOpen(&m_hmidiStream, &m_uiStreamID, 1,
		(DWORD_PTR)(PMIDIPROC)StreamProc, (DWORD_PTR)this, CALLBACK_FUNCTION))
		!= MMSYSERR_NOERROR) {
		switch( mmResult ) {
		case MMSYSERR_BADDEVICEID:
			DDMessageBox("midiStreamOpen - bad device ID");
			break;
		case MMSYSERR_INVALPARAM:
			DDMessageBox("midiStreamOpen - invalid param");
			break;
		case MMSYSERR_NOMEM:
			DDMessageBox("midiStreamOpen - no memory");
			break;
		default:
			DDMessageBox("midiStreamOpen - midi probably locked up from previous error");
			break;
		}
		return FALSE;
	}

  // Set the stream time division properties
  MIDIPROPTIMEDIV mptdTimeDiv;
  mptdTimeDiv.cbStruct = sizeof(MIDIPROPTIMEDIV);
  mptdTimeDiv.dwTimeDiv = m_mfFormat.dwTimeFormat;
  if ((mmResult=::midiStreamProperty(m_hmidiStream, (BYTE*)&mptdTimeDiv,
    MIDIPROP_SET | MIDIPROP_TIMEDIV)) != MMSYSERR_NOERROR)
  {
	switch( mmResult ) {
	case MMSYSERR_INVALHANDLE:
		DDMessageBox("midiStreamProperty - invalid handle");
		break;
	case MMSYSERR_INVALPARAM:
		DDMessageBox("midiStreamProperty - invalid param");
		break;
	default:
		DDMessageBox("midiStreamProperty - huh?");
		break;
	}
    Close();
    return FALSE;
  }

  return TRUE;
}

BOOL
CMIDIStream::Close()
{
	if (!m_hmidiStream)
		return FALSE;

	// Reset the stream
	MMRESULT mmResult;
	if ((mmResult=::midiOutReset((HMIDIOUT)m_hmidiStream)) == MMSYSERR_NOERROR)
	{
		MIDIHDR* pmhdr = (MIDIHDR*)m_pBuffers;
		for (int i = m_dwNumBuffs; i; --i)
		{
			// Unprepare the stream header
			::midiOutUnprepareHeader((HMIDIOUT)m_hmidiStream, pmhdr,
			sizeof(MIDIHDR));

			// Move to the next stream
			pmhdr = (MIDIHDR*)(((BYTE*)pmhdr) + sizeof(MIDIHDR) +
			pmhdr->dwBufferLength);
		}       

		// Close the stream
		if (::midiStreamClose(m_hmidiStream) == MMSYSERR_NOERROR)
		{
			m_hmidiStream = NULL;
			m_uiStreamID = MIDI_MAPPER;
			return TRUE;
		} else {
			DDMessageBox("CMIDIStream - could not close stream");
		}
	}

	switch( mmResult ) {
	case MMSYSERR_INVALHANDLE:
		DDMessageBox("midiOutReset - invalid handle");
		break;
	default:
		DDMessageBox("midiOutReset - huh?");
		break;
	}
	return FALSE;
}

void
CMIDIStream::Free()
{
	// Stop (and close) the stream
	Stop();

	// Free any buffer data
	if (m_pBuffers)
	{
		HGLOBAL hgBuffers = ::GlobalHandle(m_pBuffers);
		::GlobalUnlock(hgBuffers);
		::GlobalFree(hgBuffers);
		m_pBuffers = NULL;
#ifdef MIDI_DEBUG
		iMIDIs--;
		TRACE("-- MIDI: %d\n", iMIDIs );
#endif
	}
}

BOOL
CMIDIStream::InitFormat(BYTE* pImageData, DWORD dwImageLen)
{
  if (!pImageData)
    return FALSE;

  // Setup and open the MMINFO structure
  CMMMemoryIOInfo mmioInfo((HPSTR)pImageData, dwImageLen);
  CMMIO           mmio(mmioInfo);

  // Find the MIDS chunk
  CMMTypeChunk mmckParent('M','I','D','S');
  mmio.Descend(mmckParent, MMIO_FINDRIFF);

  // Find and read the format subchunk
  CMMIdChunk mmckSubchunk('f','m','t',' ');
  mmio.Descend(mmckSubchunk, mmckParent, MMIO_FINDCHUNK);
  mmio.Read((HPSTR)&m_mfFormat, sizeof(MIDSFORMAT));
  mmio.Ascend(mmckSubchunk);

  return TRUE;
}

BOOL
CMIDIStream::InitBuffers(BYTE* pImageData, DWORD dwImageLen)
{
  if (!pImageData)
    return FALSE;

  // Setup and open the MMINFO structure
  CMMMemoryIOInfo mmioInfo((HPSTR)pImageData, dwImageLen);
  CMMIO           mmio(mmioInfo);

  // Find the MIDS chunk
  CMMTypeChunk mmckParent('M','I','D','S');
  mmio.Descend(mmckParent, MMIO_FINDRIFF);

  // Find and get the size of the data subchunk
  CMMIdChunk mmckSubchunk('d','a','t','a');
  mmio.Descend(mmckSubchunk, mmckParent, MMIO_FINDCHUNK);
  DWORD dwLenToCopy = mmckSubchunk.cksize;

  // Allocate memory for raw buffer data
  HGLOBAL hgBuffData = ::GlobalAlloc(GMEM_MOVEABLE,
    mmckSubchunk.cksize);
  BYTE* pBuffData = (BYTE*)::GlobalLock(hgBuffData);
  if (!pBuffData)
    return FALSE;

  // Read number of buffers and buffer stream data
  mmio.Read((HPSTR)&m_dwNumBuffs, sizeof(DWORD));
  mmio.Read((HPSTR)pBuffData, mmckSubchunk.cksize - sizeof(DWORD));

  // Allocate memory for stream buffers
  m_pBuffers = (BYTE*)::GlobalLock(::GlobalAlloc(GMEM_MOVEABLE,
    m_dwNumBuffs * (sizeof(MIDIHDR) + m_mfFormat.dwMaxBuffLen)));
  if (!m_pBuffers)
  {
    ::GlobalUnlock(hgBuffData);
    ::GlobalFree(hgBuffData);
    return FALSE;
  }

  // Prepare the buffers
  MIDIHDR*  pmhdr = (MIDIHDR*)m_pBuffers;
  BYTE*     pBuff = pBuffData;
  for (int i = m_dwNumBuffs; i > 0; --i)
  {
    // Setup the buffer header
    pmhdr->lpData = (LPSTR)(pmhdr + 1);
    pmhdr->dwBufferLength = m_mfFormat.dwMaxBuffLen;
    pmhdr->dwFlags = 0;
    pmhdr->dwUser = 0;
    pmhdr->lpNext = NULL;

    MIDSBUFFERHDR* pmhdrBuff = (MIDSBUFFERHDR*)pBuff;
    pBuff += sizeof(MIDSBUFFERHDR);

    if (m_mfFormat.dwFlags & MDS_F_NOSTREAMID)
    {
      // Decompress the buffer data
      MIDIHDR mhdrCmp;
      mhdrCmp.lpData = (LPSTR)pBuff;
      mhdrCmp.dwBufferLength = mhdrCmp.dwBytesRecorded =
        pmhdrBuff->dwBuffLen;
      if (!Decompress(pmhdr, &mhdrCmp))
      {
        ::GlobalUnlock(hgBuffData);
        ::GlobalFree(hgBuffData);
        return FALSE;
      }
    }
    else
    {
      // Copy the buffer data
      pmhdr->dwBytesRecorded = pmhdrBuff->dwBuffLen;
      ::CopyMemory(pmhdr->lpData, pBuff, pmhdrBuff->dwBuffLen);
    }

    // Move to next buffer
    pBuff += pmhdrBuff->dwBuffLen;
    pmhdr = (MIDIHDR*)(((BYTE*)pmhdr) + sizeof(MIDIHDR) +
      m_mfFormat.dwMaxBuffLen);
  }

  // Unlock and free raw buffer data memory
  ::GlobalUnlock(hgBuffData);
  ::GlobalFree(hgBuffData);

  return TRUE;
}

BOOL
CMIDIStream::Decompress(MIDIHDR* pmhdrDst, MIDIHDR* pmhdrSrc)
{
  DWORD*  pSrcData = (DWORD*)pmhdrSrc->lpData;
  DWORD*  pDstData = (DWORD*)pmhdrDst->lpData;
  DWORD   dwSrc = pmhdrSrc->dwBytesRecorded,
          dwDst = pmhdrDst->dwBufferLength,
          dwExtra;

  // Total buffer length must be a DWORD multiple
  if (dwSrc & 3)
    return FALSE;

  while (dwSrc)
  {   
    // Need at least space for delta-time, stream ID, event DWORD
    if (dwDst < (3 * sizeof(DWORD)))
      return FALSE;
                
    // Copy the delta-time
    *pDstData++ = *pSrcData++;                
    dwSrc -= sizeof(DWORD);
    dwDst -= sizeof(DWORD);

    // Set the stream ID to 0
    *pDstData++ = 0;
    dwDst -= sizeof(DWORD);

    // Make sure there is more data
    if (!dwSrc)
      return FALSE;

    // Copy the actual event data
    dwExtra = 0;
    if ((*pSrcData) & 0x80000000L)
      dwExtra = (*pSrcData) & 0x00FFFFFFL;

    // Event length is byte aligned (data is padded to next DWORD)
    dwExtra = (dwExtra + 3) & ~3;

    // Copy the event DWORD itself
    *pDstData++ = *pSrcData++;
    dwSrc -= sizeof(DWORD);
    dwDst -= sizeof(DWORD);

    // Copy event parameter data
    if (dwExtra)
    {
      if (dwExtra > dwSrc || dwExtra > dwDst)
        return FALSE;

      ::CopyMemory(pDstData, pSrcData, dwExtra);
    }

    // Increment pointers and update lengths
    pDstData += (dwExtra / sizeof(DWORD));
    pSrcData += (dwExtra / sizeof(DWORD));
    dwSrc -= dwExtra;
    dwDst -= dwExtra;
  }

  // Calculate total resulting destination bytes
  pmhdrDst->dwBytesRecorded = (((BYTE*)pDstData) - (BYTE*)
    (pmhdrDst->lpData));

  return TRUE;
}

void CALLBACK
CMIDIStream::StreamProc(HMIDIIN hmidiIn, UINT uiMsg, DWORD_PTR
  dwInstance, DWORD_PTR dwParam1, DWORD_PTR dwParam2)
{
  CMIDIStream* pmidiStream = (CMIDIStream*)dwInstance;

  if (pmidiStream)
    pmidiStream->StreamProc(hmidiIn, uiMsg, dwParam1, dwParam2);
}

void
CMIDIStream::StreamProc(HMIDIIN hmidiIn, UINT uiMsg, DWORD_PTR
  dwParam1, DWORD_PTR dwParam2)
{
  switch(uiMsg)
  {
    case MOM_DONE:
      // Loop the stream, if necessary
      if ((++m_uiCurBuffer >= m_dwNumBuffs) && m_bPlaying &&
        m_bLoop)
      {
        m_bPlaying = FALSE;
        Play(TRUE);
      }
      break;
  }
}
