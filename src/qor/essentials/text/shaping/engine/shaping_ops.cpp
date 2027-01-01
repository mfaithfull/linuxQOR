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

// doc: docs/src/qor/essentials/text/shaping/engine/shaping_ops.md

#include "src/configuration/configuration.h"

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../ucd/tables.h"
#include "src/qor/essentials/text/segment/classification.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_access.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../engine/lookup_filter.h"
#include "../font/blob.h"
#include "../engine/script_shaper.h"
#include "../engine/glyph_list.h"
#include "../engine/glyph_storage.h"
#include "../engine/bucketed_glyphs.h"
#include "../engine/glyph_storage_ops.h"
#include "../engine/gpos_adjust.h"
#include "../engine/shaper_support.h"
#include "../engine/gsub_substitution.h"
#include "../engine/driver_support.h"
#include "../engine/shaping_ops.h"

namespace qor{ namespace textshaping{

void TSExecuteOp(TS_shape_scratchpad *Scratchpad, TS_glyph_storage *Storage)
{
	QOR_PP_TS_INSTRUMENT_FUNCTION_BEGIN;
	TS_shape_config *Config = Scratchpad->Config;

	if(Config)
	{
		TS_font *Font = Config->Font;
		TSop_kind OpKind = Scratchpad->OpKind;

		switch(OpKind)
		{
		case QOR_PP_TS__OP_KIND_PRE_NORMALIZE_DOTTED_CIRCLES:
		{
			QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(PRE_NORMALIZE_DOTTED_CIRCLES);

			// Before even trying to normalize anything, there are some _exceptions_ we have to take care of.
			// The USE spec gives us a list of codepoint sequences which necessitate insertion of a dotted circle.
			// These sequences are from IndicShapingInvalidClusters.txt.
			uint64_t Codepoints; Codepoints = 0; // 0xABBBBBCCCCCDDDDD
			QOR_PP_TS__FOR_GLYPH(Storage, Glyph)
			{
				uint32_t NewCodepoint; NewCodepoint = Glyph->Codepoint & 0x1FFFFF;
				Codepoints = (Codepoints << 21) | NewCodepoint;

				// This switch is faster than any table lookup I could come up with in my tests.
				#define QOR_PP_TS_C2(A, B) case (((uint64_t)(A) << 21) | (uint64_t)(B)):
				switch(Codepoints & (((uint64_t)1 << 42) - 1))
				{
				default:
					if((Codepoints & (((uint64_t)1 << 63) - 1)) == (((uint64_t)0x930 << 42) | ((uint64_t)0x94D << 21) | ((uint64_t)0x907)))
					{
					QOR_PP_TS_C2(0x905, 0x93A)
					QOR_PP_TS_C2(0x905, 0x93B)
					QOR_PP_TS_C2(0x905, 0x93E)
					QOR_PP_TS_C2(0x905, 0x945)
					QOR_PP_TS_C2(0x905, 0x946)
					QOR_PP_TS_C2(0x905, 0x949)
					QOR_PP_TS_C2(0x905, 0x94A)
					QOR_PP_TS_C2(0x905, 0x94B)
					QOR_PP_TS_C2(0x905, 0x94C)
					QOR_PP_TS_C2(0x905, 0x94F)
					QOR_PP_TS_C2(0x905, 0x956)
					QOR_PP_TS_C2(0x905, 0x957)
					QOR_PP_TS_C2(0x906, 0x93A)
					QOR_PP_TS_C2(0x906, 0x945)
					QOR_PP_TS_C2(0x906, 0x946)
					QOR_PP_TS_C2(0x906, 0x947)
					QOR_PP_TS_C2(0x906, 0x948)
					QOR_PP_TS_C2(0x909, 0x941)
					QOR_PP_TS_C2(0x90F, 0x945)
					QOR_PP_TS_C2(0x90F, 0x946)
					QOR_PP_TS_C2(0x90F, 0x947)
					QOR_PP_TS_C2(0x985, 0x9BE)
					QOR_PP_TS_C2(0x98B, 0x9C3)
					QOR_PP_TS_C2(0x98C, 0x9E2)
					QOR_PP_TS_C2(0xA05, 0xA3E)
					QOR_PP_TS_C2(0xA05, 0xA48)
					QOR_PP_TS_C2(0xA05, 0xA4C)
					QOR_PP_TS_C2(0xA72, 0xA3F)
					QOR_PP_TS_C2(0xA72, 0xA40)
					QOR_PP_TS_C2(0xA72, 0xA47)
					QOR_PP_TS_C2(0xA73, 0xA41)
					QOR_PP_TS_C2(0xA73, 0xA42)
					QOR_PP_TS_C2(0xA73, 0xA4B)
					QOR_PP_TS_C2(0xA85, 0xABE)
					QOR_PP_TS_C2(0xA85, 0xAC5)
					QOR_PP_TS_C2(0xA85, 0xAC7)
					QOR_PP_TS_C2(0xA85, 0xAC8)
					QOR_PP_TS_C2(0xA85, 0xAC9)
					QOR_PP_TS_C2(0xA85, 0xACB)
					QOR_PP_TS_C2(0xA85, 0xACC)
					QOR_PP_TS_C2(0xAC5, 0xABE)
					QOR_PP_TS_C2(0xB05, 0xB3E)
					QOR_PP_TS_C2(0xB0F, 0xB57)
					QOR_PP_TS_C2(0xB13, 0xB57)
					QOR_PP_TS_C2(0xB85, 0xBC2)
					QOR_PP_TS_C2(0xC12, 0xC4C)
					QOR_PP_TS_C2(0xC12, 0xC55)
					QOR_PP_TS_C2(0xC3F, 0xC55)
					QOR_PP_TS_C2(0xC46, 0xC55)
					QOR_PP_TS_C2(0xC4A, 0xC55)
					QOR_PP_TS_C2(0xC89, 0xCBE)
					QOR_PP_TS_C2(0xC8B, 0xCBE)
					QOR_PP_TS_C2(0xC92, 0xCCC)
					QOR_PP_TS_C2(0xD07, 0xD57)
					QOR_PP_TS_C2(0xD09, 0xD57)
					QOR_PP_TS_C2(0xD0E, 0xD46)
					QOR_PP_TS_C2(0xD12, 0xD3E)
					QOR_PP_TS_C2(0xD12, 0xD57)
					QOR_PP_TS_C2(0xD85, 0xDCF)
					QOR_PP_TS_C2(0xD85, 0xDD0)
					QOR_PP_TS_C2(0xD85, 0xDD1)
					QOR_PP_TS_C2(0xD8B, 0xDDF)
					QOR_PP_TS_C2(0xD8D, 0xDD8)
					QOR_PP_TS_C2(0xD8F, 0xDDF)
					QOR_PP_TS_C2(0xD91, 0xDCA)
					QOR_PP_TS_C2(0xD91, 0xDD9)
					QOR_PP_TS_C2(0xD91, 0xDDA)
					QOR_PP_TS_C2(0xD91, 0xDDC)
					QOR_PP_TS_C2(0xD91, 0xDDD)
					QOR_PP_TS_C2(0xD91, 0xDDE)
					QOR_PP_TS_C2(0xD94, 0xDDF)
					QOR_PP_TS_C2(0x11005, 0x11038)
					QOR_PP_TS_C2(0x1100B, 0x1103E)
					QOR_PP_TS_C2(0x1100F, 0x11042)
					QOR_PP_TS_C2(0x11200, 0x1122C)
					QOR_PP_TS_C2(0x11200, 0x11231)
					QOR_PP_TS_C2(0x11200, 0x11233)
					QOR_PP_TS_C2(0x11206, 0x1122C)
					QOR_PP_TS_C2(0x1122C, 0x11230)
					QOR_PP_TS_C2(0x1122C, 0x11231)
					QOR_PP_TS_C2(0x11240, 0x1122E)
					QOR_PP_TS_C2(0x112B0, 0x112E0)
					QOR_PP_TS_C2(0x112B0, 0x112E5)
					QOR_PP_TS_C2(0x112B0, 0x112E6)
					QOR_PP_TS_C2(0x112B0, 0x112E7)
					QOR_PP_TS_C2(0x112B0, 0x112E8)
					QOR_PP_TS_C2(0x11481, 0x114B0)
					QOR_PP_TS_C2(0x1148B, 0x114BA)
					QOR_PP_TS_C2(0x1148D, 0x114BA)
					QOR_PP_TS_C2(0x114AA, 0x114B5)
					QOR_PP_TS_C2(0x114AA, 0x114B6)
					QOR_PP_TS_C2(0x11600, 0x11639)
					QOR_PP_TS_C2(0x11600, 0x1163A)
					QOR_PP_TS_C2(0x11601, 0x11639)
					QOR_PP_TS_C2(0x11601, 0x1163A)
					QOR_PP_TS_C2(0x11680, 0x116AD)
					QOR_PP_TS_C2(0x11680, 0x116B4)
					QOR_PP_TS_C2(0x11680, 0x116B5)
					QOR_PP_TS_C2(0x11686, 0x116B2)
					{
						TS_glyph *NewGlyph = TSInsertGlyphBefore(Storage, Glyph, &Config->DottedCircle);
						if(!NewGlyph)
						{
							goto OutOfMemory;
						}
						NewGlyph->UserIdOrCodepointIndex = Glyph->UserIdOrCodepointIndex;
					} break;
					}
				}
				#undef QOR_PP_TS_C2
			}

			QOR_PP_TS_INSTRUMENT_BLOCK_END(PRE_NORMALIZE_DOTTED_CIRCLES);
		} break;

		case QOR_PP_TS__OP_KIND_NORMALIZE:
		{
			QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(NORMALIZE);

			QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(Decompose);
			{ // Full NFD decomposition
				TS_glyph *DecompositionGlyphs = (TS_glyph *)Scratchpad->ScratchMemory;
				size_t CodepointsToDecomposeCount = 0;
				size_t InputGlyphCount = 0;

				QOR_PP_TS__FOR_GLYPH(Storage, Glyph)
				{
					InputGlyphCount += 1;

					uint64_t GlyphDecomposition = TSGetUnicodeDecomposition(Glyph->Codepoint);

					if(TSGetDecompositionSize(GlyphDecomposition))
					{
						TS_glyph *PrevAnchor = Glyph->Prev;

						DecompositionGlyphs[0] = *Glyph;
						CodepointsToDecomposeCount = 1;

						TSFreeGlyph(Scratchpad, Storage, Glyph);

						while(CodepointsToDecomposeCount)
						{
							TS_glyph GlyphToDecompose = DecompositionGlyphs[--CodepointsToDecomposeCount];
							uint64_t Decomposition = 0;
							uint32_t DecompositionSize = 0;
							int AnyUnsupported = 0;
							TS_glyph Decomposed[2];

							if(!(GlyphToDecompose.Flags & QOR_PP_TS_GLYPH_FLAG_DO_NOT_DECOMPOSE))
							{
								Decomposition = TSGetUnicodeDecomposition(GlyphToDecompose.Codepoint);
								DecompositionSize = TSGetDecompositionSize(Decomposition);

								// Only do single decompositions if the current glyph is not supported.
								if((DecompositionSize == 2) ||
									 !GlyphToDecompose.Id)
								{
									// Only decompose when the font supports the decomposed form.
									QOR_PP_TS__FOR(DecompositionIndex, 0, DecompositionSize)
									{
										TS_glyph DecompositionGlyph = TS_CodepointToGlyph(Font, (int)TSGetDecompositionCodepoint(Decomposition, DecompositionIndex), GlyphToDecompose.Config, GlyphToDecompose.UserIdOrCodepointIndex);

										AnyUnsupported |= !DecompositionGlyph.Id;
										Decomposed[DecompositionIndex] = DecompositionGlyph;
									}
								}
								else
								{
									AnyUnsupported = 1;
								}
							}

							if(AnyUnsupported | !DecompositionSize)
							{
								TS_glyph *NewGlyph = TSInsertGlyphAfter(Storage, PrevAnchor, &GlyphToDecompose);
								if(!NewGlyph)
								{
									goto OutOfMemory;
								}

								PrevAnchor = NewGlyph;
							}
							else
							{
								QOR_PP_TS_ASSERT((CodepointsToDecomposeCount + DecompositionSize) <= QOR_PP_TS__MAXIMUM_DECOMPOSITION_CODEPOINTS);

								if(Decomposition & QOR_PP_TS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE0)
								{
									Decomposed[0].Flags |= QOR_PP_TS_GLYPH_FLAG_DO_NOT_DECOMPOSE;
								}
								if(Decomposition & QOR_PP_TS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE1)
								{
									Decomposed[1].Flags |= QOR_PP_TS_GLYPH_FLAG_DO_NOT_DECOMPOSE;
								}

								QOR_PP_TS__FOR(DecompositionIndex, 0, DecompositionSize)
								{
									// We reverse the glyphs here because we use a stack.
									DecompositionGlyphs[CodepointsToDecomposeCount++] = Decomposed[DecompositionSize - 1 - DecompositionIndex];
								}
							}
						}

						Glyph = PrevAnchor;
					}
				}

				Scratchpad->ApproximateInputGlyphCount = (uint32_t)InputGlyphCount;
				Scratchpad->ApproximateOutputGlyphCount = (uint32_t)InputGlyphCount;
			}
			QOR_PP_TS_INSTRUMENT_BLOCK_END(Decompose);

			QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(Recompose);
			{ // Selective recomposition.
				// The OpenType shaping documents say that Hebrew Alphabetic Presentation Form compositions aren't canonical,
				// but looking at UnicodeData.txt, it seems like they totally are, so they are handled here.
				TS_glyph *LastBase = 0;
				size_t LastBaseParentCount = 0;
				size_t PreSlashDecimalDigitCount = 0;
				TS_glyph *PreSlashGlyph = 0;
				TS_glyph *DigitGlyph = 0;
				size_t DecimalDigitCount = 0;
				bool InFraction = 0;
				bool FetchedLastBaseParents = 0;
				uint32_t LastBaseParentsLoaded = 0;
				TS_glyph_parent LastBaseParents[QOR_PP_TS_MAXIMUM_RECOMPOSITION_PARENTS];
				uint16_t LastBaseParentIds[QOR_PP_TS_MAXIMUM_RECOMPOSITION_PARENTS];

				uint32_t BeforeFractionSlashGlyphFlags = QOR_PP_TS_GLYPH_FLAG_NUMR | QOR_PP_TS_GLYPH_FLAG_FRAC;
				uint32_t AfterFractionSlashGlyphFlags = QOR_PP_TS_GLYPH_FLAG_DNOM | QOR_PP_TS_GLYPH_FLAG_FRAC;
				if(TSShaperRtl(Config->Shaper))
				{
					// RTL needs to invert NUMR and DNOM.
					uint32_t Swap = BeforeFractionSlashGlyphFlags;
					BeforeFractionSlashGlyphFlags = AfterFractionSlashGlyphFlags;
					AfterFractionSlashGlyphFlags = Swap;
				}

				bool ShouldFlip = (Scratchpad->RunDirection == QOR_PP_TS_DIRECTION_RTL);

				QOR_PP_TS__FOR_GLYPH(Storage, Glyph)
				{
					Glyph->Uid = TSNextGlyphUid(Scratchpad);

					// In RTL, mirror all glyphs when their mirror is covered.
					if(ShouldFlip &&
						 (Glyph->UnicodeFlags & QOR_PP_TS_UNICODE_FLAG_MIRRORED))
					{
						uint32_t MatchingBracketCodepoint = TSGetUnicodeMirrorCodepoint(Glyph->Codepoint);
						TS_glyph MatchingBracket = TS_CodepointToGlyph(Font, (int)MatchingBracketCodepoint, Glyph->Config, 0);
						if(MatchingBracket.Id)
						{
							TSSetGlyphPreserveLinksAndUserId(Glyph, &MatchingBracket);
						}
					}


					if(!Glyph->CombiningClass)
					{
						LastBase = Glyph;
						FetchedLastBaseParents = 0;
					}

					bool Recomposed = 0;

					if(LastBase &&
						 (Glyph->UnicodeFlags & QOR_PP_TS_UNICODE_FLAG_RECOMPOSITION_RHS))
					{
						if(!FetchedLastBaseParents)
						{
							// From the Microsoft docs:
							// USE decomposes split vowel characters belonging to UISC = Vowel_Dependent according to character
							// decomposition mappings defined in UnicodeData.txt
							// Cluster validation, is done based on the decomposed state of a split vowel.
							//
							// (Note: our Matra corresponds to Vowel_Dependent + Pure_Killer.)
							if((Config->Shaper != QOR_PP_TS_SHAPER_USE) ||
								 (LastBase->SyllabicClass != QOR_PP_TS_INDIC_SYLLABIC_CLASS_MATRA))
							{
								TSLoadParents(LastBase, LastBaseParents, &LastBaseParentCount, &LastBaseParentsLoaded);
							}
							else
							{
								LastBaseParentCount = 0;
							}

							FetchedLastBaseParents = 1;
						}

						size_t DoubleRecompositionCount = LastBaseParentCount;

						QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(ParentNSquaredStupidity);
						QOR_PP_TS__FOR(ParentIndex, 0, DoubleRecompositionCount)
						{
							TS_glyph_parent *Parent = &LastBaseParents[ParentIndex];
							uint32_t Codepoint1 = Parent->Codepoint1;

							if(Glyph->Codepoint == Codepoint1)
							{
								uint16_t ParentId = LastBaseParentIds[ParentIndex];

								if(!(LastBaseParentsLoaded & (1u << ParentIndex)))
								{
									ParentId = (uint16_t)TS_CodepointToGlyphId(Font, (int)Parent->Codepoint);
									LastBaseParentIds[ParentIndex] = ParentId;
								}

								if(ParentId)
								{
									// Both match. Reclaim space.
									TS_glyph ParentGlyph = TS_CodepointToGlyph(Font, (int)Parent->Codepoint, 0, 0);
									ParentGlyph.Uid = LastBase->Uid;
									ParentGlyph.UserIdOrCodepointIndex = LastBase->UserIdOrCodepointIndex;
									ParentGlyph.Config = LastBase->Config;

									TS_glyph *Next = Glyph->Next;
									TSFreeGlyph(Scratchpad, Storage, Glyph);
									Glyph = Next;

									Recomposed = 1;
									TSSetGlyphPreserveLinksAndUserId(LastBase, &ParentGlyph);

									// Refresh the parent list for nested recompositions.
									TSLoadParents(LastBase, LastBaseParents, &LastBaseParentCount, &LastBaseParentsLoaded);

									break;
								}
								else
								{
									// This glyph is never good. Forget it.
									LastBaseParents[ParentIndex] = LastBaseParents[LastBaseParentCount - 1];
									LastBaseParentIds[ParentIndex] = LastBaseParentIds[LastBaseParentCount - 1];
									LastBaseParentsLoaded &= ~(1u << ParentIndex);
									LastBaseParentsLoaded |= (LastBaseParentsLoaded & (1u << (LastBaseParentCount - 1))) >> (LastBaseParentCount - 1 - ParentIndex);

									LastBaseParentCount -= 1;
									DoubleRecompositionCount -= 1;
									ParentIndex -= 1;
								}
							}
						}
						QOR_PP_TS_INSTRUMENT_BLOCK_END(ParentNSquaredStupidity);
					}

					// It is safe to look for fractions here, because decimal digits/the fraction slash are not marks or
					// jamos, so they should not get reordered after this pass.
					if(Glyph->UnicodeFlags & QOR_PP_TS_UNICODE_FLAG_DECIMAL_DIGIT)
					{
						if(InFraction)
						{
							// We are in the post-slash part of the fraction.
							Glyph->Flags |= AfterFractionSlashGlyphFlags;
							// Only flag the pre-slash part of the fraction if there is a post-slash part.
							QOR_PP_TS__FOR(DecimalDigitIndex, 0, PreSlashDecimalDigitCount)
							{
								PreSlashGlyph->Flags |= BeforeFractionSlashGlyphFlags;
								PreSlashGlyph = PreSlashGlyph->Next;
							}
							PreSlashDecimalDigitCount = 0;
						}
						if(!DecimalDigitCount)
						{
							DigitGlyph = Glyph;
						}
						DecimalDigitCount += 1;
					}
					else if((Glyph->Codepoint == 0x2044) &&
									(!InFraction || DecimalDigitCount))
					{
						// Fraction slash.
						Glyph->Flags |= QOR_PP_TS_GLYPH_FLAG_FRAC;
						PreSlashDecimalDigitCount = DecimalDigitCount;
						PreSlashGlyph = DigitGlyph;
						InFraction = DecimalDigitCount != 0;
						DecimalDigitCount = 0;
					}
					else
					{
						InFraction = 0;
					}

					if(Recomposed)
					{
						// @Robustness: This doesn't work when LastBase != Glyph->Prev, does it?
						Glyph = Glyph->Prev; // Handle recursive recomposition.
					}
				}
			}
			QOR_PP_TS_INSTRUMENT_BLOCK_END(Recompose);

			QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(MarkReordering);
			{ // Unicode mark reordering.
				for(TS_glyph *Glyph = Storage->GlyphSentinel.Next;
						TSGlyphIsValid(Storage, Glyph);
						)
				{
					uint8_t CombiningClass = Glyph->CombiningClass;

					if(CombiningClass)
					{
						Glyph->MarkOrdering = CombiningClass;

						TS_glyph *SequenceGlyph = Glyph->Next;
						for(;
								TSGlyphIsValid(Storage, SequenceGlyph);
								SequenceGlyph = SequenceGlyph->Next)
						{
							uint8_t SequenceGlyphCombiningClass = SequenceGlyph->CombiningClass;
							if(SequenceGlyphCombiningClass)
							{
								SequenceGlyph->MarkOrdering = SequenceGlyphCombiningClass;
							}
							else
							{
								break;
							}
						}

						TS_glyph *AfterSequence = SequenceGlyph;
						if(TSGlyphIsValid(Storage, AfterSequence))
						{
							AfterSequence = AfterSequence->Next;
						}

						QOR_PP_TS__DLLIST_SORT(Glyph, SequenceGlyph, MarkOrdering);

	#ifdef QOR_PP_TS_SANITY_CHECK
						{
							TS_glyph *Glyph0 = OneBeforeSequence->Next;
							TS_glyph *Glyph1 = Glyph0->Next;
							QOR_PP_TS__FOR(SequenceIndex, 1, MarkSequenceLength)
							{
								QOR_PP_TS_ASSERT(Glyph0->MarkOrdering <= Glyph1->MarkOrdering);

								Glyph0 = Glyph0->Next;
								Glyph1 = Glyph1->Next;
							}
						}
						#endif

						Glyph = AfterSequence;
					}
					else
					{
						Glyph = Glyph->Next;
					}
				}
			}
			QOR_PP_TS_INSTRUMENT_BLOCK_END(MarkReordering);

			if(Config->Script == QOR_PP_TS_SCRIPT_ARABIC)
			{
				enum {QOR_PP_TS_REMAPPED_CCC_33 = 27};

				for(TS_glyph *Glyph = Storage->GlyphSentinel.Next;
						TSGlyphIsValid(Storage, Glyph);
						)
				{
					TS_glyph *Next = Glyph->Next;

					// Find a mark sequence.
					uint8_t CombiningClass = Glyph->CombiningClass;

					if(CombiningClass)
					{
						// Arabic: Reorder sequences of mark glyphs.
						//
						// From the Unicode standard:
						// - Move any shadda characters (ccc=33) to the beginning of S.
						// - If a sequence of ccc=230 characters begins with any MCM characters, move the sequence of such MCM
						// characters
						//   to the beginning of S (before any characters with ccc=33).
						// - If a sequence of ccc=220 characters begins with any MCM characters, move the sequence of such MCM
						// characters
						//   to the beginning of S (before any MCM with ccc=230 or ccc=33).
						//
						// Final ordering: 220 230 shadda other

						TSmcm_sequence_state Mcm220SequenceState = 0;
						TSmcm_sequence_state Mcm230SequenceState = 0;

						TS_glyph *SequenceGlyph = Glyph;
						for(;
								TSGlyphIsValid(Storage, SequenceGlyph);
								SequenceGlyph = SequenceGlyph->Next)
						{
							uint16_t SequenceGlyphCombiningClass = SequenceGlyph->CombiningClass;
							uint16_t SequenceGlyphFlags = SequenceGlyph->UnicodeFlags;

							uint8_t MarkOrdering = 3;

							if(SequenceGlyphCombiningClass == QOR_PP_TS_REMAPPED_CCC_33)
							{
								MarkOrdering = 2;
							}
							else if(SequenceGlyphCombiningClass == 220)
							{
								if(SequenceGlyphFlags & QOR_PP_TS_UNICODE_FLAG_MODIFIER_COMBINING_MARK)
								{
									if(Mcm220SequenceState != QOR_PP_TS__MCM_SEQUENCE_STATE_OUT)
									{
										Mcm220SequenceState = QOR_PP_TS__MCM_SEQUENCE_STATE_IN;
									}
								}
								else
								{
									Mcm220SequenceState = QOR_PP_TS__MCM_SEQUENCE_STATE_OUT;
								}

								if(Mcm220SequenceState == QOR_PP_TS__MCM_SEQUENCE_STATE_IN)
								{
									MarkOrdering = 0;
								}

								Mcm230SequenceState = QOR_PP_TS__MCM_SEQUENCE_STATE_NONE;
							}
							else if(SequenceGlyphCombiningClass == 230)
							{
								if(SequenceGlyphFlags & QOR_PP_TS_UNICODE_FLAG_MODIFIER_COMBINING_MARK)
								{
									if(Mcm230SequenceState != QOR_PP_TS__MCM_SEQUENCE_STATE_OUT)
									{
										Mcm230SequenceState = QOR_PP_TS__MCM_SEQUENCE_STATE_IN;
									}
								}
								else
								{
									Mcm230SequenceState = QOR_PP_TS__MCM_SEQUENCE_STATE_OUT;
								}

								if(Mcm230SequenceState == QOR_PP_TS__MCM_SEQUENCE_STATE_IN)
								{
									MarkOrdering = 1;
								}
							}
							else if(SequenceGlyphCombiningClass)
							{
								Mcm220SequenceState = QOR_PP_TS__MCM_SEQUENCE_STATE_NONE;
								Mcm230SequenceState = QOR_PP_TS__MCM_SEQUENCE_STATE_NONE;
							}
							else
							{
								break;
							}

							SequenceGlyph->MarkOrdering = MarkOrdering;
						}

						QOR_PP_TS__DLLIST_SORT(Glyph, SequenceGlyph, MarkOrdering);

						#ifdef QOR_PP_TS_SANITY_CHECK
						{
							TS_glyph *Glyph0 = OneBeforeGlyph->Next;
							for(TS_glyph *Glyph1 = Glyph0->Next;
									Glyph1 != SequenceGlyph;
									Glyph1 = Glyph1->Next)
							{
								QOR_PP_TS_ASSERT(Glyph0->MarkOrdering <= Glyph1->MarkOrdering);
								Glyph0 = Glyph1;
							}
						}
						#endif

						Next = SequenceGlyph;
					}

					Glyph = Next;
				}
			}
			else if((Config->Script == QOR_PP_TS_SCRIPT_THAI) ||
							(Config->Script == QOR_PP_TS_SCRIPT_LAO))
			{
				// Decompose sara/sala ams.
				TS_glyph *AboveBaseGlyph; AboveBaseGlyph = 0;

				QOR_PP_TS__FOR_GLYPH(Storage, Glyph)
				{
					uint32_t Codepoint = Glyph->Codepoint;

					switch(Codepoint)
					{
					// Sara am/sala am.
					// We match both because storing the sara am codepoint that corresponds to the current script
					// doesn't seem that worthwhile, given that this is already a pretty big switch case.
					// If we choose to use a unicode flag or indic syllabic category to notate above-base marks,
					// then this loops gets a lot tighter and it would probably become the right call to pre-determine
					// the sara am codepoint.
					case 0xE33: case 0xEB3: // Sara am
					{
						if(!AboveBaseGlyph)
						{
							AboveBaseGlyph = Glyph;
						}

						TS_glyph *NewGlyph = TSInsertGlyphBefore(Storage, AboveBaseGlyph, &Config->Nikhahit);
						if(!NewGlyph)
						{
							goto OutOfMemory;
						}

						TS_glyph_config *GlyphConfig = Glyph->Config;

						NewGlyph->UserIdOrCodepointIndex = Glyph->UserIdOrCodepointIndex;
						NewGlyph->Config = GlyphConfig;

						TSSetGlyphPreserveLinksAndUserId(Glyph, &Config->SaraAa);
						Glyph->Config = GlyphConfig;

						AboveBaseGlyph = 0;
					} break;

					case 0xE31: case 0xE34: case 0xE35: case 0xE36: case 0xE37: case 0xE3B:
					case 0xE47: case 0xE48: case 0xE49: case 0xE4A: case 0xE4B: case 0xE4C: case 0xE4D: case 0xE4E:
					case 0xEB1: case 0xEB4: case 0xEB5: case 0xEB6: case 0xEB7: case 0xEBB:
					case 0xEC7: case 0xEC8: case 0xEC9: case 0xECA: case 0xECB: case 0xECC: case 0xECD: case 0xECE:
						if(!AboveBaseGlyph)
						{
							AboveBaseGlyph = Glyph;
						}
						break;

					default:
						AboveBaseGlyph = 0;
						break;
					}
				}
			}

			{ // Apply variation selectors.
				TScmap_14 *Cmap14 = Font->Cmap14;

				if(Cmap14)
				{
					char *Cmap14End = (char *)Cmap14 + TSReadU32Unaligned(&Cmap14->Length);
					TSvariation_selector *Selectors = QOR_PP_TS__POINTER_AFTER(TSvariation_selector, Cmap14);
					size_t SelectorCount = TSReadU32Unaligned(&Cmap14->SelectorCount);

					if(SelectorCount &&
						 ((char *)(Selectors + SelectorCount) <= Cmap14End))
					{
						TS_glyph *Prev = Storage->GlyphSentinel.Next;

						if(TSGlyphIsValid(Storage, Prev))
						{
							for(TS_glyph *Glyph = Prev->Next;
									TSGlyphIsValid(Storage, Glyph);
									)
							{
								TS_glyph *Next = Glyph->Next;
								uint32_t Codepoint1 = Glyph->Codepoint;

								if(((Codepoint1 >= 0xFE00) && (Codepoint1 <= 0xFE0F)) ||
									 ((Codepoint1 >= 0xE0100) && (Codepoint1 <= 0xE01EF)) ||
									 ((Codepoint1 >= 0x180B) && (Codepoint1 <= 0x180D)) ||
									 (Codepoint1 == 0x180F))
								{
									uint32_t Codepoint0 = Prev->Codepoint;
									size_t SelectorsLeft = SelectorCount;
									TSvariation_selector *ThisSelector = Selectors;

									while(SelectorsLeft > 1)
									{
										size_t HalfCount = SelectorsLeft / 2;
										ThisSelector = (TSReadU24BeUnaligned(ThisSelector[HalfCount - 1].Selector) < Codepoint1) ? (ThisSelector + HalfCount) : ThisSelector;
										SelectorsLeft -= HalfCount;
									}

									if(TSReadU24BeUnaligned(ThisSelector->Selector) == Codepoint1)
									{
										size_t NonDefaultUvsOffset = TSReadU32Unaligned(&ThisSelector->NonDefaultUvsOffset);
										size_t DefaultUvsOffset = TSReadU32Unaligned(&ThisSelector->DefaultUvsOffset);

										bool Matched = 0;

										if(NonDefaultUvsOffset)
										{
											TSnon_default_uvs *NonDefaultUvs = QOR_PP_TS__POINTER_OFFSET(TSnon_default_uvs, Cmap14, NonDefaultUvsOffset);
											TSuvs_mapping *Mappings = QOR_PP_TS__POINTER_AFTER(TSuvs_mapping, NonDefaultUvs);

											if((char *)Mappings <= Cmap14End)
											{
												size_t MappingCount = TSReadU32Unaligned(&NonDefaultUvs->MappingCount);

												if(MappingCount &&
													 ((char *)(Mappings + MappingCount) <= Cmap14End))
												{
													while(MappingCount > 1)
													{
														size_t HalfCount = MappingCount / 2;
														Mappings = (TSReadU24BeUnaligned(Mappings[HalfCount - 1].UnicodeValue) < Codepoint0) ? (Mappings + HalfCount) : Mappings;
														MappingCount -= HalfCount;
													}

													if(TSReadU24BeUnaligned(Mappings->UnicodeValue) == Codepoint0)
													{
														// We have a match.
														Prev->Id = TSReadU16Unaligned(&Mappings->GlyphId);

														Matched = 1;
													}
												}
											}
										}

										if(DefaultUvsOffset && !Matched)
										{
											TSdefault_uvs *DefaultUvs = QOR_PP_TS__POINTER_OFFSET(TSdefault_uvs, Cmap14, DefaultUvsOffset);
											TSunicode_range *Ranges = QOR_PP_TS__POINTER_AFTER(TSunicode_range, DefaultUvs);

											if((char *)Ranges <= Cmap14End)
											{
												size_t RangeCount = TSReadU32Unaligned(&DefaultUvs->RangeCount);

												if(RangeCount &&
													 ((char *)(Ranges + RangeCount) <= Cmap14End))
												{
													while(RangeCount > 1)
													{
														size_t HalfCount = RangeCount / 2;
														Ranges = ((TSReadU24BeUnaligned(Ranges[HalfCount - 1].Start) + Ranges[HalfCount - 1].Count) < Codepoint0) ? (Ranges + HalfCount) : Ranges;
														RangeCount -= HalfCount;
													}

													uint32_t Start = TSReadU24BeUnaligned(Ranges->Start);
													if((Codepoint0 >= Start) && (Codepoint0 <= (Start + Ranges->Count)))
													{
														Matched = 1;
													}
												}
											}
										}

										if(Matched)
										{
											TSFreeGlyph(Scratchpad, Storage, Glyph);

											Glyph = 0; // To set Prev to 0.
										}
									}
								}

								Prev = Glyph;
								Glyph = Next;
							}
						}
					}
				}
			}

			QOR_PP_TS_INSTRUMENT_BLOCK_END(NORMALIZE);
		} break;

		case QOR_PP_TS__OP_KIND_NORMALIZE_HANGUL:
		{
			QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(NORMALIZE_HANGUL);

			for(TS_glyph *Glyph = Storage->GlyphSentinel.Next;
					TSGlyphIsValid(Storage, Glyph);
					)
			{
				TS_glyph *Next = Glyph->Next;
				int UserId = Glyph->UserIdOrCodepointIndex;
				TS_glyph_config *GlyphConfig = Glyph->Config;

				size_t L = 0;
				size_t V = 0;
				size_t T = 0;
				size_t LvtGlyphCount = 0;
				TS_glyph LvtGlyphs[4];

				TShangul_syllable_info LInfo = TSHangulSyllableInfo(Glyph->Codepoint);
				if(LInfo.Type >= QOR_PP_TS__HANGUL_SYLLABLE_TYPE_LV)
				{
					size_t SIndex = (Glyph->Codepoint - 0xAC00);

					L = 0x1100 + SIndex / 588;
					V = 0x1161 + (SIndex % 588) / 28;

					size_t TIndex = SIndex % 28;
					if(TIndex)
					{
						T = 0x11A7 + TIndex;
					}
				}
				else if(LInfo.Type == QOR_PP_TS__HANGUL_SYLLABLE_TYPE_L)
				{
					L = Glyph->Codepoint;
				}

				if(L)
				{
					TShangul_syllable_info VInfo = QOR_PP_TS__ZERO;

					if(!V && TSGlyphIsValid(Storage, Next))
					{
						uint32_t VCodepoint = Next->Codepoint;
						TShangul_syllable_info MaybeVInfo = TSHangulSyllableInfo(VCodepoint);

						if(MaybeVInfo.Type == QOR_PP_TS__HANGUL_SYLLABLE_TYPE_V)
						{
							V = VCodepoint;
							VInfo = MaybeVInfo;

							Next = Next->Next;
						}
					}

					if(V)
					{
						TShangul_syllable_info TInfo = QOR_PP_TS__ZERO;

						if(!T && TSGlyphIsValid(Storage, Next))
						{
							uint32_t TCodepoint = Next->Codepoint;

							TShangul_syllable_info MaybeTInfo = TSHangulSyllableInfo(TCodepoint);

							if(MaybeTInfo.Type == QOR_PP_TS__HANGUL_SYLLABLE_TYPE_T)
							{
								T = TCodepoint;
								TInfo = MaybeTInfo;

								Next = Next->Next;
							}
						}

						// Check for any tone marks that we need to swap to the front of the syllable.
						// The OpenType shaping documents say that we need to do this after applying GSUB features, but
						// harfbuzz does it before, so it's probably fine to do it here?
						// It's also basically free to do here, which is nice.
						if(TSGlyphIsValid(Storage, Next))
						{
							uint32_t ToneMarkCodepoint = Next->Codepoint;

							if((ToneMarkCodepoint >= 0x302E) && (ToneMarkCodepoint <= 0x302F))
							{
								LvtGlyphs[LvtGlyphCount++] = TS_CodepointToGlyph(Font, (int)ToneMarkCodepoint, GlyphConfig, UserId);

								Next = Next->Next;
							}
						}

						if(LInfo.Composable & VInfo.Composable & TInfo.Composable)
						{
							// Try LVT.
							size_t LvtCodepoint = 0xAC00 + (L - 0x1100) * 588 + (V - 0x1161) * 28 + (T - 0x11A7);

							TS_glyph LvtGlyph = TS_CodepointToGlyph(Font, (int)LvtCodepoint, GlyphConfig, UserId);
							if(LvtGlyph.Id)
							{
								LvtGlyphs[LvtGlyphCount++] = LvtGlyph;
							}
						}

						if(!LvtGlyphCount)
						{
							TS_glyph LvGlyph = QOR_PP_TS__ZERO;
							if(LInfo.Composable & VInfo.Composable)
							{
								// Try LV.
								size_t LvCodepoint = 0xAC00 + (L - 0x1100) * 588 + (V - 0x1161) * 28;

								LvGlyph = TS_CodepointToGlyph(Font, (int)LvCodepoint, GlyphConfig, UserId);
							}

							if(LvGlyph.Id)
							{
								LvtGlyphs[LvtGlyphCount++] = LvGlyph;
							}
							else
							{
								// Do L-V.
								TS_glyph LGlyph = TS_CodepointToGlyph(Font, (int)L, GlyphConfig, UserId);
								LGlyph.Flags |= QOR_PP_TS_GLYPH_FLAG_LJMO;

								TS_glyph VGlyph = TS_CodepointToGlyph(Font, (int)V, GlyphConfig, UserId);
								VGlyph.Flags |= QOR_PP_TS_GLYPH_FLAG_VJMO;

								LvtGlyphs[LvtGlyphCount++] = LGlyph;
								LvtGlyphs[LvtGlyphCount++] = VGlyph;
							}

							if(T)
							{
								TS_glyph TGlyph = TS_CodepointToGlyph(Font, (int)T, GlyphConfig, UserId);
								TGlyph.Flags |= QOR_PP_TS_GLYPH_FLAG_TJMO;

								LvtGlyphs[LvtGlyphCount++] = TGlyph;
							}
						}
					}
				}

				if(!LvtGlyphCount)
				{
					TS_glyph NewGlyph = TS_CodepointToGlyph(Font, (int)Glyph->Codepoint, GlyphConfig, UserId);

					LvtGlyphs[LvtGlyphCount++] = NewGlyph;
				}

				{ // Insert the LVT glyphs.
					TS_glyph *LastConsumed = Next->Prev;

					// Remove the sub-list from the main list.
					Glyph->Prev->Next = LastConsumed->Next;
					LastConsumed->Next->Prev = Glyph->Prev;

					// Send it to the free list.
					Glyph->Prev = (TS_glyph *)&Storage->FreeGlyphSentinel;
					LastConsumed->Next = Storage->FreeGlyphSentinel.Next;
					Glyph->Prev->Next = Glyph;
					LastConsumed->Next->Prev = LastConsumed;

					for(size_t LvtGlyphIndex = 0;
							LvtGlyphIndex < LvtGlyphCount;
							++LvtGlyphIndex)
					{
						TS_glyph *LvtGlyph = &LvtGlyphs[LvtGlyphIndex];
						TS_glyph *NewGlyph = TSInsertGlyphBefore(Storage, Next, LvtGlyph);

						if(!NewGlyph)
						{
							goto OutOfMemory;
						}
					}
				}

				Glyph = Next;
			}

			QOR_PP_TS_INSTRUMENT_BLOCK_END(NORMALIZE_HANGUL);
		}
		break;

		case QOR_PP_TS__OP_KIND_BEGIN_GSUB:
		{
			enum{SortKeyInterval = 0x10000};
			size_t RunningSortKey = SortKeyInterval;

			QOR_PP_TS__FOR_GLYPH(Storage, Glyph)
			{
				Glyph->SortKey = (uint32_t)RunningSortKey;
				Glyph->SortKeyInterval = SortKeyInterval;

				TSBucketGlyph(Scratchpad, Glyph, 0, 0);

				RunningSortKey += SortKeyInterval;
			}
		} break;

		case QOR_PP_TS__OP_KIND_GSUB_FEATURES:
		{
			QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(GSUB_FEATURES);

			// @Duplication
			TSgsub_gpos *FontGsub = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_GSUB, TSgsub_gpos);
			TSlookup_list *LookupList = TSGetLookupList(FontGsub);

			TSgsub_frame *Frames = (TSgsub_frame *)Scratchpad->ScratchMemory;

			uint32_t FilterMask = (Config->Shaper == QOR_PP_TS_SHAPER_USE) ? QOR_PP_TS__USE_GLYPH_FEATURE_MASK : QOR_PP_TS__GLYPH_FEATURE_MASK;

			size_t FeatureStageIndex = TSCurrentBakedFeatureStageIndex(Scratchpad);
			size_t FirstSequentialLookupIndex = TSshape_config_FeatureStageFirstLookupIndices(Config)[FeatureStageIndex];
			size_t OnePastLastSequentialLookupIndex = TSshape_config_FeatureStageFirstLookupIndices(Config)[FeatureStageIndex + 1];
			QOR_PP_TS__FOR(SequentialLookupIndex, FirstSequentialLookupIndex, OnePastLastSequentialLookupIndex)
			{
				TSsequential_lookup *SequentialLookup = &TSshape_config_SequentialLookups(Config)[SequentialLookupIndex];
				size_t LookupIndex = SequentialLookup->LookupIndex;
				uint32_t SkipFlags = SequentialLookup->SkipFlags;
				uint32_t GlyphFilter = SequentialLookup->GlyphFilter;

				TSbucketed_glyph_block_header *Sentinel = &Scratchpad->LookupGlyphBuckets[SequentialLookupIndex];

				if(Sentinel->Next != Sentinel)
				{
					uint16_t PackedLookup_Type = 0;
					{
						TSlookup *PackedLookup = TSGetLookup(LookupList, LookupIndex);

						if(PackedLookup)
						{
							PackedLookup_Type = TSReadU16Unaligned(&PackedLookup->Type);
						}
					}
					bool LookupTypeIs8 = (PackedLookup_Type == 8);

					QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(GsubSortBucket);

					if(PackedLookup_Type >= 4)
					{
						TSSortGlyphBucket(Scratchpad, SequentialLookupIndex);
					}

					QOR_PP_TS_INSTRUMENT_BLOCK_END(GsubSortBucket);

					for(TSbucketed_glyph_block_header *BlockHeader = (LookupTypeIs8) ? Sentinel->Prev : Sentinel->Next;
							BlockHeader != Sentinel;
							BlockHeader = (LookupTypeIs8) ? BlockHeader->Prev : BlockHeader->Next)
					{
						TSbucketed_glyph_block *Block = (TSbucketed_glyph_block *)BlockHeader;
						size_t BlockGlyphCount = Block->Count;

						QOR_PP_TS__FOR(GlyphIndex_, 0, BlockGlyphCount)
						{
							size_t GlyphIndex = (LookupTypeIs8) ? (BlockGlyphCount - 1 - GlyphIndex_) : GlyphIndex_;
							TSbucketed_glyph *Bucketed = &Block->Glyphs[GlyphIndex];

							if(TSBucketedGlyphIsValid(Bucketed))
							{
								TS_glyph *Glyph = Bucketed->Glyph;
								uint16_t FeatureValue = Bucketed->FeatureValue;
								uint32_t GlyphFlags = Glyph->Flags;
								TS_glyph *Prev = Glyph->Prev;

								if(Glyph->Config)
								{
									GlyphFlags |= Glyph->Config->EnabledFilterFlags;
									GlyphFlags &= ~Glyph->Config->DisabledFilterFlags;
								}

								TSBeginLookupApplication(Scratchpad, Glyph);
								uint32_t EffectiveGlyphFilter = GlyphFilter & FilterMask;

								if((GlyphFlags & EffectiveGlyphFilter) == EffectiveGlyphFilter)
								{
									TSgsub_frame FirstFrame = QOR_PP_TS__ZERO;
									FirstFrame.LookupIndex = (uint16_t)LookupIndex;
									FirstFrame.InputGlyph = Glyph;

									Frames[0] = FirstFrame;
									size_t FrameCount = 1;

									while(FrameCount)
									{
										// These flags are used by USE.
										uint32_t GeneratedGlyphFlags = GlyphFilter & (QOR_PP_TS_GLYPH_FLAG_RPHF | QOR_PP_TS_GLYPH_FLAG_PREF);
										TSDoSubstitution(Scratchpad, Config, Storage, LookupList, SequentialLookupIndex, FeatureValue, Frames, &FrameCount, 0, SkipFlags, GeneratedGlyphFlags);

										if((Scratchpad->ApproximateOutputGlyphCount / Scratchpad->ApproximateInputGlyphCount) >= QOR_PP_TS_MAX_OUTPUT_GLYPHS_PER_INPUT_GLYPH)
										{
											Scratchpad->Error = QOR_PP_TS_SHAPE_ERROR_GENERATED_TOO_MANY_GLYPHS;
											return;
										}
									}
								}

								TS_glyph *OnePastLast = TSEndLookupApplication(Scratchpad);

								QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(GsubRebucketTouchedGlyphs);

								for(TS_glyph *MatchedGlyph = Prev->Next;
										MatchedGlyph != OnePastLast;
										MatchedGlyph = MatchedGlyph->Next)
								{
									// Queue for the next bucket.
									if(MatchedGlyph->Bucketed &&
										 (MatchedGlyph->BucketedBucketIndex == SequentialLookupIndex))
									{
										// We are scheduled for the current bucket. Cancel that, and move on to the next.
										TSUnbucketGlyph(Scratchpad, MatchedGlyph);
										TSBucketGlyph(Scratchpad, MatchedGlyph, SequentialLookupIndex + 1, 0);
									}
								}

								QOR_PP_TS_INSTRUMENT_BLOCK_END(GsubRebucketTouchedGlyphs);
							}
						}
					}
				}

				TSFreeGlyphBucket(Scratchpad, SequentialLookupIndex);
			}

			Scratchpad->SequentialLookupIndexIndex = (uint32_t)OnePastLastSequentialLookupIndex;

			QOR_PP_TS_INSTRUMENT_BLOCK_END(GSUB_FEATURES);
		}
		break;

		case QOR_PP_TS__OP_KIND_FLAG_JOINING_LETTERS:
		{
			QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(FLAG_JOINING_LETTERS);
			uint64_t JoiningTypesMatchLookup =
				(((1ull << QOR_PP_TS_UNICODE_JOINING_TYPE_RIGHT) | (1ull << QOR_PP_TS_UNICODE_JOINING_TYPE_DUAL) | (1ull << QOR_PP_TS_UNICODE_JOINING_TYPE_FORCE)) << (8 * QOR_PP_TS_UNICODE_JOINING_TYPE_LEFT)) |
				(((1ull << QOR_PP_TS_UNICODE_JOINING_TYPE_RIGHT) | (1ull << QOR_PP_TS_UNICODE_JOINING_TYPE_DUAL) | (1ull << QOR_PP_TS_UNICODE_JOINING_TYPE_FORCE)) << (8 * QOR_PP_TS_UNICODE_JOINING_TYPE_DUAL)) |
				(((1ull << QOR_PP_TS_UNICODE_JOINING_TYPE_RIGHT) | (1ull << QOR_PP_TS_UNICODE_JOINING_TYPE_DUAL) | (1ull << QOR_PP_TS_UNICODE_JOINING_TYPE_FORCE)) << (8 * QOR_PP_TS_UNICODE_JOINING_TYPE_FORCE));

			uint64_t JoiningFeatureTransition = ((uint64_t)QOR_PP_TS_JOINING_FEATURE_INIT << (8 * QOR_PP_TS_JOINING_FEATURE_ISOL)) | ((uint64_t)QOR_PP_TS_JOINING_FEATURE_MEDI << (8 * QOR_PP_TS_JOINING_FEATURE_FINA)) |
																					((uint64_t)QOR_PP_TS_JOINING_FEATURE_MEDI << (8 * QOR_PP_TS_JOINING_FEATURE_MEDI)) | ((uint64_t)QOR_PP_TS_JOINING_FEATURE_MED2 << (8 * QOR_PP_TS_JOINING_FEATURE_MED2));

			// Tag letters for joining features.
			TS_glyph PreviousGlyph_ = QOR_PP_TS__ZERO;
			TS_glyph *PreviousGlyph = &PreviousGlyph_;
			QOR_PP_TS__FOR_GLYPH(Storage, Glyph)
			{
				if(Glyph->JoiningType != QOR_PP_TS_UNICODE_JOINING_TYPE_TRANSPARENT)
				{
					Glyph->JoiningFeature = (TS_joining_feature)(!PreviousGlyph->JoiningType ? QOR_PP_TS_JOINING_FEATURE_INIT : QOR_PP_TS_JOINING_FEATURE_FINA);

					if(JoiningTypesMatchLookup & (1ull << (Glyph->JoiningType + 8 * PreviousGlyph->JoiningType)))
					{
						PreviousGlyph->JoiningFeature = (JoiningFeatureTransition >> (8 * PreviousGlyph->JoiningFeature)) & 0xFF;
						PreviousGlyph->Flags = (PreviousGlyph->Flags & ~QOR_PP_TS__JOINING_FEATURE_MASK) | QOR_PP_TS__JOINING_FEATURE_TO_GLYPH_FLAG(PreviousGlyph->JoiningFeature);

						Glyph->JoiningFeature = QOR_PP_TS_JOINING_FEATURE_FINA;
					}
					else
					{
						Glyph->JoiningFeature = QOR_PP_TS_JOINING_FEATURE_ISOL;
					}

					if(Glyph->JoiningFeature)
					{
						// Be careful that this properly maps TS_joining_feature to QOR_PP_TS_GLYPH_FLAG!
						Glyph->Flags = (Glyph->Flags & ~QOR_PP_TS__JOINING_FEATURE_MASK) | QOR_PP_TS__JOINING_FEATURE_TO_GLYPH_FLAG(Glyph->JoiningFeature);
					}

					PreviousGlyph = Glyph;
				}
			}

			QOR_PP_TS_INSTRUMENT_BLOCK_END(FLAG_JOINING_LETTERS);
		}
		break;

		case QOR_PP_TS__OP_KIND_GPOS_METRICS:
		{
			QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(GPOS_METRICS);
			// hmtx/vmtx pass.
			bool ClearMarkAdvances = (Config->Shaper == QOR_PP_TS_SHAPER_MYANMAR) || (Config->Shaper == QOR_PP_TS_SHAPER_USE);

			uint32_t Orientation = QOR_PP_TS_ORIENTATION_HORIZONTAL; // @Hardcoded
			TS_blob_table_id HeaTableId = QOR_PP_TS_BLOB_TABLE_ID_HHEA;
			TS_blob_table_id MtxTableId = QOR_PP_TS_BLOB_TABLE_ID_HMTX;
			if(Orientation == QOR_PP_TS_ORIENTATION_VERTICAL)
			{
				HeaTableId = QOR_PP_TS_BLOB_TABLE_ID_VHEA;
				MtxTableId = QOR_PP_TS_BLOB_TABLE_ID_VMTX;
			}

			TShea *Hea = TSBlobTableDataType(Font->Blob, HeaTableId, TShea);
			uint16_t *Mtx = TSBlobTableDataType(Font->Blob, MtxTableId, uint16_t);
			TShvar_vvar_common *Hvar = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_HVAR, TShvar_vvar_common);
			TSitem_variation_store *HvarStore = Hvar ? QOR_PP_TS__POINTER_OFFSET(TSitem_variation_store, Hvar, TSReadU32Unaligned(&Hvar->ItemVariationStoreOffset)) : 0;
			int16_t *VariationVectorNormalized = Scratchpad->VariationVectorNormalized;

			size_t Hea_MetricCount = Hea ? TSReadU16Unaligned(&Hea->MetricCount) : 0;
			size_t Mtx_MetricCapacity = 0;

			TSlong_mtx *LongMetrics = 0;
			// :LeftSideBearing
			// int16_t *ShortMetrics = 0;
			if(Hea && Mtx)
			{
				LongMetrics = (TSlong_mtx *)Mtx;
				// :LeftSideBearing
				// ShortMetrics = (int16_t *)(LongMetrics + Hea->MetricCount);

				Mtx_MetricCapacity = Font->Blob->Tables[MtxTableId].Length / sizeof(TSlong_mtx);
			}

			size_t MetricCapacity = QOR_PP_TS__MIN(Hea_MetricCount, Mtx_MetricCapacity);

			TSlong_mtx DefaultMetric = {1024, 0};
			TShead *Head = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_HEAD, TShead);
			if(Head)
			{
				DefaultMetric.Advance = TSReadU16Unaligned(&Head->UnitsPerEm);
				if(Orientation == QOR_PP_TS_ORIENTATION_HORIZONTAL)
				{
					DefaultMetric.Advance /= 2;
				}
			}

			QOR_PP_TS__FOR_GLYPH(Storage, Glyph)
			{
				TSSetCursiveFlags(Glyph, 0);

				TSlong_mtx Metric = DefaultMetric;
				if(LongMetrics)
				{
					uint32_t Id = Glyph->Id;

					// At the end of shaping, default ignorable glyphs that are not generated by GSUB are replaced with zero-width
					// whitespace glyphs (or a zero-width empty glyph if no whitespace glyph is present).
					// (By the way, we do this because Harfbuzz does it, and Harfbuzz does it probably because Uniscribe does it.)
					// We handle this in two steps:
					// - The first is here. We want cursive attachments, and mark-to-base attachments, and other relative placements
					//   to take the zero width into account, and zeroing the width right at the beginning of GPOS is the most
					//   straighforward way to accomplish this.
					//   (@Incomplete: It is likely that we also need to take the default ignorable case into account when accumulating
					//    cursive offsets.)
					// - In POST_GPOS_FIXUP, we perform the glyph ID substitution. We have to wait until all GPOS features have been
					//   executed to do this because they might possibly match the original ID.
					if(!(Glyph->Flags & QOR_PP_TS_GLYPH_FLAG_GENERATED_BY_GSUB) &&
						 (Glyph->UnicodeFlags & QOR_PP_TS_UNICODE_FLAG_DEFAULT_IGNORABLE))
					{
						Metric.Advance = 0;
						// :LeftSideBearing
						// Metric.PreviousSideBearing = 0;
					}
					else if(Id < MetricCapacity)
					{
						std::memcpy(&Metric, &LongMetrics[Id], sizeof(Metric));
					}
					else if(MetricCapacity)
					{
						Metric.Advance = TSReadU16Unaligned(&LongMetrics[MetricCapacity - 1].Advance);
						// :LeftSideBearing
						// Metric.PreviousSideBearing = ShortMetrics[Id - MetricCapacity];
					}
				}

				if(Hvar)
				{
					size_t OuterIndex = 0;
					size_t InnerIndex = (size_t)Glyph->Id;
					size_t Hvar_AdvanceWidthMappingOffset = TSReadU32Unaligned(&Hvar->AdvanceWidthMappingOffset);

					if(Hvar_AdvanceWidthMappingOffset)
					{
						TSdelta_set_index_map *AdvanceIndexMap = QOR_PP_TS__POINTER_OFFSET(TSdelta_set_index_map, Hvar, Hvar_AdvanceWidthMappingOffset);
						size_t MapCount = 0;
						char *Map = 0;

						switch(AdvanceIndexMap->Format)
						{
						case 0:
						{
							uint16_t *MapCount_ = QOR_PP_TS__POINTER_AFTER(uint16_t, AdvanceIndexMap);

							MapCount = TSReadU16Unaligned(MapCount_);
							Map = QOR_PP_TS__POINTER_AFTER(char, MapCount_);
						} break;

						case 1:
						{
							uint32_t *MapCount_ = QOR_PP_TS__POINTER_AFTER(uint32_t, AdvanceIndexMap);

							MapCount = TSReadU32Unaligned(MapCount_);
							Map = QOR_PP_TS__POINTER_AFTER(char, MapCount_);
						} break;
						}

						if(MapCount)
						{
							size_t MapLookupIndex = (InnerIndex < MapCount) ? InnerIndex : (MapCount - 1);
							size_t BytesPerEntry = TSDeltaSetIndexMapBytesPerEntry(AdvanceIndexMap);
							size_t BitsPerInnerIndex = TSDeltaSetIndexMapBitsPerInnerIndex(AdvanceIndexMap);

							char *AtLookupEntry = Map + MapLookupIndex * BytesPerEntry;
							uint32_t LookupEntry = 0;
							switch(BytesPerEntry)
							{
							case 1: LookupEntry = *(uint8_t *)AtLookupEntry; break;
							case 2: LookupEntry = TSReadU16Unaligned((uint16_t *)AtLookupEntry); break;
							case 3: LookupEntry = TSReadU24BeUnaligned(AtLookupEntry); break;
							case 4: LookupEntry = TSReadU32Unaligned((uint32_t *)AtLookupEntry); break;
							}

							InnerIndex = LookupEntry & ((1 << BitsPerInnerIndex) - 1);
							OuterIndex = LookupEntry >> BitsPerInnerIndex;
						}
					}

					float Delta = TSItemVariationStoreDelta(HvarStore, OuterIndex, InnerIndex, VariationVectorNormalized);
					Metric.Advance += (uint16_t)TSRound32(Delta);
				}

				if(!ClearMarkAdvances | (Glyph->Classes.Class != QOR_PP_TS__GLYPH_CLASS_MARK))
				{
					if(Orientation == QOR_PP_TS_ORIENTATION_HORIZONTAL)
					{
						// :LeftSideBearing
						// Why does harfbuzz not take bearings into account in these tests?
						// P.X += Metric.PreviousSideBearing;
						Glyph->AdvanceX = Metric.Advance;
					}
					else
					{
						// :LeftSideBearing
						// Why does harfbuzz not take bearings into account in these tests?
						// P.Y += Metric.PreviousSideBearing;
						Glyph->AdvanceY = Metric.Advance;
					}
				}
			}

			QOR_PP_TS_INSTRUMENT_BLOCK_END(GPOS_METRICS);
		}
		break;

