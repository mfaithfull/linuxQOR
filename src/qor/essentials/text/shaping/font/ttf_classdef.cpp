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

#ifdef KBTS_DUMP
void kbts__DumpClassDefinition(kbts_u16 *Base)
{
  kbts_u16 Format = kbts__ReadU16Unaligned(Base);
  if(Format == 1)
  {
    kbts__class_definition_1 *ClassDef = (kbts__class_definition_1 *)Base;
    kbts_u16 *ClassValues = KBTS__POINTER_AFTER(kbts_u16, ClassDef);
    kbts_un ClassDef_GlyphCount = kbts__ReadU16Unaligned(&ClassDef->GlyphCount);

    KBTS__FOR(GlyphIndex, 0, ClassDef_GlyphCount)
    {
      KBTS_DUMPF("%llx -> %u\n", kbts__ReadU16Unaligned(&ClassDef->StartGlyphId) + GlyphIndex, kbts__ReadU16Unaligned(&ClassValues[GlyphIndex]));
    }
  }
  else if(Format == 2)
  {
    kbts__class_definition_2 *ClassDef = (kbts__class_definition_2 *)Base;
    kbts__class_range_record *Ranges = KBTS__POINTER_AFTER(kbts__class_range_record, ClassDef);
    kbts_un ClassDef_Count = kbts__ReadU16Unaligned(&ClassDef->Count);
    KBTS__FOR(RangeIndex, 0, ClassDef_Count)
    {
      kbts__class_range_record *Range = &Ranges[RangeIndex];

      KBTS_DUMPF("[%x..%x] -> %u\n", kbts__ReadU16Unaligned(&Range->StartGlyphId), kbts__ReadU16Unaligned(&Range->EndGlyphId), kbts__ReadU16Unaligned(&Range->Class));
    }
  }
}
#endif

void kbts__ByteSwapClassDefinition(kbts__byteswap_context *Context, kbts_u16 *Base)
{
  if(!kbts__AddressIsMarked(Context, Base))
  {
    kbts_un Format;
    if(kbts__ByteSwap16InPlaceContext(Context, Base, &Format))
    {
      if(Format == 1)
      {
        kbts__class_definition_1 *ClassDef = (kbts__class_definition_1 *)Base;
        if(kbts__ByteSwapArray16Context(Context, &ClassDef->StartGlyphId, 2))
        {
          kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, ClassDef), kbts__ReadU16Unaligned(&ClassDef->GlyphCount));
        }
      }
      else if(Format == 2)
      {
        kbts__class_definition_2 *ClassDef = (kbts__class_definition_2 *)Base;
        kbts_un ClassDef_Count;
        if(kbts__ByteSwap16InPlaceContext(Context, &ClassDef->Count, &ClassDef_Count))
        {
          kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, ClassDef), ClassDef_Count * 3);
        }
      }
    }
  }
}

kbts__glyph_class_from_table_result kbts__GlyphClassFromTable(kbts_u16 *ClassDefinitionBase, kbts_un Id)
{
  kbts__glyph_class_from_table_result Result = KBTS__ZERO;

  // From the Microsoft docs:
  //   There is one offset to a ChainedClassSequenceRuleSet subtable for each class defined in the input sequence
  //   class definition table. The offsets are listed in class value order.
  //   This means that we do not actually care what the class _values_ are. We only care about the classes' relative
  //   values.
  // Also from the Microsoft docs, about class definition tables:
  //   A class definition table (ClassDef) assigns glyphs into classes, beginning with Class 1, then Class 2, and so
  //   on. All glyphs not assigned to a class fall into Class 0.
  // So, we should be able to pretty reliably just subtract 1 from the class to get.
  kbts_u16 Format = kbts__ReadU16Unaligned(ClassDefinitionBase);
  if(Format == 1)
  {
    KBTS_INSTRUMENT_BLOCK_BEGIN(GlyphClassFromTable1);
    kbts__class_definition_1 *ClassDef = (kbts__class_definition_1 *)ClassDefinitionBase;
    kbts_u16 *GlyphClasses = KBTS__POINTER_AFTER(kbts_u16, ClassDef);

    kbts_un Offset = Id - kbts__ReadU16Unaligned(&ClassDef->StartGlyphId);
    if(Offset < kbts__ReadU16Unaligned(&ClassDef->GlyphCount))
    {
      Result.Class = kbts__ReadU16Unaligned(&GlyphClasses[Offset]);
      Result.Found = 1;
    }
    KBTS_INSTRUMENT_BLOCK_END(GlyphClassFromTable1);
  }
  else if(Format == 2)
  {
    kbts__class_definition_2 *ClassDef = (kbts__class_definition_2 *)ClassDefinitionBase;
    kbts__class_range_record *Ranges = KBTS__POINTER_AFTER(kbts__class_range_record, ClassDef);

    kbts_un RangeCount = kbts__ReadU16Unaligned(&ClassDef->Count);
    if(RangeCount)
    {
      while(RangeCount > 1)
      {
        kbts_un HalfCount = RangeCount / 2;
        Ranges = (kbts__ReadU16Unaligned(&Ranges[HalfCount - 1].EndGlyphId) < Id) ? (Ranges + HalfCount) : Ranges;
        RangeCount -= HalfCount;
      }

      if((Id >= kbts__ReadU16Unaligned(&Ranges->StartGlyphId)) &&
         (Id <= kbts__ReadU16Unaligned(&Ranges->EndGlyphId)))
      {
        Result.Class = kbts__ReadU16Unaligned(&Ranges->Class);
        Result.Found = 1;
      }
    }
  }

  return Result;
}

