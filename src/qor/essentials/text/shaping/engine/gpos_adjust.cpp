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

// doc: docs/src/qor/essentials/text/shaping/engine/gpos_adjust.md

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
#include "../font/blob.h"
#include "../engine/script_shaper.h"
#include "../engine/sequence_lookup.h"
#include "../engine/gpos_adjust.h"

namespace qor{ namespace textshaping{

	void TSApplyValueRecord(TS_glyph *Glyph, TSresolved_value_record *ValueRecord)
	{
		Glyph->OffsetX += ValueRecord->PlacementX;
		Glyph->OffsetY += ValueRecord->PlacementY;
		Glyph->AdvanceX += ValueRecord->AdvanceX;
		Glyph->AdvanceY += ValueRecord->AdvanceY;
	}

	bool TSNextGlyph(TS_glyph_storage *Storage, TSunpacked_lookup *Lookup, TS_glyph *AtGlyph, TSskip_flags SkipFlags, uint32_t SkipUnicodeFlags, TS_glyph **Match, int Backward)
	{
		TS_glyph *MatchingGlyph = 0;

		while(TSGlyphIsValid(Storage, AtGlyph))
		{
			if(!TSSkipGlyph(AtGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
			{
				MatchingGlyph = AtGlyph;
				break;
			}
			else
			{
				AtGlyph = Backward ? AtGlyph->Prev : AtGlyph->Next;
			}
		}

		*Match = MatchingGlyph;
		return MatchingGlyph != 0;
	}

	void TSAttachGlyph(TS_glyph_storage *Storage, TS_glyph *Parent, TS_glyph *Child, int32_t X, int32_t Y)
	{
		int32_t DeltaOffsetX = X - Child->OffsetX;
		int32_t DeltaOffsetY = Y - Child->OffsetY;

		Child->OffsetX = X;
		Child->OffsetY = Y;
		Child->Flags |= QOR_PP_TS_GLYPH_FLAG_USED_IN_GPOS | QOR_PP_TS_GLYPH_FLAG_NO_BREAK;
		Child->AttachGlyph = Parent;

		Parent->Flags |= QOR_PP_TS_GLYPH_FLAG_USED_IN_GPOS;

		for(TS_glyph *MiddleGlyph = Parent->Next;
				MiddleGlyph != Child;
				MiddleGlyph = MiddleGlyph->Next)
		{
			MiddleGlyph->Flags |= QOR_PP_TS_GLYPH_FLAG_NO_BREAK;
		}

		// @Speed:
		// Attachments can happen in anti-topological order, so we have to fix them up here.
		// We should store glyph parent/child indices instead of traversing all glyphs.
		for(TS_glyph *PostGlyph = Child->Next;
				TSGlyphIsValid(Storage, PostGlyph);
				PostGlyph = PostGlyph->Next)
		{
			if(PostGlyph->AttachGlyph == Child)
			{
				PostGlyph->OffsetX += DeltaOffsetX;
				PostGlyph->OffsetY += DeltaOffsetY;
			}
		}
	}

	void TSSetLookupOnePastLastGlyph(TS_shape_scratchpad *Scratchpad, size_t Index, TS_glyph *Glyph)
	{
		if(Index > Scratchpad->LookupOnePastLastGlyphIndex)
		{
			Scratchpad->LookupOnePastLastGlyphIndex = (uint32_t)Index;
			Scratchpad->LookupOnePastLastGlyph = Glyph;
		}
	}

	TScursive_flags TSGetCursiveFlags(TS_glyph *Glyph)
	{
		TScursive_flags Result = (TScursive_flags)Glyph->MarkOrdering;
		return Result;
	}

	void TSSetCursiveFlags(TS_glyph *Glyph, TScursive_flags CursiveFlags)
	{
		Glyph->MarkOrdering = (uint8_t)CursiveFlags;
	}

	bool TSDoSingleAdjustment(TS_shape_scratchpad *Scratchpad, TS_shape_config *Config, TS_glyph_storage *Storage, TSlookup_list *LookupList, size_t LookupIndex, size_t SubtableIndex, TSunpacked_lookup Lookup, uint16_t *Base, TS_glyph *CurrentGlyph, size_t StartIndex, TSskip_flags RequestedSkipFlags, size_t Depth)
	{
		QOR_PP_TS_INSTRUMENT_FUNCTION_BEGIN;
		enum{SkipUnicodeFlags = QOR_PP_TS_UNICODE_FLAG_DEFAULT_IGNORABLE};
		TSskip_flags RegularSkipFlags = QOR_PP_TS__SKIP_FLAGS_GPOS_REGULAR(RequestedSkipFlags);
		TSskip_flags SequenceSkipFlags = QOR_PP_TS__SKIP_FLAGS_GPOS_SEQUENCE(RequestedSkipFlags);

		bool Result = 0;

		size_t OnePastLastGlyphIndex = StartIndex + 1;
		TS_glyph *OnePastLastGlyph = CurrentGlyph->Next;

		if(TSGlyphIncludedInLookupSubtable(Scratchpad, QOR_PP_TS_SHAPING_TABLE_GPOS, LookupIndex, SubtableIndex, CurrentGlyph))
		{
			while(Lookup.Type == 9)
			{
				TSextension *Extension = (TSextension *)Base;

				Lookup.Type = TSReadU16Unaligned(&Extension->LookupType);
				Base = QOR_PP_TS__POINTER_OFFSET(uint16_t, Extension, TSReadU32Unaligned(&Extension->Offset));
			}

			uint16_t LookupFormat = TSReadU16Unaligned(Base);

			TScover_glyph_result Cover = QOR_PP_TS__ZERO;
			Cover.Valid = TSGlyphPassesLookupFilter(CurrentGlyph, &Lookup);
			TScoverage *Coverage = 0;
			if(Cover.Valid &&
				TSGposLookupBeginsWithCoverage(Lookup.Type, LookupFormat))
			{
				size_t CoverageOffset = TSReadU16Unaligned(&Base[1]);
				Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Base, CoverageOffset);
				Cover = TSCoverGlyph(Coverage, CurrentGlyph->Id);
			}

			if(Cover.Valid)
			{
				size_t OnePastLastGlyphOffset = 0;

				switch(Lookup.Type)
				{
				case 1:
				{
					uint16_t ValueFormat = TSReadU16Unaligned(&Base[2]);

					TSresolved_value_record ValueRecord = QOR_PP_TS__ZERO;

					if(LookupFormat == 1)
					{
						TSsingle_adjustment_1 *Adjust = (TSsingle_adjustment_1 *)Base;

						ValueRecord = TSResolveValueRecord(Scratchpad, Adjust, ValueFormat, QOR_PP_TS__POINTER_AFTER(uint16_t, Adjust));
					}
					else if(LookupFormat == 2)
					{
						TSsingle_adjustment_2 *Adjust = (TSsingle_adjustment_2 *)Base;

						size_t RecordSize = TSPopCount32(ValueFormat);
						uint16_t *Records = QOR_PP_TS__POINTER_AFTER(uint16_t, Adjust);
						uint16_t *Record = Records + RecordSize * Cover.Index;

						ValueRecord = TSResolveValueRecord(Scratchpad, Adjust, ValueFormat, Record);
					}

					TSApplyValueRecord(CurrentGlyph, &ValueRecord);

					CurrentGlyph->Flags |= QOR_PP_TS_GLYPH_FLAG_USED_IN_GPOS;

					Result = 1;
				} break;

				case 2:
				{
					QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(PairPositioning);

					TS_glyph *NextGlyph;
					if(TSNextGlyph(Storage, &Lookup, CurrentGlyph->Next, RegularSkipFlags, SkipUnicodeFlags, &NextGlyph, 0))
					{
						uint16_t NextGlyphId = NextGlyph->Id;

						void *ValueRecordParent = Base;
						uint16_t *Unpacked1Base;
						uint16_t *Unpacked2Base;
						uint16_t ValueFormat1;
						uint16_t ValueFormat2 = 0;
						size_t Size1;
						size_t Size2;

						{
							TSpair_adjustment_1 *Adjust = (TSpair_adjustment_1 *)Base;
							ValueFormat1 = TSReadU16Unaligned(&Adjust->ValueFormat1);
							ValueFormat2 = TSReadU16Unaligned(&Adjust->ValueFormat2);

							Size1 = TSPopCount32(ValueFormat1);
							Size2 = TSPopCount32(ValueFormat2);
						}

						if(LookupFormat == 1)
						{
							TSpair_adjustment_1 *Adjust = (TSpair_adjustment_1 *)Base;

							uint16_t *SetOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Adjust);
							TSpair_set *Set = QOR_PP_TS__POINTER_OFFSET(TSpair_set, Adjust, TSReadU16Unaligned(&SetOffsets[Cover.Index]));

							size_t PairRecordSize = Size1 + Size2 + 1; // + 1 because each pair stores the next glyph ID.
							TSpair_value_record *PairRecords = QOR_PP_TS__POINTER_AFTER(TSpair_value_record, Set);

							size_t PairCount = TSReadU16Unaligned(&Set->Count);

							QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(PairSearch);

							#define QOR_PP_TS__PAIR_SEARCH(PairSize) \
							size_t PairSizeTimesPairIndex = 0; \
							while(PairCount > 1) \
							{ \
								size_t HalfCount = PairCount / 2; \
								PairSizeTimesPairIndex = (TSReadU16Unaligned(&PairRecords[PairSizeTimesPairIndex + HalfCount*PairSize - PairSize].SecondGlyph) < NextGlyphId) ? (PairSizeTimesPairIndex + HalfCount*PairSize) : PairSizeTimesPairIndex; \
								PairCount -= HalfCount; \
							} \
							TSpair_value_record *PairRecord = PairRecords + PairSizeTimesPairIndex; \
							if(TSReadU16Unaligned(&PairRecord->SecondGlyph) == NextGlyphId) \
							{ \
								uint16_t *Records = QOR_PP_TS__POINTER_AFTER(uint16_t, PairRecord); \
								Unpacked1Base = Records; \
								Unpacked2Base = Records + Size1; \
								ValueRecordParent = Set; \
								QOR_PP_TS_INSTRUMENT_BLOCK_END(PairSearch); \
								goto ApplyPairPositioning; \
							}

							if(PairRecordSize == 2)
							{
								QOR_PP_TS__PAIR_SEARCH(2);
							}
							else if(PairRecordSize == 3)
							{
								QOR_PP_TS__PAIR_SEARCH(3);
							}
							else
							{
								TSpair_value_record *PairRecord = PairRecords;

								while(PairCount > 1)
								{
									size_t HalfCount = PairCount / 2;

									TSpair_value_record *OnePastProbe = PairRecord + HalfCount * PairRecordSize;
									TSpair_value_record *Probe = OnePastProbe - PairRecordSize;

									if(TSReadU16Unaligned(&Probe->SecondGlyph) < NextGlyphId)
									{
										PairRecord = OnePastProbe;
									}

									PairCount -= HalfCount;
								}

								if(TSReadU16Unaligned(&PairRecord->SecondGlyph) == NextGlyphId)
								{
									uint16_t *Records = QOR_PP_TS__POINTER_AFTER(uint16_t, PairRecord);

									Unpacked1Base = Records;
									Unpacked2Base = Records + Size1;
									ValueRecordParent = Set;
									QOR_PP_TS_INSTRUMENT_BLOCK_END(PairSearch);

									goto ApplyPairPositioning;
								}
							}

							#undef QOR_PP_TS__PAIR_SEARCH
							QOR_PP_TS_INSTRUMENT_BLOCK_END(PairSearch);
						}
						else if(LookupFormat == 2)
						{
							QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(PairClasses);

							TSpair_adjustment_2 *Adjust = (TSpair_adjustment_2 *)Base;
							uint16_t *ClassDef1 = QOR_PP_TS__POINTER_OFFSET(uint16_t, Adjust, TSReadU16Unaligned(&Adjust->ClassDefinition1Offset));
							uint16_t *ClassDef2 = QOR_PP_TS__POINTER_OFFSET(uint16_t, Adjust, TSReadU16Unaligned(&Adjust->ClassDefinition2Offset));

							size_t PairRecordSize = Size1 + Size2;
							uint16_t *PairRecords = QOR_PP_TS__POINTER_AFTER(uint16_t, Adjust);

							// From the Microsoft docs:
							//   PairPosFormat2 requires that each glyph in all pairs be assigned to a class, which is
							//   identified by an integer called a class value.
							// This _seems_ like it would mean that, if either glyph is not specified in its respective
							// class definition table, then we should skip the lookup.
							// However, this seems wrong in practice. Undefined classes seem to just default to 0, and then
							// the bounds check takes care of deciding whether the lookup is okay to apply or not.
							// @Speed: Interleave these lookups.
							TSglyph_class_from_table_result Class1 = TSGlyphClassFromTable(ClassDef1, CurrentGlyph->Id);
							TSglyph_class_from_table_result Class2 = TSGlyphClassFromTable(ClassDef2, NextGlyphId);

							size_t Adjust_Class1Count = TSReadU16Unaligned(&Adjust->Class1Count);
							size_t Adjust_Class2Count = TSReadU16Unaligned(&Adjust->Class2Count);

							if((Class1.Class < Adjust_Class1Count) &&
								(Class2.Class < Adjust_Class2Count))
							{
								uint16_t *PairRecord = PairRecords + Class1.Class * PairRecordSize * Adjust_Class2Count + Class2.Class * PairRecordSize;

								Unpacked1Base = PairRecord;
								Unpacked2Base = PairRecord + Size1;

								QOR_PP_TS_INSTRUMENT_BLOCK_END(PairClasses);
								goto ApplyPairPositioning;
							}

							QOR_PP_TS_INSTRUMENT_BLOCK_END(PairClasses);
						}

						if(0)
						{
							ApplyPairPositioning:;

							QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(ApplyPairPositioning);

							TSresolved_value_record ValueRecord1 = TSResolveValueRecord(Scratchpad, ValueRecordParent, ValueFormat1, Unpacked1Base);
							TSApplyValueRecord(CurrentGlyph, &ValueRecord1);

							CurrentGlyph->Flags |= QOR_PP_TS_GLYPH_FLAG_USED_IN_GPOS;
							NextGlyph->Flags |= QOR_PP_TS_GLYPH_FLAG_USED_IN_GPOS;

							OnePastLastGlyph = CurrentGlyph->Next;

							if(ValueFormat2)
							{
								TSresolved_value_record ValueRecord2 = TSResolveValueRecord(Scratchpad, ValueRecordParent, ValueFormat2, Unpacked2Base);
								TSApplyValueRecord(NextGlyph, &ValueRecord2);
								OnePastLastGlyph = NextGlyph->Next;
							}

							QOR_PP_TS_INSTRUMENT_BLOCK_END(ApplyPairPositioning);

							Result = 1;
						}
					}

					QOR_PP_TS_INSTRUMENT_BLOCK_END(PairPositioning);
				} break;

				// All three types of attachment (cursive, mark-to-base, mark-to-ligature) look backward instead of forward.
				case 3:
				{
					TScursive_attachment *Adjust = (TScursive_attachment *)Base;
					TSentry_exit *EntryExits = QOR_PP_TS__POINTER_AFTER(TSentry_exit, Adjust);

					TS_glyph *Prev;
					if(TSNextGlyph(Storage, &Lookup, CurrentGlyph->Prev, RegularSkipFlags, SkipUnicodeFlags, &Prev, 1))
					{
						// For two cursive glyphs to be aligned, they both need to be defined by the same cursive attachment table.
						TScover_glyph_result PrevCover = TSCoverGlyph(Coverage, Prev->Id);

						if(PrevCover.Valid)
						{
							// Get anchor points for both glyphs.
							TSentry_exit *PrevEntryExit = &EntryExits[PrevCover.Index];
							TSentry_exit *EntryExit = &EntryExits[Cover.Index];

							size_t PrevEntryExit_ExitAnchorOffset = TSReadU16Unaligned(&PrevEntryExit->ExitAnchorOffset);
							size_t EntryExit_EntryAnchorOffset = TSReadU16Unaligned(&EntryExit->EntryAnchorOffset);

							if(PrevEntryExit_ExitAnchorOffset &&
								EntryExit_EntryAnchorOffset)
							{
								TSanchor *PrevExitAnchor = QOR_PP_TS__POINTER_OFFSET(TSanchor, Adjust, PrevEntryExit_ExitAnchorOffset);
								TSanchor *EntryAnchor = QOR_PP_TS__POINTER_OFFSET(TSanchor, Adjust, EntryExit_EntryAnchorOffset);

								int32_t Anchor0X, Anchor0Y;
								TSResolveAnchorXy(Scratchpad, PrevExitAnchor, &Anchor0X, &Anchor0Y);

								int32_t Anchor1X, Anchor1Y;
								TSResolveAnchorXy(Scratchpad, EntryAnchor, &Anchor1X, &Anchor1Y);

								int32_t Advance0X = Prev->AdvanceX;
								int32_t Advance1X = CurrentGlyph->AdvanceX;
								int32_t Offset0X = Prev->OffsetX;
								int32_t Offset0Y = Prev->OffsetY;
								int32_t Offset1X = CurrentGlyph->OffsetX;
								int32_t Offset1Y = CurrentGlyph->OffsetY;

								// Cursive positioning is made up of two parts.
								// The first part is glyph-to-glyph alignment, which depends on the text direction.
								// Here, we are only concerned with making the relative placements of the glyphs correct,
								// insofar as they follow the specified anchor positions.
								//
								// The OpenType spec makes no attempt to describe how the two glyphs should be aligned, mathematically
								// speaking.
								//
								// This is all we get:
								//
								//   "To position glyphs using the CursivePosFormat1 subtable, a text-processing client aligns the exit
								//   anchor point of a glyph with the entry anchor point of the following glyph."
								//
								// In practice, we reproduce harfbuzz's behavior here, which is:
								// - Glyph1.Offset.X is unaffected
								// - Glyph1.Advance.X = Glyph1.Offset.X + Glyph1.Anchor.X, aka. the _actual position of its anchor_
								// - Glyph2.Offset.X = -Glyph2.Anchor.X
								// - Glyph2.Offset.Y = Glyph1.Anchor.Y - Glyph2.Anchor.Y
								// - Glyph2.Advance.X -= Glyph2.Anchor.X
								//
								// (...where "X" here just means "the main direction". In top-to-bottom or bottom-to-top contexts, that
								// would be the Y coordinate, but we do not support those yet.)
								//
								// So, instead of aligning everything with offsets, we use Advance to align _the rest of the string_
								// horizontally with the first glyph, and not just the next glyph.
								//
								// It might seem dumb to modify both Glyph2.Offset _and_ Glyph2.Advance, because, when the glyphs are next
								// to one another, this is equivalent to modifying Glyph1.Advance. However, due to lookup flag nonsense,
								// there may be some glyphs between Glyph1 and Glyph2, and, _apparently_, it is fine to adjust them by the
								// position of Glyph1's anchor point, and it is not fine to adjust them by the position of Glyph2's anchor
								// point.
								//
								// This Advance tweak seems like it would be wrong, because any marks attached to Glyph1 will then have
								// invalid positions. The hope is that this does not matter in practice, because 'mark' is applied after
								// 'curs', and font designers are expected to know that and to know never to apply mark attachments
								// before cursive positioning, I guess.
								if(!TSShaperRtl(Config->Shaper))
								{
									Advance0X = Offset0X + Anchor0X;
									int32_t Dx = -Anchor1X - Offset1X;
									Advance1X += Dx;
									Offset1X += Dx;
								}
								else
								{
									int32_t Dx = -Anchor0X - Offset0X;
									Advance0X += Dx;
									Offset0X += Dx;
									Advance1X = Offset1X + Anchor1X;
								}

								Prev->AdvanceX = Advance0X;
								Prev->OffsetX = Offset0X;
								Prev->Flags |= (QOR_PP_TS_GLYPH_FLAG_CURSIVE | QOR_PP_TS_GLYPH_FLAG_USED_IN_GPOS | QOR_PP_TS_GLYPH_FLAG_NO_BREAK);
								TSSetCursiveFlags(Prev, QOR_PP_TS__CURSIVE_FLAG_START);
								CurrentGlyph->AdvanceX = Advance1X;
								CurrentGlyph->OffsetX = Offset1X;
								CurrentGlyph->Flags |= QOR_PP_TS_GLYPH_FLAG_CURSIVE | QOR_PP_TS_GLYPH_FLAG_USED_IN_GPOS;
								TSSetCursiveFlags(CurrentGlyph, QOR_PP_TS__CURSIVE_FLAG_END);

								for(TS_glyph *CursiveGlyph = Prev->Next;
										CursiveGlyph != CurrentGlyph;
										CursiveGlyph = CursiveGlyph->Next)
								{
									CursiveGlyph->Flags |= QOR_PP_TS_GLYPH_FLAG_NO_BREAK;
									TSSetCursiveFlags(CursiveGlyph, 0);
								}

								// The second part is aligning the newly-formed cursive cluster to the "baseline". It is trickier than you'd expect.
								//
								// When applying cursive attachments, Glyph1 (RIGHT_TO_LEFT=0) or Glyph2 (RIGHT_TO_LEFT=1) is treated as being
								// "on the baseline" and its Y coordinate is used as the reference Y coordinate for the entire cursive glyph
								// cluster that has been formed so far.
								// This means that, anytime we apply a cursive attachment, we have to offset _all_ of the cursive glyphs to the
								// left (RIGHT_TO_LEFT=0) or to the right (RIGHT_TO_LEFT=1) of it.
								// This is obviously O(n^2), and @Speed: it might be worthwhile to record cursive offsets as we go, and only resolve
								// them when we actually need them, i.e. when applying a non-cursive lookup or, at the latest, when we are done with
								// positioning.
								//
								// The glyph being attached is set at a hard relative offset from the reference glyph. Its previous Y coordinate only
								// matters insofar as we need to align every other cursive glyph in its direction.

								int32_t CursiveDy = 0;
								TS_glyph *CursiveGlyph = CurrentGlyph;
								int Backward = 0;
								uint32_t AdjustNearbyGlyphs = (CurrentGlyph->Flags & QOR_PP_TS_GLYPH_FLAG_CURSIVE);

								if(!(Lookup.Flags & QOR_PP_TS__LOOKUP_FLAG_RIGHT_TO_LEFT))
								{
									int32_t NewOffset1Y = Offset0Y + Anchor0Y - Anchor1Y;
									CursiveDy = NewOffset1Y - Offset1Y;
								}
								else
								{
									int32_t NewOffset0Y = Offset1Y + Anchor1Y - Anchor0Y;
									CursiveDy = NewOffset0Y - Offset0Y;
									Backward = 1;
									CursiveGlyph = Prev;
									AdjustNearbyGlyphs = 1;
								}

								CursiveGlyph->OffsetY += CursiveDy;

								if(AdjustNearbyGlyphs)
								{
									TSSetCursiveFlags(CursiveGlyph, 0);
									CursiveGlyph = Backward ? CursiveGlyph->Prev : CursiveGlyph->Next;

									TScursive_flags StopFlag = Backward ? QOR_PP_TS__CURSIVE_FLAG_END : QOR_PP_TS__CURSIVE_FLAG_START;

									while(TSGlyphIsValid(Storage, CursiveGlyph))
									{
										TScursive_flags CursiveFlags = TSGetCursiveFlags(CursiveGlyph);

										if(CursiveFlags & StopFlag)
										{
											break;
										}
										else if(CursiveGlyph->Flags & QOR_PP_TS_GLYPH_FLAG_CURSIVE)
										{
											CursiveGlyph->OffsetY += CursiveDy;
										}
										else if(!(CursiveGlyph->Classes.Class & QOR_PP_TS__GLYPH_CLASS_MARK)) // Ignore marks.
										{
											break;
										}

										CursiveGlyph = Backward ? CursiveGlyph->Prev : CursiveGlyph->Next;
									}
								}

								Result = 1;
							}
						}
					}
				} break;

				case 4:
				case 6:
				{
					TSmark_to_base_attachment *Adjust = (TSmark_to_base_attachment *)Base;

					// We want to know which glyph to attach to, and how far that glyph is from us.
					// To do that, we add up all advances between it and us.
					// There is a slight wrinkle here: most shapers end up zeroing mark advances at the _end_
					// of the shaping process, which would retroactively make a naive advance accumulation wrong.
					// We have to take that into account here, and only accumulate mark advances for shapers that
					// don't do that zeroing at the end (either because they do it at the beginning of GPOS, or
					// because they don't do it at all).
					bool CountMarkAdvances = !TSShaperClearsMarkAdvancesInPostGposFixup(Config->Shaper);
					TScoverage *BaseCoverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Adjust, TSReadU16Unaligned(&Adjust->BaseCoverageOffset));
					size_t MarkClassCount = TSReadU16Unaligned(&Adjust->MarkClassCount);
					int32_t AdvanceSinceBaseX = 0;
					int32_t AdvanceSinceBaseY = 0;
					uint32_t BaseClasses = Lookup.Type == 6 ? (1 << QOR_PP_TS__GLYPH_CLASS_MARK) : (1 | (1 << QOR_PP_TS__GLYPH_CLASS_BASE) | (1 << QOR_PP_TS__GLYPH_CLASS_LIGATURE) | (1 << QOR_PP_TS__GLYPH_CLASS_COMPONENT));
					TS_glyph *BaseGlyph = 0;

					for(TS_glyph *PrevGlyph = CurrentGlyph->Prev;
							TSGlyphIsValid(Storage, PrevGlyph);
							PrevGlyph = PrevGlyph->Prev)
					{
						if(CountMarkAdvances || (PrevGlyph->Classes.Class != QOR_PP_TS__GLYPH_CLASS_MARK))
						{
							AdvanceSinceBaseX += PrevGlyph->AdvanceX;
							AdvanceSinceBaseY += PrevGlyph->AdvanceY;
						}

						if(!TSSkipGlyph(PrevGlyph, &Lookup, RegularSkipFlags, SkipUnicodeFlags))
						{
							if((1 << PrevGlyph->Classes.Class) & BaseClasses)
							{
								// :MultipleSubstSadness
								// There is some sadness when we have to look for bases here...
								// In multiple substitutions, we allow skipping covered glyphs if they are:
								// - Not the first in the multiple substitution
								// - Not preceded by a mark
								//
								// More details on the sadness can be found here:
								//   https://github.com/harfbuzz/harfbuzz/issues/740
								//   https://github.com/harfbuzz/harfbuzz/issues/1020
								//   https://github.com/harfbuzz/harfbuzz/issues/4124
								if((Lookup.Type == 4) &&
									((PrevGlyph->Flags & (QOR_PP_TS_GLYPH_FLAG_FIRST_IN_MULTIPLE_SUBSTITUTION | QOR_PP_TS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION)) == QOR_PP_TS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION) && // Stop if we see the first of a multiple substitution.
									(PrevGlyph->Prev->Classes.Class != QOR_PP_TS__GLYPH_CLASS_MARK)) // Stop if we see any mark.
								{
									// Otherwise, we allow skipping uncovered glyphs.
									bool ValidBase = 0;

									TScover_glyph_result BaseCover = TSCoverGlyph(BaseCoverage, PrevGlyph->Id);
									ValidBase = BaseCover.Valid;

									if(ValidBase)
									{
										BaseGlyph = PrevGlyph;
										break;
									}
								}
								else
								{
									BaseGlyph = PrevGlyph;
									break;
								}
							}
							else if(Lookup.Type == 6)
							{
								// Unskipped non-marks block mark attachments.
								break;
							}
						}
					}

					if(BaseGlyph)
					{
						bool Ok = (Lookup.Type == 4) || // This is a mark-to-base attachment
													((BaseGlyph->LigatureUid == CurrentGlyph->LigatureUid) && (BaseGlyph->LigatureComponentIndexPlusOne == CurrentGlyph->LigatureComponentIndexPlusOne)) || // This is a mark-to-mark attachment, and both marks belong to the same ligature component
													((BaseGlyph->Flags | CurrentGlyph->Flags) & QOR_PP_TS_GLYPH_FLAG_LIGATURE); // This is a mark-to-mark attachment, and either mark was created by a ligature substitution
						if(Ok)
						{
							// @Speed: This is duplicating work in the :MultipleSubstSadness case.
							TScover_glyph_result BaseCover = TSCoverGlyph(BaseCoverage, BaseGlyph->Id);
							size_t BaseIndex = BaseCover.Index;
							bool ValidBase = BaseCover.Valid;

							if(ValidBase)
							{
								TSbase_array *BaseArray = QOR_PP_TS__POINTER_OFFSET(TSbase_array, Adjust, TSReadU16Unaligned(&Adjust->BaseArrayOffset));
								uint16_t *BaseAnchorOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, BaseArray) + BaseIndex * MarkClassCount;
								TSmark_info MarkInfo = TSGetMarkInfo(Adjust, TSReadU16Unaligned(&Adjust->MarkArrayOffset), Cover.Index);

								uint16_t BaseAnchorOffset = TSReadU16Unaligned(&BaseAnchorOffsets[TSReadU16Unaligned(&MarkInfo.Record->Class)]);
								if(BaseAnchorOffset)
								{
									TSanchor *BaseAnchor = QOR_PP_TS__POINTER_OFFSET(TSanchor, BaseArray, BaseAnchorOffset);
									int32_t BaseAnchorX, BaseAnchorY;
									TSResolveAnchorXy(Scratchpad, BaseAnchor, &BaseAnchorX, &BaseAnchorY);

									int32_t MarkAnchorX, MarkAnchorY;
									TSResolveAnchorXy(Scratchpad, MarkInfo.Anchor, &MarkAnchorX, &MarkAnchorY);

									/* From the Microsoft docs:
											When a mark is combined with a given base, the mark placement is adjusted so that the mark anchor is
										aligned with the base anchor for the applicable mark class. Placement of the base glyph and advances of
										both glyphs are not affected.
									*/

									int32_t NewOffsetX = BaseGlyph->OffsetX - AdvanceSinceBaseX + (BaseAnchorX - MarkAnchorX);
									int32_t NewOffsetY = BaseGlyph->OffsetY - AdvanceSinceBaseY + (BaseAnchorY - MarkAnchorY);

									TSAttachGlyph(Storage, BaseGlyph, CurrentGlyph, NewOffsetX, NewOffsetY);

									Result = 1;
								}
							}
						}
					}
				} break;

				case 5:
				{
					TSmark_to_ligature_attachment *Adjust = (TSmark_to_ligature_attachment *)Base;
					int32_t AdvanceSinceBaseX = 0;
					int32_t AdvanceSinceBaseY = 0;
					uint32_t BaseClasses = (1 | (1 << QOR_PP_TS__GLYPH_CLASS_BASE) | (1 << QOR_PP_TS__GLYPH_CLASS_LIGATURE) | (1 << QOR_PP_TS__GLYPH_CLASS_COMPONENT));
					TS_glyph *LigatureGlyph = 0;
					for(TS_glyph *PrevGlyph = CurrentGlyph->Prev;
							TSGlyphIsValid(Storage, PrevGlyph);
							PrevGlyph = PrevGlyph->Prev)
					{
						AdvanceSinceBaseX += PrevGlyph->AdvanceX;
						AdvanceSinceBaseY += PrevGlyph->AdvanceY;

						if(!TSSkipGlyph(PrevGlyph, &Lookup, RegularSkipFlags, SkipUnicodeFlags) && ((1 << PrevGlyph->Classes.Class) & BaseClasses))
						{
							LigatureGlyph = PrevGlyph;

							break;
						}
					}

					if(LigatureGlyph)
					{
						TSligature_array *LigatureArray = QOR_PP_TS__POINTER_OFFSET(TSligature_array, Adjust, TSReadU16Unaligned(&Adjust->LigatureArrayOffset));

						TScover_glyph_result LigatureCover = TSCoverGlyph(QOR_PP_TS__POINTER_OFFSET(TScoverage, Adjust, TSReadU16Unaligned(&Adjust->LigatureCoverageOffset)),
																																			LigatureGlyph->Id);

						size_t LigatureIndex = LigatureCover.Index;
						bool ValidLigature = LigatureCover.Valid;

						if(ValidLigature)
						{
							TSligature_attach *LigatureAttach = TSGetLigatureAttach(LigatureArray, LigatureIndex);
							size_t LigatureAttach_Count = TSReadU16Unaligned(&LigatureAttach->Count);
							TSmark_info MarkInfo = TSGetMarkInfo(Adjust, TSReadU16Unaligned(&Adjust->MarkArrayOffset), Cover.Index);
							size_t LigatureComponentIndexPlusOne = CurrentGlyph->LigatureComponentIndexPlusOne;

							if(CurrentGlyph->LigatureUid != LigatureGlyph->Uid)
							{
								// If the mark is not yet attached to the ligature, attach it now.
								// Apparently, in this case, the mark should be considered part of the _last_ component of the ligature.
								LigatureComponentIndexPlusOne = LigatureAttach_Count;
							}

							if(LigatureComponentIndexPlusOne <= LigatureAttach_Count)
							{
								size_t AnchorIndex = LigatureComponentIndexPlusOne;
								if(AnchorIndex)
								{
									AnchorIndex -= 1;
								}
								else
								{
									AnchorIndex = LigatureAttach_Count - 1;
								}

								TSanchor *LigatureAnchor = TSGetLigatureAttachAnchor(Adjust, LigatureAttach, TSReadU16Unaligned(&MarkInfo.Record->Class), AnchorIndex);
								int32_t LigatureAnchorX, LigatureAnchorY;
								TSResolveAnchorXy(Scratchpad, LigatureAnchor, &LigatureAnchorX, &LigatureAnchorY);

								int32_t MarkAnchorX, MarkAnchorY;
								TSResolveAnchorXy(Scratchpad, MarkInfo.Anchor, &MarkAnchorX, &MarkAnchorY);

								int32_t NewOffsetX = LigatureGlyph->OffsetX - AdvanceSinceBaseX + (LigatureAnchorX - MarkAnchorX);
								int32_t NewOffsetY = LigatureGlyph->OffsetY - AdvanceSinceBaseY + (LigatureAnchorY - MarkAnchorY);

								TSAttachGlyph(Storage, LigatureGlyph, CurrentGlyph, NewOffsetX, NewOffsetY);

								CurrentGlyph->LigatureComponentIndexPlusOne = (uint16_t)LigatureComponentIndexPlusOne;
								CurrentGlyph->LigatureUid = LigatureGlyph->Uid;
								// I'm not sure why, but Harfbuzz only clears this in mark-to-ligature substitutions, and not in mark-to-base or
								// mark-to-mark.
								CurrentGlyph->AdvanceX = 0;
								CurrentGlyph->AdvanceY = 0;

								for(TS_glyph *MiddleGlyph = LigatureGlyph->Next;
										MiddleGlyph != CurrentGlyph;
										MiddleGlyph = MiddleGlyph->Next)
								{
									MiddleGlyph->Flags |= QOR_PP_TS_GLYPH_FLAG_NO_BREAK;
								}

								Result = 1;
							}
						}
					}
				} break;

				case 7:
				case 8:
				{
					TSsequence_lookup_result SequenceLookup = TSDoSequenceLookup(Storage, &Lookup, Base, Cover, CurrentGlyph, SequenceSkipFlags, SkipUnicodeFlags);
					if(SequenceLookup.Matched)
					{
						// A matched context counts as applied, even if its nested lookups do nothing,
						// so that we do not try the remaining subtables of this lookup.
						Result = 1;

						if(Depth < QOR_PP_TS_MAX_GPOS_LOOKUP_DEPTH)
						{
							TSgdef *Gdef = TSBlobTableDataType(Config->Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_GDEF, TSgdef);

							QOR_PP_TS__FOR(RecordIndex, 0, SequenceLookup.RecordCount)
							{
								TSsequence_lookup_record *Record = &SequenceLookup.Records[RecordIndex];
								size_t Record_LookupListIndex = TSReadU16Unaligned(&Record->LookupListIndex);
								size_t Record_SequenceIndex = TSReadU16Unaligned(&Record->SequenceIndex);
								TSlookup *PackedRecordLookup = TSGetLookup(LookupList, Record_LookupListIndex);

								if(PackedRecordLookup)
								{
									TSunpacked_lookup RecordLookup = TSUnpackLookup(Gdef, PackedRecordLookup);

									TS_glyph *NestedCurrentGlyph = CurrentGlyph;
									size_t NestedCurrentGlyphIndex = 0;
									{ // Figure out where in the input sequence we need to apply the lookup.
										size_t SequenceIndex = 0;
										for(TS_glyph *Glyph = CurrentGlyph;
												TSGlyphIsValid(Storage, Glyph);
												Glyph = Glyph->Next)
										{
											if(!TSSkipGlyph(Glyph, &Lookup, SequenceSkipFlags, SkipUnicodeFlags))
											{
												if(SequenceIndex == Record_SequenceIndex)
												{
													NestedCurrentGlyph = Glyph;

													break;
												}

												SequenceIndex += 1;
											}

											NestedCurrentGlyphIndex += 1;
										}
									}

									QOR_PP_TS__FOR(NestedSubtableIndex, 0, RecordLookup.SubtableCount)
									{
										uint16_t *NestedBase = QOR_PP_TS__POINTER_OFFSET(uint16_t, PackedRecordLookup, TSReadU16Unaligned(&RecordLookup.SubtableOffsets[NestedSubtableIndex]));

										// Like any lookup, the nested lookup stops at the first subtable that applies.
										if(TSDoSingleAdjustment(Scratchpad, Config, Storage, LookupList,
																								Record_LookupListIndex, NestedSubtableIndex, RecordLookup, NestedBase,
																								NestedCurrentGlyph, StartIndex + NestedCurrentGlyphIndex, RequestedSkipFlags, Depth + 1))
										{
											break;
										}
									}
								}
							}
						}

						OnePastLastGlyphIndex = StartIndex + SequenceLookup.InputSequenceCountIncludingSkippedGlyphs;
						OnePastLastGlyph = SequenceLookup.OnePastLastGlyphMatched;
					}
				} break;
				}

				TSSetLookupOnePastLastGlyph(Scratchpad, OnePastLastGlyphIndex + OnePastLastGlyphOffset, OnePastLastGlyph);
			}
		}

		QOR_PP_TS_INSTRUMENT_FUNCTION_END;
		return Result;
	}

}}//qor::textshaping