		case QOR_PP_TS__OP_KIND_GPOS_FEATURES:
		{
			QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(GPOS_FEATURES);

			TSgsub_gpos *Gpos = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_GPOS, TSgsub_gpos);
			TSgdef *Gdef = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_GDEF, TSgdef);

			TSlookup_list *LookupList = TSGetLookupList(Gpos);
			size_t FeatureStageIndex = TSCurrentBakedFeatureStageIndex(Scratchpad);

			size_t FirstSequentialLookupIndex = TSshape_config_FeatureStageFirstLookupIndices(Config)[FeatureStageIndex];
			size_t OnePastLastSequentialLookupIndex = TSshape_config_FeatureStageFirstLookupIndices(Config)[FeatureStageIndex + 1];
			QOR_PP_TS__FOR(SequentialLookupIndex, FirstSequentialLookupIndex, OnePastLastSequentialLookupIndex)
			{
				TSsequential_lookup *SequentialLookup = &TSshape_config_SequentialLookups(Config)[SequentialLookupIndex];
				size_t LookupIndex = SequentialLookup->LookupIndex;
				uint32_t SkipFlags = SequentialLookup->SkipFlags;

				TSbucketed_glyph_block_header *Sentinel = &Scratchpad->LookupGlyphBuckets[SequentialLookupIndex];

				if(Sentinel->Next != Sentinel)
				{
					TSlookup *PackedLookup = TSGetLookup(LookupList, LookupIndex);

					TSunpacked_lookup Lookup = QOR_PP_TS__ZERO;
					if(PackedLookup)
					{
						Lookup = TSUnpackLookup(Gdef, PackedLookup);
					}

					QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(GposSortBucket);

					if(Lookup.Type >= 2)
					{
						TSSortGlyphBucket(Scratchpad, SequentialLookupIndex);
					}

					QOR_PP_TS_INSTRUMENT_BLOCK_END(GposSortBucket);

					for(TSbucketed_glyph_block_header *BlockHeader = Sentinel->Next;
							BlockHeader != Sentinel;
							BlockHeader = BlockHeader->Next)
					{
						TSbucketed_glyph_block *Block = (TSbucketed_glyph_block *)BlockHeader;
						size_t BlockGlyphCount = Block->Count;

						QOR_PP_TS__FOR(GlyphIndex, 0, BlockGlyphCount)
						{
							TSbucketed_glyph *Bucketed = &Block->Glyphs[GlyphIndex];

							if(TSBucketedGlyphIsValid(Bucketed))
							{
								TS_glyph *Glyph = Bucketed->Glyph;
								TSBeginLookupApplication(Scratchpad, Glyph);

								QOR_PP_TS__FOR(SubtableIndex, 0, Lookup.SubtableCount)
								{
									uint16_t *Subtable = QOR_PP_TS__POINTER_OFFSET(uint16_t, PackedLookup, TSReadU16Unaligned(&Lookup.SubtableOffsets[SubtableIndex]));

									if(TSDoSingleAdjustment(Scratchpad, Config, Storage,
																							LookupList, LookupIndex, SubtableIndex, Lookup, Subtable,
																							Glyph, 0, SkipFlags, 0))
									{
										break;
									}
								}

								TS_glyph *OnePastLast = TSEndLookupApplication(Scratchpad);

								QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(GposRebucketTouchedGlyphs);

								// @Speed: We can record just the IDs of the glyphs we traverse here into a flat array
								// so that attachment lookups are faster.
								for(TS_glyph *MatchedGlyph = Glyph;
										MatchedGlyph != OnePastLast;
										MatchedGlyph = MatchedGlyph->Next)
								{
									// Queue for the next bucket.

									if(MatchedGlyph->Bucketed &&
										 (MatchedGlyph->BucketedBucketIndex == SequentialLookupIndex))
									{
										// We are scheduled for the current bucket. Cancel that, and move on to the next.
										TSUnbucketGlyph(Scratchpad, MatchedGlyph);
										TSBucketGlyph(Scratchpad, MatchedGlyph, SequentialLookupIndex + 1, 1);
									}
								}

								QOR_PP_TS_INSTRUMENT_BLOCK_END(GposRebucketTouchedGlyphs);
							}
						}
					}
				}

				TSFreeGlyphBucket(Scratchpad, SequentialLookupIndex);
			}

