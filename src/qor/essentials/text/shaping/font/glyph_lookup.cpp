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

int kbts_CodepointToGlyphId(kbts_font *Font, int ICodepoint)
{
  int Result = ICodepoint;

  if(kbts_FontIsValid(Font))
  {
    Result = 0;
    kbts_u32 Codepoint = (kbts_u32)ICodepoint;
    kbts_u16 *CmapBase = Font->Cmap;

    if(CmapBase)
    {
      kbts_u16 CmapFormat = kbts__ReadU16Unaligned(CmapBase);
      switch(CmapFormat)
      {
      case 0:
      {
        kbts__cmap_0 *Cmap0 = (kbts__cmap_0 *)CmapBase;

        if((kbts_un)Codepoint < KBTS__ARRAY_LENGTH(Cmap0->GlyphIdArray))
        {
          Result = Cmap0->GlyphIdArray[Codepoint];
        }
      } break;

      case 2:
      {
        kbts__cmap_2 *Cmap2 = (kbts__cmap_2 *)CmapBase;
        kbts__sub_header *SubHeaders = KBTS__POINTER_AFTER(kbts__sub_header, Cmap2);

        kbts_u32 High = (Codepoint >> 8) & 0xFF;

        if(!(Codepoint & 0xFF00))
        {
          High = Codepoint & 0xFF;
        }

        // The Microsoft documentation doesn't mention that the SubHeaderKeys are indices multiplied by 8, for some
        // reason..! The Apple documentation does.
        kbts_u16 SubHeaderIndex = kbts__ReadU16Unaligned(&Cmap2->SubHeaderKeys[High]) / 8;
        kbts__sub_header *SubHeader = &SubHeaders[SubHeaderIndex];

        if(!SubHeaderIndex)
        {
          // With SubHeader 0, we only use the first byte.
          Codepoint = High;
        }
        else
        {
          Codepoint = Codepoint & 0xFF;
        }

        kbts_u32 Offset = Codepoint - kbts__ReadU16Unaligned(&SubHeader->FirstCode);
        if(Offset < kbts__ReadU16Unaligned(&SubHeader->EntryCount))
        {
          kbts_u16 *GlyphIds = KBTS__POINTER_OFFSET(kbts_u16, &SubHeader->IdRangeOffset, kbts__ReadU16Unaligned(&SubHeader->IdRangeOffset));
          kbts_un GlyphId = kbts__ReadU16Unaligned(&GlyphIds[Offset]);

          if(GlyphId)
          {
            GlyphId += kbts__ReadS16Unaligned(&SubHeader->IdDelta);
          }

          Result = (kbts_u16)GlyphId;
        }
      } break;

      case 4:
      {
        kbts__cmap_4 *Cmap4 = (kbts__cmap_4 *)CmapBase;
        kbts_un SegmentCount = kbts__ReadU16Unaligned(&Cmap4->SegmentCountTimesTwo) / 2;

        if(SegmentCount)
        {
          kbts_u16 *EndCodes = KBTS__POINTER_AFTER(kbts_u16, Cmap4);
          kbts_u16 *StartCodes = EndCodes + SegmentCount + 1;
          kbts_s16 *IdDeltas = (kbts_s16 *)(StartCodes + SegmentCount);
          kbts_u16 *IdRangeOffsets = (kbts_u16 *)(IdDeltas + SegmentCount);
          kbts_un SegmentIndexOffset = 0;

          while(SegmentCount > 1)
          {
            kbts_un HalfCount = SegmentCount / 2;
            SegmentIndexOffset = (kbts__ReadU16Unaligned(&EndCodes[SegmentIndexOffset + HalfCount - 1]) < Codepoint) ? (SegmentIndexOffset + HalfCount) : SegmentIndexOffset;
            SegmentCount -= HalfCount;
          }

          kbts_u16 Start = kbts__ReadU16Unaligned(&StartCodes[SegmentIndexOffset]);
          if((Codepoint >= Start) && (Codepoint <= kbts__ReadU16Unaligned(&EndCodes[SegmentIndexOffset])))
          {
            kbts_s16 Delta = kbts__ReadS16Unaligned(&IdDeltas[SegmentIndexOffset]);
            kbts_u16 RangeOffset = kbts__ReadU16Unaligned(&IdRangeOffsets[SegmentIndexOffset]);

            kbts_u16 GlyphId = (kbts_u16)Delta;
            if(RangeOffset)
            {
              GlyphId += *(&IdRangeOffsets[SegmentIndexOffset] + (Codepoint - Start) + RangeOffset / 2);
            }
            else
            {
              GlyphId += (kbts_u16)(Codepoint);
            }
            Result = GlyphId;
          }
        }
      } break;

      case 6:
      {
        kbts__cmap_6 *Cmap6 = (kbts__cmap_6 *)CmapBase;
        kbts_u16 *GlyphIds = KBTS__POINTER_AFTER(kbts_u16, Cmap6);

        kbts_un Offset = Codepoint - kbts__ReadU16Unaligned(&Cmap6->FirstCode);
        if(Offset < kbts__ReadU16Unaligned(&Cmap6->EntryCount))
        {
          Result = kbts__ReadU16Unaligned(&GlyphIds[Offset]);
        }
      } break;

      case 12:
      {
        kbts__cmap_12_13 *Cmap12 = (kbts__cmap_12_13 *)CmapBase;
        kbts__sequential_map_group *Groups = KBTS__POINTER_AFTER(kbts__sequential_map_group, Cmap12);

        kbts_un GlyphId = 0;
        kbts_un GroupCount = kbts__ReadU32Unaligned(&Cmap12->GroupCount);
        if(GroupCount)
        {
          while(GroupCount > 1)
          {
            kbts_un HalfCount = GroupCount / 2;
            Groups = (kbts__ReadU32Unaligned(&Groups[HalfCount - 1].EndCharacterCode) < Codepoint) ? (Groups + HalfCount) : Groups;
            GroupCount -= HalfCount;
          }
        }

        if((Codepoint >= kbts__ReadU32Unaligned(&Groups->StartCharacterCode)) &&
           (Codepoint <= kbts__ReadU32Unaligned(&Groups->EndCharacterCode)))
        {
          kbts_un Offset = Codepoint - kbts__ReadU32Unaligned(&Groups->StartCharacterCode);
          GlyphId = kbts__ReadU32Unaligned(&Groups->StartGlyphId) + Offset;
        }

        Result = (int)GlyphId;
      } break;
      }
    }
  }

  return Result;
}

