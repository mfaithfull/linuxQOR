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

#define KBTS__UNUSED(X) (void)sizeof((X))
#define KBTS__FOR(I, Start, End) for(kbts_un I = (Start); I < (End); ++I)
#define KBTS__ZERO {}
#define KBTS__ZERO_TYPE(X) std::memset((X), 0, sizeof(*(X)))
#define KBTS__MAX(A, B) (((A) < (B)) ? (B) : (A))
#define KBTS__MIN(A, B) (((A) < (B)) ? (A) : (B))
#define KBTS__IDIV_ROUND_UP(A, B) (((A) + ((B) - 1)) / (B))
#define KBTS__ROUND_UP_POW2(A, B) (((A) + ((B) - 1)) & ~((B) - 1))
#define KBTS__ARRAY_LENGTH(A) (sizeof(A)/sizeof(*(A)))
#define KBTS__POINTER_AFTER(Type, X) ((Type *)((X) + 1))
#define KBTS__POINTER_OFFSET(Type, Base, Offset) ((Type *)((char *)(Base) + (Offset)))
#define KBTS__POINTER_DIFF32(Pointer, Base) ((kbts_u32)((kbts_uptr)(Pointer) - (kbts_uptr)(Base)))
#define KBTS__POINTER_DIFF(Pointer, Base) ((kbts_un)((kbts_uptr)(Pointer) - (kbts_uptr)(Base)))
#define KBTS__ALIGN_POINTER(Type, Pointer, Align) (Type *)(((kbts_un)(Pointer) + ((Align) - 1)) & ~((Align) - 1))
#define KBTS__PASTE_1(A, B) A##B
#define KBTS__PASTE_0(A, B) KBTS__PASTE_1(A, B)
#define KBTS__PASTE(A, B) KBTS__PASTE_0(A, B)
#define KBTS__IN_SET(X, Set) ((1u << (X)) & (Set))
#define KBTS__SET32_0(Arg) | (1u << (Arg)) KBTS__SET32_1
#define KBTS__SET32_1(Arg) | (1u << (Arg)) KBTS__SET32_0
#define KBTS__SET32_0End
#define KBTS__SET32_1End
#define KBTS__SET32(Args) (0u KBTS__PASTE(KBTS__SET32_0 Args, End))
#define KBTS__IN_SET64(X, Set) ((1ull << (X)) & (Set))
#define KBTS__SET64_0(Arg) | (1ull << (Arg)) KBTS__SET64_1
#define KBTS__SET64_1(Arg) | (1ull << (Arg)) KBTS__SET64_0
#define KBTS__SET64_0End
#define KBTS__SET64_1End
#define KBTS__SET64(Args) (0ull KBTS__PASTE(KBTS__SET64_0 Args, End))
#define KBTS__U32BE(X) kbts__ByteSwap32((X))
#define KBTS__U32LE(X) (X)
#define KBTS__BIT_WIDTH(Type) (sizeof(Type)*8)

#define KBTS__DELETED_SORT_KEY 0xFFFFFFFF

#define KBTS__BUCKETED_GLYPHS_PER_BLOCK 64
#define KBTS_LOOKUP_STACK_SIZE 32
#define KBTS_MAX_GPOS_LOOKUP_DEPTH 64

#ifndef KBTS_ASSERT
#  include <assert.h>
#  define KBTS_ASSERT(Cond) assert(Cond)
#endif

#include <stdio.h>

// D4: non-QOR allocation (stdlib malloc/free). Kept in the first pass;
// consolidated in shaping/status.md.
#ifndef KBTS_MALLOC
#include <stdlib.h>
#define KBTS_MALLOC(Data, Size) malloc((Size))
#define KBTS_FREE(Data, Pointer) free((Pointer))
#endif

#define KBTS__VARIATION_NORMALIZATION_COMPATIBILITY

#ifndef kbts__ByteSwap16
qor_pp_forceinline kbts_u16 kbts__ByteSwap16(kbts_u16 X)
{
  kbts_u16 Result = (kbts_u16)((X >> 8) | (X << 8));
  return Result;
}
qor_pp_forceinline kbts_u32 kbts__ByteSwap32(kbts_u32 X)
{
  kbts_u32 Result = (X >> 24) |
                    ((X & 0xFF0000) >> 8) |
                    ((X & 0xFF00) << 8) |
                    ((X & 0xFF) << 24);
  return Result;
}
qor_pp_forceinline kbts_un kbts__PopCount32(kbts_u32 X)
{
  kbts_un Result = 0;
  while(X)
  {
    Result += (X & 1);
    X >>= 1;
  }
  return Result;
}
#endif

