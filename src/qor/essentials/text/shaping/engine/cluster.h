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

// doc: docs/src/qor/essentials/text/shaping/engine/cluster.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_CLUSTER
#define QOR_PP_H_TEXT_SHAPING_ENGINE_CLUSTER

namespace qor{ namespace textshaping{

	TS_glyph TSSubstitute1(TS_shape_scratchpad *Scratchpad, TS_shape_config *Config, TS_glyph_storage *Storage, TSlookup_list *LookupList, TSfeature *Feature, TSskip_flags SkipFlags, TS_glyph *Glyph);

	struct TSattach_state
	{
		TSsyllabic_position CurrentPosition;
		TSsyllabic_position LastPositionThatWasNotPreBaseMatra;
		TS_indic_syllabic_class LastClass;
		TS_glyph *Start;
		TS_glyph *OnePastLast;
		TS_glyph *At;
	};

	TS_glyph *TSBeginCluster(TS_shape_scratchpad *Scratchpad, TS_glyph_storage *Storage, TS_glyph *Glyph);
	void TSEndCluster(TS_shape_scratchpad *Scratchpad, TS_glyph_storage *Storage);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_CLUSTER
