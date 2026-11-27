// Cinepak ('cvid') video decoder, see Cinepak.h.
//
// A frame is a list of horizontal strips. Each strip keeps two codebooks of 256
// 2x2 blocks (V1 and V4) between frames, updates them with codebook chunks and
// then paints 4x4 blocks: a V1 block is one entry scaled 2x, a V4 block is four
// entries. Inter strips skip the blocks that did not change.

#include "stdafx.h"
#include "Cinepak.h"

namespace {

int Be16(const BYTE *p) { return (p[0] << 8) | p[1]; }
int Be24(const BYTE *p) { return (p[0] << 16) | (p[1] << 8) | p[2]; }
DWORD Be32(const BYTE *p) { return (DWORD(p[0]) << 24) | (p[1] << 16) | (p[2] << 8) | p[3]; }
BYTE Clip(int v) { return BYTE(v < 0 ? 0 : v > 255 ? 255 : v); }

// Reads the 32-bit flag words of a chunk one bit at a time, most significant first.
class Flags
{
public:
	Flags(const BYTE *&p, const BYTE *pEnd) : m_p(p), m_pEnd(pEnd) {}
	// False when the chunk ends before the next flag word.
	bool Next(bool &bSet)
	{
		if (!(m_dwMask >>= 1)) {
			if (m_p + 4 > m_pEnd) return false;
			m_dwFlags = Be32(m_p);
			m_p += 4;
			m_dwMask = 0x80000000;
		}
		bSet = (m_dwFlags & m_dwMask) != 0;
		return true;
	}
private:
	const BYTE *&m_p;
	const BYTE *m_pEnd;
	DWORD m_dwFlags = 0, m_dwMask = 0;
};

// Shift and width of a bit mask such as 0xF800.
void MaskBits(DWORD dwMask, int &iShift, int &iBits)
{
	iShift = iBits = 0;
	if (!dwMask) return;
	while (!(dwMask & 1)) { dwMask >>= 1; iShift++; }
	while (dwMask & 1) { dwMask >>= 1; iBits++; }
}

} // namespace

void CinepakDecoder::DecodeCodebook(Entry *pBook, int iChunk, const BYTE *p, const BYTE *pEnd)
{
	// Bit 2: greyscale (4 bytes of Y) instead of 4 Y + U + V. Bit 0: partial update,
	// a flag bit tells which entries follow.
	const int n = (iChunk & 0x04) ? 4 : 6;
	const bool bPartial = (iChunk & 0x01) != 0;
	Flags flags(p, pEnd);
	for (int i = 0; i < 256; i++) {
		bool bUpdate = true;
		if (bPartial && !flags.Next(bUpdate)) return;
		if (!bUpdate) continue;
		if (p + n > pEnd) return;
		BYTE *e = pBook[i];
		int u = 0, v = 0;
		if (n == 6) { u = (signed char)p[4]; v = (signed char)p[5]; }
		for (int k = 0; k < 4; k++) {
			const int y = p[k];
			e[k * 3 + 0] = Clip(y + v * 2);
			e[k * 3 + 1] = Clip(y - u / 2 - v);
			e[k * 3 + 2] = Clip(y + u * 2);
		}
		p += n;
	}
}

bool CinepakDecoder::DecodeVectors(const Strip &s, int iChunk, const BYTE *p, const BYTE *pEnd)
{
	// 0x30: every block coded, a flag picks V1 or V4. 0x31: a flag first tells
	// whether the block changed. 0x32: every block is V1.
	const bool bSkip = (iChunk & 0x01) != 0;
	const bool bOnlyV1 = (iChunk & 0x02) != 0;
	Flags flags(p, pEnd);
	for (int y = s.y1; y < s.y2; y += 4) {
		for (int x = s.x1; x < s.x2; x += 4) {
			bool bCoded = true, bV4 = false;
			if (bSkip && !flags.Next(bCoded)) return false;
			if (!bCoded) continue;
			if (!bOnlyV1 && !flags.Next(bV4)) return false;

			// The 16 pixels of the block, row by row.
			const BYTE *pix[16];
			if (bV4) {
				if (p + 4 > pEnd) return false;
				for (int q = 0; q < 4; q++) {		// quadrants TL, TR, BL, BR
					const BYTE *e = s.v4[p[q]];
					const int qx = (q & 1) * 2, qy = (q >> 1) * 2;
					for (int k = 0; k < 4; k++)
						pix[(qy + (k >> 1)) * 4 + qx + (k & 1)] = e + k * 3;
				}
				p += 4;
			} else {
				if (p >= pEnd) return false;
				const BYTE *e = s.v1[*p++];
				for (int i = 0; i < 16; i++)
					pix[i] = e + (((i >> 3) << 1) | ((i & 3) >> 1)) * 3;
			}
			for (int i = 0; i < 16; i++) {
				const int px = x + (i & 3), py = y + (i >> 2);
				if (px < m_iWidth && py < m_iHeight) {
					BYTE *d = Pixel(px, py);
					d[0] = pix[i][0]; d[1] = pix[i][1]; d[2] = pix[i][2];
				}
			}
		}
	}
	return true;
}

