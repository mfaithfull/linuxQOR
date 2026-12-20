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

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"

namespace qor{ namespace textshaping{

TSunpacked_value_record TSUnpackValueRecord(void *Parent, uint16_t Format, uint16_t *Record)
{
  TSunpacked_value_record Result = QOR_PP_TS__ZERO;

  uint16_t *At = Record;

  if(Format & QOR_PP_TS__VALUE_FORMAT_X_PLACEMENT)
  {
    Result.PlacementX = TSReadS16Unaligned((int16_t *)At);
    At += 1;
  }
  if(Format & QOR_PP_TS__VALUE_FORMAT_Y_PLACEMENT)
  {
    Result.PlacementY = TSReadS16Unaligned((int16_t *)At);
    At += 1;
  }
  if(Format & QOR_PP_TS__VALUE_FORMAT_X_ADVANCE)
  {
    Result.AdvanceX = TSReadS16Unaligned((int16_t *)At);
    At += 1;
  }
  if(Format & QOR_PP_TS__VALUE_FORMAT_Y_ADVANCE)
  {
    Result.AdvanceY = TSReadS16Unaligned((int16_t *)At);
    At += 1;
  }
  if(Format & QOR_PP_TS__VALUE_FORMAT_X_PLACEMENT_DEVICE)
  {
    uint16_t Offset = TSReadU16Unaligned(At);
    At += 1;

    if(Offset)
    {
      Result.PlacementXDevice = QOR_PP_TS__POINTER_OFFSET(TSdevice, Parent, Offset);
    }
  }
  if(Format & QOR_PP_TS__VALUE_FORMAT_Y_PLACEMENT_DEVICE)
  {
    uint16_t Offset = TSReadU16Unaligned(At);
    At += 1;

    if(Offset)
    {
      Result.PlacementYDevice = QOR_PP_TS__POINTER_OFFSET(TSdevice, Parent, Offset);
    }
  }
  if(Format & QOR_PP_TS__VALUE_FORMAT_X_ADVANCE_DEVICE)
  {
    uint16_t Offset = TSReadU16Unaligned(At);
    At += 1;

    if(Offset)
    {
      Result.AdvanceXDevice = QOR_PP_TS__POINTER_OFFSET(TSdevice, Parent, Offset);
    }
  }
  if(Format & QOR_PP_TS__VALUE_FORMAT_Y_ADVANCE_DEVICE)
  {
    uint16_t Offset = TSReadU16Unaligned(At);
    At += 1;

    if(Offset)
    {
      Result.AdvanceYDevice = QOR_PP_TS__POINTER_OFFSET(TSdevice, Parent, Offset);
    }
  }

  Result.Size = (uint16_t)(At - Record);

  return Result;
}

int16_t TSFloatToFixed2_14(float X)
{
  int32_t Result;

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
    Result = TSRound32(X * (1 << 14));
  }