#ifndef kbts__Round32
qor_pp_forceinline kbts_s32 kbts__Round32(float X)
{
  int Result = (int)X;
  float ResultF = (float)Result;
  if((ResultF != X) && (X < 0))
  {
    Result -= 1;
    ResultF -= 1;
  }

  // When the fractional part == 0.5f, round towards +infinity.
  if((X - ResultF) >= 0.5f)
  {
    Result += 1;
  }

  return Result;
}
#endif

#ifndef kbts__Floor32
qor_pp_forceinline kbts_s32 kbts__Floor32(float X)
{
  int Result = (int)X;
  float ResultF = (float)Result;
  if((ResultF != X) && (X < 0))
  {
    Result -= 1;
  }

  return Result;
}
#endif

#ifndef kbts__MsbPositionOrZero32
qor_pp_forceinline kbts_u32 kbts__MsbPositionOrZero32(kbts_u32 X)
{
  kbts_u32 Result = 0;
  while(X >>= 1)
  {
    ++Result;
  }
  return Result;
}
qor_pp_forceinline kbts_u32 kbts__LsbPositionOrBitWidth32(kbts_u32 X)
{
  kbts_u32 Result = 32;
  if(X)
  {
    Result = 0;
    while(!(X & 1))
    {
      X >>= 1;
      ++Result;
    }
  }
  return Result;
}
#endif

#define KBTS__FEATURE_FLAG0(Feature) (1ull << KBTS__FEATURE_ID_##Feature)
#define KBTS__FEATURE_FLAG1(Feature) (1ull << (KBTS__FEATURE_ID_##Feature - 64))
#define KBTS__FEATURE_FLAG2(Feature) (1ull << (KBTS__FEATURE_ID_##Feature - 128))
#define KBTS__FEATURE_FLAG3(Feature) (1ull << (KBTS__FEATURE_ID_##Feature - 192))

// #define KBTS_SANITY_CHECK
// #define KBTS_DUMP

#ifdef KBTS_DUMP
  #define KBTS_DUMPF(...) printf(__VA_ARGS__), fflush(stdout)
#else
  #define KBTS_DUMPF(...)
#endif

#ifndef KBTS_INSTRUMENT_BLOCK_BEGIN
#define KBTS_INSTRUMENT_BLOCK_BEGIN(Name)
#define KBTS_INSTRUMENT_BLOCK_END(Name)
#define KBTS_INSTRUMENT_FUNCTION_BEGIN
#define KBTS_INSTRUMENT_FUNCTION_END
#endif

#define KBTS__GLYPH_FEATURE_MASK ((KBTS_GLYPH_FLAG_CFAR << 1) - 1)
// In USE, glyphs are mostly not pre-flagged for feature application.
// However, we do want to flag rphf/pref results for reordering, so we want to
// keep all of the flags as usual, and only use these feature flags for filtering.
#define KBTS__USE_GLYPH_FEATURE_MASK (KBTS_GLYPH_FLAG_ISOL | KBTS_GLYPH_FLAG_FINA | KBTS_GLYPH_FLAG_FIN2 | KBTS_GLYPH_FLAG_FIN3 | \
                                      KBTS_GLYPH_FLAG_MEDI | KBTS_GLYPH_FLAG_MED2 | KBTS_GLYPH_FLAG_INIT | KBTS_GLYPH_FLAG_NUMR | \
                                      KBTS_GLYPH_FLAG_DNOM | KBTS_GLYPH_FLAG_FRAC)
#define KBTS__JOINING_FEATURE_MASK (KBTS_GLYPH_FLAG_ISOL | KBTS_GLYPH_FLAG_FINA | KBTS_GLYPH_FLAG_FIN2 | KBTS_GLYPH_FLAG_FIN3 | \
                                    KBTS_GLYPH_FLAG_MEDI | KBTS_GLYPH_FLAG_MED2 | KBTS_GLYPH_FLAG_INIT)
#define KBTS__JOINING_FEATURE_TO_GLYPH_FLAG(Feature) (1 << ((Feature) - 1))

}}//qor::textshaping


#endif//QOR_PP_H_TEXT_SHAPING_CORE_MACROS
