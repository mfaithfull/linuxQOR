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

// doc: docs/src/qor/essentials/text/shaping/engine/sequence_lookup.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_SEQUENCE_LOOKUP
#define QOR_PP_H_TEXT_SHAPING_ENGINE_SEQUENCE_LOOKUP

namespace qor{ namespace textshaping{

typedef struct kbts__sequence_lookup_result
{
  kbts__sequence_lookup_record *Records;
  kbts_glyph *OnePastLastGlyphMatched;

  // This is specified _nowhere_ in the docs, BUT some sequence lookups have 0 records, and exist just to prevent the
  // next lookups from executing.
  // So, checking if we got any records is not enough to figure out whether we need to "apply" this lookup.
  // We need to have an explicit bool as well.
  // Sigh.
  kbts_b32 Matched;

  kbts_u16 RecordCount;
  kbts_u16 InputSequenceCountIncludingSkippedGlyphs;
} kbts__sequence_lookup_result;

typedef struct kbts__sequence_match
{
  kbts_glyph *OnePastMatchGlyph;

  kbts_u16 MatchCount;
  kbts_u16 MatchOrSkipCount;
} kbts__sequence_match;

kbts__sequence_match kbts__MatchIdOrClassSequenceSlowPath(kbts_glyph_storage *Storage, kbts__unpacked_lookup *Lookup, kbts_u32 SkipFlags, kbts_u32 SkipUnicodeFlags,
                                                          kbts_u16 *Expected, kbts_un ExpectedCount, kbts_u16 *ClassDefinition,
                                                          kbts_glyph *AtGlyph, kbts_b32 Backward);

kbts__sequence_match kbts__MatchCoverageSequence(kbts_glyph_storage *Storage, kbts__unpacked_lookup *Lookup, kbts_u32 SkipFlags, kbts_u32 SkipUnicodeFlags,
                                                 void *Base, kbts_u16 *CoverageOffsets, kbts_un CoverageCount,
                                                 kbts_glyph *AtGlyph, kbts_b32 Backward);

kbts_b32 kbts__BranchlessCompareArray16(kbts_u16 *A, kbts_u16 *B, kbts_un Count);

kbts__sequence_lookup_result kbts__DoSequenceLookup(kbts_glyph_storage *Storage, kbts__unpacked_lookup *Lookup, kbts_u16 *Base, kbts__cover_glyph_result Cover,
                                                    kbts_glyph *AtGlyph, kbts__skip_flags SkipFlags, kbts_u32 SkipUnicodeFlags);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_SEQUENCE_LOOKUP