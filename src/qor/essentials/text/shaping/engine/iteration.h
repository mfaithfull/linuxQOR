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

// doc: docs/src/qor/essentials/text/shaping/engine/iteration.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_ITERATION
#define QOR_PP_H_TEXT_SHAPING_ENGINE_ITERATION

namespace qor{ namespace textshaping{

typedef struct kbts__iterate_features
{
  kbts__gsub_gpos *Header;
  kbts__feature_list *FeatureList;
  // @Incomplete
  // kbts__feature_variations *FeatureVariations;
  kbts__langsys *Langsys;

  kbts__feature_set EnabledFeatures;

  kbts_u32 CurrentFeatureTag;
  kbts_u32 CurrentFeatureFlag;

  kbts_u32 FeatureIndex;
  kbts__feature *Feature;
} kbts__iterate_features;

static kbts__iterate_features kbts__IterateFeatures(kbts_shape_config *Config, kbts_shaping_table ShapingTable, kbts__feature_set EnabledFeatures)
{
  kbts__iterate_features Result = KBTS__ZERO;

  kbts_blob_table_id TableId = (ShapingTable == KBTS_SHAPING_TABLE_GSUB) ? KBTS_BLOB_TABLE_ID_GSUB : KBTS_BLOB_TABLE_ID_GPOS;

  kbts__gsub_gpos *Header = kbts__BlobTableDataType(Config->Font->Blob, TableId, kbts__gsub_gpos);
  if(Header)
  {
    // @Incomplete
    // if(Header->Minor == 1)
    // {
    //   Result.FeatureVariations = KBTS__POINTER_OFFSET(kbts__feature_variations, Header, Header->FeatureVariationsOffset);
    // }

    Result.FeatureList = KBTS__POINTER_OFFSET(kbts__feature_list, Header, kbts__ReadU16Unaligned(&Header->FeatureListOffset));
    Result.Header = Header;
    Result.Langsys = Config->Langsys[ShapingTable];
    Result.EnabledFeatures = EnabledFeatures;
  }

  return Result;
}

static kbts_b32 kbts__IsValidFeatureIteration(kbts__iterate_features *It)
{
  kbts_b32 Result = It->Langsys != 0;
  return Result;
}

static kbts_b32 kbts__NextFeature(kbts__iterate_features *It)
{
  kbts_b32 Result = 0;
  It->Feature = 0;

  if(kbts__IsValidFeatureIteration(It))
  {
    kbts_u16 *FeatureIndices = KBTS__POINTER_AFTER(kbts_u16, It->Langsys);
    // @Incomplete
    // kbts__feature_variations *FeatureVariations = It->FeatureVariations;
    while(It->FeatureIndex < It->Langsys->FeatureIndexCount)
    {
      kbts__feature_pointer Feature = kbts__GetFeature(It->FeatureList, kbts__ReadU16Unaligned(&FeatureIndices[It->FeatureIndex]));

      // We might need to swap out this feature with another.
      // Check for variations.
      // @Incomplete
      //if(FeatureVariations)
      //{
      //  KBTS__FOR(VariationIndex, 0, FeatureVariations->RecordCount)
      //  {
      //    kbts__feature_variation_pointer Variation = kbts__GetFeatureVariation(FeatureVariations, VariationIndex);
      //    KBTS__FOR(ConditionIndex, 0, Variation.ConditionSet->Count)
      //    {
      //      kbts__condition_1 *Condition = kbts__GetCondition(Variation.ConditionSet, ConditionIndex);
      //      KBTS_ASSERT(0);
      //    }
      //  }
      //}

      It->FeatureIndex += 1;

      kbts_u32 FeatureId = kbts__FeatureTagToId(Feature.Tag);
      if(kbts__ContainsFeature(&It->EnabledFeatures, FeatureId))
      {
        It->Feature = Feature.Feature;
        It->CurrentFeatureTag = Feature.Tag;
        if(FeatureId && (FeatureId <= 32))
        {
          It->CurrentFeatureFlag = (1u << (FeatureId - 1)) & KBTS__GLYPH_FEATURE_MASK;
        }
        Result = 1;

        break;
      }
    }
  }

  return Result;
}

typedef struct kbts__iterate_lookups
{
  kbts__lookup_list *LookupList;
  kbts__feature *Feature;

  kbts__lookup *Lookup;
  kbts_u16 LookupIndex;

  kbts_u32 LookupIndexIndex;
} kbts__iterate_lookups;

static kbts__iterate_lookups kbts__IterateLookups(kbts__lookup_list *List, kbts__feature *Feature)
{
  kbts__iterate_lookups Result = KBTS__ZERO;
  Result.LookupList = List;
  Result.Feature = Feature;

  return Result;
}

static kbts_b32 kbts__NextLookup(kbts__iterate_lookups *It)
{
  kbts_b32 Result = 0;
  kbts__feature *Feature = It->Feature;

  if(It->LookupList && Feature && (It->LookupIndexIndex < kbts__ReadU16Unaligned(&Feature->LookupIndexCount)))
  {
    kbts_u16 *LookupIndices = KBTS__POINTER_AFTER(kbts_u16, Feature);

    It->LookupIndex = kbts__ReadU16Unaligned(&LookupIndices[It->LookupIndexIndex]);
    It->Lookup = kbts__GetLookup(It->LookupList, It->LookupIndex);

    Result = 1;
    It->LookupIndexIndex += 1;
  }

  return Result;
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_ITERATION
