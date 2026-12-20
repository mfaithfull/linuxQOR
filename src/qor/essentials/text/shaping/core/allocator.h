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

void kbts__NullAllocator(void *Data, kbts_allocator_op *Op);

void kbts__DefaultAllocator(void *Data, kbts_allocator_op *Op);

void *kbts__AllocatorAllocate(kbts_allocator_function *Allocator, void *AllocatorData, kbts_un Size);
#define kbts__AllocatorAllocateType(Allocator, AllocatorData, Type) (Type *)kbts__AllocatorAllocate((Allocator), (AllocatorData), sizeof(Type))
#define kbts__AllocatorAllocateArray(Allocator, AllocatorData, Type, Count) (Type *)kbts__AllocatorAllocate((Allocator), (AllocatorData), sizeof(Type) * (Count))

void kbts__AllocatorFree(kbts_allocator_function *Allocator, void *AllocatorData, void *Pointer);

void kbts__EnsureArenaInitialized(kbts_arena *Arena);

#define KBTS_ARENA_MIN_BLOCK_SIZE 4096
kbts__arena_block *kbts__ArenaPushBlock(kbts_arena *Arena, kbts_un Size, kbts_un Align);

int kbts__ArenaBlockIsValid(kbts_arena *Arena, kbts__arena_block *Block);

void kbts__ClearArena(kbts_arena *Arena);

void *kbts__PushSize(kbts_arena *Arena, kbts_un Size, kbts_un Align);
#define kbts__PushType(Arena, Type) (Type *)kbts__PushSize((Arena), sizeof(Type), std::alignment_of<Type>::value)
#define kbts__PushArray(Arena, Type, Count) (Type *)kbts__PushSize((Arena), sizeof(Type) * (Count), std::alignment_of<Type>::value)

kbts__arena_lifetime kbts__BeginLifetime(kbts_arena *Arena);

void kbts__EndLifetime(kbts__arena_lifetime *Lifetime);

void kbts__MoveArena(kbts_arena *To, kbts_arena *From);

void kbts__FreeArena(kbts_arena *Arena);

void kbts__ArenaAllocator(void *Data, kbts_allocator_op *Op);

int kbts__InitializeFixedMemoryArena(kbts_arena *Arena, void *Memory, kbts_un MemorySize);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_CORE_ALLOCATOR