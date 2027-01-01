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

// doc: docs/src/qor/essentials/text/shaping/engine/cluster.md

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
#include "../font/ttf_access.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../engine/lookup_filter.h"
#include "../font/blob.h"
#include "../engine/iteration.h"
#include "../engine/glyph_list.h"
#include "../engine/glyph_storage.h"
#include "../engine/glyph_storage_ops.h"
#include "../engine/shaper_support.h"
#include "../engine/gsub_substitution.h"
#include "../engine/driver_support.h"
#include "../engine/cluster.h"

namespace qor{ namespace textshaping{

	TS_glyph TSSubstitute1(TS_shape_scratchpad *Scratchpad, TS_shape_config *Config, TS_glyph_storage *Storage, TSlookup_list *LookupList, TSfeature *Feature, TSskip_flags SkipFlags, TS_glyph *Glyph)
	{
		TS_glyph Result = *Glyph;
		TS_glyph TempSentinel;
		TempSentinel.Prev = TempSentinel.Next = &Result;
		Result.Prev = Result.Next = &TempSentinel;
		TSglyph_list List = TSPushGlyphList(Storage, &Result, &Result);

		TSiterate_lookups IterateLookups = TSIterateLookups(LookupList, Feature);
		while(TSNextLookup(&IterateLookups))
		{
			if(IterateLookups.Lookup)
			{
				TSgsub_frame Frames[8];
				{
					TSgsub_frame *Frame = &Frames[0];
					TSGsubFrameInitialize(Frame, &Result, IterateLookups.LookupIndex);
				}
				size_t FrameCount = 1;

				while(FrameCount)
				{
					TSsubstitution_result_flags SubstitutionResult = TSDoSubstitution(Scratchpad, Config, Storage,
																																										LookupList, Scratchpad->SequentialLookupIndexIndex, 0, Frames, &FrameCount, 0, SkipFlags, 0);
					if(SubstitutionResult & QOR_PP_TS__SUBSTITUTION_RESULT_FLAG_TRIED_TO_INSERT_WHILE_CHECK_ONLY)
					{
						goto Done;
					}
				}
			}
		}

	Done:;
		TSPopGlyphList(Storage, &List);
		return Result;
	}

	TS_glyph *TSBeginCluster(TS_shape_scratchpad *Scratchpad, TS_glyph_storage *Storage, TS_glyph *Glyph)
	{
		TS_shape_config *Config = Scratchpad->Config;
		TS_font *Font = Config->Font;
		TS_glyph *Result = Glyph->Next;

		Scratchpad->RealCluster = 0;

		switch(Config->Shaper)
		{
		case QOR_PP_TS_SHAPER_INDIC:
		{
			TSlookup_list *LookupList = TSGetLookupList(TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_GSUB, TSgsub_gpos));

			int NonCluster = 0;
			while(TSGlyphIsValid(Storage, Glyph) &&
						((Glyph->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_OTHER) ||
						(Glyph->SyllabicClass >= QOR_PP_TS_INDIC_SYLLABIC_CLASS_COUNT)))
			{
				NonCluster = 1;
				Glyph = Glyph->Next;
			}

			Result = Glyph;

			if(!NonCluster)
			{
				size_t ScanGlyphIndex = 0;
				size_t State = 0;
				size_t Broken = 1;
				size_t BrokenState = 0;
				TS_glyph *FirstGlyphs[3] = QOR_PP_TS__ZERO;

				while(TSGlyphIsValid(Storage, Glyph) &&
							(State < QOR_PP_TS_INDIC_SYLLABIC_STATE_COUNT))
				{
					size_t Class = Glyph->SyllabicClass;

					if(Class < QOR_PP_TS_INDIC_SYLLABIC_CLASS_COUNT)
					{
						if(QOR_PP_TS__IN_SET64(Class, QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_RA)
																								(QOR_PP_TS_INDIC_SYLLABIC_CLASS_CONSONANT)
																								(QOR_PP_TS_INDIC_SYLLABIC_CLASS_VOWEL)
																								(QOR_PP_TS_INDIC_SYLLABIC_CLASS_DOTTED_CIRCLE)
																								(QOR_PP_TS_INDIC_SYLLABIC_CLASS_PLACEHOLDER)
																								(QOR_PP_TS_INDIC_SYLLABIC_CLASS_SYMBOL))))
						{
							Broken = 0;
						}
						BrokenState = (BrokenState << 1) | Broken;

						if(ScanGlyphIndex < QOR_PP_TS__ARRAY_LENGTH(FirstGlyphs))
						{
							FirstGlyphs[ScanGlyphIndex] = Glyph;
						}

						State = qor::textsegment::TSGetIndicSyllabicTransitionEntry(Class, State);
						State -= 1; // @Incomplete @Cleanup: Decrement every state by 1 in the transition table.
						Glyph = Glyph->Next;
						ScanGlyphIndex += 1;
					}
					else
					{
						break;
					}
				}

				if(State > QOR_PP_TS_INDIC_SYLLABIC_STATE_COUNT)
				{
					ScanGlyphIndex -= State - QOR_PP_TS_INDIC_SYLLABIC_STATE_COUNT;
					BrokenState >>= State - QOR_PP_TS_INDIC_SYLLABIC_STATE_COUNT;

					while(State > QOR_PP_TS_INDIC_SYLLABIC_STATE_COUNT)
					{
						Glyph = Glyph->Prev;
						State -= 1;
					}

					if(!ScanGlyphIndex)
					{
						// If we backtrack all the way to the beginning, still eat a character.
						ScanGlyphIndex = 1;
					}
				}

				// NOTE: Symbols, vedics, modifiers, matras have their syllabic positions tagged at build time.
				// It is tempting to use Unicode's positional information for consonants, too, but OpenType
				// _strongly_ recommends that shapers use the font's tables instead, ie. doing tentative lookups
				// with specific features.

				TSgsub_frame *Frames = (TSgsub_frame *)Scratchpad->ScratchMemory;
				TS_glyph *OnePastLastSyllableGlyph = Glyph;
				TS_glyph *FirstGlyph = FirstGlyphs[0];
				TS_glyph *OneBeforeSyllableGlyph = FirstGlyph->Prev;

				TSindic_script IndicScript = TSIndicScriptFromScript(Config->Script);
				uint64_t IndicScriptProperties = TSIndicScriptProperties[IndicScript];

				if((Config->Script == QOR_PP_TS_SCRIPT_KANNADA) &&
					(ScanGlyphIndex >= 3) &&
					(FirstGlyphs[0]->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_RA) &&
					(FirstGlyphs[1]->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT) &&
					(FirstGlyphs[2]->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ))
				{
					// In older versions of Unicode (~4.x, pre-2004), Ra-Virama-Zwj was recommended in Kannada
					// to communicate the intent of displaying (Ra + (next consonant as below-base form)).
					// This was changed in Unicode 5. Now, the recommended sequence to display (Ra +
					// (next consonant as below-base form)) is Ra-Zwj-Virama.
					// Since Ra-Virama-Zwj is not a useful sequence that happens organically in Kannada,
					// we are free to transform it into Ra-Zwj-Virama here without losing information.
					QOR_PP_TS__DLLIST_SWAP(FirstGlyphs[1], FirstGlyphs[2]);

					// Also swap this, because this is used below for OnePastReph.
					TS_glyph *Swap = FirstGlyphs[1];
					FirstGlyphs[1] = FirstGlyphs[2];
					FirstGlyphs[2] = Swap;
				}

				TS_glyph_flags RephFlags = QOR_PP_TS_GLYPH_FLAG_RPHF;
				TS_glyph *OnePastReph = FirstGlyphs[0];
				size_t OnePastRephIndex = 0;
				{ // Reph tagging.
					// This first pass only figures out where the reph ends.
					// We delay updating glyph properties until we know whether the reph is the base or not.
					TS_glyph *Second = FirstGlyphs[1];
					TS_glyph *Third = FirstGlyphs[2];
					TSfeature *Rphf = Config->Rphf;

					switch(TSIndicScriptProperties_RephEncoding(IndicScriptProperties))
					{
					case QOR_PP_TS__REPH_ENCODING_LOGICAL_REPHA:
						if(FirstGlyph->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_REPHA)
						{
							RephFlags = 0;
							OnePastRephIndex = 1;
						}
						break;

					case QOR_PP_TS__REPH_ENCODING_IMPLICIT:
						// With implicit rephs, Ra + Virama becomes reph only if they are followed by a consonant.
						// Usually, they are followed by a consonant, but it is allowed to put a joiner after, in which case we do not want to merge.
						if((ScanGlyphIndex >= 3) &&
							(Second->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT) &&
							!QOR_PP_TS__IN_SET64(Third->SyllabicClass, QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ)(QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWNJ))))
						{
							TS_glyph Scratch[2];
							Scratch[0] = *FirstGlyphs[0];
							Scratch[1] = *FirstGlyphs[1];

							if(TSWouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Rphf, 0, Scratch, 2))
							{
								OnePastRephIndex = 2;
							}
						}
						break;