bool CinepakDecoder::Decode(const BYTE *pData, size_t nSize, int iWidth, int iHeight)
{
	if (iWidth != m_iWidth || iHeight != m_iHeight) {
		m_iWidth = iWidth;
		m_iHeight = iHeight;
		m_Frame.assign(size_t(iWidth) * iHeight * 3, 0);
	}
	if (nSize < 10) return false;

	const BYTE *p = pData, *pEnd = pData + nSize;
	const int iFrameFlags = p[0];
	const int nStrips = min(Be16(p + 8), MAX_STRIPS);
	p += 10;

	int y0 = 0;
	for (int i = 0; i < nStrips; i++) {
		if (p + 12 > pEnd) return false;
		Strip &s = m_Strips[i];
		// A zero top means "below the previous strip", with the bottom as a height.
		s.y1 = Be16(p + 4);
		s.y2 = Be16(p + 8);
		if (!s.y1) { s.y1 = y0; s.y2 += y0; }
		s.x1 = Be16(p + 6);
		s.x2 = Be16(p + 10);
		const BYTE *pStripEnd = min(p + max(Be24(p + 1), 12), pEnd);
		p += 12;

		// Without frame flag 1 each strip starts from the codebooks of the one above.
		if (i > 0 && !(iFrameFlags & 0x01)) {
			memcpy(s.v1, m_Strips[i - 1].v1, sizeof s.v1);
			memcpy(s.v4, m_Strips[i - 1].v4, sizeof s.v4);
		}

		while (p + 4 <= pStripEnd) {
			const int iChunk = p[0];
			const BYTE *pChunkEnd = min(p + max(Be24(p + 1), 4), pStripEnd);
			p += 4;
			switch (iChunk) {
			case 0x20: case 0x21: case 0x24: case 0x25:
				DecodeCodebook(s.v4, iChunk, p, pChunkEnd);
				break;
			case 0x22: case 0x23: case 0x26: case 0x27:
				DecodeCodebook(s.v1, iChunk, p, pChunkEnd);
				break;
			case 0x30: case 0x31: case 0x32:
				DecodeVectors(s, iChunk, p, pChunkEnd);
				break;
			}
			p = pChunkEnd;
		}
		p = pStripEnd;
		y0 = s.y2;
	}
	return true;
}

void CinepakDecoder::Convert(BYTE *pOut, const BITMAPV4HEADER &fmt) const
{
	const int iBpp = fmt.bV4BitCount;
	const int iStride = ((m_iWidth * iBpp + 31) / 32) * 4;
	int rs, rb, gs, gb, bs, bb;
	MaskBits(fmt.bV4RedMask, rs, rb);
	MaskBits(fmt.bV4GreenMask, gs, gb);
	MaskBits(fmt.bV4BlueMask, bs, bb);
	for (int y = 0; y < m_iHeight; y++) {
		const BYTE *s = &m_Frame[size_t(y) * m_iWidth * 3];
		BYTE *d = pOut + size_t(m_iHeight - 1 - y) * iStride;	// bottom-up
		for (int x = 0; x < m_iWidth; x++, s += 3) {
			if (iBpp == 24) {
				*d++ = s[2]; *d++ = s[1]; *d++ = s[0];
				continue;
			}
			const DWORD c = (DWORD(s[0] >> (8 - rb)) << rs) | (DWORD(s[1] >> (8 - gb)) << gs)
				| (DWORD(s[2] >> (8 - bb)) << bs);
			if (iBpp == 16) { *(WORD *)d = WORD(c); d += 2; }
			else { *(DWORD *)d = c; d += 4; }
		}
	}
}
