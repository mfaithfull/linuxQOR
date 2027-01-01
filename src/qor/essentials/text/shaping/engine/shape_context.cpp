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

// doc: docs/src/qor/essentials/text/shaping/engine/shape_context.md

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

namespace qor{ namespace textshaping{

	int TS_SizeOfShapeContext(void)
	{
		int Result = sizeof(TS_shape_context);
		return Result;
	}

	TS_shape_context *TS_PlaceShapeContext2(TS_allocator_function *Allocator, void *AllocatorData, void *Memory, TS_shape_context_flags Flags)
	{
		TS_shape_context *Result = (TS_shape_context *)Memory;

		if(Memory)
		{
			if(!Allocator)
			{
				// D4: non-QOR allocation. Default allocator fallback; see shaping/status.md.
				Allocator = TSDefaultAllocator;
			}

			std::memset(Result, 0, sizeof(*Result));

			Result->PermanentArena.Allocator = Allocator;
			Result->PermanentArena.AllocatorData = AllocatorData;

			Result->FontArena.Allocator = Allocator;
			Result->FontArena.AllocatorData = AllocatorData;

			Result->ConfigArena.Allocator = Allocator;
			Result->ConfigArena.AllocatorData = AllocatorData;

			Result->ScratchArena.Allocator = Allocator;
			Result->ScratchArena.AllocatorData = AllocatorData;

			Result->GlyphStorage.Arena.Allocator = Allocator;
			Result->GlyphStorage.Arena.AllocatorData = AllocatorData;

			Result->PublicFlags = Flags;

			QOR_PP_TS__DLLIST_SENTINEL_INIT(&Result->ExistingShapeConfigBlockSentinel);
			QOR_PP_TS__DLLIST_SENTINEL_INIT(&Result->ExistingGlyphConfigBlockSentinel);
			QOR_PP_TS__DLLIST_SENTINEL_INIT(&Result->FontBlockSentinel);
		}

		return Result;
	}

	TS_shape_context *TS_PlaceShapeContext(TS_allocator_function *Allocator, void *AllocatorData, void *Memory)
	{
		TS_shape_context *Result = TS_PlaceShapeContext2(Allocator, AllocatorData, Memory, QOR_PP_TS_SHAPE_CONTEXT_FLAG_NONE);
		return Result;
	}

	TS_shape_context *TS_PlaceShapeContextFixedMemory2(void *Memory, int Size, TS_shape_context_flags Flags)
	{
		TS_shape_context *Result = 0;
		size_t SizeOfShapeContext = TS_SizeOfShapeContext();
		size_t ContextAndArenaSize = sizeof(TS_arena) + SizeOfShapeContext;

		if((Size >= 0) && ((size_t)Size >= ContextAndArenaSize))
		{
			TS_arena *Arena = (TS_arena *)QOR_PP_TS__POINTER_OFFSET(TS_arena, Memory, SizeOfShapeContext);
			TSInitializeFixedMemoryArena(Arena, QOR_PP_TS__POINTER_AFTER(void, Arena), (size_t)Size - ContextAndArenaSize);

			Result = TS_PlaceShapeContext2(TSArenaAllocator, Arena, Memory, Flags);
		}

		return Result;
	}

	TS_shape_context *TS_PlaceShapeContextFixedMemory(void *Memory, int Size)
	{
		TS_shape_context *Result = TS_PlaceShapeContextFixedMemory2(Memory, Size, QOR_PP_TS_SHAPE_CONTEXT_FLAG_NONE);
		return Result;
	}

	TS_shape_context *TS_CreateShapeContext2(TS_allocator_function *Allocator, void *AllocatorData, TS_shape_context_flags Flags)
	{
		if(!Allocator)
		{
			// D4: non-QOR allocation. Default allocator fallback; see shaping/status.md.
			Allocator = TSDefaultAllocator;
		}

		TS_shape_context *Result = TS_PlaceShapeContext2(Allocator, AllocatorData, TSAllocatorAllocate(Allocator, AllocatorData, (size_t)TS_SizeOfShapeContext()), Flags);
		if(Result)
		{
			Result->SelfAllocator = Allocator;
			Result->SelfAllocatorData = AllocatorData;
		}
		return Result;
	}

	TS_shape_context *TS_CreateShapeContext(TS_allocator_function *Allocator, void *AllocatorData)
	{
		TS_shape_context *Result = TS_CreateShapeContext2(Allocator, AllocatorData, QOR_PP_TS_SHAPE_CONTEXT_FLAG_NONE);
		return Result;
	}

	void TS_DestroyShapeContext(TS_shape_context *Context)
	{
		if(Context)
		{
			QOR_PP_TS__FOR(HugeShapeConfigIndex, 0, Context->HugeShapeConfigCount)
			{
				TShuge_shape_config *HugeShapeConfig = &Context->HugeShapeConfigs[HugeShapeConfigIndex];
				TSexisting_shape_config_block *Block = HugeShapeConfig->Block;
				TSexisting_shape_config *Existing = &Block->Items[HugeShapeConfig->IndexWithinBlock];

				TS_DestroyShapeConfig(Existing->Config);
			}

			TSFreeArena(&Context->PermanentArena);
			TSFreeArena(&Context->ConfigArena);
			TSFreeArena(&Context->ScratchArena);
			TSFreeArena(&Context->FontArena);
			TSFreeArena(&Context->GlyphStorage.Arena);

			if(Context->SelfAllocator)
			{
				TSAllocatorFree(Context->SelfAllocator, Context->SelfAllocatorData, Context);
			}
		}
	}

}}//qor::textshaping