kbts__cover_glyph_result kbts__CoverGlyph(kbts__coverage *Coverage, kbts_u16 GlyphId)
{
  KBTS_INSTRUMENT_FUNCTION_BEGIN;
  kbts__cover_glyph_result Result = KBTS__ZERO;

  kbts_un Count = kbts__ReadU16Unaligned(&Coverage->Count);

  if(Count)
  {
    kbts_u16 Format = kbts__ReadU16Unaligned(&Coverage->Format);

    if(Format == 1)
    {
      kbts_u16 *GlyphIds = KBTS__POINTER_AFTER(kbts_u16, Coverage);

      while(Count > 1)
      {
        kbts_un HalfCount = Count / 2;
        GlyphIds = (kbts__ReadU16Unaligned(&GlyphIds[HalfCount - 1]) < GlyphId) ? (GlyphIds + HalfCount) : GlyphIds;
        Count -= HalfCount;
      }

      if(GlyphId == kbts__ReadU16Unaligned(GlyphIds))
      {
        Result.Valid = 1;
        Result.Index = (kbts_u32)(GlyphIds - KBTS__POINTER_AFTER(kbts_u16, Coverage));
      }
    }
    else if(Format == 2)
    {
      kbts__range_record *Ranges = KBTS__POINTER_AFTER(kbts__range_record, Coverage);

      while(Count > 1)
      {
        kbts_un HalfCount = Count / 2;
        Ranges = (kbts__ReadU16Unaligned(&Ranges[HalfCount - 1].EndGlyphId) < GlyphId) ? (Ranges + HalfCount) : Ranges;
        Count -= HalfCount;
      }

      if((GlyphId >= kbts__ReadU16Unaligned(&Ranges->StartGlyphId)) &&
         (GlyphId <= kbts__ReadU16Unaligned(&Ranges->EndGlyphId)))
      {
        Result.Valid = 1;
        Result.Index = kbts__ReadU16Unaligned(&Ranges->StartCoverageIndex) + GlyphId - kbts__ReadU16Unaligned(&Ranges->StartGlyphId);
      }
    }
  }

  KBTS_INSTRUMENT_FUNCTION_END;
  return Result;
}

