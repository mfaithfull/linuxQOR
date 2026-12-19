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

// doc: docs/src/qor/essentials/text/shaping/font/ttf_unpack.md

#ifndef QOR_PP_H_TEXT_SHAPING_FONT_TTF_UNPACK
#define QOR_PP_H_TEXT_SHAPING_FONT_TTF_UNPACK

namespace qor{ namespace textshaping{
//
// Unpack functions for TTF structs.
//

typedef struct kbts__script_pointer
{
  kbts_u32 Tag;
  kbts__ot_script *Script;
} kbts__script_pointer;

typedef struct kbts__langsys_pointer
{
  kbts_u32 Tag;
  kbts__langsys *Langsys;
} kbts__langsys_pointer;

typedef struct kbts__feature_pointer
{
  kbts_u32 Tag;
  kbts__feature *Feature;
} kbts__feature_pointer;

typedef struct kbts__feature_variation_pointer
{
  kbts__condition_set *ConditionSet;
  kbts__feature_table_substitution *FeatureTableSubstitution;
} kbts__feature_variation_pointer;

typedef struct kbts__feature_substitution_pointer
{
  kbts_u16 SubstitutedFeatureIndex;
  kbts__feature *AlternateFeature;
} kbts__feature_substitution_pointer;

typedef struct kbts__cmap_subtable_pointer
{
  kbts_u16 PlatformId;
  kbts_u16 EncodingId;
  kbts_u16 *Subtable;
} kbts__cmap_subtable_pointer;

typedef struct kbts__unpacked_chained_sequence_rule
{
  kbts_u16 *Input;
  kbts_u16 *Backtrack;
  kbts_u16 *Lookahead;
  kbts__sequence_lookup_record *Records;

  kbts_u16 BacktrackCount;
  kbts_u16 InputCount;
  kbts_u16 LookaheadCount;
  kbts_u16 RecordCount;
} kbts__unpacked_chained_sequence_rule;

typedef struct kbts__unpacked_chained_sequence_context_3
{
  kbts_u16 *BacktrackCoverageOffsets;
  kbts_u16 *InputCoverageOffsets;
  kbts_u16 *LookaheadCoverageOffsets;
  kbts__sequence_lookup_record *Records;

  kbts_u16 BacktrackCount;
  kbts_u16 InputCount;
  kbts_u16 LookaheadCount;
  kbts_u16 RecordCount;
} kbts__unpacked_chained_sequence_context_3;

typedef struct kbts__unpacked_reverse_chain_substitution
{
  kbts_u16 *BacktrackCoverageOffsets;
  kbts_u16 *LookaheadCoverageOffsets;
  kbts_u16 *SubstituteGlyphIds;

  kbts_u16 BacktrackCount;
  kbts_u16 LookaheadCount;
  kbts_u16 GlyphCount;
} kbts__unpacked_reverse_chain_substitution;

typedef struct kbts__unpacked_value_record
{
  kbts_u16 Size;

  kbts_s16 PlacementX;
  kbts_s16 PlacementY;
  kbts_s16 AdvanceX;
  kbts_s16 AdvanceY;
  kbts__device *PlacementXDevice;
  kbts__device *PlacementYDevice;
  kbts__device *AdvanceXDevice;
  kbts__device *AdvanceYDevice;
} kbts__unpacked_value_record;

typedef struct kbts__resolved_value_record
{
  kbts_s16 PlacementX;
  kbts_s16 PlacementY;
  kbts_s16 AdvanceX;
  kbts_s16 AdvanceY;
} kbts__resolved_value_record;

static kbts__unpacked_value_record kbts__UnpackValueRecord(void *Parent, kbts_u16 Format, kbts_u16 *Record)
{
  kbts__unpacked_value_record Result = KBTS__ZERO;

  kbts_u16 *At = Record;

  if(Format & KBTS__VALUE_FORMAT_X_PLACEMENT)
  {
    Result.PlacementX = kbts__ReadS16Unaligned((kbts_s16 *)At);
    At += 1;
  }
  if(Format & KBTS__VALUE_FORMAT_Y_PLACEMENT)
  {
    Result.PlacementY = kbts__ReadS16Unaligned((kbts_s16 *)At);
    At += 1;
  }
  if(Format & KBTS__VALUE_FORMAT_X_ADVANCE)
  {
    Result.AdvanceX = kbts__ReadS16Unaligned((kbts_s16 *)At);
    At += 1;
  }
  if(Format & KBTS__VALUE_FORMAT_Y_ADVANCE)
  {
    Result.AdvanceY = kbts__ReadS16Unaligned((kbts_s16 *)At);
    At += 1;
  }
  if(Format & KBTS__VALUE_FORMAT_X_PLACEMENT_DEVICE)
  {
    kbts_u16 Offset = kbts__ReadU16Unaligned(At);
    At += 1;

    if(Offset)
    {
      Result.PlacementXDevice = KBTS__POINTER_OFFSET(kbts__device, Parent, Offset);
    }
  }
  if(Format & KBTS__VALUE_FORMAT_Y_PLACEMENT_DEVICE)
  {
    kbts_u16 Offset = kbts__ReadU16Unaligned(At);
    At += 1;

    if(Offset)
    {
      Result.PlacementYDevice = KBTS__POINTER_OFFSET(kbts__device, Parent, Offset);
    }
  }
  if(Format & KBTS__VALUE_FORMAT_X_ADVANCE_DEVICE)
  {
    kbts_u16 Offset = kbts__ReadU16Unaligned(At);
    At += 1;

    if(Offset)
    {
      Result.AdvanceXDevice = KBTS__POINTER_OFFSET(kbts__device, Parent, Offset);
    }
  }
  if(Format & KBTS__VALUE_FORMAT_Y_ADVANCE_DEVICE)
  {
    kbts_u16 Offset = kbts__ReadU16Unaligned(At);
    At += 1;

    if(Offset)
    {
      Result.AdvanceYDevice = KBTS__POINTER_OFFSET(kbts__device, Parent, Offset);
    }
  }

  Result.Size = (kbts_u16)(At - Record);

  return Result;
}

static kbts_s16 kbts__FloatToFixed2_14(float X)
{
  kbts_s32 Result;

  if(X <= -1.0f)
  {
    Result = 0xC000;
  }
  else if(X >= 1.0f)
  {
    Result = 0x4000;
  }
  else
  {
    Result = kbts__Round32(X * (1 << 14));
  }

  return (kbts_s16)Result;
}

static float kbts__Fixed2_14ToFloat(kbts_s16 X)
{
  float Result = (float)X * (1.0f / (float)(1 << 14));
  return Result;
}

static float kbts__ItemVariationStoreDelta(kbts__item_variation_store *Store, kbts_un DeltaSetOuterIndex, kbts_un DeltaSetInnerIndex, kbts_s16 *VariationVectorNormalized)
{
  float Result = 0;

  if(VariationVectorNormalized &&
     Store)
  {
    kbts_u32 *Store_VariationRegionListOffset = kbts__item_variation_store_VariationRegionListOffset(Store);
    kbts_u16 *Store_ItemVariationDataCount = kbts__item_variation_store_ItemVariationDataCount(Store);
    kbts_u32 *Store_ItemVariationDataOffsets = kbts__item_variation_store_ItemVariationDataOffsets(Store);

    kbts_un VariationDataCount = kbts__ReadU16Unaligned(Store_ItemVariationDataCount);

    if(DeltaSetOuterIndex < VariationDataCount)
    {
      kbts_un ItemVariationDataOffset = kbts__ReadU32Unaligned(&Store_ItemVariationDataOffsets[DeltaSetOuterIndex]);

      if(ItemVariationDataOffset)
      {
        kbts_un VariationRegionListOffset = kbts__ReadU32Unaligned(Store_VariationRegionListOffset);

        kbts__variation_region_list *VariationRegionList = KBTS__POINTER_OFFSET(kbts__variation_region_list, Store, VariationRegionListOffset);
        kbts__region_axis_coordinates *RegionAxisCoordinates = KBTS__POINTER_AFTER(kbts__region_axis_coordinates, VariationRegionList);
        kbts__item_variation_data *ItemVariationData = KBTS__POINTER_OFFSET(kbts__item_variation_data, Store, ItemVariationDataOffset);
        kbts_u16 *RegionIndices = KBTS__POINTER_AFTER(kbts_u16, ItemVariationData);

        kbts_un AxisCount = kbts__ReadU16Unaligned(&VariationRegionList->AxisCount);
        kbts_un RegionIndexCount = kbts__ReadU16Unaligned(&ItemVariationData->RegionIndexCount);
        kbts_un WordDeltaCount = kbts__ReadU16Unaligned(&ItemVariationData->WordDeltaCount);

        char *Deltas = (char *)(RegionIndices + RegionIndexCount);
        kbts_s16 *WordDeltas = (kbts_s16 *)(Deltas + DeltaSetInnerIndex * (WordDeltaCount + RegionIndexCount));
        kbts_s8 *HalfWordDeltas = (kbts_s8 *)(WordDeltas + WordDeltaCount);

        KBTS__FOR(RegionIndexIndex, 0, RegionIndexCount)
        {
          kbts_un RegionIndex = kbts__ReadU16Unaligned(&RegionIndices[RegionIndexIndex]);
          kbts__region_axis_coordinates *RegionCoords = &RegionAxisCoordinates[RegionIndex * AxisCount];

          float RegionDelta = 0;
          if(RegionIndexIndex < WordDeltaCount)
          {
            RegionDelta = (float)kbts__ReadS16Unaligned(&WordDeltas[RegionIndexIndex]);
          }
          else
          {
            RegionDelta = (float)HalfWordDeltas[RegionIndexIndex - WordDeltaCount];
          }

          float RegionFactor = 1;

          KBTS__FOR(AxisIndex, 0, AxisCount)
          {
            kbts_s16 InputFixed = VariationVectorNormalized[AxisIndex];

            kbts__region_axis_coordinates *RegionAxis = &RegionCoords[AxisIndex];
            kbts_s16 LowFixed = kbts__ReadS16Unaligned(&RegionAxis->StartCoord);
            kbts_s16 PeakFixed = kbts__ReadS16Unaligned(&RegionAxis->PeakCoord);
            kbts_s16 HighFixed = kbts__ReadS16Unaligned(&RegionAxis->EndCoord);

            if(PeakFixed &&
               (LowFixed <= PeakFixed) &&
               (PeakFixed <= HighFixed) &&
               !((LowFixed < 0) && (HighFixed > 0) && (PeakFixed != 0)) &&
               (InputFixed != PeakFixed))
            {
              float AxisFactor = 0;

              if((InputFixed >= LowFixed) &&
                 (InputFixed <= HighFixed))
              {
                // @Cleanup: Why don't we just compute the factor, and then check for bounds and NaN afterwards?
                float InputFloat = kbts__Fixed2_14ToFloat(InputFixed);
                float PeakFloat = kbts__Fixed2_14ToFloat(PeakFixed);

                if(InputFixed < PeakFixed)
                {
                  float LowFloat = kbts__Fixed2_14ToFloat(LowFixed);

                  AxisFactor = (InputFloat - LowFloat) / (PeakFloat - LowFloat);
                }
                else
                {
                  float HighFloat = kbts__Fixed2_14ToFloat(HighFixed);

                  AxisFactor = (HighFloat - InputFloat) / (HighFloat - PeakFloat);
                }
              }

              RegionFactor *= AxisFactor;
            }

            if(RegionFactor == 0)
            {
              break;
            }
          }

          Result += RegionDelta * RegionFactor;
        }
      }
    }
  }

  return Result;
}

static float kbts__ResolveDevice(kbts__item_variation_store *Store, kbts_s16 *VariationVectorNormalized, kbts__device *Device)
{
  float Result = 0;

  if(VariationVectorNormalized &&
     (kbts__ReadU16Unaligned(&Device->DeltaFormat) == 0x8000))
  {
    Result = kbts__ItemVariationStoreDelta(Store, kbts__ReadU16Unaligned(&Device->U.VariationIndex.DeltaSetOuterIndex), kbts__ReadU16Unaligned(&Device->U.VariationIndex.DeltaSetInnerIndex), VariationVectorNormalized);
  }

  return Result;
}

static kbts__resolved_value_record kbts__ResolveValueRecord(kbts_shape_scratchpad *Scratchpad, void *Parent, kbts_u16 Format, kbts_u16 *Record)
{
  kbts__resolved_value_record Result = KBTS__ZERO;

  kbts_u16 *At = Record;

  if(Format & KBTS__VALUE_FORMAT_X_PLACEMENT)
  {
    Result.PlacementX = kbts__ReadS16Unaligned((kbts_s16 *)At);
    At += 1;
  }
  if(Format & KBTS__VALUE_FORMAT_Y_PLACEMENT)
  {
    Result.PlacementY = kbts__ReadS16Unaligned((kbts_s16 *)At);
    At += 1;
  }
  if(Format & KBTS__VALUE_FORMAT_X_ADVANCE)
  {
    Result.AdvanceX = kbts__ReadS16Unaligned((kbts_s16 *)At);
    At += 1;
  }
  if(Format & KBTS__VALUE_FORMAT_Y_ADVANCE)
  {
    Result.AdvanceY = kbts__ReadS16Unaligned((kbts_s16 *)At);
    At += 1;
  }
  if(Format & (KBTS__VALUE_FORMAT_X_PLACEMENT_DEVICE |
               KBTS__VALUE_FORMAT_Y_PLACEMENT_DEVICE |
               KBTS__VALUE_FORMAT_X_ADVANCE_DEVICE |
               KBTS__VALUE_FORMAT_Y_ADVANCE_DEVICE))
  {
    kbts__item_variation_store *Store = Scratchpad->GdefItemVariationStore;
    kbts_s16 *VariationVectorNormalized = Scratchpad->VariationVectorNormalized;

    if(Format & KBTS__VALUE_FORMAT_X_PLACEMENT_DEVICE)
    {
      kbts_u16 Offset = kbts__ReadU16Unaligned(At);
      At += 1;

      if(Offset)
      {
        kbts__device *PlacementXDevice = KBTS__POINTER_OFFSET(kbts__device, Parent, Offset);
        float DeviceDelta = kbts__ResolveDevice(Store, VariationVectorNormalized, PlacementXDevice);
        Result.PlacementX += (kbts_s16)kbts__Round32(DeviceDelta);
      }
    }
    if(Format & KBTS__VALUE_FORMAT_Y_PLACEMENT_DEVICE)
    {
      kbts_u16 Offset = kbts__ReadU16Unaligned(At);
      At += 1;

      if(Offset)
      {
        kbts__device *PlacementYDevice = KBTS__POINTER_OFFSET(kbts__device, Parent, Offset);
        float DeviceDelta = kbts__ResolveDevice(Store, VariationVectorNormalized, PlacementYDevice);
        Result.PlacementY += (kbts_s16)kbts__Round32(DeviceDelta);
      }
    }
    if(Format & KBTS__VALUE_FORMAT_X_ADVANCE_DEVICE)
    {
      kbts_u16 Offset = kbts__ReadU16Unaligned(At);
      At += 1;

      if(Offset)
      {
        kbts__device *AdvanceXDevice = KBTS__POINTER_OFFSET(kbts__device, Parent, Offset);
        float DeviceDelta = kbts__ResolveDevice(Store, VariationVectorNormalized, AdvanceXDevice);
        Result.AdvanceX += (kbts_s16)kbts__Round32(DeviceDelta);
      }
    }
    if(Format & KBTS__VALUE_FORMAT_Y_ADVANCE_DEVICE)
    {
      kbts_u16 Offset = kbts__ReadU16Unaligned(At);
      At += 1;

      if(Offset)
      {
        kbts__device *AdvanceYDevice = KBTS__POINTER_OFFSET(kbts__device, Parent, Offset);
        float DeviceDelta = kbts__ResolveDevice(Store, VariationVectorNormalized, AdvanceYDevice);
        Result.AdvanceY += (kbts_s16)kbts__Round32(DeviceDelta);
      }
    }
  }

  return Result;
}

static kbts__unpacked_reverse_chain_substitution kbts__UnpackReverseChainSubstitution(kbts__reverse_chain_substitution *Subst, int ByteSwap)
{
  kbts__unpacked_reverse_chain_substitution Result;

  Result.BacktrackCoverageOffsets = KBTS__POINTER_AFTER(kbts_u16, Subst);
  Result.BacktrackCount = kbts__ReadU16Unaligned(&Subst->BacktrackGlyphCount);
  if(ByteSwap)
  {
    Result.BacktrackCount = kbts__ByteSwap16(Result.BacktrackCount);
  }

  Result.LookaheadCoverageOffsets = Result.BacktrackCoverageOffsets + Result.BacktrackCount + 1;
  Result.LookaheadCount = kbts__ReadU16Unaligned(&Result.BacktrackCoverageOffsets[Result.BacktrackCount]);
  if(ByteSwap)
  {
    Result.LookaheadCount = kbts__ByteSwap16(Result.LookaheadCount);
  }

  Result.SubstituteGlyphIds = Result.LookaheadCoverageOffsets + Result.LookaheadCount + 1;
  Result.GlyphCount = kbts__ReadU16Unaligned(&Result.LookaheadCoverageOffsets[Result.LookaheadCount]);
  if(ByteSwap)
  {
    Result.GlyphCount = kbts__ByteSwap16(Result.GlyphCount);
  }

  return Result;
}

static kbts__unpacked_chained_sequence_rule kbts__UnpackChainedSequenceRule(kbts__chained_sequence_rule *Rule, int ByteSwap)
{
  kbts__unpacked_chained_sequence_rule Result;

  Result.Backtrack = KBTS__POINTER_AFTER(kbts_u16, Rule);
  Result.BacktrackCount = kbts__ReadU16Unaligned(&Rule->BacktrackGlyphCount);
  if(ByteSwap)
  {
    Result.BacktrackCount = kbts__ByteSwap16(Result.BacktrackCount);
  }

  Result.Input = Result.Backtrack + Result.BacktrackCount + 1;
  Result.InputCount = kbts__ReadU16Unaligned(&Result.Backtrack[Result.BacktrackCount]);
  if(ByteSwap)
  {
    Result.InputCount = kbts__ByteSwap16(Result.InputCount);
  }

  Result.Lookahead = Result.Input + Result.InputCount;
  Result.LookaheadCount = kbts__ReadU16Unaligned(&Result.Input[Result.InputCount - 1]);
  if(ByteSwap)
  {
    Result.LookaheadCount = kbts__ByteSwap16(Result.LookaheadCount);
  }

  Result.Records = (kbts__sequence_lookup_record *)(Result.Lookahead + Result.LookaheadCount + 1);
  Result.RecordCount = kbts__ReadU16Unaligned(&Result.Lookahead[Result.LookaheadCount]);
  if(ByteSwap)
  {
    Result.RecordCount = kbts__ByteSwap16(Result.RecordCount);
  }

  return Result;
}

static kbts__unpacked_chained_sequence_context_3 kbts__UnpackChainedSequenceContext3(kbts__chained_sequence_context_3 *Subst, int ByteSwap)
{
  kbts__unpacked_chained_sequence_context_3 Result;

  Result.BacktrackCoverageOffsets = KBTS__POINTER_AFTER(kbts_u16, Subst);
  Result.BacktrackCount = kbts__ReadU16Unaligned(&Subst->BacktrackGlyphCount);
  if(ByteSwap)
  {
    Result.BacktrackCount = kbts__ByteSwap16(Result.BacktrackCount);
  }

  Result.InputCoverageOffsets = Result.BacktrackCoverageOffsets + Result.BacktrackCount + 1;
  Result.InputCount = kbts__ReadU16Unaligned(&Result.BacktrackCoverageOffsets[Result.BacktrackCount]);
  if(ByteSwap)
  {
    Result.InputCount = kbts__ByteSwap16(Result.InputCount);
  }

  Result.LookaheadCoverageOffsets = Result.InputCoverageOffsets + Result.InputCount + 1;
  Result.LookaheadCount = kbts__ReadU16Unaligned(&Result.InputCoverageOffsets[Result.InputCount]);
  if(ByteSwap)
  {
    Result.LookaheadCount = kbts__ByteSwap16(Result.LookaheadCount);
  }

  Result.Records = (kbts__sequence_lookup_record *)(Result.LookaheadCoverageOffsets + Result.LookaheadCount + 1);
  Result.RecordCount = kbts__ReadU16Unaligned(&Result.LookaheadCoverageOffsets[Result.LookaheadCount]);
  if(ByteSwap)
  {
    Result.RecordCount = kbts__ByteSwap16(Result.RecordCount);
  }

  return Result;
}

typedef struct kbts__unpacked_lookup
{
  kbts_u16 *SubtableOffsets;
  kbts__coverage *MarkFilteringSet;
  kbts_u16 Type;
  kbts_u16 Flags;
  kbts_u16 SubtableCount;
} kbts__unpacked_lookup;

static kbts__unpacked_lookup kbts__UnpackLookup(kbts__gdef *Gdef, kbts__lookup *Lookup)
{
  kbts__unpacked_lookup Result = KBTS__ZERO;

  Result.Type = kbts__ReadU16Unaligned(&Lookup->Type);
  Result.Flags = kbts__ReadU16Unaligned(&Lookup->Flag);
  Result.SubtableCount = kbts__ReadU16Unaligned(&Lookup->SubtableCount);
  Result.SubtableOffsets = KBTS__POINTER_AFTER(kbts_u16, Lookup);
  if(Result.Flags & KBTS__LOOKUP_FLAG_USE_MARK_FILTERING_SET)
  {
    kbts_u16 MarkFilteringSetIndex = kbts__ReadU16Unaligned(&Result.SubtableOffsets[Result.SubtableCount]);

    if(Gdef && kbts__ReadU16Unaligned(&Gdef->MarkGlyphSetsDefinitionOffset))
    {
      kbts__mark_glyph_sets *MarkGlyphSets = KBTS__POINTER_OFFSET(kbts__mark_glyph_sets, Gdef, kbts__ReadU16Unaligned(&Gdef->MarkGlyphSetsDefinitionOffset));

      if(kbts__ReadU16Unaligned(&MarkGlyphSets->MarkGlyphSetCount) > MarkFilteringSetIndex)
      {
        kbts_u32 *CoverageOffsets = KBTS__POINTER_AFTER(kbts_u32, MarkGlyphSets);
        kbts_un CoverageOffset = kbts__ReadU32Unaligned(&CoverageOffsets[MarkFilteringSetIndex]);
        Result.MarkFilteringSet = KBTS__POINTER_OFFSET(kbts__coverage, MarkGlyphSets, CoverageOffset);
      }
    }
  }

  return Result;
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_UNPACK
