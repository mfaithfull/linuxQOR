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

// doc: docs/src/qor/essentials/text/shaping/font/ttf_byteswap_subtables.md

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
#include "../font/ttf_byteswap_subtables.h"

namespace qor{ namespace textshaping{

#ifdef KBTS_DUMP
void kbts__DumpCoverage(kbts__coverage *Coverage)
{
  KBTS_DUMPF("[");
  kbts_u16 Coverage_Format = kbts__ReadU16Unaligned(&Coverage->Format);

  if(Coverage_Format == 1)
  {
    kbts_u16 *GlyphIds = KBTS__POINTER_AFTER(kbts_u16, Coverage);
    kbts_un Coverage_Count = kbts__ReadU16Unaligned(&Coverage->Count);
    KBTS__FOR(GlyphIndex, 0, Coverage_Count)
    {
      KBTS_DUMPF("%x,", kbts__ReadU16Unaligned(&GlyphIds[GlyphIndex]));
    }
  }
  else if(Coverage_Format == 2)
  {
    kbts__range_record *Ranges = KBTS__POINTER_AFTER(kbts__range_record, Coverage);
    kbts_un Coverage_Count = kbts__ReadU16Unaligned(&Coverage->Count);
    KBTS__FOR(RangeIndex, 0, Coverage_Count)
    {
      kbts__range_record *Range = &Ranges[RangeIndex];
      KBTS_DUMPF("%x..%x @ %u,", kbts__ReadU16Unaligned(&Range->StartGlyphId), kbts__ReadU16Unaligned(&Range->EndGlyphId), kbts__ReadU16Unaligned(&Range->StartCoverageIndex));
    }
  }
  KBTS_DUMPF("]");
}
#endif

void kbts__ByteSwapChainedSequenceContextSubtable(kbts__byteswap_context *Context, kbts_u16 *Base)
{
  kbts_u16 Format = kbts__ReadU16Unaligned(Base);

  if(Format == 1)
  {
    kbts__chained_sequence_context_1 *Subst = (kbts__chained_sequence_context_1 *)Base;
    kbts_un Subst_ChainedSequenceRuleSetCount;

    if(kbts__ByteSwap16InPlaceContext(Context, &Subst->ChainedSequenceRuleSetCount, &Subst_ChainedSequenceRuleSetCount) &&
       kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Subst), Subst_ChainedSequenceRuleSetCount))
    {
      KBTS__FOR(SetIndex, 0, Subst_ChainedSequenceRuleSetCount)
      {
        kbts__ByteSwapChainedSequenceRuleSet(Context, kbts__GetChainedSequenceRuleSet(Subst, SetIndex));
      }
    }
  }
  else if(Format == 2)
  {
    kbts__chained_sequence_context_2 *Subst = (kbts__chained_sequence_context_2 *)Base;
    if(kbts__ByteSwapArray16Context(Context, &Subst->BacktrackClassDefOffset, 4))
    {
      kbts_un Subst_ChainedClassSequenceRuleSetCount = kbts__ReadU16Unaligned(&Subst->ChainedClassSequenceRuleSetCount);
      if(kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Subst), Subst_ChainedClassSequenceRuleSetCount))
      {
        kbts_u16 *BacktrackClassDefinition = KBTS__POINTER_OFFSET(kbts_u16, Subst, kbts__ReadU16Unaligned(&Subst->BacktrackClassDefOffset));
        kbts__ByteSwapClassDefinition(Context, BacktrackClassDefinition);

        kbts_u16 *InputClassDefinition = KBTS__POINTER_OFFSET(kbts_u16, Subst, kbts__ReadU16Unaligned(&Subst->InputClassDefOffset));
        kbts__ByteSwapClassDefinition(Context, InputClassDefinition);

        kbts_u16 *LookaheadClassDefinition = KBTS__POINTER_OFFSET(kbts_u16, Subst, kbts__ReadU16Unaligned(&Subst->LookaheadClassDefOffset));
        kbts__ByteSwapClassDefinition(Context, LookaheadClassDefinition);

        if(!Context->ErrorInCurrentBounds)
        {
          #ifdef KBTS_DUMP
          KBTS_DUMPF("Backtrack classes:\n");
          // kbts__DumpClassDefinition(BacktrackClassDefinition);
          KBTS_DUMPF("Input classes:\n");
          // kbts__DumpClassDefinition(InputClassDefinition);
          KBTS_DUMPF("Lookahead classes:\n");
          // kbts__DumpClassDefinition(LookaheadClassDefinition);
          #endif

          KBTS__FOR(SetIndex, 0, Subst_ChainedClassSequenceRuleSetCount)
          {
            kbts__chained_sequence_rule_set *Set = kbts__GetChainedClassSequenceRuleSet(Subst, SetIndex);
            kbts__ByteSwapChainedSequenceRuleSet(Context, Set);

            #ifdef KBTS_DUMP
            if(!Context->ErrorInCurrentBounds && Set)
            {
              kbts_un Set_Count = kbts__ReadU16Unaligned(&Set->Count);

              KBTS__FOR(RuleIndex, 0, Set_Count)
              {
                kbts__chained_sequence_rule *Rule = kbts__GetChainedClassSequenceRule(Set, RuleIndex);
                kbts__unpacked_chained_sequence_rule Unpacked = kbts__UnpackChainedSequenceRule(Rule, 0);

                KBTS_DUMPF("Backtrack: [");
                KBTS__FOR(BacktrackIndex, 0, Unpacked.BacktrackCount)
                {
                  if(BacktrackIndex) KBTS_DUMPF(", ");
                  KBTS_DUMPF("%u", kbts__ReadU16Unaligned(&Unpacked.Backtrack[BacktrackIndex]));
                }
                KBTS_DUMPF("]\n"
                           "Input: [");
                KBTS__FOR(InputIndex, 1, Unpacked.InputCount)
                {
                  if(InputIndex) KBTS_DUMPF(", ");
                  KBTS_DUMPF("%u", kbts__ReadU16Unaligned(&Unpacked.Input[InputIndex - 1]));
                }
                KBTS_DUMPF("]\n"
                           "Lookahead: [");
                KBTS__FOR(LookaheadIndex, 0, Unpacked.LookaheadCount)
                {
                  if(LookaheadIndex) KBTS_DUMPF(", ");
                  KBTS_DUMPF("%u", kbts__ReadU16Unaligned(&Unpacked.Lookahead[LookaheadIndex]));
                }
                KBTS_DUMPF("]\n"
                           "Records: [");
                KBTS__FOR(RecordIndex, 0, Unpacked.RecordCount)
                {
                  kbts__sequence_lookup_record *Record = &Unpacked.Records[RecordIndex];
                  if(RecordIndex) KBTS_DUMPF(", ");
                  KBTS_DUMPF("%u@%u", kbts__ReadU16Unaligned(&Record->LookupListIndex), kbts__ReadU16Unaligned(&Record->SequenceIndex));
                }
                KBTS_DUMPF("]\n");
              }
            }
            #endif
          }
        }
      }
    }
  }
  else if(Format == 3)
  {
    kbts__chained_sequence_context_3 *Subst = (kbts__chained_sequence_context_3 *)Base;
    kbts__unpacked_chained_sequence_context_3 Unpacked = kbts__UnpackChainedSequenceContext3(Subst, 1);

    kbts_un U16Count = Unpacked.BacktrackCount + Unpacked.InputCount + Unpacked.LookaheadCount + Unpacked.RecordCount * 2 + 4;
    if(kbts__ByteSwapArray16Context(Context, &Subst->BacktrackGlyphCount, U16Count))
    {
      KBTS__FOR(BacktrackCoverageIndex, 0, Unpacked.BacktrackCount)
      {
        kbts__coverage *Coverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&Unpacked.BacktrackCoverageOffsets[BacktrackCoverageIndex]));

        kbts__ByteSwapCoverage(Context, Coverage);
      }

      KBTS__FOR(InputCoverageIndex, 0, Unpacked.InputCount)
      {
        kbts__coverage *Coverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&Unpacked.InputCoverageOffsets[InputCoverageIndex]));

        kbts__ByteSwapCoverage(Context, Coverage);
      }

      KBTS__FOR(LookaheadCoverageIndex, 0, Unpacked.LookaheadCount)
      {
        kbts__coverage *Coverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&Unpacked.LookaheadCoverageOffsets[LookaheadCoverageIndex]));

        kbts__ByteSwapCoverage(Context, Coverage);
      }

  #  ifdef KBTS_DUMP
      KBTS_DUMPF("      Backtrack: ");
      KBTS__FOR(BacktrackCoverageIndex, 0, Unpacked.BacktrackCount)
      {
        kbts__DumpCoverage(KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&Unpacked.BacktrackCoverageOffsets[BacktrackCoverageIndex])));
      }
      KBTS_DUMPF("\n      Input: ");
      KBTS__FOR(InputCoverageIndex, 0, Unpacked.InputCount)
      {
        kbts__DumpCoverage(KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&Unpacked.InputCoverageOffsets[InputCoverageIndex])));
      }
      KBTS_DUMPF("\n      Lookahead: ");
      KBTS__FOR(LookaheadCoverageIndex, 0, Unpacked.LookaheadCount)
      {
        kbts__DumpCoverage(KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&Unpacked.LookaheadCoverageOffsets[LookaheadCoverageIndex])));
      }
      KBTS_DUMPF("\n      Lookups: [");
      KBTS__FOR(RecordIndex, 0, Unpacked.RecordCount)
      {
        kbts__sequence_lookup_record *Record = &Unpacked.Records[RecordIndex];

        KBTS_DUMPF("%u@%u,", kbts__ReadU16Unaligned(&Record->LookupListIndex), kbts__ReadU16Unaligned(&Record->SequenceIndex));
      }
      KBTS_DUMPF("]\n");
  #  endif
    }
  }
}

