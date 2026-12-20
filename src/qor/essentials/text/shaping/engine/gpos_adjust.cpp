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

// doc: docs/src/qor/essentials/text/shaping/engine/gpos_adjust.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_access.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../font/ttf_classdef.h"
#include "../engine/lookup_filter.h"
#include "../font/blob.h"
#include "../engine/script_shaper.h"
#include "../engine/sequence_lookup.h"
#include "../engine/gpos_adjust.h"

namespace qor{ namespace textshaping{

void kbts__ApplyValueRecord(kbts_glyph *Glyph, kbts__resolved_value_record *ValueRecord)
{
  Glyph->OffsetX += ValueRecord->PlacementX;
  Glyph->OffsetY += ValueRecord->PlacementY;

  Glyph->AdvanceX += ValueRecord->AdvanceX;
  Glyph->AdvanceY += ValueRecord->AdvanceY;
}

kbts_b32 kbts__NextGlyph(kbts_glyph_storage *Storage, kbts__unpacked_lookup *Lookup, kbts_glyph *AtGlyph, kbts__skip_flags SkipFlags, kbts_u32 SkipUnicodeFlags, kbts_glyph **Match, int Backward)
{
  kbts_glyph *MatchingGlyph = 0;

  while(kbts__GlyphIsValid(Storage, AtGlyph))
  {
    if(!kbts__SkipGlyph(AtGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
    {
      MatchingGlyph = AtGlyph;
      break;
    }
    else
    {
      AtGlyph = Backward ? AtGlyph->Prev : AtGlyph->Next;
    }
  }

  *Match = MatchingGlyph;
  return MatchingGlyph != 0;
}

void kbts__AttachGlyph(kbts_glyph_storage *Storage, kbts_glyph *Parent, kbts_glyph *Child, kbts_s32 X, kbts_s32 Y)
{
  kbts_s32 DeltaOffsetX = X - Child->OffsetX;
  kbts_s32 DeltaOffsetY = Y - Child->OffsetY;

  Child->OffsetX = X;
  Child->OffsetY = Y;
  Child->Flags |= KBTS_GLYPH_FLAG_USED_IN_GPOS | KBTS_GLYPH_FLAG_NO_BREAK;
  Child->AttachGlyph = Parent;

  Parent->Flags |= KBTS_GLYPH_FLAG_USED_IN_GPOS;

  for(kbts_glyph *MiddleGlyph = Parent->Next;
      MiddleGlyph != Child;
      MiddleGlyph = MiddleGlyph->Next)
  {
    MiddleGlyph->Flags |= KBTS_GLYPH_FLAG_NO_BREAK;
  }

  // @Speed: Fuck this.
  // Attachments can happen in anti-topological order, so we have to fix them up here.
  // We should store glyph parent/child indices instead of traversing all glyphs.
  for(kbts_glyph *PostGlyph = Child->Next;
      kbts__GlyphIsValid(Storage, PostGlyph);
      PostGlyph = PostGlyph->Next)
  {
    if(PostGlyph->AttachGlyph == Child)
    {
      PostGlyph->OffsetX += DeltaOffsetX;
      PostGlyph->OffsetY += DeltaOffsetY;
    }
  }
}

void kbts__SetLookupOnePastLastGlyph(kbts_shape_scratchpad *Scratchpad, kbts_un Index, kbts_glyph *Glyph)
{
  if(Index > Scratchpad->LookupOnePastLastGlyphIndex)
  {
    Scratchpad->LookupOnePastLastGlyphIndex = (kbts_u32)Index;
    Scratchpad->LookupOnePastLastGlyph = Glyph;
  }
}

kbts__cursive_flags kbts__GetCursiveFlags(kbts_glyph *Glyph)
{
  kbts__cursive_flags Result = (kbts__cursive_flags)Glyph->MarkOrdering;
  return Result;
}

void kbts__SetCursiveFlags(kbts_glyph *Glyph, kbts__cursive_flags CursiveFlags)
{
  Glyph->MarkOrdering = (kbts_u8)CursiveFlags;
}

kbts_b32 kbts__DoSingleAdjustment(kbts_shape_scratchpad *Scratchpad, kbts_shape_config *Config, kbts_glyph_storage *Storage,
                                  kbts__lookup_list *LookupList, kbts_un LookupIndex, kbts_un SubtableIndex, kbts__unpacked_lookup Lookup, kbts_u16 *Base,
                                  kbts_glyph *CurrentGlyph, kbts_un StartIndex, kbts__skip_flags RequestedSkipFlags, kbts_un Depth)
{
  KBTS_INSTRUMENT_FUNCTION_BEGIN;
  enum{SkipUnicodeFlags = KBTS_UNICODE_FLAG_DEFAULT_IGNORABLE};
  kbts__skip_flags RegularSkipFlags = KBTS__SKIP_FLAGS_GPOS_REGULAR(RequestedSkipFlags);
  kbts__skip_flags SequenceSkipFlags = KBTS__SKIP_FLAGS_GPOS_SEQUENCE(RequestedSkipFlags);

  kbts_b32 Result = 0;

  kbts_un OnePastLastGlyphIndex = StartIndex + 1;
  kbts_glyph *OnePastLastGlyph = CurrentGlyph->Next;

  if(kbts__GlyphIncludedInLookupSubtable(Scratchpad, KBTS_SHAPING_TABLE_GPOS, LookupIndex, SubtableIndex, CurrentGlyph))
  {
    while(Lookup.Type == 9)
    {
      kbts__extension *Extension = (kbts__extension *)Base;

      Lookup.Type = kbts__ReadU16Unaligned(&Extension->LookupType);
      Base = KBTS__POINTER_OFFSET(kbts_u16, Extension, kbts__ReadU32Unaligned(&Extension->Offset));
    }

    kbts_u16 LookupFormat = kbts__ReadU16Unaligned(Base);

    kbts__cover_glyph_result Cover = KBTS__ZERO;
    Cover.Valid = kbts__GlyphPassesLookupFilter(CurrentGlyph, &Lookup);
    kbts__coverage *Coverage = 0;
    if(Cover.Valid &&
       kbts__GposLookupBeginsWithCoverage(Lookup.Type, LookupFormat))
    {
      kbts_un CoverageOffset = kbts__ReadU16Unaligned(&Base[1]);
      Coverage = KBTS__POINTER_OFFSET(kbts__coverage, Base, CoverageOffset);
      Cover = kbts__CoverGlyph(Coverage, CurrentGlyph->Id);
    }

    if(Cover.Valid)
    {
      kbts_un OnePastLastGlyphOffset = 0;

      switch(Lookup.Type)
      {
      case 1:
      {
        kbts_u16 ValueFormat = kbts__ReadU16Unaligned(&Base[2]);

        kbts__resolved_value_record ValueRecord = KBTS__ZERO;

        if(LookupFormat == 1)
        {
          kbts__single_adjustment_1 *Adjust = (kbts__single_adjustment_1 *)Base;

          ValueRecord = kbts__ResolveValueRecord(Scratchpad, Adjust, ValueFormat, KBTS__POINTER_AFTER(kbts_u16, Adjust));
        }
        else if(LookupFormat == 2)
        {
          kbts__single_adjustment_2 *Adjust = (kbts__single_adjustment_2 *)Base;

          kbts_un RecordSize = kbts__PopCount32(ValueFormat);
          kbts_u16 *Records = KBTS__POINTER_AFTER(kbts_u16, Adjust);
          kbts_u16 *Record = Records + RecordSize * Cover.Index;

          ValueRecord = kbts__ResolveValueRecord(Scratchpad, Adjust, ValueFormat, Record);
        }

        kbts__ApplyValueRecord(CurrentGlyph, &ValueRecord);

        CurrentGlyph->Flags |= KBTS_GLYPH_FLAG_USED_IN_GPOS;

        Result = 1;
      } break;

      case 2:
      {
        KBTS_INSTRUMENT_BLOCK_BEGIN(PairPositioning);

        kbts_glyph *NextGlyph;
        if(kbts__NextGlyph(Storage, &Lookup, CurrentGlyph->Next, RegularSkipFlags, SkipUnicodeFlags, &NextGlyph, 0))
        {
          kbts_u16 NextGlyphId = NextGlyph->Id;

          void *ValueRecordParent = Base;
          kbts_u16 *Unpacked1Base;
          kbts_u16 *Unpacked2Base;
          kbts_u16 ValueFormat1;
          kbts_u16 ValueFormat2 = 0;
          kbts_un Size1;
          kbts_un Size2;

          {
            kbts__pair_adjustment_1 *Adjust = (kbts__pair_adjustment_1 *)Base;
            ValueFormat1 = kbts__ReadU16Unaligned(&Adjust->ValueFormat1);
            ValueFormat2 = kbts__ReadU16Unaligned(&Adjust->ValueFormat2);

            Size1 = kbts__PopCount32(ValueFormat1);
            Size2 = kbts__PopCount32(ValueFormat2);
          }

          if(LookupFormat == 1)
          {
            kbts__pair_adjustment_1 *Adjust = (kbts__pair_adjustment_1 *)Base;

            kbts_u16 *SetOffsets = KBTS__POINTER_AFTER(kbts_u16, Adjust);
            kbts__pair_set *Set = KBTS__POINTER_OFFSET(kbts__pair_set, Adjust, kbts__ReadU16Unaligned(&SetOffsets[Cover.Index]));

            kbts_un PairRecordSize = Size1 + Size2 + 1; // + 1 because each pair stores the next glyph ID.
            kbts__pair_value_record *PairRecords = KBTS__POINTER_AFTER(kbts__pair_value_record, Set);

            kbts_un PairCount = kbts__ReadU16Unaligned(&Set->Count);

            KBTS_INSTRUMENT_BLOCK_BEGIN(PairSearch);

            #define KBTS__PAIR_SEARCH(PairSize) \
            kbts_un PairSizeTimesPairIndex = 0; \
            while(PairCount > 1) \
            { \
              kbts_un HalfCount = PairCount / 2; \
              PairSizeTimesPairIndex = (kbts__ReadU16Unaligned(&PairRecords[PairSizeTimesPairIndex + HalfCount*PairSize - PairSize].SecondGlyph) < NextGlyphId) ? (PairSizeTimesPairIndex + HalfCount*PairSize) : PairSizeTimesPairIndex; \
              PairCount -= HalfCount; \
            } \
            kbts__pair_value_record *PairRecord = PairRecords + PairSizeTimesPairIndex; \
            if(kbts__ReadU16Unaligned(&PairRecord->SecondGlyph) == NextGlyphId) \
            { \
              kbts_u16 *Records = KBTS__POINTER_AFTER(kbts_u16, PairRecord); \
              Unpacked1Base = Records; \
              Unpacked2Base = Records + Size1; \
              ValueRecordParent = Set; \
              KBTS_INSTRUMENT_BLOCK_END(PairSearch); \
              goto ApplyPairPositioning; \
            }

            if(PairRecordSize == 2)
            {
              KBTS__PAIR_SEARCH(2);
            }
            else if(PairRecordSize == 3)
            {
              KBTS__PAIR_SEARCH(3);
            }
            else
            {
              kbts__pair_value_record *PairRecord = PairRecords;

              while(PairCount > 1)
              {
                kbts_un HalfCount = PairCount / 2;

                kbts__pair_value_record *OnePastProbe = PairRecord + HalfCount * PairRecordSize;
                kbts__pair_value_record *Probe = OnePastProbe - PairRecordSize;

                if(kbts__ReadU16Unaligned(&Probe->SecondGlyph) < NextGlyphId)
                {
                  PairRecord = OnePastProbe;
                }

                PairCount -= HalfCount;
              }

              if(kbts__ReadU16Unaligned(&PairRecord->SecondGlyph) == NextGlyphId)
              {
                kbts_u16 *Records = KBTS__POINTER_AFTER(kbts_u16, PairRecord);

                Unpacked1Base = Records;
                Unpacked2Base = Records + Size1;
                ValueRecordParent = Set;
                KBTS_INSTRUMENT_BLOCK_END(PairSearch);

                goto ApplyPairPositioning;
              }
            }

            #undef KBTS__PAIR_SEARCH
            KBTS_INSTRUMENT_BLOCK_END(PairSearch);
          }
          else if(LookupFormat == 2)
          {
            KBTS_INSTRUMENT_BLOCK_BEGIN(PairClasses);

            kbts__pair_adjustment_2 *Adjust = (kbts__pair_adjustment_2 *)Base;
            kbts_u16 *ClassDef1 = KBTS__POINTER_OFFSET(kbts_u16, Adjust, kbts__ReadU16Unaligned(&Adjust->ClassDefinition1Offset));
            kbts_u16 *ClassDef2 = KBTS__POINTER_OFFSET(kbts_u16, Adjust, kbts__ReadU16Unaligned(&Adjust->ClassDefinition2Offset));

            kbts_un PairRecordSize = Size1 + Size2;
            kbts_u16 *PairRecords = KBTS__POINTER_AFTER(kbts_u16, Adjust);

            // From the Microsoft docs:
            //   PairPosFormat2 requires that each glyph in all pairs be assigned to a class, which is
            //   identified by an integer called a class value.
            // This _seems_ like it would mean that, if either glyph is not specified in its respective
            // class definition table, then we should skip the lookup.
            // However, this seems wrong in practice. Undefined classes seem to just default to 0, and then
            // the bounds check takes care of deciding whether the lookup is okay to apply or not.
            // @Speed: Interleave these lookups.
            kbts__glyph_class_from_table_result Class1 = kbts__GlyphClassFromTable(ClassDef1, CurrentGlyph->Id);
            kbts__glyph_class_from_table_result Class2 = kbts__GlyphClassFromTable(ClassDef2, NextGlyphId);

            kbts_un Adjust_Class1Count = kbts__ReadU16Unaligned(&Adjust->Class1Count);
            kbts_un Adjust_Class2Count = kbts__ReadU16Unaligned(&Adjust->Class2Count);

            if((Class1.Class < Adjust_Class1Count) &&
               (Class2.Class < Adjust_Class2Count))
            {
              kbts_u16 *PairRecord = PairRecords + Class1.Class * PairRecordSize * Adjust_Class2Count + Class2.Class * PairRecordSize;

              Unpacked1Base = PairRecord;
              Unpacked2Base = PairRecord + Size1;

              KBTS_INSTRUMENT_BLOCK_END(PairClasses);
              goto ApplyPairPositioning;
            }

            KBTS_INSTRUMENT_BLOCK_END(PairClasses);
          }

          if(0)
          {
            ApplyPairPositioning:;

            KBTS_INSTRUMENT_BLOCK_BEGIN(ApplyPairPositioning);

            kbts__resolved_value_record ValueRecord1 = kbts__ResolveValueRecord(Scratchpad, ValueRecordParent, ValueFormat1, Unpacked1Base);
            kbts__ApplyValueRecord(CurrentGlyph, &ValueRecord1);

            CurrentGlyph->Flags |= KBTS_GLYPH_FLAG_USED_IN_GPOS;
            NextGlyph->Flags |= KBTS_GLYPH_FLAG_USED_IN_GPOS;

            OnePastLastGlyph = CurrentGlyph->Next;

            if(ValueFormat2)
            {
              kbts__resolved_value_record ValueRecord2 = kbts__ResolveValueRecord(Scratchpad, ValueRecordParent, ValueFormat2, Unpacked2Base);
              kbts__ApplyValueRecord(NextGlyph, &ValueRecord2);
              OnePastLastGlyph = NextGlyph->Next;
            }

            KBTS_INSTRUMENT_BLOCK_END(ApplyPairPositioning);

            Result = 1;
          }
        }

        KBTS_INSTRUMENT_BLOCK_END(PairPositioning);
      } break;

      // All three types of attachment (cursive, mark-to-base, mark-to-ligature) look backward instead of forward.
      case 3:
      {
        kbts__cursive_attachment *Adjust = (kbts__cursive_attachment *)Base;
        kbts__entry_exit *EntryExits = KBTS__POINTER_AFTER(kbts__entry_exit, Adjust);

        kbts_glyph *Prev;
        if(kbts__NextGlyph(Storage, &Lookup, CurrentGlyph->Prev, RegularSkipFlags, SkipUnicodeFlags, &Prev, 1))
        {
          // For two cursive glyphs to be aligned, they both need to be defined by the same cursive attachment table.
          kbts__cover_glyph_result PrevCover = kbts__CoverGlyph(Coverage, Prev->Id);

          if(PrevCover.Valid)
          {
            // Get anchor points for both glyphs.
            kbts__entry_exit *PrevEntryExit = &EntryExits[PrevCover.Index];
            kbts__entry_exit *EntryExit = &EntryExits[Cover.Index];

            kbts_un PrevEntryExit_ExitAnchorOffset = kbts__ReadU16Unaligned(&PrevEntryExit->ExitAnchorOffset);
            kbts_un EntryExit_EntryAnchorOffset = kbts__ReadU16Unaligned(&EntryExit->EntryAnchorOffset);

            if(PrevEntryExit_ExitAnchorOffset &&
               EntryExit_EntryAnchorOffset)
            {
              kbts__anchor *PrevExitAnchor = KBTS__POINTER_OFFSET(kbts__anchor, Adjust, PrevEntryExit_ExitAnchorOffset);
              kbts__anchor *EntryAnchor = KBTS__POINTER_OFFSET(kbts__anchor, Adjust, EntryExit_EntryAnchorOffset);

              kbts_s32 Anchor0X, Anchor0Y;
              kbts__ResolveAnchorXy(Scratchpad, PrevExitAnchor, &Anchor0X, &Anchor0Y);

              kbts_s32 Anchor1X, Anchor1Y;
              kbts__ResolveAnchorXy(Scratchpad, EntryAnchor, &Anchor1X, &Anchor1Y);

              kbts_s32 Advance0X = Prev->AdvanceX;
              kbts_s32 Advance1X = CurrentGlyph->AdvanceX;
              kbts_s32 Offset0X = Prev->OffsetX;
              kbts_s32 Offset0Y = Prev->OffsetY;
              kbts_s32 Offset1X = CurrentGlyph->OffsetX;
              kbts_s32 Offset1Y = CurrentGlyph->OffsetY;

              // Cursive positioning is made up of two parts.
              // The first part is glyph-to-glyph alignment, which depends on the text direction.
              // Here, we are only concerned with making the relative placements of the glyphs correct,
              // insofar as they follow the specified anchor positions.
              //
              // The OpenType spec makes no attempt to describe how the two glyphs should be aligned, mathematically
              // speaking.
              //
              // This is all we get:
              //
              //   "To position glyphs using the CursivePosFormat1 subtable, a text-processing client aligns the exit
              //   anchor point of a glyph with the entry anchor point of the following glyph."
              //
              // In practice, we reproduce harfbuzz's behavior here, which is:
              // - Glyph1.Offset.X is unaffected
              // - Glyph1.Advance.X = Glyph1.Offset.X + Glyph1.Anchor.X, aka. the _actual position of its anchor_
              // - Glyph2.Offset.X = -Glyph2.Anchor.X
              // - Glyph2.Offset.Y = Glyph1.Anchor.Y - Glyph2.Anchor.Y
              // - Glyph2.Advance.X -= Glyph2.Anchor.X
              //
              // (...where "X" here just means "the main direction". In top-to-bottom or bottom-to-top contexts, that
              // would be the Y coordinate, but we do not support those yet.)
              //
              // So, instead of aligning everything with offsets, we use Advance to align _the rest of the string_
              // horizontally with the first glyph, and not just the next glyph.
              //
              // It might seem dumb to modify both Glyph2.Offset _and_ Glyph2.Advance, because, when the glyphs are next
              // to one another, this is equivalent to modifying Glyph1.Advance. However, due to lookup flag nonsense,
              // there may be some glyphs between Glyph1 and Glyph2, and, _apparently_, it is fine to adjust them by the
              // position of Glyph1's anchor point, and it is not fine to adjust them by the position of Glyph2's anchor
              // point.
              //
              // This Advance tweak seems like it would be wrong, because any marks attached to Glyph1 will then have
              // invalid positions. The hope is that this does not matter in practice, because 'mark' is applied after
              // 'curs', and font designers are expected to know that and to know never to apply mark attachments
              // before cursive positioning, I guess.
              if(!kbts__ShaperRtl(Config->Shaper))
              {
                Advance0X = Offset0X + Anchor0X;
                kbts_s32 Dx = -Anchor1X - Offset1X;
                Advance1X += Dx;
                Offset1X += Dx;
              }
              else
              {
                kbts_s32 Dx = -Anchor0X - Offset0X;
                Advance0X += Dx;
                Offset0X += Dx;
                Advance1X = Offset1X + Anchor1X;
              }

              Prev->AdvanceX = Advance0X;
              Prev->OffsetX = Offset0X;
              Prev->Flags |= (KBTS_GLYPH_FLAG_CURSIVE | KBTS_GLYPH_FLAG_USED_IN_GPOS | KBTS_GLYPH_FLAG_NO_BREAK);
              kbts__SetCursiveFlags(Prev, KBTS__CURSIVE_FLAG_START);
              CurrentGlyph->AdvanceX = Advance1X;
              CurrentGlyph->OffsetX = Offset1X;
              CurrentGlyph->Flags |= KBTS_GLYPH_FLAG_CURSIVE | KBTS_GLYPH_FLAG_USED_IN_GPOS;
              kbts__SetCursiveFlags(CurrentGlyph, KBTS__CURSIVE_FLAG_END);

              for(kbts_glyph *CursiveGlyph = Prev->Next;
                  CursiveGlyph != CurrentGlyph;
                  CursiveGlyph = CursiveGlyph->Next)
              {
                CursiveGlyph->Flags |= KBTS_GLYPH_FLAG_NO_BREAK;
                kbts__SetCursiveFlags(CursiveGlyph, 0);
              }

              // The second part is aligning the newly-formed cursive cluster to the "baseline". It is trickier than you'd expect.
              //
              // When applying cursive attachments, Glyph1 (RIGHT_TO_LEFT=0) or Glyph2 (RIGHT_TO_LEFT=1) is treated as being
              // "on the baseline" and its Y coordinate is used as the reference Y coordinate for the entire cursive glyph
              // cluster that has been formed so far.
              // This means that, anytime we apply a cursive attachment, we have to offset _all_ of the cursive glyphs to the
              // left (RIGHT_TO_LEFT=0) or to the right (RIGHT_TO_LEFT=1) of it.
              // This is obviously O(n^2), and @Speed: it might be worthwhile to record cursive offsets as we go, and only resolve
              // them when we actually need them, i.e. when applying a non-cursive lookup or, at the latest, when we are done with
              // positioning.
              //
              // The glyph being attached is set at a hard relative offset from the reference glyph. Its previous Y coordinate only
              // matters insofar as we need to align every other cursive glyph in its direction.

              kbts_s32 CursiveDy = 0;
              kbts_glyph *CursiveGlyph = CurrentGlyph;
              int Backward = 0;
              kbts_u32 AdjustNearbyGlyphs = (CurrentGlyph->Flags & KBTS_GLYPH_FLAG_CURSIVE);

              if(!(Lookup.Flags & KBTS__LOOKUP_FLAG_RIGHT_TO_LEFT))
              {
                kbts_s32 NewOffset1Y = Offset0Y + Anchor0Y - Anchor1Y;
                CursiveDy = NewOffset1Y - Offset1Y;
              }
              else
              {
                kbts_s32 NewOffset0Y = Offset1Y + Anchor1Y - Anchor0Y;
                CursiveDy = NewOffset0Y - Offset0Y;
                Backward = 1;
                CursiveGlyph = Prev;
                AdjustNearbyGlyphs = 1;
              }

              CursiveGlyph->OffsetY += CursiveDy;

              if(AdjustNearbyGlyphs)
              {
                kbts__SetCursiveFlags(CursiveGlyph, 0);
                CursiveGlyph = Backward ? CursiveGlyph->Prev : CursiveGlyph->Next;

                kbts__cursive_flags StopFlag = Backward ? KBTS__CURSIVE_FLAG_END : KBTS__CURSIVE_FLAG_START;

                while(kbts__GlyphIsValid(Storage, CursiveGlyph))
                {
                  kbts__cursive_flags CursiveFlags = kbts__GetCursiveFlags(CursiveGlyph);

                  if(CursiveFlags & StopFlag)
                  {
                    break;
                  }
                  else if(CursiveGlyph->Flags & KBTS_GLYPH_FLAG_CURSIVE)
                  {
                    CursiveGlyph->OffsetY += CursiveDy;
                  }
                  else if(!(CursiveGlyph->Classes.Class & KBTS__GLYPH_CLASS_MARK)) // Ignore marks.
                  {
                    break;
                  }

                  CursiveGlyph = Backward ? CursiveGlyph->Prev : CursiveGlyph->Next;
                }
              }

              Result = 1;
            }
          }
        }
      } break;

      case 4:
      case 6:
      {
        kbts__mark_to_base_attachment *Adjust = (kbts__mark_to_base_attachment *)Base;

        // We want to know which glyph to attach to, and how far that glyph is from us.
        // To do that, we add up all advances between it and us.
        // There is a slight wrinkle here: most shapers end up zeroing mark advances at the _end_
        // of the shaping process, which would retroactively make a naive advance accumulation wrong.
        // We have to take that into account here, and only accumulate mark advances for shapers that
        // don't do that zeroing at the end (either because they do it at the beginning of GPOS, or
        // because they don't do it at all).
        kbts_b32 CountMarkAdvances = !kbts__ShaperClearsMarkAdvancesInPostGposFixup(Config->Shaper);
        kbts__coverage *BaseCoverage = KBTS__POINTER_OFFSET(kbts__coverage, Adjust, kbts__ReadU16Unaligned(&Adjust->BaseCoverageOffset));
        kbts_un MarkClassCount = kbts__ReadU16Unaligned(&Adjust->MarkClassCount);
        kbts_s32 AdvanceSinceBaseX = 0;
        kbts_s32 AdvanceSinceBaseY = 0;
        kbts_u32 BaseClasses = Lookup.Type == 6 ? (1 << KBTS__GLYPH_CLASS_MARK) : (1 | (1 << KBTS__GLYPH_CLASS_BASE) | (1 << KBTS__GLYPH_CLASS_LIGATURE) | (1 << KBTS__GLYPH_CLASS_COMPONENT));
        kbts_glyph *BaseGlyph = 0;

        for(kbts_glyph *PrevGlyph = CurrentGlyph->Prev;
            kbts__GlyphIsValid(Storage, PrevGlyph);
            PrevGlyph = PrevGlyph->Prev)
        {
          if(CountMarkAdvances || (PrevGlyph->Classes.Class != KBTS__GLYPH_CLASS_MARK))
          {
            AdvanceSinceBaseX += PrevGlyph->AdvanceX;
            AdvanceSinceBaseY += PrevGlyph->AdvanceY;
          }

          if(!kbts__SkipGlyph(PrevGlyph, &Lookup, RegularSkipFlags, SkipUnicodeFlags))
          {
            if((1 << PrevGlyph->Classes.Class) & BaseClasses)
            {
              // :MultipleSubstSadness
              // There is some sadness when we have to look for bases here...
              // In multiple substitutions, we allow skipping covered glyphs if they are:
              // - Not the first in the multiple substitution
              // - Not preceded by a mark
              //
              // More details on the sadness can be found here:
              //   https://github.com/harfbuzz/harfbuzz/issues/740
              //   https://github.com/harfbuzz/harfbuzz/issues/1020
              //   https://github.com/harfbuzz/harfbuzz/issues/4124
              if((Lookup.Type == 4) &&
                 ((PrevGlyph->Flags & (KBTS_GLYPH_FLAG_FIRST_IN_MULTIPLE_SUBSTITUTION | KBTS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION)) == KBTS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION) && // Stop if we see the first of a multiple substitution.
                 (PrevGlyph->Prev->Classes.Class != KBTS__GLYPH_CLASS_MARK)) // Stop if we see any mark.
              {
                // Otherwise, we allow skipping uncovered glyphs.
                kbts_b32 ValidBase = 0;

                kbts__cover_glyph_result BaseCover = kbts__CoverGlyph(BaseCoverage, PrevGlyph->Id);
                ValidBase = BaseCover.Valid;

                if(ValidBase)
                {
                  BaseGlyph = PrevGlyph;
                  break;
                }
              }
              else
              {
                BaseGlyph = PrevGlyph;
                break;
              }
            }
            else if(Lookup.Type == 6)
            {
              // Unskipped non-marks block mark attachments.
              break;
            }
          }
        }

        if(BaseGlyph)
        {
          kbts_b32 Ok = (Lookup.Type == 4) || // This is a mark-to-base attachment
                        ((BaseGlyph->LigatureUid == CurrentGlyph->LigatureUid) && (BaseGlyph->LigatureComponentIndexPlusOne == CurrentGlyph->LigatureComponentIndexPlusOne)) || // This is a mark-to-mark attachment, and both marks belong to the same ligature component
                        ((BaseGlyph->Flags | CurrentGlyph->Flags) & KBTS_GLYPH_FLAG_LIGATURE); // This is a mark-to-mark attachment, and either mark was created by a ligature substitution
          if(Ok)
          {
            // @Speed: This is duplicating work in the :MultipleSubstSadness case.
            kbts__cover_glyph_result BaseCover = kbts__CoverGlyph(BaseCoverage, BaseGlyph->Id);
            kbts_un BaseIndex = BaseCover.Index;
            kbts_b32 ValidBase = BaseCover.Valid;

            if(ValidBase)
            {
              kbts__base_array *BaseArray = KBTS__POINTER_OFFSET(kbts__base_array, Adjust, kbts__ReadU16Unaligned(&Adjust->BaseArrayOffset));
              kbts_u16 *BaseAnchorOffsets = KBTS__POINTER_AFTER(kbts_u16, BaseArray) + BaseIndex * MarkClassCount;
              kbts__mark_info MarkInfo = kbts__GetMarkInfo(Adjust, kbts__ReadU16Unaligned(&Adjust->MarkArrayOffset), Cover.Index);

              kbts_u16 BaseAnchorOffset = kbts__ReadU16Unaligned(&BaseAnchorOffsets[kbts__ReadU16Unaligned(&MarkInfo.Record->Class)]);
              if(BaseAnchorOffset)
              {
                kbts__anchor *BaseAnchor = KBTS__POINTER_OFFSET(kbts__anchor, BaseArray, BaseAnchorOffset);
                kbts_s32 BaseAnchorX, BaseAnchorY;
                kbts__ResolveAnchorXy(Scratchpad, BaseAnchor, &BaseAnchorX, &BaseAnchorY);

                kbts_s32 MarkAnchorX, MarkAnchorY;
                kbts__ResolveAnchorXy(Scratchpad, MarkInfo.Anchor, &MarkAnchorX, &MarkAnchorY);

                /* From the Microsoft docs:
                     When a mark is combined with a given base, the mark placement is adjusted so that the mark anchor is
                   aligned with the base anchor for the applicable mark class. Placement of the base glyph and advances of
                   both glyphs are not affected.
                */

                kbts_s32 NewOffsetX = BaseGlyph->OffsetX - AdvanceSinceBaseX + (BaseAnchorX - MarkAnchorX);
                kbts_s32 NewOffsetY = BaseGlyph->OffsetY - AdvanceSinceBaseY + (BaseAnchorY - MarkAnchorY);

                kbts__AttachGlyph(Storage, BaseGlyph, CurrentGlyph, NewOffsetX, NewOffsetY);

                Result = 1;
              }
            }
          }
        }
      } break;

      case 5:
      {
        kbts__mark_to_ligature_attachment *Adjust = (kbts__mark_to_ligature_attachment *)Base;
        kbts_s32 AdvanceSinceBaseX = 0;
        kbts_s32 AdvanceSinceBaseY = 0;
        kbts_u32 BaseClasses = (1 | (1 << KBTS__GLYPH_CLASS_BASE) | (1 << KBTS__GLYPH_CLASS_LIGATURE) | (1 << KBTS__GLYPH_CLASS_COMPONENT));
        kbts_glyph *LigatureGlyph = 0;
        for(kbts_glyph *PrevGlyph = CurrentGlyph->Prev;
            kbts__GlyphIsValid(Storage, PrevGlyph);
            PrevGlyph = PrevGlyph->Prev)
        {
          AdvanceSinceBaseX += PrevGlyph->AdvanceX;
          AdvanceSinceBaseY += PrevGlyph->AdvanceY;

          if(!kbts__SkipGlyph(PrevGlyph, &Lookup, RegularSkipFlags, SkipUnicodeFlags) && ((1 << PrevGlyph->Classes.Class) & BaseClasses))
          {
            LigatureGlyph = PrevGlyph;

            break;
          }
        }

        if(LigatureGlyph)
        {
          kbts__ligature_array *LigatureArray = KBTS__POINTER_OFFSET(kbts__ligature_array, Adjust, kbts__ReadU16Unaligned(&Adjust->LigatureArrayOffset));

          kbts__cover_glyph_result LigatureCover = kbts__CoverGlyph(KBTS__POINTER_OFFSET(kbts__coverage, Adjust, kbts__ReadU16Unaligned(&Adjust->LigatureCoverageOffset)),
                                                                    LigatureGlyph->Id);

          kbts_un LigatureIndex = LigatureCover.Index;
          kbts_b32 ValidLigature = LigatureCover.Valid;

          if(ValidLigature)
          {
            kbts__ligature_attach *LigatureAttach = kbts__GetLigatureAttach(LigatureArray, LigatureIndex);
            kbts_un LigatureAttach_Count = kbts__ReadU16Unaligned(&LigatureAttach->Count);
            kbts__mark_info MarkInfo = kbts__GetMarkInfo(Adjust, kbts__ReadU16Unaligned(&Adjust->MarkArrayOffset), Cover.Index);
            kbts_un LigatureComponentIndexPlusOne = CurrentGlyph->LigatureComponentIndexPlusOne;

            if(CurrentGlyph->LigatureUid != LigatureGlyph->Uid)
            {
              // If the mark is not yet attached to the ligature, attach it now.
              // Apparently, in this case, the mark should be considered part of the _last_ component of the ligature.
              LigatureComponentIndexPlusOne = LigatureAttach_Count;
            }

            if(LigatureComponentIndexPlusOne <= LigatureAttach_Count)
            {
              kbts_un AnchorIndex = LigatureComponentIndexPlusOne;
              if(AnchorIndex)
              {
                AnchorIndex -= 1;
              }
              else
              {
                AnchorIndex = LigatureAttach_Count - 1;
              }

              kbts__anchor *LigatureAnchor = kbts__GetLigatureAttachAnchor(Adjust, LigatureAttach, kbts__ReadU16Unaligned(&MarkInfo.Record->Class), AnchorIndex);
              kbts_s32 LigatureAnchorX, LigatureAnchorY;
              kbts__ResolveAnchorXy(Scratchpad, LigatureAnchor, &LigatureAnchorX, &LigatureAnchorY);

              kbts_s32 MarkAnchorX, MarkAnchorY;
              kbts__ResolveAnchorXy(Scratchpad, MarkInfo.Anchor, &MarkAnchorX, &MarkAnchorY);

              kbts_s32 NewOffsetX = LigatureGlyph->OffsetX - AdvanceSinceBaseX + (LigatureAnchorX - MarkAnchorX);
              kbts_s32 NewOffsetY = LigatureGlyph->OffsetY - AdvanceSinceBaseY + (LigatureAnchorY - MarkAnchorY);

              kbts__AttachGlyph(Storage, LigatureGlyph, CurrentGlyph, NewOffsetX, NewOffsetY);

              CurrentGlyph->LigatureComponentIndexPlusOne = (kbts_u16)LigatureComponentIndexPlusOne;
              CurrentGlyph->LigatureUid = LigatureGlyph->Uid;
              // I'm not sure why, but Harfbuzz only clears this in mark-to-ligature substitutions, and not in mark-to-base or
              // mark-to-mark.
              CurrentGlyph->AdvanceX = 0;
              CurrentGlyph->AdvanceY = 0;

              for(kbts_glyph *MiddleGlyph = LigatureGlyph->Next;
                  MiddleGlyph != CurrentGlyph;
                  MiddleGlyph = MiddleGlyph->Next)
              {
                MiddleGlyph->Flags |= KBTS_GLYPH_FLAG_NO_BREAK;
              }

              Result = 1;
            }
          }
        }
      } break;

      case 7:
      case 8:
      {
        kbts__sequence_lookup_result SequenceLookup = kbts__DoSequenceLookup(Storage, &Lookup, Base, Cover, CurrentGlyph, SequenceSkipFlags, SkipUnicodeFlags);
        if(SequenceLookup.Matched)
        {
          // A matched context counts as applied, even if its nested lookups do nothing,
          // so that we do not try the remaining subtables of this lookup.
          Result = 1;

          if(Depth < KBTS_MAX_GPOS_LOOKUP_DEPTH)
          {
            kbts__gdef *Gdef = kbts__BlobTableDataType(Config->Font->Blob, KBTS_BLOB_TABLE_ID_GDEF, kbts__gdef);

            KBTS__FOR(RecordIndex, 0, SequenceLookup.RecordCount)
            {
              kbts__sequence_lookup_record *Record = &SequenceLookup.Records[RecordIndex];
              kbts_un Record_LookupListIndex = kbts__ReadU16Unaligned(&Record->LookupListIndex);
              kbts_un Record_SequenceIndex = kbts__ReadU16Unaligned(&Record->SequenceIndex);
              kbts__lookup *PackedRecordLookup = kbts__GetLookup(LookupList, Record_LookupListIndex);

              if(PackedRecordLookup)
              {
                kbts__unpacked_lookup RecordLookup = kbts__UnpackLookup(Gdef, PackedRecordLookup);

                kbts_glyph *NestedCurrentGlyph = CurrentGlyph;
                kbts_un NestedCurrentGlyphIndex = 0;
                { // Figure out where in the input sequence we need to apply the lookup.
                  kbts_un SequenceIndex = 0;
                  for(kbts_glyph *Glyph = CurrentGlyph;
                      kbts__GlyphIsValid(Storage, Glyph);
                      Glyph = Glyph->Next)
                  {
                    if(!kbts__SkipGlyph(Glyph, &Lookup, SequenceSkipFlags, SkipUnicodeFlags))
                    {
                      if(SequenceIndex == Record_SequenceIndex)
                      {
                        NestedCurrentGlyph = Glyph;

                        break;
                      }

                      SequenceIndex += 1;
                    }

                    NestedCurrentGlyphIndex += 1;
                  }
                }

                KBTS__FOR(NestedSubtableIndex, 0, RecordLookup.SubtableCount)
                {
                  kbts_u16 *NestedBase = KBTS__POINTER_OFFSET(kbts_u16, PackedRecordLookup, kbts__ReadU16Unaligned(&RecordLookup.SubtableOffsets[NestedSubtableIndex]));

                  // Like any lookup, the nested lookup stops at the first subtable that applies.
                  if(kbts__DoSingleAdjustment(Scratchpad, Config, Storage, LookupList,
                                              Record_LookupListIndex, NestedSubtableIndex, RecordLookup, NestedBase,
                                              NestedCurrentGlyph, StartIndex + NestedCurrentGlyphIndex, RequestedSkipFlags, Depth + 1))
                  {
                    break;
                  }
                }
              }
            }
          }

          OnePastLastGlyphIndex = StartIndex + SequenceLookup.InputSequenceCountIncludingSkippedGlyphs;
          OnePastLastGlyph = SequenceLookup.OnePastLastGlyphMatched;
        }
      } break;
      }

      kbts__SetLookupOnePastLastGlyph(Scratchpad, OnePastLastGlyphIndex + OnePastLastGlyphOffset, OnePastLastGlyph);
    }
  }

  KBTS_INSTRUMENT_FUNCTION_END;
  return Result;
}

}}//qor::textshaping