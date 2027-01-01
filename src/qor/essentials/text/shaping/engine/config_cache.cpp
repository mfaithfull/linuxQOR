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

// doc: docs/src/qor/essentials/text/shaping/engine/config_cache.md

#include "src/configuration/configuration.h"

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../core/allocator.h"
#include "../engine/glyph_config.h"
#include "../engine/config_cache.h"

namespace qor{ namespace textshaping{

	bool TSUidEquals(TS_uid A, TS_uid B)
	{
		bool Result = (A.Data[0] == B.Data[0]) &
											(A.Data[1] == B.Data[1]) &
											(A.Data[2] == B.Data[2]) &
											(A.Data[3] == B.Data[3]);
		return Result;
	}

	TSfifo_bin_allocation TSFifoBinPush(TSfifo_bin *Bin, size_t BinSize, size_t Size, size_t Alignment)
	{
		// This assumes the bin is aligned at least to Alignment.
		size_t WriteCursorWrapped = Bin->WriteCursor & (BinSize - 1);
		size_t AlignmentWriteCursorIncrement = Alignment - (WriteCursorWrapped & (Alignment - 1));
		size_t WriteCursorAligned = QOR_PP_TS__ROUND_UP_POW2(WriteCursorWrapped, Alignment);

		char *Pointer = Bin->Base + WriteCursorAligned;
		char *OnePastLastBinByte = Bin->Base + BinSize;
		if((Pointer + Size) > OnePastLastBinByte)
		{
			Bin->WriteCursor += (uint32_t)(BinSize - WriteCursorWrapped);
			AlignmentWriteCursorIncrement = 0;

			Pointer = Bin->Base;
		}

		TSfifo_bin_allocation Result = QOR_PP_TS__ZERO;
		Result.Pointer = (void *)Pointer;
		Result.WriteCursor = Bin->WriteCursor;

		Bin->WriteCursor += (uint32_t)(AlignmentWriteCursorIncrement + Size);
		return Result;
	}

	bool TSU32WrappingNewer(uint32_t A, uint32_t B)
	{
		uint32_t D = A - B;
		bool Result = (int32_t)D > 0;
		return Result;
	}