void kbts__ByteSwapSequenceContextSubtable(kbts__byteswap_context *Context, kbts_u16 *Base)
{
  kbts_u16 Format = kbts__ReadU16Unaligned(Base);

  if(Format == 1)
  {
    kbts__sequence_context_1 *Subst = (kbts__sequence_context_1 *)Base;
    kbts_un Subst_SeqRuleSetCount;
    if(kbts__ByteSwap16InPlaceContext(Context, &Subst->SeqRuleSetCount, &Subst_SeqRuleSetCount) &&
       kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Subst), Subst_SeqRuleSetCount))
    {
      KBTS__FOR(SetIndex, 0, Subst_SeqRuleSetCount)
      {
        kbts__sequence_rule_set *Set = kbts__GetSequenceRuleSet(Subst, SetIndex);

        if(Set)
        {
          kbts_un SetRuleCount;
          if(kbts__ByteSwap16InPlaceContext(Context, &Set->Count, &SetRuleCount) &&
             kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Set), SetRuleCount))
          {
            KBTS__FOR(RuleIndex, 0, SetRuleCount)
            {
              kbts__sequence_rule *Rule = kbts__GetSequenceRule(Set, RuleIndex);

              if(kbts__ByteSwapArray16Context(Context, &Rule->GlyphCount, 2))
              {
                kbts_un Rule_GlyphCount = kbts__ReadU16Unaligned(&Rule->GlyphCount);
                kbts_un Rule_SequenceLookupCount = kbts__ReadU16Unaligned(&Rule->SequenceLookupCount);
                kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Rule), Rule_GlyphCount - 1 + Rule_SequenceLookupCount * 2);
              }
            }
          }
        }
      }
    }
  }
  else if(Format == 2)
  {
    kbts__sequence_context_2 *Subst = (kbts__sequence_context_2 *)Base;
    if(kbts__ByteSwapArray16Context(Context, &Subst->ClassDefOffset, 2))
    {
      kbts_un Subst_ClassSequenceRuleSetCount = kbts__ReadU16Unaligned(&Subst->ClassSequenceRuleSetCount);
      if(kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Subst), Subst_ClassSequenceRuleSetCount))
      {
        kbts_un Subst_ClassDefOffset = kbts__ReadU16Unaligned(&Subst->ClassDefOffset);
        kbts_u16 *ClassDefBase = KBTS__POINTER_OFFSET(kbts_u16, Subst, Subst_ClassDefOffset);
        kbts__ByteSwapClassDefinition(Context, ClassDefBase);

        if(!Context->ErrorInCurrentBounds)
        {
          KBTS__FOR(SetIndex, 0, Subst_ClassSequenceRuleSetCount)
          {
            kbts__class_sequence_rule_set *Set = kbts__GetClassSequenceRuleSet(Subst, SetIndex);

            if(Set)
            {
              kbts_un Set_Count;
              if(kbts__ByteSwap16InPlaceContext(Context, &Set->Count, &Set_Count) &&
                 kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Set), Set_Count))
              {
                KBTS__FOR(RuleIndex, 0, Set_Count)
                {
                  kbts__class_sequence_rule *Rule = kbts__GetClassSequenceRule(Set, RuleIndex);

                  if(kbts__ByteSwapArray16Context(Context, &Rule->GlyphCount, 2))
                  {
                    kbts_un Rule_GlyphCount = kbts__ReadU16Unaligned(&Rule->GlyphCount);
                    kbts_un Rule_SequenceLookupCount = kbts__ReadU16Unaligned(&Rule->SequenceLookupCount);

                    kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Rule), Rule_GlyphCount - 1 + 2 * Rule_SequenceLookupCount);
                  }
                }
              }
            }
          }

          #ifdef KBTS_DUMP
          if(!Context->ErrorInCurrentBounds)
          {
            kbts__DumpClassDefinition(ClassDefBase);
            KBTS__FOR(SetIndex, 0, Subst_ClassSequenceRuleSetCount)
            {
              kbts__class_sequence_rule_set *Set = kbts__GetClassSequenceRuleSet(Subst, SetIndex);

              if(Set)
              {
                kbts_un Set_Count = kbts__ReadU16Unaligned(&Set->Count);

                KBTS__FOR(RuleIndex, 0, Set_Count)
                {
                  kbts__class_sequence_rule *Rule = kbts__GetClassSequenceRule(Set, RuleIndex);
                  kbts_u16 *InputSequence = KBTS__POINTER_AFTER(kbts_u16, Rule);
                  kbts_un Rule_GlyphCount = kbts__ReadU16Unaligned(&Rule->GlyphCount);
                  kbts__sequence_lookup_record *Records = (kbts__sequence_lookup_record *)(InputSequence + Rule_GlyphCount - 1);
                  KBTS_DUMPF("Input: [");
                  KBTS__FOR(GlyphIndex, 1, Rule_GlyphCount)
                  {
                    KBTS_DUMPF(", %x", kbts__ReadU16Unaligned(&InputSequence[GlyphIndex - 1]));
                  }
                  KBTS_DUMPF("]\nRecords: [");
                  kbts_un Rule_SequenceLookupCount = kbts__ReadU16Unaligned(&Rule->SequenceLookupCount);
                  KBTS__FOR(RecordIndex, 0, Rule_SequenceLookupCount)
                  {
                    kbts__sequence_lookup_record *Record = &Records[RecordIndex];
                    if(RecordIndex) KBTS_DUMPF(", ");
                    KBTS_DUMPF("%u@%u", kbts__ReadU16Unaligned(&Record->LookupListIndex), kbts__ReadU16Unaligned(&Record->SequenceIndex));
                  }
                  KBTS_DUMPF("]\n");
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
    kbts__sequence_context_3 *Subst = (kbts__sequence_context_3 *)Base;
    if(kbts__ByteSwapArray16Context(Context, &Subst->GlyphCount, 2))
    {
      kbts_un Subst_GlyphCount = kbts__ReadU16Unaligned(&Subst->GlyphCount);
      kbts_un Subst_SequenceLookupCount = kbts__ReadU16Unaligned(&Subst->SequenceLookupCount);

      kbts_u16 *CoverageOffsets = KBTS__POINTER_AFTER(kbts_u16, Subst);
      if(kbts__ByteSwapArray16Context(Context, CoverageOffsets, Subst_GlyphCount + 2 * Subst_SequenceLookupCount))
      {
        KBTS__FOR(CoverageIndex, 0, Subst_GlyphCount)
        {
          kbts__coverage *Coverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&CoverageOffsets[CoverageIndex]));

          kbts__ByteSwapCoverage(Context, Coverage);
        }
      }
    }
  }
}

}}//qor::textshaping