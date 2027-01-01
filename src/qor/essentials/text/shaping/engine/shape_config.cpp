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

// doc: docs/src/qor/essentials/text/shaping/engine/shape_config.md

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
#include "../engine/glyph_storage.h"
#include "../core/allocator.h"
#include "../engine/cluster.h"
#include "../core/hash.h"
#include "../engine/shape_config.h"

namespace qor{ namespace textshaping{

	void TS_ShapeConfigUid(TS_shape_config *Config, TS_uid *Uid)
	{
		if(Config)
		{
			std::memcpy(Uid, &Config->Uid, sizeof(*Uid));
		}
		else
		{
			std::memset(Uid, 0, sizeof(*Uid));
		}
	}

	TS_shape_config *TSPlaceShapeConfig(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector, void *Memory, size_t *Size, TS_uid *Uid)
	{
		TS_shape_config *Result = 0;
		TSpointer_bump_allocator Bump = TSPointerBumpAllocator(Memory);

		if(TS_FontIsValid(Font))
		{
			TS_shape_config Config = QOR_PP_TS__ZERO;

			Result = TSPointerPushType(&Bump, TS_shape_config);

			Config.Font = Font;
			Config.Script = Script;

			TSgsub_gpos *ShapingTables[2] = {
				TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_GSUB, TSgsub_gpos),
				TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_GPOS, TSgsub_gpos),
			};

			TSgsub_gpos *Gsub = ShapingTables[0];

			size_t AxisCount;
			{
				int AxisCountS;
				int InstanceCount;
				TS_GetVariationInfo(Font, &AxisCountS, &InstanceCount);

				AxisCount = (size_t)AxisCountS;
			}

			int16_t VariationVectorNormalized[QOR_PP_TS__MAX_VARIATION_AXIS_COUNT];
			TS_NormalizeVariationVector(Font, VariationVector, VariationVectorNormalized);

			TSmurmur_state Murmur;
			TSMurmurBegin(&Murmur, 0xBfACB51B);

			{ // Initialize the hash with the full name of the font.
				uint64_t Blob64 = (uint64_t)Font->Blob;
				TSMurmurAbsorb(&Murmur, Blob64 & 0xFFFFFFFF);

				TSname *Name = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_NAME, TSname);
				if(Name)
				{
					TSname_record *Records = QOR_PP_TS__POINTER_AFTER(TSname_record, Name);
					char *StringBase = QOR_PP_TS__POINTER_OFFSET(char, Name, TSReadU16Unaligned(&Name->StringStorageOffset));

					size_t Offset = 0;
					size_t Length = 0;
					size_t Name_Count = TSReadU16Unaligned(&Name->Count);
					QOR_PP_TS__FOR(RecordIndex, 0, Name_Count)
					{
						TSname_record *Record = &Records[RecordIndex];

						if(TSReadU16Unaligned(&Record->PlatformId) == 3)
						{
							uint16_t Record_NameId = TSReadU16Unaligned(&Record->NameId);

							if((Record_NameId == 3) /* UID */ ||
								(Record_NameId == 4) /* If we can't find a UID, use the full name */)
							{
								Offset = TSReadU16Unaligned(&Record->StringOffset);
								Length = TSReadU16Unaligned(&Record->Length);

								break;
							}
						}
					}

					if(Length)
					{
						char *At = StringBase + Offset;
						size_t Left = Length;
						while(Left >= 4)
						{
							uint32_t Word = TSReadU32Unaligned((uint32_t *)At);

							TSMurmurAbsorb(&Murmur, Word);

							At += 4;
							Left -= 4;
						}

						if(Left)
						{
							uint32_t LastBytes = TSReadU32UnalignedEndOfBuffer(At, Left);
							TSMurmurAbsorb(&Murmur, LastBytes);
						}
					}
				}
			}

			// Find the appropriate language system in GSUB/GPOS.
			TSscript_properties *ScriptProperties = &TSScriptProperties[Script];
			int FoundScriptIsIndic3 = 0;