	TS_shape_config *TSFindOrCreateShapeConfig(TS_shape_context *Context, TSinterned_context_font_info *FontInfo, TS_script Script, TS_language Language)
	{
		TS_shape_config *Result = 0;

		if(FontInfo && FontInfo->Font)
		{
			if((Context->FindOrCreateShapeConfigTimestamp % 32) == 31)
			{
				for(TSexisting_shape_config_block *ExistingBlock = (TSexisting_shape_config_block *)Context->ExistingShapeConfigBlockSentinel.Next;
						TSExistingShapeConfigBlockIsValid(Context, ExistingBlock);
						ExistingBlock = (TSexisting_shape_config_block *)ExistingBlock->Header.Next)
				{
					uint32_t OccupiedBits = ExistingBlock->OccupiedBits;
					uint32_t NewOccupiedBits = OccupiedBits;

					while(OccupiedBits)
					{
						size_t ExistingIndex = TSLsbPositionOrBitWidth32(OccupiedBits);
						TSexisting_shape_config *Existing = &ExistingBlock->Items[ExistingIndex];

						if(Existing->CacheBinIndex < QOR_PP_TS__SHAPE_CONFIG_CACHE_BIN_COUNT)
						{
							TSfifo_bin *Bin = &Context->ShapeConfigCacheBins[Existing->CacheBinIndex];
							uint32_t BinSize = TSShapeConfigCacheBinSizes[Existing->CacheBinIndex + 1];
							uint32_t WrappedDistance = (Existing->ConfigWriteCursor + BinSize) - Bin->WriteCursor;

							if(WrappedDistance > 0x7FFFFFFFu)
							{
								NewOccupiedBits &= ~(1u << ExistingIndex);
							}
						}

						OccupiedBits &= ~(1u << ExistingIndex);
					}

					ExistingBlock->OccupiedBits = NewOccupiedBits;
				}
			}
			Context->FindOrCreateShapeConfigTimestamp += 1;
			uint32_t CurrentTimestamp = Context->FindOrCreateShapeConfigTimestamp;

			TS_uid Uid;
			TS_PlaceShapeConfig2(FontInfo->Font, Script, Language, FontInfo->VariationVector, 0, &Uid);

			uint32_t EmptyIndex = 0;
			TSexisting_shape_config_block *EmptyBlock = 0;
			for(TSexisting_shape_config_block *ExistingBlock = (TSexisting_shape_config_block *)Context->ExistingShapeConfigBlockSentinel.Next;
					TSExistingShapeConfigBlockIsValid(Context, ExistingBlock);
					ExistingBlock = (TSexisting_shape_config_block *)ExistingBlock->Header.Next)
			{
				uint32_t OccupiedBits = ExistingBlock->OccupiedBits;

				if(!EmptyBlock &&
					(OccupiedBits != ~0u))
				{
					EmptyBlock = ExistingBlock;
					EmptyIndex = TSLsbPositionOrBitWidth32(~OccupiedBits);
				}

				while(OccupiedBits)
				{
					size_t ExistingIndex = TSLsbPositionOrBitWidth32(OccupiedBits);
					TSexisting_shape_config *Existing = &ExistingBlock->Items[ExistingIndex];

					if((Existing->FontHash == FontInfo->Hash) &&
						TSUidEquals(Existing->Config->Uid, Uid))
					{
						size_t ExistingBinIndex = Existing->CacheBinIndex;
						if(ExistingBinIndex < QOR_PP_TS__SHAPE_CONFIG_CACHE_BIN_COUNT)
						{
							TSfifo_bin *ExistingBin = &Context->ShapeConfigCacheBins[ExistingBinIndex];
							uint32_t ExistingBinSize = TSShapeConfigCacheBinSizes[ExistingBinIndex + 1];
							uint32_t BinWriteCursor = ExistingBin->WriteCursor;
							uint32_t ConfigWriteCursor = Existing->ConfigWriteCursor;

							uint32_t MaxValidWriteCursor = ConfigWriteCursor + ExistingBinSize;
							uint32_t WrappedDistance = MaxValidWriteCursor - BinWriteCursor;
							if(WrappedDistance > 0x7FFFFFFFu)
							{
								// We got overwritten. Invalidate.
								ExistingBlock->OccupiedBits &= ~(1u << ExistingIndex);

								EmptyBlock = ExistingBlock;
								EmptyIndex = (uint32_t)ExistingIndex;
							}
							else
							{
								if(WrappedDistance <= (ExistingBinSize / 4 + ExistingBinSize / 16))
								{
									// We are close to being invalidated. Copy ourselves to the front.
									size_t ExistingConfigSize = Existing->Config->SizeNotCountingAlignment;
									TSfifo_bin_allocation To = TSFifoBinPush(ExistingBin, ExistingBinSize, ExistingConfigSize, std::alignment_of<TS_shape_config>::value);

									std::memmove(To.Pointer, Existing->Config, ExistingConfigSize);

									Existing->Config = (TS_shape_config *)To.Pointer;
									Existing->ConfigWriteCursor = To.WriteCursor;
									Existing->LastUsedTimestamp = CurrentTimestamp;
								}

								Result = Existing->Config;
							}
						}
						else
						{
							Result = Existing->Config;
						}

						goto DoneFindingShapeConfig;
					}

					OccupiedBits &= ~(1u << ExistingIndex);
				}
			}
			DoneFindingShapeConfig:;

			if(!Result)
			{
				if(!EmptyBlock)
				{
					// D4: non-QOR allocation. Existing-shape-config blocks pushed via the
					// config arena (its allocator defaults to TSDefaultAllocator); see
					// shaping/status.md.
					EmptyBlock = TSPushType(&Context->ConfigArena, TSexisting_shape_config_block);
					if(!EmptyBlock)
					{
						Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;

						return 0;
					}

					QOR_PP_TS__DLLIST_INSERT_BEFORE(&EmptyBlock->Header, &Context->ExistingShapeConfigBlockSentinel);
					EmptyBlock->OccupiedBits = 0;
					EmptyIndex = 0;
				}

				TSarena_lifetime ScratchLifetime = QOR_PP_TS__ZERO;
				TS_shape_config *ScratchConfig = 0;

				size_t ResultSize = TS_SizeOfShapeConfig2(FontInfo->Font, Script, Language, FontInfo->VariationVector);

				if(ResultSize > 2048)
				{
					ScratchLifetime = TSBeginLifetime(&Context->ScratchArena);
					// D4: non-QOR allocation. Large scratch configs created via the scratch
					// arena (its allocator defaults to TSDefaultAllocator); see
					// shaping/status.md.
					ScratchConfig = TS_CreateShapeConfig2(FontInfo->Font, Script, Language, FontInfo->VariationVector, TSArenaAllocator, &Context->ScratchArena, 0);
					if(!ScratchConfig)
					{
						Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
						return 0;
					}

					int MaximumOutputSize, ScratchSize;
					TS_CompressShapeConfigBufferSizes(ScratchConfig, &MaximumOutputSize, &ScratchSize);

					// D4: non-QOR allocation. Compressed-config memory and scratch buffers
					// pushed via the scratch arena (its allocator defaults to
					// TSDefaultAllocator); see shaping/status.md.
					void *CompressedMemory = TSPushSize(&Context->ScratchArena, MaximumOutputSize, std::alignment_of<TS_shape_config>::value);
					void *Scratch = TSPushSize(&Context->ScratchArena, ScratchSize, 8);
					if(!CompressedMemory || !Scratch)
					{
						Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
						return 0;
					}

					int ActualCompressedSize;
					TS_shape_config *CompressedScratchConfig = TS_CompressShapeConfig(ScratchConfig, Scratch, CompressedMemory, MaximumOutputSize, &ActualCompressedSize);
					if(CompressedScratchConfig)
					{
						ScratchConfig = CompressedScratchConfig;
						ResultSize = (size_t)ActualCompressedSize;
					}
				}

				size_t ResultBinMaxElementSize = 0;
				size_t ResultBinSize = 0;
				size_t ResultBinIndex = 0;
				uint32_t ResultWriteCursor = 0;
				for(;
						ResultBinIndex < QOR_PP_TS__SHAPE_CONFIG_CACHE_BIN_COUNT;
						++ResultBinIndex)
				{
					ResultBinMaxElementSize = TSShapeConfigCacheBinSizes[ResultBinIndex];
					ResultBinSize = TSShapeConfigCacheBinSizes[ResultBinIndex + 1];

					if(ResultSize <= ResultBinMaxElementSize)
					{
						break;
					}
				}

				TSexisting_shape_config *NewExisting = &EmptyBlock->Items[EmptyIndex];
				NewExisting->CacheBinIndex = (uint32_t)ResultBinIndex;
				NewExisting->LastUsedTimestamp = CurrentTimestamp;
				NewExisting->FontHash = FontInfo->Hash;

				if(ResultBinIndex < QOR_PP_TS__SHAPE_CONFIG_CACHE_BIN_COUNT)
				{
					TSfifo_bin *Bin = &Context->ShapeConfigCacheBins[ResultBinIndex];

					if(!Bin->Base)
					{
						// D4: non-QOR allocation. Config-cache bin bases pushed via the
						// permanent arena (its allocator defaults to TSDefaultAllocator);
						// see shaping/status.md.
						Bin->Base = (char *)TSPushSize(&Context->PermanentArena, ResultBinSize, std::alignment_of<TS_shape_config>::value);

						if(!Bin->Base)
						{
							Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;

							return 0;
						}
					}

					TSfifo_bin_allocation Allocation = TSFifoBinPush(Bin, ResultBinSize, ResultSize, std::alignment_of<TS_shape_config>::value);
					ResultWriteCursor = Allocation.WriteCursor;

					if(!ScratchConfig)
					{
						Result = TS_PlaceShapeConfig2(FontInfo->Font, Script, Language, FontInfo->VariationVector, Allocation.Pointer, 0);
					}
					else
					{
						std::memcpy(Allocation.Pointer, ScratchConfig, ResultSize);
						Result = (TS_shape_config *)Allocation.Pointer;
					}
				}
				else
				{
					if(Context->HugeShapeConfigCount >= QOR_PP_TS__HUGE_SHAPE_CONFIG_CAPACITY)
					{
						uint32_t OldestHugeConfigTimestamp = CurrentTimestamp + 1;
						TSexisting_shape_config_block *OldestHugeConfigBlock = 0;
						uint32_t OldestHugeConfigIndexWithinBlock = 0;
						size_t OldestHugeConfigIndex = 0;

						QOR_PP_TS__FOR(HugeShapeConfigIndex, 0, Context->HugeShapeConfigCount)
						{
							TShuge_shape_config *Huge = &Context->HugeShapeConfigs[HugeShapeConfigIndex];
							TSexisting_shape_config_block *HugeBlock = Huge->Block;
							uint32_t HugeTimestamp = HugeBlock->Items[Huge->IndexWithinBlock].LastUsedTimestamp;

							if(!TSU32WrappingNewer(HugeTimestamp, OldestHugeConfigTimestamp))
							{
								OldestHugeConfigTimestamp = HugeTimestamp;
								OldestHugeConfigBlock = HugeBlock;
								OldestHugeConfigIndexWithinBlock = Huge->IndexWithinBlock;
								OldestHugeConfigIndex = HugeShapeConfigIndex;
							}
						}

						if(OldestHugeConfigBlock)
						{
							TSexisting_shape_config *ToRemove = &OldestHugeConfigBlock->Items[OldestHugeConfigIndexWithinBlock];
							TS_DestroyShapeConfig(ToRemove->Config);
							ToRemove->Config = 0;
							OldestHugeConfigBlock->OccupiedBits &= ~(1u << OldestHugeConfigIndexWithinBlock);

							Context->HugeShapeConfigs[OldestHugeConfigIndex] = Context->HugeShapeConfigs[--Context->HugeShapeConfigCount];
						}
					}

					if(!ScratchConfig)
					{
						// D4: non-QOR allocation. Huge configs created via the permanent
						// arena's allocator (its allocator defaults to TSDefaultAllocator);
						// see shaping/status.md.
						Result = TS_CreateShapeConfig2(FontInfo->Font, Script, Language, FontInfo->VariationVector, Context->PermanentArena.Allocator, Context->PermanentArena.AllocatorData, 0);
						if(!Result)
						{
							Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
							return 0;
						}
					}
					else
					{
						// D4: non-QOR allocation. Huge compressed-config memory allocated via
						// the permanent arena's allocator (its allocator defaults to
						// TSDefaultAllocator); see shaping/status.md.
						Result = (TS_shape_config *)TSAllocatorAllocate(Context->PermanentArena.Allocator, Context->PermanentArena.AllocatorData, ResultSize);
						if(!Result)
						{
							Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
							return 0;
						}

						std::memcpy(Result, ScratchConfig, ResultSize);
					}

					TShuge_shape_config *NewHuge = &Context->HugeShapeConfigs[Context->HugeShapeConfigCount++];
					NewHuge->Block = EmptyBlock;
					NewHuge->IndexWithinBlock = (uint32_t)EmptyIndex;
				}

				NewExisting->ConfigWriteCursor = ResultWriteCursor;
				NewExisting->Config = Result;
				NewExisting->LastUsedTimestamp = CurrentTimestamp;

				EmptyBlock->OccupiedBits |= 1u << EmptyIndex;

				TSEndLifetime(&ScratchLifetime);
			}
		}

		return Result;
	}