void kbts__ByteSwapGsubLookupSubtable(kbts__byteswap_context *Context, kbts_un LookupType, kbts_u16 *Base)
{
  if(!kbts__AddressIsMarked(Context, Base))
  {
    while(LookupType == 7)
    {
      kbts__extension *Subst = (kbts__extension *)Base;
      kbts__ByteSwap16InPlaceContext(Context, &Subst->Format, 0);

      kbts_un Subst_LookupType;
      kbts_un Subst_Offset;
      if(kbts__ByteSwap16InPlaceContext(Context, &Subst->LookupType, &Subst_LookupType) &&
         kbts__ByteSwap32InPlaceContext(Context, &Subst->Offset, &Subst_Offset))
      {
        KBTS_DUMPF("    Type 7.1\n"
                   "    Offset %zu\n"
                   "    -> %zu\n",
                   (char *)Base - Context->FileBase, (char *)Subst + Subst_Offset - Context->FileBase);

        Base = KBTS__POINTER_OFFSET(kbts_u16, Subst, Subst_Offset);
        LookupType = Subst_LookupType;
      }
    }

    kbts_un LookupFormat;
    if(!Context->ErrorInCurrentBounds &&
       kbts__ByteSwap16InPlaceContext(Context, Base, &LookupFormat))
    {
      KBTS_DUMPF("    Type %llu.%llu\n"
                 "    Offset %zu\n",
                 LookupType, LookupFormat, (char *)Base - Context->FileBase);

      kbts_un LookupCoverageOffset;
      if(kbts__GsubLookupBeginsWithCoverage((kbts_u16)LookupType, (kbts_u16)LookupFormat) &&
         kbts__ByteSwap16InPlaceContext(Context, &Base[1], &LookupCoverageOffset))
      {
        kbts__coverage *Coverage = KBTS__POINTER_OFFSET(kbts__coverage, Base, LookupCoverageOffset);

        kbts__ByteSwapCoverage(Context, Coverage);

  #  ifdef KBTS_DUMP
        if(!Context->ErrorInCurrentBounds)
        {
          kbts_u16 Coverage_Format = kbts__ReadU16Unaligned(&Coverage->Format);
          kbts_un Coverage_Count = kbts__ReadU16Unaligned(&Coverage->Count);

          KBTS_DUMPF("    Coverage %u\n", Coverage_Format);
          if(Coverage_Format == 1)
          {
            kbts_u16 *GlyphIds = KBTS__POINTER_AFTER(kbts_u16, Coverage);
            KBTS__FOR(GlyphIndex, 0, Coverage_Count)
            {
              KBTS_DUMPF("      %x\n", kbts__ReadU16Unaligned(&GlyphIds[GlyphIndex]));
            }
          }
          else if(Coverage_Format == 2)
          {
            kbts__range_record *Ranges = KBTS__POINTER_AFTER(kbts__range_record, Coverage);
            KBTS__FOR(RangeIndex, 0, Coverage_Count)
            {
              kbts__range_record *Range = &Ranges[RangeIndex];
              kbts_u16 Range_StartGlyphId = kbts__ReadU16Unaligned(&Range->StartGlyphId);
              kbts_u16 Range_EndGlyphId = kbts__ReadU16Unaligned(&Range->EndGlyphId);
              kbts_u16 Range_StartCoverageIndex = kbts__ReadU16Unaligned(&Range->StartCoverageIndex);
              KBTS_DUMPF("        %x..%x@%u..%u\n", Range_StartGlyphId, Range_EndGlyphId, Range_StartCoverageIndex, Range_StartCoverageIndex + (Range_EndGlyphId - Range_StartGlyphId));
            }
          }
        }
  #  endif
      }

      switch(LookupType)
      {
      case 1:
      {
        kbts__single_substitution *Subst = (kbts__single_substitution *)Base;
        kbts_un Subst_GlyphCount;
        if(kbts__ByteSwap16InPlaceContext(Context, &Subst->DeltaOrCount.GlyphCount, &Subst_GlyphCount))
        {
          #ifdef KBTS_DUMP
          if(LookupFormat == 1)
          {
            KBTS_DUMPF("    += %d\n", kbts__ReadS16Unaligned(&Subst->DeltaOrCount.DeltaGlyphId));
          }
          #endif

          if(LookupFormat == 2)
          {
            kbts_u16 *GlyphIds = KBTS__POINTER_AFTER(kbts_u16, Subst);
            kbts__ByteSwapArray16Context(Context, GlyphIds, Subst_GlyphCount);

            #ifdef KBTS_DUMP
            if(!Context->ErrorInCurrentBounds)
            {
              KBTS_DUMPF("    [");
              KBTS__FOR(IdIndex, 0, Subst_GlyphCount)
              {
                if(IdIndex) KBTS_DUMPF(" ");
                KBTS_DUMPF("%x", kbts__ReadU16Unaligned(&GlyphIds[IdIndex]));
              }
              KBTS_DUMPF("]\n");
            }
            #endif
          }
        }
      }
      break;

      case 2:
      {
        kbts__multiple_substitution *Subst = (kbts__multiple_substitution *)Base;
        kbts_un Subst_SequenceCount;
        if(kbts__ByteSwap16InPlaceContext(Context, &Subst->SequenceCount, &Subst_SequenceCount) &&
           kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Subst), Subst_SequenceCount))
        {
          KBTS__FOR(SequenceIndex, 0, Subst_SequenceCount)
          {
            kbts__sequence *Sequence = kbts__GetSequence(Subst, SequenceIndex);

            kbts_un Sequence_GlyphCount;
            if(kbts__ByteSwap16InPlaceContext(Context, &Sequence->GlyphCount, &Sequence_GlyphCount))
            {
              kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Sequence), Sequence_GlyphCount);
            }

            #ifdef KBTS_DUMP
            if(!Context->ErrorInCurrentBounds)
            {
              KBTS_DUMPF("    [");
              kbts_u16 *SequenceGlyphIds = KBTS__POINTER_AFTER(kbts_u16, Sequence);
              KBTS__FOR(SequenceGlyphIndex, 0, Sequence_GlyphCount)
              {
                if(SequenceGlyphIndex) KBTS_DUMPF(" ");
                KBTS_DUMPF("%x", kbts__ReadU16Unaligned(&SequenceGlyphIds[SequenceGlyphIndex]));
              }
              KBTS_DUMPF("]\n");
            }
            #endif
          }
        }
      }
      break;

      case 3:
      {
        kbts__alternate_substitution *Subst = (kbts__alternate_substitution *)Base;
        kbts_un Subst_AlternateSetCount;
        if(kbts__ByteSwap16InPlaceContext(Context, &Subst->AlternateSetCount, &Subst_AlternateSetCount) &&
           kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Subst), Subst_AlternateSetCount))
        {
          KBTS__FOR(SetIndex, 0, Subst_AlternateSetCount)
          {
            kbts__alternate_set *Set = kbts__GetAlternateSet(Subst, SetIndex);
            kbts_un Set_GlyphCount;

            if(kbts__ByteSwap16InPlaceContext(Context, &Set->GlyphCount, &Set_GlyphCount))
            {
              kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Set), Set_GlyphCount);
            }

            #ifdef KBTS_DUMP
            if(!Context->ErrorInCurrentBounds)
            {
              KBTS_DUMPF("    [");
              kbts_u16 *SetGlyphIds = KBTS__POINTER_AFTER(kbts_u16, Set);
              KBTS__FOR(SetGlyphIndex, 0, Set_GlyphCount)
              {
                if(SetGlyphIndex) KBTS_DUMPF(" ");
                KBTS_DUMPF("%x", kbts__ReadU16Unaligned(&SetGlyphIds[SetGlyphIndex]));
              }
              KBTS_DUMPF("]\n");
            }
            #endif
          }
        }
      }
      break;

      case 4:
      {
        kbts__ligature_substitution *Subst = (kbts__ligature_substitution *)Base;
        kbts_un Subst_LigatureSetCount;
        if(kbts__ByteSwap16InPlaceContext(Context, &Subst->LigatureSetCount, &Subst_LigatureSetCount) &&
           kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Subst), Subst_LigatureSetCount))
        {
          KBTS__FOR(SetIndex, 0, Subst_LigatureSetCount)
          {
            kbts__ligature_set *Set = kbts__GetLigatureSet(Subst, SetIndex);

            kbts_un Set_Count;

            if(kbts__ByteSwap16InPlaceContext(Context, &Set->Count, &Set_Count) &&
               kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Set), Set_Count))
            {
              KBTS__FOR(LigatureIndex, 0, Set_Count)
              {
                kbts__ligature *Ligature = kbts__GetLigature(Set, LigatureIndex);

                if(kbts__ByteSwapArray16Context(Context, &Ligature->Glyph, 2))
                {
                  kbts_un Ligature_ComponentCount = kbts__ReadU16Unaligned(&Ligature->ComponentCount);
                  if(Ligature_ComponentCount)
                  {
                    kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Ligature), Ligature_ComponentCount - 1);

                    #ifdef KBTS_DUMP
                    if(!Context->ErrorInCurrentBounds)
                    {
                      KBTS_DUMPF("ligature: [");
                      kbts_u16 *ComponentIds = KBTS__POINTER_AFTER(kbts_u16, Ligature);
                      KBTS__FOR(ComponentIndex, 1, Ligature_ComponentCount)
                      {
                        KBTS_DUMPF("%x,", kbts__ReadU16Unaligned(&ComponentIds[ComponentIndex - 1]));
                      }
                      KBTS_DUMPF("] -> %x\n", kbts__ReadU16Unaligned(&Ligature->Glyph));
                    }
                    #endif
                  }
                  else
                  {
                    Context->ErrorInCurrentBounds = 1;
                  }
                }
              }
            }
          }
        }
      }
      break;

      case 5:
      {
        kbts__ByteSwapSequenceContextSubtable(Context, Base);
      }
      break;

      case 6:
      {
        kbts__ByteSwapChainedSequenceContextSubtable(Context, Base);
      }
      break;

      case 8:
      {
        kbts__reverse_chain_substitution *Subst = (kbts__reverse_chain_substitution *)Base;
        kbts__unpacked_reverse_chain_substitution Unpacked = kbts__UnpackReverseChainSubstitution(Subst, 1);

        kbts_un U16Count = Unpacked.BacktrackCount + Unpacked.GlyphCount + Unpacked.LookaheadCount + 3;
        if(kbts__ByteSwapArray16Context(Context, &Subst->BacktrackGlyphCount, U16Count))
        {
          KBTS__FOR(BacktrackCoverageIndex, 0, Unpacked.BacktrackCount)
          {
            kbts_un BacktrackCoverageOffset = kbts__ReadU16Unaligned(&Unpacked.BacktrackCoverageOffsets[BacktrackCoverageIndex]);
            kbts__ByteSwapCoverage(Context, KBTS__POINTER_OFFSET(kbts__coverage, Subst, BacktrackCoverageOffset));
          }

          KBTS__FOR(LookaheadCoverageIndex, 0, Unpacked.LookaheadCount)
          {
            kbts_un LookaheadCoverageOffset = kbts__ReadU16Unaligned(&Unpacked.LookaheadCoverageOffsets[LookaheadCoverageIndex]);
            kbts__ByteSwapCoverage(Context, KBTS__POINTER_OFFSET(kbts__coverage, Subst, LookaheadCoverageOffset));
          }
        }
      }
      break;
      }
    }
  }
}

