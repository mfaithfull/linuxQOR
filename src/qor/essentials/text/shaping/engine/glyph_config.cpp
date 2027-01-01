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

// doc: docs/src/qor/essentials/text/shaping/engine/glyph_config.md

#include "src/configuration/configuration.h"

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_access.h"
#include "../engine/lookup_filter.h"
#include "../font/blob.h"
#include "../engine/iteration.h"
#include "../engine/glyph_storage.h"
#include "../core/allocator.h"
#include "../core/hash.h"
#include "../engine/glyph_config.h"

namespace qor{ namespace textshaping{

	uint32_t TSGlyphConfigHash(TS_shape_config *ShapeConfig, TS_feature_override *Overrides, size_t OverrideCount)
	{
		TSmurmur_state Murmur;
		TSMurmurBegin(&Murmur, ShapeConfig->Uid.Data[0] ^ ShapeConfig->Uid.Data[1] ^ ShapeConfig->Uid.Data[2] ^ ShapeConfig->Uid.Data[3]);

		// Note that different override orders will result in different hashes.
		QOR_PP_TS__FOR(OverrideIndex, 0, OverrideCount)
		{
			TS_feature_override *Override = &Overrides[OverrideIndex];

			TSMurmurAbsorb(&Murmur, Override->Tag);
			TSMurmurAbsorb(&Murmur, (uint32_t)Override->Value);
		}

		uint32_t Result = TSMurmurFinalize(&Murmur);
		return Result;
	}

