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

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../font/ttf_classdef.h"
#include "../engine/lookup_filter.h"

namespace qor{ namespace textshaping{

	TSskip_flags TSSkipFlags(TS_shaping_table ShapingTable, TSfeature_id FeatureId, TS_shaper Shaper)
	{
		TSskip_flags Result = 0;

		if(ShapingTable == QOR_PP_TS_SHAPING_TABLE_GPOS)
		{
			Result |= QOR_PP_TS__SKIP_FLAG_DEFAULT_IGNORABLES_NOT_SKIPPED_BY_GSUB;
		}

		switch(FeatureId)
		{
		case QOR_PP_TS__FEATURE_ID_nukt:
		case QOR_PP_TS__FEATURE_ID_akhn:
		case QOR_PP_TS__FEATURE_ID_rphf:
		case QOR_PP_TS__FEATURE_ID_rkrf:
		case QOR_PP_TS__FEATURE_ID_pref:
		case QOR_PP_TS__FEATURE_ID_blwf:
		case QOR_PP_TS__FEATURE_ID_abvf:
		case QOR_PP_TS__FEATURE_ID_half:
		case QOR_PP_TS__FEATURE_ID_pstf:
		case QOR_PP_TS__FEATURE_ID_vatu:
		case QOR_PP_TS__FEATURE_ID_cjct:
		case QOR_PP_TS__FEATURE_ID_pres:
		case QOR_PP_TS__FEATURE_ID_abvs:
		case QOR_PP_TS__FEATURE_ID_blws:
		case QOR_PP_TS__FEATURE_ID_psts:
		case QOR_PP_TS__FEATURE_ID_haln:
		case QOR_PP_TS__FEATURE_ID_cfar:
			if(Shaper == QOR_PP_TS_SHAPER_USE)
			{
				Result = QOR_PP_TS__SKIP_FLAG_ZWNJ;
			}
			else if((Shaper == QOR_PP_TS_SHAPER_INDIC) ||
							(Shaper == QOR_PP_TS_SHAPER_KHMER))
			{
				Result = 0;
			}
			else
			{
				Result = QOR_PP_TS__SKIP_FLAG_ZWNJ | QOR_PP_TS__SKIP_FLAG_ZWJ;
			}
			break;

		case QOR_PP_TS__FEATURE_ID_init:
			if     (Shaper == QOR_PP_TS_SHAPER_INDIC)  {Result = 0;}
			else if(Shaper == QOR_PP_TS_SHAPER_ARABIC) {Result = QOR_PP_TS__SKIP_FLAG_ZWNJ;}
			else                                  {Result = QOR_PP_TS__SKIP_FLAG_ZWNJ | QOR_PP_TS__SKIP_FLAG_ZWJ;}
			break;

		case QOR_PP_TS__FEATURE_ID_ccmp:
		case QOR_PP_TS__FEATURE_ID_locl:
		case QOR_PP_TS__FEATURE_ID_isol:
		case QOR_PP_TS__FEATURE_ID_fina:
		case QOR_PP_TS__FEATURE_ID_fin2:
		case QOR_PP_TS__FEATURE_ID_fin3:
		case QOR_PP_TS__FEATURE_ID_medi:
		case QOR_PP_TS__FEATURE_ID_med2:
		case QOR_PP_TS__FEATURE_ID_calt:
		case QOR_PP_TS__FEATURE_ID_liga:
		case QOR_PP_TS__FEATURE_ID_clig:
		case QOR_PP_TS__FEATURE_ID_rlig:
		case QOR_PP_TS__FEATURE_ID_mset:
			Result = (Shaper == QOR_PP_TS_SHAPER_ARABIC) ? QOR_PP_TS__SKIP_FLAG_ZWNJ : QOR_PP_TS__SKIP_FLAG_ZWNJ | QOR_PP_TS__SKIP_FLAG_ZWJ;
			break;

		case QOR_PP_TS__FEATURE_ID_mark:
		case QOR_PP_TS__FEATURE_ID_mkmk:
			Result = 0;
			break;

		default:
			Result = QOR_PP_TS__SKIP_FLAG_ZWNJ | QOR_PP_TS__SKIP_FLAG_ZWJ;
			break;
		}
		return Result;
	}

	bool TSGlyphPassesLookupFilter(TS_glyph *Glyph, TSunpacked_lookup *Lookup)
	{
		bool Result = 1;
		uint16_t Class = Glyph->Classes.Class;

		if(Class && (Class < QOR_PP_TS__GLYPH_CLASS_COMPONENT) &&
			(Lookup->Flags & (1 << Class)))
		{
			Result = 0;
		}

		if(Result && (Class == QOR_PP_TS__GLYPH_CLASS_MARK))
		{
			if(Lookup->Flags & QOR_PP_TS__LOOKUP_FLAG_MARK_ATTACHMENT_CLASS_FILTER)
			{
				uint32_t DesiredMarkAttachmentClass = Lookup->Flags >> 8;

				if(Glyph->Classes.MarkAttachmentClass != DesiredMarkAttachmentClass)
				{
					Result = 0;
				}
			}

			if(Result && Lookup->MarkFilteringSet)
			{
				// @Speed: We may want to save the result of the last mark filtering test on the glyph itself.
				TScover_glyph_result Cover = TSCoverGlyph(Lookup->MarkFilteringSet, Glyph->Id);
				if(!Cover.Valid)
				{
					Result = 0;
				}
			}
		}

		return Result;
	}

