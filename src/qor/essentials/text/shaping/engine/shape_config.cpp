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

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../segment/classification.h"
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

void kbts_ShapeConfigUid(kbts_shape_config *Config, kbts_uid *Uid)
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

kbts_shape_config *kbts__PlaceShapeConfig(kbts_font *Font, kbts_script Script, kbts_language Language, float *VariationVector, void *Memory, kbts_un *Size, kbts_uid *Uid)
{
  kbts_shape_config *Result = 0;
  kbts__pointer_bump_allocator Bump = kbts__PointerBumpAllocator(Memory);

  if(kbts_FontIsValid(Font))
  {
    kbts_shape_config Config = KBTS__ZERO;

    Result = kbts__PointerPushType(&Bump, kbts_shape_config);

    Config.Font = Font;
    Config.Script = Script;

    kbts__gsub_gpos *ShapingTables[2] = {
      kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_GSUB, kbts__gsub_gpos),
      kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_GPOS, kbts__gsub_gpos),
    };

    kbts__gsub_gpos *Gsub = ShapingTables[0];

    kbts_un AxisCount;
    {
      int AxisCountS;
      int InstanceCount;
      kbts_GetVariationInfo(Font, &AxisCountS, &InstanceCount);

      AxisCount = (kbts_un)AxisCountS;
    }

    kbts_s16 VariationVectorNormalized[KBTS__MAX_VARIATION_AXIS_COUNT];
    kbts_NormalizeVariationVector(Font, VariationVector, VariationVectorNormalized);

    kbts__murmur_state Murmur;
    kbts__MurmurBegin(&Murmur, 0xBfACB51B);

    { // Initialize the hash with the full name of the font.
      kbts_u64 Blob64 = (kbts_u64)Font->Blob;
      kbts__MurmurAbsorb(&Murmur, Blob64 & 0xFFFFFFFF);

      kbts__name *Name = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_NAME, kbts__name);
      if(Name)
      {
        kbts__name_record *Records = KBTS__POINTER_AFTER(kbts__name_record, Name);
        char *StringBase = KBTS__POINTER_OFFSET(char, Name, kbts__ReadU16Unaligned(&Name->StringStorageOffset));

        kbts_un Offset = 0;
        kbts_un Length = 0;
        kbts_un Name_Count = kbts__ReadU16Unaligned(&Name->Count);
        KBTS__FOR(RecordIndex, 0, Name_Count)
        {
          kbts__name_record *Record = &Records[RecordIndex];

          if(kbts__ReadU16Unaligned(&Record->PlatformId) == 3)
          {
            kbts_u16 Record_NameId = kbts__ReadU16Unaligned(&Record->NameId);

            if((Record_NameId == 3) /* UID */ ||
               (Record_NameId == 4) /* If we can't find a UID, use the full name */)
            {
              Offset = kbts__ReadU16Unaligned(&Record->StringOffset);
              Length = kbts__ReadU16Unaligned(&Record->Length);

              break;
            }
          }
        }

        if(Length)
        {
          char *At = StringBase + Offset;
          kbts_un Left = Length;
          while(Left >= 4)
          {
            kbts_u32 Word = kbts__ReadU32Unaligned((kbts_u32 *)At);

            kbts__MurmurAbsorb(&Murmur, Word);

            At += 4;
            Left -= 4;
          }

          if(Left)
          {
            kbts_u32 LastBytes = kbts__ReadU32UnalignedEndOfBuffer(At, Left);
            kbts__MurmurAbsorb(&Murmur, LastBytes);
          }
        }
      }
    }

    // Find the appropriate language system in GSUB/GPOS.
    kbts__script_properties *ScriptProperties = &kbts__ScriptProperties[Script];
    int FoundScriptIsIndic3 = 0;

    KBTS__FOR(ShapingTableIndex, 0, KBTS_SHAPING_TABLE_COUNT)
    {
      kbts__gsub_gpos *ShapingTable = ShapingTables[ShapingTableIndex];

      if(ShapingTable)
      {
        kbts__script_list *ScriptList = KBTS__POINTER_OFFSET(kbts__script_list, ShapingTable, kbts__ReadU16Unaligned(&ShapingTable->ScriptListOffset));
        kbts_un ScriptList_Count = kbts__ReadU16Unaligned(&ScriptList->Count);

        kbts__langsys *ChosenLangsys = 0;
        kbts_u32 DesiredTag = ScriptProperties->Tag;
        kbts_u32 LatinFallbackTag = KBTS_FOURCC('l', 'a', 't', 'n');

        KBTS__FOR(ScriptIndex, 0, ScriptList_Count)
        {
          kbts__script_pointer ThisScript = kbts__GetScript(ScriptList, ScriptIndex);
          kbts_u32 Tag = ThisScript.Tag;

          // The OpenType spec does not define or even mention "Indic3" scripts at all.
          // Nevertheless, Harfbuzz at least checks for '3' at the end of script tags, and, if one exists, they choose USE.
          kbts_b32 Indic3 = (ThisScript.Tag >> 24) == '3';
          kbts_u32 MatchMask = Indic3 ? 0xFFFFFF : 0xFFFFFFFF;
          kbts_b32 Default = (Tag == KBTS_FOURCC('D', 'F', 'L', 'T')) | (Tag == KBTS_FOURCC('d', 'f', 'l', 't'));
          kbts_b32 PerfectMatch = !((Tag ^ DesiredTag) & MatchMask);
          if(!ScriptIndex || PerfectMatch || Default || (Tag == LatinFallbackTag))
          {
            kbts__langsys *Langsys = kbts__GetDefaultLangsys(ThisScript.Script);
            KBTS__FOR(LangsysIndex, 0, ThisScript.Script->Count)
            {
              kbts__langsys_pointer LangsysPointer = kbts__GetLangsys(ThisScript.Script, LangsysIndex);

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
            if(ShapingTableIndex == KBTS_SHAPING_TABLE_GSUB)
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

    Config.Shaper = FoundScriptIsIndic3 ? (kbts_shaper)KBTS_SHAPER_USE : ScriptProperties->Shaper;
    Config.OpList = *kbts__ShaperOpLists[Config.Shaper];

    kbts__MurmurAbsorb(&Murmur, Script);
    kbts__MurmurAbsorb(&Murmur, Config.Shaper);

    kbts__feature_set ConfigFeatures = KBTS__ZERO;
    KBTS__FOR(StageIndex, 0, Config.OpList.FeatureStageCount)
    {
      kbts__feature_stage *Stage = &Config.OpList.FeatureStages[StageIndex];

      KBTS__FOR(WordIndex, 0, KBTS__ARRAY_LENGTH(ConfigFeatures.Flags))
      {
        ConfigFeatures.Flags[WordIndex] |= Stage->Features.Flags[WordIndex];
      }
    }

    kbts__feature *Rclt = 0;
    kbts__feature_set SyllableFeatureSet = {{KBTS__FEATURE_FLAG0(rphf) | KBTS__FEATURE_FLAG0(blwf) | KBTS__FEATURE_FLAG0(half) | KBTS__FEATURE_FLAG0(pstf) | KBTS__FEATURE_FLAG0(pref),
                                            0, KBTS__FEATURE_FLAG2(rclt) | KBTS__FEATURE_FLAG2(locl), KBTS__FEATURE_FLAG3(vatu)}};
    kbts__iterate_features IterateFeatures = kbts__IterateFeatures(&Config, KBTS_SHAPING_TABLE_GSUB, SyllableFeatureSet);
    while(kbts__NextFeature(&IterateFeatures))
    {
      switch(IterateFeatures.CurrentFeatureTag)
      {
      case KBTS_FEATURE_TAG_blwf: Config.Blwf = IterateFeatures.Feature; break;
      case KBTS_FEATURE_TAG_pref: Config.Pref = IterateFeatures.Feature; break;
      case KBTS_FEATURE_TAG_pstf: Config.Pstf = IterateFeatures.Feature; break;
      case KBTS_FEATURE_TAG_locl: Config.Locl = IterateFeatures.Feature; break;
      case KBTS_FEATURE_TAG_rphf: Config.Rphf = IterateFeatures.Feature; break;
      case KBTS_FEATURE_TAG_half: Config.Half = IterateFeatures.Feature; break;
      case KBTS_FEATURE_TAG_vatu: Config.Vatu = IterateFeatures.Feature; break;
      case KBTS_FEATURE_TAG_rclt: Rclt = IterateFeatures.Feature; break;
      }
    }

    if((Config.Shaper == KBTS_SHAPER_ARABIC) && !Rclt)
    {
      Config.OpList = kbts__OpList_ArabicNoRclt;
    }

    kbts_u64 IndicScriptProperties = kbts__IndicScriptProperties[kbts__IndicScriptFromScript(Config.Script)];

    if(kbts__IndicScriptProperties_ViramaCodepoint(IndicScriptProperties))
    {
      kbts_shape_scratchpad DummyScratchpad = KBTS__ZERO;
      kbts_glyph_storage DummyStorage = KBTS__ZERO;
      KBTS__DLLIST_SENTINEL_INIT(&DummyStorage.GlyphSentinel);
      KBTS__DLLIST_SENTINEL_INIT(&DummyStorage.FreeGlyphSentinel);

      // Bake the locl-ized virama.
      kbts_glyph Virama = kbts_CodepointToGlyph(Font, (int)kbts__IndicScriptProperties_ViramaCodepoint(IndicScriptProperties), 0, 0);
      Config.Virama = kbts__Substitute1(&DummyScratchpad, &Config, &DummyStorage, kbts__GetLookupList(Gsub), Config.Locl, KBTS__SKIP_FLAG_ZWNJ | KBTS__SKIP_FLAG_ZWJ, &Virama);
    }

    if((Config.Script == KBTS_SCRIPT_THAI) || (Config.Script == KBTS_SCRIPT_LAO))
    {
      kbts_u32 NikhahitCodepoint = (Config.Script == KBTS_SCRIPT_THAI) ? 0xE4D : 0xECD;
      kbts_u32 SaraAaCodepoint = (Config.Script == KBTS_SCRIPT_THAI) ? 0xE32 : 0xEB2;
      Config.Nikhahit = kbts_CodepointToGlyph(Font, (int)NikhahitCodepoint, 0, 0);
      Config.SaraAa = kbts_CodepointToGlyph(Font, (int)SaraAaCodepoint, 0, 0);
    }

    Config.DottedCircle = kbts_CodepointToGlyph(Font, 0x25CC, 0, 0);
    Config.Whitespace = kbts_CodepointToGlyph(Font, ' ', 0, 0);

    kbts_u16 *FeatureStageFirstLookupIndices = kbts__PointerPushArray(&Bump, kbts_u16, Config.OpList.FeatureStageCount + 1);
    if(Memory)
    {
      KBTS__FOR(FeatureStageIndex, 0, Config.OpList.FeatureStageCount + 1)
      {
        FeatureStageFirstLookupIndices[FeatureStageIndex] = 0;
      }
    }

    if(ShapingTables[KBTS_SHAPING_TABLE_GSUB] || ShapingTables[KBTS_SHAPING_TABLE_GPOS])
    { // Initialize sequential lookups.
      kbts_un GlyphCount = Font->Blob->GlyphCount;

      kbts_u32 *GlyphLookupMatrix = KBTS__POINTER_OFFSET(kbts_u32, Font->Blob, Font->Blob->GlyphLookupMatrixOffsetFromStartOfFile);
      kbts_un GposLookupIndexOffset = Font->Blob->GposLookupIndexOffset;

      kbts__sequential_lookup *SequentialLookups = 0;
      kbts_u32 *IdSequentialLookupMatrix = 0;
      kbts_un SequentialLookupCount = 0;

      KBTS__FOR(Iter, 0, 2)
      {
        kbts_un ThisSequentialLookupCount = 0;
        kbts_un FeatureStageIndex = 0;

        KBTS__FOR(OpIndex, 0, Config.OpList.OpCount)
        {
          kbts__op_kind Op = Config.OpList.Ops[OpIndex];
          kbts_b32 UserFeaturesAllowed = KBTS__IN_SET(Op, KBTS__SET32((KBTS__OP_KIND_GSUB_FEATURES_WITH_USER)
                                                                      (KBTS__OP_KIND_GPOS_FEATURES)));

          if(KBTS__IN_SET(Op, KBTS__SET32((KBTS__OP_KIND_GSUB_FEATURES)
                                          (KBTS__OP_KIND_GSUB_FEATURES_WITH_USER)
                                          (KBTS__OP_KIND_GPOS_FEATURES))))
          {
            kbts__feature_stage *FeatureStage = &Config.OpList.FeatureStages[FeatureStageIndex];
            kbts_shaping_table ShapingTable = (kbts_shaping_table)((Op == KBTS__OP_KIND_GPOS_FEATURES) ? KBTS_SHAPING_TABLE_GPOS : KBTS_SHAPING_TABLE_GSUB);
            kbts__gsub_gpos *GsubGpos = ShapingTables[ShapingTable];
            kbts__langsys *Langsys = Config.Langsys[ShapingTable];
            kbts_un BakedFeatureLookupIndexCount = 0;

            kbts__baked_feature BakedFeatures[KBTS_MAX_SIMULTANEOUS_FEATURES];
            kbts_u16 BakedFeatureLookupIndicesRead[KBTS_MAX_SIMULTANEOUS_FEATURES];

            if(GsubGpos && Langsys)
            {
              kbts__feature_list *FeatureList = KBTS__POINTER_OFFSET(kbts__feature_list, GsubGpos, kbts__ReadU16Unaligned(&GsubGpos->FeatureListOffset));
              kbts_u16 *FeatureIndices = KBTS__POINTER_AFTER(kbts_u16, Langsys);
              kbts__feature_variations *FeatureVariations = 0;

              if((kbts__ReadU16Unaligned(&GsubGpos->Minor) == 1) &&
                 kbts__ReadU32Unaligned(&GsubGpos->FeatureVariationsOffset) &&
                 VariationVector &&
                 (AxisCount < KBTS__MAX_VARIATION_AXIS_COUNT))
              {
                FeatureVariations = KBTS__POINTER_OFFSET(kbts__feature_variations, GsubGpos, kbts__ReadU32Unaligned(&GsubGpos->FeatureVariationsOffset));
              }

              kbts_un Langsys_FeatureIndexCount = kbts__ReadU16Unaligned(&Langsys->FeatureIndexCount);
              kbts_un BakedFeatureCount = 0;

              KBTS__FOR(FeatureIndexIndex, 0, Langsys_FeatureIndexCount)
              {
                kbts_un FeatureIndex = kbts__ReadU16Unaligned(&FeatureIndices[FeatureIndexIndex]);
                kbts__feature_pointer Feature = kbts__GetFeature(FeatureList, FeatureIndex);

                if(FeatureVariations)
                {
                  // Substitute features.
                  // @Speed: This is N-squared and omega slow!
                  kbts__feature_variation_record *VariationRecords = KBTS__POINTER_AFTER(kbts__feature_variation_record, FeatureVariations);
                  kbts_un FeatureVariations_RecordCount = kbts__ReadU32Unaligned(&FeatureVariations->RecordCount);

                  KBTS__FOR(VariationIndex, 0, FeatureVariations_RecordCount)
                  {
                    kbts__feature_variation_record *VariationRecord = &VariationRecords[VariationIndex];
                    kbts__condition_set *ConditionSet = KBTS__POINTER_OFFSET(kbts__condition_set, FeatureVariations, kbts__ReadU32Unaligned(&VariationRecord->ConditionSetOffset));
                    kbts_u32 *ConditionOffsets = KBTS__POINTER_AFTER(kbts_u32, ConditionSet);
                    kbts_un ConditionSet_Count = kbts__ReadU16Unaligned(&ConditionSet->Count);

                    KBTS__FOR(ConditionIndex, 0, ConditionSet_Count)
                    {
                      kbts__condition_1 *Condition = KBTS__POINTER_OFFSET(kbts__condition_1, ConditionSet, kbts__ReadU32Unaligned(&ConditionOffsets[ConditionIndex]));
                      kbts_un Condition_AxisIndex = kbts__ReadU16Unaligned(&Condition->AxisIndex);

                      if(Condition_AxisIndex < AxisCount)
                      {
                        kbts_s16 Input = VariationVectorNormalized[Condition_AxisIndex];

                        if((Input >= kbts__ReadS16Unaligned(&Condition->FilterRangeMinValue)) &&
                           (Input <= kbts__ReadS16Unaligned(&Condition->FilterRangeMaxValue)))
                        {
                          kbts__feature_table_substitution *FeatureTableSubstitution = KBTS__POINTER_OFFSET(kbts__feature_table_substitution, FeatureVariations, kbts__ReadU32Unaligned(&VariationRecord->FeatureTableSubstitutionOffset));
                          kbts__feature_table_substitution_record *SubstitutionRecords = KBTS__POINTER_AFTER(kbts__feature_table_substitution_record, FeatureTableSubstitution);
                          kbts_un FeatureTableSubstitution_Count = kbts__ReadU16Unaligned(&FeatureTableSubstitution->Count);

                          KBTS__FOR(SubstitutionRecordIndex, 0, FeatureTableSubstitution_Count)
                          {
                            kbts__feature_table_substitution_record *SubstitutionRecord = &SubstitutionRecords[SubstitutionRecordIndex];
                            kbts_un SubstitutionRecord_FeatureIndex = kbts__ReadU16Unaligned(&SubstitutionRecord->FeatureIndex);

                            if(SubstitutionRecord_FeatureIndex == FeatureIndex)
                            {
                              kbts__feature *SubstitutingFeature = KBTS__POINTER_OFFSET(kbts__feature, FeatureTableSubstitution, kbts__ReadU32Unaligned(&SubstitutionRecord->AlternateFeatureOffset));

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

                kbts_u32 FeatureId = kbts__FeatureTagToId(Feature.Tag);
                // We add all features indiscriminately for ops that might incorporate user features.
                kbts_un Feature_LookupIndexCount = kbts__ReadU16Unaligned(&Feature.Feature->LookupIndexCount);
                if(Feature_LookupIndexCount &&
                   // We add "all" features to user feature stages, except for features that are a default part of the shaper.
                   // If a user asks for a default feature explicitly, it is unclear whether it should be applied now or in its
                   // default stage.
                   // Leaving the feature in its default stage seems like the better thing to do, because, supposedly, these features
                   // will have been designed to apply at a specific point in the pipeline, and moving them makes little sense.
                   ((UserFeaturesAllowed &&
                     !kbts__ContainsFeature(&ConfigFeatures, FeatureId)) ||
                    kbts__ContainsFeature(&FeatureStage->Features, FeatureId)))
                {
                  kbts__baked_feature BakedFeature = KBTS__ZERO;
                  BakedFeature.FeatureTag = Feature.Tag;
                  BakedFeature.FeatureId = FeatureId;
                  // CAREFUL: We use SkipFlags as a temporary index until the end of the stage.
                  BakedFeature.SkipFlags = kbts__SkipFlags(ShapingTable, BakedFeature.FeatureId, Config.Shaper);
                  BakedFeature.Count = (kbts_u32)Feature_LookupIndexCount;
                  // These point directly into the file.
                  BakedFeature.Indices = KBTS__POINTER_AFTER(kbts_u16, Feature.Feature);

                  // For Myanmar, we could try and tag glyphs depending on their Indic properties in BeginCluster, just like we do for
                  // Indic scripts.
                  // However, Harfbuzz does _not_ do this, so it seems like a bunch of work that would, at best, make us diverge from
                  // Harfbuzz more often.
                  if((Config.Shaper != KBTS_SHAPER_MYANMAR) && (FeatureId >= 1) && (FeatureId <= 32))
                  {
                    // These must properly map KBTS__FEATURE_ID to kbts_glyph_flags!
                    BakedFeature.GlyphFilter = (1u << (FeatureId - 1)) & KBTS__GLYPH_FEATURE_MASK;
                  }

                  BakedFeatures[BakedFeatureCount] = BakedFeature;

                  BakedFeatureCount += 1;
                  BakedFeatureLookupIndexCount += BakedFeature.Count;

                  if(BakedFeatureCount >= KBTS_MAX_SIMULTANEOUS_FEATURES)
                  {
                    break;
                  }
                }
              }

              KBTS__FOR(BakedFeatureIndex, 0, BakedFeatureCount)
              {
                BakedFeatureLookupIndicesRead[BakedFeatureIndex] = 0;
              }

              kbts_u16 LastLowestLookupIndex = 0xFFFF;
              kbts_un BakedFeatureLookupIndicesLeft = BakedFeatureLookupIndexCount;
              while(BakedFeatureLookupIndicesLeft)
              {
                kbts_u16 LowestLookupIndex = 0xFFFF;

                KBTS__FOR(BakedFeatureIndex, 0, BakedFeatureCount)
                {
                  kbts__baked_feature *BakedFeature = &BakedFeatures[BakedFeatureIndex];
                  kbts_un LookupIndicesRead = BakedFeatureLookupIndicesRead[BakedFeatureIndex];

                  if(LookupIndicesRead < BakedFeature->Count)
                  {
                    kbts_u16 NextIndex = kbts__ReadU16Unaligned(&BakedFeature->Indices[LookupIndicesRead]);

                    if(NextIndex < LowestLookupIndex)
                    {
                      LowestLookupIndex = NextIndex;
                    }
                  }
                }

                // Handle the case where a single lookup is part of multiple features.
                kbts_u32 GlyphFilter = 0;
                kbts_u32 SkipFlags = 0;
                kbts_b32 DefaultEnabled = 0;
                KBTS__FOR(BakedFeatureIndex, 0, BakedFeatureCount)
                {
                  kbts__baked_feature *BakedFeature = &BakedFeatures[BakedFeatureIndex];
                  kbts_un LookupIndicesRead = BakedFeatureLookupIndicesRead[BakedFeatureIndex];

                  if(LookupIndicesRead < BakedFeature->Count)
                  {
                    kbts_u16 NextIndex = kbts__ReadU16Unaligned(&BakedFeature->Indices[LookupIndicesRead]);

                    if(NextIndex == LowestLookupIndex)
                    {
                      GlyphFilter |= BakedFeature->GlyphFilter;
                      SkipFlags |= BakedFeature->SkipFlags;

                      BakedFeatureLookupIndicesRead[BakedFeatureIndex] += 1;
                      BakedFeatureLookupIndicesLeft -= 1;

                      if(kbts__ContainsFeature(&FeatureStage->Features, BakedFeature->FeatureId))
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
                    kbts_un FlatLookupIndex = (ShapingTable == KBTS_SHAPING_TABLE_GSUB) ? LowestLookupIndex : (LowestLookupIndex + GposLookupIndexOffset);
                    KBTS__FOR(GlyphIndex, 0, GlyphCount)
                    {
                      kbts__matrix_index MatrixIndex = kbts__GlyphLookupMatrixIndex(FlatLookupIndex, GlyphIndex, GlyphCount);
                      if(GlyphLookupMatrix[MatrixIndex.WordIndex] & (1u << MatrixIndex.BitIndex))
                      {
                        kbts__matrix_index SequentialMatrixIndex = kbts__IdSequentialLookupMatrixIndex(ThisSequentialLookupCount, GlyphIndex, SequentialLookupCount);
                        IdSequentialLookupMatrix[SequentialMatrixIndex.WordIndex] |= 1u << SequentialMatrixIndex.BitIndex;
                      }
                    }
                  }

                  if(!Iter)
                  {
                    ThisSequentialLookupCount += 1;

                    kbts__MurmurAbsorb(&Murmur, GlyphFilter);
                    kbts__MurmurAbsorb(&Murmur, SkipFlags);
                    kbts__MurmurAbsorb(&Murmur, LowestLookupIndex);
                  }
                  else
                  {
                    kbts__sequential_lookup *SequentialLookup = &SequentialLookups[ThisSequentialLookupCount++];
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
              kbts__MurmurAbsorb(&Murmur, (kbts_u32)ThisSequentialLookupCount);
            }
            else if(Memory)
            {
              FeatureStageFirstLookupIndices[FeatureStageIndex + 1] = (kbts_u16)ThisSequentialLookupCount;
            }

            KBTS_ASSERT(FeatureStageIndex < Config.OpList.FeatureStageCount);
            FeatureStageIndex += 1;
          }
        }

        if(!Iter)
        {
          // We have the sequential lookup count. We can allocate our stuff.
          SequentialLookupCount = ThisSequentialLookupCount;
          SequentialLookups = kbts__PointerPushArray(&Bump, kbts__sequential_lookup, SequentialLookupCount);

          kbts_un LastSequentialLookupIndex = 0;
          if(SequentialLookupCount)
          {
            LastSequentialLookupIndex = SequentialLookupCount - 1;
          }
          kbts_un LastGlyphIndex = 0;
          if(GlyphCount)
          {
            LastGlyphIndex = GlyphCount - 1;
          }

          kbts__matrix_index LastMatrixIndex = kbts__IdSequentialLookupMatrixIndex(LastSequentialLookupIndex, LastGlyphIndex, SequentialLookupCount);
          kbts_un IdSequentialLookupMatrixSizeInWords = LastMatrixIndex.WordIndex + 1;
          kbts_un IdSequentialLookupMatrixSizeInBytes = sizeof(kbts_u32) * IdSequentialLookupMatrixSizeInWords;
          IdSequentialLookupMatrix = (kbts_u32 *)kbts__PointerPush(&Bump, IdSequentialLookupMatrixSizeInBytes, std::alignment_of<kbts_u32>::value);
          if(Memory)
          {
            std::memset(IdSequentialLookupMatrix, 0, IdSequentialLookupMatrixSizeInBytes);
          }
        }
      }

      Config.OffsetToSequentialLookups = KBTS__POINTER_DIFF32(SequentialLookups, Result);
      Config.OffsetToIdSequentialLookupMatrix = KBTS__POINTER_DIFF32(IdSequentialLookupMatrix, Result);
      Config.GlyphCount = Font->Blob->GlyphCount;
      Config.LookupCount = Font->Blob->LookupCount;
    }

    Config.OffsetToFeatureStageFirstLookupIndices = KBTS__POINTER_DIFF32(FeatureStageFirstLookupIndices, Result);
    Config.Uid.Data[0] = kbts__MurmurFinalize(&Murmur);

    if(Memory)
    {
      Config.SizeNotCountingAlignment = (kbts_u32)(Bump.At - (kbts_uptr)Result);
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
    *Size = ((Bump.At - (kbts_uptr)(void *)Memory) + std::alignment_of<kbts_shape_config>::value);

    Result = 0;
  }

  return Result;
}

int kbts_SizeOfShapeConfig2(kbts_font *Font, kbts_script Script, kbts_language Language, float *VariationVector)
{
  kbts_un Size;
  kbts__PlaceShapeConfig(Font, Script, Language, VariationVector, 0, &Size, 0);

  return (int)Size;
}

int kbts_SizeOfShapeConfig(kbts_font *Font, kbts_script Script, kbts_language Language)
{
  return kbts_SizeOfShapeConfig2(Font, Script, Language, 0);
}

kbts_shape_config *kbts_PlaceShapeConfig2(kbts_font *Font, kbts_script Script, kbts_language Language, float *VariationVector, void *Memory, kbts_uid *Uid)
{
  kbts_un Size;
  kbts_shape_config *Result = kbts__PlaceShapeConfig(Font, Script, Language, VariationVector, Memory, &Size, Uid);
  return Result;
}

kbts_shape_config *kbts_PlaceShapeConfig(kbts_font *Font, kbts_script Script, kbts_language Language, void *Memory)
{
  return kbts_PlaceShapeConfig2(Font, Script, Language, 0, Memory, 0);
}

kbts_shape_config *kbts_CreateShapeConfig2(kbts_font *Font, kbts_script Script, kbts_language Language, float *VariationVector, kbts_allocator_function *Allocator, void *AllocatorData, kbts_uid *Uid)
{
  if(!Allocator)
  {
    // D4: non-QOR allocation. Default allocator fallback; see shaping/status.md.
    Allocator = kbts__DefaultAllocator;
  }

  kbts_un Size;
  kbts__PlaceShapeConfig(Font, Script, Language, VariationVector, 0, &Size, Uid);
  kbts_shape_config *Result = kbts__PlaceShapeConfig(Font, Script, Language, VariationVector, kbts__AllocatorAllocate(Allocator, AllocatorData, Size), &Size, Uid);
  if(Result)
  {
    Result->Allocator = Allocator;
    Result->AllocatorData = AllocatorData;
  }

  return Result;
}

kbts_shape_config *kbts_CreateShapeConfig(kbts_font *Font, kbts_script Script, kbts_language Language, kbts_allocator_function *Allocator, void *AllocatorData)
{
  return kbts_CreateShapeConfig2(Font, Script, Language, 0, Allocator, AllocatorData, 0);
}

void kbts_DestroyShapeConfig(kbts_shape_config *Config)
{
  if(Config && Config->Allocator)
  {
    kbts__AllocatorFree(Config->Allocator, Config->AllocatorData, Config);
  }
}

kbts_shape_config *kbts_CompressShapeConfig(kbts_shape_config *Config, void *ScratchMemory, void *OutputMemory, int OutputCapacity, int *OutputSize)
{
  kbts_shape_config *Result = 0;

  if(Config &&
     !Config->BytesPerMatrixBlockIndex &&
     OutputMemory &&
     (OutputCapacity > 0) &&
     ScratchMemory)
  {
    kbts_un GlyphCount = Config->GlyphCount;
    kbts_un SequentialLookupCount = kbts__SequentialLookupCount(Config);
    kbts_un WordsPerRow = kbts__MatrixWordsPerRow(SequentialLookupCount);
    kbts_un MatrixWordCount = GlyphCount * WordsPerRow;
    kbts_un FeatureStageCount = Config->OpList.FeatureStageCount;
    kbts_u32 *Matrix = kbts__shape_config_IdSequentialLookupMatrix(Config);

    if(MatrixWordCount)
    {
      enum {
        WordsPerBlock = 1 << KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK,
        BytesPerBlock = WordsPerBlock * sizeof(kbts_u32)
      };

      kbts_un BlockCount = ((MatrixWordCount + WordsPerBlock - 1) >> KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK);

      // The matrix does not have to end on a block boundary, so the last block is deduplicated from a zero-padded copy.
      kbts_u32 LastBlock[WordsPerBlock] = KBTS__ZERO;
      if(BlockCount)
      {
        kbts_un LastBlockFirstWord = (BlockCount - 1) << KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK;
        std::memcpy(LastBlock, Matrix + LastBlockFirstWord, (MatrixWordCount - LastBlockFirstWord) * sizeof(kbts_u32));
      }

      kbts_un UniqueBlockIndexCapacity = 16;
      while(UniqueBlockIndexCapacity < BlockCount * 2)
      {
        UniqueBlockIndexCapacity *= 2;
      }
      kbts_u32 *UniqueBlockIndicesPlusOne = (kbts_u32 *)ScratchMemory;
      kbts_u32 *BlockEquivalenceClasses = UniqueBlockIndicesPlusOne + UniqueBlockIndexCapacity;

      kbts_un DistinctCount = 0;
      kbts_un BlockIndexCount = BlockCount;

      { // kbts__Dedup(&Dedup, (kbts_u8 *)Matrix, BlockCount, BytesPerBlock, (kbts_u8 *)LastBlock);
        std::memset(UniqueBlockIndicesPlusOne, 0, sizeof(kbts_u32) * UniqueBlockIndexCapacity);

        kbts_un UniqueIndexMask = UniqueBlockIndexCapacity - 1;

        KBTS__FOR(BlockIndex, 0, BlockCount)
        {
          kbts_u8 *Block = ((BlockIndex + 1) == BlockCount) ? (kbts_u8 *)LastBlock : ((kbts_u8 *)Matrix + BlockIndex * BytesPerBlock);
          kbts_un Lookup = kbts__HashBytes(Block, BytesPerBlock) & UniqueIndexMask;

          for(;;)
          {
            kbts_un UniqueBlockIndexPlusOne = UniqueBlockIndicesPlusOne[Lookup];

            if(!UniqueBlockIndexPlusOne)
            {
              UniqueBlockIndicesPlusOne[Lookup] = (kbts_u32)(BlockIndex + 1);
              BlockEquivalenceClasses[BlockIndex] = (kbts_u32)DistinctCount++;

              break;
            }

            // Slots only ever hold items before this one, so UniqueBlockIndexPlusOne - 1 is never the last item.
            kbts_un FirstIndex = UniqueBlockIndexPlusOne - 1;
            if(kbts__BytesEqual((kbts_u8 *)Matrix + FirstIndex * BytesPerBlock, Block, BytesPerBlock))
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

      // kbts_un ScratchSize = sizeof(kbts_u32) * (Dedup.SlotCount + 2 * BlockCount);


      kbts_un DataWordCount = (DistinctCount << KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK);
      kbts_un BytesPerBlockIndex = 4;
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

      kbts_shape_config NewConfig = *Config;
      NewConfig.Allocator = 0;
      NewConfig.AllocatorData = 0;

      kbts__pointer_bump_allocator Bump = kbts__PointerBumpAllocator(OutputMemory);
      Result = kbts__PointerPushType(&Bump, kbts_shape_config);
      kbts_u16 *FeatureStageFirstLookupIndices = kbts__PointerPushArray(&Bump, kbts_u16, FeatureStageCount + 1);
      kbts__sequential_lookup *SequentialLookups = kbts__PointerPushArray(&Bump, kbts__sequential_lookup, SequentialLookupCount);
      kbts_u32 *DedupedBlocks = kbts__PointerPushArray(&Bump, kbts_u32, DataWordCount);
      void *BlockEquivalenceClassesPacked = kbts__PointerPush(&Bump, BlockIndexCount * BytesPerBlockIndex, BytesPerBlockIndex ? BytesPerBlockIndex : 1);

      NewConfig.OffsetToFeatureStageFirstLookupIndices = KBTS__POINTER_DIFF32(FeatureStageFirstLookupIndices, Result);
      NewConfig.OffsetToSequentialLookups = KBTS__POINTER_DIFF32(SequentialLookups, Result);
      NewConfig.OffsetToIdSequentialLookupMatrix = KBTS__POINTER_DIFF32(DedupedBlocks, Result);
      NewConfig.OffsetToMatrixBlockEquivalenceClassesPacked = KBTS__POINTER_DIFF32(BlockEquivalenceClassesPacked, Result);
      NewConfig.BytesPerMatrixBlockIndex = (kbts_u32)BytesPerBlockIndex;
      NewConfig.MatrixBlockEquivalenceClassCount = (kbts_u32)BlockIndexCount;
      NewConfig.SizeNotCountingAlignment = (kbts_u32)(Bump.At - (kbts_uptr)Result);

      if(OutputMemory &&
         ((Bump.At - (kbts_uptr)OutputMemory) <= (kbts_un)OutputCapacity))
      {
        std::memcpy(FeatureStageFirstLookupIndices, kbts__shape_config_FeatureStageFirstLookupIndices(Config), sizeof(kbts_u16) * (FeatureStageCount + 1));
        std::memcpy(SequentialLookups, kbts__shape_config_SequentialLookups(Config), sizeof(kbts__sequential_lookup) * SequentialLookupCount);

        if(MatrixWordCount)
        {
          kbts_un EquivalenceClassToWrite = 0;
          KBTS__FOR(BlockIndex, 0, BlockIndexCount)
          {
            kbts_un EquivalenceClass = BlockEquivalenceClasses[BlockIndex];

            if(BytesPerBlockIndex == 1)
            {
              ((kbts_u8 *)BlockEquivalenceClassesPacked)[BlockIndex] = (kbts_u8)EquivalenceClass;
            }
            else if(BytesPerBlockIndex == 2)
            {
              ((kbts_u16 *)BlockEquivalenceClassesPacked)[BlockIndex] = (kbts_u16)EquivalenceClass;
            }
            else
            {
              ((kbts_u32 *)BlockEquivalenceClassesPacked)[BlockIndex] = (kbts_u32)EquivalenceClass;
            }

            if(EquivalenceClass == EquivalenceClassToWrite)
            {
              kbts_u32 *From = ((BlockIndex + 1) == BlockCount) ? LastBlock : (Matrix + (BlockIndex << KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK));
              kbts_u32 *To = DedupedBlocks + (EquivalenceClass << KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK);
              std::memcpy(To, From, BytesPerBlock);

              EquivalenceClassToWrite += 1;
            }
          }
        }
        else
        {
          std::memcpy(DedupedBlocks, Matrix, DataWordCount * sizeof(kbts_u32));
        }

        *Result = NewConfig;
        *OutputSize = (int)((Bump.At - (kbts_uptr)OutputMemory) + std::alignment_of<kbts_shape_config>::value);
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

void kbts_CompressShapeConfigBufferSizes(kbts_shape_config *Config, int *MaximumOutputSize_, int *ScratchSize_)
{
  int MaximumOutputSize = 0;
  int ScratchSize = 0;

  if(Config)
  {
    kbts_un GlyphCount = Config->GlyphCount;
    kbts_un SequentialLookupCount = kbts__SequentialLookupCount(Config);
    kbts_un WordsPerRow = kbts__MatrixWordsPerRow(SequentialLookupCount);
    kbts_un MatrixWordCount = GlyphCount * WordsPerRow;
    enum {WordsPerBlock = 1 << KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK};
    kbts_un BlockCount = ((MatrixWordCount + WordsPerBlock - 1) >> KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK);

    kbts_un UniqueBlockIndexCapacity = 16;
    while(UniqueBlockIndexCapacity < (BlockCount * 2))
    {
      UniqueBlockIndexCapacity *= 2;
    }

    MaximumOutputSize = (int)(Config->SizeNotCountingAlignment + 7);
    ScratchSize = (int)(sizeof(kbts_u32) * (UniqueBlockIndexCapacity + BlockCount));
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