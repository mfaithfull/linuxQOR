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

// doc: docs/src/qor/essentials/text/shaping/engine/driver_support.md

#include "src/configuration/configuration.h"

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../ucd/tables.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../engine/lookup_filter.h"
#include "../engine/iteration.h"
#include "../engine/glyph_storage.h"
#include "../engine/gsub_substitution.h"
#include "../engine/driver_support.h"

namespace qor{ namespace textshaping{

	TSglyph_list TSPushGlyphList(TS_glyph_storage *Storage, TS_glyph *First, TS_glyph *Last)
	{
		TSglyph_list Result = QOR_PP_TS__ZERO;

		Result.SentinelPrev = Storage->GlyphSentinel.Prev;
		Result.SentinelNext = Storage->GlyphSentinel.Next;
		Result.OneBeforeFirst = First->Prev;
		Result.OnePastLast = Last->Next;

		First->Prev = Last->Next = (TS_glyph *)&Storage->GlyphSentinel;
		First->Prev->Next = First;
		Last->Next->Prev = Last;

		return Result;
	}

	void TSPopGlyphList(TS_glyph_storage *Storage, TSglyph_list *List)
	{
		List->OneBeforeFirst->Next = Storage->GlyphSentinel.Next;
		List->OnePastLast->Prev = Storage->GlyphSentinel.Prev;

		// Storage->GlyphSentinel.Prev->Next = Storage->GlyphSentinel.Next->Prev = &Storage->GlyphSentinel;

		if((TS_glyph *)&Storage->GlyphSentinel != List->OneBeforeFirst)
		{
			Storage->GlyphSentinel.Next = List->SentinelNext;
		}
		if((TS_glyph *)&Storage->GlyphSentinel != List->OnePastLast)
		{
			Storage->GlyphSentinel.Prev = List->SentinelPrev;
		}

		Storage->GlyphSentinel.Prev->Next = Storage->GlyphSentinel.Next->Prev = (TS_glyph *)&Storage->GlyphSentinel;

		std::memset(List, 0, sizeof(*List));
	}

	void TSGsubFrameInitialize(TSgsub_frame *Frame, TS_glyph *InputGlyph, uint16_t LookupIndex)
	{
		std::memset(Frame, 0, sizeof(*Frame));
		Frame->InputGlyph = InputGlyph;
		Frame->LookupIndex = LookupIndex;
	}

	int TSWouldSubstitute(TS_shape_scratchpad *Scratchpad, TS_shape_config *Config, TS_glyph_storage *Storage, TSlookup_list *LookupList, TSgsub_frame *Frames, TSfeature *Feature, TSskip_flags SkipFlags, TS_glyph *Glyphs, size_t GlyphCount)
	{
		int Result = 0;

		QOR_PP_TS_ASSERT(GlyphCount <= 4);
		TS_glyph TempSentinel;
		TS_glyph Scratch[4];

		QOR_PP_TS__FOR(GlyphIndex, 0, GlyphCount)
		{
			TS_glyph *ScratchGlyph = &Scratch[GlyphIndex];

			// Glyphs is assumed to be in-order on the stack or something.
			// This is one of the rare places where we manipulate arrays.
			*ScratchGlyph = Glyphs[GlyphIndex];
			ScratchGlyph->Prev = ScratchGlyph - 1;
			ScratchGlyph->Next = ScratchGlyph + 1;
		}
		Scratch[0].Prev = &TempSentinel;
		Scratch[GlyphCount - 1].Next = &TempSentinel;
		TempSentinel.Next = &Scratch[0];
		TempSentinel.Prev = &Scratch[GlyphCount - 1];

		TSglyph_list OldList = TSPushGlyphList(Storage, &Scratch[0], &Scratch[GlyphCount - 1]);

		TSiterate_lookups IterateLookups = TSIterateLookups(LookupList, Feature);
		while(TSNextLookup(&IterateLookups))
		{
			if(IterateLookups.Lookup)
			{
				TS_glyph *CurrentGlyph = &Scratch[0];
				while(TSGlyphIsValid(Storage, CurrentGlyph))
				{
					TSGsubFrameInitialize(&Frames[0], CurrentGlyph, IterateLookups.LookupIndex);
					size_t FrameCount = 1;

					TSBeginLookupApplication(Scratchpad, CurrentGlyph);

					while(FrameCount)
					{
						TSsubstitution_result_flags SubstitutionResult = TSDoSubstitution(Scratchpad, Config, Storage, LookupList, 0, 0, Frames, &FrameCount, 1, SkipFlags, 0);

						if(SubstitutionResult & QOR_PP_TS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION)
						{
							Result = 1;
							goto Done;
						}
					}

					CurrentGlyph = TSEndLookupApplication(Scratchpad);
				}
			}
		}

	Done:;
		TSPopGlyphList(Storage, &OldList);

		return Result;
	}