  return (int16_t)Result;
}

float TSFixed2_14ToFloat(int16_t X)
{
  float Result = (float)X * (1.0f / (float)(1 << 14));
  return Result;
}

float TSItemVariationStoreDelta(TSitem_variation_store *Store, size_t DeltaSetOuterIndex, size_t DeltaSetInnerIndex, int16_t *VariationVectorNormalized)
{
  float Result = 0;

  if(VariationVectorNormalized &&
     Store)
  {
    uint32_t *Store_VariationRegionListOffset = TSitem_variation_store_VariationRegionListOffset(Store);
    uint16_t *Store_ItemVariationDataCount = TSitem_variation_store_ItemVariationDataCount(Store);
    uint32_t *Store_ItemVariationDataOffsets = TSitem_variation_store_ItemVariationDataOffsets(Store);

    size_t VariationDataCount = TSReadU16Unaligned(Store_ItemVariationDataCount);

    if(DeltaSetOuterIndex < VariationDataCount)
    {
      size_t ItemVariationDataOffset = TSReadU32Unaligned(&Store_ItemVariationDataOffsets[DeltaSetOuterIndex]);

      if(ItemVariationDataOffset)
      {
        size_t VariationRegionListOffset = TSReadU32Unaligned(Store_VariationRegionListOffset);

        TSvariation_region_list *VariationRegionList = QOR_PP_TS__POINTER_OFFSET(TSvariation_region_list, Store, VariationRegionListOffset);
        TSregion_axis_coordinates *RegionAxisCoordinates = QOR_PP_TS__POINTER_AFTER(TSregion_axis_coordinates, VariationRegionList);
        TSitem_variation_data *ItemVariationData = QOR_PP_TS__POINTER_OFFSET(TSitem_variation_data, Store, ItemVariationDataOffset);
        uint16_t *RegionIndices = QOR_PP_TS__POINTER_AFTER(uint16_t, ItemVariationData);

        size_t AxisCount = TSReadU16Unaligned(&VariationRegionList->AxisCount);
        size_t RegionIndexCount = TSReadU16Unaligned(&ItemVariationData->RegionIndexCount);
        size_t WordDeltaCount = TSReadU16Unaligned(&ItemVariationData->WordDeltaCount);

        char *Deltas = (char *)(RegionIndices + RegionIndexCount);
        int16_t *WordDeltas = (int16_t *)(Deltas + DeltaSetInnerIndex * (WordDeltaCount + RegionIndexCount));
        int8_t *HalfWordDeltas = (int8_t *)(WordDeltas + WordDeltaCount);

        QOR_PP_TS__FOR(RegionIndexIndex, 0, RegionIndexCount)
        {
          size_t RegionIndex = TSReadU16Unaligned(&RegionIndices[RegionIndexIndex]);
          TSregion_axis_coordinates *RegionCoords = &RegionAxisCoordinates[RegionIndex * AxisCount];

          float RegionDelta = 0;
          if(RegionIndexIndex < WordDeltaCount)
          {
            RegionDelta = (float)TSReadS16Unaligned(&WordDeltas[RegionIndexIndex]);
          }
          else
          {
            RegionDelta = (float)HalfWordDeltas[RegionIndexIndex - WordDeltaCount];
          }

          float RegionFactor = 1;

          QOR_PP_TS__FOR(AxisIndex, 0, AxisCount)
          {
            int16_t InputFixed = VariationVectorNormalized[AxisIndex];

            TSregion_axis_coordinates *RegionAxis = &RegionCoords[AxisIndex];
            int16_t LowFixed = TSReadS16Unaligned(&RegionAxis->StartCoord);
            int16_t PeakFixed = TSReadS16Unaligned(&RegionAxis->PeakCoord);
            int16_t HighFixed = TSReadS16Unaligned(&RegionAxis->EndCoord);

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
                float InputFloat = TSFixed2_14ToFloat(InputFixed);
                float PeakFloat = TSFixed2_14ToFloat(PeakFixed);

                if(InputFixed < PeakFixed)
                {
                  float LowFloat = TSFixed2_14ToFloat(LowFixed);

                  AxisFactor = (InputFloat - LowFloat) / (PeakFloat - LowFloat);
                }
                else
                {
                  float HighFloat = TSFixed2_14ToFloat(HighFixed);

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

float TSResolveDevice(TSitem_variation_store *Store, int16_t *VariationVectorNormalized, TSdevice *Device)
{
  float Result = 0;

  if(VariationVectorNormalized &&
     (TSReadU16Unaligned(&Device->DeltaFormat) == 0x8000))
  {
    Result = TSItemVariationStoreDelta(Store, TSReadU16Unaligned(&Device->U.VariationIndex.DeltaSetOuterIndex), TSReadU16Unaligned(&Device->U.VariationIndex.DeltaSetInnerIndex), VariationVectorNormalized);
  }

  return Result;
}

TSresolved_value_record TSResolveValueRecord(TS_shape_scratchpad *Scratchpad, void *Parent, uint16_t Format, uint16_t *Record)
{
  TSresolved_value_record Result = QOR_PP_TS__ZERO;

  uint16_t *At = Record;

  if(Format & QOR_PP_TS__VALUE_FORMAT_X_PLACEMENT)
  {
    Result.PlacementX = TSReadS16Unaligned((int16_t *)At);
    At += 1;
  }
  if(Format & QOR_PP_TS__VALUE_FORMAT_Y_PLACEMENT)
  {
    Result.PlacementY = TSReadS16Unaligned((int16_t *)At);
    At += 1;
  }
  if(Format & QOR_PP_TS__VALUE_FORMAT_X_ADVANCE)
  {
    Result.AdvanceX = TSReadS16Unaligned((int16_t *)At);
    At += 1;
  }
  if(Format & QOR_PP_TS__VALUE_FORMAT_Y_ADVANCE)
  {
    Result.AdvanceY = TSReadS16Unaligned((int16_t *)At);
    At += 1;
  }
  if(Format & (QOR_PP_TS__VALUE_FORMAT_X_PLACEMENT_DEVICE |
               QOR_PP_TS__VALUE_FORMAT_Y_PLACEMENT_DEVICE |
               QOR_PP_TS__VALUE_FORMAT_X_ADVANCE_DEVICE |
               QOR_PP_TS__VALUE_FORMAT_Y_ADVANCE_DEVICE))
  {
    TSitem_variation_store *Store = Scratchpad->GdefItemVariationStore;
    int16_t *VariationVectorNormalized = Scratchpad->VariationVectorNormalized;

    if(Format & QOR_PP_TS__VALUE_FORMAT_X_PLACEMENT_DEVICE)
    {
      uint16_t Offset = TSReadU16Unaligned(At);
      At += 1;

      if(Offset)
      {
        TSdevice *PlacementXDevice = QOR_PP_TS__POINTER_OFFSET(TSdevice, Parent, Offset);
        float DeviceDelta = TSResolveDevice(Store, VariationVectorNormalized, PlacementXDevice);
        Result.PlacementX += (int16_t)TSRound32(DeviceDelta);
      }
    }
    if(Format & QOR_PP_TS__VALUE_FORMAT_Y_PLACEMENT_DEVICE)
    {
      uint16_t Offset = TSReadU16Unaligned(At);
      At += 1;

      if(Offset)
      {
        TSdevice *PlacementYDevice = QOR_PP_TS__POINTER_OFFSET(TSdevice, Parent, Offset);
        float DeviceDelta = TSResolveDevice(Store, VariationVectorNormalized, PlacementYDevice);
        Result.PlacementY += (int16_t)TSRound32(DeviceDelta);
      }
    }
    if(Format & QOR_PP_TS__VALUE_FORMAT_X_ADVANCE_DEVICE)
    {
      uint16_t Offset = TSReadU16Unaligned(At);
      At += 1;

      if(Offset)
      {
        TSdevice *AdvanceXDevice = QOR_PP_TS__POINTER_OFFSET(TSdevice, Parent, Offset);
        float DeviceDelta = TSResolveDevice(Store, VariationVectorNormalized, AdvanceXDevice);
        Result.AdvanceX += (int16_t)TSRound32(DeviceDelta);
      }
    }
    if(Format & QOR_PP_TS__VALUE_FORMAT_Y_ADVANCE_DEVICE)
    {
      uint16_t Offset = TSReadU16Unaligned(At);
      At += 1;

      if(Offset)
      {
        TSdevice *AdvanceYDevice = QOR_PP_TS__POINTER_OFFSET(TSdevice, Parent, Offset);
        float DeviceDelta = TSResolveDevice(Store, VariationVectorNormalized, AdvanceYDevice);
        Result.AdvanceY += (int16_t)TSRound32(DeviceDelta);
      }
    }
  }

  return Result;
}

TSunpacked_reverse_chain_substitution TSUnpackReverseChainSubstitution(TSreverse_chain_substitution *Subst, int ByteSwap)
{
  TSunpacked_reverse_chain_substitution Result;

  Result.BacktrackCoverageOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
  Result.BacktrackCount = TSReadU16Unaligned(&Subst->BacktrackGlyphCount);
  if(ByteSwap)
  {
    Result.BacktrackCount = TSByteSwap16(Result.BacktrackCount);
  }

  Result.LookaheadCoverageOffsets = Result.BacktrackCoverageOffsets + Result.BacktrackCount + 1;
  Result.LookaheadCount = TSReadU16Unaligned(&Result.BacktrackCoverageOffsets[Result.BacktrackCount]);
  if(ByteSwap)
  {
    Result.LookaheadCount = TSByteSwap16(Result.LookaheadCount);
  }

  Result.SubstituteGlyphIds = Result.LookaheadCoverageOffsets + Result.LookaheadCount + 1;
  Result.GlyphCount = TSReadU16Unaligned(&Result.LookaheadCoverageOffsets[Result.LookaheadCount]);
  if(ByteSwap)
  {
    Result.GlyphCount = TSByteSwap16(Result.GlyphCount);
  }

  return Result;
}

TSunpacked_chained_sequence_rule TSUnpackChainedSequenceRule(TSchained_sequence_rule *Rule, int ByteSwap)
{
  TSunpacked_chained_sequence_rule Result;

  Result.Backtrack = QOR_PP_TS__POINTER_AFTER(uint16_t, Rule);
  Result.BacktrackCount = TSReadU16Unaligned(&Rule->BacktrackGlyphCount);
  if(ByteSwap)
  {
    Result.BacktrackCount = TSByteSwap16(Result.BacktrackCount);
  }

  Result.Input = Result.Backtrack + Result.BacktrackCount + 1;
  Result.InputCount = TSReadU16Unaligned(&Result.Backtrack[Result.BacktrackCount]);
  if(ByteSwap)
  {
    Result.InputCount = TSByteSwap16(Result.InputCount);
  }

  Result.Lookahead = Result.Input + Result.InputCount;
  Result.LookaheadCount = TSReadU16Unaligned(&Result.Input[Result.InputCount - 1]);
  if(ByteSwap)
  {
    Result.LookaheadCount = TSByteSwap16(Result.LookaheadCount);
  }

  Result.Records = (TSsequence_lookup_record *)(Result.Lookahead + Result.LookaheadCount + 1);
  Result.RecordCount = TSReadU16Unaligned(&Result.Lookahead[Result.LookaheadCount]);
  if(ByteSwap)
  {
    Result.RecordCount = TSByteSwap16(Result.RecordCount);
  }

  return Result;
}

TSunpacked_chained_sequence_context_3 TSUnpackChainedSequenceContext3(TSchained_sequence_context_3 *Subst, int ByteSwap)
{
  TSunpacked_chained_sequence_context_3 Result;

  Result.BacktrackCoverageOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
  Result.BacktrackCount = TSReadU16Unaligned(&Subst->BacktrackGlyphCount);
  if(ByteSwap)
  {
    Result.BacktrackCount = TSByteSwap16(Result.BacktrackCount);
  }

  Result.InputCoverageOffsets = Result.BacktrackCoverageOffsets + Result.BacktrackCount + 1;
  Result.InputCount = TSReadU16Unaligned(&Result.BacktrackCoverageOffsets[Result.BacktrackCount]);
  if(ByteSwap)
  {
    Result.InputCount = TSByteSwap16(Result.InputCount);
  }

  Result.LookaheadCoverageOffsets = Result.InputCoverageOffsets + Result.InputCount + 1;
  Result.LookaheadCount = TSReadU16Unaligned(&Result.InputCoverageOffsets[Result.InputCount]);
  if(ByteSwap)
  {
    Result.LookaheadCount = TSByteSwap16(Result.LookaheadCount);
  }

  Result.Records = (TSsequence_lookup_record *)(Result.LookaheadCoverageOffsets + Result.LookaheadCount + 1);
  Result.RecordCount = TSReadU16Unaligned(&Result.LookaheadCoverageOffsets[Result.LookaheadCount]);
  if(ByteSwap)
  {
    Result.RecordCount = TSByteSwap16(Result.RecordCount);
  }

  return Result;
}

TSunpacked_lookup TSUnpackLookup(TSgdef *Gdef, TSlookup *Lookup)
{
  TSunpacked_lookup Result = QOR_PP_TS__ZERO;

  Result.Type = TSReadU16Unaligned(&Lookup->Type);
  Result.Flags = TSReadU16Unaligned(&Lookup->Flag);
  Result.SubtableCount = TSReadU16Unaligned(&Lookup->SubtableCount);
  Result.SubtableOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Lookup);
  if(Result.Flags & QOR_PP_TS__LOOKUP_FLAG_USE_MARK_FILTERING_SET)
  {
    uint16_t MarkFilteringSetIndex = TSReadU16Unaligned(&Result.SubtableOffsets[Result.SubtableCount]);

    if(Gdef && TSReadU16Unaligned(&Gdef->MarkGlyphSetsDefinitionOffset))
    {
      TSmark_glyph_sets *MarkGlyphSets = QOR_PP_TS__POINTER_OFFSET(TSmark_glyph_sets, Gdef, TSReadU16Unaligned(&Gdef->MarkGlyphSetsDefinitionOffset));

      if(TSReadU16Unaligned(&MarkGlyphSets->MarkGlyphSetCount) > MarkFilteringSetIndex)
      {
        uint32_t *CoverageOffsets = QOR_PP_TS__POINTER_AFTER(uint32_t, MarkGlyphSets);
        size_t CoverageOffset = TSReadU32Unaligned(&CoverageOffsets[MarkFilteringSetIndex]);
        Result.MarkFilteringSet = QOR_PP_TS__POINTER_OFFSET(TScoverage, MarkGlyphSets, CoverageOffset);
      }
    }
  }

  return Result;
}

}}//qor::textshaping