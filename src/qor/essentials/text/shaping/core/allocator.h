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

static void kbts__NullAllocator(void *Data, kbts_allocator_op *Op)
{
  KBTS__UNUSED(Data);
  KBTS__UNUSED(Op);
}

// D4: non-QOR allocation. Default allocator path; see shaping/status.md.
static void kbts__DefaultAllocator(void *Data, kbts_allocator_op *Op)
{
  KBTS__UNUSED(Data);

  switch(Op->Kind)
  {
  case KBTS_ALLOCATOR_OP_KIND_ALLOCATE:
  {
    Op->Allocate.Pointer = KBTS_MALLOC(Data, Op->Allocate.Size);
  } break;

  case KBTS_ALLOCATOR_OP_KIND_FREE:
  {
    KBTS_FREE(Data, Op->Free.Pointer);
  } break;
  }
}

static void *kbts__AllocatorAllocate(kbts_allocator_function *Allocator, void *AllocatorData, kbts_un Size)
{
  kbts_allocator_op AllocatorOp = KBTS__ZERO;
  AllocatorOp.Kind = KBTS_ALLOCATOR_OP_KIND_ALLOCATE;
  AllocatorOp.Allocate.Size = (kbts_u32)Size;

  if(!Allocator)
  {
    Allocator = kbts__DefaultAllocator;
  }

  Allocator(AllocatorData, &AllocatorOp);

  void *Result = AllocatorOp.Allocate.Pointer;
  return Result;
}
#define kbts__AllocatorAllocateType(Allocator, AllocatorData, Type) (Type *)kbts__AllocatorAllocate((Allocator), (AllocatorData), sizeof(Type))
#define kbts__AllocatorAllocateArray(Allocator, AllocatorData, Type, Count) (Type *)kbts__AllocatorAllocate((Allocator), (AllocatorData), sizeof(Type) * (Count))

static void kbts__AllocatorFree(kbts_allocator_function *Allocator, void *AllocatorData, void *Pointer)
{
  if(Pointer)
  {
    kbts_allocator_op AllocatorOp = KBTS__ZERO;
    AllocatorOp.Kind = KBTS_ALLOCATOR_OP_KIND_FREE;
    AllocatorOp.Free.Pointer = Pointer;

    if(!Allocator)
    {
      Allocator = kbts__DefaultAllocator;
    }

    Allocator(AllocatorData, &AllocatorOp);
  }
}

static void kbts__EnsureArenaInitialized(kbts_arena *Arena)
{
  if(!Arena->BlockSentinel.Next)
  {
    KBTS__DLLIST_SENTINEL_INIT(&Arena->BlockSentinel);
    KBTS__DLLIST_SENTINEL_INIT(&Arena->FreeBlockSentinel);

    if(!Arena->Allocator)
    {
      Arena->Allocator = kbts__DefaultAllocator;
    }
  }
}

#define KBTS_ARENA_MIN_BLOCK_SIZE 4096
static kbts__arena_block *kbts__ArenaPushBlock(kbts_arena *Arena, kbts_un Size, kbts_un Align)
{
  kbts__arena_block *Result = (kbts__arena_block *)&Arena->BlockSentinel;

  if(!Arena->Error)
  {
    kbts_un BlockSize = sizeof(kbts__arena_block) + Size + std::alignment_of<kbts__arena_block>::value + Align - 1;
    if(BlockSize < KBTS_ARENA_MIN_BLOCK_SIZE)
    {
      BlockSize = KBTS_ARENA_MIN_BLOCK_SIZE;
    }

    Result = (kbts__arena_block *)Arena->FreeBlockSentinel.Prev;
    if((Result == (kbts__arena_block *)&Arena->FreeBlockSentinel) ||
       ((Result->Size + sizeof(kbts__arena_block)) < BlockSize))
    {
      void *Base = kbts__AllocatorAllocate(Arena->Allocator, Arena->AllocatorData, BlockSize);

      if(Base)
      {
        Result = KBTS__ALIGN_POINTER(kbts__arena_block, Base, std::alignment_of<kbts__arena_block>::value);
        std::memset(Result, 0, sizeof(*Result));
        Result->BaseAllocation = Base;
        Result->Size = (kbts_un)(KBTS__POINTER_OFFSET(char, Base, BlockSize) - KBTS__POINTER_AFTER(char, Result));
      }
      else
      {
        Result = (kbts__arena_block *)&Arena->BlockSentinel;
        Arena->Error = 1;
      }
    }
    else
    {
      KBTS__DLLIST_REMOVE(&Result->Header);
    }

    KBTS__DLLIST_INSERT_BEFORE(&Result->Header, &Arena->BlockSentinel);

    Result->Used = 0;
  }

  return Result;
}

