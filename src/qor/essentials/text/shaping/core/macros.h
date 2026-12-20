// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

/*
    LICENSE
      zlib License

      (C) Copyright 2024-2025 Jimmy Lefevre

      This software is provided 'as-is', without any express or implied
      warranty.  In no event will the authors be held liable for any damages
      arising from the use of this software.

      Permission is granted to anyone to use this software for any purpose,
      including commercial applications, and to alter it and redistribute it
      freely, subject to the following restrictions:

      1. The origin of this software must not be misrepresented; you must not
         claim that you wrote the original software. If you use this software
         in a product, an acknowledgment in the product documentation would be
         appreciated but is not required.
      2. Altered source versions must be plainly marked as such, and must not be
         misrepresented as being the original software.
      3. This notice may not be removed or altered from any source distribution.
*/

// doc: docs/src/qor/essentials/text/shaping/core/macros.md

#ifndef QOR_PP_H_TEXT_SHAPING_CORE_MACROS
#define QOR_PP_H_TEXT_SHAPING_CORE_MACROS

namespace qor{ namespace textshaping{

#define QOR_PP_TS__UNUSED(X) (void)sizeof((X))
#define QOR_PP_TS__FOR(I, Start, End) for(size_t I = (Start); I < (End); ++I)
#define QOR_PP_TS__ZERO {}
#define QOR_PP_TS__ZERO_TYPE(X) std::memset((X), 0, sizeof(*(X)))
#define QOR_PP_TS__MAX(A, B) (((A) < (B)) ? (B) : (A))
#define QOR_PP_TS__MIN(A, B) (((A) < (B)) ? (A) : (B))
#define QOR_PP_TS__IDIV_ROUND_UP(A, B) (((A) + ((B) - 1)) / (B))
#define QOR_PP_TS__ROUND_UP_POW2(A, B) (((A) + ((B) - 1)) & ~((B) - 1))
#define QOR_PP_TS__ARRAY_LENGTH(A) (sizeof(A)/sizeof(*(A)))
#define QOR_PP_TS__POINTER_AFTER(Type, X) ((Type *)((X) + 1))
#define QOR_PP_TS__POINTER_OFFSET(Type, Base, Offset) ((Type *)((char *)(Base) + (Offset)))
#define QOR_PP_TS__POINTER_DIFF32(Pointer, Base) ((uint32_t)((size_t)(Pointer) - (size_t)(Base)))
#define QOR_PP_TS__POINTER_DIFF(Pointer, Base) ((size_t)((size_t)(Pointer) - (size_t)(Base)))
#define QOR_PP_TS__ALIGN_POINTER(Type, Pointer, Align) (Type *)(((size_t)(Pointer) + ((Align) - 1)) & ~((Align) - 1))
#define QOR_PP_TS__PASTE_1(A, B) A##B
#define QOR_PP_TS__PASTE_0(A, B) QOR_PP_TS__PASTE_1(A, B)
#define QOR_PP_TS__PASTE(A, B) QOR_PP_TS__PASTE_0(A, B)
#define QOR_PP_TS__IN_SET(X, Set) ((1u << (X)) & (Set))
#define QOR_PP_TS__SET32_0(Arg) | (1u << (Arg)) QOR_PP_TS__SET32_1
#define QOR_PP_TS__SET32_1(Arg) | (1u << (Arg)) QOR_PP_TS__SET32_0
#define QOR_PP_TS__SET32_0End
#define QOR_PP_TS__SET32_1End
#define QOR_PP_TS__SET32(Args) (0u QOR_PP_TS__PASTE(QOR_PP_TS__SET32_0 Args, End))
#define QOR_PP_TS__IN_SET64(X, Set) ((1ull << (X)) & (Set))
#define QOR_PP_TS__SET64_0(Arg) | (1ull << (Arg)) QOR_PP_TS__SET64_1
#define QOR_PP_TS__SET64_1(Arg) | (1ull << (Arg)) QOR_PP_TS__SET64_0
#define QOR_PP_TS__SET64_0End
#define QOR_PP_TS__SET64_1End
#define QOR_PP_TS__SET64(Args) (0ull QOR_PP_TS__PASTE(QOR_PP_TS__SET64_0 Args, End))
#define QOR_PP_TS__U32BE(X) TSByteSwap32((X))
#define QOR_PP_TS__U32LE(X) (X)
#define QOR_PP_TS__BIT_WIDTH(Type) (sizeof(Type)*8)

#define QOR_PP_TS__DELETED_SORT_KEY 0xFFFFFFFF

#define QOR_PP_TS__BUCKETED_GLYPHS_PER_BLOCK 64
#define QOR_PP_TS_LOOKUP_STACK_SIZE 32
#define QOR_PP_TS_MAX_GPOS_LOOKUP_DEPTH 64

#ifndef QOR_PP_TS_ASSERT
#  include <assert.h>
#  define QOR_PP_TS_ASSERT(Cond) assert(Cond)
#endif

#include <stdio.h>

// D4: non-QOR allocation (stdlib malloc/free). Kept in the first pass;
// consolidated in shaping/status.md.
#ifndef QOR_PP_TS_MALLOC
#include <stdlib.h>
#define QOR_PP_TS_MALLOC(Data, Size) malloc((Size))
#define QOR_PP_TS_FREE(Data, Pointer) free((Pointer))
#endif

#define QOR_PP_TS__VARIATION_NORMALIZATION_COMPATIBILITY

#ifndef TSByteSwap16
uint16_t TSByteSwap16(uint16_t X);
uint32_t TSByteSwap32(uint32_t X);
size_t TSPopCount32(uint32_t X);
#endif

#ifndef TSRound32
int32_t TSRound32(float X);
#endif

#ifndef TSFloor32
int32_t TSFloor32(float X);
#endif

#ifndef TSMsbPositionOrZero32
uint32_t TSMsbPositionOrZero32(uint32_t X);
uint32_t TSLsbPositionOrBitWidth32(uint32_t X);
#endif

#define QOR_PP_TS__FEATURE_FLAG0(Feature) (1ull << QOR_PP_TS__FEATURE_ID_##Feature)
#define QOR_PP_TS__FEATURE_FLAG1(Feature) (1ull << (QOR_PP_TS__FEATURE_ID_##Feature - 64))
#define QOR_PP_TS__FEATURE_FLAG2(Feature) (1ull << (QOR_PP_TS__FEATURE_ID_##Feature - 128))
#define QOR_PP_TS__FEATURE_FLAG3(Feature) (1ull << (QOR_PP_TS__FEATURE_ID_##Feature - 192))

// #define QOR_PP_TS_SANITY_CHECK
// #define QOR_PP_TS_DUMP

#ifdef QOR_PP_TS_DUMP
  #define QOR_PP_TS_DUMPF(...) printf(__VA_ARGS__), fflush(stdout)
#else
  #define QOR_PP_TS_DUMPF(...)
#endif

#ifndef QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN
#define QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(Name)
#define QOR_PP_TS_INSTRUMENT_BLOCK_END(Name)
#define QOR_PP_TS_INSTRUMENT_FUNCTION_BEGIN
#define QOR_PP_TS_INSTRUMENT_FUNCTION_END
#endif

#define QOR_PP_TS__GLYPH_FEATURE_MASK ((QOR_PP_TS_GLYPH_FLAG_CFAR << 1) - 1)
// In USE, glyphs are mostly not pre-flagged for feature application.
// However, we do want to flag rphf/pref results for reordering, so we want to
// keep all of the flags as usual, and only use these feature flags for filtering.
#define QOR_PP_TS__USE_GLYPH_FEATURE_MASK (QOR_PP_TS_GLYPH_FLAG_ISOL | QOR_PP_TS_GLYPH_FLAG_FINA | QOR_PP_TS_GLYPH_FLAG_FIN2 | QOR_PP_TS_GLYPH_FLAG_FIN3 | \
                                      QOR_PP_TS_GLYPH_FLAG_MEDI | QOR_PP_TS_GLYPH_FLAG_MED2 | QOR_PP_TS_GLYPH_FLAG_INIT | QOR_PP_TS_GLYPH_FLAG_NUMR | \
                                      QOR_PP_TS_GLYPH_FLAG_DNOM | QOR_PP_TS_GLYPH_FLAG_FRAC)
#define QOR_PP_TS__JOINING_FEATURE_MASK (QOR_PP_TS_GLYPH_FLAG_ISOL | QOR_PP_TS_GLYPH_FLAG_FINA | QOR_PP_TS_GLYPH_FLAG_FIN2 | QOR_PP_TS_GLYPH_FLAG_FIN3 | \
                                    QOR_PP_TS_GLYPH_FLAG_MEDI | QOR_PP_TS_GLYPH_FLAG_MED2 | QOR_PP_TS_GLYPH_FLAG_INIT)
#define QOR_PP_TS__JOINING_FEATURE_TO_GLYPH_FLAG(Feature) (1 << ((Feature) - 1))

}}//qor::textshaping


#endif//QOR_PP_H_TEXT_SHAPING_CORE_MACROS