			QOR_PP_TS__FOR(ShapingTableIndex, 0, QOR_PP_TS_SHAPING_TABLE_COUNT)
			{
				TSgsub_gpos *ShapingTable = ShapingTables[ShapingTableIndex];

				if(ShapingTable)
				{
					TSscript_list *ScriptList = QOR_PP_TS__POINTER_OFFSET(TSscript_list, ShapingTable, TSReadU16Unaligned(&ShapingTable->ScriptListOffset));
					size_t ScriptList_Count = TSReadU16Unaligned(&ScriptList->Count);

					TSlangsys *ChosenLangsys = 0;
					uint32_t DesiredTag = ScriptProperties->Tag;
					uint32_t LatinFallbackTag = QOR_PP_TS_FOURCC('l', 'a', 't', 'n');

					QOR_PP_TS__FOR(ScriptIndex, 0, ScriptList_Count)
					{
						TSscript_pointer ThisScript = TSGetScript(ScriptList, ScriptIndex);
						uint32_t Tag = ThisScript.Tag;

						// The OpenType spec does not define or even mention "Indic3" scripts at all.
						// Nevertheless, Harfbuzz at least checks for '3' at the end of script tags, and, if one exists, they choose USE.
						bool Indic3 = (ThisScript.Tag >> 24) == '3';
						uint32_t MatchMask = Indic3 ? 0xFFFFFF : 0xFFFFFFFF;
						bool Default = (Tag == QOR_PP_TS_FOURCC('D', 'F', 'L', 'T')) | (Tag == QOR_PP_TS_FOURCC('d', 'f', 'l', 't'));
						bool PerfectMatch = !((Tag ^ DesiredTag) & MatchMask);
						if(!ScriptIndex || PerfectMatch || Default || (Tag == LatinFallbackTag))
						{
							TSlangsys *Langsys = TSGetDefaultLangsys(ThisScript.Script);
							QOR_PP_TS__FOR(LangsysIndex, 0, ThisScript.Script->Count)
							{
								TSlangsys_pointer LangsysPointer = TSGetLangsys(ThisScript.Script, LangsysIndex);

								if(LangsysPointer.Tag == Language)
								{
									Langsys = LangsysPointer.Langsys;

									break;
								}
							}

							// Only try the latin fallback if we don't find a DFLT tag.
							LatinFallbackTag = Default ? 0 : LatinFallbackTag;

							// It is tempting to try to look for another script if the one we want has no langsys.
							// However, it is possible for a script to purposefully have no langsys at all. In that case,
							// the shaper should not apply any GSUB features.
							// So, store the result _regardless_ of whether Langsys is null or not.
							ChosenLangsys = Langsys;
							if(ShapingTableIndex == QOR_PP_TS_SHAPING_TABLE_GSUB)
							{
								// Apparently, it is allowed to have script-specific GSUB tables, and a huge DFLT GPOS table.
								FoundScriptIsIndic3 = Indic3;
							}
							// And then get out if we found the appropriate script, even if the langsys is null!
							if(PerfectMatch)
							{
								break;
							}
						}
					}

					Config.Langsys[ShapingTableIndex] = ChosenLangsys;
				}
			}

			Config.Shaper = FoundScriptIsIndic3 ? (TS_shaper)QOR_PP_TS_SHAPER_USE : ScriptProperties->Shaper;
			Config.OpList = *TSShaperOpLists[Config.Shaper];

			TSMurmurAbsorb(&Murmur, Script);
			TSMurmurAbsorb(&Murmur, Config.Shaper);

			TSfeature_set ConfigFeatures = QOR_PP_TS__ZERO;
			QOR_PP_TS__FOR(StageIndex, 0, Config.OpList.FeatureStageCount)
			{
				TSfeature_stage *Stage = &Config.OpList.FeatureStages[StageIndex];

				QOR_PP_TS__FOR(WordIndex, 0, QOR_PP_TS__ARRAY_LENGTH(ConfigFeatures.Flags))
				{
					ConfigFeatures.Flags[WordIndex] |= Stage->Features.Flags[WordIndex];
				}
			}

			TSfeature *Rclt = 0;
			TSfeature_set SyllableFeatureSet = {{QOR_PP_TS__FEATURE_FLAG0(rphf) | QOR_PP_TS__FEATURE_FLAG0(blwf) | QOR_PP_TS__FEATURE_FLAG0(half) | QOR_PP_TS__FEATURE_FLAG0(pstf) | QOR_PP_TS__FEATURE_FLAG0(pref),
																							0, QOR_PP_TS__FEATURE_FLAG2(rclt) | QOR_PP_TS__FEATURE_FLAG2(locl), QOR_PP_TS__FEATURE_FLAG3(vatu)}};
			TSiterate_features IterateFeatures = TSIterateFeatures(&Config, QOR_PP_TS_SHAPING_TABLE_GSUB, SyllableFeatureSet);
			while(TSNextFeature(&IterateFeatures))
			{
				switch(IterateFeatures.CurrentFeatureTag)
				{
				case QOR_PP_TS_FEATURE_TAG_blwf: Config.Blwf = IterateFeatures.Feature; break;
				case QOR_PP_TS_FEATURE_TAG_pref: Config.Pref = IterateFeatures.Feature; break;
				case QOR_PP_TS_FEATURE_TAG_pstf: Config.Pstf = IterateFeatures.Feature; break;
				case QOR_PP_TS_FEATURE_TAG_locl: Config.Locl = IterateFeatures.Feature; break;
				case QOR_PP_TS_FEATURE_TAG_rphf: Config.Rphf = IterateFeatures.Feature; break;
				case QOR_PP_TS_FEATURE_TAG_half: Config.Half = IterateFeatures.Feature; break;
				case QOR_PP_TS_FEATURE_TAG_vatu: Config.Vatu = IterateFeatures.Feature; break;
				case QOR_PP_TS_FEATURE_TAG_rclt: Rclt = IterateFeatures.Feature; break;
				}
			}

			if((Config.Shaper == QOR_PP_TS_SHAPER_ARABIC) && !Rclt)
			{
				Config.OpList = TSOpList_ArabicNoRclt;
			}

			uint64_t IndicScriptProperties = TSIndicScriptProperties[TSIndicScriptFromScript(Config.Script)];

