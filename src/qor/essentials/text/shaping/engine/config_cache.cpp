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

kbts_b32 kbts__UidEquals(kbts_uid A, kbts_uid B)
{
  kbts_b32 Result = (A.Data[0] == B.Data[0]) &
                    (A.Data[1] == B.Data[1]) &
                    (A.Data[2] == B.Data[2]) &
                    (A.Data[3] == B.Data[3]);
  return Result;
}

kbts__fifo_bin_allocation kbts__FifoBinPush(kbts__fifo_bin *Bin, kbts_un BinSize, kbts_un Size, kbts_un Alignment)
{
  // This assumes the bin is aligned at least to Alignment.
  kbts_un WriteCursorWrapped = Bin->WriteCursor & (BinSize - 1);
  kbts_un AlignmentWriteCursorIncrement = Alignment - (WriteCursorWrapped & (Alignment - 1));
  kbts_un WriteCursorAligned = KBTS__ROUND_UP_POW2(WriteCursorWrapped, Alignment);

  char *Pointer = Bin->Base + WriteCursorAligned;
  char *OnePastLastBinByte = Bin->Base + BinSize;
  if((Pointer + Size) > OnePastLastBinByte)
  {
    Bin->WriteCursor += (kbts_u32)(BinSize - WriteCursorWrapped);
    AlignmentWriteCursorIncrement = 0;

    Pointer = Bin->Base;
  }

  kbts__fifo_bin_allocation Result = KBTS__ZERO;
  Result.Pointer = (void *)Pointer;
  Result.WriteCursor = Bin->WriteCursor;

  Bin->WriteCursor += (kbts_u32)(AlignmentWriteCursorIncrement + Size);
  return Result;
}

kbts_b32 kbts__U32WrappingNewer(kbts_u32 A, kbts_u32 B)
{
  kbts_u32 D = A - B;
  kbts_b32 Result = (kbts_s32)D > 0;
  return Result;
}

