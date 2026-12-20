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

#ifdef QOR_PP_TS_DUMP
void TSDumpCoverage(TScoverage *Coverage)
{
  QOR_PP_TS_DUMPF("[");
  uint16_t Coverage_Format = TSReadU16Unaligned(&Coverage->Format);

  if(Coverage_Format == 1)
  {
    uint16_t *GlyphIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Coverage);
    size_t Coverage_Count = TSReadU16Unaligned(&Coverage->Count);
    QOR_PP_TS__FOR(GlyphIndex, 0, Coverage_Count)
    {
      QOR_PP_TS_DUMPF("%x,", TSReadU16Unaligned(&GlyphIds[GlyphIndex]));
    }
  }
  else if(Coverage_Format == 2)
  {
    TSrange_record *Ranges = QOR_PP_TS__POINTER_AFTER(TSrange_record, Coverage);
    size_t Coverage_Count = TSReadU16Unaligned(&Coverage->Count);
    QOR_PP_TS__FOR(RangeIndex, 0, Coverage_Count)
    {
      TSrange_record *Range = &Ranges[RangeIndex];
      QOR_PP_TS_DUMPF("%x..%x @ %u,", TSReadU16Unaligned(&Range->StartGlyphId), TSReadU16Unaligned(&Range->EndGlyphId), TSReadU16Unaligned(&Range->StartCoverageIndex));
    }
  }
  QOR_PP_TS_DUMPF("]");
}
#endif

