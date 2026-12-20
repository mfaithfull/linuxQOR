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

// doc: docs/src/qor/essentials/text/shaping/font/matrix.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../engine/lookup_filter.h"
#include "../font/matrix.h"

namespace qor{ namespace textshaping{

void kbts__MarkMatrixCoverage(kbts_u32 *Matrix, kbts_un TableIndex, kbts_un TableCount, kbts_un GlyphCount, kbts__coverage *Coverage, int SubtableMatrix)
{
  if(Coverage)
  {
    kbts_u16 Coverage_Format = kbts__ReadU16Unaligned(&Coverage->Format);
    kbts_u16 Coverage_Count = kbts__ReadU16Unaligned(&Coverage->Count);

    if(Coverage_Format == 1)
    {
      kbts_u16 *GlyphIds = KBTS__POINTER_AFTER(kbts_u16, Coverage);

      KBTS__FOR(GlyphIndex, 0, Coverage_Count)
      {
        kbts_un GlyphId = kbts__ReadU16Unaligned(&GlyphIds[GlyphIndex]);
        kbts__matrix_index MatrixIndex = SubtableMatrix ?
          kbts__GlyphLookupSubtableMatrixIndex(TableIndex, TableCount, GlyphId, GlyphCount) :
          kbts__GlyphLookupMatrixIndex(TableIndex, GlyphId, GlyphCount);

        if(GlyphId < GlyphCount)
        {
          Matrix[MatrixIndex.WordIndex] |= 1u << MatrixIndex.BitIndex;
        }
        // We do not record a font error here, because some test fonts have a Maxp.GlyphCount fixed to 100.
      }
    }
    else if(Coverage_Format == 2)
    {
      kbts__range_record *Ranges = KBTS__POINTER_AFTER(kbts__range_record, Coverage);

      KBTS__FOR(RangeIndex, 0, Coverage_Count)
      {
        kbts__range_record *Range = &Ranges[RangeIndex];
        kbts_un Range_StartGlyphId = kbts__ReadU16Unaligned(&Range->StartGlyphId);
        kbts_un Range_EndGlyphId = kbts__ReadU16Unaligned(&Range->EndGlyphId);

        KBTS__FOR(GlyphId, Range_StartGlyphId, Range_EndGlyphId + 1)
        {
          kbts__matrix_index MatrixIndex = SubtableMatrix ?
            kbts__GlyphLookupSubtableMatrixIndex(TableIndex, TableCount, GlyphId, GlyphCount) :
            kbts__GlyphLookupMatrixIndex(TableIndex, GlyphId, GlyphCount);

          if(GlyphId < GlyphCount)
          {
            Matrix[MatrixIndex.WordIndex] |= 1u << MatrixIndex.BitIndex;
          }
        }
      }
    }
  }
}

void kbts__MarkMatrixClassDef(kbts_u32 *Matrix, kbts_un SubtableIndex, kbts_un SubtableCount, kbts_un GlyphCount, kbts_u16 *ClassDefBase, kbts_u64 *ClassesIncluded, kbts_un ClassesIncludedLength)
{
  if(ClassDefBase)
  {
    kbts_u16 ClassDefFormat = kbts__ReadU16Unaligned(ClassDefBase);

    if(ClassDefFormat == 1)
    {
      kbts__class_definition_1 *ClassDef = (kbts__class_definition_1 *)ClassDefBase;
      kbts_un ClassDef_GlyphCount = kbts__ReadU16Unaligned(&ClassDef->GlyphCount);
      kbts_un ClassDef_StartGlyphId = kbts__ReadU16Unaligned(&ClassDef->StartGlyphId);
      kbts_u16 *GlyphClasses = KBTS__POINTER_AFTER(kbts_u16, ClassDef);

      KBTS__FOR(GlyphIndex, 0, ClassDef_GlyphCount)
      {
        kbts_un GlyphId = ClassDef_StartGlyphId + GlyphIndex;
        kbts_un GlyphClass = kbts__ReadU16Unaligned(&GlyphClasses[GlyphIndex]);

        if((GlyphId >= (ClassesIncludedLength * 64)) ||
           (ClassesIncluded[GlyphClass / 64] & (1ull << (GlyphClass % 64))))
        {
          if(GlyphId < GlyphCount)
          {
            kbts__matrix_index SubtableMatrixIndex = kbts__GlyphLookupSubtableMatrixIndex(SubtableIndex, SubtableCount, GlyphId, GlyphCount);
            Matrix[SubtableMatrixIndex.WordIndex] |= 1u << SubtableMatrixIndex.BitIndex;
          }
        }
      }
    }
    else if(ClassDefFormat == 2)
    {
      kbts__class_definition_2 *ClassDef = (kbts__class_definition_2 *)ClassDefBase;
      kbts_un ClassDef_Count = kbts__ReadU16Unaligned(&ClassDef->Count);
      kbts__class_range_record *Ranges = KBTS__POINTER_AFTER(kbts__class_range_record, ClassDef);

      KBTS__FOR(RangeIndex, 0, ClassDef_Count)
      {
        kbts__class_range_record *Range = &Ranges[RangeIndex];
        kbts_un RangeClass = kbts__ReadU16Unaligned(&Range->Class);

        if((RangeClass >= (ClassesIncludedLength * 64)) ||
           (ClassesIncluded[RangeClass / 64] & (1ull << (RangeClass % 64))))
        {
          kbts_u16 Range_StartGlyphId = kbts__ReadU16Unaligned(&Range->StartGlyphId);
          kbts_u16 Range_EndGlyphId = kbts__ReadU16Unaligned(&Range->EndGlyphId);

          kbts_un OnePastLastGlyphId = Range_EndGlyphId + 1;
          if(OnePastLastGlyphId > GlyphCount)
          {
            OnePastLastGlyphId = GlyphCount;
          }

          KBTS__FOR(GlyphId, Range_StartGlyphId, OnePastLastGlyphId)
          {
            if(GlyphId < GlyphCount)
            {
              kbts__matrix_index SubtableMatrixIndex = kbts__GlyphLookupSubtableMatrixIndex(SubtableIndex, SubtableCount, GlyphId, GlyphCount);
              Matrix[SubtableMatrixIndex.WordIndex] |= 1u << SubtableMatrixIndex.BitIndex;
            }
          }
        }
      }
    }
  }
}

}}//qor::textshaping