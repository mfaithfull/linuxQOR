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

// doc: docs/src/qor/essentials/text/shaping/core/allocator.md

#ifndef QOR_PP_H_TEXT_SHAPING_CORE_ALLOCATOR
#define QOR_PP_H_TEXT_SHAPING_CORE_ALLOCATOR

namespace qor{ namespace textshaping{

	void TSNullAllocator(void *Data, TS_allocator_op *Op);
	void TSDefaultAllocator(void *Data, TS_allocator_op *Op);
	void *TSAllocatorAllocate(TS_allocator_function *Allocator, void *AllocatorData, size_t Size);

	#define TSAllocatorAllocateType(Allocator, AllocatorData, Type) (Type *)TSAllocatorAllocate((Allocator), (AllocatorData), sizeof(Type))
	#define TSAllocatorAllocateArray(Allocator, AllocatorData, Type, Count) (Type *)TSAllocatorAllocate((Allocator), (AllocatorData), sizeof(Type) * (Count))

	void TSAllocatorFree(TS_allocator_function *Allocator, void *AllocatorData, void *Pointer);
	void TSEnsureArenaInitialized(TS_arena *Arena);

	#define QOR_PP_TS_ARENA_MIN_BLOCK_SIZE 4096

	TSarena_block *TSArenaPushBlock(TS_arena *Arena, size_t Size, size_t Align);
	int TSArenaBlockIsValid(TS_arena *Arena, TSarena_block *Block);
	void TSClearArena(TS_arena *Arena);
	void *TSPushSize(TS_arena *Arena, size_t Size, size_t Align);

	#define TSPushType(Arena, Type) (Type *)TSPushSize((Arena), sizeof(Type), std::alignment_of<Type>::value)
	#define TSPushArray(Arena, Type, Count) (Type *)TSPushSize((Arena), sizeof(Type) * (Count), std::alignment_of<Type>::value)

	TSarena_lifetime TSBeginLifetime(TS_arena *Arena);
	void TSEndLifetime(TSarena_lifetime *Lifetime);
	void TSMoveArena(TS_arena *To, TS_arena *From);
	void TSFreeArena(TS_arena *Arena);
	void TSArenaAllocator(void *Data, TS_allocator_op *Op);
	int TSInitializeFixedMemoryArena(TS_arena *Arena, void *Memory, size_t MemorySize);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_CORE_ALLOCATOR