	bool TSSkipGlyph(TS_glyph *Glyph, TSunpacked_lookup *Lookup, TSskip_flags SkipFlags, uint32_t SkipUnicodeFlags)
	{
		bool Result = 0;
		if(!TSGlyphPassesLookupFilter(Glyph, Lookup))
		{
			Result = 1;
		}
		else
		{
			bool SkipDefaultIgnorable = !(Glyph->Flags & QOR_PP_TS_GLYPH_FLAG_GENERATED_BY_GSUB) && (Glyph->UnicodeFlags & SkipUnicodeFlags);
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
					Result = SkipFlags & QOR_PP_TS__SKIP_FLAG_DEFAULT_IGNORABLES_NOT_SKIPPED_BY_GSUB;
				} break;

				case 0x200C: Result = SkipFlags & QOR_PP_TS__SKIP_FLAG_ZWNJ; break;
				case 0x200D: Result = SkipFlags & QOR_PP_TS__SKIP_FLAG_ZWJ; break;

				default: Result = 1; break;
				}
			}
		}

		return Result;
	}

	bool TSGlyphIsValid(TS_glyph_storage *Storage, TS_glyph *Glyph)
	{
		bool Result = Glyph != &Storage->GlyphSentinel;
		return Result;
	}

	TSmatrix_index TSGlyphLookupMatrixIndex(size_t LookupIndex, size_t GlyphIndex, size_t GlyphCount)
	{
		size_t FlatIndex = LookupIndex * GlyphCount + GlyphIndex;

		TSmatrix_index Result = QOR_PP_TS__ZERO;
		Result.WordIndex = FlatIndex / 32;
		Result.BitIndex = FlatIndex % 32;
		Result.Valid = (GlyphIndex < GlyphCount);

		return Result;
	}

	TSmatrix_index TSIdSequentialLookupMatrixIndex(size_t SequentialLookupIndex, size_t GlyphIndex, size_t SequentialLookupCount)
	{
		size_t BitsPerRow = (SequentialLookupCount + 31) & ~31;
		size_t FlatIndex = GlyphIndex * BitsPerRow + SequentialLookupIndex;

		TSmatrix_index Result = QOR_PP_TS__ZERO;
		Result.WordIndex = FlatIndex / 32;
		Result.BitIndex = FlatIndex % 32;

		return Result;
	}

	TSmatrix_index TSGlyphLookupSubtableMatrixIndex(size_t SubtableIndex, size_t SubtableCount, size_t GlyphIndex, size_t GlyphCount)
	{
		size_t FlatIndex = SubtableIndex * GlyphCount + GlyphIndex;

		TSmatrix_index Result = QOR_PP_TS__ZERO;
		Result.WordIndex = FlatIndex / 32;
		Result.BitIndex = FlatIndex % 32;
		Result.Valid = (SubtableIndex < SubtableCount) && (GlyphIndex < GlyphCount);

		return Result;
	}

	size_t TSFlatLookupIndex(TS_shape_scratchpad *Scratchpad, TS_shaping_table ShapingTable, size_t LookupIndex)
	{
		size_t Result = (ShapingTable == QOR_PP_TS_SHAPING_TABLE_GSUB) ? LookupIndex : (LookupIndex + Scratchpad->GposLookupIndexOffset);
		return Result;
	}

	bool TSGlyphIncludedInLookupSubtable(TS_shape_scratchpad *Scratchpad,
																							TS_shaping_table ShapingTable, size_t LookupIndex, size_t SubtableIndex,
																							TS_glyph *AtGlyph)
	{
		QOR_PP_TS_INSTRUMENT_FUNCTION_BEGIN;
		bool Result = 1;

		if(Scratchpad->GlyphLookupSubtableMatrix)
		{
			uint32_t *GlyphLookupSubtableMatrix = Scratchpad->GlyphLookupSubtableMatrix;
			uint32_t *LookupSubtableIndexOffsets = Scratchpad->LookupSubtableIndexOffsets;
			size_t GlyphCount = Scratchpad->GlyphIdCount;
			size_t SubtableCount = Scratchpad->LookupSubtableCount;

			size_t FlatLookupIndex = TSFlatLookupIndex(Scratchpad, ShapingTable, LookupIndex);
			size_t FlatSubtableIndex = LookupSubtableIndexOffsets[FlatLookupIndex] + SubtableIndex;

			size_t Id = AtGlyph->Id;

			if(Id < GlyphCount)
			{
				TSmatrix_index MatrixIndex = TSGlyphLookupSubtableMatrixIndex(FlatSubtableIndex, SubtableCount, Id, GlyphCount);
				if(!(GlyphLookupSubtableMatrix[MatrixIndex.WordIndex] & (1u << MatrixIndex.BitIndex)))
				{
					Result = 0;
				}
			}
		}

		QOR_PP_TS_INSTRUMENT_FUNCTION_END;
		return Result;
	}

}}//qor::textshaping