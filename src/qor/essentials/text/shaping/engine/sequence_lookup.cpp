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

// doc: docs/src/qor/essentials/text/shaping/engine/sequence_lookup.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_access.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../font/ttf_classdef.h"
#include "../engine/lookup_filter.h"
#include "../engine/sequence_lookup.h"

namespace qor{ namespace textshaping{

	TSsequence_match TSMatchIdOrClassSequenceSlowPath(TS_glyph_storage *Storage, TSunpacked_lookup *Lookup, uint32_t SkipFlags, uint32_t SkipUnicodeFlags, uint16_t *Expected, size_t ExpectedCount, uint16_t *ClassDefinition, TS_glyph *AtGlyph, bool Backward)
	{
		size_t MatchCount = 0;
		size_t GlyphCounter = 0;

		while(TSGlyphIsValid(Storage, AtGlyph) && (MatchCount < ExpectedCount))
		{
			size_t Value = ClassDefinition ? TSGlyphClassFromTable(ClassDefinition, AtGlyph->Id).Class : AtGlyph->Id;

			if((Value == TSReadU16Unaligned(&Expected[MatchCount])) && TSGlyphPassesLookupFilter(AtGlyph, Lookup))
			{
				MatchCount += 1;
			}
			else if(!TSSkipGlyph(AtGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
			{
				break;
			}

			AtGlyph = Backward ? AtGlyph->Prev : AtGlyph->Next;
			GlyphCounter += 1;
		}

		TSsequence_match Result = QOR_PP_TS__ZERO;
		Result.MatchCount = (uint16_t)MatchCount;
		Result.MatchOrSkipCount = (uint16_t)GlyphCounter;
		Result.OnePastMatchGlyph = AtGlyph;
		return Result;
	}

	TSsequence_match TSMatchCoverageSequence(TS_glyph_storage *Storage, TSunpacked_lookup *Lookup, uint32_t SkipFlags, uint32_t SkipUnicodeFlags, void *Base, uint16_t *CoverageOffsets, size_t CoverageCount, TS_glyph *AtGlyph, bool Backward)
	{
		size_t CoverageIndex = 0;
		size_t GlyphCounter = 0;
		while(TSGlyphIsValid(Storage, AtGlyph) && (CoverageIndex < CoverageCount))
		{
			TScoverage *Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Base, TSReadU16Unaligned(&CoverageOffsets[CoverageIndex]));

			TScover_glyph_result Cover = TSCoverGlyph(Coverage, AtGlyph->Id);
			if(Cover.Valid && TSGlyphPassesLookupFilter(AtGlyph, Lookup))
			{
				CoverageIndex += 1;
			}
			else if(!TSSkipGlyph(AtGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
			{
				break;
			}

			AtGlyph = Backward ? AtGlyph->Prev : AtGlyph->Next;
			GlyphCounter += 1;
		}

		TSsequence_match Result = QOR_PP_TS__ZERO;
		Result.MatchCount = (uint16_t)CoverageIndex;
		Result.MatchOrSkipCount = (uint16_t)GlyphCounter;
		Result.OnePastMatchGlyph = AtGlyph;
		return Result;
	}

	bool TSBranchlessCompareArray16(uint16_t *A, uint16_t *B, size_t Count)
	{
		uint16_t DifferenceMask = 0;
		QOR_PP_TS__FOR(Index, 0, Count)
		{
			// It turns out we always read aligned data from 'A' so far.
			// This is a bit subtle and error-prone, but it's useful to distinguish the two for validation purposes.
			DifferenceMask |= A[Index] ^ TSReadU16Unaligned(&B[Index]);
		}
		return (bool)DifferenceMask;
	}

	TSsequence_lookup_result TSDoSequenceLookup(TS_glyph_storage *Storage, TSunpacked_lookup *Lookup, uint16_t *Base, TScover_glyph_result Cover, TS_glyph *AtGlyph, TSskip_flags SkipFlags, uint32_t SkipUnicodeFlags)
	{
		QOR_PP_TS_INSTRUMENT_FUNCTION_BEGIN;
		TSsequence_lookup_result Result = QOR_PP_TS__ZERO;
		Result.OnePastLastGlyphMatched = AtGlyph->Next;

		TS_glyph *CurrentGlyph = AtGlyph;
		TS_glyph *InputGlyph = AtGlyph->Next;
		size_t InputGlyphsTraversed = 1;
		TS_glyph *BacktrackGlyph = AtGlyph->Prev;

		uint16_t LookupFormat = TSReadU16Unaligned(Base);
		uint16_t Lookup_Type = Lookup->Type;

		// Lookup types 7 and 8 are dispatch mechanisms. They do not substitute anything by themselves, they only point to
		// other rules.
		// Some formats have multiple rules; when that happens, we only ever match on the first one that fits.

		// We want to go to the right LookupType/SubtableFormat combination in a single jump, so we concatenate them here.
		// GSUB format 5 == GPOS format 7.
		// GSUB format 6 == GPOS format 8.
		switch(((uint32_t)Lookup_Type << 16) | (uint32_t)LookupFormat)
		{
		case 0x50001:
		case 0x70001:
		{
			TSsequence_context_1 *Subst = (TSsequence_context_1 *)Base;
			TSsequence_rule_set *Set = TSGetSequenceRuleSet(Subst, Cover.Index);

			if(Set)
			{
				enum {RuleGlyphCapacity = 64}; // @Hardcoded
				uint16_t Ids[RuleGlyphCapacity];
				uint16_t InputGlyphOffsets[RuleGlyphCapacity];
				TS_glyph *InputGlyphs[RuleGlyphCapacity];
				size_t Set_Count = TSReadU16Unaligned(&Set->Count);
				size_t IdCount = 0;
				bool SkippedMatchableGlyph = 0;

				QOR_PP_TS__FOR(RuleIndex, 0, Set_Count)
				{
					TSsequence_rule *Rule = TSGetSequenceRule(Set, RuleIndex);
					size_t Rule_GlyphCount = TSReadU16Unaligned(&Rule->GlyphCount);

					if(Rule_GlyphCount <= RuleGlyphCapacity)
					{
						uint16_t *InputSequence = QOR_PP_TS__POINTER_AFTER(uint16_t, Rule);

						while(TSGlyphIsValid(Storage, InputGlyph) &&
									((IdCount + 1) < Rule_GlyphCount))
						{
							if(!TSSkipGlyph(InputGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
							{
								InputGlyphOffsets[IdCount] = (uint16_t)InputGlyphsTraversed;
								InputGlyphs[IdCount] = InputGlyph;
								Ids[IdCount++] = InputGlyph->Id;
							}
							else if(!SkippedMatchableGlyph)
							{
								// @Speed: We are calling this twice, including the SkipGlyph call above.
								SkippedMatchableGlyph = TSGlyphPassesLookupFilter(InputGlyph, Lookup);
							}

							InputGlyph = InputGlyph->Next;
							InputGlyphsTraversed += 1;
						}

						if(((IdCount + 1) >= Rule_GlyphCount) &&
							!TSBranchlessCompareArray16(Ids, InputSequence, Rule_GlyphCount - 1))
						{
							Result.InputSequenceCountIncludingSkippedGlyphs = 1;
							if(Rule_GlyphCount > 1)
							{
								Result.InputSequenceCountIncludingSkippedGlyphs = InputGlyphOffsets[Rule_GlyphCount - 2] + 1;
								Result.OnePastLastGlyphMatched = InputGlyphs[Rule_GlyphCount - 2]->Next;
							}

							goto Match0;
						}
						else if(SkippedMatchableGlyph &&
										Rule_GlyphCount)
						{
							TSsequence_match InputMatch = TSMatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, InputSequence, Rule_GlyphCount - 1, 0, AtGlyph->Next, 0);

							if(InputMatch.MatchCount == (Rule_GlyphCount - 1))
							{
								Result.InputSequenceCountIncludingSkippedGlyphs = 1 + InputMatch.MatchOrSkipCount;
								Result.OnePastLastGlyphMatched = InputMatch.OnePastMatchGlyph;

								goto Match0;
							}
						}

						if(0)
						{
							Match0:;
							Result.Records = (TSsequence_lookup_record *)(InputSequence + Rule_GlyphCount - 1);
							Result.RecordCount = TSReadU16Unaligned(&Rule->SequenceLookupCount);
							Result.Matched = 1;

							break;
						}
					}
				}
			}
		}
		break;

		case 0x50002:
		case 0x70002:
		{
			TSsequence_context_2 *Subst = (TSsequence_context_2 *)Base;
			uint16_t *ClassDefinitionBase = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, TSReadU16Unaligned(&Subst->ClassDefOffset));

			enum {RuleGlyphCapacity = 64}; // @Hardcoded
			uint16_t InputClasses[RuleGlyphCapacity];
			uint16_t InputOffsets[RuleGlyphCapacity];
			TS_glyph *InputGlyphs[RuleGlyphCapacity];
			size_t InputCount = 0;
			bool SkippedMatchableGlyph = 0;

			// For class-based contexts, the coverage index is not used.
			// Instead, we know which set to use based on the current glyph's class.
			// From the Microsoft docs:
			//   The class value is used as the index into an array of offsets to ClassSequenceRuleSet tables.
			TSglyph_class_from_table_result CurrentGlyphClass = TSGlyphClassFromTable(ClassDefinitionBase, CurrentGlyph->Id);
			TSclass_sequence_rule_set *Set = TSGetClassSequenceRuleSet(Subst, CurrentGlyphClass.Class);

			if((CurrentGlyphClass.Class < TSReadU16Unaligned(&Subst->ClassSequenceRuleSetCount)) &&
				Set)
			{
				size_t Set_Count = TSReadU16Unaligned(&Set->Count);

				QOR_PP_TS__FOR(RuleIndex, 0, Set_Count)
				{
					TSclass_sequence_rule *Rule = TSGetClassSequenceRule(Set, RuleIndex);
					size_t Rule_GlyphCount = TSReadU16Unaligned(&Rule->GlyphCount);

					if(Rule_GlyphCount <= RuleGlyphCapacity)
					{
						uint16_t *InputSequence = QOR_PP_TS__POINTER_AFTER(uint16_t, Rule);

						while(TSGlyphIsValid(Storage, InputGlyph) &&
									((InputCount + 1) < Rule_GlyphCount))
						{
							if(!TSSkipGlyph(InputGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
							{
								InputOffsets[InputCount] = (uint16_t)InputGlyphsTraversed;
								InputGlyphs[InputCount] = InputGlyph;
								InputClasses[InputCount++] = TSGlyphClassFromTable(ClassDefinitionBase, InputGlyph->Id).Class;
							}
							else if(!SkippedMatchableGlyph)
							{
								SkippedMatchableGlyph = TSGlyphPassesLookupFilter(InputGlyph, Lookup);
							}

							InputGlyph = InputGlyph->Next;
							InputGlyphsTraversed += 1;
						}

						if(((InputCount + 1) >= Rule_GlyphCount) &&
							!TSBranchlessCompareArray16(InputClasses, InputSequence, Rule_GlyphCount - 1))
						{
							Result.InputSequenceCountIncludingSkippedGlyphs = 1;
							if(Rule_GlyphCount > 1)
							{
								Result.InputSequenceCountIncludingSkippedGlyphs = InputOffsets[Rule_GlyphCount - 2] + 1;
								Result.OnePastLastGlyphMatched = InputGlyphs[Rule_GlyphCount - 2]->Next;
							}

							goto Match1;
						}
						else if(SkippedMatchableGlyph &&
										Rule_GlyphCount)
						{
							TSsequence_match InputMatch = TSMatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, InputSequence, Rule_GlyphCount - 1, ClassDefinitionBase, AtGlyph->Next, 0);

							if(InputMatch.MatchCount == (Rule_GlyphCount - 1))
							{
								Result.InputSequenceCountIncludingSkippedGlyphs = 1 + InputMatch.MatchOrSkipCount;
								Result.OnePastLastGlyphMatched = InputMatch.OnePastMatchGlyph;

								goto Match1;
							}
						}

						if(0)
						{
							Match1:;
							Result.Records = (TSsequence_lookup_record *)(InputSequence + Rule_GlyphCount - 1);
							Result.RecordCount = TSReadU16Unaligned(&Rule->SequenceLookupCount);
							Result.Matched = 1;

							break;
						}
					}
				}
			}
		}
		break;

		case 0x50003:
		case 0x70003:
		{
			TSsequence_context_3 *Subst = (TSsequence_context_3 *)Base;
			uint16_t *CoverageOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
			size_t Subst_GlyphCount = TSReadU16Unaligned(&Subst->GlyphCount);

			TSsequence_match InputMatch = TSMatchCoverageSequence(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Subst, CoverageOffsets, Subst_GlyphCount, AtGlyph, 0);

			if(InputMatch.MatchCount == Subst_GlyphCount)
			{
				Result.Records = (TSsequence_lookup_record *)(CoverageOffsets + Subst_GlyphCount);
				Result.RecordCount = TSReadU16Unaligned(&Subst->SequenceLookupCount);
				Result.InputSequenceCountIncludingSkippedGlyphs = InputMatch.MatchOrSkipCount;
				Result.OnePastLastGlyphMatched = InputMatch.OnePastMatchGlyph;
				Result.Matched = 1;
			}
		}
		break;

		case 0x60001:
		case 0x80001:
		{
			TSchained_sequence_context_1 *Subst = (TSchained_sequence_context_1 *)Base;
			TSchained_sequence_rule_set *Set = TSGetChainedSequenceRuleSet(Subst, Cover.Index);

			if(Set)
			{
				enum {RuleGlyphCapacity = 64}; // @Hardcoded
				uint16_t BacktrackIds[RuleGlyphCapacity];
				uint16_t InputIds[RuleGlyphCapacity];
				uint16_t InputOffsets[RuleGlyphCapacity];
				TS_glyph *InputGlyphs[RuleGlyphCapacity];
				size_t BacktrackCount = 0;
				size_t InputCount = 0;
				size_t Set_Count = TSReadU16Unaligned(&Set->Count);
				bool SkippedMatchableGlyph = 0;

				QOR_PP_TS__FOR(RuleIndex, 0, Set_Count)
				{
					TSchained_sequence_rule *Rule = TSGetChainedSequenceRule(Set, RuleIndex);
					TSunpacked_chained_sequence_rule Unpacked = TSUnpackChainedSequenceRule(Rule, 0);

					if((Unpacked.BacktrackCount <= RuleGlyphCapacity) &&
						(Unpacked.InputCount <= RuleGlyphCapacity) &&
						(Unpacked.LookaheadCount <= RuleGlyphCapacity))
					{
						while(TSGlyphIsValid(Storage, BacktrackGlyph) &&
									(BacktrackCount < Unpacked.BacktrackCount))
						{
							if(!TSSkipGlyph(BacktrackGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
							{
								BacktrackIds[BacktrackCount++] = BacktrackGlyph->Id;
							}
							else if(!SkippedMatchableGlyph)
							{
								SkippedMatchableGlyph = TSGlyphPassesLookupFilter(BacktrackGlyph, Lookup);
							}

							BacktrackGlyph = BacktrackGlyph->Prev;
						}

						size_t TotalInputGlyphsRequired = Unpacked.InputCount - 1 + Unpacked.LookaheadCount;
						while(TSGlyphIsValid(Storage, InputGlyph) && (InputCount < TotalInputGlyphsRequired))
						{
							if(!TSSkipGlyph(InputGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
							{
								InputGlyphs[InputCount] = InputGlyph;
								InputOffsets[InputCount] = (uint16_t)InputGlyphsTraversed;
								InputIds[InputCount++] = InputGlyph->Id;
							}
							else if(!SkippedMatchableGlyph)
							{
								SkippedMatchableGlyph = TSGlyphPassesLookupFilter(InputGlyph, Lookup);
							}

							InputGlyph = InputGlyph->Next;
							InputGlyphsTraversed += 1;
						}

						if((BacktrackCount >= Unpacked.BacktrackCount) && (InputCount >= TotalInputGlyphsRequired) &&
							!TSBranchlessCompareArray16(BacktrackIds, Unpacked.Backtrack, Unpacked.BacktrackCount) &&
							!TSBranchlessCompareArray16(InputIds, Unpacked.Input, Unpacked.InputCount - 1) &&
							!TSBranchlessCompareArray16(InputIds + Unpacked.InputCount - 1, Unpacked.Lookahead, Unpacked.LookaheadCount))
						{
							Result.InputSequenceCountIncludingSkippedGlyphs = 1;
							if(Unpacked.InputCount > 1)
							{
								Result.InputSequenceCountIncludingSkippedGlyphs = InputOffsets[Unpacked.InputCount - 2] + 1;
								Result.OnePastLastGlyphMatched = InputGlyphs[Unpacked.InputCount - 2]->Next;

							}

							goto Match2;
						}
						else if(SkippedMatchableGlyph &&
										Unpacked.InputCount)
						{
							TSsequence_match BacktrackMatch = TSMatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Unpacked.Backtrack, Unpacked.BacktrackCount, 0, AtGlyph->Prev, 1);

							if(BacktrackMatch.MatchCount == Unpacked.BacktrackCount)
							{
								TSsequence_match InputMatch = TSMatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Unpacked.Input, Unpacked.InputCount - 1, 0, AtGlyph->Next, 0);

								if(InputMatch.MatchCount == (Unpacked.InputCount - 1))
								{
									TSsequence_match LookaheadMatch = TSMatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Unpacked.Lookahead, Unpacked.LookaheadCount, 0, InputMatch.OnePastMatchGlyph, 0);

									if(LookaheadMatch.MatchCount == Unpacked.LookaheadCount)
									{
										Result.InputSequenceCountIncludingSkippedGlyphs = (uint16_t)(1 + InputMatch.MatchOrSkipCount);
										Result.OnePastLastGlyphMatched = InputMatch.OnePastMatchGlyph;

										goto Match2;
									}
								}
							}
						}

						if(0)
						{
							Match2:;

							Result.Records = Unpacked.Records;
							Result.RecordCount = Unpacked.RecordCount;
							Result.Matched = 1;

							break;
						}
					}
				}
			}
		}
		break;

		case 0x60002:
		case 0x80002:
		{
			TSchained_sequence_context_2 *Subst = (TSchained_sequence_context_2 *)Base;
			uint16_t *BacktrackClassDefinition = 0;
			uint16_t *InputClassDefinition = 0;
			uint16_t *LookaheadClassDefinition = 0;
			size_t Subst_BacktrackClassDefOffset = TSReadU16Unaligned(&Subst->BacktrackClassDefOffset);
			size_t Subst_InputClassDefOffset = TSReadU16Unaligned(&Subst->InputClassDefOffset);
			size_t Subst_LookaheadClassDefOffset = TSReadU16Unaligned(&Subst->LookaheadClassDefOffset);
			if(Subst_BacktrackClassDefOffset) {BacktrackClassDefinition = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, Subst_BacktrackClassDefOffset);}
			if(Subst_InputClassDefOffset) {InputClassDefinition = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, Subst_InputClassDefOffset);}
			if(Subst_LookaheadClassDefOffset) {LookaheadClassDefinition = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, Subst_LookaheadClassDefOffset);}

			// @Incomplete: Do this with all sequence types!

			// @Hardcoded: Pre-alloc this using LookupInfo!
			enum {RuleGlyphCapacity = 64};
			uint16_t BacktrackClasses[RuleGlyphCapacity];
			uint16_t InputClasses[RuleGlyphCapacity];
			uint16_t InputClassOffsets[RuleGlyphCapacity];
			TS_glyph *InputGlyphs[RuleGlyphCapacity];
			uint16_t LookaheadClasses[RuleGlyphCapacity];
			size_t BacktrackClassCount = 0;
			size_t InputClassCount = 0;

			bool SkippedMatchableGlyph = 0;

			// Just like lookup 5.2, we use the current glyph class to figure out which set to look up.
			// From the Microsoft docs:
			// If found, the client then searches in the class definition table to find the class value assigned to the
			// current glyph. The class value is used as the index into an array of offsets to ChainedClassSequenceRuleSet
			// tables.
			//
			uint16_t CurrentGlyphClass = TSGlyphClassFromTable(InputClassDefinition, CurrentGlyph->Id).Class;
			TSchained_sequence_rule_set *Set = TSGetChainedClassSequenceRuleSet(Subst, CurrentGlyphClass);
			// If the glyph was contained in the coverage table, then it should have a valid class.
			// Nevertheless, one Harfbuzz test font did not remove out-of-bounds glyph classes from the class definition
			// table here, so we double-check it here.
			// (It is also possible for a font to want to reuse the same class definition table across multiple lookups,
			//  in which case ignoring these classes becomes a feature.)
			if((CurrentGlyphClass < TSReadU16Unaligned(&Subst->ChainedClassSequenceRuleSetCount)) &&
				Set)
			{
				size_t Set_Count = TSReadU16Unaligned(&Set->Count);

				QOR_PP_TS__FOR(RuleIndex, 0, Set_Count)
				{
					TSchained_sequence_rule *Rule = TSGetChainedClassSequenceRule(Set, RuleIndex);
					TSunpacked_chained_sequence_rule Unpacked = TSUnpackChainedSequenceRule(Rule, 0);

					if((Unpacked.BacktrackCount <= RuleGlyphCapacity) &&
						(Unpacked.InputCount <= RuleGlyphCapacity) &&
						(Unpacked.LookaheadCount <= RuleGlyphCapacity))
					{
						while(TSGlyphIsValid(Storage, BacktrackGlyph) &&
									(BacktrackClassCount < Unpacked.BacktrackCount))
						{
							if(!TSSkipGlyph(BacktrackGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
							{
								// @Robustness: Do we want to break if we don't find a class?
								TSglyph_class_from_table_result Class = TSGlyphClassFromTable(BacktrackClassDefinition, BacktrackGlyph->Id);
								BacktrackClasses[BacktrackClassCount++] = Class.Class;
							}
							else if(!SkippedMatchableGlyph)
							{
								SkippedMatchableGlyph = TSGlyphPassesLookupFilter(BacktrackGlyph, Lookup);
							}

							BacktrackGlyph = BacktrackGlyph->Prev;
						}

						size_t InputClassCountRequired = Unpacked.InputCount - 1 + Unpacked.LookaheadCount;
						while(TSGlyphIsValid(Storage, InputGlyph) &&
									(InputClassCount < InputClassCountRequired))
						{
							if(!TSSkipGlyph(InputGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
							{
								TSglyph_class_from_table_result InputClass = TSGlyphClassFromTable(InputClassDefinition, InputGlyph->Id);
								// In many cases, the font designer just wants to match "a set of glyphs" forward,
								// and it doesn't matter whether those glyphs are in the input sequence or part of the lookahead.
								// This happens often enough that we care to special-case it.
								TSglyph_class_from_table_result LookaheadClass = InputClass;
								if(LookaheadClassDefinition &&
									(LookaheadClassDefinition != InputClassDefinition))
								{
									LookaheadClass = TSGlyphClassFromTable(LookaheadClassDefinition, InputGlyph->Id);
								}

								// @Robustness: Do we want to break if we don't find a class?
								InputGlyphs[InputClassCount] = InputGlyph;
								InputClassOffsets[InputClassCount] = (uint16_t)InputGlyphsTraversed;
								InputClasses[InputClassCount] = InputClass.Class;
								LookaheadClasses[InputClassCount] = LookaheadClass.Class;

								InputClassCount += 1;
							}
							else if(!SkippedMatchableGlyph)
							{
								SkippedMatchableGlyph = TSGlyphPassesLookupFilter(InputGlyph, Lookup);
							}

							InputGlyph = InputGlyph->Next;
							InputGlyphsTraversed += 1;
						}

						if((BacktrackClassCount >= Unpacked.BacktrackCount) &&
							(InputClassCount >= InputClassCountRequired) &&
							!TSBranchlessCompareArray16(BacktrackClasses, Unpacked.Backtrack, Unpacked.BacktrackCount) &&
							!TSBranchlessCompareArray16(InputClasses, Unpacked.Input, Unpacked.InputCount - 1) &&
							!TSBranchlessCompareArray16(LookaheadClasses + Unpacked.InputCount - 1, Unpacked.Lookahead, Unpacked.LookaheadCount))
						{
							Result.InputSequenceCountIncludingSkippedGlyphs = 1;
							if(Unpacked.InputCount > 1)
							{
								Result.InputSequenceCountIncludingSkippedGlyphs = InputClassOffsets[Unpacked.InputCount - 2] + 1;
								Result.OnePastLastGlyphMatched = InputGlyphs[Unpacked.InputCount - 2]->Next;

							}

							goto Match3;
						}
						else if(SkippedMatchableGlyph &&
										Unpacked.InputCount)
						{
							TSsequence_match BacktrackMatch = TSMatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Unpacked.Backtrack, Unpacked.BacktrackCount, BacktrackClassDefinition, AtGlyph->Prev, 1);

							if(BacktrackMatch.MatchCount == Unpacked.BacktrackCount)
							{
								TSsequence_match InputMatch = TSMatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Unpacked.Input, Unpacked.InputCount - 1, InputClassDefinition, AtGlyph->Next, 0);

								if(InputMatch.MatchCount == (Unpacked.InputCount - 1))
								{
									TSsequence_match LookaheadMatch = TSMatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Unpacked.Lookahead, Unpacked.LookaheadCount, LookaheadClassDefinition, InputMatch.OnePastMatchGlyph, 0);

									if(LookaheadMatch.MatchCount == Unpacked.LookaheadCount)
									{
										Result.InputSequenceCountIncludingSkippedGlyphs = (uint16_t)(1 + InputMatch.MatchOrSkipCount);
										Result.OnePastLastGlyphMatched = InputMatch.OnePastMatchGlyph;

										goto Match3;
									}
								}
							}
						}

						if(0)
						{
							Match3:;
							Result.Records = Unpacked.Records;
							Result.RecordCount = Unpacked.RecordCount;
							Result.Matched = 1;

							break;
						}
					}
				}
			}
		}
		break;

		case 0x60003:
		case 0x80003:
		{
			TSchained_sequence_context_3 *Subst = (TSchained_sequence_context_3 *)Base;
			TSunpacked_chained_sequence_context_3 Unpacked = TSUnpackChainedSequenceContext3(Subst, 0);

			// Since chained sequence contexts roll the coverage for the first glyph into an array, you'd think that
			// the matching logic for the first glyph would be the same as for any other glyph in that array.
			// You'd be wrong!
			// The first glyph does _not_ have to pass glyph filtering logic. It just has to pass the coverage test.
			// Every other input glyph still does, though.
			TScover_glyph_result CurrentCover = QOR_PP_TS__ZERO;
			CurrentCover.Valid = !Unpacked.InputCount || TSGlyphPassesLookupFilter(CurrentGlyph, Lookup);
			if(Unpacked.InputCount)
			{
				TScoverage *CurrentCoverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&Unpacked.InputCoverageOffsets[0]));
				CurrentCover = TSCoverGlyph(CurrentCoverage, CurrentGlyph->Id);
			}

			if(CurrentCover.Valid)
			{
				TSsequence_match BacktrackMatch = TSMatchCoverageSequence(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Subst, Unpacked.BacktrackCoverageOffsets, Unpacked.BacktrackCount, BacktrackGlyph, 1);
				TSsequence_match InputMatch = TSMatchCoverageSequence(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Subst, Unpacked.InputCoverageOffsets + 1, Unpacked.InputCount - 1, InputGlyph, 0);
				size_t MatchingInputGlyphCount = 1 + InputMatch.MatchCount;
				size_t MatchedOrSkippedInputGlyphCount = 1 + InputMatch.MatchOrSkipCount;
				TSsequence_match LookaheadMatch = TSMatchCoverageSequence(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Subst, Unpacked.LookaheadCoverageOffsets, Unpacked.LookaheadCount, InputMatch.OnePastMatchGlyph, 0);

				if((BacktrackMatch.MatchCount == Unpacked.BacktrackCount) &&
					(MatchingInputGlyphCount == Unpacked.InputCount) &&
					(LookaheadMatch.MatchCount == Unpacked.LookaheadCount))
				{
					Result.Records = Unpacked.Records;
					Result.RecordCount = Unpacked.RecordCount;
					Result.InputSequenceCountIncludingSkippedGlyphs = (uint16_t)MatchedOrSkippedInputGlyphCount;
					Result.OnePastLastGlyphMatched = InputMatch.OnePastMatchGlyph;
					Result.Matched = 1;

					break;
				}
			}
		}
		break;
		}

		QOR_PP_TS_INSTRUMENT_FUNCTION_END;
		return Result;
	}

}}//qor::textshaping
