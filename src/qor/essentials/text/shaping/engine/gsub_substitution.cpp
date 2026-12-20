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

// doc: docs/src/qor/essentials/text/shaping/engine/gsub_substitution.md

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
#include "../engine/glyph_storage.h"
#include "../engine/bucketed_glyphs.h"
#include "../engine/glyph_storage_ops.h"
#include "../engine/sequence_lookup.h"
#include "../engine/gpos_adjust.h"
#include "../engine/gsub_substitution.h"

namespace qor{ namespace textshaping{

	void TSBeginLookupApplication(TS_shape_scratchpad *Scratchpad, TS_glyph *Glyph)
	{
		Scratchpad->LookupOnePastLastGlyph = Glyph->Next;
		Scratchpad->LookupOnePastLastGlyphIndex = 0;
	}

	TS_glyph *TSEndLookupApplication(TS_shape_scratchpad *Scratchpad)
	{
		TS_glyph *Result = Scratchpad->LookupOnePastLastGlyph;
		return Result;
	}

	size_t TSCurrentBakedFeatureStageIndex(TS_shape_scratchpad *Scratchpad)
	{
		size_t Result = Scratchpad->FeatureStagesRead - 1;
		return Result;
	}

	uint16_t TSNextGlyphUid(TS_shape_scratchpad *Scratchpad)
	{
		uint16_t Result = (uint16_t)++Scratchpad->NextGlyphUid;
		return Result;
	}