static int kbts__ArenaBlockIsValid(kbts_arena *Arena, kbts__arena_block *Block)
{
  int Result = Block && (&Block->Header != &Arena->BlockSentinel);
  return Result;
}

static void kbts__ClearArena(kbts_arena *Arena)
{
  kbts__EnsureArenaInitialized(Arena);

  kbts_arena_block_header *First = Arena->BlockSentinel.Next;
  kbts_arena_block_header *Last = Arena->BlockSentinel.Prev;

  if(kbts__ArenaBlockIsValid(Arena, (kbts__arena_block *)First))
  {
    First->Prev = Arena->FreeBlockSentinel.Prev;
    Last->Next = &Arena->FreeBlockSentinel;

    First->Prev->Next = First;
    Last->Next->Prev = Last;

    KBTS__DLLIST_SENTINEL_INIT(&Arena->BlockSentinel);
  }
}

static void *kbts__PushSize(kbts_arena *Arena, kbts_un Size, kbts_un Align)
{
  kbts__EnsureArenaInitialized(Arena);
  void *Result = 0;

  if(!Arena->Error)
  {
    kbts__arena_block *Block = (kbts__arena_block *)Arena->BlockSentinel.Prev;
    char *BlockMemory = KBTS__POINTER_AFTER(char, Block);

    if(kbts__ArenaBlockIsValid(Arena, Block))
    {
      char *Top = BlockMemory + Block->Used;
      char *TopAligned = KBTS__ALIGN_POINTER(char, Top, Align);

      if((kbts_un)((TopAligned + Size) - BlockMemory) <= Block->Size)
      {
        Result = TopAligned;
      }
    }

    if(!Result)
    {
      Block = kbts__ArenaPushBlock(Arena, Size, Align);

      if(kbts__ArenaBlockIsValid(Arena, Block))
      {
        BlockMemory = KBTS__POINTER_AFTER(char, Block);
        char *Top = BlockMemory + Block->Used;
        char *TopAligned = KBTS__ALIGN_POINTER(char, Top, Align);

        Result = TopAligned;
      }
    }

    if(Result)
    {
      Block->Used = (kbts_un)((char *)Result + Size - BlockMemory);
      KBTS_ASSERT(Block->Used <= Block->Size);
    }
  }

  return Result;
}
#define kbts__PushType(Arena, Type) (Type *)kbts__PushSize((Arena), sizeof(Type), std::alignment_of<Type>::value)
#define kbts__PushArray(Arena, Type, Count) (Type *)kbts__PushSize((Arena), sizeof(Type) * (Count), std::alignment_of<Type>::value)

static kbts__arena_lifetime kbts__BeginLifetime(kbts_arena *Arena)
{
  kbts__arena_block *Block = (kbts__arena_block *)Arena->BlockSentinel.Prev;
  kbts_un Used = 0;

  if(!Block)
  {
    Block = (kbts__arena_block *)&Arena->BlockSentinel;
  }

  if(kbts__ArenaBlockIsValid(Arena, Block))
  {
    Used = Block->Used;
  }

  kbts__arena_lifetime Result = KBTS__ZERO;
  Result.Arena = Arena;
  Result.BlockHeader = &Block->Header;
  Result.Used = Used;
  return Result;
}