void TSByteSwapChainedSequenceContextSubtable(TSbyteswap_context *Context, uint16_t *Base)
{
  uint16_t Format = TSReadU16Unaligned(Base);

  if(Format == 1)
  {
    TSchained_sequence_context_1 *Subst = (TSchained_sequence_context_1 *)Base;
    size_t Subst_ChainedSequenceRuleSetCount;

    if(TSByteSwap16InPlaceContext(Context, &Subst->ChainedSequenceRuleSetCount, &Subst_ChainedSequenceRuleSetCount) &&
       TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Subst), Subst_ChainedSequenceRuleSetCount))
    {
      QOR_PP_TS__FOR(SetIndex, 0, Subst_ChainedSequenceRuleSetCount)
      {
        TSByteSwapChainedSequenceRuleSet(Context, TSGetChainedSequenceRuleSet(Subst, SetIndex));
      }
    }
  }
  else if(Format == 2)
  {
    TSchained_sequence_context_2 *Subst = (TSchained_sequence_context_2 *)Base;
    if(TSByteSwapArray16Context(Context, &Subst->BacktrackClassDefOffset, 4))
    {
      size_t Subst_ChainedClassSequenceRuleSetCount = TSReadU16Unaligned(&Subst->ChainedClassSequenceRuleSetCount);
      if(TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Subst), Subst_ChainedClassSequenceRuleSetCount))
      {
        uint16_t *BacktrackClassDefinition = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, TSReadU16Unaligned(&Subst->BacktrackClassDefOffset));
        TSByteSwapClassDefinition(Context, BacktrackClassDefinition);

        uint16_t *InputClassDefinition = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, TSReadU16Unaligned(&Subst->InputClassDefOffset));
        TSByteSwapClassDefinition(Context, InputClassDefinition);

        uint16_t *LookaheadClassDefinition = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, TSReadU16Unaligned(&Subst->LookaheadClassDefOffset));
        TSByteSwapClassDefinition(Context, LookaheadClassDefinition);

        if(!Context->ErrorInCurrentBounds)
        {
          #ifdef QOR_PP_TS_DUMP
          QOR_PP_TS_DUMPF("Backtrack classes:\n");
          // TSDumpClassDefinition(BacktrackClassDefinition);
          QOR_PP_TS_DUMPF("Input classes:\n");
          // TSDumpClassDefinition(InputClassDefinition);
          QOR_PP_TS_DUMPF("Lookahead classes:\n");
          // TSDumpClassDefinition(LookaheadClassDefinition);
          #endif

          QOR_PP_TS__FOR(SetIndex, 0, Subst_ChainedClassSequenceRuleSetCount)
          {
            TSchained_sequence_rule_set *Set = TSGetChainedClassSequenceRuleSet(Subst, SetIndex);
            TSByteSwapChainedSequenceRuleSet(Context, Set);

            #ifdef QOR_PP_TS_DUMP
            if(!Context->ErrorInCurrentBounds && Set)
            {
              size_t Set_Count = TSReadU16Unaligned(&Set->Count);

              QOR_PP_TS__FOR(RuleIndex, 0, Set_Count)
              {
                TSchained_sequence_rule *Rule = TSGetChainedClassSequenceRule(Set, RuleIndex);
                TSunpacked_chained_sequence_rule Unpacked = TSUnpackChainedSequenceRule(Rule, 0);

                QOR_PP_TS_DUMPF("Backtrack: [");
                QOR_PP_TS__FOR(BacktrackIndex, 0, Unpacked.BacktrackCount)
                {
                  if(BacktrackIndex) QOR_PP_TS_DUMPF(", ");
                  QOR_PP_TS_DUMPF("%u", TSReadU16Unaligned(&Unpacked.Backtrack[BacktrackIndex]));
                }
                QOR_PP_TS_DUMPF("]\n"
                           "Input: [");
                QOR_PP_TS__FOR(InputIndex, 1, Unpacked.InputCount)
                {
                  if(InputIndex) QOR_PP_TS_DUMPF(", ");
                  QOR_PP_TS_DUMPF("%u", TSReadU16Unaligned(&Unpacked.Input[InputIndex - 1]));
                }
                QOR_PP_TS_DUMPF("]\n"
                           "Lookahead: [");
                QOR_PP_TS__FOR(LookaheadIndex, 0, Unpacked.LookaheadCount)
                {
                  if(LookaheadIndex) QOR_PP_TS_DUMPF(", ");
                  QOR_PP_TS_DUMPF("%u", TSReadU16Unaligned(&Unpacked.Lookahead[LookaheadIndex]));
                }
                QOR_PP_TS_DUMPF("]\n"
                           "Records: [");
                QOR_PP_TS__FOR(RecordIndex, 0, Unpacked.RecordCount)
                {
                  TSsequence_lookup_record *Record = &Unpacked.Records[RecordIndex];
                  if(RecordIndex) QOR_PP_TS_DUMPF(", ");
                  QOR_PP_TS_DUMPF("%u@%u", TSReadU16Unaligned(&Record->LookupListIndex), TSReadU16Unaligned(&Record->SequenceIndex));
                }
                QOR_PP_TS_DUMPF("]\n");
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
    TSchained_sequence_context_3 *Subst = (TSchained_sequence_context_3 *)Base;
    TSunpacked_chained_sequence_context_3 Unpacked = TSUnpackChainedSequenceContext3(Subst, 1);

    size_t U16Count = Unpacked.BacktrackCount + Unpacked.InputCount + Unpacked.LookaheadCount + Unpacked.RecordCount * 2 + 4;
    if(TSByteSwapArray16Context(Context, &Subst->BacktrackGlyphCount, U16Count))
    {
      QOR_PP_TS__FOR(BacktrackCoverageIndex, 0, Unpacked.BacktrackCount)
      {
        TScoverage *Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&Unpacked.BacktrackCoverageOffsets[BacktrackCoverageIndex]));

        TSByteSwapCoverage(Context, Coverage);
      }

      QOR_PP_TS__FOR(InputCoverageIndex, 0, Unpacked.InputCount)
      {
        TScoverage *Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&Unpacked.InputCoverageOffsets[InputCoverageIndex]));

        TSByteSwapCoverage(Context, Coverage);
      }

      QOR_PP_TS__FOR(LookaheadCoverageIndex, 0, Unpacked.LookaheadCount)
      {
        TScoverage *Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&Unpacked.LookaheadCoverageOffsets[LookaheadCoverageIndex]));

        TSByteSwapCoverage(Context, Coverage);
      }

  #  ifdef QOR_PP_TS_DUMP
      QOR_PP_TS_DUMPF("      Backtrack: ");
      QOR_PP_TS__FOR(BacktrackCoverageIndex, 0, Unpacked.BacktrackCount)
      {
        TSDumpCoverage(QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&Unpacked.BacktrackCoverageOffsets[BacktrackCoverageIndex])));
      }
      QOR_PP_TS_DUMPF("\n      Input: ");
      QOR_PP_TS__FOR(InputCoverageIndex, 0, Unpacked.InputCount)
      {
        TSDumpCoverage(QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&Unpacked.InputCoverageOffsets[InputCoverageIndex])));
      }
      QOR_PP_TS_DUMPF("\n      Lookahead: ");
      QOR_PP_TS__FOR(LookaheadCoverageIndex, 0, Unpacked.LookaheadCount)
      {
        TSDumpCoverage(QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&Unpacked.LookaheadCoverageOffsets[LookaheadCoverageIndex])));
      }
      QOR_PP_TS_DUMPF("\n      Lookups: [");
      QOR_PP_TS__FOR(RecordIndex, 0, Unpacked.RecordCount)
      {
        TSsequence_lookup_record *Record = &Unpacked.Records[RecordIndex];

        QOR_PP_TS_DUMPF("%u@%u,", TSReadU16Unaligned(&Record->LookupListIndex), TSReadU16Unaligned(&Record->SequenceIndex));
      }
      QOR_PP_TS_DUMPF("]\n");
  #  endif
    }
  }
}