	TSsubstitution_result_flags TSDoSubstitution(TS_shape_scratchpad *Scratchpad, TS_shape_config *Config, TS_glyph_storage *Storage, TSlookup_list *LookupList, size_t SequentialLookupIndex, uint16_t FeatureValue, TSgsub_frame *Frames, size_t *FrameCount_, int CheckOnly, TSskip_flags RequestedSkipFlags, uint32_t GeneratedGlyphFlags)
	{
		TSsubstitution_result_flags Result = 0;
		TS_font *Font = Config->Font;
		enum {SkipUnicodeFlags = QOR_PP_TS_UNICODE_FLAG_DEFAULT_IGNORABLE};
		TSskip_flags RegularSkipFlags = QOR_PP_TS__SKIP_FLAGS_GSUB_REGULAR(RequestedSkipFlags);
		TSskip_flags SequenceSkipFlags = QOR_PP_TS__SKIP_FLAGS_GSUB_SEQUENCE(RequestedSkipFlags);
		GeneratedGlyphFlags |= QOR_PP_TS_GLYPH_FLAG_GENERATED_BY_GSUB;

		size_t FrameCount = *FrameCount_;
		TSgsub_frame *Frame = &Frames[FrameCount - 1];

		TSlookup *PackedLookup = TSGetLookup(LookupList, Frame->LookupIndex);
		if(PackedLookup)
		{
			TSunpacked_lookup Lookup = TSUnpackLookup(TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_GDEF, TSgdef), PackedLookup);
			uint16_t BaseLookupType = Lookup.Type;

			TS_glyph *CurrentGlyph = Frame->InputGlyph;

			while(Frame->SubtableIndex < Lookup.SubtableCount)
			{
				uint16_t *Subtable = QOR_PP_TS__POINTER_OFFSET(uint16_t, PackedLookup, TSReadU16Unaligned(&Lookup.SubtableOffsets[Frame->SubtableIndex]));
				// In a type-7 lookup, each subtable can specify a different lookup type.
				// We still want to pass TSunpacked_lookup around as a useful bag of arguments, though.
				// So, we restore the original lookup's type here before resolving each subtable.
				Lookup.Type = BaseLookupType;

				while(Lookup.Type == 7)
				{
					TSextension *Extension = (TSextension *)Subtable;
					Lookup.Type = TSReadU16Unaligned(&Extension->LookupType);
					Subtable = QOR_PP_TS__POINTER_OFFSET(uint16_t, Extension, TSReadU32Unaligned(&Extension->Offset));
				}

				if(TSGlyphIncludedInLookupSubtable(Scratchpad, QOR_PP_TS_SHAPING_TABLE_GSUB, Frame->LookupIndex, Frame->SubtableIndex, CurrentGlyph))
				{
					TScover_glyph_result Cover = QOR_PP_TS__ZERO;
					Cover.Valid = TSGlyphPassesLookupFilter(CurrentGlyph, &Lookup);
					if(Cover.Valid &&
						TSGsubLookupBeginsWithCoverage(Lookup.Type, TSReadU16Unaligned(&Subtable[0])))
					{
						TScoverage *Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subtable, TSReadU16Unaligned(&Subtable[1]));
						Cover = TSCoverGlyph(Coverage, CurrentGlyph->Id);
					}

					if(Cover.Valid)
					{
						size_t OnePastLastGlyphOffset = 1;
						TS_glyph *OnePastLastGlyph = CurrentGlyph->Next;

						if((Lookup.Type == 5) || (Lookup.Type == 6))
						{
							TSsequence_lookup_result SequenceLookup = TSDoSequenceLookup(Storage, &Lookup, Subtable, Cover, CurrentGlyph, SequenceSkipFlags, SkipUnicodeFlags);

							if(SequenceLookup.Matched)
							{
								Frame->Records = SequenceLookup.Records;
								Frame->RecordCount = (uint16_t)SequenceLookup.RecordCount;
								Frame->RecordIndex = 0;

								Frame->SubtableIndex = 0xFFFE;

								OnePastLastGlyphOffset = SequenceLookup.InputSequenceCountIncludingSkippedGlyphs;
								OnePastLastGlyph = SequenceLookup.OnePastLastGlyphMatched;
							}
						}
						else
						{
							// Do single substitution.

							switch(Lookup.Type)
							{
							case 1:
							{
								Result |= QOR_PP_TS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION;

								if(!CheckOnly)
								{
									TSsingle_substitution *Subst = (TSsingle_substitution *)Subtable;

									uint16_t NewId = 0;
									uint16_t Subst_Format = TSReadU16Unaligned(&Subst->Format);

									if(Subst_Format == 1)
									{
										// From the Microsoft docs:
										// "Addition of deltaGlyphID is modulo 65536."
										NewId = (CurrentGlyph->Id + (uint32_t)TSReadS16Unaligned(&Subst->DeltaOrCount.DeltaGlyphId)) & 0xFFFF;
									}
									else if(Subst_Format == 2)
									{
										uint16_t *SubstituteGlyphIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
										NewId = TSReadU16Unaligned(&SubstituteGlyphIds[Cover.Index]);
									}

									TSGsubMutate(Scratchpad, Font, CurrentGlyph, SequentialLookupIndex, NewId, GeneratedGlyphFlags);
								}
							} break;

							case 2:
							{
								TSmultiple_substitution *Subst = (TSmultiple_substitution *)Subtable;
								TSsequence *Sequence = TSGetSequence(Subst, Cover.Index);
								size_t Sequence_GlyphCount = TSReadU16Unaligned(&Sequence->GlyphCount);
								Result |= QOR_PP_TS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION;

								if(!CheckOnly)
								{
									uint16_t *SubstGlyphIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Sequence);
									size_t GrowCount = Sequence_GlyphCount - 1;

									if(Sequence_GlyphCount)
									{
										TS_glyph OriginalGlyph = *CurrentGlyph;
										TS_glyph *LastInsert = CurrentGlyph;

										size_t RunningSortKey = CurrentGlyph->SortKey;
										size_t SortKeyInterval = CurrentGlyph->SortKeyInterval / Sequence_GlyphCount;
										QOR_PP_TS__FOR(SubstGlyphIndex, 0, Sequence_GlyphCount)
										{
											uint32_t NewGlyphFlags = GeneratedGlyphFlags | QOR_PP_TS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION;
											uint16_t NewGlyphId = TSReadU16Unaligned(&SubstGlyphIds[SubstGlyphIndex]);

											TS_glyph *NewGlyph = CurrentGlyph;
											if(SubstGlyphIndex)
											{
												NewGlyph = TSInsertGlyphAfter(Storage, LastInsert, &OriginalGlyph);

												if(!NewGlyph)
												{
													Scratchpad->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
													return Result;
												}

												NewGlyph->Uid = TSNextGlyphUid(Scratchpad);
											}
											else
											{
												NewGlyphFlags |= QOR_PP_TS_GLYPH_FLAG_FIRST_IN_MULTIPLE_SUBSTITUTION;
											}

											NewGlyph->SortKey = (uint32_t)RunningSortKey;
											NewGlyph->SortKeyInterval = (uint32_t)SortKeyInterval;

											TSGsubMutate(Scratchpad, Font, NewGlyph, SequentialLookupIndex, NewGlyphId, GeneratedGlyphFlags | NewGlyphFlags);

											LastInsert = NewGlyph;
											RunningSortKey += SortKeyInterval;
										}

										OnePastLastGlyph = LastInsert->Next;
										Scratchpad->ApproximateOutputGlyphCount += (uint32_t)GrowCount;
									}
									else
									{
										TSFreeGlyph(Scratchpad, Storage, CurrentGlyph);
									}

									OnePastLastGlyphOffset = 1 + GrowCount;

									// Shift other frames' input cursors.
									QOR_PP_TS__FOR(FrameIndex, 0, FrameCount - 1)
									{
										TSgsub_frame *OtherFrame = &Frames[FrameIndex];

										if(OtherFrame->StartIndex > Frame->StartIndex)
										{
											OtherFrame->StartIndex = (uint16_t)(OtherFrame->StartIndex + GrowCount);
										}
									}
								}
								else if(Sequence_GlyphCount > 1)
								{
									Result |= QOR_PP_TS__SUBSTITUTION_RESULT_FLAG_TRIED_TO_INSERT_WHILE_CHECK_ONLY;
								}
							} break;

							case 3:
							{
								Result |= QOR_PP_TS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION;

								if(!CheckOnly)
								{
									TSalternate_substitution *Subst = (TSalternate_substitution *)Subtable;
									TSalternate_set *Set = TSGetAlternateSet(Subst, Cover.Index);
									uint16_t *AltGlyphIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Set);

									size_t AlternateIndex = FeatureValue - 1;
									if(AlternateIndex >= TSReadU16Unaligned(&Set->GlyphCount))
									{
										AlternateIndex = 0;
									}

									uint16_t NewId = TSReadU16Unaligned(&AltGlyphIds[AlternateIndex]);
									TSGsubMutate(Scratchpad, Font, CurrentGlyph, SequentialLookupIndex, NewId, GeneratedGlyphFlags);
								}
							} break;

							case 4:
							{
								QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(GSUB_Ligature);

								TSligature_substitution *Subst = (TSligature_substitution *)Subtable;
								TSligature_set *Set = TSGetLigatureSet(Subst, Cover.Index);
								size_t Set_Count = TSReadU16Unaligned(&Set->Count);

								QOR_PP_TS__FOR(LigatureIndex, 0, Set_Count)
								{
									TSligature *Ligature = TSGetLigature(Set, LigatureIndex);
									uint16_t *ComponentIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Ligature);
									size_t ComponentCount = TSReadU16Unaligned(&Ligature->ComponentCount);

									size_t MatchingGlyphCount = 1;

									{
										TS_glyph *LigatureGlyphCursor = CurrentGlyph->Next;
										while(TSGlyphIsValid(Storage, LigatureGlyphCursor) &&
													(MatchingGlyphCount < ComponentCount))
										{
											// A ligature may contain an explicit ZWJ, which SkipGlyph() would probably skip.
											// The expected behavior in that case is to assume the font designer knows what they are doing
											// and match the ZWJ.
											if(LigatureGlyphCursor->Id == TSReadU16Unaligned(&ComponentIds[MatchingGlyphCount - 1]))
											{
												MatchingGlyphCount += 1;
											}
											else if(!TSSkipGlyph(LigatureGlyphCursor, &Lookup, RegularSkipFlags, SkipUnicodeFlags))
											{
												break;
											}

											LigatureGlyphCursor = LigatureGlyphCursor->Next;
										}
									}

									if(MatchingGlyphCount == ComponentCount)
									{
										Result |= QOR_PP_TS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION;

										if(!CheckOnly)
										{
											uint32_t LigatureUid = TSNextGlyphUid(Scratchpad);

											{ // For glyphs that aren't part of the ligature, store which component it is attached to.
												// For glyphs that _are_, eat them.
												size_t LigatureGlyphCount = 1;
												size_t GrowCount = 0;

												// Consider this example:
												// ABCD -> DB (A and C form a ligature)
												// DB -> DEB (E is inserted in whatever way)
												// DEB -> FB (D and E form a ligature)
												// In that case, 'B' was supposed to be attached to D, but D does not exist anymore.
												// To handle this case, we go through the ligature, counting the total flattened components
												// and the ligature info of the last glyph that is part of the ligature.
												// Then, all trailing marks get are re-attached to the new ligature, and their component indices
												// are adjusted to take into account the new (flattened) component count.
												// (I say 'flattened' here because a previous ligature glyph counts as multiple components.)
												size_t PreviousLigatureUid = CurrentGlyph->LigatureUid;
												size_t PreviousComponentCount = CurrentGlyph->LigatureComponentCount;
												if(!PreviousComponentCount)
												{
													PreviousComponentCount = 1;
												}
												size_t RunningComponentCount = PreviousComponentCount;

												TS_glyph *LigatureGlyphCursor = CurrentGlyph->Next;
												while(TSGlyphIsValid(Storage, LigatureGlyphCursor) && (LigatureGlyphCount < ComponentCount))
												{
													TS_glyph *Next = LigatureGlyphCursor->Next;

													if(LigatureGlyphCursor->Id == TSReadU16Unaligned(&ComponentIds[LigatureGlyphCount - 1]))
													{
														PreviousLigatureUid = LigatureGlyphCursor->LigatureUid;
														PreviousComponentCount = LigatureGlyphCursor->LigatureComponentCount;
														if(!PreviousComponentCount)
														{
															PreviousComponentCount = 1;
														}
														RunningComponentCount += PreviousComponentCount;

														LigatureGlyphCount += 1;

														// Eat!
														TSFreeGlyph(Scratchpad, Storage, LigatureGlyphCursor);
														GrowCount -= 1;
													}
													else if(TSSkipGlyph(LigatureGlyphCursor, &Lookup, RegularSkipFlags, SkipUnicodeFlags))
													{
														LigatureGlyphCursor->LigatureComponentIndexPlusOne = (uint16_t)LigatureGlyphCount;
														LigatureGlyphCursor->LigatureUid = (uint16_t)LigatureUid;
														LigatureGlyphCursor->LigatureComponentCount = (uint16_t)ComponentCount;
													}
													else
													{
														break;
													}

													LigatureGlyphCursor = Next;
												}

												OnePastLastGlyph = CurrentGlyph->Next;

												// Re-attach trailing marks that were part of a component ligature to the new ligature.
												if(PreviousLigatureUid)
												{
													size_t DeltaComponentCount = RunningComponentCount - PreviousComponentCount;

													while(TSGlyphIsValid(Storage, LigatureGlyphCursor))
													{
														size_t PreviousComponentIndexPlusOne = LigatureGlyphCursor->LigatureComponentIndexPlusOne;

														if((LigatureGlyphCursor->Classes.Class == QOR_PP_TS__GLYPH_CLASS_MARK) &&
															(LigatureGlyphCursor->LigatureUid == PreviousLigatureUid) &&
															PreviousComponentIndexPlusOne)
														{
															if(PreviousComponentIndexPlusOne > PreviousComponentCount)
															{
																PreviousComponentIndexPlusOne = PreviousComponentCount;
															}

															size_t NewComponentIndexPlusOne = PreviousComponentIndexPlusOne + DeltaComponentCount;

															LigatureGlyphCursor->LigatureUid = (uint16_t)LigatureUid;
															LigatureGlyphCursor->LigatureComponentIndexPlusOne = (uint16_t)NewComponentIndexPlusOne;
														}
														else
														{
															break;
														}

														LigatureGlyphCursor = LigatureGlyphCursor->Next;
													}
												}

												// Update frame input cursors.
												QOR_PP_TS__FOR(FrameIndex, 0, FrameCount - 1)
												{
													TSgsub_frame *OtherFrame = &Frames[FrameIndex];

													if(OtherFrame->StartIndex >= Frame->StartIndex)
													{
														OtherFrame->StartIndex += (uint16_t)GrowCount;
													}
												}

												Scratchpad->ApproximateOutputGlyphCount += (uint32_t)GrowCount;
											}

											// Currently, we only take the main glyph's config into account while making the ligature's config.
											// Maybe we should merge all of the components' configs into one instead?
											TSGsubMutate(Scratchpad, Font, CurrentGlyph, SequentialLookupIndex, TSReadU16Unaligned(&Ligature->Glyph), GeneratedGlyphFlags | QOR_PP_TS_GLYPH_FLAG_LIGATURE);
											CurrentGlyph->Uid = (uint16_t)LigatureUid;
											CurrentGlyph->LigatureUid = (uint16_t)LigatureUid;
											CurrentGlyph->LigatureComponentCount = (uint16_t)ComponentCount;

											// Harfbuzz does this, because Uniscribe does this, and so we do the same. Sigh.
											CurrentGlyph->Flags &= ~QOR_PP_TS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION;
										}

										break;
									}
								}

								QOR_PP_TS_INSTRUMENT_BLOCK_END(GSUB_Ligature);
							} break;

							case 8:
							{
								TSreverse_chain_substitution *Subst = (TSreverse_chain_substitution *)Subtable;
								TSunpacked_reverse_chain_substitution Unpacked = TSUnpackReverseChainSubstitution(Subst, 0);

								// :BoundsChecking
								if(Cover.Index < Unpacked.GlyphCount)
								{
									// Should we use regular or sequence skip flags here?
									TSsequence_match BacktrackMatch = TSMatchCoverageSequence(Storage, &Lookup, RegularSkipFlags, SkipUnicodeFlags, Subst, Unpacked.BacktrackCoverageOffsets, Unpacked.BacktrackCount,
																																										CurrentGlyph->Prev, 1);
									TSsequence_match LookaheadMatch = TSMatchCoverageSequence(Storage, &Lookup, RegularSkipFlags, SkipUnicodeFlags, Subst, Unpacked.LookaheadCoverageOffsets, Unpacked.LookaheadCount,
																																										CurrentGlyph->Next, 0);
									if((BacktrackMatch.MatchCount == Unpacked.BacktrackCount) &&
										(LookaheadMatch.MatchCount == Unpacked.LookaheadCount))
									{
										Result |= QOR_PP_TS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION;
										TSGsubMutate(Scratchpad, Font, CurrentGlyph, SequentialLookupIndex, TSReadU16Unaligned(&Unpacked.SubstituteGlyphIds[Cover.Index]), GeneratedGlyphFlags);
									}
								}
							} break;
							}

							if(Result & QOR_PP_TS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION)
							{
								Frame->SubtableIndex = 0xFFFE;

								// From the Microsoft docs:
								// To move to the "next" glyph, the client skips all the glyphs that participated in the lookup operation:
								// glyphs that were substituted/positioned as well as any other glyphs in the matched input sequence.
							}
						}

