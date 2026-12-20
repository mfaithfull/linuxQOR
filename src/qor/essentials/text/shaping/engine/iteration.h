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

kbts__iterate_features kbts__IterateFeatures(kbts_shape_config *Config, kbts_shaping_table ShapingTable, kbts__feature_set EnabledFeatures);

kbts_b32 kbts__IsValidFeatureIteration(kbts__iterate_features *It);

kbts_b32 kbts__NextFeature(kbts__iterate_features *It);

typedef struct kbts__iterate_lookups
{
  kbts__lookup_list *LookupList;
  kbts__feature *Feature;

  kbts__lookup *Lookup;
  kbts_u16 LookupIndex;

  kbts_u32 LookupIndexIndex;
} kbts__iterate_lookups;

kbts__iterate_lookups kbts__IterateLookups(kbts__lookup_list *List, kbts__feature *Feature);

kbts_b32 kbts__NextLookup(kbts__iterate_lookups *It);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_ITERATION