void TSByteSwapGsubLookupSubtable(TSbyteswap_context *Context, size_t LookupType, uint16_t *Base)
{
  if(!TSAddressIsMarked(Context, Base))
  {
    while(LookupType == 7)
    {
      TSextension *Subst = (TSextension *)Base;
      TSByteSwap16InPlaceContext(Context, &Subst->Format, 0);

      size_t Subst_LookupType;
      size_t Subst_Offset;
      if(TSByteSwap16InPlaceContext(Context, &Subst->LookupType, &Subst_LookupType) &&
         TSByteSwap32InPlaceContext(Context, &Subst->Offset, &Subst_Offset))
      {
        QOR_PP_TS_DUMPF("    Type 7.1\n"
                   "    Offset %zu\n"
                   "    -> %zu\n",
                   (char *)Base - Context->FileBase, (char *)Subst + Subst_Offset - Context->FileBase);

        Base = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, Subst_Offset);
        LookupType = Subst_LookupType;
      }
    }

    size_t LookupFormat;
    if(!Context->ErrorInCurrentBounds &&
       TSByteSwap16InPlaceContext(Context, Base, &LookupFormat))
    {
      QOR_PP_TS_DUMPF("    Type %llu.%llu\n"
                 "    Offset %zu\n",
                 LookupType, LookupFormat, (char *)Base - Context->FileBase);

      size_t LookupCoverageOffset;
      if(TSGsubLookupBeginsWithCoverage((uint16_t)LookupType, (uint16_t)LookupFormat) &&
         TSByteSwap16InPlaceContext(Context, &Base[1], &LookupCoverageOffset))
      {
        TScoverage *Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Base, LookupCoverageOffset);

        TSByteSwapCoverage(Context, Coverage);

  #  ifdef QOR_PP_TS_DUMP
        if(!Context->ErrorInCurrentBounds)
        {
          uint16_t Coverage_Format = TSReadU16Unaligned(&Coverage->Format);
          size_t Coverage_Count = TSReadU16Unaligned(&Coverage->Count);

          QOR_PP_TS_DUMPF("    Coverage %u\n", Coverage_Format);
          if(Coverage_Format == 1)
          {
            uint16_t *GlyphIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Coverage);
            QOR_PP_TS__FOR(GlyphIndex, 0, Coverage_Count)
            {
              QOR_PP_TS_DUMPF("      %x\n", TSReadU16Unaligned(&GlyphIds[GlyphIndex]));
            }
          }
          else if(Coverage_Format == 2)
          {
            TSrange_record *Ranges = QOR_PP_TS__POINTER_AFTER(TSrange_record, Coverage);
            QOR_PP_TS__FOR(RangeIndex, 0, Coverage_Count)
            {
              TSrange_record *Range = &Ranges[RangeIndex];
              uint16_t Range_StartGlyphId = TSReadU16Unaligned(&Range->StartGlyphId);
              uint16_t Range_EndGlyphId = TSReadU16Unaligned(&Range->EndGlyphId);
              uint16_t Range_StartCoverageIndex = TSReadU16Unaligned(&Range->StartCoverageIndex);
              QOR_PP_TS_DUMPF("        %x..%x@%u..%u\n", Range_StartGlyphId, Range_EndGlyphId, Range_StartCoverageIndex, Range_StartCoverageIndex + (Range_EndGlyphId - Range_StartGlyphId));
            }
          }
        }
  #  endif
      }

      switch(LookupType)
      {
      case 1:
      {
        TSsingle_substitution *Subst = (TSsingle_substitution *)Base;
        size_t Subst_GlyphCount;
        if(TSByteSwap16InPlaceContext(Context, &Subst->DeltaOrCount.GlyphCount, &Subst_GlyphCount))
        {
          #ifdef QOR_PP_TS_DUMP
          if(LookupFormat == 1)
          {
            QOR_PP_TS_DUMPF("    += %d\n", TSReadS16Unaligned(&Subst->DeltaOrCount.DeltaGlyphId));
          }
          #endif

          if(LookupFormat == 2)
          {
            uint16_t *GlyphIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
            TSByteSwapArray16Context(Context, GlyphIds, Subst_GlyphCount);

            #ifdef QOR_PP_TS_DUMP
            if(!Context->ErrorInCurrentBounds)
            {
              QOR_PP_TS_DUMPF("    [");
              QOR_PP_TS__FOR(IdIndex, 0, Subst_GlyphCount)
              {
                if(IdIndex) QOR_PP_TS_DUMPF(" ");
                QOR_PP_TS_DUMPF("%x", TSReadU16Unaligned(&GlyphIds[IdIndex]));
              }
              QOR_PP_TS_DUMPF("]\n");
            }
            #endif
          }
        }
      }
      break;

      case 2:
      {
        TSmultiple_substitution *Subst = (TSmultiple_substitution *)Base;
        size_t Subst_SequenceCount;
        if(TSByteSwap16InPlaceContext(Context, &Subst->SequenceCount, &Subst_SequenceCount) &&
           TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Subst), Subst_SequenceCount))
        {
          QOR_PP_TS__FOR(SequenceIndex, 0, Subst_SequenceCount)
          {
            TSsequence *Sequence = TSGetSequence(Subst, SequenceIndex);

            size_t Sequence_GlyphCount;
            if(TSByteSwap16InPlaceContext(Context, &Sequence->GlyphCount, &Sequence_GlyphCount))
            {
              TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Sequence), Sequence_GlyphCount);
            }

            #ifdef QOR_PP_TS_DUMP
            if(!Context->ErrorInCurrentBounds)
            {
              QOR_PP_TS_DUMPF("    [");
              uint16_t *SequenceGlyphIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Sequence);
              QOR_PP_TS__FOR(SequenceGlyphIndex, 0, Sequence_GlyphCount)
              {
                if(SequenceGlyphIndex) QOR_PP_TS_DUMPF(" ");
                QOR_PP_TS_DUMPF("%x", TSReadU16Unaligned(&SequenceGlyphIds[SequenceGlyphIndex]));
              }
              QOR_PP_TS_DUMPF("]\n");
            }
            #endif
          }
        }
      }
      break;

      case 3:
      {
        TSalternate_substitution *Subst = (TSalternate_substitution *)Base;
        size_t Subst_AlternateSetCount;
        if(TSByteSwap16InPlaceContext(Context, &Subst->AlternateSetCount, &Subst_AlternateSetCount) &&
           TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Subst), Subst_AlternateSetCount))
        {
          QOR_PP_TS__FOR(SetIndex, 0, Subst_AlternateSetCount)
          {
            TSalternate_set *Set = TSGetAlternateSet(Subst, SetIndex);
            size_t Set_GlyphCount;

            if(TSByteSwap16InPlaceContext(Context, &Set->GlyphCount, &Set_GlyphCount))
            {
              TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Set), Set_GlyphCount);
            }

            #ifdef QOR_PP_TS_DUMP
            if(!Context->ErrorInCurrentBounds)
            {
              QOR_PP_TS_DUMPF("    [");
              uint16_t *SetGlyphIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Set);
              QOR_PP_TS__FOR(SetGlyphIndex, 0, Set_GlyphCount)
              {
                if(SetGlyphIndex) QOR_PP_TS_DUMPF(" ");
                QOR_PP_TS_DUMPF("%x", TSReadU16Unaligned(&SetGlyphIds[SetGlyphIndex]));
              }
              QOR_PP_TS_DUMPF("]\n");
            }
            #endif
          }
        }
      }
      break;

      case 4:
      {
        TSligature_substitution *Subst = (TSligature_substitution *)Base;
        size_t Subst_LigatureSetCount;
        if(TSByteSwap16InPlaceContext(Context, &Subst->LigatureSetCount, &Subst_LigatureSetCount) &&
           TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Subst), Subst_LigatureSetCount))
        {
          QOR_PP_TS__FOR(SetIndex, 0, Subst_LigatureSetCount)
          {
            TSligature_set *Set = TSGetLigatureSet(Subst, SetIndex);

            size_t Set_Count;

            if(TSByteSwap16InPlaceContext(Context, &Set->Count, &Set_Count) &&
               TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Set), Set_Count))
            {
              QOR_PP_TS__FOR(LigatureIndex, 0, Set_Count)
              {
                TSligature *Ligature = TSGetLigature(Set, LigatureIndex);

                if(TSByteSwapArray16Context(Context, &Ligature->Glyph, 2))
                {
                  size_t Ligature_ComponentCount = TSReadU16Unaligned(&Ligature->ComponentCount);
                  if(Ligature_ComponentCount)
                  {
                    TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Ligature), Ligature_ComponentCount - 1);

                    #ifdef QOR_PP_TS_DUMP
                    if(!Context->ErrorInCurrentBounds)
                    {
                      QOR_PP_TS_DUMPF("ligature: [");
                      uint16_t *ComponentIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Ligature);
                      QOR_PP_TS__FOR(ComponentIndex, 1, Ligature_ComponentCount)
                      {
                        QOR_PP_TS_DUMPF("%x,", TSReadU16Unaligned(&ComponentIds[ComponentIndex - 1]));
                      }
                      QOR_PP_TS_DUMPF("] -> %x\n", TSReadU16Unaligned(&Ligature->Glyph));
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
        TSByteSwapSequenceContextSubtable(Context, Base);
      }
      break;

      case 6:
      {
        TSByteSwapChainedSequenceContextSubtable(Context, Base);
      }
      break;

      case 8:
      {
        TSreverse_chain_substitution *Subst = (TSreverse_chain_substitution *)Base;
        TSunpacked_reverse_chain_substitution Unpacked = TSUnpackReverseChainSubstitution(Subst, 1);

        size_t U16Count = Unpacked.BacktrackCount + Unpacked.GlyphCount + Unpacked.LookaheadCount + 3;
        if(TSByteSwapArray16Context(Context, &Subst->BacktrackGlyphCount, U16Count))
        {
          QOR_PP_TS__FOR(BacktrackCoverageIndex, 0, Unpacked.BacktrackCount)
          {
            size_t BacktrackCoverageOffset = TSReadU16Unaligned(&Unpacked.BacktrackCoverageOffsets[BacktrackCoverageIndex]);
            TSByteSwapCoverage(Context, QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, BacktrackCoverageOffset));
          }

          QOR_PP_TS__FOR(LookaheadCoverageIndex, 0, Unpacked.LookaheadCount)
          {
            size_t LookaheadCoverageOffset = TSReadU16Unaligned(&Unpacked.LookaheadCoverageOffsets[LookaheadCoverageIndex]);
            TSByteSwapCoverage(Context, QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, LookaheadCoverageOffset));
          }
        }
      }
      break;
      }
    }
  }
}

