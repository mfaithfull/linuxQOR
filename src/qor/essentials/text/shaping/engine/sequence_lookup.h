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

// doc: docs/src/qor/essentials/text/shaping/engine/sequence_lookup.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_SEQUENCE_LOOKUP
#define QOR_PP_H_TEXT_SHAPING_ENGINE_SEQUENCE_LOOKUP

namespace qor{ namespace textshaping{

	struct TSsequence_lookup_result
	{
		TSsequence_lookup_record *Records;
		TS_glyph *OnePastLastGlyphMatched;

		// This is specified _nowhere_ in the docs, BUT some sequence lookups have 0 records, and exist just to prevent the
		// next lookups from executing.
		// So, checking if we got any records is not enough to figure out whether we need to "apply" this lookup.
		// We need to have an explicit bool as well.
		// Sigh.
		bool Matched;

		uint16_t RecordCount;
		uint16_t InputSequenceCountIncludingSkippedGlyphs;
	};

	struct TSsequence_match
	{
		TS_glyph *OnePastMatchGlyph;

		uint16_t MatchCount;
		uint16_t MatchOrSkipCount;
	};

	TSsequence_match TSMatchIdOrClassSequenceSlowPath(TS_glyph_storage *Storage, TSunpacked_lookup *Lookup, uint32_t SkipFlags, uint32_t SkipUnicodeFlags, uint16_t *Expected, size_t ExpectedCount, uint16_t *ClassDefinition, TS_glyph *AtGlyph, bool Backward);
	TSsequence_match TSMatchCoverageSequence(TS_glyph_storage *Storage, TSunpacked_lookup *Lookup, uint32_t SkipFlags, uint32_t SkipUnicodeFlags, void *Base, uint16_t *CoverageOffsets, size_t CoverageCount, TS_glyph *AtGlyph, bool Backward);
	bool TSBranchlessCompareArray16(uint16_t *A, uint16_t *B, size_t Count);
	TSsequence_lookup_result TSDoSequenceLookup(TS_glyph_storage *Storage, TSunpacked_lookup *Lookup, uint16_t *Base, TScover_glyph_result Cover, TS_glyph *AtGlyph, TSskip_flags SkipFlags, uint32_t SkipUnicodeFlags);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_SEQUENCE_LOOKUP