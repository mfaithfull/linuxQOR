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

// doc: docs/src/qor/essentials/text/shaping/font/ttf_classdef.md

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

namespace qor{ namespace textshaping{

#ifdef QOR_PP_TS_DUMP
void TSDumpClassDefinition(uint16_t *Base)
{
  uint16_t Format = TSReadU16Unaligned(Base);
  if(Format == 1)
  {
    TSclass_definition_1 *ClassDef = (TSclass_definition_1 *)Base;
    uint16_t *ClassValues = QOR_PP_TS__POINTER_AFTER(uint16_t, ClassDef);
    size_t ClassDef_GlyphCount = TSReadU16Unaligned(&ClassDef->GlyphCount);

    QOR_PP_TS__FOR(GlyphIndex, 0, ClassDef_GlyphCount)
    {
      QOR_PP_TS_DUMPF("%llx -> %u\n", TSReadU16Unaligned(&ClassDef->StartGlyphId) + GlyphIndex, TSReadU16Unaligned(&ClassValues[GlyphIndex]));
    }
  }
  else if(Format == 2)
  {
    TSclass_definition_2 *ClassDef = (TSclass_definition_2 *)Base;
    TSclass_range_record *Ranges = QOR_PP_TS__POINTER_AFTER(TSclass_range_record, ClassDef);
    size_t ClassDef_Count = TSReadU16Unaligned(&ClassDef->Count);
    QOR_PP_TS__FOR(RangeIndex, 0, ClassDef_Count)
    {
      TSclass_range_record *Range = &Ranges[RangeIndex];

      QOR_PP_TS_DUMPF("[%x..%x] -> %u\n", TSReadU16Unaligned(&Range->StartGlyphId), TSReadU16Unaligned(&Range->EndGlyphId), TSReadU16Unaligned(&Range->Class));
    }
  }
}
#endif

void TSByteSwapClassDefinition(TSbyteswap_context *Context, uint16_t *Base)
{
  if(!TSAddressIsMarked(Context, Base))
  {
    size_t Format;
    if(TSByteSwap16InPlaceContext(Context, Base, &Format))
    {
      if(Format == 1)
      {
        TSclass_definition_1 *ClassDef = (TSclass_definition_1 *)Base;
        if(TSByteSwapArray16Context(Context, &ClassDef->StartGlyphId, 2))
        {
          TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, ClassDef), TSReadU16Unaligned(&ClassDef->GlyphCount));
        }
      }
      else if(Format == 2)
      {
        TSclass_definition_2 *ClassDef = (TSclass_definition_2 *)Base;
        size_t ClassDef_Count;
        if(TSByteSwap16InPlaceContext(Context, &ClassDef->Count, &ClassDef_Count))
        {
          TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, ClassDef), ClassDef_Count * 3);
        }
      }
    }
  }
}

TSglyph_class_from_table_result TSGlyphClassFromTable(uint16_t *ClassDefinitionBase, size_t Id)
{
  TSglyph_class_from_table_result Result = QOR_PP_TS__ZERO;

  // From the Microsoft docs:
  //   There is one offset to a ChainedClassSequenceRuleSet subtable for each class defined in the input sequence
  //   class definition table. The offsets are listed in class value order.
  //   This means that we do not actually care what the class _values_ are. We only care about the classes' relative
  //   values.
  // Also from the Microsoft docs, about class definition tables:
  //   A class definition table (ClassDef) assigns glyphs into classes, beginning with Class 1, then Class 2, and so
  //   on. All glyphs not assigned to a class fall into Class 0.
  // So, we should be able to pretty reliably just subtract 1 from the class to get.
  uint16_t Format = TSReadU16Unaligned(ClassDefinitionBase);
  if(Format == 1)
  {
    QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(GlyphClassFromTable1);
    TSclass_definition_1 *ClassDef = (TSclass_definition_1 *)ClassDefinitionBase;
    uint16_t *GlyphClasses = QOR_PP_TS__POINTER_AFTER(uint16_t, ClassDef);

    size_t Offset = Id - TSReadU16Unaligned(&ClassDef->StartGlyphId);
    if(Offset < TSReadU16Unaligned(&ClassDef->GlyphCount))
    {
      Result.Class = TSReadU16Unaligned(&GlyphClasses[Offset]);
      Result.Found = 1;
    }
    QOR_PP_TS_INSTRUMENT_BLOCK_END(GlyphClassFromTable1);
  }
  else if(Format == 2)
  {
    TSclass_definition_2 *ClassDef = (TSclass_definition_2 *)ClassDefinitionBase;
    TSclass_range_record *Ranges = QOR_PP_TS__POINTER_AFTER(TSclass_range_record, ClassDef);

    size_t RangeCount = TSReadU16Unaligned(&ClassDef->Count);
    if(RangeCount)
    {
      while(RangeCount > 1)
      {
        size_t HalfCount = RangeCount / 2;
        Ranges = (TSReadU16Unaligned(&Ranges[HalfCount - 1].EndGlyphId) < Id) ? (Ranges + HalfCount) : Ranges;
        RangeCount -= HalfCount;
      }

      if((Id >= TSReadU16Unaligned(&Ranges->StartGlyphId)) &&
         (Id <= TSReadU16Unaligned(&Ranges->EndGlyphId)))
      {
        Result.Class = TSReadU16Unaligned(&Ranges->Class);
        Result.Found = 1;
      }
    }
  }

  return Result;
}