						TSSetLookupOnePastLastGlyph(Scratchpad, Frame->StartIndex + OnePastLastGlyphOffset, OnePastLastGlyph);
					}
				}

				Frame->SubtableIndex += 1;
			}

			if(Frame->RecordIndex < Frame->RecordCount)
			{
				TSsequence_lookup_record *SequenceRecord = &Frame->Records[Frame->RecordIndex++];

				if(FrameCount < QOR_PP_TS_LOOKUP_STACK_SIZE)
				{
					TSgsub_frame NewFrame = QOR_PP_TS__ZERO;
					NewFrame.LookupIndex = TSReadU16Unaligned(&SequenceRecord->LookupListIndex);
					NewFrame.StartIndex = Frame->StartIndex;
					NewFrame.InputGlyph = Frame->InputGlyph;

					size_t SequenceRecord_SequenceIndex = TSReadU16Unaligned(&SequenceRecord->SequenceIndex);

					if(SequenceRecord_SequenceIndex)
					{
						// @Speed: Re-scan the sequence to find where we are in the _filtered_ sequence.
						size_t SequenceInputIndex = 0;
						for(TS_glyph *FilterGlyph = Frame->InputGlyph->Next;
								TSGlyphIsValid(Storage, FilterGlyph);
								FilterGlyph = FilterGlyph->Next)
						{
							// @Incomplete: SequenceSkipFlags? 0?
							// What do we use here?
							if(!TSSkipGlyph(FilterGlyph, &Lookup, 0, SkipUnicodeFlags))
							{
								SequenceInputIndex += 1;

								if(SequenceInputIndex == SequenceRecord_SequenceIndex)
								{
									NewFrame.InputGlyph = FilterGlyph;

									break;
								}
							}

							NewFrame.StartIndex += 1;
						}
					}

					Frames[FrameCount++] = NewFrame;
				}
			}
		}

		// Only actually pop the frame if we haven't pushed anything else in the meantime.
		if(Frame == &Frames[FrameCount - 1])
		{
			FrameCount -= 1;
		}

		*FrameCount_ = FrameCount;

		return Result;
	}

}}//qor::textshaping