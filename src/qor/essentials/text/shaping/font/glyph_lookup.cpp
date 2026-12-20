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

// doc: docs/src/qor/essentials/text/shaping/font/glyph_lookup.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../ucd/tables.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/blob.h"
#include "../font/glyph_lookup.h"

namespace qor{ namespace textshaping{

int TS_CodepointToGlyphId(TS_font *Font, int ICodepoint)
{
  int Result = ICodepoint;

  if(TS_FontIsValid(Font))
  {
    Result = 0;
    uint32_t Codepoint = (uint32_t)ICodepoint;
    uint16_t *CmapBase = Font->Cmap;

    if(CmapBase)
    {
      uint16_t CmapFormat = TSReadU16Unaligned(CmapBase);
      switch(CmapFormat)
      {
      case 0:
      {
        TScmap_0 *Cmap0 = (TScmap_0 *)CmapBase;

        if((size_t)Codepoint < QOR_PP_TS__ARRAY_LENGTH(Cmap0->GlyphIdArray))
        {
          Result = Cmap0->GlyphIdArray[Codepoint];
        }
      } break;

      case 2:
      {
        TScmap_2 *Cmap2 = (TScmap_2 *)CmapBase;
        TSsub_header *SubHeaders = QOR_PP_TS__POINTER_AFTER(TSsub_header, Cmap2);

        uint32_t High = (Codepoint >> 8) & 0xFF;

        if(!(Codepoint & 0xFF00))
        {
          High = Codepoint & 0xFF;
        }

        // The Microsoft documentation doesn't mention that the SubHeaderKeys are indices multiplied by 8, for some
        // reason..! The Apple documentation does.
        uint16_t SubHeaderIndex = TSReadU16Unaligned(&Cmap2->SubHeaderKeys[High]) / 8;
        TSsub_header *SubHeader = &SubHeaders[SubHeaderIndex];

        if(!SubHeaderIndex)
        {
          // With SubHeader 0, we only use the first byte.
          Codepoint = High;
        }
        else
        {
          Codepoint = Codepoint & 0xFF;
        }

        uint32_t Offset = Codepoint - TSReadU16Unaligned(&SubHeader->FirstCode);
        if(Offset < TSReadU16Unaligned(&SubHeader->EntryCount))
        {
          uint16_t *GlyphIds = QOR_PP_TS__POINTER_OFFSET(uint16_t, &SubHeader->IdRangeOffset, TSReadU16Unaligned(&SubHeader->IdRangeOffset));
          size_t GlyphId = TSReadU16Unaligned(&GlyphIds[Offset]);

          if(GlyphId)
          {
            GlyphId += TSReadS16Unaligned(&SubHeader->IdDelta);
          }

          Result = (uint16_t)GlyphId;
        }
      } break;

      case 4:
      {
        TScmap_4 *Cmap4 = (TScmap_4 *)CmapBase;
        size_t SegmentCount = TSReadU16Unaligned(&Cmap4->SegmentCountTimesTwo) / 2;

        if(SegmentCount)
        {
          uint16_t *EndCodes = QOR_PP_TS__POINTER_AFTER(uint16_t, Cmap4);
          uint16_t *StartCodes = EndCodes + SegmentCount + 1;
          int16_t *IdDeltas = (int16_t *)(StartCodes + SegmentCount);
          uint16_t *IdRangeOffsets = (uint16_t *)(IdDeltas + SegmentCount);
          size_t SegmentIndexOffset = 0;

          while(SegmentCount > 1)
          {
            size_t HalfCount = SegmentCount / 2;
            SegmentIndexOffset = (TSReadU16Unaligned(&EndCodes[SegmentIndexOffset + HalfCount - 1]) < Codepoint) ? (SegmentIndexOffset + HalfCount) : SegmentIndexOffset;
            SegmentCount -= HalfCount;
          }

          uint16_t Start = TSReadU16Unaligned(&StartCodes[SegmentIndexOffset]);
          if((Codepoint >= Start) && (Codepoint <= TSReadU16Unaligned(&EndCodes[SegmentIndexOffset])))
          {
            int16_t Delta = TSReadS16Unaligned(&IdDeltas[SegmentIndexOffset]);
            uint16_t RangeOffset = TSReadU16Unaligned(&IdRangeOffsets[SegmentIndexOffset]);

            uint16_t GlyphId = (uint16_t)Delta;
            if(RangeOffset)
            {
              GlyphId += *(&IdRangeOffsets[SegmentIndexOffset] + (Codepoint - Start) + RangeOffset / 2);
            }
            else
            {
              GlyphId += (uint16_t)(Codepoint);
            }
            Result = GlyphId;
          }
        }
      } break;

      case 6:
      {
        TScmap_6 *Cmap6 = (TScmap_6 *)CmapBase;
        uint16_t *GlyphIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Cmap6);

        size_t Offset = Codepoint - TSReadU16Unaligned(&Cmap6->FirstCode);
        if(Offset < TSReadU16Unaligned(&Cmap6->EntryCount))
        {
          Result = TSReadU16Unaligned(&GlyphIds[Offset]);
        }
      } break;

      case 12:
      {
        TScmap_12_13 *Cmap12 = (TScmap_12_13 *)CmapBase;
        TSsequential_map_group *Groups = QOR_PP_TS__POINTER_AFTER(TSsequential_map_group, Cmap12);

        size_t GlyphId = 0;
        size_t GroupCount = TSReadU32Unaligned(&Cmap12->GroupCount);
        if(GroupCount)
        {
          while(GroupCount > 1)
          {
            size_t HalfCount = GroupCount / 2;
            Groups = (TSReadU32Unaligned(&Groups[HalfCount - 1].EndCharacterCode) < Codepoint) ? (Groups + HalfCount) : Groups;
            GroupCount -= HalfCount;
          }
        }

        if((Codepoint >= TSReadU32Unaligned(&Groups->StartCharacterCode)) &&
           (Codepoint <= TSReadU32Unaligned(&Groups->EndCharacterCode)))
        {
          size_t Offset = Codepoint - TSReadU32Unaligned(&Groups->StartCharacterCode);
          GlyphId = TSReadU32Unaligned(&Groups->StartGlyphId) + Offset;
        }

        Result = (int)GlyphId;
      } break;
      }
    }
  }