TScover_glyph_result TSCoverGlyph(TScoverage *Coverage, uint16_t GlyphId)
{
  QOR_PP_TS_INSTRUMENT_FUNCTION_BEGIN;
  TScover_glyph_result Result = QOR_PP_TS__ZERO;

  size_t Count = TSReadU16Unaligned(&Coverage->Count);

  if(Count)
  {
    uint16_t Format = TSReadU16Unaligned(&Coverage->Format);

    if(Format == 1)
    {
      uint16_t *GlyphIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Coverage);

      while(Count > 1)
      {
        size_t HalfCount = Count / 2;
        GlyphIds = (TSReadU16Unaligned(&GlyphIds[HalfCount - 1]) < GlyphId) ? (GlyphIds + HalfCount) : GlyphIds;
        Count -= HalfCount;
      }

      if(GlyphId == TSReadU16Unaligned(GlyphIds))
      {
        Result.Valid = 1;
        Result.Index = (uint32_t)(GlyphIds - QOR_PP_TS__POINTER_AFTER(uint16_t, Coverage));
      }
    }
    else if(Format == 2)
    {
      TSrange_record *Ranges = QOR_PP_TS__POINTER_AFTER(TSrange_record, Coverage);

      while(Count > 1)
      {
        size_t HalfCount = Count / 2;
        Ranges = (TSReadU16Unaligned(&Ranges[HalfCount - 1].EndGlyphId) < GlyphId) ? (Ranges + HalfCount) : Ranges;
        Count -= HalfCount;
      }

      if((GlyphId >= TSReadU16Unaligned(&Ranges->StartGlyphId)) &&
         (GlyphId <= TSReadU16Unaligned(&Ranges->EndGlyphId)))
      {
        Result.Valid = 1;
        Result.Index = TSReadU16Unaligned(&Ranges->StartCoverageIndex) + GlyphId - TSReadU16Unaligned(&Ranges->StartGlyphId);
      }
    }
  }

  QOR_PP_TS_INSTRUMENT_FUNCTION_END;
  return Result;
}

