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

// doc: docs/src/qor/essentials/text/shaping/engine/gsub_substitution.md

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
#include "../engine/glyph_storage.h"
#include "../engine/bucketed_glyphs.h"
#include "../engine/glyph_storage_ops.h"
#include "../engine/sequence_lookup.h"
#include "../engine/gpos_adjust.h"
#include "../engine/gsub_substitution.h"

namespace qor{ namespace textshaping{

void kbts__BeginLookupApplication(kbts_shape_scratchpad *Scratchpad, kbts_glyph *Glyph)
{
  Scratchpad->LookupOnePastLastGlyph = Glyph->Next;
  Scratchpad->LookupOnePastLastGlyphIndex = 0;
}
kbts_glyph *kbts__EndLookupApplication(kbts_shape_scratchpad *Scratchpad)
{
  kbts_glyph *Result = Scratchpad->LookupOnePastLastGlyph;
  return Result;
}

kbts_un kbts__CurrentBakedFeatureStageIndex(kbts_shape_scratchpad *Scratchpad)
{
  kbts_un Result = Scratchpad->FeatureStagesRead - 1;
  return Result;
}

kbts_u16 kbts__NextGlyphUid(kbts_shape_scratchpad *Scratchpad)
{
  kbts_u16 Result = (kbts_u16)++Scratchpad->NextGlyphUid;
  return Result;
}

kbts__substitution_result_flags kbts__DoSubstitution(kbts_shape_scratchpad *Scratchpad, kbts_shape_config *Config, kbts_glyph_storage *Storage,
                                                     kbts__lookup_list *LookupList, kbts_un SequentialLookupIndex, kbts_u16 FeatureValue,
                                                     kbts__gsub_frame *Frames, kbts_un *FrameCount_,
                                                     int CheckOnly, kbts__skip_flags RequestedSkipFlags, kbts_u32 GeneratedGlyphFlags)
{
  kbts__substitution_result_flags Result = 0;
  kbts_font *Font = Config->Font;
  enum {SkipUnicodeFlags = KBTS_UNICODE_FLAG_DEFAULT_IGNORABLE};
  kbts__skip_flags RegularSkipFlags = KBTS__SKIP_FLAGS_GSUB_REGULAR(RequestedSkipFlags);
  kbts__skip_flags SequenceSkipFlags = KBTS__SKIP_FLAGS_GSUB_SEQUENCE(RequestedSkipFlags);
  GeneratedGlyphFlags |= KBTS_GLYPH_FLAG_GENERATED_BY_GSUB;

  kbts_un FrameCount = *FrameCount_;
  kbts__gsub_frame *Frame = &Frames[FrameCount - 1];

  kbts__lookup *PackedLookup = kbts__GetLookup(LookupList, Frame->LookupIndex);
  if(PackedLookup)
  {
    kbts__unpacked_lookup Lookup = kbts__UnpackLookup(kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_GDEF, kbts__gdef), PackedLookup);
    kbts_u16 BaseLookupType = Lookup.Type;

    kbts_glyph *CurrentGlyph = Frame->InputGlyph;

    while(Frame->SubtableIndex < Lookup.SubtableCount)
    {
      kbts_u16 *Subtable = KBTS__POINTER_OFFSET(kbts_u16, PackedLookup, kbts__ReadU16Unaligned(&Lookup.SubtableOffsets[Frame->SubtableIndex]));
      // In a type-7 lookup, each subtable can specify a different lookup type.
      // We still want to pass kbts__unpacked_lookup around as a useful bag of arguments, though.
      // So, we restore the original lookup's type here before resolving each subtable.
      Lookup.Type = BaseLookupType;

      while(Lookup.Type == 7)
      {
        kbts__extension *Extension = (kbts__extension *)Subtable;
        Lookup.Type = kbts__ReadU16Unaligned(&Extension->LookupType);
        Subtable = KBTS__POINTER_OFFSET(kbts_u16, Extension, kbts__ReadU32Unaligned(&Extension->Offset));
      }

      if(kbts__GlyphIncludedInLookupSubtable(Scratchpad, KBTS_SHAPING_TABLE_GSUB, Frame->LookupIndex, Frame->SubtableIndex, CurrentGlyph))
      {
        kbts__cover_glyph_result Cover = KBTS__ZERO;
        Cover.Valid = kbts__GlyphPassesLookupFilter(CurrentGlyph, &Lookup);
        if(Cover.Valid &&
           kbts__GsubLookupBeginsWithCoverage(Lookup.Type, kbts__ReadU16Unaligned(&Subtable[0])))
        {
          kbts__coverage *Coverage = KBTS__POINTER_OFFSET(kbts__coverage, Subtable, kbts__ReadU16Unaligned(&Subtable[1]));
          Cover = kbts__CoverGlyph(Coverage, CurrentGlyph->Id);
        }

        if(Cover.Valid)
        {
          kbts_un OnePastLastGlyphOffset = 1;
          kbts_glyph *OnePastLastGlyph = CurrentGlyph->Next;

          if((Lookup.Type == 5) || (Lookup.Type == 6))
          {
            kbts__sequence_lookup_result SequenceLookup = kbts__DoSequenceLookup(Storage, &Lookup, Subtable, Cover, CurrentGlyph, SequenceSkipFlags, SkipUnicodeFlags);

            if(SequenceLookup.Matched)
            {
              Frame->Records = SequenceLookup.Records;
              Frame->RecordCount = (kbts_u16)SequenceLookup.RecordCount;
              Frame->RecordIndex = 0;

              Frame->SubtableIndex = 0xFFFE;

              OnePastLastGlyphOffset = SequenceLookup.InputSequenceCountIncludingSkippedGlyphs;
              OnePastLastGlyph = SequenceLookup.OnePastLastGlyphMatched;
            }
          }
          else
          {
            // Do single substitution.

            switch(Lookup.Type)
            {
            case 1:
            {
              Result |= KBTS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION;

              if(!CheckOnly)
              {
                kbts__single_substitution *Subst = (kbts__single_substitution *)Subtable;

                kbts_u16 NewId = 0;
                kbts_u16 Subst_Format = kbts__ReadU16Unaligned(&Subst->Format);

                if(Subst_Format == 1)
                {
                  // From the Microsoft docs:
                  // "Addition of deltaGlyphID is modulo 65536."
                  NewId = (CurrentGlyph->Id + (kbts_u32)kbts__ReadS16Unaligned(&Subst->DeltaOrCount.DeltaGlyphId)) & 0xFFFF;
                }
                else if(Subst_Format == 2)
                {
                  kbts_u16 *SubstituteGlyphIds = KBTS__POINTER_AFTER(kbts_u16, Subst);
                  NewId = kbts__ReadU16Unaligned(&SubstituteGlyphIds[Cover.Index]);
                }

                kbts__GsubMutate(Scratchpad, Font, CurrentGlyph, SequentialLookupIndex, NewId, GeneratedGlyphFlags);
              }
            } break;

            case 2:
            {
              kbts__multiple_substitution *Subst = (kbts__multiple_substitution *)Subtable;
              kbts__sequence *Sequence = kbts__GetSequence(Subst, Cover.Index);
              kbts_un Sequence_GlyphCount = kbts__ReadU16Unaligned(&Sequence->GlyphCount);
              Result |= KBTS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION;

              if(!CheckOnly)
              {
                kbts_u16 *SubstGlyphIds = KBTS__POINTER_AFTER(kbts_u16, Sequence);
                kbts_un GrowCount = Sequence_GlyphCount - 1;

                if(Sequence_GlyphCount)
                {
                  kbts_glyph OriginalGlyph = *CurrentGlyph;
                  kbts_glyph *LastInsert = CurrentGlyph;

                  kbts_un RunningSortKey = CurrentGlyph->SortKey;
                  kbts_un SortKeyInterval = CurrentGlyph->SortKeyInterval / Sequence_GlyphCount;
                  KBTS__FOR(SubstGlyphIndex, 0, Sequence_GlyphCount)
                  {
                    kbts_u32 NewGlyphFlags = GeneratedGlyphFlags | KBTS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION;
                    kbts_u16 NewGlyphId = kbts__ReadU16Unaligned(&SubstGlyphIds[SubstGlyphIndex]);

                    kbts_glyph *NewGlyph = CurrentGlyph;
                    if(SubstGlyphIndex)
                    {
                      NewGlyph = kbts__InsertGlyphAfter(Storage, LastInsert, &OriginalGlyph);

                      if(!NewGlyph)
                      {
                        Scratchpad->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
                        return Result;
                      }

                      NewGlyph->Uid = kbts__NextGlyphUid(Scratchpad);
                    }
                    else
                    {
                      NewGlyphFlags |= KBTS_GLYPH_FLAG_FIRST_IN_MULTIPLE_SUBSTITUTION;
                    }

                    NewGlyph->SortKey = (kbts_u32)RunningSortKey;
                    NewGlyph->SortKeyInterval = (kbts_u32)SortKeyInterval;

                    kbts__GsubMutate(Scratchpad, Font, NewGlyph, SequentialLookupIndex, NewGlyphId, GeneratedGlyphFlags | NewGlyphFlags);

                    LastInsert = NewGlyph;
                    RunningSortKey += SortKeyInterval;
                  }

                  OnePastLastGlyph = LastInsert->Next;
                  Scratchpad->ApproximateOutputGlyphCount += (kbts_u32)GrowCount;
                }
                else
                {
                  kbts__FreeGlyph(Scratchpad, Storage, CurrentGlyph);
                }

                OnePastLastGlyphOffset = 1 + GrowCount;

                // Shift other frames' input cursors.
                KBTS__FOR(FrameIndex, 0, FrameCount - 1)
                {
                  kbts__gsub_frame *OtherFrame = &Frames[FrameIndex];

                  if(OtherFrame->StartIndex > Frame->StartIndex)
                  {
                    OtherFrame->StartIndex = (kbts_u16)(OtherFrame->StartIndex + GrowCount);
                  }
                }
              }
              else if(Sequence_GlyphCount > 1)
              {
                Result |= KBTS__SUBSTITUTION_RESULT_FLAG_TRIED_TO_INSERT_WHILE_CHECK_ONLY;
              }
            } break;

            case 3:
            {
              Result |= KBTS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION;

              if(!CheckOnly)
              {
                kbts__alternate_substitution *Subst = (kbts__alternate_substitution *)Subtable;
                kbts__alternate_set *Set = kbts__GetAlternateSet(Subst, Cover.Index);
                kbts_u16 *AltGlyphIds = KBTS__POINTER_AFTER(kbts_u16, Set);

                kbts_un AlternateIndex = FeatureValue - 1;
                if(AlternateIndex >= kbts__ReadU16Unaligned(&Set->GlyphCount))
                {
                  AlternateIndex = 0;
                }

                kbts_u16 NewId = kbts__ReadU16Unaligned(&AltGlyphIds[AlternateIndex]);
                kbts__GsubMutate(Scratchpad, Font, CurrentGlyph, SequentialLookupIndex, NewId, GeneratedGlyphFlags);
              }
            } break;

            case 4:
            {
              KBTS_INSTRUMENT_BLOCK_BEGIN(GSUB_Ligature);

              kbts__ligature_substitution *Subst = (kbts__ligature_substitution *)Subtable;
              kbts__ligature_set *Set = kbts__GetLigatureSet(Subst, Cover.Index);
              kbts_un Set_Count = kbts__ReadU16Unaligned(&Set->Count);

              KBTS__FOR(LigatureIndex, 0, Set_Count)
              {
                kbts__ligature *Ligature = kbts__GetLigature(Set, LigatureIndex);
                kbts_u16 *ComponentIds = KBTS__POINTER_AFTER(kbts_u16, Ligature);
                kbts_un ComponentCount = kbts__ReadU16Unaligned(&Ligature->ComponentCount);

                kbts_un MatchingGlyphCount = 1;

                {
                  kbts_glyph *LigatureGlyphCursor = CurrentGlyph->Next;
                  while(kbts__GlyphIsValid(Storage, LigatureGlyphCursor) &&
                        (MatchingGlyphCount < ComponentCount))
                  {
                    // A ligature may contain an explicit ZWJ, which SkipGlyph() would probably skip.
                    // The expected behavior in that case is to assume the font designer knows what they are doing
                    // and match the ZWJ.
                    if(LigatureGlyphCursor->Id == kbts__ReadU16Unaligned(&ComponentIds[MatchingGlyphCount - 1]))
                    {
                      MatchingGlyphCount += 1;
                    }
                    else if(!kbts__SkipGlyph(LigatureGlyphCursor, &Lookup, RegularSkipFlags, SkipUnicodeFlags))
                    {
                      break;
                    }

                    LigatureGlyphCursor = LigatureGlyphCursor->Next;
                  }
                }

                if(MatchingGlyphCount == ComponentCount)
                {
                  Result |= KBTS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION;

                  if(!CheckOnly)
                  {
                    kbts_u32 LigatureUid = kbts__NextGlyphUid(Scratchpad);

                    { // For glyphs that aren't part of the ligature, store which component it is attached to.
                      // For glyphs that _are_, eat them.
                      kbts_un LigatureGlyphCount = 1;
                      kbts_un GrowCount = 0;

                      // Consider this example:
                      // ABCD -> DB (A and C form a ligature)
                      // DB -> DEB (E is inserted in whatever way)
                      // DEB -> FB (D and E form a ligature)
                      // In that case, 'B' was supposed to be attached to D, but D does not exist anymore.
                      // To handle this case, we go through the ligature, counting the total flattened components
                      // and the ligature info of the last glyph that is part of the ligature.
                      // Then, all trailing marks get are re-attached to the new ligature, and their component indices
                      // are adjusted to take into account the new (flattened) component count.
                      // (I say 'flattened' here because a previous ligature glyph counts as multiple components.)
                      kbts_un PreviousLigatureUid = CurrentGlyph->LigatureUid;
                      kbts_un PreviousComponentCount = CurrentGlyph->LigatureComponentCount;
                      if(!PreviousComponentCount)
                      {
                        PreviousComponentCount = 1;
                      }
                      kbts_un RunningComponentCount = PreviousComponentCount;

                      kbts_glyph *LigatureGlyphCursor = CurrentGlyph->Next;
                      while(kbts__GlyphIsValid(Storage, LigatureGlyphCursor) && (LigatureGlyphCount < ComponentCount))
                      {
                        kbts_glyph *Next = LigatureGlyphCursor->Next;

                        if(LigatureGlyphCursor->Id == kbts__ReadU16Unaligned(&ComponentIds[LigatureGlyphCount - 1]))
                        {
                          PreviousLigatureUid = LigatureGlyphCursor->LigatureUid;
                          PreviousComponentCount = LigatureGlyphCursor->LigatureComponentCount;
                          if(!PreviousComponentCount)
                          {
                            PreviousComponentCount = 1;
                          }
                          RunningComponentCount += PreviousComponentCount;

                          LigatureGlyphCount += 1;

                          // Eat!
                          kbts__FreeGlyph(Scratchpad, Storage, LigatureGlyphCursor);
                          GrowCount -= 1;
                        }
                        else if(kbts__SkipGlyph(LigatureGlyphCursor, &Lookup, RegularSkipFlags, SkipUnicodeFlags))
                        {
                          LigatureGlyphCursor->LigatureComponentIndexPlusOne = (kbts_u16)LigatureGlyphCount;
                          LigatureGlyphCursor->LigatureUid = (kbts_u16)LigatureUid;
                          LigatureGlyphCursor->LigatureComponentCount = (kbts_u16)ComponentCount;
                        }
                        else
                        {
                          break;
                        }

                        LigatureGlyphCursor = Next;
                      }

                      OnePastLastGlyph = CurrentGlyph->Next;

                      // Re-attach trailing marks that were part of a component ligature to the new ligature.
                      if(PreviousLigatureUid)
                      {
                        kbts_un DeltaComponentCount = RunningComponentCount - PreviousComponentCount;

                        while(kbts__GlyphIsValid(Storage, LigatureGlyphCursor))
                        {
                          kbts_un PreviousComponentIndexPlusOne = LigatureGlyphCursor->LigatureComponentIndexPlusOne;

                          if((LigatureGlyphCursor->Classes.Class == KBTS__GLYPH_CLASS_MARK) &&
                             (LigatureGlyphCursor->LigatureUid == PreviousLigatureUid) &&
                             PreviousComponentIndexPlusOne)
                          {
                            if(PreviousComponentIndexPlusOne > PreviousComponentCount)
                            {
                              PreviousComponentIndexPlusOne = PreviousComponentCount;
                            }

                            kbts_un NewComponentIndexPlusOne = PreviousComponentIndexPlusOne + DeltaComponentCount;

                            LigatureGlyphCursor->LigatureUid = (kbts_u16)LigatureUid;
                            LigatureGlyphCursor->LigatureComponentIndexPlusOne = (kbts_u16)NewComponentIndexPlusOne;
                          }
                          else
                          {
                            break;
                          }

                          LigatureGlyphCursor = LigatureGlyphCursor->Next;
                        }
                      }

                      // Update frame input cursors.
                      KBTS__FOR(FrameIndex, 0, FrameCount - 1)
                      {
                        kbts__gsub_frame *OtherFrame = &Frames[FrameIndex];

                        if(OtherFrame->StartIndex >= Frame->StartIndex)
                        {
                          OtherFrame->StartIndex += (kbts_u16)GrowCount;
                        }
                      }

                      Scratchpad->ApproximateOutputGlyphCount += (kbts_u32)GrowCount;
                    }

                    // Currently, we only take the main glyph's config into account while making the ligature's config.
                    // Maybe we should merge all of the components' configs into one instead?
                    kbts__GsubMutate(Scratchpad, Font, CurrentGlyph, SequentialLookupIndex, kbts__ReadU16Unaligned(&Ligature->Glyph), GeneratedGlyphFlags | KBTS_GLYPH_FLAG_LIGATURE);
                    CurrentGlyph->Uid = (kbts_u16)LigatureUid;
                    CurrentGlyph->LigatureUid = (kbts_u16)LigatureUid;
                    CurrentGlyph->LigatureComponentCount = (kbts_u16)ComponentCount;

                    // Harfbuzz does this, because Uniscribe does this, and so we do the same. Sigh.
                    CurrentGlyph->Flags &= ~KBTS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION;
                  }

                  break;
                }
              }

              KBTS_INSTRUMENT_BLOCK_END(GSUB_Ligature);
            } break;

            case 8:
            {
              kbts__reverse_chain_substitution *Subst = (kbts__reverse_chain_substitution *)Subtable;
              kbts__unpacked_reverse_chain_substitution Unpacked = kbts__UnpackReverseChainSubstitution(Subst, 0);

              // :BoundsChecking
              if(Cover.Index < Unpacked.GlyphCount)
              {
                // Should we use regular or sequence skip flags here?
                kbts__sequence_match BacktrackMatch = kbts__MatchCoverageSequence(Storage, &Lookup, RegularSkipFlags, SkipUnicodeFlags, Subst, Unpacked.BacktrackCoverageOffsets, Unpacked.BacktrackCount,
                                                                                  CurrentGlyph->Prev, 1);
                kbts__sequence_match LookaheadMatch = kbts__MatchCoverageSequence(Storage, &Lookup, RegularSkipFlags, SkipUnicodeFlags, Subst, Unpacked.LookaheadCoverageOffsets, Unpacked.LookaheadCount,
                                                                                  CurrentGlyph->Next, 0);
                if((BacktrackMatch.MatchCount == Unpacked.BacktrackCount) &&
                   (LookaheadMatch.MatchCount == Unpacked.LookaheadCount))
                {
                  Result |= KBTS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION;
                  kbts__GsubMutate(Scratchpad, Font, CurrentGlyph, SequentialLookupIndex, kbts__ReadU16Unaligned(&Unpacked.SubstituteGlyphIds[Cover.Index]), GeneratedGlyphFlags);
                }
              }
            } break;
            }

            if(Result & KBTS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION)
            {
              Frame->SubtableIndex = 0xFFFE;

              // From the Microsoft docs:
              // To move to the "next" glyph, the client skips all the glyphs that participated in the lookup operation:
              // glyphs that were substituted/positioned as well as any other glyphs in the matched input sequence.
            }
          }

          kbts__SetLookupOnePastLastGlyph(Scratchpad, Frame->StartIndex + OnePastLastGlyphOffset, OnePastLastGlyph);
        }
      }

      Frame->SubtableIndex += 1;
    }

    if(Frame->RecordIndex < Frame->RecordCount)
    {
      kbts__sequence_lookup_record *SequenceRecord = &Frame->Records[Frame->RecordIndex++];

      if(FrameCount < KBTS_LOOKUP_STACK_SIZE)
      {
        kbts__gsub_frame NewFrame = KBTS__ZERO;
        NewFrame.LookupIndex = kbts__ReadU16Unaligned(&SequenceRecord->LookupListIndex);
        NewFrame.StartIndex = Frame->StartIndex;
        NewFrame.InputGlyph = Frame->InputGlyph;

        kbts_un SequenceRecord_SequenceIndex = kbts__ReadU16Unaligned(&SequenceRecord->SequenceIndex);

        if(SequenceRecord_SequenceIndex)
        {
          // @Speed: Re-scan the sequence to find where we are in the _filtered_ sequence.
          kbts_un SequenceInputIndex = 0;
          for(kbts_glyph *FilterGlyph = Frame->InputGlyph->Next;
              kbts__GlyphIsValid(Storage, FilterGlyph);
              FilterGlyph = FilterGlyph->Next)
          {
            // @Incomplete: SequenceSkipFlags? 0?
            // What do we use here?
            if(!kbts__SkipGlyph(FilterGlyph, &Lookup, 0, SkipUnicodeFlags))
            {
              SequenceInputIndex += 1;

              if(SequenceInputIndex == SequenceRecord_SequenceIndex)
              {
                NewFrame.InputGlyph = FilterGlyph;

                break;
              }
            }

            NewFrame.StartIndex += 1;
          }
        }

        Frames[FrameCount++] = NewFrame;
      }
    }
  }

  // Only actually pop the frame if we haven't pushed anything else in the meantime.
  if(Frame == &Frames[FrameCount - 1])
  {
    FrameCount -= 1;
  }

  *FrameCount_ = FrameCount;

  return Result;
}

}}//qor::textshaping