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

// doc: docs/src/qor/essentials/text/shaping/engine/gpos_adjust.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_GPOS_ADJUST
#define QOR_PP_H_TEXT_SHAPING_ENGINE_GPOS_ADJUST

namespace qor{ namespace textshaping{

	void TSApplyValueRecord(TS_glyph *Glyph, TSresolved_value_record *ValueRecord);
	bool TSNextGlyph(TS_glyph_storage *Storage, TSunpacked_lookup *Lookup, TS_glyph *AtGlyph, TSskip_flags SkipFlags, uint32_t SkipUnicodeFlags, TS_glyph **Match, int Backward);
	void TSAttachGlyph(TS_glyph_storage *Storage, TS_glyph *Parent, TS_glyph *Child, int32_t X, int32_t Y);
	void TSSetLookupOnePastLastGlyph(TS_shape_scratchpad *Scratchpad, size_t Index, TS_glyph *Glyph);

	typedef uint32_t TScursive_flags;

	enum TScursive_flags_enum
	{
		QOR_PP_TS__CURSIVE_FLAG_NONE,
		QOR_PP_TS__CURSIVE_FLAG_START = (1 << 0),
		QOR_PP_TS__CURSIVE_FLAG_END = (1 << 1),
	};

	TScursive_flags TSGetCursiveFlags(TS_glyph *Glyph);
	void TSSetCursiveFlags(TS_glyph *Glyph, TScursive_flags CursiveFlags);
	bool TSDoSingleAdjustment(TS_shape_scratchpad *Scratchpad, TS_shape_config *Config, TS_glyph_storage *Storage, TSlookup_list *LookupList, size_t LookupIndex, size_t SubtableIndex, TSunpacked_lookup Lookup, uint16_t *Base, TS_glyph *CurrentGlyph, size_t StartIndex, TSskip_flags RequestedSkipFlags, size_t Depth);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_GPOS_ADJUST