					case QOR_PP_TS__REPH_ENCODING_EXPLICIT:
						if((ScanGlyphIndex >= 3) &&
							(Second->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT) &&
							(Third->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ))
						{
							TS_glyph Scratch[3];
							Scratch[0] = *FirstGlyphs[0];
							Scratch[1] = *FirstGlyphs[1];
							Scratch[2] = *FirstGlyphs[2];

							if(TSWouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Rphf, 0, Scratch, 3))
							{
								OnePastRephIndex = 3;
							}
						}
						break;
					}

					// Extend the reph with suffixed joiners.
					if(OnePastRephIndex)
					{
						OnePastReph = FirstGlyphs[OnePastRephIndex - 1]->Next;
						while(TSGlyphIsValid(Storage, OnePastReph) &&
									QOR_PP_TS__IN_SET64(OnePastReph->SyllabicClass, QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ)
																																				(QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWNJ))))
						{
							OnePastReph = OnePastReph->Next;
						}
					}
				}

				TSfeature *Pref = Config->Pref;
				TS_glyph *BaseGlyph = OnePastLastSyllableGlyph;
				TS_glyph *LastConsonant = 0;
				TSsyllabic_position LastConsonantPosition = QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE;
				if(Config->DottedCircle.Id && (BrokenState & 1))
				{
					BaseGlyph = TSInsertGlyphBefore(Storage, OnePastReph, &Config->DottedCircle);
					if(!BaseGlyph)
					{
						goto OutOfMemory;
					}

					BaseGlyph->UserIdOrCodepointIndex = OnePastReph->UserIdOrCodepointIndex;
				}
				else
				{
					// Going backwards, tag blwf and pstf consonants until we get to the base.
					TS_glyph Scratch[3];
					Scratch[0] = Config->Virama;
					Scratch[2] = Config->Virama;

					TSfeature *Locl = Config->Locl;
					TSfeature *Vatu = Config->Vatu;

					// pstf forms come last, then blwf.
					TSfeature *SectionFeature = Config->Pstf;
					TSsyllabic_position SectionPosition = QOR_PP_TS__SYLLABIC_POSITION_POSTBASE_CONSONANT;
					// If we see no consonant/matra, then surely we want to attach to the base.
					TSsyllabic_position SyllabicPosition = QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE;
					TS_indic_syllabic_class LastClass = QOR_PP_TS_INDIC_SYLLABIC_CLASS_COUNT;

					for(Glyph = OnePastLastSyllableGlyph->Prev;
							;
							Glyph = Glyph->Prev)
					{
						TS_indic_syllabic_class Class = Glyph->SyllabicClass;

						switch(Class)
						{
						case QOR_PP_TS_INDIC_SYLLABIC_CLASS_CONSONANT:
						case QOR_PP_TS_INDIC_SYLLABIC_CLASS_RA:
						case QOR_PP_TS_INDIC_SYLLABIC_CLASS_CONSONANT_WITH_STACKER:
						case QOR_PP_TS_INDIC_SYLLABIC_CLASS_CONSONANT_MEDIAL:
							// Apply locl first.
							Scratch[1] = TSSubstitute1(Scratchpad, Config, Storage, LookupList, Locl, QOR_PP_TS__SKIP_FLAG_ZWNJ | QOR_PP_TS__SKIP_FLAG_ZWJ, Glyph);

							// Microsoft says to "move backwards until a consonant is found that does not have a below-base
							// or post-base form".
							// As with everything else the spec says, it is wrong. There are cases in which the only consonant
							// in a syllable has a below-base or post-base form. In those cases, we still want them to be the
							// syllable base.
							// So, as we sweep backward, set the base index on consonants unconditionally.
							// @Robustness: Do we want to update Base only if we do not match Pref/Vatu?
							BaseGlyph = Glyph;

							if(TSWouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Pref, 0, Scratch, 2) ||
								TSWouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Pref, 0, Scratch + 1, 2) ||
								TSWouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Vatu, 0, Scratch, 2) ||
								TSWouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Vatu, 0, Scratch + 1, 2))
							{
								SyllabicPosition = QOR_PP_TS__SYLLABIC_POSITION_POSTBASE_CONSONANT;
							}
							else
							{
								for(;;)
								{
									if(TSWouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, SectionFeature, 0, Scratch, 2) ||
										TSWouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, SectionFeature, 0, Scratch + 1, 2))
									{
										SyllabicPosition = SectionPosition;
										break;
									}
									else if(SectionPosition == QOR_PP_TS__SYLLABIC_POSITION_POSTBASE_CONSONANT)
									{
										SectionFeature = Config->Blwf;
										SectionPosition = QOR_PP_TS__SYLLABIC_POSITION_BELOWBASE_CONSONANT;
										// Retry with Blwf.
									}
									else
									{
										goto DoneScanningForBase;
									}
								}
							}

							if(!LastConsonant)
							{
								LastConsonant = Glyph;
								LastConsonantPosition = SyllabicPosition;
							}

							Glyph->SyllabicPosition = SyllabicPosition;
							break;

						case QOR_PP_TS_INDIC_SYLLABIC_CLASS_VOWEL:
						case QOR_PP_TS_INDIC_SYLLABIC_CLASS_PLACEHOLDER:
						case QOR_PP_TS_INDIC_SYLLABIC_CLASS_DOTTED_CIRCLE:
							BaseGlyph = Glyph;
							goto DoneScanningForBase;
							break;

						case QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT:
							if(LastClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ)
							{
								// Explicit half form.
								// Since half forms are always before the base, we can safely stop here.
								goto DoneScanningForBase;
							}
							[[fallthrough]];
						case QOR_PP_TS_INDIC_SYLLABIC_CLASS_NUKTA:
						case QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ:
						case QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWNJ:
							// @Incomplete: Register Shifter
							Glyph->SyllabicPosition = SyllabicPosition;
							break;
						}

						LastClass = Class;
						if(Glyph == OnePastReph)
						{
							break;
						}
					}
				DoneScanningForBase:;
				}

				// Fix reph position now.
				if(OnePastReph != FirstGlyph)
				{
					TSsyllabic_position RephPosition = QOR_PP_TS__SYLLABIC_POSITION_RA_TO_BECOME_REPH;
					TS_glyph_flags Flags = RephFlags;
					size_t RephGlyphCount = OnePastRephIndex;
					if(BaseGlyph == OnePastLastSyllableGlyph)
					{
						RephPosition = QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE;
						Flags = 0;

						BaseGlyph = OnePastReph = FirstGlyph;
					}

					QOR_PP_TS__FOR(GlyphIndex, 0, RephGlyphCount)
					{
						TS_glyph *RephGlyph = FirstGlyphs[GlyphIndex];
						RephGlyph->SyllabicPosition = RephPosition;
						RephGlyph->Flags |= Flags;
					}
				}

				if(BaseGlyph != OnePastLastSyllableGlyph)
				{
					BaseGlyph->SyllabicPosition = QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE;

					if(!LastConsonant)
					{
						LastConsonant = BaseGlyph;
						// LastConsonantPosition is already set to SYLLABLE_BASE.
					}
				}

				{ // Reorder marks.
					// @Cleanup @Speed: Supposedly, NORMALIZE already does this...
					TS_glyph *ReorderGlyph = OnePastLastSyllableGlyph->Prev;
					while(ReorderGlyph != OneBeforeSyllableGlyph)
					{
						if(ReorderGlyph->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_NUKTA)
						{
							TS_glyph *Prev = ReorderGlyph->Prev;

							while((Prev != OneBeforeSyllableGlyph) &&
										QOR_PP_TS__IN_SET64(Prev->SyllabicClass, QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT)
																																		(QOR_PP_TS_INDIC_SYLLABIC_CLASS_VEDIC_SIGN))))
							{
								TS_glyph *NextPrev = Prev->Prev;

								QOR_PP_TS__DLLIST_SWAP(Prev, Prev->Next);

								Prev = NextPrev;
							}

							ReorderGlyph = Prev;
						}
						else
						{
							ReorderGlyph = ReorderGlyph->Prev;
						}
					}
				}

				{ // @Temporary @Cleanup
					// Left matras should be ordered backwards.
					// We want to bake this ordering into our sort, so we increase our syllabic position bits
					// and sub-order matras with the low nibble. (There should only be 4 matras tops, anyway.)
					size_t LeftMatraCount = 0;
					for(Glyph = OneBeforeSyllableGlyph->Next;
							Glyph != OnePastLastSyllableGlyph;
							Glyph = Glyph->Next)
					{
						size_t SyllabicPosition = Glyph->SyllabicPosition;

						SyllabicPosition <<= 4;

						if(SyllabicPosition == (QOR_PP_TS__SYLLABIC_POSITION_PREBASE_MATRA << 4))
						{
							SyllabicPosition += (15 - LeftMatraCount++) & 0xF;
						}

						Glyph->SyllabicPosition = (uint8_t)SyllabicPosition;
					}
				}

				{ // Attach stuff to the right of consonants/matras.
					// Pre-base consonants, the base consonant, and matras all have right attachments,
					// while post-base consonants have left attachments.
					// Since matras always come after all consonants, we try to separate the buffer into three parts:
					// a pre-base+base part (right attachments), a post-base consonant part (left attachments), and
					// a post-consonant part (right attachments again).
					// This part handles right attachments. Left attachments were handled in the base syllable search.
					TSattach_state States[2] = {
						{
							QOR_PP_TS__SYLLABIC_POSITION_RA_TO_BECOME_REPH << 4,
							QOR_PP_TS__SYLLABIC_POSITION_RA_TO_BECOME_REPH << 4,
							QOR_PP_TS_INDIC_SYLLABIC_CLASS_COUNT,
							OnePastReph,
							BaseGlyph,
							OnePastReph,
						},
						{
							(uint8_t)(LastConsonantPosition << 4),
							(uint8_t)(LastConsonantPosition << 4),
							QOR_PP_TS_INDIC_SYLLABIC_CLASS_COUNT,
							LastConsonant ? LastConsonant->Next : OnePastLastSyllableGlyph,
							OnePastLastSyllableGlyph,
							LastConsonant ? LastConsonant->Next : OnePastLastSyllableGlyph,
						},
					};
					for(;;)
					{
						int Done = 1;

						QOR_PP_TS__FOR(StateIndex, 0, QOR_PP_TS__ARRAY_LENGTH(States))
						{
							TSattach_state *Attach = &States[StateIndex];

							if(Attach->At != Attach->OnePastLast)
							{
								Glyph = Attach->At;

								TS_indic_syllabic_class Class = Glyph->SyllabicClass;
								switch(Class)
								{
								case QOR_PP_TS_INDIC_SYLLABIC_CLASS_CONSONANT:
								case QOR_PP_TS_INDIC_SYLLABIC_CLASS_RA:
								case QOR_PP_TS_INDIC_SYLLABIC_CLASS_CONSONANT_WITH_STACKER:
								case QOR_PP_TS_INDIC_SYLLABIC_CLASS_CONSONANT_MEDIAL:
									// This only happens in the pre-base state.
									Glyph->SyllabicPosition = (QOR_PP_TS__SYLLABIC_POSITION_PREBASE_CONSONANT << 4);
									Attach->CurrentPosition = (QOR_PP_TS__SYLLABIC_POSITION_PREBASE_CONSONANT << 4);
									break;

								case QOR_PP_TS_INDIC_SYLLABIC_CLASS_MATRA_POST:
									// This specific category (which is composed of a single character) may come after
									// a syllable modifier in a sequence like Consonant-SyllableModifier-MatraPost.
									// In this very particular case (!), the syllable modifier is attached _to the matra_,
									// and not to the consonant.
									if(Attach->LastClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_SYLLABLE_MODIFIER)
									{
										Glyph->Prev->SyllabicPosition = Glyph->SyllabicPosition;
									}
									[[fallthrough]];
								case QOR_PP_TS_INDIC_SYLLABIC_CLASS_MATRA:
									Attach->CurrentPosition = Glyph->SyllabicPosition;
									if((Attach->CurrentPosition >> 4) != QOR_PP_TS__SYLLABIC_POSITION_PREBASE_MATRA)
									{
										Attach->LastPositionThatWasNotPreBaseMatra = Attach->CurrentPosition;
									}
									break;

								case QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT:
									if((Attach->CurrentPosition >> 4) == QOR_PP_TS__SYLLABIC_POSITION_PREBASE_MATRA)
									{
										// Uniscribe does not reorder halants with pre-base matras. Not sure why.
										Glyph->SyllabicPosition = Attach->LastPositionThatWasNotPreBaseMatra;
										break;
									}
									[[fallthrough]];
								case QOR_PP_TS_INDIC_SYLLABIC_CLASS_NUKTA:
								case QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ:
								case QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWNJ:
									// @Incomplete: Register Shifter
									Glyph->SyllabicPosition = Attach->CurrentPosition;
									break;
								}

								Attach->LastClass = Class;
								Attach->At = Glyph->Next;
								Done = 0;
							}
						}

						if(Done)
						{
							break;
						}
					}
				}

				{ // Do the sort!
					// NOTE: It is important that we sort _now_, because some characters will be reordered across the base from
					// where they started, which can change which features will apply to them.
					QOR_PP_TS__DLLIST_SORT(OneBeforeSyllableGlyph->Next, OnePastLastSyllableGlyph, SyllabicPosition);

	#ifdef QOR_PP_TS_SANITY_CHECK
					{
						TS_glyph *Glyph0 = OneBeforeSyllableGlyph->Next;
						if(Glyph0 != OnePastLastSyllableGlyph)
						{
							for(TS_glyph *Glyph1 = Glyph0->Next;
									TSGlyphIsValid(C, Glyph1);
									Glyph1 = Glyph1->Next)
							{
								if(Glyph1 != OnePastLastSyllableGlyph)
								{
									QOR_PP_TS_ASSERT(Glyph0->SyllabicPosition <= Glyph1->SyllabicPosition);
								}
								else
								{
									break;
								}
							}
						}
					}
					#endif
				}

				// @Temporary @Cleanup
				// Revert our syllabic position shift for now.
				for(Glyph = OneBeforeSyllableGlyph->Next;
						Glyph != OnePastLastSyllableGlyph;
						Glyph = Glyph->Next)
				{
					Glyph->SyllabicPosition >>= 4;
				}

				// This is what Harfbuzz does:

				// - NUKT, AKHN, RKRF, VATU, CJCT are active for all characters, but they count ZWJ/ZWNJ in their sequence
				// lookups.
				// -   Note that, by default, Harfbuzz skips ZWJ/ZWNJ in sequence lookups, and selectively disables it for CJCT.
				// -   Anyway, since these are active for all characters, we don't need flags for them.

				// (RPHF was already handled before sorting.)

				{ // All pre-base glyphs get HALF, which is then selectively disabled in front of ZWNJs.
					TS_glyph_flags BaseFlags = 0;

					if(!TSIndicScriptProperties_BlwfPostOnly(IndicScriptProperties))
					{
						BaseFlags = QOR_PP_TS_GLYPH_FLAG_BLWF;
					}

					TS_indic_syllabic_class LastClass = 0;
					for(Glyph = BaseGlyph->Prev;
							Glyph != OneBeforeSyllableGlyph;
							Glyph = Glyph->Prev)
					{
						TS_glyph_flags Flags = BaseFlags;

						if(LastClass != QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWNJ)
						{
							Flags |= QOR_PP_TS_GLYPH_FLAG_HALF;
						}

						Glyph->Flags |= Flags;
						LastClass = Glyph->SyllabicClass;
					}
				}

				// All post-base glyphs get BLWF, ABVF, PSTF. Some get PREF.
				TS_glyph Scratch[2];
				std::memset(Scratch, 0, sizeof(Scratch));
				TS_glyph *LastGlyph; LastGlyph = 0;
				for(Glyph = BaseGlyph->Next;
						Glyph != OnePastLastSyllableGlyph;
						Glyph = Glyph->Next)
				{
					// It is tempting to apply PREF to every glyph after the base.
					// However, the PREF flag is also used to find the syllable base again in EndCluster,
					// so we have to be precise with it.
					Scratch[1] = *Glyph;
					if(TSWouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Pref, 0, Scratch, 2))
					{
						if(LastGlyph)
						{
							LastGlyph->Flags |= QOR_PP_TS_GLYPH_FLAG_PREF;
						}

						Glyph->Flags |= QOR_PP_TS_GLYPH_FLAG_PREF;
					}

					Glyph->Flags |= (QOR_PP_TS_GLYPH_FLAG_BLWF | QOR_PP_TS_GLYPH_FLAG_ABVF | QOR_PP_TS_GLYPH_FLAG_PSTF);
					Scratch[0] = Scratch[1];
					LastGlyph = Glyph;
				}

				// The base only inherits stuff after it, up to whatever and not including what was grabbed by
				// post-base consonants.
				if(BaseGlyph != OnePastLastSyllableGlyph)
				{
					BaseGlyph->SyllabicPosition = QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE;

					uint64_t Classes = (1ull << QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT) |
														(1ull << QOR_PP_TS_INDIC_SYLLABIC_CLASS_VEDIC_SIGN) |
														(1ull << QOR_PP_TS_INDIC_SYLLABIC_CLASS_NUKTA) |
														(1ull << QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ) |
														(1ull << QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWNJ);

					TS_glyph *Next = BaseGlyph->Next;
					while((Next != OnePastLastSyllableGlyph) &&
								(Next->SyllabicPosition < QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE) &&
								((1ull << Next->SyllabicClass) & Classes))
					{
						Next->SyllabicPosition = QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE;

						Next = Next->Next;
					}
				}

				Result = OnePastLastSyllableGlyph;
				Scratchpad->RealCluster = 1;
			}
		} break;

		case QOR_PP_TS_SHAPER_USE:
		{
			int NonCluster = 0;
			while(TSGlyphIsValid(Storage, Glyph) &&
						((Glyph->UseClass == QOR_PP_TS_USE_SYLLABIC_CLASS_OTHER) ||
						(Glyph->UseClass == QOR_PP_TS_USE_SYLLABIC_CLASS_CONS_FINAL_MOD_POST)))
			{
				NonCluster = 1;

				Glyph = Glyph->Next;
			}

			if(!NonCluster)
			{
				// Parse a real cluster.
				uint8_t State = 0;

				TS_glyph *StartGlyph = Glyph;
				while(TSGlyphIsValid(Storage, Glyph) &&
							(State < QOR_PP_TS_USE_STATE_s0))
				{
					if(Glyph->UseClass < QOR_PP_TS_USE_SYLLABIC_CLASS_COUNT)
					{
						enum {IgnoreMask = QOR_PP_TS_UNICODE_FLAG_DEFAULT_IGNORABLE | QOR_PP_TS_UNICODE_FLAG_NON_SPACING_MARK};

						if((Glyph->Codepoint != 0x200D) &&
							((Glyph->UnicodeFlags & IgnoreMask) != IgnoreMask))
						{
							State = qor::textsegment::TSGetUseTransitionEntry(Glyph->UseClass, State);
							// @Incomplete: Remove this!!!
							State -= 1;
						}

						Glyph = Glyph->Next;
					}
					else
					{
						break;
					}
				}

				if(State >= QOR_PP_TS_USE_STATE_s0)
				{
					Glyph = Glyph->Prev;
				}
				if(TSGlyphIsValid(Storage, Glyph) &&
					(Glyph->UseClass == QOR_PP_TS_USE_SYLLABIC_CLASS_ZWNJ))
				{
					Glyph = Glyph->Next;
				}
				if(Glyph == StartGlyph)
				{
					Glyph = Glyph->Next;
				}

				Scratchpad->RealCluster = 1;
			}

			Result = Glyph;
		} break;

		case QOR_PP_TS_SHAPER_KHMER:
		{
			int NonCluster = 0;
			while(TSGlyphIsValid(Storage, Glyph) &&
						((Glyph->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_OTHER) ||
						(Glyph->SyllabicClass >= QOR_PP_TS_KHMER_SYLLABIC_CLASS_COUNT)))
			{
				Glyph = Glyph->Next;
				NonCluster = 1;
			}

			Result = Glyph;

			if(!NonCluster)
			{
				uint8_t State = 0;
				TS_glyph *FirstGlyph = Glyph;
				TS_glyph *OneBeforeSyllableGlyph = Glyph->Prev;

				while(TSGlyphIsValid(Storage, Glyph) &&
							(State < QOR_PP_TS_KHMER_SYLLABIC_STATE_COUNT))
				{
					TS_indic_syllabic_class Class = Glyph->SyllabicClass;

					if(Class < QOR_PP_TS_KHMER_SYLLABIC_CLASS_COUNT)
					{
						State = qor::textsegment::TSGetKhmerSyllabicTransitionEntry(Class, State);
						// @Incomplete: Remove this!
						State -= 1;
						Glyph = Glyph->Next;
					}
					else
					{
						break;
					}
				}

				if(State >= QOR_PP_TS_KHMER_SYLLABIC_STATE_COUNT)
				{
					Glyph = Glyph->Prev;
				}
				if(Glyph == FirstGlyph)
				{
					Glyph = Glyph->Next;
				}

				TS_glyph *OnePastLastSyllableGlyph = Glyph;

				if(Config->DottedCircle.Id &&
					!QOR_PP_TS__IN_SET64(FirstGlyph->SyllabicClass, QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_CONSONANT)
																																	(QOR_PP_TS_INDIC_SYLLABIC_CLASS_RA)
																																	(QOR_PP_TS_INDIC_SYLLABIC_CLASS_VOWEL)
																																	(QOR_PP_TS_INDIC_SYLLABIC_CLASS_DOTTED_CIRCLE)
																																	(QOR_PP_TS_INDIC_SYLLABIC_CLASS_PLACEHOLDER))))
				{
					// Broken cluster.
					// Insert a dotted circle.
					TS_glyph *NewFirstGlyph = TSInsertGlyphBefore(Storage, FirstGlyph, &Config->DottedCircle);
					if(!NewFirstGlyph)
					{
						goto OutOfMemory;
					}

					NewFirstGlyph->UserIdOrCodepointIndex = FirstGlyph->UserIdOrCodepointIndex;
					FirstGlyph = NewFirstGlyph;
				}

				// In Khmer, the first glyph is always the base.

				TS_glyph *PreBaseGlyphs[3];
				int SawHalantRa = 0;
				size_t PreBaseGlyphCount = 0;
				size_t Classes = 0;

				uint32_t AddFlags = QOR_PP_TS_GLYPH_FLAG_ABVF | QOR_PP_TS_GLYPH_FLAG_BLWF | QOR_PP_TS_GLYPH_FLAG_PSTF;

				TS_glyph *LastGlyph = OnePastLastSyllableGlyph;
				for(Glyph = OnePastLastSyllableGlyph->Prev;
						Glyph != OneBeforeSyllableGlyph;
						Glyph = Glyph->Prev)
				{
					TS_indic_syllabic_class Class = Glyph->SyllabicClass;

					if(Glyph == FirstGlyph)
					{
						AddFlags = 0;
					}

					Glyph->Flags |= AddFlags;

					Classes = ((Classes << 8) | Class) & 0xFFFF;

					if(Class == QOR_PP_TS_INDIC_SYLLABIC_CLASS_VOWEL_PRE)
					{
						PreBaseGlyphs[PreBaseGlyphCount++] = Glyph;
					}
					else if(!SawHalantRa && (Classes == (QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT | (QOR_PP_TS_INDIC_SYLLABIC_CLASS_RA << 8))))
					{
						Glyph->Flags |= QOR_PP_TS_GLYPH_FLAG_PREF;
						LastGlyph->Flags |= QOR_PP_TS_GLYPH_FLAG_PREF;

						PreBaseGlyphs[PreBaseGlyphCount++] = Glyph;
						PreBaseGlyphs[PreBaseGlyphCount++] = LastGlyph;

						// All of the glyphs written so far need to be flagged with cfar.
						// @Speed: Detect the Halant-Ra sequence in the FSM loop.
						for(TS_glyph *PostRaGlyph = LastGlyph->Next;
								PostRaGlyph != OnePastLastSyllableGlyph;
								PostRaGlyph = PostRaGlyph->Next)
						{
							PostRaGlyph->Flags |= QOR_PP_TS_GLYPH_FLAG_CFAR;
						}

						SawHalantRa = 1;
					}

					LastGlyph = Glyph;
				}

				while(PreBaseGlyphCount)
				{
					TS_glyph *PreBaseGlyph = PreBaseGlyphs[--PreBaseGlyphCount];
					QOR_PP_TS__DLLIST_REMOVE(PreBaseGlyph);
					QOR_PP_TS__DLLIST_INSERT_AFTER(PreBaseGlyph, OneBeforeSyllableGlyph);
				}

				Result = OnePastLastSyllableGlyph;
			}
		} break;

		case QOR_PP_TS_SHAPER_MYANMAR:
		{
			int NonCluster = 0;
			while(TSGlyphIsValid(Storage, Glyph) &&
						((Glyph->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_OTHER) ||
						(Glyph->SyllabicClass >= QOR_PP_TS_MYANMAR_SYLLABIC_CLASS_COUNT)))
			{
				NonCluster = 1;
				Glyph = Glyph->Next;
			}

			if(!NonCluster)
			{
				uint8_t State = 0;
				TS_glyph *FirstGlyph = Glyph;
				while(TSGlyphIsValid(Storage, Glyph) &&
							(State < QOR_PP_TS_MYANMAR_SYLLABIC_STATE_COUNT))
				{
					TS_indic_syllabic_class Class = Glyph->SyllabicClass;

					if(Class < QOR_PP_TS_MYANMAR_SYLLABIC_CLASS_COUNT)
					{
						State = qor::textsegment::TSGetMyanmarSyllabicTransitionEntry(Class, State);
						// @Incomplete: Remove this!
						State -= 1;

						Glyph = Glyph->Next;
					}
					else
					{
						break;
					}
				}

				if(State >= QOR_PP_TS_MYANMAR_SYLLABIC_STATE_COUNT)
				{
					Glyph = Glyph->Prev;
				}
				if(Glyph == FirstGlyph)
				{
					Glyph = Glyph->Next;
				}

				Scratchpad->RealCluster = 1;
			}

			Result = Glyph;
		} break;
		}

		if(0)
		{
			OutOfMemory:;
			Scratchpad->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
		}

		return Result;
	}

	void TSEndCluster(TS_shape_scratchpad *Scratchpad, TS_glyph_storage *Storage)
	{
		TS_shape_config *Config = Scratchpad->Config;

		switch(Config->Shaper)
		{
		case QOR_PP_TS_SHAPER_INDIC:
		if(TSGlyphIsValid(Storage, Storage->GlyphSentinel.Next))
		{
			TSindic_script IndicScript = TSIndicScriptFromScript(Config->Script);
			uint64_t IndicScriptProperties = TSIndicScriptProperties[IndicScript];

			// Final syllable reordering.
			// We are just copying Harfbuzz here, because I've read all the documentation I can and, frankly, I have no idea.
			TSfeature *Pref = Config->Pref;

			uint32_t ViramaId = Config->Virama.Id;
			QOR_PP_TS__FOR_GLYPH(Storage, Glyph)
			{
				// Harfbuzz tests for (ligated | multiplied) here.
				// I don't really get why, because, supposedly, all viramas should be
				// classified as halants regardless.
				if(ViramaId && (Glyph->Id == ViramaId))
				{
					Glyph->SyllabicClass = QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT;
					Glyph->Flags &= ~(QOR_PP_TS_GLYPH_FLAG_LIGATURE | QOR_PP_TS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION);
				}
				else if(Glyph->Flags & QOR_PP_TS_GLYPH_FLAG_LIGATURE)
				{
					// We can't know the syllabic classes of ligatures for sure.
					Glyph->SyllabicClass = QOR_PP_TS_INDIC_SYLLABIC_CLASS_COUNT;
				}
			}

			// Locate the syllable base.
			TS_glyph *BaseGlyph = (TS_glyph *)&Storage->GlyphSentinel;
			{
				TS_glyph *AfterPreBase = Storage->GlyphSentinel.Next;
				while(TSGlyphIsValid(Storage, AfterPreBase) &&
							(AfterPreBase->SyllabicPosition < QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE))
				{
					AfterPreBase = AfterPreBase->Next;
				}

				if(TSGlyphIsValid(Storage, AfterPreBase))
				{
					BaseGlyph = AfterPreBase;

					if(Pref && TSGlyphIsValid(Storage, AfterPreBase->Next))
					{
						// If we find a pre-base-reordering ra, then the base is probably right after it!
						TS_glyph *AtGlyph = AfterPreBase->Next;
						while(TSGlyphIsValid(Storage, AtGlyph) &&
									!(AtGlyph->Flags & QOR_PP_TS_GLYPH_FLAG_PREF))
						{
							AtGlyph = AtGlyph->Next;
						}

						// If we are not a consonant, then we are attached to a consonant.
						// If we are a pref-able consonant, but we did not form a pref, then we should be right after the base.
						// Either way, we are very close to the base.
						TS_glyph *Prefable = AtGlyph; // Read like "pref-able". :)
						if(TSGlyphIsValid(Storage, Prefable) &&
							(!(Prefable->Flags & QOR_PP_TS_GLYPH_FLAG_GENERATED_BY_GSUB) ||
								!(Prefable->Flags & QOR_PP_TS_GLYPH_FLAG_LIGATURE) ||
								(Prefable->Flags & QOR_PP_TS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION)))
						{
							while(TSGlyphIsValid(Storage, Prefable) &&
										(Prefable->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT))
							{
								Prefable = Prefable->Next;
							}

							if(TSGlyphIsValid(Storage, Prefable))
							{
								Prefable->SyllabicPosition = QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE;
								BaseGlyph = Prefable;
								// Fall through to the Malayalam test.
							}
						}
					}

					if(Config->Script == QOR_PP_TS_SCRIPT_MALAYALAM)
					{
						// In Malayalam, the base is after below-base forms.
						// (We actually just give all below-base forms the base pos.)
						// @Speed: This would be way simpler with a null sentinel at the end of Glyphs!
						TS_glyph *AtGlyph = BaseGlyph->Next;
						while(TSGlyphIsValid(Storage, AtGlyph))
						{
							while(TSGlyphIsValid(Storage, AtGlyph) &&
										QOR_PP_TS__IN_SET64(AtGlyph->SyllabicClass, QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ)
																																			(QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWNJ))))
							{
								AtGlyph = AtGlyph->Next;
							}

							if(TSGlyphIsValid(Storage, AtGlyph) &&
								(AtGlyph->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT))
							{
								AtGlyph = AtGlyph->Next;
							}
							else
							{
								break;
							}

							while(TSGlyphIsValid(Storage, AtGlyph) &&
										QOR_PP_TS__IN_SET64(AtGlyph->SyllabicClass, QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ)
																																			(QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWNJ))))
							{
								AtGlyph = AtGlyph->Next;
							}

							if(TSGlyphIsValid(Storage, AtGlyph))
							{
								if(TSSyllabicClassIsConsonant(AtGlyph->SyllabicClass) &&
									(AtGlyph->SyllabicPosition == QOR_PP_TS__SYLLABIC_POSITION_BELOWBASE_CONSONANT))
								{
									AtGlyph->SyllabicPosition = QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE;
									BaseGlyph = AtGlyph;
									// Do not break; keep matching below-base forms.
								}
							}
						}
					}
				}

				if(TSGlyphIsValid(Storage, BaseGlyph) &&
					TSGlyphIsValid(Storage, BaseGlyph->Prev) &&
					(BaseGlyph->SyllabicPosition > QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE))
				{
					BaseGlyph = BaseGlyph->Prev;
				}

				if(!TSGlyphIsValid(Storage, BaseGlyph) &&
					(BaseGlyph->Prev->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ))
				{
					BaseGlyph = BaseGlyph->Prev;
				}

				if(TSGlyphIsValid(Storage, BaseGlyph))
				{
					while(TSGlyphIsValid(Storage, BaseGlyph->Prev) &&
								QOR_PP_TS__IN_SET64(BaseGlyph->SyllabicClass, QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_NUKTA)
																																		(QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT))))
					{
						BaseGlyph = BaseGlyph->Prev;
					}
				}
			}

			// Reorder matras.
			if(TSGlyphIsValid(Storage, BaseGlyph->Prev) &&
				(Storage->GlyphSentinel.Prev != Storage->GlyphSentinel.Next) /* GlyphCount > 1 */)
			{
				TS_glyph *FirstGlyph = Storage->GlyphSentinel.Next;
				TS_glyph *To = BaseGlyph->Prev;
				if(!TSGlyphIsValid(Storage, BaseGlyph))
				{
					To = To->Prev;
				}

				if((Config->Script != QOR_PP_TS_SCRIPT_MALAYALAM) &&
					(Config->Script != QOR_PP_TS_SCRIPT_TAMIL))
				{
					TS_glyph *LastGlyph = To->Next;

					for(;;)
					{
						while((To != FirstGlyph) &&
									!QOR_PP_TS__IN_SET64(To->SyllabicClass, QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_MATRA)
																																(QOR_PP_TS_INDIC_SYLLABIC_CLASS_MATRA_POST)
																																(QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT))))
						{
							LastGlyph = To;
							To = To->Prev;
						}

						if((To->SyllabicClass != QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT) ||
							(To->SyllabicPosition == QOR_PP_TS__SYLLABIC_POSITION_PREBASE_MATRA))
						{
							// We have nothing to move.
							To = FirstGlyph;

							break;
						}
						else if((To != FirstGlyph) &&
										TSGlyphIsValid(Storage, LastGlyph) &&
										(LastGlyph->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ))
						{
							// Zwj+Halant cancels matra movement when the Halant is not attached to the matra.
							To = To->Prev;
						}
						else
						{
							break;
						}
					}
				}

				if((To != FirstGlyph) &&
					(To->SyllabicPosition != QOR_PP_TS__SYLLABIC_POSITION_PREBASE_MATRA))
				{
					for(TS_glyph *Matra = To->Prev;
							TSGlyphIsValid(Storage, Matra);
							)
					{
						TS_glyph *MatraPrev = Matra->Prev;

						if(Matra->SyllabicPosition == QOR_PP_TS__SYLLABIC_POSITION_PREBASE_MATRA)
						{
							QOR_PP_TS__DLLIST_REMOVE(Matra);
							QOR_PP_TS__DLLIST_INSERT_AFTER(Matra, To);

							To = Matra->Prev;
						}

						Matra = MatraPrev;
					}
				}
			}

			// Reorder reph.
			// We should only reorder reph when it is a single Repha glyph, and not a Ra sequence.
			TS_glyph *First = Storage->GlyphSentinel.Next;
			TS_glyph *Second = First->Next;
			if((First->SyllabicPosition == QOR_PP_TS__SYLLABIC_POSITION_RA_TO_BECOME_REPH) &&
				TSGlyphIsValid(Storage, Second) &&
				(Second->SyllabicPosition != QOR_PP_TS__SYLLABIC_POSITION_RA_TO_BECOME_REPH))
			{
				TSreph_position RephPosition = TSIndicScriptProperties_RephPosition(IndicScriptProperties);
				TS_glyph *To = 0;

				for(TS_glyph *Glyph = First;
						Glyph != BaseGlyph;
						)
				{
					TS_glyph *Next = Glyph->Next;

					if(Glyph->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT)
					{
						To = Glyph;

						if(Next != BaseGlyph)
						{
							uint8_t NextClass = Next->SyllabicClass;

							if((NextClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ) ||
								(NextClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWNJ))
							{
								To = Next;
							}
						}

						break;
					}

					Glyph = Next;
				}

				if(!To)
				{
					// @Cleanup: We can merge these loops.
					if(RephPosition == QOR_PP_TS__REPH_POSITION_AFTER_SUBJOINED)
					{
						for(TS_glyph *Glyph = BaseGlyph;
								TSGlyphIsValid(Storage, Glyph);
								Glyph = Glyph->Next)
						{
							uint8_t SyllabicPosition = Glyph->SyllabicPosition;

							if(QOR_PP_TS__IN_SET(SyllabicPosition, QOR_PP_TS__SET32((QOR_PP_TS__SYLLABIC_POSITION_POSTBASE_CONSONANT)
																													(QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST)
																													(QOR_PP_TS__SYLLABIC_POSITION_SMVD))))
							{
								To = Glyph->Prev;

								break;
							}
						}
					}
					else if(RephPosition == QOR_PP_TS__REPH_POSITION_AFTER_MAIN)
					{
						for(TS_glyph *Glyph = BaseGlyph;
								TSGlyphIsValid(Storage, Glyph);
								Glyph = Glyph->Next)
						{
							if(Glyph->SyllabicPosition > QOR_PP_TS__SYLLABIC_POSITION_AFTER_MAIN)
							{
								To = Glyph->Prev;

								break;
							}
						}
					}
				}

				if(!To)
				{
					// As a fallback, move reph to the end of the syllable.
					for(TS_glyph *Glyph = Storage->GlyphSentinel.Prev;
							TSGlyphIsValid(Storage, Glyph);
							Glyph = Glyph->Prev)
					{
						if(Glyph->SyllabicPosition != QOR_PP_TS__SYLLABIC_POSITION_SMVD)
						{
							To = Glyph;

							break;
						}
					}

					// Matras will still come after reph.
					TS_glyph *Glyph = To;
					if(Glyph->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT)
					{
						for(TS_glyph *Matra = BaseGlyph->Next;
								Matra != To;
								Matra = Matra->Next)
						{
							uint8_t Class = Matra->SyllabicClass;

							if(QOR_PP_TS__IN_SET64(Class, QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_MATRA)
																									(QOR_PP_TS_INDIC_SYLLABIC_CLASS_MATRA_POST)
																									(QOR_PP_TS_INDIC_SYLLABIC_CLASS_CONSONANT_MEDIAL))))
							{
								To = To->Prev;
							}
						}
					}
				}

				if(To &&
					(First != To))
				{
					// Do the reorder!
					QOR_PP_TS__DLLIST_REMOVE(First);
					QOR_PP_TS__DLLIST_INSERT_AFTER(First, To);
				}
			}

			// Reorder pre-base-reordering consonants.
			if(Pref)
			{
				First = Storage->GlyphSentinel.Next;
				TS_glyph *PrefGlyph = 0;

				for(TS_glyph *Glyph = BaseGlyph->Next;
						TSGlyphIsValid(Storage, Glyph);
						Glyph = Glyph->Next)
				{
					if(Glyph->Flags & QOR_PP_TS_GLYPH_FLAG_PREF)
					{
						PrefGlyph = Glyph;

						break;
					}
				}

				if(PrefGlyph)
				{
					// Harfbuzz says the ideal is to check that this glyph was generated by the pref feature specifically,
					// but then just uses a generic flag like this.
					// The ideal solution would not be very difficult to implement!
					if(PrefGlyph->Flags & QOR_PP_TS_GLYPH_FLAG_GENERATED_BY_GSUB)
					{
						TS_glyph *To = First;

						TS_glyph *Last = BaseGlyph;
						for(TS_glyph *Glyph = BaseGlyph->Prev;
								TSGlyphIsValid(Storage, Glyph);
								Glyph = Glyph->Prev)
						{
							uint8_t Class = Glyph->SyllabicClass;

							if(QOR_PP_TS__IN_SET64(Class, QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_MATRA)
																									(QOR_PP_TS_INDIC_SYLLABIC_CLASS_MATRA_POST)
																									(QOR_PP_TS_INDIC_SYLLABIC_CLASS_CONSONANT_MEDIAL)
																									(QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT))))
							{
								To = Last;

								break;
							}

							Last = Glyph;
						}

						if(To != First)
						{
							TS_glyph *Prev = To->Prev;
							uint8_t CurrentClass = To->SyllabicClass;

							if((Prev->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT) &&
								QOR_PP_TS__IN_SET64(CurrentClass, QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWJ)
																													(QOR_PP_TS_INDIC_SYLLABIC_CLASS_ZWNJ))))
							{
								To = To->Next;
							}
						}

						// Do the reorder!
						QOR_PP_TS__DLLIST_REMOVE(PrefGlyph);
						QOR_PP_TS__DLLIST_INSERT_BEFORE(PrefGlyph, To);
					}
				}
			}

			{ // Mark matras at the beginning of a word for init application.
				// It is tempting to check for this at the same time as the reph reordering, but glyphs could have been
				// reordered since then and the reordering procedure is clearly defined to happen in sequential steps.
				First = Storage->GlyphSentinel.Next; // I don't think this needs to be reloaded, but you never know.

				if((First->SyllabicPosition == QOR_PP_TS__SYLLABIC_POSITION_PREBASE_MATRA) && Scratchpad->ClusterAtStartOfWord)
				{
					First->Flags |= QOR_PP_TS_GLYPH_FLAG_INIT;
				}
			}
		}
		break;

		case QOR_PP_TS_SHAPER_USE:
		{
			uint64_t PostBaseSet = QOR_PP_TS__SET64((QOR_PP_TS_USE_SYLLABIC_CLASS_CONS_FINAL_ABOVE)     (QOR_PP_TS_USE_SYLLABIC_CLASS_CONS_FINAL_BELOW)
																				(QOR_PP_TS_USE_SYLLABIC_CLASS_CONS_FINAL_MOD_ABOVE) (QOR_PP_TS_USE_SYLLABIC_CLASS_CONS_FINAL_MOD_BELOW)
																				(QOR_PP_TS_USE_SYLLABIC_CLASS_CONS_FINAL_MOD_POST)  (QOR_PP_TS_USE_SYLLABIC_CLASS_CONS_MED_ABOVE)
																				(QOR_PP_TS_USE_SYLLABIC_CLASS_CONS_MED_BELOW)       (QOR_PP_TS_USE_SYLLABIC_CLASS_CONS_MED_POST)
																				(QOR_PP_TS_USE_SYLLABIC_CLASS_CONS_MED_PRE)         (QOR_PP_TS_USE_SYLLABIC_CLASS_VOWEL_ABOVE)
																				(QOR_PP_TS_USE_SYLLABIC_CLASS_VOWEL_BELOW)          (QOR_PP_TS_USE_SYLLABIC_CLASS_VOWEL_POST)
																				(QOR_PP_TS_USE_SYLLABIC_CLASS_VOWEL_PRE)            (QOR_PP_TS_USE_SYLLABIC_CLASS_VOWEL_MOD_ABOVE)
																				(QOR_PP_TS_USE_SYLLABIC_CLASS_VOWEL_MOD_BELOW)      (QOR_PP_TS_USE_SYLLABIC_CLASS_VOWEL_MOD_POST)
																				(QOR_PP_TS_USE_SYLLABIC_CLASS_VOWEL_MOD_PRE));
			uint64_t HalantSet = QOR_PP_TS__SET64((QOR_PP_TS_USE_SYLLABIC_CLASS_HALANT)
																			(QOR_PP_TS_USE_SYLLABIC_CLASS_HALANT_OR_VOWEL_MODIFIER)
																			(QOR_PP_TS_USE_SYLLABIC_CLASS_INVISIBLE_STACKER));

			// In the reorderings below, we check for halants because that's what Harfbuzz does.
			// Nowhere does Microsoft mention that halants should block reorderings!
			TS_glyph *Repha = Storage->GlyphSentinel.Next;
			if((Repha->UseClass == QOR_PP_TS_USE_SYLLABIC_CLASS_REPHA) ||
				(Repha->Flags & QOR_PP_TS_GLYPH_FLAG_RPHF))
			{
				TS_glyph *To = Repha->Next;
				for(;
						TSGlyphIsValid(Storage, To);
						To = To->Next)
				{
					// Microsoft says that rephas are reordered "after a following full base", which is needlessly vague.
					// Harfbuzz reorders them in front of the first post-base glyph.
					if(QOR_PP_TS__IN_SET64(To->UseClass, PostBaseSet) ||
						(!(To->Flags & QOR_PP_TS_GLYPH_FLAG_LIGATURE) &&
							QOR_PP_TS__IN_SET64(To->UseClass, HalantSet)))
					{
						break;
					}
				}

				QOR_PP_TS__DLLIST_REMOVE(Repha);
				QOR_PP_TS__DLLIST_INSERT_BEFORE(Repha, To);
			}

			{
				// Microsoft says that pre-base vowels and vowel modifiers should be reordered "before the base glyph
				// and, if present, before a pre-base glyph reordered via the 'pref' feature".
				// In practice, we tag 'pref'-generated glyphs with the VOWEL_PRE class so that they get reordered here.
				// Note that the final reordered glyphs end up backwards from their original order.
				TS_glyph *PreBaseVowels[16]; // @Robustness: How many vowels can there realistically be in a single cluster?
				size_t PreBaseVowelCount = 0;
				uint64_t SawBase = 0;
				for(TS_glyph *Glyph = Storage->GlyphSentinel.Prev;
						TSGlyphIsValid(Storage, Glyph);
						Glyph = Glyph->Prev)
				{
					SawBase |= QOR_PP_TS__IN_SET64(Glyph->UseClass, QOR_PP_TS__SET64((QOR_PP_TS_USE_SYLLABIC_CLASS_BASE)
																															(QOR_PP_TS_USE_SYLLABIC_CLASS_BASE_OTHER)
																															(QOR_PP_TS_USE_SYLLABIC_CLASS_BASE_NUM)));

					uint32_t Flags = Glyph->Flags;
					// Only accept the first glyphs produced by multiple substitutions.
					if(((Flags & QOR_PP_TS_GLYPH_FLAG_FIRST_IN_MULTIPLE_SUBSTITUTION) ||
							!(Flags & QOR_PP_TS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION)) &&
						(QOR_PP_TS__IN_SET64(Glyph->UseClass, QOR_PP_TS__SET64((QOR_PP_TS_USE_SYLLABIC_CLASS_VOWEL_PRE)
																												(QOR_PP_TS_USE_SYLLABIC_CLASS_VOWEL_MOD_PRE))) ||
							(Flags & QOR_PP_TS_GLYPH_FLAG_PREF)))
					{
						if(PreBaseVowelCount < QOR_PP_TS__ARRAY_LENGTH(PreBaseVowels))
						{
							PreBaseVowels[PreBaseVowelCount++] = Glyph;
						}
					}
					else if(!(Glyph->Flags & QOR_PP_TS_GLYPH_FLAG_LIGATURE) &&
									QOR_PP_TS__IN_SET64(Glyph->UseClass, HalantSet))
					{
						// Reordering stops at halants, apparently.
						// We want to write the vowels in the reverse order they appear in the glyph sequence.
						// Since we are iterating backwards, they already _are_ backwards in the PreBaseVowels array,
						// so there's no need to do anything.
						TS_glyph *InsertAfter = Glyph;
						QOR_PP_TS__FOR(PreBaseVowelIndex, 0, PreBaseVowelCount)
						{
							TS_glyph *PreBaseVowel = PreBaseVowels[PreBaseVowelIndex];

							QOR_PP_TS__DLLIST_REMOVE(PreBaseVowel);
							QOR_PP_TS__DLLIST_INSERT_AFTER(PreBaseVowel, InsertAfter);
							InsertAfter = PreBaseVowel;
						}
						PreBaseVowelCount = 0;

						// Valid bases only show up before halants.
						SawBase = 0;
					}
				}

				TS_glyph *DottedCircleInsertBefore = Storage->GlyphSentinel.Next;

				{ // Flush the rest of the vowels.
					TS_glyph *InsertAfter = (TS_glyph *)&Storage->GlyphSentinel;
					QOR_PP_TS__FOR(PreBaseVowelIndex, 0, PreBaseVowelCount)
					{
						TS_glyph *PreBaseVowel = PreBaseVowels[PreBaseVowelIndex];

						QOR_PP_TS__DLLIST_REMOVE(PreBaseVowel);
						QOR_PP_TS__DLLIST_INSERT_AFTER(PreBaseVowel, InsertAfter);

						InsertAfter = PreBaseVowel;
					}
				}

				if(Scratchpad->RealCluster && !SawBase && Config->DottedCircle.Id)
				{
					TS_glyph *DottedCircle = TSInsertGlyphBefore(Storage, DottedCircleInsertBefore, &Config->DottedCircle);
					if(!DottedCircle)
					{
						goto OutOfMemory;
					}

					DottedCircle->UserIdOrCodepointIndex = DottedCircleInsertBefore->UserIdOrCodepointIndex;
				}
			}
		} break;

		case QOR_PP_TS_SHAPER_MYANMAR:
		if(Scratchpad->RealCluster)
		{
			TS_glyph *BaseGlyph = (TS_glyph *)&Storage->GlyphSentinel;
			TS_glyph *First = BaseGlyph->Next;
			TS_glyph *Second = First->Next;
			TS_glyph *Third = Second->Next;
			TS_glyph *OnePastReph = First;

			size_t MinimumGlyphCount = 0;

			if(TSGlyphIsValid(Storage, First))
			{
				MinimumGlyphCount += 1;

				if(TSGlyphIsValid(Storage, Second))
				{
					MinimumGlyphCount += 1;

					if(TSGlyphIsValid(Storage, Third))
					{
						MinimumGlyphCount += 1;
					}
				}
			}

			if((MinimumGlyphCount == 3) &&
				(First->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_RA) &&
				(Second->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_ASAT) &&
				(Third->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_HALANT))
			{
				First->SyllabicPosition = QOR_PP_TS__SYLLABIC_POSITION_AFTER_MAIN;
				Second->SyllabicPosition = QOR_PP_TS__SYLLABIC_POSITION_AFTER_MAIN;
				Third->SyllabicPosition = QOR_PP_TS__SYLLABIC_POSITION_AFTER_MAIN;

				OnePastReph = Third->Next;
				BaseGlyph = First;
			}

			uint64_t BaseSet = QOR_PP_TS__SET64((QOR_PP_TS_INDIC_SYLLABIC_CLASS_CONSONANT)
																		(QOR_PP_TS_INDIC_SYLLABIC_CLASS_CONSONANT_WITH_STACKER)
																		(QOR_PP_TS_INDIC_SYLLABIC_CLASS_RA)
																		(QOR_PP_TS_INDIC_SYLLABIC_CLASS_VOWEL)
																		(QOR_PP_TS_INDIC_SYLLABIC_CLASS_PLACEHOLDER)
																		(QOR_PP_TS_INDIC_SYLLABIC_CLASS_DOTTED_CIRCLE));

			// Scan for a non-reph base glyph.
			for(TS_glyph *Glyph = OnePastReph;
					TSGlyphIsValid(Storage, Glyph);
					Glyph = Glyph->Next)
			{
				TS_indic_syllabic_class Class = Glyph->SyllabicClass;

				if(!TSGlyphIsValid(Storage, BaseGlyph) &&
					QOR_PP_TS__IN_SET64(Class, BaseSet))
				{
					BaseGlyph = Glyph;

					break;
				}
			}

			// Otherwise, reph can be the base.
			// @Cleanup: I'm pretty sure this is @Duplication with the reph check above.
			if(!TSGlyphIsValid(Storage, BaseGlyph) &&
				(OnePastReph != First))
			{
				BaseGlyph = First;
			}

			if(TSGlyphIsValid(Storage, BaseGlyph))
			{
				TSsyllabic_position LastPosition = QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE;
				TSsyllabic_position SectionPosition = QOR_PP_TS__SYLLABIC_POSITION_AFTER_MAIN;
				TS_glyph *LastPreBaseMatra = (TS_glyph *)&Storage->GlyphSentinel;
				for(TS_glyph *Glyph = BaseGlyph->Next;
						TSGlyphIsValid(Storage, Glyph);
						)
				{
					TS_glyph *Next = Glyph->Next; // Make sure we preserve the link when reversing.
					TSsyllabic_position Position = SectionPosition;

					switch(Glyph->SyllabicClass)
					{
					case QOR_PP_TS_INDIC_SYLLABIC_CLASS_MEDIAL_RA:
						Position = QOR_PP_TS__SYLLABIC_POSITION_PREBASE_CONSONANT;
						break;

					case QOR_PP_TS_INDIC_SYLLABIC_CLASS_VOWEL_PRE:
					{
						Position = QOR_PP_TS__SYLLABIC_POSITION_PREBASE_MATRA;

						// According to Unicode 15.0:
						// For combining characters placed to the left of a base character, the combining characters start from the base
						// character and are arranged leftward.
						// Since these guys will get reordered into being pre-base, we need to flip them.
						if(TSGlyphIsValid(Storage, LastPreBaseMatra))
						{
							TSDllistReverseSublist(LastPreBaseMatra, Glyph->Next);
						}
						else
						{
							// When we reverse, this will become the "last" pre-base matra again, so we only need to set it once.
							LastPreBaseMatra = Glyph;
						}
					} break;

					case QOR_PP_TS_INDIC_SYLLABIC_CLASS_VARIATION_SELECTOR:
						Position = LastPosition;
						break;

					case QOR_PP_TS_INDIC_SYLLABIC_CLASS_VOWEL_BELOW:
						if(Position == QOR_PP_TS__SYLLABIC_POSITION_AFTER_MAIN)
						{
							Position = QOR_PP_TS__SYLLABIC_POSITION_BELOWBASE_CONSONANT;
						}
						else if(Position == QOR_PP_TS__SYLLABIC_POSITION_BELOWBASE_CONSONANT)
						{
							Position = SectionPosition;
						}
						break;

					case QOR_PP_TS_INDIC_SYLLABIC_CLASS_VEDIC_SIGN:
						if(Position == QOR_PP_TS__SYLLABIC_POSITION_BELOWBASE_CONSONANT)
						{
							Position = QOR_PP_TS__SYLLABIC_POSITION_BEFORE_SUBJOINED;
						}
						break;
					}

					if((SectionPosition == QOR_PP_TS__SYLLABIC_POSITION_BELOWBASE_CONSONANT) && (Glyph->SyllabicClass == QOR_PP_TS_INDIC_SYLLABIC_CLASS_VEDIC_SIGN))
					{
						SectionPosition = QOR_PP_TS__SYLLABIC_POSITION_AFTER_SUBJOINED;
						Position = SectionPosition;
					}

					Glyph->SyllabicPosition = Position;
					LastPosition = Position;
					Glyph = Next;
				}
			}

			if(MinimumGlyphCount > 1)
			{
				QOR_PP_TS__DLLIST_SORT(Storage->GlyphSentinel.Next, (TS_glyph *)&Storage->GlyphSentinel, SyllabicPosition);

				#ifdef QOR_PP_TS_SANITY_CHECK
				{
					TS_glyph *Left = C->GlyphSentinel.Next;
					TS_glyph *Right = Left->Next;
					while(TSGlyphIsValid(C, Right))
					{
						TS_glyph *Next = Right->Next;

						QOR_PP_TS_ASSERT(Left->SyllabicPosition <= Right->SyllabicPosition);

						Left = Right;
						Right = Next;
					}
				}
				#endif
			}
		} break;
		}

		if(0)
		{
			OutOfMemory:;
			Scratchpad->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
		}
	}

}}//qor::textshaping
