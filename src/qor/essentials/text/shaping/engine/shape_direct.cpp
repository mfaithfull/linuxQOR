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

// doc: docs/src/qor/essentials/text/shaping/engine/shape_direct.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../segment/classification.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../engine/lookup_filter.h"
#include "../engine/glyph_list.h"
#include "../engine/glyph_storage.h"
#include "../core/allocator.h"
#include "../engine/bucketed_glyphs.h"
#include "../engine/driver_support.h"
#include "../engine/shaping_ops.h"
#include "../engine/cluster.h"
#include "../engine/op_reader.h"
#include "../engine/glyph_storage_lifecycle.h"
#include "../engine/shape_direct.h"

namespace qor{ namespace textshaping{

void kbts__ShapeDirect(kbts_shape_scratchpad *Scratchpad, kbts_glyph_storage *Storage, kbts_direction RunDirection, kbts_s16 *VariationVectorNormalized)
{
  KBTS_INSTRUMENT_FUNCTION_BEGIN;

  Scratchpad->VariationVectorNormalized = VariationVectorNormalized;
  kbts__EnsureGlyphStorageInitialized(Storage);

  if(kbts__GlyphIsValid(Storage, Storage->GlyphSentinel.Next))
  {
    Scratchpad->Ip = 0;
    Scratchpad->FeatureStagesRead = 0;
    Scratchpad->OpKind = 0;
    Scratchpad->RunDirection = RunDirection;
    Scratchpad->NextGlyphUid = 0;
    Scratchpad->SequentialLookupIndexIndex = 0;

    { // @Cleanup @Speed
      kbts_un SequentialLookupCount = kbts__SequentialLookupCount(Scratchpad->Config);
      KBTS__FOR(LookupIndex, 0, SequentialLookupCount)
      {
        kbts__FreeGlyphBucket(Scratchpad, LookupIndex);
      }
    }

    if(Scratchpad->Config &&
       (Scratchpad->Config->Shaper == KBTS_SHAPER_TIBETAN))
    {
      // Tibetan doesn't go through the normal NORMALIZE path, so we have to set ApproximateInputGlyphCount here.
      kbts_un InputGlyphCount = 0;

      KBTS__FOR_GLYPH(Storage, Glyph)
      {
        InputGlyphCount += 1;
      }

      Scratchpad->ApproximateInputGlyphCount = Scratchpad->ApproximateOutputGlyphCount = (kbts_u32)InputGlyphCount;
    }

    KBTS_INSTRUMENT_BLOCK_BEGIN(ReadOpLoop0);

    // For simple shapers, all of the shaping happens in this single loop.
    // For complex shapers, this loop is preparing the text for clustering logic, which happens below.
    while(kbts__ReadOp(Scratchpad, KBTS__OP_KIND_BEGIN_CLUSTER))
    {
      kbts__ExecuteOp(Scratchpad, Storage);

      if(Scratchpad->Error)
      {
        return;
      }
    }

    KBTS_INSTRUMENT_BLOCK_END(ReadOpLoop0);

    if(Scratchpad->OpKind == KBTS__OP_KIND_BEGIN_CLUSTER)
    {
      kbts_u32 BeginClusterSequentialLookupIndexIndex = Scratchpad->SequentialLookupIndexIndex;
      kbts_u32 BeginClusterIp = Scratchpad->Ip;
      kbts_u32 BeginClusterFeatureStagesRead = Scratchpad->FeatureStagesRead;
      kbts_glyph *TopLevelGlyph = Storage->GlyphSentinel.Next;

      { // @Cleanup @Speed
        // We have been bucketing all glyphs into cluster lookups. That's no good!
        // For now, we zero all the buckets here and bucket the glyphs again, one cluster at a time.
        kbts_un SequentialLookupCount = kbts__SequentialLookupCount(Scratchpad->Config);
        KBTS__FOR(LookupIndex, BeginClusterSequentialLookupIndexIndex, SequentialLookupCount)
        {
          kbts__FreeGlyphBucket(Scratchpad, LookupIndex);
        }
      }

      Scratchpad->ClusterAtStartOfWord = 1;

      while(kbts__GlyphIsValid(Storage, TopLevelGlyph))
      {
        kbts_b32 WordBreak = 0;

        Scratchpad->Ip = BeginClusterIp;
        Scratchpad->FeatureStagesRead = BeginClusterFeatureStagesRead;
        Scratchpad->SequentialLookupIndexIndex = BeginClusterSequentialLookupIndexIndex;

        {
          // We need to store this in case TopLevelGlyph is reordered.
          kbts_glyph *OneBeforeFirstClusterGlyph = TopLevelGlyph->Prev;
          kbts_glyph *OnePastLastClusterGlyph = kbts__BeginCluster(Scratchpad, Storage, TopLevelGlyph);

          if(Scratchpad->Error)
          {
            return;
          }

          WordBreak = !(OnePastLastClusterGlyph->Prev->UnicodeFlags & KBTS_UNICODE_FLAG_PART_OF_WORD);
          Scratchpad->Cluster = kbts__PushGlyphList(Storage, OneBeforeFirstClusterGlyph->Next, OnePastLastClusterGlyph->Prev);
        }

        // Bucket cluster glyphs for the first cluster op (or later).
        KBTS__FOR_GLYPH(Storage, Glyph)
        {
          if(!kbts__BucketGlyph(Scratchpad, Glyph, BeginClusterSequentialLookupIndexIndex, 0))
          {
            kbts__UnbucketGlyph(Scratchpad, Glyph);
          }
        }

        while(kbts__ReadOp(Scratchpad, KBTS__OP_KIND_END_CLUSTER))
        {
          kbts__ExecuteOp(Scratchpad, Storage);

          if(Scratchpad->Error)
          {
            return;
          }
        }

        kbts__EndCluster(Scratchpad, Storage);

        while(kbts__ReadOp(Scratchpad, KBTS__OP_KIND_END_SYLLABLE))
        {
          kbts__ExecuteOp(Scratchpad, Storage);

          if(Scratchpad->Error)
          {
            return;
          }
        }

        // Reattach the cluster to the main list.
        Storage->GlyphSentinel.Next->Prev = Scratchpad->Cluster.OneBeforeFirst;
        Storage->GlyphSentinel.Prev->Next = Scratchpad->Cluster.OnePastLast;
        TopLevelGlyph = Scratchpad->Cluster.OnePastLast;

        kbts__PopGlyphList(Storage, &Scratchpad->Cluster);

        Scratchpad->ClusterAtStartOfWord = WordBreak;
      }

      // Post-clustering ops work across clusters.
      // This is where Indic GPOS + post-passes happen.
      while(kbts__ReadOp(Scratchpad, 0))
      {
        kbts__ExecuteOp(Scratchpad, Storage);

        if(Scratchpad->Error)
        {
          return;
        }
      }
    }
  }

  KBTS_INSTRUMENT_FUNCTION_END;
}

void kbts_DestroyShapeScratchpad(kbts_shape_scratchpad *Scratchpad)
{
  if(Scratchpad)
  {
    kbts_allocator_function *Allocator = Scratchpad->Allocator;
    void *AllocatorData = Scratchpad->AllocatorData;

    // We cannot just free the blocks inline, because freeing a start-of-allocation block will
    // invalidate a bunch of other, unrelated blocks.
    // We first store all of the start-of-allocation blocks in this list, and we then free them all at the end.
    kbts__bucketed_glyph_block_header StartOfAllocationSentinel;
    KBTS__DLLIST_SENTINEL_INIT(&StartOfAllocationSentinel);

    kbts_un SequentialLookupCount = Scratchpad->SequentialLookupCount;
    KBTS__FOR(LookupIndex, 0, SequentialLookupCount)
    {
      kbts__bucketed_glyph_block_header *Sentinel = &Scratchpad->LookupGlyphBuckets[LookupIndex];
      for(kbts__bucketed_glyph_block_header *Header = Sentinel->Next;
          Header != Sentinel;
          )
      {
        kbts__bucketed_glyph_block_header *Next = Header->Next;

        kbts__bucketed_glyph_block *Block = (kbts__bucketed_glyph_block *)Header;
        if(Block->StartOfAllocation)
        {
          KBTS__DLLIST_REMOVE(&Block->Header);
          KBTS__DLLIST_INSERT_BEFORE(&Block->Header, &StartOfAllocationSentinel);
        }

        Header = Next;
      }
    }

    for(kbts__bucketed_glyph_block_header *Header = Scratchpad->FreeBucketedBlockSentinel.Next;
        Header != &Scratchpad->FreeBucketedBlockSentinel;
        )
    {
      kbts__bucketed_glyph_block_header *Next = Header->Next;

      kbts__bucketed_glyph_block *Block = (kbts__bucketed_glyph_block *)Header;
      if(Block->StartOfAllocation)
      {
        KBTS__DLLIST_REMOVE(&Block->Header);
        KBTS__DLLIST_INSERT_BEFORE(&Block->Header, &StartOfAllocationSentinel);
      }

      Header = Next;
    }

    for(kbts__bucketed_glyph_block_header *Header = StartOfAllocationSentinel.Next;
        Header != &StartOfAllocationSentinel;
        )
    {
      kbts__bucketed_glyph_block_header *Next = Header->Next;

      kbts__AllocatorFree(Allocator, AllocatorData, Header);

      Header = Next;
    }

    if(Scratchpad->SelfAllocated)
    {
      kbts__AllocatorFree(Allocator, AllocatorData, Scratchpad);
    }
  }
}

kbts_shape_error kbts_ShapeDirect2(kbts_shape_scratchpad *Scratchpad, kbts_glyph_storage *Storage, kbts_direction RunDirection, kbts_s16 *VariationVectorNormalized, kbts_glyph_iterator *Output)
{
  kbts__ShapeDirect(Scratchpad, Storage, RunDirection, VariationVectorNormalized);
  kbts_shape_error Result = Scratchpad->Error;

  if(!Result)
  {
    *Output = kbts_ActiveGlyphIterator(Storage);
  }
  else
  {
    std::memset(Output, 0, sizeof(*Output));
  }

  return Result;
}

kbts_shape_error kbts_ShapeDirect(kbts_shape_scratchpad *Scratchpad, kbts_glyph_storage *Storage, kbts_direction RunDirection, kbts_glyph_iterator *Output)
{
  kbts_shape_error Result = kbts_ShapeDirect2(Scratchpad, Storage, RunDirection, 0, Output);

  return Result;
}

}}//qor::textshaping