void TSByteSwapSequenceContextSubtable(TSbyteswap_context *Context, uint16_t *Base)
{
  uint16_t Format = TSReadU16Unaligned(Base);

  if(Format == 1)
  {
    TSsequence_context_1 *Subst = (TSsequence_context_1 *)Base;
    size_t Subst_SeqRuleSetCount;
    if(TSByteSwap16InPlaceContext(Context, &Subst->SeqRuleSetCount, &Subst_SeqRuleSetCount) &&
       TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Subst), Subst_SeqRuleSetCount))
    {
      QOR_PP_TS__FOR(SetIndex, 0, Subst_SeqRuleSetCount)
      {
        TSsequence_rule_set *Set = TSGetSequenceRuleSet(Subst, SetIndex);

        if(Set)
        {
          size_t SetRuleCount;
          if(TSByteSwap16InPlaceContext(Context, &Set->Count, &SetRuleCount) &&
             TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Set), SetRuleCount))
          {
            QOR_PP_TS__FOR(RuleIndex, 0, SetRuleCount)
            {
              TSsequence_rule *Rule = TSGetSequenceRule(Set, RuleIndex);

              if(TSByteSwapArray16Context(Context, &Rule->GlyphCount, 2))
              {
                size_t Rule_GlyphCount = TSReadU16Unaligned(&Rule->GlyphCount);
                size_t Rule_SequenceLookupCount = TSReadU16Unaligned(&Rule->SequenceLookupCount);
                TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Rule), Rule_GlyphCount - 1 + Rule_SequenceLookupCount * 2);
              }
            }
          }
        }
      }
    }
  }
  else if(Format == 2)
  {
    TSsequence_context_2 *Subst = (TSsequence_context_2 *)Base;
    if(TSByteSwapArray16Context(Context, &Subst->ClassDefOffset, 2))
    {
      size_t Subst_ClassSequenceRuleSetCount = TSReadU16Unaligned(&Subst->ClassSequenceRuleSetCount);
      if(TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Subst), Subst_ClassSequenceRuleSetCount))
      {
        size_t Subst_ClassDefOffset = TSReadU16Unaligned(&Subst->ClassDefOffset);
        uint16_t *ClassDefBase = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, Subst_ClassDefOffset);
        TSByteSwapClassDefinition(Context, ClassDefBase);

        if(!Context->ErrorInCurrentBounds)
        {
          QOR_PP_TS__FOR(SetIndex, 0, Subst_ClassSequenceRuleSetCount)
          {
            TSclass_sequence_rule_set *Set = TSGetClassSequenceRuleSet(Subst, SetIndex);

            if(Set)
            {
              size_t Set_Count;
              if(TSByteSwap16InPlaceContext(Context, &Set->Count, &Set_Count) &&
                 TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Set), Set_Count))
              {
                QOR_PP_TS__FOR(RuleIndex, 0, Set_Count)
                {
                  TSclass_sequence_rule *Rule = TSGetClassSequenceRule(Set, RuleIndex);

                  if(TSByteSwapArray16Context(Context, &Rule->GlyphCount, 2))
                  {
                    size_t Rule_GlyphCount = TSReadU16Unaligned(&Rule->GlyphCount);
                    size_t Rule_SequenceLookupCount = TSReadU16Unaligned(&Rule->SequenceLookupCount);

                    TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Rule), Rule_GlyphCount - 1 + 2 * Rule_SequenceLookupCount);
                  }
                }
              }
            }
          }

          #ifdef QOR_PP_TS_DUMP
          if(!Context->ErrorInCurrentBounds)
          {
            TSDumpClassDefinition(ClassDefBase);
            QOR_PP_TS__FOR(SetIndex, 0, Subst_ClassSequenceRuleSetCount)
            {
              TSclass_sequence_rule_set *Set = TSGetClassSequenceRuleSet(Subst, SetIndex);

              if(Set)
              {
                size_t Set_Count = TSReadU16Unaligned(&Set->Count);

                QOR_PP_TS__FOR(RuleIndex, 0, Set_Count)
                {
                  TSclass_sequence_rule *Rule = TSGetClassSequenceRule(Set, RuleIndex);
                  uint16_t *InputSequence = QOR_PP_TS__POINTER_AFTER(uint16_t, Rule);
                  size_t Rule_GlyphCount = TSReadU16Unaligned(&Rule->GlyphCount);
                  TSsequence_lookup_record *Records = (TSsequence_lookup_record *)(InputSequence + Rule_GlyphCount - 1);
                  QOR_PP_TS_DUMPF("Input: [");
                  QOR_PP_TS__FOR(GlyphIndex, 1, Rule_GlyphCount)
                  {
                    QOR_PP_TS_DUMPF(", %x", TSReadU16Unaligned(&InputSequence[GlyphIndex - 1]));
                  }
                  QOR_PP_TS_DUMPF("]\nRecords: [");
                  size_t Rule_SequenceLookupCount = TSReadU16Unaligned(&Rule->SequenceLookupCount);
                  QOR_PP_TS__FOR(RecordIndex, 0, Rule_SequenceLookupCount)
                  {
                    TSsequence_lookup_record *Record = &Records[RecordIndex];
                    if(RecordIndex) QOR_PP_TS_DUMPF(", ");
                    QOR_PP_TS_DUMPF("%u@%u", TSReadU16Unaligned(&Record->LookupListIndex), TSReadU16Unaligned(&Record->SequenceIndex));
                  }
                  QOR_PP_TS_DUMPF("]\n");
                }
              }
            }
          }
          #endif
        }
      }
    }
  }
  else if(Format == 3)
  {
    TSsequence_context_3 *Subst = (TSsequence_context_3 *)Base;
    if(TSByteSwapArray16Context(Context, &Subst->GlyphCount, 2))
    {
      size_t Subst_GlyphCount = TSReadU16Unaligned(&Subst->GlyphCount);
      size_t Subst_SequenceLookupCount = TSReadU16Unaligned(&Subst->SequenceLookupCount);

      uint16_t *CoverageOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
      if(TSByteSwapArray16Context(Context, CoverageOffsets, Subst_GlyphCount + 2 * Subst_SequenceLookupCount))
      {
        QOR_PP_TS__FOR(CoverageIndex, 0, Subst_GlyphCount)
        {
          TScoverage *Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&CoverageOffsets[CoverageIndex]));

          TSByteSwapCoverage(Context, Coverage);
        }
      }
    }
  }
}

}}//qor::textshaping