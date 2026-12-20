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

// doc: docs/src/qor/essentials/text/shaping/engine/bucketed_glyphs.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_BUCKETED_GLYPHS
#define QOR_PP_H_TEXT_SHAPING_ENGINE_BUCKETED_GLYPHS

namespace qor{ namespace textshaping{

	TSbucketed_glyph_block *TSNewBucketedGlyphBlock(TS_shape_scratchpad *Scratchpad);
	TSbucketed_glyph *TSInsertGlyphIntoBucket(TS_shape_scratchpad *Scratchpad, size_t BucketIndex, TS_glyph *Glyph, uint16_t FeatureValue);
	bool TSBucketGlyphBlocks(TS_shape_scratchpad *Scratchpad, TS_glyph *Glyph, size_t MinimumSequentialLookupIndex);
	bool TSBucketGlyph(TS_shape_scratchpad *Scratchpad, TS_glyph *Glyph, size_t MinimumSequentialLookupIndex, bool ScanBackwards);
	void TSGsubMutate(TS_shape_scratchpad *Scratchpad, TS_font *Font, TS_glyph *Glyph, size_t CurrentSequentialLookupIndex, uint16_t NewId, uint32_t Flags);
	bool TSBucketedGlyphIsValid(TSbucketed_glyph *Bucketed);
	void TSFreeBucketedGlyphBlock(TS_shape_scratchpad *Scratchpad, TSbucketed_glyph_block *Block);
	void TSSortGlyphBucket(TS_shape_scratchpad *Scratchpad, size_t SequentialLookupIndex);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_BUCKETED_GLYPHS