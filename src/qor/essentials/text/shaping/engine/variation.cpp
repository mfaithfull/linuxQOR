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

// doc: docs/src/qor/essentials/text/shaping/engine/variation.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/blob.h"
#include "../engine/variation.h"

namespace qor{ namespace textshaping{

float kbts__Fixed16_16ToFloat(kbts__fixed16_16 X)
{
  float Result = (float)(X.Value >> 16) + (float)(X.Value & 0xFFFF) * (1.0f / 65536.0f);
  return Result;
}

float kbts__Fixed16_16ToFloatFromMemory(kbts__fixed16_16 *X)
{
  kbts__fixed16_16 Loaded;
  std::memcpy(&Loaded, X, sizeof(Loaded));
  float Result = kbts__Fixed16_16ToFloat(Loaded);
  return Result;
}

void kbts_GetVariationInfo(kbts_font *Font, int *AxisCount_, int *InstanceCount_)
{
  int AxisCount = 0;
  int InstanceCount = 0;

  if(Font && Font->Blob)
  {
    kbts__fvar *Fvar = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_FVAR, kbts__fvar);

    if(Fvar)
    {
      AxisCount = kbts__ReadU16Unaligned(&Fvar->AxisCount);
      InstanceCount = kbts__ReadU16Unaligned(&Fvar->InstanceCount);
    }
  }

  if(AxisCount_)
  {
    *AxisCount_ = AxisCount;
  }

  if(InstanceCount_)
  {
    *InstanceCount_ = InstanceCount;
  }
}

void kbts_NormalizeVariationVector(kbts_font *Font, float *VariationVector, kbts_s16 *VariationVectorNormalized)
{
  if(Font && Font->Blob &&
     VariationVector)
  {
    kbts__fvar *Fvar = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_FVAR, kbts__fvar);
    kbts__avar *Avar = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_AVAR, kbts__avar);

