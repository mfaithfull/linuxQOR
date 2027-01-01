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

	void TSNullAllocator(void *Data, TS_allocator_op *Op)
	{
		QOR_PP_TS__UNUSED(Data);
		QOR_PP_TS__UNUSED(Op);
	}

	// D4: non-QOR allocation. Default allocator path; see shaping/status.md.
	void TSDefaultAllocator(void *Data, TS_allocator_op *Op)
	{
		QOR_PP_TS__UNUSED(Data);

		switch(Op->Kind)
		{
		case QOR_PP_TS_ALLOCATOR_OP_KIND_ALLOCATE:
		{
			Op->Allocate.Pointer = new unsigned char[Op->Allocate.Size];
		} break;

		case QOR_PP_TS_ALLOCATOR_OP_KIND_FREE:
		{
			delete [] Op->Free.Pointer;
		} break;
		}
	}

	void *TSAllocatorAllocate(TS_allocator_function *Allocator, void *AllocatorData, size_t Size)
	{
		TS_allocator_op AllocatorOp = QOR_PP_TS__ZERO;
		AllocatorOp.Kind = QOR_PP_TS_ALLOCATOR_OP_KIND_ALLOCATE;
		AllocatorOp.Allocate.Size = (uint32_t)Size;

		if(!Allocator)
		{
			Allocator = TSDefaultAllocator;
		}

		Allocator(AllocatorData, &AllocatorOp);

		void *Result = AllocatorOp.Allocate.Pointer;
		return Result;
	}

	void TSAllocatorFree(TS_allocator_function *Allocator, void *AllocatorData, void *Pointer)
	{
		if(Pointer)
		{
			TS_allocator_op AllocatorOp = QOR_PP_TS__ZERO;
			AllocatorOp.Kind = QOR_PP_TS_ALLOCATOR_OP_KIND_FREE;
			AllocatorOp.Free.Pointer = Pointer;

			if(!Allocator)
			{
				Allocator = TSDefaultAllocator;
			}

			Allocator(AllocatorData, &AllocatorOp);
		}
	}

	void TSEnsureArenaInitialized(TS_arena *Arena)
	{
		if(!Arena->BlockSentinel.Next)
		{
			QOR_PP_TS__DLLIST_SENTINEL_INIT(&Arena->BlockSentinel);
			QOR_PP_TS__DLLIST_SENTINEL_INIT(&Arena->FreeBlockSentinel);

			if(!Arena->Allocator)
			{
				Arena->Allocator = TSDefaultAllocator;
			}
		}
	}

	TSarena_block *TSArenaPushBlock(TS_arena *Arena, size_t Size, size_t Align)
	{
		TSarena_block *Result = (TSarena_block *)&Arena->BlockSentinel;

		if(!Arena->Error)
		{
			size_t BlockSize = sizeof(TSarena_block) + Size + std::alignment_of<TSarena_block>::value + Align - 1;
			if(BlockSize < QOR_PP_TS_ARENA_MIN_BLOCK_SIZE)
			{
				BlockSize = QOR_PP_TS_ARENA_MIN_BLOCK_SIZE;
			}

			Result = (TSarena_block *)Arena->FreeBlockSentinel.Prev;
			if((Result == (TSarena_block *)&Arena->FreeBlockSentinel) ||
				((Result->Size + sizeof(TSarena_block)) < BlockSize))
			{
				void *Base = TSAllocatorAllocate(Arena->Allocator, Arena->AllocatorData, BlockSize);

				if(Base)
				{
					Result = QOR_PP_TS__ALIGN_POINTER(TSarena_block, Base, std::alignment_of<TSarena_block>::value);
					std::memset(Result, 0, sizeof(*Result));
					Result->BaseAllocation = Base;
					Result->Size = (size_t)(QOR_PP_TS__POINTER_OFFSET(char, Base, BlockSize) - QOR_PP_TS__POINTER_AFTER(char, Result));
				}
				else
				{
					Result = (TSarena_block *)&Arena->BlockSentinel;
					Arena->Error = 1;
				}
			}
			else
			{
				QOR_PP_TS__DLLIST_REMOVE(&Result->Header);
			}

			QOR_PP_TS__DLLIST_INSERT_BEFORE(&Result->Header, &Arena->BlockSentinel);

			Result->Used = 0;
		}

		return Result;
	}

	int TSArenaBlockIsValid(TS_arena *Arena, TSarena_block *Block)
	{
		int Result = Block && (&Block->Header != &Arena->BlockSentinel);
		return Result;
	}

	void TSClearArena(TS_arena *Arena)
	{
		TSEnsureArenaInitialized(Arena);

		TS_arena_block_header *First = Arena->BlockSentinel.Next;
		TS_arena_block_header *Last = Arena->BlockSentinel.Prev;

		if(TSArenaBlockIsValid(Arena, (TSarena_block *)First))
		{
			First->Prev = Arena->FreeBlockSentinel.Prev;
			Last->Next = &Arena->FreeBlockSentinel;

			First->Prev->Next = First;
			Last->Next->Prev = Last;

			QOR_PP_TS__DLLIST_SENTINEL_INIT(&Arena->BlockSentinel);
		}
	}

	void *TSPushSize(TS_arena *Arena, size_t Size, size_t Align)
	{
		TSEnsureArenaInitialized(Arena);
		void *Result = 0;

		if(!Arena->Error)
		{
			TSarena_block *Block = (TSarena_block *)Arena->BlockSentinel.Prev;
			char *BlockMemory = QOR_PP_TS__POINTER_AFTER(char, Block);

			if(TSArenaBlockIsValid(Arena, Block))
			{
				char *Top = BlockMemory + Block->Used;
				char *TopAligned = QOR_PP_TS__ALIGN_POINTER(char, Top, Align);

				if((size_t)((TopAligned + Size) - BlockMemory) <= Block->Size)
				{
					Result = TopAligned;
				}
			}

			if(!Result)
			{
				Block = TSArenaPushBlock(Arena, Size, Align);

				if(TSArenaBlockIsValid(Arena, Block))
				{
					BlockMemory = QOR_PP_TS__POINTER_AFTER(char, Block);
					char *Top = BlockMemory + Block->Used;
					char *TopAligned = QOR_PP_TS__ALIGN_POINTER(char, Top, Align);

					Result = TopAligned;
				}
			}

			if(Result)
			{
				Block->Used = (size_t)((char *)Result + Size - BlockMemory);
				QOR_PP_TS_ASSERT(Block->Used <= Block->Size);
			}
		}

		return Result;
	}

	TSarena_lifetime TSBeginLifetime(TS_arena *Arena)
	{
		TSarena_block *Block = (TSarena_block *)Arena->BlockSentinel.Prev;
		size_t Used = 0;

		if(!Block)
		{
			Block = (TSarena_block *)&Arena->BlockSentinel;
		}

		if(TSArenaBlockIsValid(Arena, Block))
		{
			Used = Block->Used;
		}

		TSarena_lifetime Result = QOR_PP_TS__ZERO;
		Result.Arena = Arena;
		Result.BlockHeader = &Block->Header;
		Result.Used = Used;
		return Result;
	}

	void TSEndLifetime(TSarena_lifetime *Lifetime)
	{
		TS_arena *Arena = Lifetime->Arena;
		if(Arena && !Arena->Error)
		{
			TSarena_block *Block = (TSarena_block *)Lifetime->BlockHeader;

			if(TSArenaBlockIsValid(Lifetime->Arena, Block))
			{
				Block->Used = Lifetime->Used;
			}

			// This works even if Block is the sentinel.
			for(TS_arena_block_header *Header = Block->Header.Next;
					TSArenaBlockIsValid(Arena, (TSarena_block *)Header);
					)
			{
				TS_arena_block_header *Next = Header->Next;

				QOR_PP_TS__DLLIST_REMOVE(Header);
				QOR_PP_TS__DLLIST_INSERT_BEFORE(Header, &Arena->FreeBlockSentinel);

				Header = Next;
			}
		}
	}

	void TSMoveArena(TS_arena *To, TS_arena *From)
	{
		*To = *From;

		if(To->BlockSentinel.Next != &From->BlockSentinel)
		{
			To->BlockSentinel.Next->Prev = To->BlockSentinel.Prev->Next = &To->BlockSentinel;
		}
		else
		{
			QOR_PP_TS__DLLIST_SENTINEL_INIT(&To->BlockSentinel);
		}

		if(To->FreeBlockSentinel.Next != &From->FreeBlockSentinel)
		{
			To->FreeBlockSentinel.Next->Prev = To->FreeBlockSentinel.Prev->Next = &To->FreeBlockSentinel;
		}
		else
		{
			QOR_PP_TS__DLLIST_SENTINEL_INIT(&To->FreeBlockSentinel);
		}
	}

	void TSFreeArena(TS_arena *Arena)
	{
		TSEnsureArenaInitialized(Arena);

		TS_arena StackArena;
		TSMoveArena(&StackArena, Arena);

		TS_arena_block_header *Sentinels[2] = {&StackArena.BlockSentinel, &StackArena.FreeBlockSentinel};

		QOR_PP_TS__FOR(SentinelIndex, 0, QOR_PP_TS__ARRAY_LENGTH(Sentinels))
		{
			TS_arena_block_header *Sentinel = Sentinels[SentinelIndex];

			for(TS_arena_block_header *Header = Sentinel->Next;
					Header != Sentinel;
					)
			{
				TS_arena_block_header *Next = Header->Next;
				TSarena_block *Block = (TSarena_block *)Header;

				TSAllocatorFree(StackArena.Allocator, StackArena.AllocatorData, Block->BaseAllocation);

				Header = Next;
			}
		}
	}

	void TSArenaAllocator(void *Data, TS_allocator_op *Op)
	{
		TS_arena *Arena = (TS_arena *)Data;

		if(Op->Kind == QOR_PP_TS_ALLOCATOR_OP_KIND_ALLOCATE)
		{
			Op->Allocate.Pointer = TSPushSize(Arena, Op->Allocate.Size, 8);
		}
		// No free!
	}

	int TSInitializeFixedMemoryArena(TS_arena *Arena, void *Memory, size_t MemorySize)
	{
		int Result = 0;
		std::memset(Arena, 0, sizeof(*Arena));
		Arena->Allocator = TSNullAllocator;
		TSEnsureArenaInitialized(Arena);

		char *BaseAligned = QOR_PP_TS__ALIGN_POINTER(char, Memory, std::alignment_of<TSarena_block>::value);
		char *End = (char *)Memory + MemorySize;
		size_t TotalBlockSize = (size_t)(End - BaseAligned);

		if(TotalBlockSize >= sizeof(TSarena_block))
		{
			TSarena_block *Block = (TSarena_block *)BaseAligned;

			Block->Header.Prev = Block->Header.Next = &Arena->BlockSentinel;
			Block->Header.Prev->Next = Block->Header.Next->Prev = &Block->Header;
			Block->BaseAllocation = 0;
			Block->Size = TotalBlockSize - sizeof(TSarena_block);
			Block->Used = 0;

			Result = 1;
		}

		return Result;
	}

}}//qor::textshaping