			if(TSIndicScriptProperties_ViramaCodepoint(IndicScriptProperties))
			{
				TS_shape_scratchpad DummyScratchpad = QOR_PP_TS__ZERO;
				TS_glyph_storage DummyStorage = QOR_PP_TS__ZERO;
				QOR_PP_TS__DLLIST_SENTINEL_INIT(&DummyStorage.GlyphSentinel);
				QOR_PP_TS__DLLIST_SENTINEL_INIT(&DummyStorage.FreeGlyphSentinel);

				// Bake the locl-ized virama.
				TS_glyph Virama = TS_CodepointToGlyph(Font, (int)TSIndicScriptProperties_ViramaCodepoint(IndicScriptProperties), 0, 0);
				Config.Virama = TSSubstitute1(&DummyScratchpad, &Config, &DummyStorage, TSGetLookupList(Gsub), Config.Locl, QOR_PP_TS__SKIP_FLAG_ZWNJ | QOR_PP_TS__SKIP_FLAG_ZWJ, &Virama);
			}

			if((Config.Script == QOR_PP_TS_SCRIPT_THAI) || (Config.Script == QOR_PP_TS_SCRIPT_LAO))
			{
				uint32_t NikhahitCodepoint = (Config.Script == QOR_PP_TS_SCRIPT_THAI) ? 0xE4D : 0xECD;
				uint32_t SaraAaCodepoint = (Config.Script == QOR_PP_TS_SCRIPT_THAI) ? 0xE32 : 0xEB2;
				Config.Nikhahit = TS_CodepointToGlyph(Font, (int)NikhahitCodepoint, 0, 0);
				Config.SaraAa = TS_CodepointToGlyph(Font, (int)SaraAaCodepoint, 0, 0);
			}

			Config.DottedCircle = TS_CodepointToGlyph(Font, 0x25CC, 0, 0);
			Config.Whitespace = TS_CodepointToGlyph(Font, ' ', 0, 0);

			uint16_t *FeatureStageFirstLookupIndices = TSPointerPushArray(&Bump, uint16_t, Config.OpList.FeatureStageCount + 1);
			if(Memory)
			{
				QOR_PP_TS__FOR(FeatureStageIndex, 0, Config.OpList.FeatureStageCount + 1)
				{
					FeatureStageFirstLookupIndices[FeatureStageIndex] = 0;
				}
			}

