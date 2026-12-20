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

	typedef uint32_t TSskip_flags;
	enum TSskip_flags_enum
	{
		QOR_PP_TS__SKIP_FLAG_NONE,
		QOR_PP_TS__SKIP_FLAG_ZWNJ = (1 << 0),
		QOR_PP_TS__SKIP_FLAG_ZWJ = (1 << 1),
		QOR_PP_TS__SKIP_FLAG_DEFAULT_IGNORABLES_NOT_SKIPPED_BY_GSUB = (1 << 2),
	};

	// The Harfbuzz behavior is:
	// - GPOS lookups always skip ZWNJ.
	// - Sequence lookups always skip ZWJ.
	// - GSUB sequence lookups skip ZWNJ when requested.
	// - Regular lookups skip ZWJ when requested.
#define QOR_PP_TS__SKIP_FLAGS_GSUB_REGULAR(RequestedFlags) ((RequestedFlags) & QOR_PP_TS__SKIP_FLAG_ZWJ)
#define QOR_PP_TS__SKIP_FLAGS_GSUB_SEQUENCE(RequestedFlags) (QOR_PP_TS__SKIP_FLAG_ZWJ | ((RequestedFlags) & QOR_PP_TS__SKIP_FLAG_ZWNJ))
#define QOR_PP_TS__SKIP_FLAGS_GPOS_REGULAR(RequestedFlags) (((RequestedFlags) & QOR_PP_TS__SKIP_FLAG_ZWJ) | QOR_PP_TS__SKIP_FLAG_ZWNJ | QOR_PP_TS__SKIP_FLAG_DEFAULT_IGNORABLES_NOT_SKIPPED_BY_GSUB)
#define QOR_PP_TS__SKIP_FLAGS_GPOS_SEQUENCE(RequestedFlags) (QOR_PP_TS__SKIP_FLAG_ZWJ | QOR_PP_TS__SKIP_FLAG_ZWNJ | QOR_PP_TS__SKIP_FLAG_DEFAULT_IGNORABLES_NOT_SKIPPED_BY_GSUB)

	TSskip_flags TSSkipFlags(TS_shaping_table ShapingTable, TSfeature_id FeatureId, TS_shaper Shaper);
	bool TSGlyphPassesLookupFilter(TS_glyph *Glyph, TSunpacked_lookup *Lookup);
	bool TSSkipGlyph(TS_glyph *Glyph, TSunpacked_lookup *Lookup, TSskip_flags SkipFlags, uint32_t SkipUnicodeFlags);
	bool TSGlyphIsValid(TS_glyph_storage *Storage, TS_glyph *Glyph);

	struct TSmatrix_index
	{
		size_t WordIndex;
		size_t BitIndex;
		bool Valid;
	};

	TSmatrix_index TSGlyphLookupMatrixIndex(size_t LookupIndex, size_t GlyphIndex, size_t GlyphCount);
	TSmatrix_index TSIdSequentialLookupMatrixIndex(size_t SequentialLookupIndex, size_t GlyphIndex, size_t SequentialLookupCount);
	TSmatrix_index TSGlyphLookupSubtableMatrixIndex(size_t SubtableIndex, size_t SubtableCount, size_t GlyphIndex, size_t GlyphCount);
	size_t TSFlatLookupIndex(TS_shape_scratchpad *Scratchpad, TS_shaping_table ShapingTable, size_t LookupIndex);
	bool TSGlyphIncludedInLookupSubtable(TS_shape_scratchpad *Scratchpad, TS_shaping_table ShapingTable, size_t LookupIndex, size_t SubtableIndex, TS_glyph *AtGlyph);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_LOOKUP_FILTER