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
#include "../engine/shape_context.h"

namespace qor{ namespace textshaping{

int kbts_SizeOfShapeContext(void)
{
  int Result = sizeof(kbts_shape_context);
  return Result;
}

kbts_shape_context *kbts_PlaceShapeContext2(kbts_allocator_function *Allocator, void *AllocatorData, void *Memory, kbts_shape_context_flags Flags)
{
  kbts_shape_context *Result = (kbts_shape_context *)Memory;

  if(Memory)
  {
    if(!Allocator)
    {
      // D4: non-QOR allocation. Default allocator fallback; see shaping/status.md.
      Allocator = kbts__DefaultAllocator;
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

    KBTS__DLLIST_SENTINEL_INIT(&Result->ExistingShapeConfigBlockSentinel);
    KBTS__DLLIST_SENTINEL_INIT(&Result->ExistingGlyphConfigBlockSentinel);
    KBTS__DLLIST_SENTINEL_INIT(&Result->FontBlockSentinel);
  }

  return Result;
}

kbts_shape_context *kbts_PlaceShapeContext(kbts_allocator_function *Allocator, void *AllocatorData, void *Memory)
{
  kbts_shape_context *Result = kbts_PlaceShapeContext2(Allocator, AllocatorData, Memory, KBTS_SHAPE_CONTEXT_FLAG_NONE);
  return Result;
}

kbts_shape_context *kbts_PlaceShapeContextFixedMemory2(void *Memory, int Size, kbts_shape_context_flags Flags)
{
  kbts_shape_context *Result = 0;
  kbts_un SizeOfShapeContext = kbts_SizeOfShapeContext();
  kbts_un ContextAndArenaSize = sizeof(kbts_arena) + SizeOfShapeContext;

  if((Size >= 0) && ((kbts_un)Size >= ContextAndArenaSize))
  {
    kbts_arena *Arena = (kbts_arena *)KBTS__POINTER_OFFSET(kbts_arena, Memory, SizeOfShapeContext);
    kbts__InitializeFixedMemoryArena(Arena, KBTS__POINTER_AFTER(void, Arena), (kbts_un)Size - ContextAndArenaSize);

    Result = kbts_PlaceShapeContext2(kbts__ArenaAllocator, Arena, Memory, Flags);
  }

  return Result;
}

kbts_shape_context *kbts_PlaceShapeContextFixedMemory(void *Memory, int Size)
{
  kbts_shape_context *Result = kbts_PlaceShapeContextFixedMemory2(Memory, Size, KBTS_SHAPE_CONTEXT_FLAG_NONE);
  return Result;
}

kbts_shape_context *kbts_CreateShapeContext2(kbts_allocator_function *Allocator, void *AllocatorData, kbts_shape_context_flags Flags)
{
  if(!Allocator)
  {
    // D4: non-QOR allocation. Default allocator fallback; see shaping/status.md.
    Allocator = kbts__DefaultAllocator;
  }

  kbts_shape_context *Result = kbts_PlaceShapeContext2(Allocator, AllocatorData, kbts__AllocatorAllocate(Allocator, AllocatorData, (kbts_un)kbts_SizeOfShapeContext()), Flags);
  if(Result)
  {
    Result->SelfAllocator = Allocator;
    Result->SelfAllocatorData = AllocatorData;
  }
  return Result;
}

kbts_shape_context *kbts_CreateShapeContext(kbts_allocator_function *Allocator, void *AllocatorData)
{
  kbts_shape_context *Result = kbts_CreateShapeContext2(Allocator, AllocatorData, KBTS_SHAPE_CONTEXT_FLAG_NONE);
  return Result;
}

void kbts_DestroyShapeContext(kbts_shape_context *Context)
{
  if(Context)
  {
    KBTS__FOR(HugeShapeConfigIndex, 0, Context->HugeShapeConfigCount)
    {
      kbts__huge_shape_config *HugeShapeConfig = &Context->HugeShapeConfigs[HugeShapeConfigIndex];
      kbts__existing_shape_config_block *Block = HugeShapeConfig->Block;
      kbts__existing_shape_config *Existing = &Block->Items[HugeShapeConfig->IndexWithinBlock];

      kbts_DestroyShapeConfig(Existing->Config);
    }

    kbts__FreeArena(&Context->PermanentArena);
    kbts__FreeArena(&Context->ConfigArena);
    kbts__FreeArena(&Context->ScratchArena);
    kbts__FreeArena(&Context->FontArena);
    kbts__FreeArena(&Context->GlyphStorage.Arena);

    if(Context->SelfAllocator)
    {
      kbts__AllocatorFree(Context->SelfAllocator, Context->SelfAllocatorData, Context);
    }
  }
}

}}//qor::textshaping