  return Result;
}

TS_glyph TS_CodepointToGlyph(TS_font *Font, int ICodepoint, TS_glyph_config *Config, int UserId)
{
  uint32_t Codepoint = (uint32_t)ICodepoint;

  TS_glyph Result = QOR_PP_TS__ZERO;
  Result.Codepoint = Codepoint;
  Result.Config = Config;
  Result.UserIdOrCodepointIndex = UserId;

  // Look up Unicode properties.
  Result.JoiningType = TSGetUnicodeJoiningType(Codepoint);
  Result.UnicodeFlags = TSGetUnicodeFlags(Codepoint);
  uint16_t SyllabicInfo = TSGetUnicodeSyllabicInfo(Codepoint);
  Result.SyllabicClass = TSGetSyllabicClass(SyllabicInfo);
  Result.SyllabicPosition = TSGetSyllabicPosition(SyllabicInfo);
  Result.CombiningClass = TSGetUnicodeCombiningClass(Codepoint);
  Result.UseClass = TSGetUnicodeUseClass(Codepoint);
  Result.ParentInfo = TSGetUnicodeParentInfo(Codepoint);

  Result.Id = (uint16_t)TS_CodepointToGlyphId(Font, ICodepoint);

  if(TS_FontIsValid(Font) && Font->Blob->Tables[QOR_PP_TS_BLOB_TABLE_ID_GDEF].Length)
  {
    Result.Classes = TSGlyphClasses(Font, Result.Id);
  }
  else
  {
    // @Cleanup: This is garbage compatibility-with-broken-fonts code. I would very much like to get rid of it.
    if((Result.UnicodeFlags & QOR_PP_TS_UNICODE_FLAG_DEFAULT_IGNORABLE) || !(Result.UnicodeFlags & QOR_PP_TS_UNICODE_FLAG_NON_SPACING_MARK))
    {
      Result.Classes.Class = QOR_PP_TS__GLYPH_CLASS_BASE;
    }
    else
    {
      Result.Classes.Class = QOR_PP_TS__GLYPH_CLASS_MARK;
    }
  }

  return Result;
}

}}//qor::textshaping