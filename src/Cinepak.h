// Cinepak ('cvid') video decoder.
//
// The movies are Cinepak AVIs. Windows ships its Video for Windows Cinepak codec
// (iccvid.dll) only for 32-bit programs, so the game decodes them itself: the same
// code on every platform.

#pragma once

#include <windows.h>
#include <vector>

class CinepakDecoder
{
public:
	// Decodes one compressed frame on top of the previous one. A frame too short to
	// hold a header (a dropped frame) leaves the picture as it was.
	bool Decode(const BYTE *pData, size_t nSize, int iWidth, int iHeight);

	// Writes the picture as a bottom-up DIB in the format of fmt: 16 or 32 bpp with
	// the bit masks of fmt, or 24 bpp BGR.
	void Convert(BYTE *pOut, const BITMAPV4HEADER &fmt) const;

private:
	// A codebook entry is a 2x2 block of RGB pixels: top-left, top-right,
	// bottom-left, bottom-right.
	typedef BYTE Entry[12];
	struct Strip
	{
		Entry v1[256];		// one entry scaled to a 4x4 block
		Entry v4[256];		// four entries make a 4x4 block
		int x1, y1, x2, y2;
	};

	void DecodeCodebook(Entry *pBook, int iChunk, const BYTE *p, const BYTE *pEnd);
	bool DecodeVectors(const Strip &s, int iChunk, const BYTE *p, const BYTE *pEnd);
	BYTE *Pixel(int x, int y) { return &m_Frame[(size_t(y) * m_iWidth + x) * 3]; }

	static const int MAX_STRIPS = 32;
	Strip m_Strips[MAX_STRIPS] = {};
	std::vector<BYTE> m_Frame;		// top-down RGB, 3 bytes a pixel
	int m_iWidth = 0, m_iHeight = 0;
};