	TS_glyph_config *TSFindOrCreateGlyphConfig(TS_shape_context *Context, TS_shape_config *ShapeConfig, TS_feature_override *FeatureOverrides, int FeatureOverrideCount)
	{
		TS_glyph_config *Result = 0;

		if(ShapeConfig &&
			(FeatureOverrideCount > 0))
		{
			if((Context->FindOrCreateGlyphConfigTimestamp % 32) == 31)
			{
				for(TSexisting_glyph_config_block *ExistingBlock = (TSexisting_glyph_config_block *)Context->ExistingGlyphConfigBlockSentinel.Next;
						TSExistingGlyphConfigBlockIsValid(Context, ExistingBlock);
						ExistingBlock = (TSexisting_glyph_config_block *)ExistingBlock->Header.Next)
				{
					uint32_t OccupiedBits = ExistingBlock->OccupiedBits;
					uint32_t NewOccupiedBits = OccupiedBits;

					while(OccupiedBits)
					{
						size_t ExistingIndex = TSLsbPositionOrBitWidth32(OccupiedBits);
						TSexisting_glyph_config *Existing = &ExistingBlock->Items[ExistingIndex];

						uint32_t WrappedDistance = (Existing->ConfigWriteCursor + QOR_PP_TS__GLYPH_CONFIG_CACHE_BIN_SIZE) - Context->GlyphConfigCacheBin.WriteCursor;
						if(WrappedDistance > 0x7FFFFFFFu)
						{
							NewOccupiedBits &= ~(1u << ExistingIndex);
						}

						OccupiedBits &= ~(1u << ExistingIndex);
					}

					ExistingBlock->OccupiedBits = NewOccupiedBits;
				}
			}
			Context->FindOrCreateGlyphConfigTimestamp += 1;

			uint32_t Hash = TSGlyphConfigHash(ShapeConfig, FeatureOverrides, (size_t)FeatureOverrideCount);

			TSexisting_glyph_config_block *EmptyBlock = 0;
			uint32_t EmptyIndex = 0;

			for(TSexisting_glyph_config_block *ExistingBlock = (TSexisting_glyph_config_block *)Context->ExistingGlyphConfigBlockSentinel.Next;
					TSExistingGlyphConfigBlockIsValid(Context, ExistingBlock);
					ExistingBlock = (TSexisting_glyph_config_block *)ExistingBlock->Header.Next)
			{
				uint32_t OccupiedBits = ExistingBlock->OccupiedBits;

				if(!EmptyBlock &&
					(OccupiedBits != ~0u))
				{
					EmptyBlock = ExistingBlock;
					EmptyIndex = TSLsbPositionOrBitWidth32(~OccupiedBits);
				}

				while(OccupiedBits)
				{
					size_t ExistingIndex = TSLsbPositionOrBitWidth32(OccupiedBits);
					TSexisting_glyph_config *Existing = &ExistingBlock->Items[ExistingIndex];

					if(Hash == Existing->Hash)
					{
						TSfifo_bin *ExistingBin = &Context->GlyphConfigCacheBin;

						uint32_t BinWriteCursor = ExistingBin->WriteCursor;
						uint32_t ConfigWriteCursor = Existing->ConfigWriteCursor;
						uint32_t MaxValidWriteCursor = ConfigWriteCursor + QOR_PP_TS__GLYPH_CONFIG_CACHE_BIN_SIZE;
						uint32_t WrappedDistance = MaxValidWriteCursor - BinWriteCursor;
						if(WrappedDistance > 0x7FFFFFFFu)
						{
							// We got overwritten. Invalidate.
							ExistingBlock->OccupiedBits &= ~(1u << ExistingIndex);

							EmptyBlock = ExistingBlock;
							EmptyIndex = (uint32_t)ExistingIndex;
						}
						else
						{
							if(WrappedDistance <= (QOR_PP_TS__GLYPH_CONFIG_CACHE_BIN_SIZE / 4 + QOR_PP_TS__GLYPH_CONFIG_CACHE_BIN_SIZE / 16))
							{
								// We are close to being invalidated. Copy ourselves to the front.
								size_t ExistingConfigSize = Existing->ConfigSize;
								TSfifo_bin_allocation To = TSFifoBinPush(ExistingBin, QOR_PP_TS__GLYPH_CONFIG_CACHE_BIN_SIZE, ExistingConfigSize, std::alignment_of<TS_shape_config>::value);

								std::memmove(To.Pointer, Existing->GlyphConfig, ExistingConfigSize);

								Existing->GlyphConfig = (TS_glyph_config *)To.Pointer;
								Existing->ConfigWriteCursor = To.WriteCursor;
							}

							Result = Existing->GlyphConfig;
						}

						goto DoneFindingGlyphConfig;
					}

					OccupiedBits &= ~(1u << ExistingIndex);
				}
			}
			DoneFindingGlyphConfig:;

			if(!Result)
			{
				if(!Context->GlyphConfigCacheBin.Base)
				{
					// D4: non-QOR allocation. Glyph-config cache bin base pushed via the
					// permanent arena (its allocator defaults to TSDefaultAllocator);
					// see shaping/status.md.
					Context->GlyphConfigCacheBin.Base = (char *)TSPushSize(&Context->PermanentArena, QOR_PP_TS__GLYPH_CONFIG_CACHE_BIN_SIZE, std::alignment_of<TS_glyph_config>::value);
					if(!Context->GlyphConfigCacheBin.Base)
					{
						Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;

						return 0;
					}
				}

				if(!EmptyBlock)
				{
					// D4: non-QOR allocation. Existing-glyph-config blocks pushed via the
					// config arena (its allocator defaults to TSDefaultAllocator); see
					// shaping/status.md.
					EmptyBlock = TSPushType(&Context->ConfigArena, TSexisting_glyph_config_block);
					if(!EmptyBlock)
					{
						Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;

						return 0;
					}

					QOR_PP_TS__DLLIST_INSERT_BEFORE(&EmptyBlock->Header, &Context->ExistingGlyphConfigBlockSentinel);
					EmptyBlock->OccupiedBits = 0;
				}

				size_t Size = TS_SizeOfGlyphConfig(ShapeConfig, FeatureOverrides, FeatureOverrideCount);
				TSfifo_bin_allocation Allocation = TSFifoBinPush(&Context->GlyphConfigCacheBin, QOR_PP_TS__GLYPH_CONFIG_CACHE_BIN_SIZE, Size, std::alignment_of<TS_glyph_config>::value);

				Result = TS_PlaceGlyphConfig(ShapeConfig, FeatureOverrides, FeatureOverrideCount, Allocation.Pointer);

				TSexisting_glyph_config *Existing = &EmptyBlock->Items[EmptyIndex];
				Existing->FeatureOverrides = FeatureOverrides;
				Existing->FeatureOverrideCount = FeatureOverrideCount;
				Existing->GlyphConfig = Result;
				Existing->Hash = Hash;
				Existing->ConfigWriteCursor = Allocation.WriteCursor;
				Existing->ConfigSize = (uint32_t)Size;

				EmptyBlock->OccupiedBits |= 1u << EmptyIndex;
			}
		}

		return Result;
	}

}}//qor::textshaping