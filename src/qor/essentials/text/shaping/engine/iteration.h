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

// doc: docs/src/qor/essentials/text/shaping/engine/iteration.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_ITERATION
#define QOR_PP_H_TEXT_SHAPING_ENGINE_ITERATION

namespace qor{ namespace textshaping{

	struct TSiterate_features
	{
		TSgsub_gpos *Header;
		TSfeature_list *FeatureList;
		// @Incomplete
		// TSfeature_variations *FeatureVariations;
		TSlangsys *Langsys;

		TSfeature_set EnabledFeatures;

		uint32_t CurrentFeatureTag;
		uint32_t CurrentFeatureFlag;

		uint32_t FeatureIndex;
		TSfeature *Feature;
	};

	TSiterate_features TSIterateFeatures(TS_shape_config *Config, TS_shaping_table ShapingTable, TSfeature_set EnabledFeatures);
	bool TSIsValidFeatureIteration(TSiterate_features *It);
	bool TSNextFeature(TSiterate_features *It);

	struct TSiterate_lookups
	{
		TSlookup_list *LookupList;
		TSfeature *Feature;

		TSlookup *Lookup;
		uint16_t LookupIndex;

		uint32_t LookupIndexIndex;
	};

	TSiterate_lookups TSIterateLookups(TSlookup_list *List, TSfeature *Feature);
	bool TSNextLookup(TSiterate_lookups *It);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_ITERATION