			if(ShapingTables[QOR_PP_TS_SHAPING_TABLE_GSUB] || ShapingTables[QOR_PP_TS_SHAPING_TABLE_GPOS])
			{ // Initialize sequential lookups.
				size_t GlyphCount = Font->Blob->GlyphCount;

				uint32_t *GlyphLookupMatrix = QOR_PP_TS__POINTER_OFFSET(uint32_t, Font->Blob, Font->Blob->GlyphLookupMatrixOffsetFromStartOfFile);
				size_t GposLookupIndexOffset = Font->Blob->GposLookupIndexOffset;

				TSsequential_lookup *SequentialLookups = 0;
				uint32_t *IdSequentialLookupMatrix = 0;
				size_t SequentialLookupCount = 0;

				QOR_PP_TS__FOR(Iter, 0, 2)
				{
					size_t ThisSequentialLookupCount = 0;
					size_t FeatureStageIndex = 0;

					QOR_PP_TS__FOR(OpIndex, 0, Config.OpList.OpCount)
					{
						TSop_kind Op = Config.OpList.Ops[OpIndex];
						bool UserFeaturesAllowed = QOR_PP_TS__IN_SET(Op, QOR_PP_TS__SET32((QOR_PP_TS__OP_KIND_GSUB_FEATURES_WITH_USER)
																																				(QOR_PP_TS__OP_KIND_GPOS_FEATURES)));

						if(QOR_PP_TS__IN_SET(Op, QOR_PP_TS__SET32((QOR_PP_TS__OP_KIND_GSUB_FEATURES)
																						(QOR_PP_TS__OP_KIND_GSUB_FEATURES_WITH_USER)
																						(QOR_PP_TS__OP_KIND_GPOS_FEATURES))))
						{
							TSfeature_stage *FeatureStage = &Config.OpList.FeatureStages[FeatureStageIndex];
							TS_shaping_table ShapingTable = (TS_shaping_table)((Op == QOR_PP_TS__OP_KIND_GPOS_FEATURES) ? QOR_PP_TS_SHAPING_TABLE_GPOS : QOR_PP_TS_SHAPING_TABLE_GSUB);
							TSgsub_gpos *GsubGpos = ShapingTables[ShapingTable];
							TSlangsys *Langsys = Config.Langsys[ShapingTable];
							size_t BakedFeatureLookupIndexCount = 0;

							TSbaked_feature BakedFeatures[QOR_PP_TS_MAX_SIMULTANEOUS_FEATURES];
							uint16_t BakedFeatureLookupIndicesRead[QOR_PP_TS_MAX_SIMULTANEOUS_FEATURES];

							if(GsubGpos && Langsys)
							{
								TSfeature_list *FeatureList = QOR_PP_TS__POINTER_OFFSET(TSfeature_list, GsubGpos, TSReadU16Unaligned(&GsubGpos->FeatureListOffset));
								uint16_t *FeatureIndices = QOR_PP_TS__POINTER_AFTER(uint16_t, Langsys);
								TSfeature_variations *FeatureVariations = 0;

								if((TSReadU16Unaligned(&GsubGpos->Minor) == 1) &&
									TSReadU32Unaligned(&GsubGpos->FeatureVariationsOffset) &&
									VariationVector &&
									(AxisCount < QOR_PP_TS__MAX_VARIATION_AXIS_COUNT))
								{
									FeatureVariations = QOR_PP_TS__POINTER_OFFSET(TSfeature_variations, GsubGpos, TSReadU32Unaligned(&GsubGpos->FeatureVariationsOffset));
								}

								size_t Langsys_FeatureIndexCount = TSReadU16Unaligned(&Langsys->FeatureIndexCount);
								size_t BakedFeatureCount = 0;

								QOR_PP_TS__FOR(FeatureIndexIndex, 0, Langsys_FeatureIndexCount)
								{
									size_t FeatureIndex = TSReadU16Unaligned(&FeatureIndices[FeatureIndexIndex]);
									TSfeature_pointer Feature = TSGetFeature(FeatureList, FeatureIndex);

									if(FeatureVariations)
									{
										// Substitute features.
										// @Speed: This is N-squared and omega slow!
										TSfeature_variation_record *VariationRecords = QOR_PP_TS__POINTER_AFTER(TSfeature_variation_record, FeatureVariations);
										size_t FeatureVariations_RecordCount = TSReadU32Unaligned(&FeatureVariations->RecordCount);

										QOR_PP_TS__FOR(VariationIndex, 0, FeatureVariations_RecordCount)
										{
											TSfeature_variation_record *VariationRecord = &VariationRecords[VariationIndex];
											TScondition_set *ConditionSet = QOR_PP_TS__POINTER_OFFSET(TScondition_set, FeatureVariations, TSReadU32Unaligned(&VariationRecord->ConditionSetOffset));
											uint32_t *ConditionOffsets = QOR_PP_TS__POINTER_AFTER(uint32_t, ConditionSet);
											size_t ConditionSet_Count = TSReadU16Unaligned(&ConditionSet->Count);

											QOR_PP_TS__FOR(ConditionIndex, 0, ConditionSet_Count)
											{
												TScondition_1 *Condition = QOR_PP_TS__POINTER_OFFSET(TScondition_1, ConditionSet, TSReadU32Unaligned(&ConditionOffsets[ConditionIndex]));
												size_t Condition_AxisIndex = TSReadU16Unaligned(&Condition->AxisIndex);

												if(Condition_AxisIndex < AxisCount)
												{
													int16_t Input = VariationVectorNormalized[Condition_AxisIndex];

													if((Input >= TSReadS16Unaligned(&Condition->FilterRangeMinValue)) &&
														(Input <= TSReadS16Unaligned(&Condition->FilterRangeMaxValue)))
													{
														TSfeature_table_substitution *FeatureTableSubstitution = QOR_PP_TS__POINTER_OFFSET(TSfeature_table_substitution, FeatureVariations, TSReadU32Unaligned(&VariationRecord->FeatureTableSubstitutionOffset));
														TSfeature_table_substitution_record *SubstitutionRecords = QOR_PP_TS__POINTER_AFTER(TSfeature_table_substitution_record, FeatureTableSubstitution);
														size_t FeatureTableSubstitution_Count = TSReadU16Unaligned(&FeatureTableSubstitution->Count);

														QOR_PP_TS__FOR(SubstitutionRecordIndex, 0, FeatureTableSubstitution_Count)
														{
															TSfeature_table_substitution_record *SubstitutionRecord = &SubstitutionRecords[SubstitutionRecordIndex];
															size_t SubstitutionRecord_FeatureIndex = TSReadU16Unaligned(&SubstitutionRecord->FeatureIndex);

															if(SubstitutionRecord_FeatureIndex == FeatureIndex)
															{
																TSfeature *SubstitutingFeature = QOR_PP_TS__POINTER_OFFSET(TSfeature, FeatureTableSubstitution, TSReadU32Unaligned(&SubstitutionRecord->AlternateFeatureOffset));

																Feature.Feature = SubstitutingFeature;

																break;
															}
															else if(SubstitutionRecord_FeatureIndex > FeatureIndex)
															{
																break;
															}
														}
													}
												}
											}
										}
									}

									uint32_t FeatureId = TSFeatureTagToId(Feature.Tag);
									// We add all features indiscriminately for ops that might incorporate user features.
									size_t Feature_LookupIndexCount = TSReadU16Unaligned(&Feature.Feature->LookupIndexCount);
									if(Feature_LookupIndexCount &&
										// We add "all" features to user feature stages, except for features that are a default part of the shaper.
										// If a user asks for a default feature explicitly, it is unclear whether it should be applied now or in its
										// default stage.
										// Leaving the feature in its default stage seems like the better thing to do, because, supposedly, these features
										// will have been designed to apply at a specific point in the pipeline, and moving them makes little sense.
										((UserFeaturesAllowed &&
											!TSContainsFeature(&ConfigFeatures, FeatureId)) ||
											TSContainsFeature(&FeatureStage->Features, FeatureId)))
									{
										TSbaked_feature BakedFeature = QOR_PP_TS__ZERO;
										BakedFeature.FeatureTag = Feature.Tag;
										BakedFeature.FeatureId = FeatureId;
										// CAREFUL: We use SkipFlags as a temporary index until the end of the stage.
										BakedFeature.SkipFlags = TSSkipFlags(ShapingTable, BakedFeature.FeatureId, Config.Shaper);
										BakedFeature.Count = (uint32_t)Feature_LookupIndexCount;
										// These point directly into the file.
										BakedFeature.Indices = QOR_PP_TS__POINTER_AFTER(uint16_t, Feature.Feature);

										// For Myanmar, we could try and tag glyphs depending on their Indic properties in BeginCluster, just like we do for
										// Indic scripts.
										// However, Harfbuzz does _not_ do this, so it seems like a bunch of work that would, at best, make us diverge from
										// Harfbuzz more often.
										if((Config.Shaper != QOR_PP_TS_SHAPER_MYANMAR) && (FeatureId >= 1) && (FeatureId <= 32))
										{
											// These must properly map QOR_PP_TS__FEATURE_ID to TS_glyph_flags!
											BakedFeature.GlyphFilter = (1u << (FeatureId - 1)) & QOR_PP_TS__GLYPH_FEATURE_MASK;
										}

										BakedFeatures[BakedFeatureCount] = BakedFeature;

										BakedFeatureCount += 1;
										BakedFeatureLookupIndexCount += BakedFeature.Count;

										if(BakedFeatureCount >= QOR_PP_TS_MAX_SIMULTANEOUS_FEATURES)
										{
											break;
										}
									}
								}

								QOR_PP_TS__FOR(BakedFeatureIndex, 0, BakedFeatureCount)
								{
									BakedFeatureLookupIndicesRead[BakedFeatureIndex] = 0;
								}

								uint16_t LastLowestLookupIndex = 0xFFFF;
								size_t BakedFeatureLookupIndicesLeft = BakedFeatureLookupIndexCount;
								while(BakedFeatureLookupIndicesLeft)
								{
									uint16_t LowestLookupIndex = 0xFFFF;

									QOR_PP_TS__FOR(BakedFeatureIndex, 0, BakedFeatureCount)
									{
										TSbaked_feature *BakedFeature = &BakedFeatures[BakedFeatureIndex];
										size_t LookupIndicesRead = BakedFeatureLookupIndicesRead[BakedFeatureIndex];

										if(LookupIndicesRead < BakedFeature->Count)
										{
											uint16_t NextIndex = TSReadU16Unaligned(&BakedFeature->Indices[LookupIndicesRead]);

											if(NextIndex < LowestLookupIndex)
											{
												LowestLookupIndex = NextIndex;
											}
										}
									}

									// Handle the case where a single lookup is part of multiple features.
									uint32_t GlyphFilter = 0;
									uint32_t SkipFlags = 0;
									bool DefaultEnabled = 0;
									QOR_PP_TS__FOR(BakedFeatureIndex, 0, BakedFeatureCount)
									{
										TSbaked_feature *BakedFeature = &BakedFeatures[BakedFeatureIndex];
										size_t LookupIndicesRead = BakedFeatureLookupIndicesRead[BakedFeatureIndex];

										if(LookupIndicesRead < BakedFeature->Count)
										{
											uint16_t NextIndex = TSReadU16Unaligned(&BakedFeature->Indices[LookupIndicesRead]);

											if(NextIndex == LowestLookupIndex)
											{
												GlyphFilter |= BakedFeature->GlyphFilter;
												SkipFlags |= BakedFeature->SkipFlags;

												BakedFeatureLookupIndicesRead[BakedFeatureIndex] += 1;
												BakedFeatureLookupIndicesLeft -= 1;

												if(TSContainsFeature(&FeatureStage->Features, BakedFeature->FeatureId))
												{
													DefaultEnabled = 1;
												}
											}
										}
									}

									if(LowestLookupIndex != LastLowestLookupIndex)
									{
										if(Iter && Memory && DefaultEnabled)
										{
											size_t FlatLookupIndex = (ShapingTable == QOR_PP_TS_SHAPING_TABLE_GSUB) ? LowestLookupIndex : (LowestLookupIndex + GposLookupIndexOffset);
											QOR_PP_TS__FOR(GlyphIndex, 0, GlyphCount)
											{
												TSmatrix_index MatrixIndex = TSGlyphLookupMatrixIndex(FlatLookupIndex, GlyphIndex, GlyphCount);
												if(GlyphLookupMatrix[MatrixIndex.WordIndex] & (1u << MatrixIndex.BitIndex))
												{
													TSmatrix_index SequentialMatrixIndex = TSIdSequentialLookupMatrixIndex(ThisSequentialLookupCount, GlyphIndex, SequentialLookupCount);
													IdSequentialLookupMatrix[SequentialMatrixIndex.WordIndex] |= 1u << SequentialMatrixIndex.BitIndex;
												}
											}
										}

										if(!Iter)
										{
											ThisSequentialLookupCount += 1;

											TSMurmurAbsorb(&Murmur, GlyphFilter);
											TSMurmurAbsorb(&Murmur, SkipFlags);
											TSMurmurAbsorb(&Murmur, LowestLookupIndex);
										}
										else
										{
											TSsequential_lookup *SequentialLookup = &SequentialLookups[ThisSequentialLookupCount++];
											if(Memory)
											{
												SequentialLookup->GlyphFilter = GlyphFilter;
												SequentialLookup->SkipFlags = SkipFlags;
												SequentialLookup->LookupIndex = LowestLookupIndex;
											}
										}
									}

									LastLowestLookupIndex = LowestLookupIndex;
								}
							}

							if(!Iter)
							{
								TSMurmurAbsorb(&Murmur, (uint32_t)ThisSequentialLookupCount);
							}
							else if(Memory)
							{
								FeatureStageFirstLookupIndices[FeatureStageIndex + 1] = (uint16_t)ThisSequentialLookupCount;
							}

							QOR_PP_TS_ASSERT(FeatureStageIndex < Config.OpList.FeatureStageCount);
							FeatureStageIndex += 1;
						}
					}

					if(!Iter)
					{
						// We have the sequential lookup count. We can allocate our stuff.
						SequentialLookupCount = ThisSequentialLookupCount;
						SequentialLookups = TSPointerPushArray(&Bump, TSsequential_lookup, SequentialLookupCount);

						size_t LastSequentialLookupIndex = 0;
						if(SequentialLookupCount)
						{
							LastSequentialLookupIndex = SequentialLookupCount - 1;
						}
						size_t LastGlyphIndex = 0;
						if(GlyphCount)
						{
							LastGlyphIndex = GlyphCount - 1;
						}

						TSmatrix_index LastMatrixIndex = TSIdSequentialLookupMatrixIndex(LastSequentialLookupIndex, LastGlyphIndex, SequentialLookupCount);
						size_t IdSequentialLookupMatrixSizeInWords = LastMatrixIndex.WordIndex + 1;
						size_t IdSequentialLookupMatrixSizeInBytes = sizeof(uint32_t) * IdSequentialLookupMatrixSizeInWords;
						IdSequentialLookupMatrix = (uint32_t *)TSPointerPush(&Bump, IdSequentialLookupMatrixSizeInBytes, std::alignment_of<uint32_t>::value);
						if(Memory)
						{
							std::memset(IdSequentialLookupMatrix, 0, IdSequentialLookupMatrixSizeInBytes);
						}
					}
				}

				Config.OffsetToSequentialLookups = QOR_PP_TS__POINTER_DIFF32(SequentialLookups, Result);
				Config.OffsetToIdSequentialLookupMatrix = QOR_PP_TS__POINTER_DIFF32(IdSequentialLookupMatrix, Result);
				Config.GlyphCount = Font->Blob->GlyphCount;
				Config.LookupCount = Font->Blob->LookupCount;
			}

