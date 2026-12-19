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

// doc: docs/src/qor/essentials/text/shaping/engine/lookup_filter.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_LOOKUP_FILTER
#define QOR_PP_H_TEXT_SHAPING_ENGINE_LOOKUP_FILTER

namespace qor{ namespace textshaping{

typedef kbts_u32 kbts__skip_flags;
enum kbts__skip_flags_enum
{
  KBTS__SKIP_FLAG_NONE,
  KBTS__SKIP_FLAG_ZWNJ = (1 << 0),
  KBTS__SKIP_FLAG_ZWJ = (1 << 1),
  KBTS__SKIP_FLAG_DEFAULT_IGNORABLES_NOT_SKIPPED_BY_GSUB = (1 << 2),
};
// The Harfbuzz behavior is:
// - GPOS lookups always skip ZWNJ.
// - Sequence lookups always skip ZWJ.
// - GSUB sequence lookups skip ZWNJ when requested.
// - Regular lookups skip ZWJ when requested.
#define KBTS__SKIP_FLAGS_GSUB_REGULAR(RequestedFlags) ((RequestedFlags) & KBTS__SKIP_FLAG_ZWJ)
#define KBTS__SKIP_FLAGS_GSUB_SEQUENCE(RequestedFlags) (KBTS__SKIP_FLAG_ZWJ | ((RequestedFlags) & KBTS__SKIP_FLAG_ZWNJ))
#define KBTS__SKIP_FLAGS_GPOS_REGULAR(RequestedFlags) (((RequestedFlags) & KBTS__SKIP_FLAG_ZWJ) | KBTS__SKIP_FLAG_ZWNJ | KBTS__SKIP_FLAG_DEFAULT_IGNORABLES_NOT_SKIPPED_BY_GSUB)
#define KBTS__SKIP_FLAGS_GPOS_SEQUENCE(RequestedFlags) (KBTS__SKIP_FLAG_ZWJ | KBTS__SKIP_FLAG_ZWNJ | KBTS__SKIP_FLAG_DEFAULT_IGNORABLES_NOT_SKIPPED_BY_GSUB)

static kbts__skip_flags kbts__SkipFlags(kbts_shaping_table ShapingTable, kbts__feature_id FeatureId, kbts_shaper Shaper)
{
  kbts__skip_flags Result = 0;

  if(ShapingTable == KBTS_SHAPING_TABLE_GPOS)
  {
    Result |= KBTS__SKIP_FLAG_DEFAULT_IGNORABLES_NOT_SKIPPED_BY_GSUB;
  }

  switch(FeatureId)
  {
  case KBTS__FEATURE_ID_nukt:
  case KBTS__FEATURE_ID_akhn:
  case KBTS__FEATURE_ID_rphf:
  case KBTS__FEATURE_ID_rkrf:
  case KBTS__FEATURE_ID_pref:
  case KBTS__FEATURE_ID_blwf:
  case KBTS__FEATURE_ID_abvf:
  case KBTS__FEATURE_ID_half:
  case KBTS__FEATURE_ID_pstf:
  case KBTS__FEATURE_ID_vatu:
  case KBTS__FEATURE_ID_cjct:
  case KBTS__FEATURE_ID_pres:
  case KBTS__FEATURE_ID_abvs:
  case KBTS__FEATURE_ID_blws:
  case KBTS__FEATURE_ID_psts:
  case KBTS__FEATURE_ID_haln:
  case KBTS__FEATURE_ID_cfar:
    if(Shaper == KBTS_SHAPER_USE)
    {
      Result = KBTS__SKIP_FLAG_ZWNJ;
    }
    else if((Shaper == KBTS_SHAPER_INDIC) ||
            (Shaper == KBTS_SHAPER_KHMER))
    {
      Result = 0;
    }
    else
    {
      Result = KBTS__SKIP_FLAG_ZWNJ | KBTS__SKIP_FLAG_ZWJ;
    }
    break;

  case KBTS__FEATURE_ID_init:
    if     (Shaper == KBTS_SHAPER_INDIC)  {Result = 0;}
    else if(Shaper == KBTS_SHAPER_ARABIC) {Result = KBTS__SKIP_FLAG_ZWNJ;}
    else                                  {Result = KBTS__SKIP_FLAG_ZWNJ | KBTS__SKIP_FLAG_ZWJ;}
    break;

  case KBTS__FEATURE_ID_ccmp:
  case KBTS__FEATURE_ID_locl:
  case KBTS__FEATURE_ID_isol:
  case KBTS__FEATURE_ID_fina:
  case KBTS__FEATURE_ID_fin2:
  case KBTS__FEATURE_ID_fin3:
  case KBTS__FEATURE_ID_medi:
  case KBTS__FEATURE_ID_med2:
  case KBTS__FEATURE_ID_calt:
  case KBTS__FEATURE_ID_liga:
  case KBTS__FEATURE_ID_clig:
  case KBTS__FEATURE_ID_rlig:
  case KBTS__FEATURE_ID_mset:
    Result = (Shaper == KBTS_SHAPER_ARABIC) ? KBTS__SKIP_FLAG_ZWNJ : KBTS__SKIP_FLAG_ZWNJ | KBTS__SKIP_FLAG_ZWJ;
    break;

  case KBTS__FEATURE_ID_mark:
  case KBTS__FEATURE_ID_mkmk:
    Result = 0;
    break;

  default:
    Result = KBTS__SKIP_FLAG_ZWNJ | KBTS__SKIP_FLAG_ZWJ;
    break;
  }
  return Result;
}

static kbts_b32 kbts__GlyphPassesLookupFilter(kbts_glyph *Glyph, kbts__unpacked_lookup *Lookup)
{
  kbts_b32 Result = 1;
  kbts_u16 Class = Glyph->Classes.Class;

  if(Class && (Class < KBTS__GLYPH_CLASS_COMPONENT) &&
     (Lookup->Flags & (1 << Class)))
  {
    Result = 0;
  }

  if(Result && (Class == KBTS__GLYPH_CLASS_MARK))
  {
    if(Lookup->Flags & KBTS__LOOKUP_FLAG_MARK_ATTACHMENT_CLASS_FILTER)
    {
      kbts_u32 DesiredMarkAttachmentClass = Lookup->Flags >> 8;

      if(Glyph->Classes.MarkAttachmentClass != DesiredMarkAttachmentClass)
      {
        Result = 0;
      }
    }

    if(Result && Lookup->MarkFilteringSet)
    {
      // @Speed: We may want to save the result of the last mark filtering test on the glyph itself.
      kbts__cover_glyph_result Cover = kbts__CoverGlyph(Lookup->MarkFilteringSet, Glyph->Id);
      if(!Cover.Valid)
      {
        Result = 0;
      }
    }
  }

  return Result;
}

static kbts_b32 kbts__SkipGlyph(kbts_glyph *Glyph, kbts__unpacked_lookup *Lookup, kbts__skip_flags SkipFlags, kbts_u32 SkipUnicodeFlags)
{
  kbts_b32 Result = 0;
  if(!kbts__GlyphPassesLookupFilter(Glyph, Lookup))
  {
    Result = 1;
  }
  else
  {
    kbts_b32 SkipDefaultIgnorable = !(Glyph->Flags & KBTS_GLYPH_FLAG_GENERATED_BY_GSUB) && (Glyph->UnicodeFlags & SkipUnicodeFlags);
    if(SkipDefaultIgnorable)
    {
      switch(Glyph->Codepoint)
      {
      // Even though they are default-ignorable codepoints, the following should not be skipped during GSUB:
      // Combining grapheme joiner:
      case 0x34F:
      // Variation selectors:
      case 0x180B: case 0x180C: case 0x180D: case 0x180F: // 0x180E is the Mongolian vowel separator; not a variation selector!
      // Tags:
      case 0xE0020: case 0xE0021: case 0xE0022: case 0xE0023: case 0xE0024: case 0xE0025: case 0xE0026: case 0xE0027: case 0xE0028: case 0xE0029: case 0xE002A: case 0xE002B: case 0xE002C: case 0xE002D: case 0xE002E: case 0xE002F:
      case 0xE0030: case 0xE0031: case 0xE0032: case 0xE0033: case 0xE0034: case 0xE0035: case 0xE0036: case 0xE0037: case 0xE0038: case 0xE0039: case 0xE003A: case 0xE003B: case 0xE003C: case 0xE003D: case 0xE003E: case 0xE003F:
      case 0xE0040: case 0xE0041: case 0xE0042: case 0xE0043: case 0xE0044: case 0xE0045: case 0xE0046: case 0xE0047: case 0xE0048: case 0xE0049: case 0xE004A: case 0xE004B: case 0xE004C: case 0xE004D: case 0xE004E: case 0xE004F:
      case 0xE0050: case 0xE0051: case 0xE0052: case 0xE0053: case 0xE0054: case 0xE0055: case 0xE0056: case 0xE0057: case 0xE0058: case 0xE0059: case 0xE005A: case 0xE005B: case 0xE005C: case 0xE005D: case 0xE005E: case 0xE005F:
      case 0xE0060: case 0xE0061: case 0xE0062: case 0xE0063: case 0xE0064: case 0xE0065: case 0xE0066: case 0xE0067: case 0xE0068: case 0xE0069: case 0xE006A: case 0xE006B: case 0xE006C: case 0xE006D: case 0xE006E: case 0xE006F:
      case 0xE0070: case 0xE0071: case 0xE0072: case 0xE0073: case 0xE0074: case 0xE0075: case 0xE0076: case 0xE0077: case 0xE0078: case 0xE0079: case 0xE007A: case 0xE007B: case 0xE007C: case 0xE007D: case 0xE007E: case 0xE007F:
      {
        Result = SkipFlags & KBTS__SKIP_FLAG_DEFAULT_IGNORABLES_NOT_SKIPPED_BY_GSUB;
      } break;

      case 0x200C: Result = SkipFlags & KBTS__SKIP_FLAG_ZWNJ; break;
      case 0x200D: Result = SkipFlags & KBTS__SKIP_FLAG_ZWJ; break;

      default: Result = 1; break;
      }
    }
  }

  return Result;
}

static kbts_b32 kbts__GlyphIsValid(kbts_glyph_storage *Storage, kbts_glyph *Glyph)
{
  kbts_b32 Result = Glyph != &Storage->GlyphSentinel;
  return Result;
}

typedef struct kbts__matrix_index
{
  kbts_un WordIndex;
  kbts_un BitIndex;
  kbts_b32 Valid;
} kbts__matrix_index;

static kbts__matrix_index kbts__GlyphLookupMatrixIndex(kbts_un LookupIndex, kbts_un GlyphIndex, kbts_un GlyphCount)
{
  kbts_un FlatIndex = LookupIndex * GlyphCount + GlyphIndex;

  kbts__matrix_index Result = KBTS__ZERO;
  Result.WordIndex = FlatIndex / 32;
  Result.BitIndex = FlatIndex % 32;
  Result.Valid = (GlyphIndex < GlyphCount);

  return Result;
}

static kbts__matrix_index kbts__IdSequentialLookupMatrixIndex(kbts_un SequentialLookupIndex, kbts_un GlyphIndex, kbts_un SequentialLookupCount)
{
  kbts_un BitsPerRow = (SequentialLookupCount + 31) & ~31;
  kbts_un FlatIndex = GlyphIndex * BitsPerRow + SequentialLookupIndex;

  kbts__matrix_index Result = KBTS__ZERO;
  Result.WordIndex = FlatIndex / 32;
  Result.BitIndex = FlatIndex % 32;

  return Result;
}

static kbts__matrix_index kbts__GlyphLookupSubtableMatrixIndex(kbts_un SubtableIndex, kbts_un SubtableCount, kbts_un GlyphIndex, kbts_un GlyphCount)
{
  kbts_un FlatIndex = SubtableIndex * GlyphCount + GlyphIndex;

  kbts__matrix_index Result = KBTS__ZERO;
  Result.WordIndex = FlatIndex / 32;
  Result.BitIndex = FlatIndex % 32;
  Result.Valid = (SubtableIndex < SubtableCount) && (GlyphIndex < GlyphCount);

  return Result;
}

static kbts_un kbts__FlatLookupIndex(kbts_shape_scratchpad *Scratchpad, kbts_shaping_table ShapingTable, kbts_un LookupIndex)
{
  kbts_un Result = (ShapingTable == KBTS_SHAPING_TABLE_GSUB) ? LookupIndex : (LookupIndex + Scratchpad->GposLookupIndexOffset);
  return Result;
}

static kbts_b32 kbts__GlyphIncludedInLookupSubtable(kbts_shape_scratchpad *Scratchpad,
                                                    kbts_shaping_table ShapingTable, kbts_un LookupIndex, kbts_un SubtableIndex,
                                                    kbts_glyph *AtGlyph)
{
  KBTS_INSTRUMENT_FUNCTION_BEGIN;
  kbts_b32 Result = 1;

  if(Scratchpad->GlyphLookupSubtableMatrix)
  {
    kbts_u32 *GlyphLookupSubtableMatrix = Scratchpad->GlyphLookupSubtableMatrix;
    kbts_u32 *LookupSubtableIndexOffsets = Scratchpad->LookupSubtableIndexOffsets;
    kbts_un GlyphCount = Scratchpad->GlyphIdCount;
    kbts_un SubtableCount = Scratchpad->LookupSubtableCount;

    kbts_un FlatLookupIndex = kbts__FlatLookupIndex(Scratchpad, ShapingTable, LookupIndex);
    kbts_un FlatSubtableIndex = LookupSubtableIndexOffsets[FlatLookupIndex] + SubtableIndex;

    kbts_un Id = AtGlyph->Id;

    if(Id < GlyphCount)
    {
      kbts__matrix_index MatrixIndex = kbts__GlyphLookupSubtableMatrixIndex(FlatSubtableIndex, SubtableCount, Id, GlyphCount);
      if(!(GlyphLookupSubtableMatrix[MatrixIndex.WordIndex] & (1u << MatrixIndex.BitIndex)))
      {
        Result = 0;
      }
    }
  }

  KBTS_INSTRUMENT_FUNCTION_END;
  return Result;
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_LOOKUP_FILTER
