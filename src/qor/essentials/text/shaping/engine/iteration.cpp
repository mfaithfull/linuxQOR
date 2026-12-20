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

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_access.h"
#include "../font/blob.h"
#include "../engine/iteration.h"

namespace qor{ namespace textshaping{

	TSiterate_features TSIterateFeatures(TS_shape_config *Config, TS_shaping_table ShapingTable, TSfeature_set EnabledFeatures)
	{
		TSiterate_features Result = QOR_PP_TS__ZERO;
		TS_blob_table_id TableId = (ShapingTable == QOR_PP_TS_SHAPING_TABLE_GSUB) ? QOR_PP_TS_BLOB_TABLE_ID_GSUB : QOR_PP_TS_BLOB_TABLE_ID_GPOS;

		TSgsub_gpos *Header = TSBlobTableDataType(Config->Font->Blob, TableId, TSgsub_gpos);
		if(Header)
		{
			// @Incomplete
			// if(Header->Minor == 1)
			// {
			//   Result.FeatureVariations = QOR_PP_TS__POINTER_OFFSET(TSfeature_variations, Header, Header->FeatureVariationsOffset);
			// }

			Result.FeatureList = QOR_PP_TS__POINTER_OFFSET(TSfeature_list, Header, TSReadU16Unaligned(&Header->FeatureListOffset));
			Result.Header = Header;
			Result.Langsys = Config->Langsys[ShapingTable];
			Result.EnabledFeatures = EnabledFeatures;
		}

		return Result;
	}

	bool TSIsValidFeatureIteration(TSiterate_features *It)
	{
		bool Result = It->Langsys != 0;
		return Result;
	}

	bool TSNextFeature(TSiterate_features *It)
	{
		bool Result = 0;
		It->Feature = 0;

		if(TSIsValidFeatureIteration(It))
		{
			uint16_t *FeatureIndices = QOR_PP_TS__POINTER_AFTER(uint16_t, It->Langsys);
			// @Incomplete
			// TSfeature_variations *FeatureVariations = It->FeatureVariations;
			while(It->FeatureIndex < It->Langsys->FeatureIndexCount)
			{
				TSfeature_pointer Feature = TSGetFeature(It->FeatureList, TSReadU16Unaligned(&FeatureIndices[It->FeatureIndex]));

				// We might need to swap out this feature with another.
				// Check for variations.
				// @Incomplete
				//if(FeatureVariations)
				//{
				//  QOR_PP_TS__FOR(VariationIndex, 0, FeatureVariations->RecordCount)
				//  {
				//    TSfeature_variation_pointer Variation = TSGetFeatureVariation(FeatureVariations, VariationIndex);
				//    QOR_PP_TS__FOR(ConditionIndex, 0, Variation.ConditionSet->Count)
				//    {
				//      TScondition_1 *Condition = TSGetCondition(Variation.ConditionSet, ConditionIndex);
				//      QOR_PP_TS_ASSERT(0);
				//    }
				//  }
				//}

				It->FeatureIndex += 1;

				uint32_t FeatureId = TSFeatureTagToId(Feature.Tag);
				if(TSContainsFeature(&It->EnabledFeatures, FeatureId))
				{
					It->Feature = Feature.Feature;
					It->CurrentFeatureTag = Feature.Tag;
					if(FeatureId && (FeatureId <= 32))
					{
						It->CurrentFeatureFlag = (1u << (FeatureId - 1)) & QOR_PP_TS__GLYPH_FEATURE_MASK;
					}
					Result = 1;

					break;
				}
			}
		}

		return Result;
	}

	TSiterate_lookups TSIterateLookups(TSlookup_list *List, TSfeature *Feature)
	{
		TSiterate_lookups Result = QOR_PP_TS__ZERO;
		Result.LookupList = List;
		Result.Feature = Feature;

		return Result;
	}

	bool TSNextLookup(TSiterate_lookups *It)
	{
		bool Result = 0;
		TSfeature *Feature = It->Feature;

		if(It->LookupList && Feature && (It->LookupIndexIndex < TSReadU16Unaligned(&Feature->LookupIndexCount)))
		{
			uint16_t *LookupIndices = QOR_PP_TS__POINTER_AFTER(uint16_t, Feature);

			It->LookupIndex = TSReadU16Unaligned(&LookupIndices[It->LookupIndexIndex]);
			It->Lookup = TSGetLookup(It->LookupList, It->LookupIndex);

			Result = 1;
			It->LookupIndexIndex += 1;
		}

		return Result;
	}

}}//qor::textshaping