void TSByteSwapGposLookupSubtable(TSbyteswap_context *Context, TSlookup_list *LookupList, uint16_t LookupType, uint16_t *Base)
{
  if(!TSAddressIsMarked(Context, Base))
  {
    size_t LookupFormat;
    if(TSByteSwap16InPlaceContext(Context, Base, &LookupFormat))
    {
      QOR_PP_TS_DUMPF("  GPOS subtable %u.%llu\n", LookupType, LookupFormat);

      if(TSGposLookupBeginsWithCoverage(LookupType, (uint16_t)LookupFormat))
      {
        size_t CoverageOffset;
        if(TSByteSwap16InPlaceContext(Context, &Base[1], &CoverageOffset))
        {
          TScoverage *Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Base, CoverageOffset);
          TSByteSwapCoverage(Context, Coverage);
        }
      }

      if(!Context->ErrorInCurrentBounds)
      {
        switch(LookupType)
        {
        case 1:
        {
          TSsingle_adjustment_1 *Adjust = (TSsingle_adjustment_1 *)Base;
          size_t Adjust_ValueFormat;
          if(TSByteSwap16InPlaceContext(Context, &Adjust->ValueFormat, &Adjust_ValueFormat))
          {
            if(LookupFormat == 1)
            {
              TSByteSwapValueRecord(Context, Adjust, (uint16_t)Adjust_ValueFormat, QOR_PP_TS__POINTER_AFTER(uint16_t, Adjust));
            }
            else if(LookupFormat == 2)
            {
              TSsingle_adjustment_2 *Adjust2 = (TSsingle_adjustment_2 *)Base;
              size_t Adjust2_RecordCount;
              if(TSByteSwap16InPlaceContext(Context, &Adjust2->RecordCount, &Adjust2_RecordCount))
              {
                uint16_t *At = QOR_PP_TS__POINTER_AFTER(uint16_t, Adjust2);
                QOR_PP_TS__FOR(RecordIndex, 0, Adjust2_RecordCount)
                {
                  TSunpacked_value_record Unpacked = TSByteSwapValueRecord(Context, Adjust2, (uint16_t)Adjust_ValueFormat, At);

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
            TSpair_adjustment_1 *Adjust = (TSpair_adjustment_1 *)Base;
            if(TSByteSwapArray16Context(Context, &Adjust->ValueFormat1, 3))
            {
              size_t Adjust_SetCount = TSReadU16Unaligned(&Adjust->SetCount);

              uint16_t *SetOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Adjust);
              if(TSByteSwapArray16Context(Context, SetOffsets, Adjust_SetCount))
              {
                uint16_t Adjust_ValueFormat1 = TSReadU16Unaligned(&Adjust->ValueFormat1);
                uint16_t Adjust_ValueFormat2 = TSReadU16Unaligned(&Adjust->ValueFormat2);

                size_t Size1 = TSPopCount32(Adjust_ValueFormat1);
                size_t Size2 = TSPopCount32(Adjust_ValueFormat2);
                size_t PairRecordSize = Size1 + Size2 + 1;

                QOR_PP_TS__FOR(SetIndex, 0, Adjust_SetCount)
                {
                  TSpair_set *Set = QOR_PP_TS__POINTER_OFFSET(TSpair_set, Adjust, TSReadU16Unaligned(&SetOffsets[SetIndex]));

                  size_t Set_Count;
                  if(TSByteSwap16InPlaceContext(Context, &Set->Count, &Set_Count))
                  {
                    uint16_t *At = QOR_PP_TS__POINTER_AFTER(uint16_t, Set);

                    QOR_PP_TS__FOR(RecordIndex, 0, Set_Count)
                    {
                      TSpair_value_record *PairRecord = (TSpair_value_record *)(At + RecordIndex * PairRecordSize);

                      if(TSByteSwap16InPlaceContext(Context, &PairRecord->SecondGlyph, 0))
                      {
                        uint16_t *Record = QOR_PP_TS__POINTER_AFTER(uint16_t, PairRecord);

                        TSunpacked_value_record Unpacked1 = TSByteSwapValueRecord(Context, Set, Adjust_ValueFormat1, Record);
                        Record += Unpacked1.Size;
                        TSByteSwapValueRecord(Context, Set, Adjust_ValueFormat2, Record);
                      }
                    }
                  }
                }
              }
            }
          }
          else if(LookupFormat == 2)
          {
            TSpair_adjustment_2 *Adjust = (TSpair_adjustment_2 *)Base;
            TSByteSwapArray16Context(Context, &Adjust->ValueFormat1, 6);

            size_t Adjust_ClassDefinition1Offset = TSReadU16Unaligned(&Adjust->ClassDefinition1Offset);
            size_t Adjust_ClassDefinition2Offset = TSReadU16Unaligned(&Adjust->ClassDefinition2Offset);

            TSByteSwapClassDefinition(Context, QOR_PP_TS__POINTER_OFFSET(uint16_t, Adjust, Adjust_ClassDefinition1Offset));
            TSByteSwapClassDefinition(Context, QOR_PP_TS__POINTER_OFFSET(uint16_t, Adjust, Adjust_ClassDefinition2Offset));

            uint16_t *Records = QOR_PP_TS__POINTER_AFTER(uint16_t, Adjust);

            uint16_t Adjust_ValueFormat1 = TSReadU16Unaligned(&Adjust->ValueFormat1);
            uint16_t Adjust_ValueFormat2 = TSReadU16Unaligned(&Adjust->ValueFormat2);

            size_t Size1 = TSPopCount32(Adjust_ValueFormat1);
            size_t Size2 = TSPopCount32(Adjust_ValueFormat2);

            size_t Adjust_Class1Count = TSReadU16Unaligned(&Adjust->Class1Count);
            size_t Adjust_Class2Count = TSReadU16Unaligned(&Adjust->Class2Count);

            uint16_t *RecordPair = Records;
            QOR_PP_TS__FOR(RecordIndex, 0, Adjust_Class1Count * Adjust_Class2Count)
            {
              TSByteSwapValueRecord(Context, Adjust, Adjust_ValueFormat1, RecordPair);
              RecordPair += Size1;

              TSByteSwapValueRecord(Context, Adjust, Adjust_ValueFormat2, RecordPair);
              RecordPair += Size2;
            }
          }
        } break;

        case 3:
        {
          TScursive_attachment *Adjust = (TScursive_attachment *)Base;
          size_t Adjust_EntryExitCount;
          if(TSByteSwap16InPlaceContext(Context, &Adjust->EntryExitCount, &Adjust_EntryExitCount) &&
             TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Adjust), Adjust_EntryExitCount * 2))
          {
            TSentry_exit *EntryExits = QOR_PP_TS__POINTER_AFTER(TSentry_exit, Adjust);
            QOR_PP_TS__FOR(EntryExitIndex, 0, Adjust_EntryExitCount)
            {
              TSentry_exit *EntryExit = &EntryExits[EntryExitIndex];
              size_t EntryExit_EntryAnchorOffset = TSReadU16Unaligned(&EntryExit->EntryAnchorOffset);
              size_t EntryExit_ExitAnchorOffset = TSReadU16Unaligned(&EntryExit->ExitAnchorOffset);

              if(EntryExit_EntryAnchorOffset)
              {
                TSByteSwapAnchor(Context, QOR_PP_TS__POINTER_OFFSET(TSanchor, Adjust, EntryExit_EntryAnchorOffset));
              }

              if(EntryExit_ExitAnchorOffset)
              {
                TSByteSwapAnchor(Context, QOR_PP_TS__POINTER_OFFSET(TSanchor, Adjust, EntryExit_ExitAnchorOffset));
              }
            }
          }
        } break;

        case 4:
        case 6:
        {
          TSmark_to_base_attachment *Adjust = (TSmark_to_base_attachment *)Base;
          TSByteSwapArray16Context(Context, &Adjust->BaseCoverageOffset, 4);

          TSByteSwapCoverage(Context, QOR_PP_TS__POINTER_OFFSET(TScoverage, Adjust, TSReadU16Unaligned(&Adjust->BaseCoverageOffset)));
          TSByteSwapMarkArray(Context, QOR_PP_TS__POINTER_OFFSET(TSmark_array, Adjust, TSReadU16Unaligned(&Adjust->MarkArrayOffset)));
          TSByteSwapBaseArray(Context, TSReadU16Unaligned(&Adjust->MarkClassCount), QOR_PP_TS__POINTER_OFFSET(TSbase_array, Adjust, TSReadU16Unaligned(&Adjust->BaseArrayOffset)));
        } break;

        case 5:
        {
          TSmark_to_ligature_attachment *Adjust = (TSmark_to_ligature_attachment *)Base;
          TSByteSwapArray16Context(Context, &Adjust->LigatureCoverageOffset, 4);

          TSByteSwapCoverage(Context, QOR_PP_TS__POINTER_OFFSET(TScoverage, Adjust, TSReadU16Unaligned(&Adjust->LigatureCoverageOffset)));
          TSByteSwapMarkArray(Context, QOR_PP_TS__POINTER_OFFSET(TSmark_array, Adjust, TSReadU16Unaligned(&Adjust->MarkArrayOffset)));

          TSligature_array *LigatureArray = QOR_PP_TS__POINTER_OFFSET(TSligature_array, Adjust, TSReadU16Unaligned(&Adjust->LigatureArrayOffset));
          size_t LigatureArray_Count;
          if(TSByteSwap16InPlaceContext(Context, &LigatureArray->Count, &LigatureArray_Count) &&
             TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, LigatureArray), LigatureArray_Count))
          {
            QOR_PP_TS__FOR(AttachIndex, 0, LigatureArray_Count)
            {
              TSligature_attach *Attach = TSGetLigatureAttach(LigatureArray, AttachIndex);

              size_t Attach_Count;
              if(TSByteSwap16InPlaceContext(Context, &Attach->Count, &Attach_Count))
              {
                size_t Adjust_MarkClassCount = TSReadU16Unaligned(&Adjust->MarkClassCount);

                uint16_t *AttachAnchorOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Attach);
                if(TSByteSwapArray16Context(Context, AttachAnchorOffsets, Attach_Count * Adjust_MarkClassCount))
                {
                  QOR_PP_TS__FOR(ComponentIndex, 0, Attach_Count)
                  {
                    QOR_PP_TS__FOR(MarkClass, 0, Adjust_MarkClassCount)
                    {
                      TSanchor *Anchor = TSGetLigatureAttachAnchor(Adjust, Attach, (uint16_t)MarkClass, ComponentIndex);

                      TSByteSwapAnchor(Context, Anchor);
                    }
                  }
                }
              }
            }
          }
        } break;

        case 7:
        {
          TSByteSwapSequenceContextSubtable(Context, Base);
        } break;

        case 8:
        {
          TSByteSwapChainedSequenceContextSubtable(Context, Base);
        } break;

        case 9:
        {
          // @Cleanup: Replace recursion with a loop at the start of this function!
          TSextension *Adjust = (TSextension *)Base;

          size_t Adjust_LookupType;
          size_t Adjust_Offset;
          if(TSByteSwap16InPlaceContext(Context, &Adjust->LookupType, &Adjust_LookupType) &&
             TSByteSwap32InPlaceContext(Context, &Adjust->Offset, &Adjust_Offset))
          {
            TSByteSwapGposLookupSubtable(Context, LookupList, (uint16_t)Adjust_LookupType, QOR_PP_TS__POINTER_OFFSET(uint16_t, Adjust, Adjust_Offset));
          }
        } break;
        }
      }
    }
  }
}

}}//qor::textshaping