    if(Fvar)
    {
      kbts__variation_axis_record *Axes = KBTS__POINTER_OFFSET(kbts__variation_axis_record, Fvar, kbts__ReadU16Unaligned(&Fvar->AxesArrayOffset));
      kbts_un AxisCount = kbts__ReadU16Unaligned(&Fvar->AxisCount);

      kbts__segment_maps *SegmentMaps = Avar ? KBTS__POINTER_AFTER(kbts__segment_maps, Avar) : 0;

      KBTS__FOR(AxisIndex, 0, AxisCount)
      {
        kbts__variation_axis_record *Axis = &Axes[AxisIndex];

        kbts_un PositionMapCount = SegmentMaps ? kbts__ReadU16Unaligned(&SegmentMaps->PositionMapCount) : 0;

        float AxisMin = kbts__Fixed16_16ToFloatFromMemory(&Axis->MinValue);
        float AxisDefault = kbts__Fixed16_16ToFloatFromMemory(&Axis->DefaultValue);
        float AxisMax = kbts__Fixed16_16ToFloatFromMemory(&Axis->MaxValue);

        float InputCoord = VariationVector[AxisIndex];

        if(InputCoord < AxisMin)
        {
          InputCoord = AxisMin;
        }
        else if(InputCoord > AxisMax)
        {
          InputCoord = AxisMax;
        }

        float NormalizedInputFloat;
        if(InputCoord < AxisDefault)
        {
          NormalizedInputFloat = -(AxisDefault - InputCoord) / (AxisDefault - AxisMin);
        }
        else if (InputCoord > AxisDefault)
        {
          NormalizedInputFloat = (InputCoord - AxisDefault) / (AxisMax - AxisDefault);
        }
        else
        {
          NormalizedInputFloat = 0;
        }

        #ifdef KBTS__VARIATION_NORMALIZATION_COMPATIBILITY
        NormalizedInputFloat = (float)kbts__Floor32(NormalizedInputFloat * 65536.0f + 0.5f) / 65536.0f;
        kbts_s16 NormalizedInputFixed = (kbts_s16)(((kbts_s32)(NormalizedInputFloat * 65536.0f) + 2) >> 2);
        #else
        kbts_s16 NormalizedInputFixed = kbts__FloatToFixed2_14(NormalizedInputFloat);
        #endif

        if(PositionMapCount)
        {
          kbts__axis_value_map *AxisValueMaps = KBTS__POINTER_AFTER(kbts__axis_value_map, SegmentMaps);

          // @Speed: Binary search?
          kbts_s16 Last_From = kbts__ReadS16Unaligned(&AxisValueMaps[0].FromCoordinate);
          kbts_s16 Last_To = kbts__ReadS16Unaligned(&AxisValueMaps[0].ToCoordinate);
          float From0 = kbts__Fixed2_14ToFloat(Last_From);

          #ifdef KBTS__VARIATION_NORMALIZATION_COMPATIBILITY
          KBTS__FOR(PositionMapIndex, 1, PositionMapCount)
          {
            kbts__axis_value_map *Current = &AxisValueMaps[PositionMapIndex];
            kbts_s16 Current_From = kbts__ReadS16Unaligned(&Current->FromCoordinate);
            kbts_s16 Current_To = kbts__ReadS16Unaligned(&Current->ToCoordinate);
            float From1 = kbts__Fixed2_14ToFloat(Current_From);

            if(From1 >= NormalizedInputFloat)
            {
              float To0 = kbts__Fixed2_14ToFloat(Last_To);
              float To1 = kbts__Fixed2_14ToFloat(Current_To);

              float LerpFactor = (NormalizedInputFloat - From0) / (From1 - From0);
              float RemappedFloat = To0 + (To1 - To0) * LerpFactor;

              RemappedFloat = (float)kbts__Round32(RemappedFloat * 65536.0f);
              kbts_s16 RemappedFixed = (kbts_s16)(((kbts_s32)RemappedFloat + 2) >> 2);

              VariationVectorNormalized[AxisIndex] = RemappedFixed;

              break;
            }

            From0 = From1;
            Last_From = Current_From;
            Last_To = Current_To;
          }
          #else
          KBTS__FOR(PositionMapIndex, 1, PositionMapCount)
          {
            kbts__axis_value_map *Current = &AxisValueMaps[PositionMapIndex];
            kbts_s16 Current_From = kbts__ReadS16Unaligned(&Current->FromCoordinate);
            kbts_s16 Current_To = kbts__ReadS16Unaligned(&Current->ToCoordinate);

            if(Current_From >= NormalizedInputFixed)
            {
              float From0 = kbts__Fixed2_14ToFloat(Last_From);
              float To0 = kbts__Fixed2_14ToFloat(Last_To);
              float From1 = kbts__Fixed2_14ToFloat(Current_From);
              float To1 = kbts__Fixed2_14ToFloat(Current_To);

              float LerpFactor = (NormalizedInputFloat - From0) / (From1 - From0);
              float RemappedFloat = To0 + (To1 - To0) * LerpFactor;

              kbts_s16 RemappedFixed = kbts__FloatToFixed2_14(RemappedFloat);

              VariationVectorNormalized[AxisIndex] = RemappedFixed;

              break;
            }

            Last_From = Current_From;
            Last_To = Current_To;
          }
          #endif
        }
        else
        {
          VariationVectorNormalized[AxisIndex] = NormalizedInputFixed;
        }

        if(SegmentMaps)
        {
          kbts__axis_value_map *AxisValueMaps = KBTS__POINTER_AFTER(kbts__axis_value_map, SegmentMaps);
          SegmentMaps = (kbts__segment_maps *)(AxisValueMaps + PositionMapCount);
        }
      }
    }
  }
}

