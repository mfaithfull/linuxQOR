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

// doc: docs/src/qor/essentials/text/shaping/engine/shape_scratchpad.md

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
#include "../font/blob.h"
#include "../engine/glyph_storage.h"
#include "../core/allocator.h"

namespace qor{ namespace textshaping{

	size_t TS_SizeOfShapeScratchpad(TS_shape_config *Config)
	{
		size_t DecompositionSize = sizeof(TS_glyph) * QOR_PP_TS__MAXIMUM_DECOMPOSITION_CODEPOINTS;
		size_t GsubSize = sizeof(TSgsub_frame) * QOR_PP_TS_LOOKUP_STACK_SIZE;
		size_t ScratchSize = QOR_PP_TS__MAX(DecompositionSize, GsubSize);

		size_t Result = sizeof(TS_shape_scratchpad) + ScratchSize;

		if(Config)
		{
			size_t BucketHeadersSize = sizeof(TSbucketed_glyph_block_header) * TSSequentialLookupCount(Config);

			Result += BucketHeadersSize;
		}

		return Result;
	}

	TS_shape_scratchpad *TS_PlaceShapeScratchpad(TS_shape_config *Config, void *Memory, TS_allocator_function *Allocator, void *AllocatorData)
	{
		TSpointer_bump_allocator Bump = TSPointerBumpAllocator(Memory);
		TS_shape_scratchpad *Result = TSPointerPushType(&Bump, TS_shape_scratchpad);
		std::memset(Result, 0, sizeof(*Result));

		if(!Allocator)
		{
			// D4: non-QOR allocation. Default allocator fallback; see shaping/status.md.
			Allocator = TSDefaultAllocator;
		}

		Result->Allocator = Allocator;
		Result->AllocatorData = AllocatorData;
		Result->Config = Config;

		// @Duplication with SizeOfShapeScratchpad().
		size_t DecompositionSize = sizeof(TS_glyph) * QOR_PP_TS__MAXIMUM_DECOMPOSITION_CODEPOINTS;
		size_t GsubSize = sizeof(TSgsub_frame) * QOR_PP_TS_LOOKUP_STACK_SIZE;
		size_t ScratchSize = QOR_PP_TS__MAX(DecompositionSize, GsubSize);

		Result->ScratchMemory = TSPointerPush(&Bump, ScratchSize, 1);

		if(Config)
		{
			size_t SequentialLookupCount = TSSequentialLookupCount(Config);
			Result->LookupGlyphBuckets = TSPointerPushArray(&Bump, TSbucketed_glyph_block_header, SequentialLookupCount);

			{
				TS_blob_header *Blob = Config->Font->Blob;

				Result->GlyphIdCount = Blob->GlyphCount;
				Result->LookupSubtableCount = Blob->LookupSubtableCount;
				Result->GposLookupIndexOffset = Blob->GposLookupIndexOffset;

				if(Blob->GlyphLookupSubtableMatrixOffsetFromStartOfFile)
				{
					Result->GlyphLookupSubtableMatrix = QOR_PP_TS__POINTER_OFFSET(uint32_t, Blob, Blob->GlyphLookupSubtableMatrixOffsetFromStartOfFile);
				}

				if(Blob->LookupSubtableIndexOffsetsOffsetFromStartOfFile)
				{
					Result->LookupSubtableIndexOffsets = QOR_PP_TS__POINTER_OFFSET(uint32_t, Blob, Blob->LookupSubtableIndexOffsetsOffsetFromStartOfFile);
				}

				TSgdef *Gdef = TSBlobTableDataType(Blob, QOR_PP_TS_BLOB_TABLE_ID_GDEF, TSgdef);
				if(Gdef &&
					(TSReadU16Unaligned(&Gdef->Major) == 1) &&
					(TSReadU16Unaligned(&Gdef->Minor) >= 3) &&
					TSReadU32Unaligned(&Gdef->ItemVariationStoreOffset))
				{
					Result->GdefItemVariationStore = QOR_PP_TS__POINTER_OFFSET(TSitem_variation_store, Gdef, TSReadU32Unaligned(&Gdef->ItemVariationStoreOffset));
				}
			}

			QOR_PP_TS__FOR(LookupIndex, 0, SequentialLookupCount)
			{
				TSbucketed_glyph_block_header *Sentinel = &Result->LookupGlyphBuckets[LookupIndex];

				QOR_PP_TS__DLLIST_SENTINEL_INIT(Sentinel);
			}

			Result->SequentialLookupCount = (uint32_t)SequentialLookupCount;
		}

		QOR_PP_TS__DLLIST_SENTINEL_INIT(&Result->FreeBucketedBlockSentinel);

		return Result;
	}

	TS_shape_scratchpad *TS_PlaceShapeScratchpadFixedMemory(TS_shape_config *Config, void *Memory, int Size)
	{
		TS_shape_scratchpad *Result = 0;
		size_t ScratchpadSize = TS_SizeOfShapeScratchpad(Config);
		size_t InitialSize = sizeof(TS_arena) + ScratchpadSize;

		if((Size >= 0) &&
			((size_t)Size >= InitialSize))
		{
			TS_arena *Arena = (TS_arena *)QOR_PP_TS__POINTER_OFFSET(TS_arena, Memory, ScratchpadSize);
			TSInitializeFixedMemoryArena(Arena, QOR_PP_TS__POINTER_AFTER(void, Arena), (size_t)Size - InitialSize);

			Result = TS_PlaceShapeScratchpad(Config, Memory, TSArenaAllocator, Arena);
		}

		return Result;
	}

	TS_shape_scratchpad *TS_CreateShapeScratchpad(TS_shape_config *Config, TS_allocator_function *Allocator, void *AllocatorData)
	{
		size_t Size = TS_SizeOfShapeScratchpad(Config);
		TS_shape_scratchpad *Result = TS_PlaceShapeScratchpad(Config, TSAllocatorAllocate(Allocator, AllocatorData, Size), Allocator, AllocatorData);
		if(Result)
		{
			Result->SelfAllocated = 1;
		}
		return Result;
	}

}}//qor::textshaping