	void TSDllistReverseSublist(TS_glyph *First, TS_glyph *OnePastLast)
	{
		TS_glyph *OneBeforeFirst = First->Prev;
		TS_glyph *Last = First;

		for(TS_glyph *Glyph = First;
				;
				)
		{
			TS_glyph *Next = Glyph->Next;

			Glyph->Next = Glyph->Prev;
			Glyph->Prev = Next;

			Last = Glyph;
			Glyph = Next;
			if(Glyph == OnePastLast)
			{
				break;
			}
		}

		if(First != OnePastLast)
		{
			Last->Prev = OneBeforeFirst;
			Last->Prev->Next = Last;
			First->Next = OnePastLast;
			First->Next->Prev = First;
		}
	}

	uint32_t TSReadU24BeUnaligned(void *Data)
	{
		uint8_t *AsBytes = (uint8_t *)Data;
		uint32_t Result = (uint32_t)(uint8_t)AsBytes[2] | ((uint32_t)(uint8_t)AsBytes[1] << 8) | ((uint32_t)(uint8_t)AsBytes[0] << 16);
		return Result;
	}

	void TSFreeGlyphBucket(TS_shape_scratchpad *Scratchpad, size_t SequentialLookupIndex)
	{
		TSbucketed_glyph_block_header *Sentinel = &Scratchpad->LookupGlyphBuckets[SequentialLookupIndex];

		TSbucketed_glyph_block_header *First = Sentinel->Next;
		TSbucketed_glyph_block_header *Last = Sentinel->Prev;
		if(First != Sentinel)
		{
			First->Prev = Scratchpad->FreeBucketedBlockSentinel.Prev;
			Last->Next = &Scratchpad->FreeBucketedBlockSentinel;

			First->Prev->Next = First;
			Last->Next->Prev = Last;

			QOR_PP_TS__DLLIST_SENTINEL_INIT(Sentinel);
		}
	}

	void TSLoadParents(TS_glyph *Glyph, TS_glyph_parent *Parents, size_t *ParentCount_, uint32_t *ParentsLoaded_)
	{
		int32_t *ParentDeltas = TSGetParentInfoDeltas(Glyph->ParentInfo);
		size_t ParentCount = TSGetParentInfoCount(Glyph->ParentInfo);

		size_t DoubleDecompositionCount = 0;
		QOR_PP_TS__FOR(ParentIndex, 0, ParentCount)
		{
			TS_glyph_parent Parent = QOR_PP_TS__ZERO;
			Parent.Codepoint = Glyph->Codepoint + (uint32_t)ParentDeltas[ParentIndex];

			uint64_t Decomposition = TSGetUnicodeDecomposition(Parent.Codepoint);
			Parent.Codepoint1 = TSGetDecompositionCodepoint(Decomposition, 1);

			Parents[DoubleDecompositionCount++] = Parent;
		}

		*ParentCount_ = DoubleDecompositionCount;
		*ParentsLoaded_ = 0;
	}

}}//qor::textshaping