kbts_shape_config *kbts__FindOrCreateShapeConfig(kbts_shape_context *Context, kbts__interned_context_font_info *FontInfo, kbts_script Script, kbts_language Language)
{
  kbts_shape_config *Result = 0;

  if(FontInfo && FontInfo->Font)
  {
    if((Context->FindOrCreateShapeConfigTimestamp % 32) == 31)
    {
      for(kbts__existing_shape_config_block *ExistingBlock = (kbts__existing_shape_config_block *)Context->ExistingShapeConfigBlockSentinel.Next;
          kbts__ExistingShapeConfigBlockIsValid(Context, ExistingBlock);
          ExistingBlock = (kbts__existing_shape_config_block *)ExistingBlock->Header.Next)
      {
        kbts_u32 OccupiedBits = ExistingBlock->OccupiedBits;
        kbts_u32 NewOccupiedBits = OccupiedBits;

        while(OccupiedBits)
        {
          kbts_un ExistingIndex = kbts__LsbPositionOrBitWidth32(OccupiedBits);
          kbts__existing_shape_config *Existing = &ExistingBlock->Items[ExistingIndex];

          if(Existing->CacheBinIndex < KBTS__SHAPE_CONFIG_CACHE_BIN_COUNT)
          {
            kbts__fifo_bin *Bin = &Context->ShapeConfigCacheBins[Existing->CacheBinIndex];
            kbts_u32 BinSize = kbts__ShapeConfigCacheBinSizes[Existing->CacheBinIndex + 1];
            kbts_u32 WrappedDistance = (Existing->ConfigWriteCursor + BinSize) - Bin->WriteCursor;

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
    kbts_u32 CurrentTimestamp = Context->FindOrCreateShapeConfigTimestamp;

    kbts_uid Uid;
    kbts_PlaceShapeConfig2(FontInfo->Font, Script, Language, FontInfo->VariationVector, 0, &Uid);

    kbts_u32 EmptyIndex = 0;
    kbts__existing_shape_config_block *EmptyBlock = 0;
    for(kbts__existing_shape_config_block *ExistingBlock = (kbts__existing_shape_config_block *)Context->ExistingShapeConfigBlockSentinel.Next;
        kbts__ExistingShapeConfigBlockIsValid(Context, ExistingBlock);
        ExistingBlock = (kbts__existing_shape_config_block *)ExistingBlock->Header.Next)
    {
      kbts_u32 OccupiedBits = ExistingBlock->OccupiedBits;

      if(!EmptyBlock &&
         (OccupiedBits != ~0u))
      {
        EmptyBlock = ExistingBlock;
        EmptyIndex = kbts__LsbPositionOrBitWidth32(~OccupiedBits);
      }

      while(OccupiedBits)
      {
        kbts_un ExistingIndex = kbts__LsbPositionOrBitWidth32(OccupiedBits);
        kbts__existing_shape_config *Existing = &ExistingBlock->Items[ExistingIndex];

        if((Existing->FontHash == FontInfo->Hash) &&
           kbts__UidEquals(Existing->Config->Uid, Uid))
        {
          kbts_un ExistingBinIndex = Existing->CacheBinIndex;
          if(ExistingBinIndex < KBTS__SHAPE_CONFIG_CACHE_BIN_COUNT)
          {
            kbts__fifo_bin *ExistingBin = &Context->ShapeConfigCacheBins[ExistingBinIndex];
            kbts_u32 ExistingBinSize = kbts__ShapeConfigCacheBinSizes[ExistingBinIndex + 1];
            kbts_u32 BinWriteCursor = ExistingBin->WriteCursor;
            kbts_u32 ConfigWriteCursor = Existing->ConfigWriteCursor;

            kbts_u32 MaxValidWriteCursor = ConfigWriteCursor + ExistingBinSize;
            kbts_u32 WrappedDistance = MaxValidWriteCursor - BinWriteCursor;
            if(WrappedDistance > 0x7FFFFFFFu)
            {
              // We got overwritten. Invalidate.
              ExistingBlock->OccupiedBits &= ~(1u << ExistingIndex);

              EmptyBlock = ExistingBlock;
              EmptyIndex = (kbts_u32)ExistingIndex;
            }
            else
            {
              if(WrappedDistance <= (ExistingBinSize / 4 + ExistingBinSize / 16))
              {
                // We are close to being invalidated. Copy ourselves to the front.
                kbts_un ExistingConfigSize = Existing->Config->SizeNotCountingAlignment;
                kbts__fifo_bin_allocation To = kbts__FifoBinPush(ExistingBin, ExistingBinSize, ExistingConfigSize, std::alignment_of<kbts_shape_config>::value);

                std::memmove(To.Pointer, Existing->Config, ExistingConfigSize);

                Existing->Config = (kbts_shape_config *)To.Pointer;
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
        // config arena (its allocator defaults to kbts__DefaultAllocator); see
        // shaping/status.md.
        EmptyBlock = kbts__PushType(&Context->ConfigArena, kbts__existing_shape_config_block);
        if(!EmptyBlock)
        {
          Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;

          return 0;
        }

        KBTS__DLLIST_INSERT_BEFORE(&EmptyBlock->Header, &Context->ExistingShapeConfigBlockSentinel);
        EmptyBlock->OccupiedBits = 0;
        EmptyIndex = 0;
      }

      kbts__arena_lifetime ScratchLifetime = KBTS__ZERO;
      kbts_shape_config *ScratchConfig = 0;

      kbts_un ResultSize = kbts_SizeOfShapeConfig2(FontInfo->Font, Script, Language, FontInfo->VariationVector);

      if(ResultSize > 2048)
      {
        ScratchLifetime = kbts__BeginLifetime(&Context->ScratchArena);
        // D4: non-QOR allocation. Large scratch configs created via the scratch
        // arena (its allocator defaults to kbts__DefaultAllocator); see
        // shaping/status.md.
        ScratchConfig = kbts_CreateShapeConfig2(FontInfo->Font, Script, Language, FontInfo->VariationVector, kbts__ArenaAllocator, &Context->ScratchArena, 0);
        if(!ScratchConfig)
        {
          Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
          return 0;
        }

        int MaximumOutputSize, ScratchSize;
        kbts_CompressShapeConfigBufferSizes(ScratchConfig, &MaximumOutputSize, &ScratchSize);

        // D4: non-QOR allocation. Compressed-config memory and scratch buffers
        // pushed via the scratch arena (its allocator defaults to
        // kbts__DefaultAllocator); see shaping/status.md.
        void *CompressedMemory = kbts__PushSize(&Context->ScratchArena, MaximumOutputSize, std::alignment_of<kbts_shape_config>::value);
        void *Scratch = kbts__PushSize(&Context->ScratchArena, ScratchSize, 8);
        if(!CompressedMemory || !Scratch)
        {
          Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
          return 0;
        }

        int ActualCompressedSize;
        kbts_shape_config *CompressedScratchConfig = kbts_CompressShapeConfig(ScratchConfig, Scratch, CompressedMemory, MaximumOutputSize, &ActualCompressedSize);
        if(CompressedScratchConfig)
        {
          ScratchConfig = CompressedScratchConfig;
          ResultSize = (kbts_un)ActualCompressedSize;
        }
      }

      kbts_un ResultBinMaxElementSize = 0;
      kbts_un ResultBinSize = 0;
      kbts_un ResultBinIndex = 0;
      kbts_u32 ResultWriteCursor = 0;
      for(;
          ResultBinIndex < KBTS__SHAPE_CONFIG_CACHE_BIN_COUNT;
          ++ResultBinIndex)
      {
        ResultBinMaxElementSize = kbts__ShapeConfigCacheBinSizes[ResultBinIndex];
        ResultBinSize = kbts__ShapeConfigCacheBinSizes[ResultBinIndex + 1];

        if(ResultSize <= ResultBinMaxElementSize)
        {
          break;
        }
      }

      kbts__existing_shape_config *NewExisting = &EmptyBlock->Items[EmptyIndex];
      NewExisting->CacheBinIndex = (kbts_u32)ResultBinIndex;
      NewExisting->LastUsedTimestamp = CurrentTimestamp;
      NewExisting->FontHash = FontInfo->Hash;

      if(ResultBinIndex < KBTS__SHAPE_CONFIG_CACHE_BIN_COUNT)
      {
        kbts__fifo_bin *Bin = &Context->ShapeConfigCacheBins[ResultBinIndex];

        if(!Bin->Base)
        {
          // D4: non-QOR allocation. Config-cache bin bases pushed via the
          // permanent arena (its allocator defaults to kbts__DefaultAllocator);
          // see shaping/status.md.
          Bin->Base = (char *)kbts__PushSize(&Context->PermanentArena, ResultBinSize, std::alignment_of<kbts_shape_config>::value);

          if(!Bin->Base)
          {
            Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;

            return 0;
          }
        }

        kbts__fifo_bin_allocation Allocation = kbts__FifoBinPush(Bin, ResultBinSize, ResultSize, std::alignment_of<kbts_shape_config>::value);
        ResultWriteCursor = Allocation.WriteCursor;

        if(!ScratchConfig)
        {
          Result = kbts_PlaceShapeConfig2(FontInfo->Font, Script, Language, FontInfo->VariationVector, Allocation.Pointer, 0);
        }
        else
        {
          std::memcpy(Allocation.Pointer, ScratchConfig, ResultSize);
          Result = (kbts_shape_config *)Allocation.Pointer;
        }
      }
      else
      {
        if(Context->HugeShapeConfigCount >= KBTS__HUGE_SHAPE_CONFIG_CAPACITY)
        {
          kbts_u32 OldestHugeConfigTimestamp = CurrentTimestamp + 1;
          kbts__existing_shape_config_block *OldestHugeConfigBlock = 0;
          kbts_u32 OldestHugeConfigIndexWithinBlock = 0;
          kbts_un OldestHugeConfigIndex = 0;

          KBTS__FOR(HugeShapeConfigIndex, 0, Context->HugeShapeConfigCount)
          {
            kbts__huge_shape_config *Huge = &Context->HugeShapeConfigs[HugeShapeConfigIndex];
            kbts__existing_shape_config_block *HugeBlock = Huge->Block;
            kbts_u32 HugeTimestamp = HugeBlock->Items[Huge->IndexWithinBlock].LastUsedTimestamp;

            if(!kbts__U32WrappingNewer(HugeTimestamp, OldestHugeConfigTimestamp))
            {
              OldestHugeConfigTimestamp = HugeTimestamp;
              OldestHugeConfigBlock = HugeBlock;
              OldestHugeConfigIndexWithinBlock = Huge->IndexWithinBlock;
              OldestHugeConfigIndex = HugeShapeConfigIndex;
            }
          }

          if(OldestHugeConfigBlock)
          {
            kbts__existing_shape_config *ToRemove = &OldestHugeConfigBlock->Items[OldestHugeConfigIndexWithinBlock];
            kbts_DestroyShapeConfig(ToRemove->Config);
            ToRemove->Config = 0;
            OldestHugeConfigBlock->OccupiedBits &= ~(1u << OldestHugeConfigIndexWithinBlock);

            Context->HugeShapeConfigs[OldestHugeConfigIndex] = Context->HugeShapeConfigs[--Context->HugeShapeConfigCount];
          }
        }

        if(!ScratchConfig)
        {
          // D4: non-QOR allocation. Huge configs created via the permanent
          // arena's allocator (its allocator defaults to kbts__DefaultAllocator);
          // see shaping/status.md.
          Result = kbts_CreateShapeConfig2(FontInfo->Font, Script, Language, FontInfo->VariationVector, Context->PermanentArena.Allocator, Context->PermanentArena.AllocatorData, 0);
          if(!Result)
          {
            Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
            return 0;
          }
        }
        else
        {
          // D4: non-QOR allocation. Huge compressed-config memory allocated via
          // the permanent arena's allocator (its allocator defaults to
          // kbts__DefaultAllocator); see shaping/status.md.
          Result = (kbts_shape_config *)kbts__AllocatorAllocate(Context->PermanentArena.Allocator, Context->PermanentArena.AllocatorData, ResultSize);
          if(!Result)
          {
            Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
            return 0;
          }

          std::memcpy(Result, ScratchConfig, ResultSize);
        }

        kbts__huge_shape_config *NewHuge = &Context->HugeShapeConfigs[Context->HugeShapeConfigCount++];
        NewHuge->Block = EmptyBlock;
        NewHuge->IndexWithinBlock = (kbts_u32)EmptyIndex;
      }

      NewExisting->ConfigWriteCursor = ResultWriteCursor;
      NewExisting->Config = Result;
      NewExisting->LastUsedTimestamp = CurrentTimestamp;

      EmptyBlock->OccupiedBits |= 1u << EmptyIndex;

      kbts__EndLifetime(&ScratchLifetime);
    }
  }

  return Result;
}

kbts_glyph_config *kbts__FindOrCreateGlyphConfig(kbts_shape_context *Context, kbts_shape_config *ShapeConfig, kbts_feature_override *FeatureOverrides, int FeatureOverrideCount)
{
  kbts_glyph_config *Result = 0;

  if(ShapeConfig &&
     (FeatureOverrideCount > 0))
  {
    if((Context->FindOrCreateGlyphConfigTimestamp % 32) == 31)
    {
      for(kbts__existing_glyph_config_block *ExistingBlock = (kbts__existing_glyph_config_block *)Context->ExistingGlyphConfigBlockSentinel.Next;
          kbts__ExistingGlyphConfigBlockIsValid(Context, ExistingBlock);
          ExistingBlock = (kbts__existing_glyph_config_block *)ExistingBlock->Header.Next)
      {
        kbts_u32 OccupiedBits = ExistingBlock->OccupiedBits;
        kbts_u32 NewOccupiedBits = OccupiedBits;

        while(OccupiedBits)
        {
          kbts_un ExistingIndex = kbts__LsbPositionOrBitWidth32(OccupiedBits);
          kbts__existing_glyph_config *Existing = &ExistingBlock->Items[ExistingIndex];

          kbts_u32 WrappedDistance = (Existing->ConfigWriteCursor + KBTS__GLYPH_CONFIG_CACHE_BIN_SIZE) - Context->GlyphConfigCacheBin.WriteCursor;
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

    kbts_u32 Hash = kbts__GlyphConfigHash(ShapeConfig, FeatureOverrides, (kbts_un)FeatureOverrideCount);

    kbts__existing_glyph_config_block *EmptyBlock = 0;
    kbts_u32 EmptyIndex = 0;

    for(kbts__existing_glyph_config_block *ExistingBlock = (kbts__existing_glyph_config_block *)Context->ExistingGlyphConfigBlockSentinel.Next;
        kbts__ExistingGlyphConfigBlockIsValid(Context, ExistingBlock);
        ExistingBlock = (kbts__existing_glyph_config_block *)ExistingBlock->Header.Next)
    {
      kbts_u32 OccupiedBits = ExistingBlock->OccupiedBits;

      if(!EmptyBlock &&
         (OccupiedBits != ~0u))
      {
        EmptyBlock = ExistingBlock;
        EmptyIndex = kbts__LsbPositionOrBitWidth32(~OccupiedBits);
      }

      while(OccupiedBits)
      {
        kbts_un ExistingIndex = kbts__LsbPositionOrBitWidth32(OccupiedBits);
        kbts__existing_glyph_config *Existing = &ExistingBlock->Items[ExistingIndex];

        if(Hash == Existing->Hash)
        {
          kbts__fifo_bin *ExistingBin = &Context->GlyphConfigCacheBin;

          kbts_u32 BinWriteCursor = ExistingBin->WriteCursor;
          kbts_u32 ConfigWriteCursor = Existing->ConfigWriteCursor;
          kbts_u32 MaxValidWriteCursor = ConfigWriteCursor + KBTS__GLYPH_CONFIG_CACHE_BIN_SIZE;
          kbts_u32 WrappedDistance = MaxValidWriteCursor - BinWriteCursor;
          if(WrappedDistance > 0x7FFFFFFFu)
          {
            // We got overwritten. Invalidate.
            ExistingBlock->OccupiedBits &= ~(1u << ExistingIndex);

            EmptyBlock = ExistingBlock;
            EmptyIndex = (kbts_u32)ExistingIndex;
          }
          else
          {
            if(WrappedDistance <= (KBTS__GLYPH_CONFIG_CACHE_BIN_SIZE / 4 + KBTS__GLYPH_CONFIG_CACHE_BIN_SIZE / 16))
            {
              // We are close to being invalidated. Copy ourselves to the front.
              kbts_un ExistingConfigSize = Existing->ConfigSize;
              kbts__fifo_bin_allocation To = kbts__FifoBinPush(ExistingBin, KBTS__GLYPH_CONFIG_CACHE_BIN_SIZE, ExistingConfigSize, std::alignment_of<kbts_shape_config>::value);

              std::memmove(To.Pointer, Existing->GlyphConfig, ExistingConfigSize);

              Existing->GlyphConfig = (kbts_glyph_config *)To.Pointer;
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
        // permanent arena (its allocator defaults to kbts__DefaultAllocator);
        // see shaping/status.md.
        Context->GlyphConfigCacheBin.Base = (char *)kbts__PushSize(&Context->PermanentArena, KBTS__GLYPH_CONFIG_CACHE_BIN_SIZE, std::alignment_of<kbts_glyph_config>::value);
        if(!Context->GlyphConfigCacheBin.Base)
        {
          Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;

          return 0;
        }
      }

      if(!EmptyBlock)
      {
        // D4: non-QOR allocation. Existing-glyph-config blocks pushed via the
        // config arena (its allocator defaults to kbts__DefaultAllocator); see
        // shaping/status.md.
        EmptyBlock = kbts__PushType(&Context->ConfigArena, kbts__existing_glyph_config_block);
        if(!EmptyBlock)
        {
          Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;

          return 0;
        }

        KBTS__DLLIST_INSERT_BEFORE(&EmptyBlock->Header, &Context->ExistingGlyphConfigBlockSentinel);
        EmptyBlock->OccupiedBits = 0;
      }

      kbts_un Size = kbts_SizeOfGlyphConfig(ShapeConfig, FeatureOverrides, FeatureOverrideCount);
      kbts__fifo_bin_allocation Allocation = kbts__FifoBinPush(&Context->GlyphConfigCacheBin, KBTS__GLYPH_CONFIG_CACHE_BIN_SIZE, Size, std::alignment_of<kbts_glyph_config>::value);

      Result = kbts_PlaceGlyphConfig(ShapeConfig, FeatureOverrides, FeatureOverrideCount, Allocation.Pointer);

      kbts__existing_glyph_config *Existing = &EmptyBlock->Items[EmptyIndex];
      Existing->FeatureOverrides = FeatureOverrides;
      Existing->FeatureOverrideCount = FeatureOverrideCount;
      Existing->GlyphConfig = Result;
      Existing->Hash = Hash;
      Existing->ConfigWriteCursor = Allocation.WriteCursor;
      Existing->ConfigSize = (kbts_u32)Size;

      EmptyBlock->OccupiedBits |= 1u << EmptyIndex;
    }
  }

  return Result;
}

}}//qor::textshaping