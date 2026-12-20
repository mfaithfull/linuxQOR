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

// doc: docs/src/qor/essentials/text/shaping/engine/gsub_substitution.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_GSUB_SUBSTITUTION
#define QOR_PP_H_TEXT_SHAPING_ENGINE_GSUB_SUBSTITUTION

namespace qor{ namespace textshaping{

	typedef uint32_t TSsubstitution_result_flags;

	enum TSsubstitution_result_flags_enum
	{
		QOR_PP_TS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION = (1 << 0),
		QOR_PP_TS__SUBSTITUTION_RESULT_FLAG_TRIED_TO_INSERT_WHILE_CHECK_ONLY = (1 << 1),
		QOR_PP_TS__SUBSTITUTION_RESULT_FLAG_MATCHED_SEQUENCE = (1 << 2),
	};

	void TSBeginLookupApplication(TS_shape_scratchpad *Scratchpad, TS_glyph *Glyph);
	TS_glyph *TSEndLookupApplication(TS_shape_scratchpad *Scratchpad);
	size_t TSCurrentBakedFeatureStageIndex(TS_shape_scratchpad *Scratchpad);
	uint16_t TSNextGlyphUid(TS_shape_scratchpad *Scratchpad);
	TSsubstitution_result_flags TSDoSubstitution(TS_shape_scratchpad *Scratchpad, TS_shape_config *Config, TS_glyph_storage *Storage, TSlookup_list *LookupList, size_t SequentialLookupIndex, uint16_t FeatureValue, TSgsub_frame *Frames, size_t *FrameCount_, int CheckOnly, TSskip_flags RequestedSkipFlags, uint32_t GeneratedGlyphFlags);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_GSUB_SUBSTITUTION