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

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "src/qor/essentials/text/segment/classification.h"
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

	void TSShapeDirect(TS_shape_scratchpad *Scratchpad, TS_glyph_storage *Storage, TS_direction RunDirection, int16_t *VariationVectorNormalized)
	{
		QOR_PP_TS_INSTRUMENT_FUNCTION_BEGIN;

		Scratchpad->VariationVectorNormalized = VariationVectorNormalized;
		TSEnsureGlyphStorageInitialized(Storage);

		if(TSGlyphIsValid(Storage, Storage->GlyphSentinel.Next))
		{
			Scratchpad->Ip = 0;
			Scratchpad->FeatureStagesRead = 0;
			Scratchpad->OpKind = 0;
			Scratchpad->RunDirection = RunDirection;
			Scratchpad->NextGlyphUid = 0;
			Scratchpad->SequentialLookupIndexIndex = 0;

			{ // @Cleanup @Speed
				size_t SequentialLookupCount = TSSequentialLookupCount(Scratchpad->Config);
				QOR_PP_TS__FOR(LookupIndex, 0, SequentialLookupCount)
				{
					TSFreeGlyphBucket(Scratchpad, LookupIndex);
				}
			}

			if(Scratchpad->Config &&
				(Scratchpad->Config->Shaper == QOR_PP_TS_SHAPER_TIBETAN))
			{
				// Tibetan doesn't go through the normal NORMALIZE path, so we have to set ApproximateInputGlyphCount here.
				size_t InputGlyphCount = 0;

				QOR_PP_TS__FOR_GLYPH(Storage, Glyph)
				{
					InputGlyphCount += 1;
				}

				Scratchpad->ApproximateInputGlyphCount = Scratchpad->ApproximateOutputGlyphCount = (uint32_t)InputGlyphCount;
			}

			QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(ReadOpLoop0);

			// For simple shapers, all of the shaping happens in this single loop.
			// For complex shapers, this loop is preparing the text for clustering logic, which happens below.
			while(TSReadOp(Scratchpad, QOR_PP_TS__OP_KIND_BEGIN_CLUSTER))
			{
				TSExecuteOp(Scratchpad, Storage);

				if(Scratchpad->Error)
				{
					return;
				}
			}

			QOR_PP_TS_INSTRUMENT_BLOCK_END(ReadOpLoop0);

			if(Scratchpad->OpKind == QOR_PP_TS__OP_KIND_BEGIN_CLUSTER)
			{
				uint32_t BeginClusterSequentialLookupIndexIndex = Scratchpad->SequentialLookupIndexIndex;
				uint32_t BeginClusterIp = Scratchpad->Ip;
				uint32_t BeginClusterFeatureStagesRead = Scratchpad->FeatureStagesRead;
				TS_glyph *TopLevelGlyph = Storage->GlyphSentinel.Next;

				{ // @Cleanup @Speed
					// We have been bucketing all glyphs into cluster lookups. That's no good!
					// For now, we zero all the buckets here and bucket the glyphs again, one cluster at a time.
					size_t SequentialLookupCount = TSSequentialLookupCount(Scratchpad->Config);
					QOR_PP_TS__FOR(LookupIndex, BeginClusterSequentialLookupIndexIndex, SequentialLookupCount)
					{
						TSFreeGlyphBucket(Scratchpad, LookupIndex);
					}
				}

				Scratchpad->ClusterAtStartOfWord = 1;

				while(TSGlyphIsValid(Storage, TopLevelGlyph))
				{
					bool WordBreak = 0;

					Scratchpad->Ip = BeginClusterIp;
					Scratchpad->FeatureStagesRead = BeginClusterFeatureStagesRead;
					Scratchpad->SequentialLookupIndexIndex = BeginClusterSequentialLookupIndexIndex;

					{
						// We need to store this in case TopLevelGlyph is reordered.
						TS_glyph *OneBeforeFirstClusterGlyph = TopLevelGlyph->Prev;
						TS_glyph *OnePastLastClusterGlyph = TSBeginCluster(Scratchpad, Storage, TopLevelGlyph);

						if(Scratchpad->Error)
						{
							return;
						}

						WordBreak = !(OnePastLastClusterGlyph->Prev->UnicodeFlags & QOR_PP_TS_UNICODE_FLAG_PART_OF_WORD);
						Scratchpad->Cluster = TSPushGlyphList(Storage, OneBeforeFirstClusterGlyph->Next, OnePastLastClusterGlyph->Prev);
					}

					// Bucket cluster glyphs for the first cluster op (or later).
					QOR_PP_TS__FOR_GLYPH(Storage, Glyph)
					{
						if(!TSBucketGlyph(Scratchpad, Glyph, BeginClusterSequentialLookupIndexIndex, 0))
						{
							TSUnbucketGlyph(Scratchpad, Glyph);
						}
					}

					while(TSReadOp(Scratchpad, QOR_PP_TS__OP_KIND_END_CLUSTER))
					{
						TSExecuteOp(Scratchpad, Storage);

						if(Scratchpad->Error)
						{
							return;
						}
					}

					TSEndCluster(Scratchpad, Storage);

					while(TSReadOp(Scratchpad, QOR_PP_TS__OP_KIND_END_SYLLABLE))
					{
						TSExecuteOp(Scratchpad, Storage);

						if(Scratchpad->Error)
						{
							return;
						}
					}

					// Reattach the cluster to the main list.
					Storage->GlyphSentinel.Next->Prev = Scratchpad->Cluster.OneBeforeFirst;
					Storage->GlyphSentinel.Prev->Next = Scratchpad->Cluster.OnePastLast;
					TopLevelGlyph = Scratchpad->Cluster.OnePastLast;

					TSPopGlyphList(Storage, &Scratchpad->Cluster);

					Scratchpad->ClusterAtStartOfWord = WordBreak;
				}

				// Post-clustering ops work across clusters.
				// This is where Indic GPOS + post-passes happen.
				while(TSReadOp(Scratchpad, 0))
				{
					TSExecuteOp(Scratchpad, Storage);

					if(Scratchpad->Error)
					{
						return;
					}
				}
			}
		}

		QOR_PP_TS_INSTRUMENT_FUNCTION_END;
	}

	void TS_DestroyShapeScratchpad(TS_shape_scratchpad *Scratchpad)
	{
		if(Scratchpad)
		{
			TS_allocator_function *Allocator = Scratchpad->Allocator;
			void *AllocatorData = Scratchpad->AllocatorData;

			// We cannot just free the blocks inline, because freeing a start-of-allocation block will
			// invalidate a bunch of other, unrelated blocks.
			// We first store all of the start-of-allocation blocks in this list, and we then free them all at the end.
			TSbucketed_glyph_block_header StartOfAllocationSentinel;
			QOR_PP_TS__DLLIST_SENTINEL_INIT(&StartOfAllocationSentinel);

			size_t SequentialLookupCount = Scratchpad->SequentialLookupCount;
			QOR_PP_TS__FOR(LookupIndex, 0, SequentialLookupCount)
			{
				TSbucketed_glyph_block_header *Sentinel = &Scratchpad->LookupGlyphBuckets[LookupIndex];
				for(TSbucketed_glyph_block_header *Header = Sentinel->Next;
						Header != Sentinel;
						)
				{
					TSbucketed_glyph_block_header *Next = Header->Next;

					TSbucketed_glyph_block *Block = (TSbucketed_glyph_block *)Header;
					if(Block->StartOfAllocation)
					{
						QOR_PP_TS__DLLIST_REMOVE(&Block->Header);
						QOR_PP_TS__DLLIST_INSERT_BEFORE(&Block->Header, &StartOfAllocationSentinel);
					}

					Header = Next;
				}
			}

			for(TSbucketed_glyph_block_header *Header = Scratchpad->FreeBucketedBlockSentinel.Next;
					Header != &Scratchpad->FreeBucketedBlockSentinel;
					)
			{
				TSbucketed_glyph_block_header *Next = Header->Next;

				TSbucketed_glyph_block *Block = (TSbucketed_glyph_block *)Header;
				if(Block->StartOfAllocation)
				{
					QOR_PP_TS__DLLIST_REMOVE(&Block->Header);
					QOR_PP_TS__DLLIST_INSERT_BEFORE(&Block->Header, &StartOfAllocationSentinel);
				}

				Header = Next;
			}

			for(TSbucketed_glyph_block_header *Header = StartOfAllocationSentinel.Next;
					Header != &StartOfAllocationSentinel;
					)
			{
				TSbucketed_glyph_block_header *Next = Header->Next;

				TSAllocatorFree(Allocator, AllocatorData, Header);

				Header = Next;
			}

			if(Scratchpad->SelfAllocated)
			{
				TSAllocatorFree(Allocator, AllocatorData, Scratchpad);
			}
		}
	}

	TS_shape_error TS_ShapeDirect2(TS_shape_scratchpad *Scratchpad, TS_glyph_storage *Storage, TS_direction RunDirection, int16_t *VariationVectorNormalized, TS_glyph_iterator *Output)
	{
		TSShapeDirect(Scratchpad, Storage, RunDirection, VariationVectorNormalized);
		TS_shape_error Result = Scratchpad->Error;

		if(!Result)
		{
			*Output = TS_ActiveGlyphIterator(Storage);
		}
		else
		{
			std::memset(Output, 0, sizeof(*Output));
		}

		return Result;
	}

	TS_shape_error TS_ShapeDirect(TS_shape_scratchpad *Scratchpad, TS_glyph_storage *Storage, TS_direction RunDirection, TS_glyph_iterator *Output)
	{
		TS_shape_error Result = TS_ShapeDirect2(Scratchpad, Storage, RunDirection, 0, Output);

		return Result;
	}

}}//qor::textshaping