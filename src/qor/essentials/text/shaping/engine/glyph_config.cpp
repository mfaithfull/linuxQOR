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

// doc: docs/src/qor/essentials/text/shaping/engine/glyph_config.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_access.h"
#include "../engine/lookup_filter.h"
#include "../font/blob.h"
#include "../engine/iteration.h"
#include "../engine/glyph_storage.h"
#include "../core/allocator.h"
#include "../core/hash.h"
#include "../engine/glyph_config.h"

namespace qor{ namespace textshaping{

kbts_u32 kbts__GlyphConfigHash(kbts_shape_config *ShapeConfig, kbts_feature_override *Overrides, kbts_un OverrideCount)
{
  kbts__murmur_state Murmur;
  kbts__MurmurBegin(&Murmur, ShapeConfig->Uid.Data[0] ^ ShapeConfig->Uid.Data[1] ^ ShapeConfig->Uid.Data[2] ^ ShapeConfig->Uid.Data[3]);

  // Note that different override orders will result in different hashes.
  KBTS__FOR(OverrideIndex, 0, OverrideCount)
  {
    kbts_feature_override *Override = &Overrides[OverrideIndex];

    kbts__MurmurAbsorb(&Murmur, Override->Tag);
    kbts__MurmurAbsorb(&Murmur, (kbts_u32)Override->Value);
  }

  kbts_u32 Result = kbts__MurmurFinalize(&Murmur);
  return Result;
}

kbts_glyph_config *kbts__PlaceGlyphConfig(kbts_shape_config *ShapeConfig, kbts_feature_override *Overrides, int OverrideCount, void *Memory, kbts_un *Size_)
{
  kbts__pointer_bump_allocator Bump = kbts__PointerBumpAllocator(Memory);
  kbts_glyph_config *Result = kbts__PointerPushType(&Bump, kbts_glyph_config);

  if(ShapeConfig)
  {
    if(Memory)
    {
      std::memset(Result, 0, sizeof(*Result));
    }

    kbts_un SequentialLookupCount = kbts__SequentialLookupCount(ShapeConfig);
    kbts_un LastSequentialLookupIndex = (SequentialLookupCount) ? (SequentialLookupCount - 1) : 0;
    kbts__matrix_index LastRowEntryMatrixIndex = kbts__IdSequentialLookupMatrixIndex(LastSequentialLookupIndex, 0, SequentialLookupCount);
    kbts_un MatrixRowSizeInBytes = sizeof(kbts_u32) * (LastRowEntryMatrixIndex.WordIndex + 1);
    kbts_u32 *EnabledLookupBits = (kbts_u32 *)kbts__PointerPush(&Bump, MatrixRowSizeInBytes, std::alignment_of<kbts_u32>::value);
    kbts_u32 *DisabledLookupBits = (kbts_u32 *)kbts__PointerPush(&Bump, MatrixRowSizeInBytes, std::alignment_of<kbts_u32>::value);
    if(Memory)
    {
      std::memset(EnabledLookupBits, 0, MatrixRowSizeInBytes);
      std::memset(DisabledLookupBits, 0, MatrixRowSizeInBytes);
    }

    kbts_glyph_flags EnabledFilterFlags = 0;
    kbts_glyph_flags DisabledFilterFlags = 0;

    kbts__enabled_lookup NonBinaryEnabledLookups[KBTS_MAX_SIMULTANEOUS_FEATURES];
    kbts_un NonBinaryEnabledLookupCount = 0;

    kbts__feature_set OverriddenFeatures = KBTS__ZERO;
    KBTS__FOR(OverrideIndex, 0, (kbts_un)OverrideCount)
    {
      kbts_feature_override *Override = &Overrides[OverrideIndex];
      kbts__AddFeature(&OverriddenFeatures, kbts__FeatureTagToId(Override->Tag));

      kbts_glyph_flags *Flags = Override->Value ? &EnabledFilterFlags : &DisabledFilterFlags;

      switch(Override->Tag)
      {
      case KBTS_FEATURE_TAG_isol: *Flags |= KBTS_GLYPH_FLAG_ISOL; break;
      case KBTS_FEATURE_TAG_fina: *Flags |= KBTS_GLYPH_FLAG_FINA; break;
      case KBTS_FEATURE_TAG_fin2: *Flags |= KBTS_GLYPH_FLAG_FIN2; break;
      case KBTS_FEATURE_TAG_fin3: *Flags |= KBTS_GLYPH_FLAG_FIN3; break;
      case KBTS_FEATURE_TAG_medi: *Flags |= KBTS_GLYPH_FLAG_MEDI; break;
      case KBTS_FEATURE_TAG_med2: *Flags |= KBTS_GLYPH_FLAG_MED2; break;
      case KBTS_FEATURE_TAG_init: *Flags |= KBTS_GLYPH_FLAG_INIT; break;
      case KBTS_FEATURE_TAG_ljmo: *Flags |= KBTS_GLYPH_FLAG_LJMO; break;
      case KBTS_FEATURE_TAG_vjmo: *Flags |= KBTS_GLYPH_FLAG_VJMO; break;
      case KBTS_FEATURE_TAG_tjmo: *Flags |= KBTS_GLYPH_FLAG_TJMO; break;
      case KBTS_FEATURE_TAG_rphf: *Flags |= KBTS_GLYPH_FLAG_RPHF; break;
      case KBTS_FEATURE_TAG_blwf: *Flags |= KBTS_GLYPH_FLAG_BLWF; break;
      case KBTS_FEATURE_TAG_half: *Flags |= KBTS_GLYPH_FLAG_HALF; break;
      case KBTS_FEATURE_TAG_pstf: *Flags |= KBTS_GLYPH_FLAG_PSTF; break;
      case KBTS_FEATURE_TAG_abvf: *Flags |= KBTS_GLYPH_FLAG_ABVF; break;
      case KBTS_FEATURE_TAG_pref: *Flags |= KBTS_GLYPH_FLAG_PREF; break;
      case KBTS_FEATURE_TAG_numr: *Flags |= KBTS_GLYPH_FLAG_NUMR; break;
      case KBTS_FEATURE_TAG_frac: *Flags |= KBTS_GLYPH_FLAG_FRAC; break;
      case KBTS_FEATURE_TAG_dnom: *Flags |= KBTS_GLYPH_FLAG_DNOM; break;
      case KBTS_FEATURE_TAG_cfar: *Flags |= KBTS_GLYPH_FLAG_CFAR; break;
      }
    }

    KBTS__FOR(ShapingTable, 0, KBTS_SHAPING_TABLE_COUNT)
    {
      // @Duplication
      kbts__gsub_gpos *GsubGpos = kbts__BlobTableDataType(ShapeConfig->Font->Blob, (ShapingTable == KBTS_SHAPING_TABLE_GSUB) ? KBTS_BLOB_TABLE_ID_GSUB : KBTS_BLOB_TABLE_ID_GPOS, kbts__gsub_gpos);

      kbts_un FirstSequentialLookupIndex = 0;
      kbts_un OnePastLastSequentialLookupIndex = kbts__GsubSequentialLookupCount(ShapeConfig);
      if(ShapingTable == KBTS_SHAPING_TABLE_GPOS)
      {
        FirstSequentialLookupIndex = OnePastLastSequentialLookupIndex;
        OnePastLastSequentialLookupIndex = kbts__SequentialLookupCount(ShapeConfig);
      }

      kbts__lookup_list *LookupList = kbts__GetLookupList(GsubGpos);

      kbts__iterate_features IterateFeatures = kbts__IterateFeatures(ShapeConfig, (kbts_shaping_table)ShapingTable, OverriddenFeatures);

      while(kbts__NextFeature(&IterateFeatures))
      {
        kbts_feature_override *FoundOverride = 0;

        KBTS__FOR(OverrideIndex, 0, (kbts_un)OverrideCount)
        {
          kbts_feature_override *Override = &Overrides[OverrideIndex];

          if(Override->Tag == IterateFeatures.CurrentFeatureTag)
          {
            FoundOverride = Override;

            break;
          }
        }

        // @Robustness: Why did we check for unregistered features here?
        // if(!FoundOverride &&
        //    (kbts__FeatureTagToId(IterateFeatures.CurrentFeatureTag) == KBTS__FEATURE_ID_UNREGISTERED))
        // {
        //   continue;
        // }
        if(FoundOverride)
        {
          kbts__iterate_lookups IterateLookups = kbts__IterateLookups(LookupList, IterateFeatures.Feature);

          while(kbts__NextLookup(&IterateLookups))
          {
            if(IterateLookups.Lookup)
            {
              kbts_u16 LookupIndex = IterateLookups.LookupIndex;
              kbts_un FoundSequentialLookupIndex = 0;
              kbts_b32 Found = 0;
              KBTS__FOR(SequentialLookupIndex, FirstSequentialLookupIndex, OnePastLastSequentialLookupIndex)
              {
                kbts__sequential_lookup *SequentialLookup = &kbts__shape_config_SequentialLookups(ShapeConfig)[SequentialLookupIndex];

                if(SequentialLookup->LookupIndex == LookupIndex)
                {
                  FoundSequentialLookupIndex = SequentialLookupIndex;
                  Found = 1;

                  break;
                }
              }

              if(Found)
              {
                kbts__matrix_index SequentialMatrixIndex = kbts__IdSequentialLookupMatrixIndex(FoundSequentialLookupIndex, 0, SequentialLookupCount);
                if(FoundOverride->Value)
                {
                  if(Memory)
                  {
                    EnabledLookupBits[SequentialMatrixIndex.WordIndex] |= 1u << SequentialMatrixIndex.BitIndex;
                  }

                  if((FoundOverride->Value > 1) &&
                     (NonBinaryEnabledLookupCount < KBTS_MAX_SIMULTANEOUS_FEATURES))
                  {
                    kbts__enabled_lookup *NewEnabled = &NonBinaryEnabledLookups[NonBinaryEnabledLookupCount++];
                    NewEnabled->SequentialLookupIndex = (kbts_u16)FoundSequentialLookupIndex;
                    NewEnabled->Value = (kbts_u16)FoundOverride->Value;
                  }
                }
                else
                {
                  if(Memory)
                  {
                    DisabledLookupBits[SequentialMatrixIndex.WordIndex] |= 1u << SequentialMatrixIndex.BitIndex;
                  }
                }
              }
            }
          }
        }
      }
    }

    kbts__enabled_lookup *OutNonBinaryEnabledLookups = 0;
    if(NonBinaryEnabledLookupCount)
    {
      OutNonBinaryEnabledLookups = kbts__PointerPushArray(&Bump, kbts__enabled_lookup, NonBinaryEnabledLookupCount);
      if(Memory)
      {
        std::memcpy(OutNonBinaryEnabledLookups, NonBinaryEnabledLookups, sizeof(*NonBinaryEnabledLookups) * NonBinaryEnabledLookupCount);
      }
    }

    if(Memory)
    {
      Result->NonBinaryEnabledLookups = OutNonBinaryEnabledLookups;
      Result->NonBinaryEnabledLookupCount = (kbts_u32)NonBinaryEnabledLookupCount;
      Result->EnabledLookupBits = EnabledLookupBits;
      Result->DisabledLookupBits = DisabledLookupBits;
      Result->EnabledFilterFlags = EnabledFilterFlags;
      Result->DisabledFilterFlags = DisabledFilterFlags;
    }
  }

  if(!Memory)
  {
    // Pad to alignment to accept any memory address.
    *Size_ = Bump.At - (kbts_uptr)Memory + std::alignment_of<kbts_glyph_config>::value - 1;
  }

  return Result;
}

int kbts_SizeOfGlyphConfig(kbts_shape_config *ShapeConfig, kbts_feature_override *Overrides, int OverrideCount)
{
  kbts_un Result;
  kbts__PlaceGlyphConfig(ShapeConfig, Overrides, OverrideCount, 0, &Result);
  return (int)Result;
}

kbts_glyph_config *kbts_PlaceGlyphConfig(kbts_shape_config *ShapeConfig, kbts_feature_override *Overrides, int OverrideCount, void *Memory)
{
  kbts_un Size = 0;
  kbts_glyph_config *Result = kbts__PlaceGlyphConfig(ShapeConfig, Overrides, OverrideCount, Memory, &Size);
  return Result;
}

kbts_glyph_config *kbts_CreateGlyphConfig(kbts_shape_config *ShapeConfig, kbts_feature_override *Overrides, int OverrideCount, kbts_allocator_function *Allocator, void *AllocatorData)
{
  if(!Allocator)
  {
    // D4: non-QOR allocation. Default allocator fallback; see shaping/status.md.
    Allocator = kbts__DefaultAllocator;
  }

  kbts_glyph_config *Result = kbts_PlaceGlyphConfig(ShapeConfig, Overrides, OverrideCount, kbts__AllocatorAllocate(Allocator, AllocatorData, (kbts_un)kbts_SizeOfGlyphConfig(ShapeConfig, Overrides, OverrideCount)));

  if(Result)
  {
    Result->Allocator = Allocator;
    Result->AllocatorData = AllocatorData;
  }

  return Result;
}

void kbts_DestroyGlyphConfig(kbts_glyph_config *Config)
{
  if(Config && Config->Allocator)
  {
    kbts__AllocatorFree(Config->Allocator, Config->AllocatorData, Config);
  }
}

}}//qor::textshaping