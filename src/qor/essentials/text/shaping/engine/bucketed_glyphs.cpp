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

// doc: docs/src/qor/essentials/text/shaping/engine/bucketed_glyphs.md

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
#include "../engine/lookup_filter.h"
#include "../font/blob.h"
#include "../engine/glyph_list.h"
#include "../engine/glyph_storage.h"
#include "../core/allocator.h"
#include "../engine/bucketed_glyphs.h"

namespace qor{ namespace textshaping{

kbts__bucketed_glyph_block *kbts__NewBucketedGlyphBlock(kbts_shape_scratchpad *Scratchpad)
{
  kbts__bucketed_glyph_block_header *New = Scratchpad->FreeBucketedBlockSentinel.Prev;
  if(New == &Scratchpad->FreeBucketedBlockSentinel)
  {
    // Allocate new blocks.
    kbts_un BlocksToAllocateCount = 4096 / sizeof(kbts__bucketed_glyph_block);
    // D4: non-QOR allocation. Blocks allocated via the scratchpad's allocator
    // (defaults to kbts__DefaultAllocator); see shaping/status.md.
    kbts__bucketed_glyph_block *NewBlocks = (kbts__bucketed_glyph_block *)kbts__AllocatorAllocate(Scratchpad->Allocator, Scratchpad->AllocatorData, sizeof(kbts__bucketed_glyph_block) * BlocksToAllocateCount);

    if(NewBlocks)
    {
      KBTS__FOR(NewBlockIndex, 0, BlocksToAllocateCount)
      {
        kbts__bucketed_glyph_block *NewBlock = &NewBlocks[NewBlockIndex];
        NewBlock->Count = 0;

        if(NewBlockIndex)
        {
          KBTS__DLLIST_INSERT_BEFORE(&NewBlock->Header, &Scratchpad->FreeBucketedBlockSentinel);
          NewBlock->StartOfAllocation = 0;
        }
        else
        {
          NewBlock->StartOfAllocation = 1;
        }
      }

      kbts__bucketed_glyph_block *NewBlock = &NewBlocks[0];
      New = &NewBlock->Header;
    }
    else
    {
      Scratchpad->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;

      return 0;
    }
  }
  else
  {
    KBTS__DLLIST_REMOVE(New);
  }

  kbts__bucketed_glyph_block *Result = (kbts__bucketed_glyph_block *)New;
  Result->Count = 0;

  return Result;
}

kbts__bucketed_glyph *kbts__InsertGlyphIntoBucket(kbts_shape_scratchpad *Scratchpad, kbts_un BucketIndex, kbts_glyph *Glyph, kbts_u16 FeatureValue)
{
  kbts__bucketed_glyph_block_header *Sentinel = &Scratchpad->LookupGlyphBuckets[BucketIndex];
  kbts__bucketed_glyph_block_header *Header = Sentinel->Prev;
  kbts_b32 NeedNewBlock = (Header == Sentinel);
  if(!NeedNewBlock)
  {
    kbts__bucketed_glyph_block *LastBlock = (kbts__bucketed_glyph_block *)Header;
    NeedNewBlock = (LastBlock->Count == KBTS__BUCKETED_GLYPHS_PER_BLOCK);
  }

  if(NeedNewBlock)
  {
    kbts__bucketed_glyph_block *NewBlock = kbts__NewBucketedGlyphBlock(Scratchpad);
    if(NewBlock)
    {
      KBTS__DLLIST_INSERT_BEFORE(&NewBlock->Header, Sentinel);
      Header = &NewBlock->Header;
    }
  }

  kbts__bucketed_glyph_block *Block = (kbts__bucketed_glyph_block *)Header;
  kbts__bucketed_glyph *Result = &Block->Glyphs[Block->Count++];

  Result->Glyph = Glyph;
  Result->SortKey = Glyph->SortKey;
  Result->FeatureValue = FeatureValue;

  Glyph->Bucketed = Result;
  Glyph->BucketedBucketIndex = (kbts_u16)BucketIndex;

  return Result;
}

kbts_b32 kbts__BucketGlyphBlocks(kbts_shape_scratchpad *Scratchpad, kbts_glyph *Glyph, kbts_un MinimumSequentialLookupIndex)
{
  kbts_b32 Result = 0;
  kbts_shape_config *Config = Scratchpad->Config;
  kbts_glyph_config *GlyphConfig = Glyph->Config;
  kbts_un SequentialLookupCount = kbts__SequentialLookupCount(Config);
  kbts_un WordsPerRow = kbts__MatrixWordsPerRow(SequentialLookupCount);
  kbts_un RowFlatWordIndex = Glyph->Id * WordsPerRow;
  // Row-relative.
  kbts__matrix_index MatrixIndex = kbts__IdSequentialLookupMatrixIndex(MinimumSequentialLookupIndex, 0, SequentialLookupCount);
  // Mask out lookups < MinimumSequentialLookupIndex.
  kbts_u32 BeforeFirstMask = ((1u << MatrixIndex.BitIndex) - 1);
  kbts_u32 Bits = 0;
  kbts_un SequentialLookupIndexOffset = 0;
  kbts_un WordIndex = MatrixIndex.WordIndex + 1;

  void *BlockEquivalenceClassesPacked = KBTS__POINTER_OFFSET(void, Config, Config->OffsetToMatrixBlockEquivalenceClassesPacked);
  kbts_u32 *Blocks = kbts__shape_config_IdSequentialLookupMatrix(Config);

  if(!GlyphConfig)
  {
    Bits = kbts__BlockMatrixWord(Config, BlockEquivalenceClassesPacked, Blocks, RowFlatWordIndex + MatrixIndex.WordIndex) & ~BeforeFirstMask;

    while((WordIndex < WordsPerRow) &&
          !Bits)
    {
      Bits = kbts__BlockMatrixWord(Config, BlockEquivalenceClassesPacked, Blocks, RowFlatWordIndex + WordIndex);

      WordIndex += 1;
      SequentialLookupIndexOffset += KBTS__BIT_WIDTH(kbts_u32);
    }
  }
  else
  {
    kbts_u32 *AtEnabled = &GlyphConfig->EnabledLookupBits[MatrixIndex.WordIndex];
    kbts_u32 *AtDisabled = &GlyphConfig->DisabledLookupBits[MatrixIndex.WordIndex];

    Bits = ((kbts__BlockMatrixWord(Config, BlockEquivalenceClassesPacked, Blocks, RowFlatWordIndex + MatrixIndex.WordIndex) | *AtEnabled++) & ~(*AtDisabled++)) & ~BeforeFirstMask;

    while((WordIndex < WordsPerRow) &&
          !Bits)
    {
      Bits = ((kbts__BlockMatrixWord(Config, BlockEquivalenceClassesPacked, Blocks, RowFlatWordIndex + WordIndex) | *AtEnabled++) & ~(*AtDisabled++));

      WordIndex += 1;
      SequentialLookupIndexOffset += KBTS__BIT_WIDTH(kbts_u32);
    }
  }

  if(Bits)
  {
    SequentialLookupIndexOffset += (kbts_un)kbts__LsbPositionOrBitWidth32(Bits) - (kbts_un)MatrixIndex.BitIndex;
    kbts_un SequentialLookupIndex = MinimumSequentialLookupIndex + SequentialLookupIndexOffset;
    kbts_u16 FeatureValue = 1;

    if(GlyphConfig)
    {
      KBTS__FOR(NonBinaryEnabledLookupIndex, 0, GlyphConfig->NonBinaryEnabledLookupCount)
      {
        kbts__enabled_lookup *Enabled = &GlyphConfig->NonBinaryEnabledLookups[NonBinaryEnabledLookupIndex];

        if(Enabled->SequentialLookupIndex == SequentialLookupIndex)
        {
          FeatureValue = (kbts_u16)Enabled->Value;

          break;
        }
      }
    }

    kbts__InsertGlyphIntoBucket(Scratchpad, SequentialLookupIndex, Glyph, FeatureValue);
    Result = 1;
  }

  return Result;
}

kbts_b32 kbts__BucketGlyph(kbts_shape_scratchpad *Scratchpad, kbts_glyph *Glyph, kbts_un MinimumSequentialLookupIndex, kbts_b32 ScanBackwards)
{
  kbts_b32 Result = 0;
  kbts_shape_config *Config = Scratchpad->Config;
  kbts_un SequentialLookupCount = kbts__SequentialLookupCount(Config);

  if(MinimumSequentialLookupIndex < SequentialLookupCount)
  {
    kbts__matrix_index LastIndex = kbts__IdSequentialLookupMatrixIndex(SequentialLookupCount - 1, Glyph->Id, SequentialLookupCount);
    kbts_un OnePastLastWordIndex = LastIndex.WordIndex + 1;

    if(Glyph->Id < Config->GlyphCount)
    {
      kbts_glyph_config *GlyphConfig = Glyph->Config;

      if(Config->BytesPerMatrixBlockIndex)
      {
        Result = kbts__BucketGlyphBlocks(Scratchpad, Glyph, MinimumSequentialLookupIndex);
      }
      else if(!GlyphConfig)
      {
        kbts_u32 *IdSequentialLookupMatrix = kbts__shape_config_IdSequentialLookupMatrix(Config);
        kbts__matrix_index MatrixIndex = kbts__IdSequentialLookupMatrixIndex(MinimumSequentialLookupIndex, Glyph->Id, SequentialLookupCount);
        kbts_u32 *At = &IdSequentialLookupMatrix[MatrixIndex.WordIndex];
        // Mask out lookups < MinimumSequentialLookupIndex.
        kbts_u32 BeforeFirstMask = ((1u << MatrixIndex.BitIndex) - 1);
        kbts_u32 Bits = *At++ & ~BeforeFirstMask;
        kbts_un SequentialLookupIndexOffset = 0;

        kbts_un WordIndex = MatrixIndex.WordIndex + 1;
        while((WordIndex < OnePastLastWordIndex) &&
              !Bits)
        {
          Bits = *At++;

          WordIndex += 1;
          SequentialLookupIndexOffset += KBTS__BIT_WIDTH(kbts_u32);
        }

        if(Bits)
        {
          SequentialLookupIndexOffset += (kbts_un)kbts__LsbPositionOrBitWidth32(Bits) - (kbts_un)MatrixIndex.BitIndex;
          kbts_un SequentialLookupIndex = MinimumSequentialLookupIndex + SequentialLookupIndexOffset;
          kbts__InsertGlyphIntoBucket(Scratchpad, SequentialLookupIndex, Glyph, 1);
          Result = 1;
        }
      }
      else
      {
        kbts_u32 *IdSequentialLookupMatrix = kbts__shape_config_IdSequentialLookupMatrix(Config);
        kbts__matrix_index MatrixIndex = kbts__IdSequentialLookupMatrixIndex(MinimumSequentialLookupIndex, Glyph->Id, SequentialLookupCount);
        kbts__matrix_index RowIndex = kbts__IdSequentialLookupMatrixIndex(MinimumSequentialLookupIndex, 0, SequentialLookupCount);

        kbts_u32 *At = &IdSequentialLookupMatrix[MatrixIndex.WordIndex];
        kbts_u32 *AtEnabled = &GlyphConfig->EnabledLookupBits[RowIndex.WordIndex];
        kbts_u32 *AtDisabled = &GlyphConfig->DisabledLookupBits[RowIndex.WordIndex];

        // Mask out lookups < MinimumSequentialLookupIndex.
        kbts_u32 BeforeFirstMask = ((1u << MatrixIndex.BitIndex) - 1);

        kbts_u32 Bits = ((*At++ | *AtEnabled++) & ~(*AtDisabled++)) & ~BeforeFirstMask;
        kbts_un SequentialLookupIndexOffset = 0;

        kbts_un WordIndex = MatrixIndex.WordIndex + 1;
        while((WordIndex < OnePastLastWordIndex) &&
              !Bits)
        {
          Bits = ((*At++ | *AtEnabled++) & ~(*AtDisabled++));

          WordIndex += 1;
          SequentialLookupIndexOffset += KBTS__BIT_WIDTH(kbts_u32);
        }

        if(Bits)
        {
          SequentialLookupIndexOffset += (kbts_un)kbts__LsbPositionOrBitWidth32(Bits) - (kbts_un)MatrixIndex.BitIndex;
          kbts_un SequentialLookupIndex = MinimumSequentialLookupIndex + SequentialLookupIndexOffset;
          kbts_u16 FeatureValue = 1;

          KBTS__FOR(NonBinaryEnabledLookupIndex, 0, GlyphConfig->NonBinaryEnabledLookupCount)
          {
            kbts__enabled_lookup *Enabled = &GlyphConfig->NonBinaryEnabledLookups[NonBinaryEnabledLookupIndex];

            if(Enabled->SequentialLookupIndex == SequentialLookupIndex)
            {
              FeatureValue = (kbts_u16)Enabled->Value;

              break;
            }
          }

          kbts__InsertGlyphIntoBucket(Scratchpad, SequentialLookupIndex, Glyph, FeatureValue);
          Result = 1;
        }
      }
    }
    else
    {
      // Out-of-bounds glyphs traverse every lookup, I guess.
      kbts__InsertGlyphIntoBucket(Scratchpad, MinimumSequentialLookupIndex, Glyph, 1);
    }
  }

  return Result;
}

void kbts__GsubMutate(kbts_shape_scratchpad *Scratchpad, kbts_font *Font, kbts_glyph *Glyph, kbts_un CurrentSequentialLookupIndex, kbts_u16 NewId, kbts_u32 Flags)
{
  Glyph->Id = NewId;
  Glyph->Classes = kbts__GlyphClasses(Font, NewId);
  Glyph->Flags = (Glyph->Flags & ~KBTS_GLYPH_FLAG_FIRST_IN_MULTIPLE_SUBSTITUTION) | Flags;

  kbts__UnbucketGlyph(Scratchpad, Glyph);
  kbts__BucketGlyph(Scratchpad, Glyph, CurrentSequentialLookupIndex + 1, 0);
}

kbts_b32 kbts__BucketedGlyphIsValid(kbts__bucketed_glyph *Bucketed)
{
  kbts_b32 Result = (Bucketed->SortKey != KBTS__DELETED_SORT_KEY);
  return Result;
}

void kbts__FreeBucketedGlyphBlock(kbts_shape_scratchpad *Scratchpad, kbts__bucketed_glyph_block *Block)
{
  KBTS__DLLIST_REMOVE(&Block->Header);
  KBTS__DLLIST_INSERT_BEFORE(&Block->Header, &Scratchpad->FreeBucketedBlockSentinel);
}

void kbts__SortGlyphBucket(kbts_shape_scratchpad *Scratchpad, kbts_un SequentialLookupIndex)
{
  kbts__bucketed_glyph_block_header *Sentinel = &Scratchpad->LookupGlyphBuckets[SequentialLookupIndex];

  // @Speed: Use merge sort?
  kbts__bucketed_glyph_block *ForwardBlock = (kbts__bucketed_glyph_block *)Sentinel->Next;

  kbts_un DeletedCount = 0;
  if(&ForwardBlock->Header != Sentinel)
  {
    DeletedCount += (ForwardBlock->Glyphs[0].SortKey == KBTS__DELETED_SORT_KEY);
  }

  kbts_un ForwardIndex = 1;
  if(ForwardIndex == ForwardBlock->Count)
  {
    ForwardBlock = (kbts__bucketed_glyph_block *)ForwardBlock->Header.Next;
    ForwardIndex = 0;
  }

  while(&ForwardBlock->Header != Sentinel)
  {
    kbts__bucketed_glyph Bucketed = ForwardBlock->Glyphs[ForwardIndex];
    kbts_u32 SortKey = Bucketed.SortKey;

    kbts__bucketed_glyph_block *BackwardBlock = ForwardBlock;
    kbts_un BackwardIndex = ForwardIndex;
    for(;;)
    {
      kbts__bucketed_glyph_block *NextBackwardBlock = BackwardBlock;
      kbts_un NextBackwardIndex = BackwardIndex;
      if(NextBackwardIndex)
      {
        NextBackwardIndex -= 1;
      }
      else
      {
        NextBackwardBlock = (kbts__bucketed_glyph_block *)BackwardBlock->Header.Prev;

        if(&NextBackwardBlock->Header == Sentinel)
        {
          break;
        }

        NextBackwardIndex = NextBackwardBlock->Count - 1;
      }

      kbts_u32 ScanSortKey = NextBackwardBlock->Glyphs[NextBackwardIndex].SortKey;

      if(ScanSortKey > SortKey)
      {
        kbts__bucketed_glyph *From = &NextBackwardBlock->Glyphs[NextBackwardIndex];
        kbts__bucketed_glyph *To = &BackwardBlock->Glyphs[BackwardIndex];

        BackwardBlock->Glyphs[BackwardIndex] = NextBackwardBlock->Glyphs[NextBackwardIndex];

        if(From->SortKey != KBTS__DELETED_SORT_KEY)
        {
          To->Glyph->Bucketed = To;
        }
      }
      else
      {
        break;
      }

      BackwardBlock = NextBackwardBlock;
      BackwardIndex = NextBackwardIndex;
    }

    kbts__bucketed_glyph *To = &BackwardBlock->Glyphs[BackwardIndex];
    *To = Bucketed;
    if(SortKey != KBTS__DELETED_SORT_KEY)
    {
      To->Glyph->Bucketed = To;
    }

    DeletedCount += (SortKey == KBTS__DELETED_SORT_KEY);

    ForwardIndex += 1;
    if(ForwardIndex == ForwardBlock->Count)
    {
      ForwardBlock = (kbts__bucketed_glyph_block *)ForwardBlock->Header.Next;
      ForwardIndex = 0;
    }
  }

  for(kbts__bucketed_glyph_block_header *Header = Sentinel->Prev;
      Header != Sentinel;
      )
  {
    kbts__bucketed_glyph_block_header *Prev = Header->Prev;
    kbts__bucketed_glyph_block *Block = (kbts__bucketed_glyph_block *)Header;

    if(DeletedCount >= Block->Count)
    {
      DeletedCount -= Block->Count;

      kbts__FreeBucketedGlyphBlock(Scratchpad, Block);
    }
    else
    {
      Block->Count -= (kbts_u32)DeletedCount;

      break;
    }

    Header = Prev;
  }
}

}}//qor::textshaping