	TS_glyph_config *TSPlaceGlyphConfig(TS_shape_config *ShapeConfig, TS_feature_override *Overrides, int OverrideCount, void *Memory, size_t *Size_)
	{
		TSpointer_bump_allocator Bump = TSPointerBumpAllocator(Memory);
		TS_glyph_config *Result = TSPointerPushType(&Bump, TS_glyph_config);

		if(ShapeConfig)
		{
			if(Memory)
			{
				std::memset(Result, 0, sizeof(*Result));
			}

			size_t SequentialLookupCount = TSSequentialLookupCount(ShapeConfig);
			size_t LastSequentialLookupIndex = (SequentialLookupCount) ? (SequentialLookupCount - 1) : 0;
			TSmatrix_index LastRowEntryMatrixIndex = TSIdSequentialLookupMatrixIndex(LastSequentialLookupIndex, 0, SequentialLookupCount);
			size_t MatrixRowSizeInBytes = sizeof(uint32_t) * (LastRowEntryMatrixIndex.WordIndex + 1);
			uint32_t *EnabledLookupBits = (uint32_t *)TSPointerPush(&Bump, MatrixRowSizeInBytes, std::alignment_of<uint32_t>::value);
			uint32_t *DisabledLookupBits = (uint32_t *)TSPointerPush(&Bump, MatrixRowSizeInBytes, std::alignment_of<uint32_t>::value);
			if(Memory)
			{
				std::memset(EnabledLookupBits, 0, MatrixRowSizeInBytes);
				std::memset(DisabledLookupBits, 0, MatrixRowSizeInBytes);
			}

			TS_glyph_flags EnabledFilterFlags = 0;
			TS_glyph_flags DisabledFilterFlags = 0;

			TSenabled_lookup NonBinaryEnabledLookups[QOR_PP_TS_MAX_SIMULTANEOUS_FEATURES];
			size_t NonBinaryEnabledLookupCount = 0;

			TSfeature_set OverriddenFeatures = QOR_PP_TS__ZERO;
			QOR_PP_TS__FOR(OverrideIndex, 0, (size_t)OverrideCount)
			{
				TS_feature_override *Override = &Overrides[OverrideIndex];
				TSAddFeature(&OverriddenFeatures, TSFeatureTagToId(Override->Tag));

				TS_glyph_flags *Flags = Override->Value ? &EnabledFilterFlags : &DisabledFilterFlags;

				switch(Override->Tag)
				{
				case QOR_PP_TS_FEATURE_TAG_isol: *Flags |= QOR_PP_TS_GLYPH_FLAG_ISOL; break;
				case QOR_PP_TS_FEATURE_TAG_fina: *Flags |= QOR_PP_TS_GLYPH_FLAG_FINA; break;
				case QOR_PP_TS_FEATURE_TAG_fin2: *Flags |= QOR_PP_TS_GLYPH_FLAG_FIN2; break;
				case QOR_PP_TS_FEATURE_TAG_fin3: *Flags |= QOR_PP_TS_GLYPH_FLAG_FIN3; break;
				case QOR_PP_TS_FEATURE_TAG_medi: *Flags |= QOR_PP_TS_GLYPH_FLAG_MEDI; break;
				case QOR_PP_TS_FEATURE_TAG_med2: *Flags |= QOR_PP_TS_GLYPH_FLAG_MED2; break;
				case QOR_PP_TS_FEATURE_TAG_init: *Flags |= QOR_PP_TS_GLYPH_FLAG_INIT; break;
				case QOR_PP_TS_FEATURE_TAG_ljmo: *Flags |= QOR_PP_TS_GLYPH_FLAG_LJMO; break;
				case QOR_PP_TS_FEATURE_TAG_vjmo: *Flags |= QOR_PP_TS_GLYPH_FLAG_VJMO; break;
				case QOR_PP_TS_FEATURE_TAG_tjmo: *Flags |= QOR_PP_TS_GLYPH_FLAG_TJMO; break;
				case QOR_PP_TS_FEATURE_TAG_rphf: *Flags |= QOR_PP_TS_GLYPH_FLAG_RPHF; break;
				case QOR_PP_TS_FEATURE_TAG_blwf: *Flags |= QOR_PP_TS_GLYPH_FLAG_BLWF; break;
				case QOR_PP_TS_FEATURE_TAG_half: *Flags |= QOR_PP_TS_GLYPH_FLAG_HALF; break;
				case QOR_PP_TS_FEATURE_TAG_pstf: *Flags |= QOR_PP_TS_GLYPH_FLAG_PSTF; break;
				case QOR_PP_TS_FEATURE_TAG_abvf: *Flags |= QOR_PP_TS_GLYPH_FLAG_ABVF; break;
				case QOR_PP_TS_FEATURE_TAG_pref: *Flags |= QOR_PP_TS_GLYPH_FLAG_PREF; break;
				case QOR_PP_TS_FEATURE_TAG_numr: *Flags |= QOR_PP_TS_GLYPH_FLAG_NUMR; break;
				case QOR_PP_TS_FEATURE_TAG_frac: *Flags |= QOR_PP_TS_GLYPH_FLAG_FRAC; break;
				case QOR_PP_TS_FEATURE_TAG_dnom: *Flags |= QOR_PP_TS_GLYPH_FLAG_DNOM; break;
				case QOR_PP_TS_FEATURE_TAG_cfar: *Flags |= QOR_PP_TS_GLYPH_FLAG_CFAR; break;
				}
			}

			QOR_PP_TS__FOR(ShapingTable, 0, QOR_PP_TS_SHAPING_TABLE_COUNT)
			{
				// @Duplication
				TSgsub_gpos *GsubGpos = TSBlobTableDataType(ShapeConfig->Font->Blob, (ShapingTable == QOR_PP_TS_SHAPING_TABLE_GSUB) ? QOR_PP_TS_BLOB_TABLE_ID_GSUB : QOR_PP_TS_BLOB_TABLE_ID_GPOS, TSgsub_gpos);

				size_t FirstSequentialLookupIndex = 0;
				size_t OnePastLastSequentialLookupIndex = TSGsubSequentialLookupCount(ShapeConfig);
				if(ShapingTable == QOR_PP_TS_SHAPING_TABLE_GPOS)
				{
					FirstSequentialLookupIndex = OnePastLastSequentialLookupIndex;
					OnePastLastSequentialLookupIndex = TSSequentialLookupCount(ShapeConfig);
				}

				TSlookup_list *LookupList = TSGetLookupList(GsubGpos);

				TSiterate_features IterateFeatures = TSIterateFeatures(ShapeConfig, (TS_shaping_table)ShapingTable, OverriddenFeatures);

				while(TSNextFeature(&IterateFeatures))
				{
					TS_feature_override *FoundOverride = 0;

					QOR_PP_TS__FOR(OverrideIndex, 0, (size_t)OverrideCount)
					{
						TS_feature_override *Override = &Overrides[OverrideIndex];

						if(Override->Tag == IterateFeatures.CurrentFeatureTag)
						{
							FoundOverride = Override;

							break;
						}
					}

					// @Robustness: Why did we check for unregistered features here?
					// if(!FoundOverride &&
					//    (TSFeatureTagToId(IterateFeatures.CurrentFeatureTag) == QOR_PP_TS__FEATURE_ID_UNREGISTERED))
					// {
					//   continue;
					// }
					if(FoundOverride)
					{
						TSiterate_lookups IterateLookups = TSIterateLookups(LookupList, IterateFeatures.Feature);

						while(TSNextLookup(&IterateLookups))
						{
							if(IterateLookups.Lookup)
							{
								uint16_t LookupIndex = IterateLookups.LookupIndex;
								size_t FoundSequentialLookupIndex = 0;
								bool Found = 0;
								QOR_PP_TS__FOR(SequentialLookupIndex, FirstSequentialLookupIndex, OnePastLastSequentialLookupIndex)
								{
									TSsequential_lookup *SequentialLookup = &TSshape_config_SequentialLookups(ShapeConfig)[SequentialLookupIndex];

									if(SequentialLookup->LookupIndex == LookupIndex)
									{
										FoundSequentialLookupIndex = SequentialLookupIndex;
										Found = 1;

										break;
									}
								}

								if(Found)
								{
									TSmatrix_index SequentialMatrixIndex = TSIdSequentialLookupMatrixIndex(FoundSequentialLookupIndex, 0, SequentialLookupCount);
									if(FoundOverride->Value)
									{
										if(Memory)
										{
											EnabledLookupBits[SequentialMatrixIndex.WordIndex] |= 1u << SequentialMatrixIndex.BitIndex;
										}

										if((FoundOverride->Value > 1) &&
											(NonBinaryEnabledLookupCount < QOR_PP_TS_MAX_SIMULTANEOUS_FEATURES))
										{
											TSenabled_lookup *NewEnabled = &NonBinaryEnabledLookups[NonBinaryEnabledLookupCount++];
											NewEnabled->SequentialLookupIndex = (uint16_t)FoundSequentialLookupIndex;
											NewEnabled->Value = (uint16_t)FoundOverride->Value;
										}
									}
									else
									{
										if(Memory)
										{
											DisabledLookupBits[SequentialMatrixIndex.WordIndex] |= 1u << SequentialMatrixIndex.BitIndex;
										}
									}
								}
							}
						}
					}
				}
			}

			TSenabled_lookup *OutNonBinaryEnabledLookups = 0;
			if(NonBinaryEnabledLookupCount)
			{
				OutNonBinaryEnabledLookups = TSPointerPushArray(&Bump, TSenabled_lookup, NonBinaryEnabledLookupCount);
				if(Memory)
				{
					std::memcpy(OutNonBinaryEnabledLookups, NonBinaryEnabledLookups, sizeof(*NonBinaryEnabledLookups) * NonBinaryEnabledLookupCount);
				}
			}

			if(Memory)
			{
				Result->NonBinaryEnabledLookups = OutNonBinaryEnabledLookups;
				Result->NonBinaryEnabledLookupCount = (uint32_t)NonBinaryEnabledLookupCount;
				Result->EnabledLookupBits = EnabledLookupBits;
				Result->DisabledLookupBits = DisabledLookupBits;
				Result->EnabledFilterFlags = EnabledFilterFlags;
				Result->DisabledFilterFlags = DisabledFilterFlags;
			}
		}

		if(!Memory)
		{
			// Pad to alignment to accept any memory address.
			*Size_ = Bump.At - (size_t)Memory + std::alignment_of<TS_glyph_config>::value - 1;
		}

		return Result;
	}

