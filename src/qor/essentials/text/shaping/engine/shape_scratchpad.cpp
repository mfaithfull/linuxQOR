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
#include "../engine/shape_scratchpad.h"

namespace qor{ namespace textshaping{

kbts_un kbts_SizeOfShapeScratchpad(kbts_shape_config *Config)
{
  kbts_un DecompositionSize = sizeof(kbts_glyph) * KBTS__MAXIMUM_DECOMPOSITION_CODEPOINTS;
  kbts_un GsubSize = sizeof(kbts__gsub_frame) * KBTS_LOOKUP_STACK_SIZE;
  kbts_un ScratchSize = KBTS__MAX(DecompositionSize, GsubSize);

  kbts_un Result = sizeof(kbts_shape_scratchpad) + ScratchSize;

  if(Config)
  {
    kbts_un BucketHeadersSize = sizeof(kbts__bucketed_glyph_block_header) * kbts__SequentialLookupCount(Config);

    Result += BucketHeadersSize;
  }

  return Result;
}

kbts_shape_scratchpad *kbts_PlaceShapeScratchpad(kbts_shape_config *Config, void *Memory, kbts_allocator_function *Allocator, void *AllocatorData)
{
  kbts__pointer_bump_allocator Bump = kbts__PointerBumpAllocator(Memory);
  kbts_shape_scratchpad *Result = kbts__PointerPushType(&Bump, kbts_shape_scratchpad);
  std::memset(Result, 0, sizeof(*Result));

  if(!Allocator)
  {
    // D4: non-QOR allocation. Default allocator fallback; see shaping/status.md.
    Allocator = kbts__DefaultAllocator;
  }

  Result->Allocator = Allocator;
  Result->AllocatorData = AllocatorData;
  Result->Config = Config;

  // @Duplication with SizeOfShapeScratchpad().
  kbts_un DecompositionSize = sizeof(kbts_glyph) * KBTS__MAXIMUM_DECOMPOSITION_CODEPOINTS;
  kbts_un GsubSize = sizeof(kbts__gsub_frame) * KBTS_LOOKUP_STACK_SIZE;
  kbts_un ScratchSize = KBTS__MAX(DecompositionSize, GsubSize);

  Result->ScratchMemory = kbts__PointerPush(&Bump, ScratchSize, 1);

  if(Config)
  {
    kbts_un SequentialLookupCount = kbts__SequentialLookupCount(Config);
    Result->LookupGlyphBuckets = kbts__PointerPushArray(&Bump, kbts__bucketed_glyph_block_header, SequentialLookupCount);

    {
      kbts_blob_header *Blob = Config->Font->Blob;

      Result->GlyphIdCount = Blob->GlyphCount;
      Result->LookupSubtableCount = Blob->LookupSubtableCount;
      Result->GposLookupIndexOffset = Blob->GposLookupIndexOffset;

      if(Blob->GlyphLookupSubtableMatrixOffsetFromStartOfFile)
      {
        Result->GlyphLookupSubtableMatrix = KBTS__POINTER_OFFSET(kbts_u32, Blob, Blob->GlyphLookupSubtableMatrixOffsetFromStartOfFile);
      }

      if(Blob->LookupSubtableIndexOffsetsOffsetFromStartOfFile)
      {
        Result->LookupSubtableIndexOffsets = KBTS__POINTER_OFFSET(kbts_u32, Blob, Blob->LookupSubtableIndexOffsetsOffsetFromStartOfFile);
      }

      kbts__gdef *Gdef = kbts__BlobTableDataType(Blob, KBTS_BLOB_TABLE_ID_GDEF, kbts__gdef);
      if(Gdef &&
         (kbts__ReadU16Unaligned(&Gdef->Major) == 1) &&
         (kbts__ReadU16Unaligned(&Gdef->Minor) >= 3) &&
         kbts__ReadU32Unaligned(&Gdef->ItemVariationStoreOffset))
      {
        Result->GdefItemVariationStore = KBTS__POINTER_OFFSET(kbts__item_variation_store, Gdef, kbts__ReadU32Unaligned(&Gdef->ItemVariationStoreOffset));
      }
    }

    KBTS__FOR(LookupIndex, 0, SequentialLookupCount)
    {
      kbts__bucketed_glyph_block_header *Sentinel = &Result->LookupGlyphBuckets[LookupIndex];

      KBTS__DLLIST_SENTINEL_INIT(Sentinel);
    }

    Result->SequentialLookupCount = (kbts_u32)SequentialLookupCount;
  }

  KBTS__DLLIST_SENTINEL_INIT(&Result->FreeBucketedBlockSentinel);

  return Result;
}

kbts_shape_scratchpad *kbts_PlaceShapeScratchpadFixedMemory(kbts_shape_config *Config, void *Memory, int Size)
{
  kbts_shape_scratchpad *Result = 0;
  kbts_un ScratchpadSize = kbts_SizeOfShapeScratchpad(Config);
  kbts_un InitialSize = sizeof(kbts_arena) + ScratchpadSize;

  if((Size >= 0) &&
     ((kbts_un)Size >= InitialSize))
  {
    kbts_arena *Arena = (kbts_arena *)KBTS__POINTER_OFFSET(kbts_arena, Memory, ScratchpadSize);
    kbts__InitializeFixedMemoryArena(Arena, KBTS__POINTER_AFTER(void, Arena), (kbts_un)Size - InitialSize);

    Result = kbts_PlaceShapeScratchpad(Config, Memory, kbts__ArenaAllocator, Arena);
  }

  return Result;
}

kbts_shape_scratchpad *kbts_CreateShapeScratchpad(kbts_shape_config *Config, kbts_allocator_function *Allocator, void *AllocatorData)
{
  kbts_un Size = kbts_SizeOfShapeScratchpad(Config);
  kbts_shape_scratchpad *Result = kbts_PlaceShapeScratchpad(Config, kbts__AllocatorAllocate(Allocator, AllocatorData, Size), Allocator, AllocatorData);
  if(Result)
  {
    Result->SelfAllocated = 1;
  }
  return Result;
}

}}//qor::textshaping