kbts_u16 kbts__StringIdFromOpenTypeStringId(kbts_u16 OpenTypeStringId)
{
  kbts_u16 Result = OpenTypeStringId;

  if(OpenTypeStringId < KBTS_FONT_INFO_STRING_ID_COUNT1)
  {
    static const kbts_u8 OpenTypeStringIdToKbts[KBTS_FONT_INFO_STRING_ID_COUNT1] = {
      KBTS_FONT_INFO_STRING_ID_COPYRIGHT,
      KBTS_FONT_INFO_STRING_ID_FAMILY,
      KBTS_FONT_INFO_STRING_ID_SUBFAMILY,
      KBTS_FONT_INFO_STRING_ID_UID,
      KBTS_FONT_INFO_STRING_ID_FULL_NAME,
      KBTS_FONT_INFO_STRING_ID_VERSION,
      KBTS_FONT_INFO_STRING_ID_POSTSCRIPT_NAME,
      KBTS_FONT_INFO_STRING_ID_TRADEMARK,
      KBTS_FONT_INFO_STRING_ID_MANUFACTURER,
      KBTS_FONT_INFO_STRING_ID_DESIGNER,
      KBTS_FONT_INFO_STRING_ID_DESCRIPTION,
      KBTS_FONT_INFO_STRING_ID_VENDOR_URL,
      KBTS_FONT_INFO_STRING_ID_DESIGNER_URL,
      KBTS_FONT_INFO_STRING_ID_LICENSE,
      KBTS_FONT_INFO_STRING_ID_LICENSE_URL,
      KBTS_FONT_INFO_STRING_ID_RESERVED,
      KBTS_FONT_INFO_STRING_ID_TYPOGRAPHIC_FAMILY,
      KBTS_FONT_INFO_STRING_ID_TYPOGRAPHIC_SUBFAMILY,
      KBTS_FONT_INFO_STRING_ID_COMPATIBLE_FULL_NAME,
      KBTS_FONT_INFO_STRING_ID_SAMPLE_TEXT,
      KBTS_FONT_INFO_STRING_ID_POSTSCRIPT_CID_FINDFONT_NAME,
      KBTS_FONT_INFO_STRING_ID_WWS_FAMILY_NAME,
      KBTS_FONT_INFO_STRING_ID_WWS_SUBFAMILY_NAME,
      KBTS_FONT_INFO_STRING_ID_LIGHT_BACKGROUND_PALETTE,
      KBTS_FONT_INFO_STRING_ID_DARK_BACKGROUND_PALETTE,
      KBTS_FONT_INFO_STRING_ID_VARIATIONS_POSTSCRIPT_NAME_PREFIX,
    };

    Result = OpenTypeStringIdToKbts[OpenTypeStringId];
  }

  return Result;
}

int kbts_GetVariationAxisInfo(kbts_font *Font, int AxisIndex, kbts_variation_axis_info *Info)
{
  int Result = 0;

  if(Font && Font->Blob)
  {
    kbts__fvar *Fvar = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_FVAR, kbts__fvar);

    if(Fvar &&
       ((unsigned)AxisIndex < kbts__ReadU16Unaligned(&Fvar->AxisCount)))
    {
      kbts__variation_axis_record *Axes = KBTS__POINTER_OFFSET(kbts__variation_axis_record, Fvar, kbts__ReadU16Unaligned(&Fvar->AxesArrayOffset));
      kbts__variation_axis_record *Axis = &Axes[AxisIndex];

      Info->Tag = kbts__ReadU32Unaligned(&Axis->Tag);
      Info->MinimumValue = kbts__Fixed16_16ToFloatFromMemory(&Axis->MinValue);
      Info->DefaultValue = kbts__Fixed16_16ToFloatFromMemory(&Axis->DefaultValue);
      Info->MaximumValue = kbts__Fixed16_16ToFloatFromMemory(&Axis->MaxValue);
      Info->Flags = kbts__ReadU16Unaligned(&Axis->Flags);
      Info->NameStringId = kbts__StringIdFromOpenTypeStringId(kbts__ReadU16Unaligned(&Axis->AxisNameId));

      Result = 1;
    }
  }

  return Result;
}