	int TS_SizeOfGlyphConfig(TS_shape_config *ShapeConfig, TS_feature_override *Overrides, int OverrideCount)
	{
		size_t Result;
		TSPlaceGlyphConfig(ShapeConfig, Overrides, OverrideCount, 0, &Result);
		return (int)Result;
	}

	TS_glyph_config *TS_PlaceGlyphConfig(TS_shape_config *ShapeConfig, TS_feature_override *Overrides, int OverrideCount, void *Memory)
	{
		size_t Size = 0;
		TS_glyph_config *Result = TSPlaceGlyphConfig(ShapeConfig, Overrides, OverrideCount, Memory, &Size);
		return Result;
	}

	TS_glyph_config *TS_CreateGlyphConfig(TS_shape_config *ShapeConfig, TS_feature_override *Overrides, int OverrideCount, TS_allocator_function *Allocator, void *AllocatorData)
	{
		if(!Allocator)
		{
			// D4: non-QOR allocation. Default allocator fallback; see shaping/status.md.
			Allocator = TSDefaultAllocator;
		}

		TS_glyph_config *Result = TS_PlaceGlyphConfig(ShapeConfig, Overrides, OverrideCount, TSAllocatorAllocate(Allocator, AllocatorData, (size_t)TS_SizeOfGlyphConfig(ShapeConfig, Overrides, OverrideCount)));

		if(Result)
		{
			Result->Allocator = Allocator;
			Result->AllocatorData = AllocatorData;
		}

		return Result;
	}

	void TS_DestroyGlyphConfig(TS_glyph_config *Config)
	{
		if(Config && Config->Allocator)
		{
			TSAllocatorFree(Config->Allocator, Config->AllocatorData, Config);
		}
	}

}}//qor::textshaping