void kbts__ByteSwapGposLookupSubtable(kbts__byteswap_context *Context, kbts__lookup_list *LookupList, kbts_u16 LookupType, kbts_u16 *Base)
{
  if(!kbts__AddressIsMarked(Context, Base))
  {
    kbts_un LookupFormat;
    if(kbts__ByteSwap16InPlaceContext(Context, Base, &LookupFormat))
    {
      KBTS_DUMPF("  GPOS subtable %u.%llu\n", LookupType, LookupFormat);

      if(kbts__GposLookupBeginsWithCoverage(LookupType, (kbts_u16)LookupFormat))
      {
        kbts_un CoverageOffset;
        if(kbts__ByteSwap16InPlaceContext(Context, &Base[1], &CoverageOffset))
        {
          kbts__coverage *Coverage = KBTS__POINTER_OFFSET(kbts__coverage, Base, CoverageOffset);
          kbts__ByteSwapCoverage(Context, Coverage);
        }
      }

      if(!Context->ErrorInCurrentBounds)
      {
        switch(LookupType)
        {
        case 1:
        {
          kbts__single_adjustment_1 *Adjust = (kbts__single_adjustment_1 *)Base;
          kbts_un Adjust_ValueFormat;
          if(kbts__ByteSwap16InPlaceContext(Context, &Adjust->ValueFormat, &Adjust_ValueFormat))
          {
            if(LookupFormat == 1)
            {
              kbts__ByteSwapValueRecord(Context, Adjust, (kbts_u16)Adjust_ValueFormat, KBTS__POINTER_AFTER(kbts_u16, Adjust));
            }
            else if(LookupFormat == 2)
            {
              kbts__single_adjustment_2 *Adjust2 = (kbts__single_adjustment_2 *)Base;
              kbts_un Adjust2_RecordCount;
              if(kbts__ByteSwap16InPlaceContext(Context, &Adjust2->RecordCount, &Adjust2_RecordCount))
              {
                kbts_u16 *At = KBTS__POINTER_AFTER(kbts_u16, Adjust2);
                KBTS__FOR(RecordIndex, 0, Adjust2_RecordCount)
                {
                  kbts__unpacked_value_record Unpacked = kbts__ByteSwapValueRecord(Context, Adjust2, (kbts_u16)Adjust_ValueFormat, At);

                  At += Unpacked.Size;
                }
              }
            }
          }
        } break;

        case 2:
        {
          if(LookupFormat == 1)
          {
            kbts__pair_adjustment_1 *Adjust = (kbts__pair_adjustment_1 *)Base;
            if(kbts__ByteSwapArray16Context(Context, &Adjust->ValueFormat1, 3))
            {
              kbts_un Adjust_SetCount = kbts__ReadU16Unaligned(&Adjust->SetCount);

              kbts_u16 *SetOffsets = KBTS__POINTER_AFTER(kbts_u16, Adjust);
              if(kbts__ByteSwapArray16Context(Context, SetOffsets, Adjust_SetCount))
              {
                kbts_u16 Adjust_ValueFormat1 = kbts__ReadU16Unaligned(&Adjust->ValueFormat1);
                kbts_u16 Adjust_ValueFormat2 = kbts__ReadU16Unaligned(&Adjust->ValueFormat2);

                kbts_un Size1 = kbts__PopCount32(Adjust_ValueFormat1);
                kbts_un Size2 = kbts__PopCount32(Adjust_ValueFormat2);
                kbts_un PairRecordSize = Size1 + Size2 + 1;

                KBTS__FOR(SetIndex, 0, Adjust_SetCount)
                {
                  kbts__pair_set *Set = KBTS__POINTER_OFFSET(kbts__pair_set, Adjust, kbts__ReadU16Unaligned(&SetOffsets[SetIndex]));

                  kbts_un Set_Count;
                  if(kbts__ByteSwap16InPlaceContext(Context, &Set->Count, &Set_Count))
                  {
                    kbts_u16 *At = KBTS__POINTER_AFTER(kbts_u16, Set);

                    KBTS__FOR(RecordIndex, 0, Set_Count)
                    {
                      kbts__pair_value_record *PairRecord = (kbts__pair_value_record *)(At + RecordIndex * PairRecordSize);

                      if(kbts__ByteSwap16InPlaceContext(Context, &PairRecord->SecondGlyph, 0))
                      {
                        kbts_u16 *Record = KBTS__POINTER_AFTER(kbts_u16, PairRecord);

                        kbts__unpacked_value_record Unpacked1 = kbts__ByteSwapValueRecord(Context, Set, Adjust_ValueFormat1, Record);
                        Record += Unpacked1.Size;
                        kbts__ByteSwapValueRecord(Context, Set, Adjust_ValueFormat2, Record);
                      }
                    }
                  }
                }
              }
            }
          }
          else if(LookupFormat == 2)
          {
            kbts__pair_adjustment_2 *Adjust = (kbts__pair_adjustment_2 *)Base;
            kbts__ByteSwapArray16Context(Context, &Adjust->ValueFormat1, 6);

            kbts_un Adjust_ClassDefinition1Offset = kbts__ReadU16Unaligned(&Adjust->ClassDefinition1Offset);
            kbts_un Adjust_ClassDefinition2Offset = kbts__ReadU16Unaligned(&Adjust->ClassDefinition2Offset);

            kbts__ByteSwapClassDefinition(Context, KBTS__POINTER_OFFSET(kbts_u16, Adjust, Adjust_ClassDefinition1Offset));
            kbts__ByteSwapClassDefinition(Context, KBTS__POINTER_OFFSET(kbts_u16, Adjust, Adjust_ClassDefinition2Offset));

            kbts_u16 *Records = KBTS__POINTER_AFTER(kbts_u16, Adjust);

            kbts_u16 Adjust_ValueFormat1 = kbts__ReadU16Unaligned(&Adjust->ValueFormat1);
            kbts_u16 Adjust_ValueFormat2 = kbts__ReadU16Unaligned(&Adjust->ValueFormat2);

            kbts_un Size1 = kbts__PopCount32(Adjust_ValueFormat1);
            kbts_un Size2 = kbts__PopCount32(Adjust_ValueFormat2);

            kbts_un Adjust_Class1Count = kbts__ReadU16Unaligned(&Adjust->Class1Count);
            kbts_un Adjust_Class2Count = kbts__ReadU16Unaligned(&Adjust->Class2Count);

            kbts_u16 *RecordPair = Records;
            KBTS__FOR(RecordIndex, 0, Adjust_Class1Count * Adjust_Class2Count)
            {
              kbts__ByteSwapValueRecord(Context, Adjust, Adjust_ValueFormat1, RecordPair);
              RecordPair += Size1;

              kbts__ByteSwapValueRecord(Context, Adjust, Adjust_ValueFormat2, RecordPair);
              RecordPair += Size2;
            }
          }
        } break;

        case 3:
        {
          kbts__cursive_attachment *Adjust = (kbts__cursive_attachment *)Base;
          kbts_un Adjust_EntryExitCount;
          if(kbts__ByteSwap16InPlaceContext(Context, &Adjust->EntryExitCount, &Adjust_EntryExitCount) &&
             kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Adjust), Adjust_EntryExitCount * 2))
          {
            kbts__entry_exit *EntryExits = KBTS__POINTER_AFTER(kbts__entry_exit, Adjust);
            KBTS__FOR(EntryExitIndex, 0, Adjust_EntryExitCount)
            {
              kbts__entry_exit *EntryExit = &EntryExits[EntryExitIndex];
              kbts_un EntryExit_EntryAnchorOffset = kbts__ReadU16Unaligned(&EntryExit->EntryAnchorOffset);
              kbts_un EntryExit_ExitAnchorOffset = kbts__ReadU16Unaligned(&EntryExit->ExitAnchorOffset);

              if(EntryExit_EntryAnchorOffset)
              {
                kbts__ByteSwapAnchor(Context, KBTS__POINTER_OFFSET(kbts__anchor, Adjust, EntryExit_EntryAnchorOffset));
              }

              if(EntryExit_ExitAnchorOffset)
              {
                kbts__ByteSwapAnchor(Context, KBTS__POINTER_OFFSET(kbts__anchor, Adjust, EntryExit_ExitAnchorOffset));
              }
            }
          }
        } break;

        case 4:
        case 6:
        {
          kbts__mark_to_base_attachment *Adjust = (kbts__mark_to_base_attachment *)Base;
          kbts__ByteSwapArray16Context(Context, &Adjust->BaseCoverageOffset, 4);

          kbts__ByteSwapCoverage(Context, KBTS__POINTER_OFFSET(kbts__coverage, Adjust, kbts__ReadU16Unaligned(&Adjust->BaseCoverageOffset)));
          kbts__ByteSwapMarkArray(Context, KBTS__POINTER_OFFSET(kbts__mark_array, Adjust, kbts__ReadU16Unaligned(&Adjust->MarkArrayOffset)));
          kbts__ByteSwapBaseArray(Context, kbts__ReadU16Unaligned(&Adjust->MarkClassCount), KBTS__POINTER_OFFSET(kbts__base_array, Adjust, kbts__ReadU16Unaligned(&Adjust->BaseArrayOffset)));
        } break;

        case 5:
        {
          kbts__mark_to_ligature_attachment *Adjust = (kbts__mark_to_ligature_attachment *)Base;
          kbts__ByteSwapArray16Context(Context, &Adjust->LigatureCoverageOffset, 4);

          kbts__ByteSwapCoverage(Context, KBTS__POINTER_OFFSET(kbts__coverage, Adjust, kbts__ReadU16Unaligned(&Adjust->LigatureCoverageOffset)));
          kbts__ByteSwapMarkArray(Context, KBTS__POINTER_OFFSET(kbts__mark_array, Adjust, kbts__ReadU16Unaligned(&Adjust->MarkArrayOffset)));

          kbts__ligature_array *LigatureArray = KBTS__POINTER_OFFSET(kbts__ligature_array, Adjust, kbts__ReadU16Unaligned(&Adjust->LigatureArrayOffset));
          kbts_un LigatureArray_Count;
          if(kbts__ByteSwap16InPlaceContext(Context, &LigatureArray->Count, &LigatureArray_Count) &&
             kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, LigatureArray), LigatureArray_Count))
          {
            KBTS__FOR(AttachIndex, 0, LigatureArray_Count)
            {
              kbts__ligature_attach *Attach = kbts__GetLigatureAttach(LigatureArray, AttachIndex);

              kbts_un Attach_Count;
              if(kbts__ByteSwap16InPlaceContext(Context, &Attach->Count, &Attach_Count))
              {
                kbts_un Adjust_MarkClassCount = kbts__ReadU16Unaligned(&Adjust->MarkClassCount);

                kbts_u16 *AttachAnchorOffsets = KBTS__POINTER_AFTER(kbts_u16, Attach);
                if(kbts__ByteSwapArray16Context(Context, AttachAnchorOffsets, Attach_Count * Adjust_MarkClassCount))
                {
                  KBTS__FOR(ComponentIndex, 0, Attach_Count)
                  {
                    KBTS__FOR(MarkClass, 0, Adjust_MarkClassCount)
                    {
                      kbts__anchor *Anchor = kbts__GetLigatureAttachAnchor(Adjust, Attach, (kbts_u16)MarkClass, ComponentIndex);

                      kbts__ByteSwapAnchor(Context, Anchor);
                    }
                  }
                }
              }
            }
          }
        } break;

        case 7:
        {
          kbts__ByteSwapSequenceContextSubtable(Context, Base);
        } break;

        case 8:
        {
          kbts__ByteSwapChainedSequenceContextSubtable(Context, Base);
        } break;

        case 9:
        {
          // @Cleanup: Replace recursion with a loop at the start of this function!
          kbts__extension *Adjust = (kbts__extension *)Base;

          kbts_un Adjust_LookupType;
          kbts_un Adjust_Offset;
          if(kbts__ByteSwap16InPlaceContext(Context, &Adjust->LookupType, &Adjust_LookupType) &&
             kbts__ByteSwap32InPlaceContext(Context, &Adjust->Offset, &Adjust_Offset))
          {
            kbts__ByteSwapGposLookupSubtable(Context, LookupList, (kbts_u16)Adjust_LookupType, KBTS__POINTER_OFFSET(kbts_u16, Adjust, Adjust_Offset));
          }
        } break;
        }
      }
    }
  }
}

}}//qor::textshaping