			Config.OffsetToFeatureStageFirstLookupIndices = QOR_PP_TS__POINTER_DIFF32(FeatureStageFirstLookupIndices, Result);
			Config.Uid.Data[0] = TSMurmurFinalize(&Murmur);

			if(Memory)
			{
				Config.SizeNotCountingAlignment = (uint32_t)(Bump.At - (size_t)Result);
				*Result = Config;
			}

			if(Uid)
			{
				std::memcpy(Uid, &Config.Uid, sizeof(*Uid));
			}
		}

		if(!Memory)
		{
			// We add the align, just to make sure we can accept any incoming pointer.
			*Size = ((Bump.At - (size_t)(void *)Memory) + std::alignment_of<TS_shape_config>::value);

			Result = 0;
		}

		return Result;
	}

	int TS_SizeOfShapeConfig2(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector)
	{
		size_t Size;
		TSPlaceShapeConfig(Font, Script, Language, VariationVector, 0, &Size, 0);

		return (int)Size;
	}

	int TS_SizeOfShapeConfig(TS_font *Font, TS_script Script, TS_language Language)
	{
		return TS_SizeOfShapeConfig2(Font, Script, Language, 0);
	}

	TS_shape_config *TS_PlaceShapeConfig2(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector, void *Memory, TS_uid *Uid)
	{
		size_t Size;
		TS_shape_config *Result = TSPlaceShapeConfig(Font, Script, Language, VariationVector, Memory, &Size, Uid);
		return Result;
	}

	TS_shape_config *TS_PlaceShapeConfig(TS_font *Font, TS_script Script, TS_language Language, void *Memory)
	{
		return TS_PlaceShapeConfig2(Font, Script, Language, 0, Memory, 0);
	}

	TS_shape_config *TS_CreateShapeConfig2(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector, TS_allocator_function *Allocator, void *AllocatorData, TS_uid *Uid)
	{
		if(!Allocator)
		{
			// D4: non-QOR allocation. Default allocator fallback; see shaping/status.md.
			Allocator = TSDefaultAllocator;
		}

		size_t Size;
		TSPlaceShapeConfig(Font, Script, Language, VariationVector, 0, &Size, Uid);
		TS_shape_config *Result = TSPlaceShapeConfig(Font, Script, Language, VariationVector, TSAllocatorAllocate(Allocator, AllocatorData, Size), &Size, Uid);
		if(Result)
		{
			Result->Allocator = Allocator;
			Result->AllocatorData = AllocatorData;
		}

		return Result;
	}

	TS_shape_config *TS_CreateShapeConfig(TS_font *Font, TS_script Script, TS_language Language, TS_allocator_function *Allocator, void *AllocatorData)
	{
		return TS_CreateShapeConfig2(Font, Script, Language, 0, Allocator, AllocatorData, 0);
	}

	void TS_DestroyShapeConfig(TS_shape_config *Config)
	{
		if(Config && Config->Allocator)
		{
			TSAllocatorFree(Config->Allocator, Config->AllocatorData, Config);
		}
	}

	TS_shape_config *TS_CompressShapeConfig(TS_shape_config *Config, void *ScratchMemory, void *OutputMemory, int OutputCapacity, int *OutputSize)
	{
		TS_shape_config *Result = 0;

		if(Config &&
			!Config->BytesPerMatrixBlockIndex &&
			OutputMemory &&
			(OutputCapacity > 0) &&
			ScratchMemory)
		{
			size_t GlyphCount = Config->GlyphCount;
			size_t SequentialLookupCount = TSSequentialLookupCount(Config);
			size_t WordsPerRow = TSMatrixWordsPerRow(SequentialLookupCount);
			size_t MatrixWordCount = GlyphCount * WordsPerRow;
			size_t FeatureStageCount = Config->OpList.FeatureStageCount;
			uint32_t *Matrix = TSshape_config_IdSequentialLookupMatrix(Config);

			if(MatrixWordCount)
			{
				enum {
					WordsPerBlock = 1 << QOR_PP_TS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK,
					BytesPerBlock = WordsPerBlock * sizeof(uint32_t)
				};

				size_t BlockCount = ((MatrixWordCount + WordsPerBlock - 1) >> QOR_PP_TS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK);

				// The matrix does not have to end on a block boundary, so the last block is deduplicated from a zero-padded copy.
				uint32_t LastBlock[WordsPerBlock] = QOR_PP_TS__ZERO;
				if(BlockCount)
				{
					size_t LastBlockFirstWord = (BlockCount - 1) << QOR_PP_TS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK;
					std::memcpy(LastBlock, Matrix + LastBlockFirstWord, (MatrixWordCount - LastBlockFirstWord) * sizeof(uint32_t));
				}

				size_t UniqueBlockIndexCapacity = 16;
				while(UniqueBlockIndexCapacity < BlockCount * 2)
				{
					UniqueBlockIndexCapacity *= 2;
				}
				uint32_t *UniqueBlockIndicesPlusOne = (uint32_t *)ScratchMemory;
				uint32_t *BlockEquivalenceClasses = UniqueBlockIndicesPlusOne + UniqueBlockIndexCapacity;

				size_t DistinctCount = 0;
				size_t BlockIndexCount = BlockCount;

				{ // TSDedup(&Dedup, (uint8_t *)Matrix, BlockCount, BytesPerBlock, (uint8_t *)LastBlock);
					std::memset(UniqueBlockIndicesPlusOne, 0, sizeof(uint32_t) * UniqueBlockIndexCapacity);

					size_t UniqueIndexMask = UniqueBlockIndexCapacity - 1;

					QOR_PP_TS__FOR(BlockIndex, 0, BlockCount)
					{
						uint8_t *Block = ((BlockIndex + 1) == BlockCount) ? (uint8_t *)LastBlock : ((uint8_t *)Matrix + BlockIndex * BytesPerBlock);
						size_t Lookup = TSHashBytes(Block, BytesPerBlock) & UniqueIndexMask;

						for(;;)
						{
							size_t UniqueBlockIndexPlusOne = UniqueBlockIndicesPlusOne[Lookup];

							if(!UniqueBlockIndexPlusOne)
							{
								UniqueBlockIndicesPlusOne[Lookup] = (uint32_t)(BlockIndex + 1);
								BlockEquivalenceClasses[BlockIndex] = (uint32_t)DistinctCount++;

								break;
							}

							// Slots only ever hold items before this one, so UniqueBlockIndexPlusOne - 1 is never the last item.
							size_t FirstIndex = UniqueBlockIndexPlusOne - 1;
							if(TSBytesEqual((uint8_t *)Matrix + FirstIndex * BytesPerBlock, Block, BytesPerBlock))
							{
								BlockEquivalenceClasses[BlockIndex] = BlockEquivalenceClasses[FirstIndex];

								break;
							}

							Lookup = (Lookup + 1) & UniqueIndexMask;
						}
					}

					// Accesses >= Count use the last value, so we can trim all duplicated last values.
					while((BlockIndexCount > 1) &&
								(BlockEquivalenceClasses[BlockIndexCount - 1] == BlockEquivalenceClasses[BlockIndexCount - 2]))
					{
						BlockIndexCount -= 1;
					}
				}

				// size_t ScratchSize = sizeof(uint32_t) * (Dedup.SlotCount + 2 * BlockCount);


				size_t DataWordCount = (DistinctCount << QOR_PP_TS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK);
				size_t BytesPerBlockIndex = 4;
				if(DistinctCount <= 0x10000)
				{
					if(DistinctCount <= 0x100)
					{
						BytesPerBlockIndex = 1;
					}
					else
					{
						BytesPerBlockIndex = 2;
					}
				}

				TS_shape_config NewConfig = *Config;
				NewConfig.Allocator = 0;
				NewConfig.AllocatorData = 0;

				TSpointer_bump_allocator Bump = TSPointerBumpAllocator(OutputMemory);
				Result = TSPointerPushType(&Bump, TS_shape_config);
				uint16_t *FeatureStageFirstLookupIndices = TSPointerPushArray(&Bump, uint16_t, FeatureStageCount + 1);
				TSsequential_lookup *SequentialLookups = TSPointerPushArray(&Bump, TSsequential_lookup, SequentialLookupCount);
				uint32_t *DedupedBlocks = TSPointerPushArray(&Bump, uint32_t, DataWordCount);
				void *BlockEquivalenceClassesPacked = TSPointerPush(&Bump, BlockIndexCount * BytesPerBlockIndex, BytesPerBlockIndex ? BytesPerBlockIndex : 1);

				NewConfig.OffsetToFeatureStageFirstLookupIndices = QOR_PP_TS__POINTER_DIFF32(FeatureStageFirstLookupIndices, Result);
				NewConfig.OffsetToSequentialLookups = QOR_PP_TS__POINTER_DIFF32(SequentialLookups, Result);
				NewConfig.OffsetToIdSequentialLookupMatrix = QOR_PP_TS__POINTER_DIFF32(DedupedBlocks, Result);
				NewConfig.OffsetToMatrixBlockEquivalenceClassesPacked = QOR_PP_TS__POINTER_DIFF32(BlockEquivalenceClassesPacked, Result);
				NewConfig.BytesPerMatrixBlockIndex = (uint32_t)BytesPerBlockIndex;
				NewConfig.MatrixBlockEquivalenceClassCount = (uint32_t)BlockIndexCount;
				NewConfig.SizeNotCountingAlignment = (uint32_t)(Bump.At - (size_t)Result);

				if(OutputMemory &&
					((Bump.At - (size_t)OutputMemory) <= (size_t)OutputCapacity))
				{
					std::memcpy(FeatureStageFirstLookupIndices, TSshape_config_FeatureStageFirstLookupIndices(Config), sizeof(uint16_t) * (FeatureStageCount + 1));
					std::memcpy(SequentialLookups, TSshape_config_SequentialLookups(Config), sizeof(TSsequential_lookup) * SequentialLookupCount);

					if(MatrixWordCount)
					{
						size_t EquivalenceClassToWrite = 0;
						QOR_PP_TS__FOR(BlockIndex, 0, BlockIndexCount)
						{
							size_t EquivalenceClass = BlockEquivalenceClasses[BlockIndex];

							if(BytesPerBlockIndex == 1)
							{
								((uint8_t *)BlockEquivalenceClassesPacked)[BlockIndex] = (uint8_t)EquivalenceClass;
							}
							else if(BytesPerBlockIndex == 2)
							{
								((uint16_t *)BlockEquivalenceClassesPacked)[BlockIndex] = (uint16_t)EquivalenceClass;
							}
							else
							{
								((uint32_t *)BlockEquivalenceClassesPacked)[BlockIndex] = (uint32_t)EquivalenceClass;
							}

							if(EquivalenceClass == EquivalenceClassToWrite)
							{
								uint32_t *From = ((BlockIndex + 1) == BlockCount) ? LastBlock : (Matrix + (BlockIndex << QOR_PP_TS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK));
								uint32_t *To = DedupedBlocks + (EquivalenceClass << QOR_PP_TS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK);
								std::memcpy(To, From, BytesPerBlock);

								EquivalenceClassToWrite += 1;
							}
						}
					}
					else
					{
						std::memcpy(DedupedBlocks, Matrix, DataWordCount * sizeof(uint32_t));
					}

					*Result = NewConfig;
					*OutputSize = (int)((Bump.At - (size_t)OutputMemory) + std::alignment_of<TS_shape_config>::value);
				}
				else
				{
					Result = 0;
					*OutputSize = 0;
				}
			}
		}

		return Result;
	}

	void TS_CompressShapeConfigBufferSizes(TS_shape_config *Config, int *MaximumOutputSize_, int *ScratchSize_)
	{
		int MaximumOutputSize = 0;
		int ScratchSize = 0;

		if(Config)
		{
			size_t GlyphCount = Config->GlyphCount;
			size_t SequentialLookupCount = TSSequentialLookupCount(Config);
			size_t WordsPerRow = TSMatrixWordsPerRow(SequentialLookupCount);
			size_t MatrixWordCount = GlyphCount * WordsPerRow;
			enum {WordsPerBlock = 1 << QOR_PP_TS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK};
			size_t BlockCount = ((MatrixWordCount + WordsPerBlock - 1) >> QOR_PP_TS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK);

			size_t UniqueBlockIndexCapacity = 16;
			while(UniqueBlockIndexCapacity < (BlockCount * 2))
			{
				UniqueBlockIndexCapacity *= 2;
			}

			MaximumOutputSize = (int)(Config->SizeNotCountingAlignment + 7);
			ScratchSize = (int)(sizeof(uint32_t) * (UniqueBlockIndexCapacity + BlockCount));
		}

		if(MaximumOutputSize_)
		{
			*MaximumOutputSize_ = MaximumOutputSize;
		}
		if(ScratchSize_)
		{
			*ScratchSize_ = ScratchSize;
		}
	}

}}//qor::textshaping