kbts_glyph kbts_CodepointToGlyph(kbts_font *Font, int ICodepoint, kbts_glyph_config *Config, int UserId)
{
  kbts_u32 Codepoint = (kbts_u32)ICodepoint;

  kbts_glyph Result = KBTS__ZERO;
  Result.Codepoint = Codepoint;
  Result.Config = Config;
  Result.UserIdOrCodepointIndex = UserId;

  // Look up Unicode properties.
  Result.JoiningType = kbts__GetUnicodeJoiningType(Codepoint);
  Result.UnicodeFlags = kbts__GetUnicodeFlags(Codepoint);
  kbts_u16 SyllabicInfo = kbts__GetUnicodeSyllabicInfo(Codepoint);
  Result.SyllabicClass = kbts__GetSyllabicClass(SyllabicInfo);
  Result.SyllabicPosition = kbts__GetSyllabicPosition(SyllabicInfo);
  Result.CombiningClass = kbts__GetUnicodeCombiningClass(Codepoint);
  Result.UseClass = kbts__GetUnicodeUseClass(Codepoint);
  Result.ParentInfo = kbts__GetUnicodeParentInfo(Codepoint);

  Result.Id = (kbts_u16)kbts_CodepointToGlyphId(Font, ICodepoint);

  if(kbts_FontIsValid(Font) && Font->Blob->Tables[KBTS_BLOB_TABLE_ID_GDEF].Length)
  {
    Result.Classes = kbts__GlyphClasses(Font, Result.Id);
  }
  else
  {
    // @Cleanup: This is garbage compatibility-with-broken-fonts code. I would very much like to get rid of it.
    if((Result.UnicodeFlags & KBTS_UNICODE_FLAG_DEFAULT_IGNORABLE) || !(Result.UnicodeFlags & KBTS_UNICODE_FLAG_NON_SPACING_MARK))
    {
      Result.Classes.Class = KBTS__GLYPH_CLASS_BASE;
    }
    else
    {
      Result.Classes.Class = KBTS__GLYPH_CLASS_MARK;
    }
  }

  return Result;
}

}}//qor::textshaping