static void kbts__EndLifetime(kbts__arena_lifetime *Lifetime)
{
  kbts_arena *Arena = Lifetime->Arena;
  if(Arena && !Arena->Error)
  {
    kbts__arena_block *Block = (kbts__arena_block *)Lifetime->BlockHeader;

    if(kbts__ArenaBlockIsValid(Lifetime->Arena, Block))
    {
      Block->Used = Lifetime->Used;
    }

    // This works even if Block is the sentinel.
    for(kbts_arena_block_header *Header = Block->Header.Next;
        kbts__ArenaBlockIsValid(Arena, (kbts__arena_block *)Header);
        )
    {
      kbts_arena_block_header *Next = Header->Next;

      KBTS__DLLIST_REMOVE(Header);
      KBTS__DLLIST_INSERT_BEFORE(Header, &Arena->FreeBlockSentinel);

      Header = Next;
    }
  }
}

static void kbts__MoveArena(kbts_arena *To, kbts_arena *From)
{
  *To = *From;

  if(To->BlockSentinel.Next != &From->BlockSentinel)
  {
    To->BlockSentinel.Next->Prev = To->BlockSentinel.Prev->Next = &To->BlockSentinel;
  }
  else
  {
    KBTS__DLLIST_SENTINEL_INIT(&To->BlockSentinel);
  }

  if(To->FreeBlockSentinel.Next != &From->FreeBlockSentinel)
  {
    To->FreeBlockSentinel.Next->Prev = To->FreeBlockSentinel.Prev->Next = &To->FreeBlockSentinel;
  }
  else
  {
    KBTS__DLLIST_SENTINEL_INIT(&To->FreeBlockSentinel);
  }
}

static void kbts__FreeArena(kbts_arena *Arena)
{
  kbts__EnsureArenaInitialized(Arena);

  kbts_arena StackArena;
  kbts__MoveArena(&StackArena, Arena);

  kbts_arena_block_header *Sentinels[2] = {&StackArena.BlockSentinel, &StackArena.FreeBlockSentinel};

  KBTS__FOR(SentinelIndex, 0, KBTS__ARRAY_LENGTH(Sentinels))
  {
    kbts_arena_block_header *Sentinel = Sentinels[SentinelIndex];

    for(kbts_arena_block_header *Header = Sentinel->Next;
        Header != Sentinel;
        )
    {
      kbts_arena_block_header *Next = Header->Next;
      kbts__arena_block *Block = (kbts__arena_block *)Header;

      kbts__AllocatorFree(StackArena.Allocator, StackArena.AllocatorData, Block->BaseAllocation);

      Header = Next;
    }
  }
}

static void kbts__ArenaAllocator(void *Data, kbts_allocator_op *Op)
{
  kbts_arena *Arena = (kbts_arena *)Data;

  if(Op->Kind == KBTS_ALLOCATOR_OP_KIND_ALLOCATE)
  {
    Op->Allocate.Pointer = kbts__PushSize(Arena, Op->Allocate.Size, 8);
  }
  // No free!
}

static int kbts__InitializeFixedMemoryArena(kbts_arena *Arena, void *Memory, kbts_un MemorySize)
{
  int Result = 0;
  std::memset(Arena, 0, sizeof(*Arena));
  Arena->Allocator = kbts__NullAllocator;
  kbts__EnsureArenaInitialized(Arena);

  char *BaseAligned = KBTS__ALIGN_POINTER(char, Memory, std::alignment_of<kbts__arena_block>::value);
  char *End = (char *)Memory + MemorySize;
  kbts_un TotalBlockSize = (kbts_un)(End - BaseAligned);

  if(TotalBlockSize >= sizeof(kbts__arena_block))
  {
    kbts__arena_block *Block = (kbts__arena_block *)BaseAligned;

    Block->Header.Prev = Block->Header.Next = &Arena->BlockSentinel;
    Block->Header.Prev->Next = Block->Header.Next->Prev = &Block->Header;
    Block->BaseAllocation = 0;
    Block->Size = TotalBlockSize - sizeof(kbts__arena_block);
    Block->Used = 0;

    Result = 1;
  }

  return Result;
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_CORE_ALLOCATOR
