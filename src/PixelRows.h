// PixelRows.h : fast loops over rows of pixels, for SoftDraw.cpp
//
// The game draws its floors and sprites with colour-keyed blits of 16-bit
// pixels; on a large screen they are most of a frame's time. These do eight
// pixels at a time with SSE2 (every x64 processor has it) and give the same
// result as the plain loops.

#pragma once

#include <emmintrin.h>

// n pixels from pSrc to pDst, skipping those in the colour key range lo..hi.
// pSrc and pDst must not overlap.
inline void KeyedRow16( WORD *pDst, const WORD *pSrc, long n, WORD lo, WORD hi )
{
	// SSE2 compares 16-bit values as signed: flipping the top bit keeps the order
	const __m128i vBias = _mm_set1_epi16( (short) 0x8000 );
	const __m128i vLo = _mm_set1_epi16( (short) (lo ^ 0x8000) );
	const __m128i vHi = _mm_set1_epi16( (short) (hi ^ 0x8000) );
	long x = 0;
	for (; x + 8 <= n; x += 8) {
		const __m128i s = _mm_loadu_si128( (const __m128i *) (pSrc + x) );
		const __m128i b = _mm_xor_si128( s, vBias );
		const __m128i draw = _mm_or_si128( _mm_cmplt_epi16( b, vLo ), _mm_cmpgt_epi16( b, vHi ) );
		const int iMask = _mm_movemask_epi8( draw );
		if (iMask == 0) continue;  // all transparent
		__m128i *pOut = (__m128i *) (pDst + x);
		if (iMask == 0xFFFF) _mm_storeu_si128( pOut, s );
		else {
			const __m128i d = _mm_loadu_si128( pOut );
			_mm_storeu_si128( pOut, _mm_or_si128( _mm_and_si128( draw, s ), _mm_andnot_si128( draw, d ) ) );
		}
	}
	for (; x < n; x++)
		if (pSrc[x] < lo || pSrc[x] > hi) pDst[x] = pSrc[x];
}