			QOR_PP_TS_INSTRUMENT_BLOCK_END(GPOS_FEATURES);
		}
		break;

		case QOR_PP_TS__OP_KIND_POST_GPOS_FIXUP:
		{
			QOR_PP_TS_INSTRUMENT_BLOCK_BEGIN(POST_GPOS_FIXUP);
			TS_glyph WhitespaceGlyph = Config->Whitespace;
			int ClearMarkAdvances = TSShaperClearsMarkAdvancesInPostGposFixup(Config->Shaper);

			if(Scratchpad->RunDirection == QOR_PP_TS_DIRECTION_RTL)
			{
				// Flip direction.
				// This might seem like a totally superfluous thing to do, because we have to do a bunch
				// of work to reverse glyph order while still preserving their relative positions.
				// However, for mainly LTR documents, the anchor position will naturally be left-aligned,
				// while, in RTL documents, it will naturally right-align.
				// As such, going through the glyph sequence and reversing it is needed _anyway_ at some point,
				// and we might as well do it here, because this is where we can take resolve attachments
				// for relatively cheap, since they are always back-looking. (The next paragraph explains this
				// in more detail.)

				// The unintuitive part about this pass is the glyph advances.
				// Normally, when iterating over a sequence of glyphs, we see base glyphs before marks. Obviously.
				// However, when flipping the sequence, we see the marks before seeing the bases, which means we
				// won't have accumulated the base glyph's advance yet! So we have to go through the sequence here
				// and compensate for missing advances by precomputing them and baking them into the marks.
				// Another way to reach the same result would be to keep marks on the same side as their bases when
				// flipping, but that is not what Harfbuzz does, and, the day we decide we want to diverge from Harfbuzz,
				// we will very likely be better off not flipping the sequence at all and deleting all of this garbage code.
				int32_t MarkAttachAdvanceX = 0;
				int32_t MarkAttachAdvanceY = 0;
				QOR_PP_TS__FOR_GLYPH(Storage, Glyph)
				{
					TS_glyph *Attach = Glyph->AttachGlyph;
					if(Attach)
					{
						int32_t AttachAdvanceX = MarkAttachAdvanceX;
						int32_t AttachAdvanceY = MarkAttachAdvanceY;
						if(Attach->Classes.Class != QOR_PP_TS__GLYPH_CLASS_MARK)
						{
							AttachAdvanceX = Attach->AdvanceX;
							AttachAdvanceY = Attach->AdvanceY;
						}
						Glyph->OffsetX += AttachAdvanceX;
						Glyph->OffsetY += AttachAdvanceY;
						MarkAttachAdvanceX = AttachAdvanceX;
						MarkAttachAdvanceY = AttachAdvanceY;
					}
				}

				// Swap.
				// @Speed: We could just choose the correct links when traversing instead.
				TSDllistReverseSublist((TS_glyph *)&Storage->GlyphSentinel, (TS_glyph *)&Storage->GlyphSentinel);
			}

			// Make default ignorables that weren't explicitly created by the font invisible.
			//
			// It is tempting to put this loop inside of an if(WhitespaceGlyph.Id), just like we do
			// for dotted circle insertion. However, Harfbuzz does not do this!
			// When the font does not contain a dotted circle, nothing is inserted, but when the font
			// does not contain a whitespace glyph, _we still insert an empty glyph_.
			for(TS_glyph *Glyph = Storage->GlyphSentinel.Next;
					TSGlyphIsValid(Storage, Glyph);
					)
			{
				TS_glyph *Next = Glyph->Next;
				int Keep = 0;

				// It might be tempting to keep glyphs that were used in GPOS, but Harfbuzz doesn't care.
				if(!(Glyph->Flags & QOR_PP_TS_GLYPH_FLAG_GENERATED_BY_GSUB) && (Glyph->UnicodeFlags & QOR_PP_TS_UNICODE_FLAG_DEFAULT_IGNORABLE))
				{
					// This glyph is default ignorable and should be ignored.
					if(WhitespaceGlyph.Id)
					{
						Keep = 1;

						TS_glyph_config *GlyphConfig = Glyph->Config;
						TSSetGlyphPreserveLinksAndUserId(Glyph, &WhitespaceGlyph);
						Glyph->Config = GlyphConfig;
					}
				}
				else
				{
					if(ClearMarkAdvances && (Glyph->Classes.Class == QOR_PP_TS__GLYPH_CLASS_MARK))
					{
						Glyph->AdvanceX = Glyph->AdvanceY = 0;
					}
					Keep = 1;
				}

				if(!Keep)
				{
					TSFreeGlyph(Scratchpad, Storage, Glyph);
				}

				Glyph = Next;
			}

			QOR_PP_TS_INSTRUMENT_BLOCK_END(POST_GPOS_FIXUP);
		}
		break;

		case QOR_PP_TS__OP_KIND_STCH_POSTPASS:
		{
			#if 0
			QOR_PP_TS__FOR_GLYPH(ShapeState, Glyph)
			{
				if(Glyph->Flags & (QOR_PP_TS_GLYPH_FLAG_STCH_ENDPOINT | QOR_PP_TS_GLYPH_FLAG_STCH_EXTENSION))
				{
					TS_glyph *Extension = 0;

					int32_t EndpointWidth = 0;
					int32_t ExtensionWidth = 0;

					while(TSGlyphIsValid(ShapeState, Glyph))
					{
						TS_glyph *AtGlyph = &Glyphs[At];

						if(AtGlyph->Flags & QOR_PP_TS_GLYPH_FLAG_STCH_ENDPOINT)
						{
							EndpointWidth += AtGlyph->AdvanceX;

							At += 1;
						}
						else if(AtGlyph->Flags & QOR_PP_TS_GLYPH_FLAG_STCH_EXTENSION)
						{
							ExtensionIndex = At;
							ExtensionWidth += AtGlyph->AdvanceX;
							SawExtension = 1;

							At += 1;
						}
						else
						{
							break;
						}
					}

					ptrdiff_t WordWidth = 0;

					while(At < GlyphArray->Count)
					{
						TS_glyph *AtGlyph = &Glyphs[At];

						int Ok = 0;

						if(!(AtGlyph->Flags & (QOR_PP_TS_GLYPH_FLAG_STCH_ENDPOINT | QOR_PP_TS_GLYPH_FLAG_STCH_EXTENSION)) && (AtGlyph->UnicodeFlags & QOR_PP_TS_UNICODE_FLAG_PART_OF_WORD))
						{
							Ok = 1;
						}

						if(Ok)
						{
							WordWidth += AtGlyph->AdvanceX;

							At += 1;
						}
						else
						{
							break;
						}
					}

					if(WordWidth > EndpointWidth)
					{
						ptrdiff_t ExtensionCount = (WordWidth - EndpointWidth) / ExtensionWidth;
						if((ExtensionWidth * ExtensionCount) < (WordWidth - EndpointWidth))
						{
							ExtensionCount += 1;
						}

						(void)ExtensionCount;
						(void)ExtensionIndex;
						(void)SawExtension;
						/* @Incomplete
						TS_glyph_adjustment *ExtensionAdjustment = &Positions[ExtensionIndex];
						ExtensionAdjustment->LastRepeatIndex = ExtensionCount - 1;
						ExtensionAdjustment->RepeatOffsetX = (WordWidth - EndpointWidth - ExtensionWidth) / ExtensionCount;
						*/
					}

					GlyphIndex = At;
				}
			}
			#endif
		}
		break;
		}

		if(0)
		{
			OutOfMemory:;
			Scratchpad->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
		}
	}

	QOR_PP_TS_INSTRUMENT_FUNCTION_END;
}

}}//qor::textshaping
