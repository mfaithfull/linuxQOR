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

void TSMarkMatrixCoverage(uint32_t *Matrix, size_t TableIndex, size_t TableCount, size_t GlyphCount, TScoverage *Coverage, int SubtableMatrix)
{
  if(Coverage)
  {
    uint16_t Coverage_Format = TSReadU16Unaligned(&Coverage->Format);
    uint16_t Coverage_Count = TSReadU16Unaligned(&Coverage->Count);

    if(Coverage_Format == 1)
    {
      uint16_t *GlyphIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Coverage);

      QOR_PP_TS__FOR(GlyphIndex, 0, Coverage_Count)
      {
        size_t GlyphId = TSReadU16Unaligned(&GlyphIds[GlyphIndex]);
        TSmatrix_index MatrixIndex = SubtableMatrix ?
          TSGlyphLookupSubtableMatrixIndex(TableIndex, TableCount, GlyphId, GlyphCount) :
          TSGlyphLookupMatrixIndex(TableIndex, GlyphId, GlyphCount);

        if(GlyphId < GlyphCount)
        {
          Matrix[MatrixIndex.WordIndex] |= 1u << MatrixIndex.BitIndex;
        }
        // We do not record a font error here, because some test fonts have a Maxp.GlyphCount fixed to 100.
      }
    }
    else if(Coverage_Format == 2)
    {
      TSrange_record *Ranges = QOR_PP_TS__POINTER_AFTER(TSrange_record, Coverage);

      QOR_PP_TS__FOR(RangeIndex, 0, Coverage_Count)
      {
        TSrange_record *Range = &Ranges[RangeIndex];
        size_t Range_StartGlyphId = TSReadU16Unaligned(&Range->StartGlyphId);
        size_t Range_EndGlyphId = TSReadU16Unaligned(&Range->EndGlyphId);

        QOR_PP_TS__FOR(GlyphId, Range_StartGlyphId, Range_EndGlyphId + 1)
        {
          TSmatrix_index MatrixIndex = SubtableMatrix ?
            TSGlyphLookupSubtableMatrixIndex(TableIndex, TableCount, GlyphId, GlyphCount) :
            TSGlyphLookupMatrixIndex(TableIndex, GlyphId, GlyphCount);

          if(GlyphId < GlyphCount)
          {
            Matrix[MatrixIndex.WordIndex] |= 1u << MatrixIndex.BitIndex;
          }
        }
      }
    }
  }
}

void TSMarkMatrixClassDef(uint32_t *Matrix, size_t SubtableIndex, size_t SubtableCount, size_t GlyphCount, uint16_t *ClassDefBase, uint64_t *ClassesIncluded, size_t ClassesIncludedLength)
{
  if(ClassDefBase)
  {
    uint16_t ClassDefFormat = TSReadU16Unaligned(ClassDefBase);

    if(ClassDefFormat == 1)
    {
      TSclass_definition_1 *ClassDef = (TSclass_definition_1 *)ClassDefBase;
      size_t ClassDef_GlyphCount = TSReadU16Unaligned(&ClassDef->GlyphCount);
      size_t ClassDef_StartGlyphId = TSReadU16Unaligned(&ClassDef->StartGlyphId);
      uint16_t *GlyphClasses = QOR_PP_TS__POINTER_AFTER(uint16_t, ClassDef);

      QOR_PP_TS__FOR(GlyphIndex, 0, ClassDef_GlyphCount)
      {
        size_t GlyphId = ClassDef_StartGlyphId + GlyphIndex;
        size_t GlyphClass = TSReadU16Unaligned(&GlyphClasses[GlyphIndex]);

        if((GlyphId >= (ClassesIncludedLength * 64)) ||
           (ClassesIncluded[GlyphClass / 64] & (1ull << (GlyphClass % 64))))
        {
          if(GlyphId < GlyphCount)
          {
            TSmatrix_index SubtableMatrixIndex = TSGlyphLookupSubtableMatrixIndex(SubtableIndex, SubtableCount, GlyphId, GlyphCount);
            Matrix[SubtableMatrixIndex.WordIndex] |= 1u << SubtableMatrixIndex.BitIndex;
          }
        }
      }
    }
    else if(ClassDefFormat == 2)
    {
      TSclass_definition_2 *ClassDef = (TSclass_definition_2 *)ClassDefBase;
      size_t ClassDef_Count = TSReadU16Unaligned(&ClassDef->Count);
      TSclass_range_record *Ranges = QOR_PP_TS__POINTER_AFTER(TSclass_range_record, ClassDef);

      QOR_PP_TS__FOR(RangeIndex, 0, ClassDef_Count)
      {
        TSclass_range_record *Range = &Ranges[RangeIndex];
        size_t RangeClass = TSReadU16Unaligned(&Range->Class);

        if((RangeClass >= (ClassesIncludedLength * 64)) ||
           (ClassesIncluded[RangeClass / 64] & (1ull << (RangeClass % 64))))
        {
          uint16_t Range_StartGlyphId = TSReadU16Unaligned(&Range->StartGlyphId);
          uint16_t Range_EndGlyphId = TSReadU16Unaligned(&Range->EndGlyphId);

          size_t OnePastLastGlyphId = Range_EndGlyphId + 1;
          if(OnePastLastGlyphId > GlyphCount)
          {
            OnePastLastGlyphId = GlyphCount;
          }

          QOR_PP_TS__FOR(GlyphId, Range_StartGlyphId, OnePastLastGlyphId)
          {
            if(GlyphId < GlyphCount)
            {
              TSmatrix_index SubtableMatrixIndex = TSGlyphLookupSubtableMatrixIndex(SubtableIndex, SubtableCount, GlyphId, GlyphCount);
              Matrix[SubtableMatrixIndex.WordIndex] |= 1u << SubtableMatrixIndex.BitIndex;
            }
          }
        }
      }
    }
  }
}

}}//qor::textshaping