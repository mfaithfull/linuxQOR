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

// doc: docs/src/qor/essentials/text/shaping/engine/driver_support.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../ucd/tables.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../engine/lookup_filter.h"
#include "../engine/iteration.h"
#include "../engine/glyph_storage.h"
#include "../engine/gsub_substitution.h"
#include "../engine/driver_support.h"

namespace qor{ namespace textshaping{

kbts__glyph_list kbts__PushGlyphList(kbts_glyph_storage *Storage, kbts_glyph *First, kbts_glyph *Last)
{
  kbts__glyph_list Result = KBTS__ZERO;

  Result.SentinelPrev = Storage->GlyphSentinel.Prev;
  Result.SentinelNext = Storage->GlyphSentinel.Next;
  Result.OneBeforeFirst = First->Prev;
  Result.OnePastLast = Last->Next;

  First->Prev = Last->Next = (kbts_glyph *)&Storage->GlyphSentinel;
  First->Prev->Next = First;
  Last->Next->Prev = Last;

  return Result;
}

void kbts__PopGlyphList(kbts_glyph_storage *Storage, kbts__glyph_list *List)
{
  List->OneBeforeFirst->Next = Storage->GlyphSentinel.Next;
  List->OnePastLast->Prev = Storage->GlyphSentinel.Prev;

  // Storage->GlyphSentinel.Prev->Next = Storage->GlyphSentinel.Next->Prev = &Storage->GlyphSentinel;

  if((kbts_glyph *)&Storage->GlyphSentinel != List->OneBeforeFirst)
  {
    Storage->GlyphSentinel.Next = List->SentinelNext;
  }
  if((kbts_glyph *)&Storage->GlyphSentinel != List->OnePastLast)
  {
    Storage->GlyphSentinel.Prev = List->SentinelPrev;
  }

  Storage->GlyphSentinel.Prev->Next = Storage->GlyphSentinel.Next->Prev = (kbts_glyph *)&Storage->GlyphSentinel;

  std::memset(List, 0, sizeof(*List));
}

void kbts__GsubFrameInitialize(kbts__gsub_frame *Frame, kbts_glyph *InputGlyph, kbts_u16 LookupIndex)
{
  std::memset(Frame, 0, sizeof(*Frame));
  Frame->InputGlyph = InputGlyph;
  Frame->LookupIndex = LookupIndex;
}

int kbts__WouldSubstitute(kbts_shape_scratchpad *Scratchpad, kbts_shape_config *Config, kbts_glyph_storage *Storage,
                          kbts__lookup_list *LookupList,
                          kbts__gsub_frame *Frames, kbts__feature *Feature, kbts__skip_flags SkipFlags,
                          kbts_glyph *Glyphs, kbts_un GlyphCount)
{
  int Result = 0;

  KBTS_ASSERT(GlyphCount <= 4);
  kbts_glyph TempSentinel;
  kbts_glyph Scratch[4];

  KBTS__FOR(GlyphIndex, 0, GlyphCount)
  {
    kbts_glyph *ScratchGlyph = &Scratch[GlyphIndex];

    // Glyphs is assumed to be in-order on the stack or something.
    // This is one of the rare places where we manipulate arrays.
    *ScratchGlyph = Glyphs[GlyphIndex];
    ScratchGlyph->Prev = ScratchGlyph - 1;
    ScratchGlyph->Next = ScratchGlyph + 1;
  }
  Scratch[0].Prev = &TempSentinel;
  Scratch[GlyphCount - 1].Next = &TempSentinel;
  TempSentinel.Next = &Scratch[0];
  TempSentinel.Prev = &Scratch[GlyphCount - 1];

  kbts__glyph_list OldList = kbts__PushGlyphList(Storage, &Scratch[0], &Scratch[GlyphCount - 1]);

  kbts__iterate_lookups IterateLookups = kbts__IterateLookups(LookupList, Feature);
  while(kbts__NextLookup(&IterateLookups))
  {
    if(IterateLookups.Lookup)
    {
      kbts_glyph *CurrentGlyph = &Scratch[0];
      while(kbts__GlyphIsValid(Storage, CurrentGlyph))
      {
        kbts__GsubFrameInitialize(&Frames[0], CurrentGlyph, IterateLookups.LookupIndex);
        kbts_un FrameCount = 1;

        kbts__BeginLookupApplication(Scratchpad, CurrentGlyph);

        while(FrameCount)
        {
          kbts__substitution_result_flags SubstitutionResult = kbts__DoSubstitution(Scratchpad, Config, Storage, LookupList, 0, 0, Frames, &FrameCount, 1, SkipFlags, 0);

          if(SubstitutionResult & KBTS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION)
          {
            Result = 1;
            goto Done;
          }
        }

        CurrentGlyph = kbts__EndLookupApplication(Scratchpad);
      }
    }
  }

Done:;
  kbts__PopGlyphList(Storage, &OldList);

  return Result;
}

void kbts__DllistReverseSublist(kbts_glyph *First, kbts_glyph *OnePastLast)
{
  kbts_glyph *OneBeforeFirst = First->Prev;
  kbts_glyph *Last = First;

  for(kbts_glyph *Glyph = First;
      ;
      )
  {
    kbts_glyph *Next = Glyph->Next;

    Glyph->Next = Glyph->Prev;
    Glyph->Prev = Next;

    Last = Glyph;
    Glyph = Next;
    if(Glyph == OnePastLast)
    {
      break;
    }
  }

  if(First != OnePastLast)
  {
    Last->Prev = OneBeforeFirst;
    Last->Prev->Next = Last;
    First->Next = OnePastLast;
    First->Next->Prev = First;
  }
}

kbts_u32 kbts__ReadU24BeUnaligned(void *Data)
{
  kbts_u8 *AsBytes = (kbts_u8 *)Data;
  kbts_u32 Result = (kbts_u32)(kbts_u8)AsBytes[2] | ((kbts_u32)(kbts_u8)AsBytes[1] << 8) | ((kbts_u32)(kbts_u8)AsBytes[0] << 16);
  return Result;
}

void kbts__FreeGlyphBucket(kbts_shape_scratchpad *Scratchpad, kbts_un SequentialLookupIndex)
{
  kbts__bucketed_glyph_block_header *Sentinel = &Scratchpad->LookupGlyphBuckets[SequentialLookupIndex];

  kbts__bucketed_glyph_block_header *First = Sentinel->Next;
  kbts__bucketed_glyph_block_header *Last = Sentinel->Prev;
  if(First != Sentinel)
  {
    First->Prev = Scratchpad->FreeBucketedBlockSentinel.Prev;
    Last->Next = &Scratchpad->FreeBucketedBlockSentinel;

    First->Prev->Next = First;
    Last->Next->Prev = Last;

    KBTS__DLLIST_SENTINEL_INIT(Sentinel);
  }
}

void kbts__LoadParents(kbts_glyph *Glyph, kbts_glyph_parent *Parents, kbts_un *ParentCount_, kbts_u32 *ParentsLoaded_)
{
  kbts_s32 *ParentDeltas = kbts__GetParentInfoDeltas(Glyph->ParentInfo);
  kbts_un ParentCount = kbts__GetParentInfoCount(Glyph->ParentInfo);

  kbts_un DoubleDecompositionCount = 0;
  KBTS__FOR(ParentIndex, 0, ParentCount)
  {
    kbts_glyph_parent Parent = KBTS__ZERO;
    Parent.Codepoint = Glyph->Codepoint + (kbts_u32)ParentDeltas[ParentIndex];

    kbts_u64 Decomposition = kbts__GetUnicodeDecomposition(Parent.Codepoint);
    Parent.Codepoint1 = kbts__GetDecompositionCodepoint(Decomposition, 1);

    Parents[DoubleDecompositionCount++] = Parent;
  }

  *ParentCount_ = DoubleDecompositionCount;
  *ParentsLoaded_ = 0;
}

}}//qor::textshaping