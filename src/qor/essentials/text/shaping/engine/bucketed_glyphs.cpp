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

	TSbucketed_glyph_block *TSNewBucketedGlyphBlock(TS_shape_scratchpad *Scratchpad)
	{
		TSbucketed_glyph_block_header *New = Scratchpad->FreeBucketedBlockSentinel.Prev;
		if(New == &Scratchpad->FreeBucketedBlockSentinel)
		{
			// Allocate new blocks.
			size_t BlocksToAllocateCount = 4096 / sizeof(TSbucketed_glyph_block);
			// D4: non-QOR allocation. Blocks allocated via the scratchpad's allocator
			// (defaults to TSDefaultAllocator); see shaping/status.md.
			TSbucketed_glyph_block *NewBlocks = (TSbucketed_glyph_block *)TSAllocatorAllocate(Scratchpad->Allocator, Scratchpad->AllocatorData, sizeof(TSbucketed_glyph_block) * BlocksToAllocateCount);

			if(NewBlocks)
			{
				QOR_PP_TS__FOR(NewBlockIndex, 0, BlocksToAllocateCount)
				{
					TSbucketed_glyph_block *NewBlock = &NewBlocks[NewBlockIndex];
					NewBlock->Count = 0;

					if(NewBlockIndex)
					{
						QOR_PP_TS__DLLIST_INSERT_BEFORE(&NewBlock->Header, &Scratchpad->FreeBucketedBlockSentinel);
						NewBlock->StartOfAllocation = 0;
					}
					else
					{
						NewBlock->StartOfAllocation = 1;
					}
				}

				TSbucketed_glyph_block *NewBlock = &NewBlocks[0];
				New = &NewBlock->Header;
			}
			else
			{
				Scratchpad->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;

				return 0;
			}
		}
		else
		{
			QOR_PP_TS__DLLIST_REMOVE(New);
		}

		TSbucketed_glyph_block *Result = (TSbucketed_glyph_block *)New;
		Result->Count = 0;

		return Result;
	}

	TSbucketed_glyph *TSInsertGlyphIntoBucket(TS_shape_scratchpad *Scratchpad, size_t BucketIndex, TS_glyph *Glyph, uint16_t FeatureValue)
	{
		TSbucketed_glyph_block_header *Sentinel = &Scratchpad->LookupGlyphBuckets[BucketIndex];
		TSbucketed_glyph_block_header *Header = Sentinel->Prev;
		bool NeedNewBlock = (Header == Sentinel);
		if(!NeedNewBlock)
		{
			TSbucketed_glyph_block *LastBlock = (TSbucketed_glyph_block *)Header;
			NeedNewBlock = (LastBlock->Count == QOR_PP_TS__BUCKETED_GLYPHS_PER_BLOCK);
		}

		if(NeedNewBlock)
		{
			TSbucketed_glyph_block *NewBlock = TSNewBucketedGlyphBlock(Scratchpad);
			if(NewBlock)
			{
				QOR_PP_TS__DLLIST_INSERT_BEFORE(&NewBlock->Header, Sentinel);
				Header = &NewBlock->Header;
			}
		}

		TSbucketed_glyph_block *Block = (TSbucketed_glyph_block *)Header;
		TSbucketed_glyph *Result = &Block->Glyphs[Block->Count++];

		Result->Glyph = Glyph;
		Result->SortKey = Glyph->SortKey;
		Result->FeatureValue = FeatureValue;

		Glyph->Bucketed = Result;
		Glyph->BucketedBucketIndex = (uint16_t)BucketIndex;

		return Result;
	}

	bool TSBucketGlyphBlocks(TS_shape_scratchpad *Scratchpad, TS_glyph *Glyph, size_t MinimumSequentialLookupIndex)
	{
		bool Result = 0;
		TS_shape_config *Config = Scratchpad->Config;
		TS_glyph_config *GlyphConfig = Glyph->Config;
		size_t SequentialLookupCount = TSSequentialLookupCount(Config);
		size_t WordsPerRow = TSMatrixWordsPerRow(SequentialLookupCount);
		size_t RowFlatWordIndex = Glyph->Id * WordsPerRow;
		// Row-relative.
		TSmatrix_index MatrixIndex = TSIdSequentialLookupMatrixIndex(MinimumSequentialLookupIndex, 0, SequentialLookupCount);
		// Mask out lookups < MinimumSequentialLookupIndex.
		uint32_t BeforeFirstMask = ((1u << MatrixIndex.BitIndex) - 1);
		uint32_t Bits = 0;
		size_t SequentialLookupIndexOffset = 0;
		size_t WordIndex = MatrixIndex.WordIndex + 1;

		void *BlockEquivalenceClassesPacked = QOR_PP_TS__POINTER_OFFSET(void, Config, Config->OffsetToMatrixBlockEquivalenceClassesPacked);
		uint32_t *Blocks = TSshape_config_IdSequentialLookupMatrix(Config);

		if(!GlyphConfig)
		{
			Bits = TSBlockMatrixWord(Config, BlockEquivalenceClassesPacked, Blocks, RowFlatWordIndex + MatrixIndex.WordIndex) & ~BeforeFirstMask;

			while((WordIndex < WordsPerRow) &&
						!Bits)
			{
				Bits = TSBlockMatrixWord(Config, BlockEquivalenceClassesPacked, Blocks, RowFlatWordIndex + WordIndex);

				WordIndex += 1;
				SequentialLookupIndexOffset += QOR_PP_TS__BIT_WIDTH(uint32_t);
			}
		}
		else
		{
			uint32_t *AtEnabled = &GlyphConfig->EnabledLookupBits[MatrixIndex.WordIndex];
			uint32_t *AtDisabled = &GlyphConfig->DisabledLookupBits[MatrixIndex.WordIndex];

			Bits = ((TSBlockMatrixWord(Config, BlockEquivalenceClassesPacked, Blocks, RowFlatWordIndex + MatrixIndex.WordIndex) | *AtEnabled++) & ~(*AtDisabled++)) & ~BeforeFirstMask;

			while((WordIndex < WordsPerRow) &&
						!Bits)
			{
				Bits = ((TSBlockMatrixWord(Config, BlockEquivalenceClassesPacked, Blocks, RowFlatWordIndex + WordIndex) | *AtEnabled++) & ~(*AtDisabled++));

				WordIndex += 1;
				SequentialLookupIndexOffset += QOR_PP_TS__BIT_WIDTH(uint32_t);
			}
		}

		if(Bits)
		{
			SequentialLookupIndexOffset += (size_t)TSLsbPositionOrBitWidth32(Bits) - (size_t)MatrixIndex.BitIndex;
			size_t SequentialLookupIndex = MinimumSequentialLookupIndex + SequentialLookupIndexOffset;
			uint16_t FeatureValue = 1;

			if(GlyphConfig)
			{
				QOR_PP_TS__FOR(NonBinaryEnabledLookupIndex, 0, GlyphConfig->NonBinaryEnabledLookupCount)
				{
					TSenabled_lookup *Enabled = &GlyphConfig->NonBinaryEnabledLookups[NonBinaryEnabledLookupIndex];

					if(Enabled->SequentialLookupIndex == SequentialLookupIndex)
					{
						FeatureValue = (uint16_t)Enabled->Value;

						break;
					}
				}
			}

			TSInsertGlyphIntoBucket(Scratchpad, SequentialLookupIndex, Glyph, FeatureValue);
			Result = 1;
		}

		return Result;
	}

	bool TSBucketGlyph(TS_shape_scratchpad *Scratchpad, TS_glyph *Glyph, size_t MinimumSequentialLookupIndex, bool /*ScanBackwards*/)
	{
		bool Result = 0;
		TS_shape_config *Config = Scratchpad->Config;
		size_t SequentialLookupCount = TSSequentialLookupCount(Config);

		if(MinimumSequentialLookupIndex < SequentialLookupCount)
		{
			TSmatrix_index LastIndex = TSIdSequentialLookupMatrixIndex(SequentialLookupCount - 1, Glyph->Id, SequentialLookupCount);
			size_t OnePastLastWordIndex = LastIndex.WordIndex + 1;

			if(Glyph->Id < Config->GlyphCount)
			{
				TS_glyph_config *GlyphConfig = Glyph->Config;

				if(Config->BytesPerMatrixBlockIndex)
				{
					Result = TSBucketGlyphBlocks(Scratchpad, Glyph, MinimumSequentialLookupIndex);
				}
				else if(!GlyphConfig)
				{
					uint32_t *IdSequentialLookupMatrix = TSshape_config_IdSequentialLookupMatrix(Config);
					TSmatrix_index MatrixIndex = TSIdSequentialLookupMatrixIndex(MinimumSequentialLookupIndex, Glyph->Id, SequentialLookupCount);
					uint32_t *At = &IdSequentialLookupMatrix[MatrixIndex.WordIndex];
					// Mask out lookups < MinimumSequentialLookupIndex.
					uint32_t BeforeFirstMask = ((1u << MatrixIndex.BitIndex) - 1);
					uint32_t Bits = *At++ & ~BeforeFirstMask;
					size_t SequentialLookupIndexOffset = 0;

					size_t WordIndex = MatrixIndex.WordIndex + 1;
					while((WordIndex < OnePastLastWordIndex) &&
								!Bits)
					{
						Bits = *At++;

						WordIndex += 1;
						SequentialLookupIndexOffset += QOR_PP_TS__BIT_WIDTH(uint32_t);
					}

					if(Bits)
					{
						SequentialLookupIndexOffset += (size_t)TSLsbPositionOrBitWidth32(Bits) - (size_t)MatrixIndex.BitIndex;
						size_t SequentialLookupIndex = MinimumSequentialLookupIndex + SequentialLookupIndexOffset;
						TSInsertGlyphIntoBucket(Scratchpad, SequentialLookupIndex, Glyph, 1);
						Result = 1;
					}
				}
				else
				{
					uint32_t *IdSequentialLookupMatrix = TSshape_config_IdSequentialLookupMatrix(Config);
					TSmatrix_index MatrixIndex = TSIdSequentialLookupMatrixIndex(MinimumSequentialLookupIndex, Glyph->Id, SequentialLookupCount);
					TSmatrix_index RowIndex = TSIdSequentialLookupMatrixIndex(MinimumSequentialLookupIndex, 0, SequentialLookupCount);

					uint32_t *At = &IdSequentialLookupMatrix[MatrixIndex.WordIndex];
					uint32_t *AtEnabled = &GlyphConfig->EnabledLookupBits[RowIndex.WordIndex];
					uint32_t *AtDisabled = &GlyphConfig->DisabledLookupBits[RowIndex.WordIndex];

					// Mask out lookups < MinimumSequentialLookupIndex.
					uint32_t BeforeFirstMask = ((1u << MatrixIndex.BitIndex) - 1);

					uint32_t Bits = ((*At++ | *AtEnabled++) & ~(*AtDisabled++)) & ~BeforeFirstMask;
					size_t SequentialLookupIndexOffset = 0;

					size_t WordIndex = MatrixIndex.WordIndex + 1;
					while((WordIndex < OnePastLastWordIndex) &&
								!Bits)
					{
						Bits = ((*At++ | *AtEnabled++) & ~(*AtDisabled++));

						WordIndex += 1;
						SequentialLookupIndexOffset += QOR_PP_TS__BIT_WIDTH(uint32_t);
					}

					if(Bits)
					{
						SequentialLookupIndexOffset += (size_t)TSLsbPositionOrBitWidth32(Bits) - (size_t)MatrixIndex.BitIndex;
						size_t SequentialLookupIndex = MinimumSequentialLookupIndex + SequentialLookupIndexOffset;
						uint16_t FeatureValue = 1;

						QOR_PP_TS__FOR(NonBinaryEnabledLookupIndex, 0, GlyphConfig->NonBinaryEnabledLookupCount)
						{
							TSenabled_lookup *Enabled = &GlyphConfig->NonBinaryEnabledLookups[NonBinaryEnabledLookupIndex];

							if(Enabled->SequentialLookupIndex == SequentialLookupIndex)
							{
								FeatureValue = (uint16_t)Enabled->Value;

								break;
							}
						}

						TSInsertGlyphIntoBucket(Scratchpad, SequentialLookupIndex, Glyph, FeatureValue);
						Result = 1;
					}
				}
			}
			else
			{
				// Out-of-bounds glyphs traverse every lookup, I guess.
				TSInsertGlyphIntoBucket(Scratchpad, MinimumSequentialLookupIndex, Glyph, 1);
			}
		}

		return Result;
	}

	void TSGsubMutate(TS_shape_scratchpad *Scratchpad, TS_font *Font, TS_glyph *Glyph, size_t CurrentSequentialLookupIndex, uint16_t NewId, uint32_t Flags)
	{
		Glyph->Id = NewId;
		Glyph->Classes = TSGlyphClasses(Font, NewId);
		Glyph->Flags = (Glyph->Flags & ~QOR_PP_TS_GLYPH_FLAG_FIRST_IN_MULTIPLE_SUBSTITUTION) | Flags;

		TSUnbucketGlyph(Scratchpad, Glyph);
		TSBucketGlyph(Scratchpad, Glyph, CurrentSequentialLookupIndex + 1, 0);
	}

	bool TSBucketedGlyphIsValid(TSbucketed_glyph *Bucketed)
	{
		bool Result = (Bucketed->SortKey != QOR_PP_TS__DELETED_SORT_KEY);
		return Result;
	}

	void TSFreeBucketedGlyphBlock(TS_shape_scratchpad *Scratchpad, TSbucketed_glyph_block *Block)
	{
		QOR_PP_TS__DLLIST_REMOVE(&Block->Header);
		QOR_PP_TS__DLLIST_INSERT_BEFORE(&Block->Header, &Scratchpad->FreeBucketedBlockSentinel);
	}

	void TSSortGlyphBucket(TS_shape_scratchpad *Scratchpad, size_t SequentialLookupIndex)
	{
		TSbucketed_glyph_block_header *Sentinel = &Scratchpad->LookupGlyphBuckets[SequentialLookupIndex];

		// @Speed: Use merge sort?
		TSbucketed_glyph_block *ForwardBlock = (TSbucketed_glyph_block *)Sentinel->Next;

		size_t DeletedCount = 0;
		if(&ForwardBlock->Header != Sentinel)
		{
			DeletedCount += (ForwardBlock->Glyphs[0].SortKey == QOR_PP_TS__DELETED_SORT_KEY);
		}

		size_t ForwardIndex = 1;
		if(ForwardIndex == ForwardBlock->Count)
		{
			ForwardBlock = (TSbucketed_glyph_block *)ForwardBlock->Header.Next;
			ForwardIndex = 0;
		}

		while(&ForwardBlock->Header != Sentinel)
		{
			TSbucketed_glyph Bucketed = ForwardBlock->Glyphs[ForwardIndex];
			uint32_t SortKey = Bucketed.SortKey;

			TSbucketed_glyph_block *BackwardBlock = ForwardBlock;
			size_t BackwardIndex = ForwardIndex;
			for(;;)
			{
				TSbucketed_glyph_block *NextBackwardBlock = BackwardBlock;
				size_t NextBackwardIndex = BackwardIndex;
				if(NextBackwardIndex)
				{
					NextBackwardIndex -= 1;
				}
				else
				{
					NextBackwardBlock = (TSbucketed_glyph_block *)BackwardBlock->Header.Prev;

					if(&NextBackwardBlock->Header == Sentinel)
					{
						break;
					}

					NextBackwardIndex = NextBackwardBlock->Count - 1;
				}

				uint32_t ScanSortKey = NextBackwardBlock->Glyphs[NextBackwardIndex].SortKey;

				if(ScanSortKey > SortKey)
				{
					TSbucketed_glyph *From = &NextBackwardBlock->Glyphs[NextBackwardIndex];
					TSbucketed_glyph *To = &BackwardBlock->Glyphs[BackwardIndex];

					BackwardBlock->Glyphs[BackwardIndex] = NextBackwardBlock->Glyphs[NextBackwardIndex];

					if(From->SortKey != QOR_PP_TS__DELETED_SORT_KEY)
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

			TSbucketed_glyph *To = &BackwardBlock->Glyphs[BackwardIndex];
			*To = Bucketed;
			if(SortKey != QOR_PP_TS__DELETED_SORT_KEY)
			{
				To->Glyph->Bucketed = To;
			}

			DeletedCount += (SortKey == QOR_PP_TS__DELETED_SORT_KEY);

			ForwardIndex += 1;
			if(ForwardIndex == ForwardBlock->Count)
			{
				ForwardBlock = (TSbucketed_glyph_block *)ForwardBlock->Header.Next;
				ForwardIndex = 0;
			}
		}

		for(TSbucketed_glyph_block_header *Header = Sentinel->Prev;
				Header != Sentinel;
				)
		{
			TSbucketed_glyph_block_header *Prev = Header->Prev;
			TSbucketed_glyph_block *Block = (TSbucketed_glyph_block *)Header;

			if(DeletedCount >= Block->Count)
			{
				DeletedCount -= Block->Count;

				TSFreeBucketedGlyphBlock(Scratchpad, Block);
			}
			else
			{
				Block->Count -= (uint32_t)DeletedCount;

				break;
			}

			Header = Prev;
		}
	}

}}//qor::textshaping