int kbts_GetVariationInstance(kbts_font *Font, int InstanceIndex, kbts_variation_instance_info *Info, float *VariationVector)
{
  int Result = 0;

  if(Font && Font->Blob)
  {
    kbts__fvar *Fvar = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_FVAR, kbts__fvar);

    if(Fvar &&
       ((unsigned)InstanceIndex < kbts__ReadU16Unaligned(&Fvar->InstanceCount)))
    {
      kbts_un AxisCount = kbts__ReadU16Unaligned(&Fvar->AxisCount);
      kbts_un InstanceSize = kbts__ReadU16Unaligned(&Fvar->InstanceSize);
      kbts__variation_axis_record *Axes = KBTS__POINTER_OFFSET(kbts__variation_axis_record, Fvar, kbts__ReadU16Unaligned(&Fvar->AxesArrayOffset));
      kbts__instance_record *Instance = KBTS__POINTER_OFFSET(kbts__instance_record, Axes, AxisCount * kbts__ReadU16Unaligned(&Fvar->AxisSize) + InstanceIndex * InstanceSize);
      kbts__fixed16_16 *InstanceCoordinates = KBTS__POINTER_AFTER(kbts__fixed16_16, Instance);
      kbts_u16 *PostscriptNameId = (kbts_u16 *)(InstanceCoordinates + AxisCount);

      kbts_variation_instance_flags Flags = 0;
      kbts_u16 PostscriptNameStringId = 0xFFFF;
      if(InstanceSize == (AxisCount * sizeof(kbts__fixed16_16) + 6))
      {
        Flags |= KBTS_VARIATION_INSTANCE_FLAG_HAS_POSTSCRIPT_NAME;
        PostscriptNameStringId = kbts__ReadU16Unaligned(PostscriptNameId);
      }

      Info->SubfamilyNameStringId = kbts__StringIdFromOpenTypeStringId(kbts__ReadU16Unaligned(&Instance->SubfamilyNameId));
      Info->PostscriptNameStringId = kbts__StringIdFromOpenTypeStringId(PostscriptNameStringId);
      Info->Flags = Flags;

      if(VariationVector)
      {
        KBTS__FOR(AxisIndex, 0, AxisCount)
        {
          VariationVector[AxisIndex] = kbts__Fixed16_16ToFloatFromMemory(&InstanceCoordinates[AxisIndex]);
        }
      }

      Result = 1;
    }
  }

  return Result;
}

int kbts__IsNan32(float X)
{
  int Result = (X != X);
  return Result;
}

float kbts_FontMetric(kbts_font *Font, kbts_u32 Tag, float *VariationVector)
{
  float Result = 0;

  if(Font && Font->Blob)
  {
    if(VariationVector)
    {
      kbts__mvar *Mvar = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_MVAR, kbts__mvar);

      if(Mvar)
      {
        kbts__mvar_value_record *FoundValueRecord = 0;

        char *AtValueRecords = KBTS__POINTER_AFTER(char, Mvar);
        kbts_un Mvar_ValueRecordCount = kbts__ReadU16Unaligned(&Mvar->ValueRecordCount);
        KBTS__FOR(ValueRecordIndex, 0, Mvar_ValueRecordCount)
        {
          kbts__mvar_value_record *ValueRecord = (kbts__mvar_value_record *)AtValueRecords;

          if(kbts__ReadU32Unaligned(&ValueRecord->Tag) == Tag)
          {
            FoundValueRecord = ValueRecord;

            break;
          }

          AtValueRecords += kbts__ReadU16Unaligned(&Mvar->ValueRecordSize);
        }

        if(FoundValueRecord)
        {
          kbts__item_variation_store *Store = KBTS__POINTER_OFFSET(kbts__item_variation_store, Mvar, kbts__ReadU16Unaligned(&Mvar->ItemVariationStoreOffset));
          kbts_u32 *Store_VariationRegionListOffset = kbts__item_variation_store_VariationRegionListOffset(Store);

          kbts__variation_region_list *VariationRegionList = KBTS__POINTER_OFFSET(kbts__variation_region_list, Store, kbts__ReadU32Unaligned(Store_VariationRegionListOffset));
          // @Hardcoded
          if(kbts__ReadU16Unaligned(&VariationRegionList->AxisCount) <= 64)
          {
            kbts_s16 VariationVectorNormalized[64];
            kbts_NormalizeVariationVector(Font, VariationVector, (kbts_s16 *)VariationVectorNormalized);

            Result = kbts__ItemVariationStoreDelta(Store, kbts__ReadU16Unaligned(&FoundValueRecord->DeltaSetOuterIndex), kbts__ReadU16Unaligned(&FoundValueRecord->DeltaSetInnerIndex), VariationVectorNormalized);
          }
        }
      }
      else
      {
        // No valid variation table. Fall back to static font info.
        kbts_font_info2_2 Info;
        Info.Base.Size = sizeof(Info);
        kbts_GetFontInfo2(Font, &Info.Base);

        switch(Tag)
        {
        case KBTS_FOURCC('v', 'a', 's', 'c'): Result = (float)Info.Ascent; break;
        case KBTS_FOURCC('v', 'd', 's', 'c'): Result = (float)Info.Descent; break;
        case KBTS_FOURCC('v', 'l', 'g', 'p'): Result = (float)Info.LineGap; break;
        case KBTS_FOURCC('c', 'p', 'h', 't'): Result = (float)Info.CapitalHeight; break;
        }
      }
    }
  }

  return Result;
}

}}//qor::textshaping