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

// doc: docs/src/qor/essentials/text/shaping/font/ttf_byteswap_tables.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_access.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"

namespace qor{ namespace textshaping{

int TSLookupBeginsWithCoverage(TS_shaping_table ShapingTable, uint16_t LookupType, uint16_t Format)
{
  int Result = 0;
  if(ShapingTable == QOR_PP_TS_SHAPING_TABLE_GSUB)
  {
    Result = (LookupType != 7) && (Format != 3);
  }
  else
  {
    Result = (LookupType != 9) && (Format != 3);
  }
  return Result;
}

// Except for lookup tables 5.3, 6.3 and 7, all tables begin with (uint16_t Format, uint16_t CoverageOffset).
int TSGsubLookupBeginsWithCoverage(uint16_t LookupType, uint16_t Format)
{
  int Result = TSLookupBeginsWithCoverage(QOR_PP_TS_SHAPING_TABLE_GSUB, LookupType, Format);
  return Result;
}

int TSGposLookupBeginsWithCoverage(uint16_t LookupType, uint16_t Format)
{
  int Result = TSLookupBeginsWithCoverage(QOR_PP_TS_SHAPING_TABLE_GPOS, LookupType, Format);
  return Result;
}

void TSByteSwapFeature(TSbyteswap_context *Context, size_t OnePastLastLookupIndex, TSfeature *Feature)
{
  uint16_t *LookupIndices = QOR_PP_TS__POINTER_AFTER(uint16_t, Feature);
  if(!TSAddressIsMarked(Context, Feature) &&
     TSByteSwapArray16Context(Context, &Feature->FeatureParamsOffset, 2))
  {
    size_t Feature_LookupIndexCount = TSReadU16Unaligned(&Feature->LookupIndexCount);
    if(TSByteSwapArray16Context(Context, LookupIndices, Feature_LookupIndexCount))
    {
      // Clip out-of-bounds lookup indices.
      size_t ValidLookupIndexCount = 0;
      QOR_PP_TS__FOR(LookupIndexIndex, 0, Feature_LookupIndexCount)
      {
        uint16_t LookupIndex = TSReadU16Unaligned(&LookupIndices[LookupIndexIndex]);

        if(LookupIndex < OnePastLastLookupIndex)
        {
          TSWriteU16Unaligned_(&LookupIndices[ValidLookupIndexCount++], LookupIndex);
        }
      }

      // We require lookup indices to be sorted per feature for the lookup application order to match Harfbuzz.
      // Lookup indices are _typically_ sorted per feature, but we can't assume it is always the case.
      QOR_PP_TS__FOR(Iter, 0, ValidLookupIndexCount)
      {
        QOR_PP_TS__FOR(IndexIndex, 1, ValidLookupIndexCount)
        {
          uint16_t Left = TSReadU16Unaligned(&LookupIndices[IndexIndex - 1]);
          uint16_t Right = TSReadU16Unaligned(&LookupIndices[IndexIndex]);

          if(Left > Right)
          {
            TSWriteU16Unaligned_(&LookupIndices[IndexIndex - 1], Right);
            TSWriteU16Unaligned_(&LookupIndices[IndexIndex], Left);
          }
        }
      }

      #ifdef QOR_PP_TS_DUMP
      QOR_PP_TS__FOR(LookupIndexIndex, 0, ValidLookupIndexCount)
      {
        QOR_PP_TS_DUMPF("  Lookup index %u\n", TSReadU16Unaligned(&LookupIndices[LookupIndexIndex]));
      }
      #endif

      TSWriteU16Unaligned_(&Feature->LookupIndexCount, (uint16_t)ValidLookupIndexCount);
    }
  }
}

void TSByteSwapGsubGposCommon(TSbyteswap_context *Context, TSgsub_gpos *Header)
{
  TSByteSwapArray16Context(Context, &Header->Major, 5);
  uint16_t Header_Minor = TSReadU16Unaligned(&Header->Minor);

  if(Header_Minor == 1)
  {
    TSByteSwap32InPlaceContext(Context, &Header->FeatureVariationsOffset, 0);
  }

  size_t OnePastLastLookupIndex;
  {
    TSlookup_list *LookupList = QOR_PP_TS__POINTER_OFFSET(TSlookup_list, Header, TSReadU16Unaligned(&Header->LookupListOffset));

    if(!TSByteSwap16InPlaceContext(Context, &LookupList->Count, &OnePastLastLookupIndex))
    {
      return;
    }
  }

  TSscript_list *ScriptList = QOR_PP_TS__POINTER_OFFSET(TSscript_list, Header, TSReadU16Unaligned(&Header->ScriptListOffset));
  size_t ScriptListScriptCount;
  if(TSByteSwap16InPlaceContext(Context, &ScriptList->Count, &ScriptListScriptCount))
  {
    TSscript_record *ScriptRecords = QOR_PP_TS__POINTER_AFTER(TSscript_record, ScriptList);

    if((char *)(ScriptRecords + ScriptListScriptCount) > Context->BoundsEnd)
    {
      Context->ErrorInCurrentBounds = 1;
      return;
    }

    QOR_PP_TS__FOR(It, 0, ScriptListScriptCount)
    {
      TSscript_record *Record = &ScriptRecords[It];
      TSMarkOkToReadContext(Context, &Record->Tag, sizeof(Record->Tag));

      size_t RecordScriptOffset;
      if(TSByteSwap16InPlaceContext(Context, &Record->Offset, &RecordScriptOffset))
      {
        QOR_PP_TS_DUMPF("Script %.4s\n", (char *)&Record->Tag);

        TSot_script *Script = QOR_PP_TS__POINTER_OFFSET(TSot_script, ScriptList, RecordScriptOffset);

        size_t ScriptLangsysCount;
        if(TSByteSwap16InPlaceContext(Context, &Script->DefaultLangsysOffset, 0) &&
           TSByteSwap16InPlaceContext(Context, &Script->Count, &ScriptLangsysCount))
        {
          TSlangsys *DefaultLangsys = TSGetDefaultLangsys(Script);

          if(DefaultLangsys &&
             TSByteSwapArray16Context(Context, &DefaultLangsys->LookupOrderOffset, 3))
          {
            size_t FeatureIndexCount = TSReadU16Unaligned(&DefaultLangsys->FeatureIndexCount);
            TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, DefaultLangsys), FeatureIndexCount);
          }

          TSlangsys_record *LangsysRecords = QOR_PP_TS__POINTER_AFTER(TSlangsys_record, Script);
          QOR_PP_TS__FOR(LangsysIndex, 0, ScriptLangsysCount)
          {
            TSlangsys_record *LangsysRecord = &LangsysRecords[LangsysIndex];
            TSMarkOkToReadContext(Context, &LangsysRecord->Tag, sizeof(LangsysRecord->Tag));
            size_t LangsysRecord_Offset;
            if(TSByteSwap16InPlaceContext(Context, &LangsysRecord->Offset, &LangsysRecord_Offset))
            {
              TSlangsys *Langsys = QOR_PP_TS__POINTER_OFFSET(TSlangsys, Script, LangsysRecord_Offset);
              if(TSByteSwapArray16Context(Context, &Langsys->LookupOrderOffset, 3))
              {
                TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Langsys), TSReadU16Unaligned(&Langsys->FeatureIndexCount));
              }
            }
          }

#  ifdef QOR_PP_TS_DUMP
          if(DefaultLangsys)
          {
            QOR_PP_TS_DUMPF("  Default langsys @ %zu\n", (char *)DefaultLangsys - Context->FileBase);
            QOR_PP_TS_DUMPF("    Lookup order offset %u\n", TSReadU16Unaligned(&DefaultLangsys->LookupOrderOffset));
            QOR_PP_TS_DUMPF("    Required feature %u\n", TSReadU16Unaligned(&DefaultLangsys->RequiredFeatureIndex));
            uint16_t *FeatureIndices = QOR_PP_TS__POINTER_AFTER(uint16_t, DefaultLangsys);
            QOR_PP_TS__FOR(FeatureIndexIndex, 0, TSReadU16Unaligned(&DefaultLangsys->FeatureIndexCount))
            {
              QOR_PP_TS_DUMPF("      Feature %u\n", TSReadU16Unaligned(&FeatureIndices[FeatureIndexIndex]));
            }
          }

          QOR_PP_TS__FOR(LangsysIndex, 0, ScriptLangsysCount)
          {
            TSlangsys_record *LangsysRecord = &LangsysRecords[LangsysIndex];
            size_t LangsysRecord_Offset = TSReadU16Unaligned(&LangsysRecord->Offset);

            TSlangsys *Langsys = QOR_PP_TS__POINTER_OFFSET(TSlangsys, Script, LangsysRecord_Offset);
            QOR_PP_TS_DUMPF("    Langsys %.4s @ %zu\n", (char *)&LangsysRecord->Tag, (char *)Script + LangsysRecord_Offset - Context->FileBase);
            QOR_PP_TS_DUMPF("    Lookup order offset %u\n"
                       "    Required feature %u\n",
                       TSReadU16Unaligned(&Langsys->LookupOrderOffset), TSReadU16Unaligned(&Langsys->RequiredFeatureIndex));
            uint16_t *FeatureIndices = QOR_PP_TS__POINTER_AFTER(uint16_t, Langsys);
            size_t Langsys_FeatureIndexCount = TSReadU16Unaligned(&Langsys->FeatureIndexCount);
            QOR_PP_TS__FOR(FeatureIndexIndex, 0, Langsys_FeatureIndexCount)
            {
              QOR_PP_TS_DUMPF("      Feature %u\n", TSReadU16Unaligned(&FeatureIndices[FeatureIndexIndex]));
            }
          }
  #  endif
        }
      }
    }

    size_t Header_FeatureVariationsOffset = TSReadU32Unaligned(&Header->FeatureVariationsOffset);
    if((Header_Minor == 1) && Header_FeatureVariationsOffset)
    {
      TSfeature_variations *FeatureVariations = QOR_PP_TS__POINTER_OFFSET(TSfeature_variations, Header, Header_FeatureVariationsOffset);

      size_t FeatureVariations_RecordCount;
      if(TSByteSwapArray16Context(Context, &FeatureVariations->Major, 2) &&
         TSByteSwap32InPlaceContext(Context, &FeatureVariations->RecordCount, &FeatureVariations_RecordCount))
      {
        TSfeature_variation_record *Records = QOR_PP_TS__POINTER_AFTER(TSfeature_variation_record, FeatureVariations);

        QOR_PP_TS__FOR(VariationIndex, 0, FeatureVariations_RecordCount)
        {
          TSfeature_variation_record *Record = &Records[VariationIndex];

          if(TSByteSwapArray32Context(Context, &Record->ConditionSetOffset, 2))
          {
            size_t ConditionSetOffset = TSReadU32Unaligned(&Record->ConditionSetOffset);
            if(ConditionSetOffset)
            {
              TScondition_set *Set = QOR_PP_TS__POINTER_OFFSET(TScondition_set, FeatureVariations, ConditionSetOffset);
              size_t Set_Count;
              if(TSByteSwap16InPlaceContext(Context, &Set->Count, &Set_Count))
              {
                uint32_t *ConditionOffsets = QOR_PP_TS__POINTER_AFTER(uint32_t, Set);
                if(TSByteSwapArray32Context(Context, ConditionOffsets, Set_Count))
                {
                  QOR_PP_TS__FOR(ConditionIndex, 0, Set_Count)
                  {
                    size_t ConditionOffset = TSReadU32Unaligned(&ConditionOffsets[ConditionIndex]);
                    TScondition_1 *Condition = QOR_PP_TS__POINTER_OFFSET(TScondition_1, Set, ConditionOffset);

                    TSByteSwapArray16Context(Context, &Condition->Format, 4);
                  }
                }
              }
            }

            size_t FeatureTableSubstitutionOffset = TSReadU32Unaligned(&Record->FeatureTableSubstitutionOffset);
            if(FeatureTableSubstitutionOffset)
            {
              TSfeature_table_substitution *FeatureSubst = QOR_PP_TS__POINTER_OFFSET(TSfeature_table_substitution, FeatureVariations, FeatureTableSubstitutionOffset);
              if(TSByteSwapArray16Context(Context, &FeatureSubst->Major, 3))
              {
                TSfeature_table_substitution_record *SubstRecords = QOR_PP_TS__POINTER_AFTER(TSfeature_table_substitution_record, FeatureSubst);
                size_t FeatureSubst_Count = TSReadU16Unaligned(&FeatureSubst->Count);
                QOR_PP_TS__FOR(SubstRecordIndex, 0, FeatureSubst_Count)
                {
                  TSfeature_table_substitution_record *SubstRecord = &SubstRecords[SubstRecordIndex];
                  if(TSByteSwap16InPlaceContext(Context, &SubstRecord->FeatureIndex, 0))
                  {
                    size_t SubstRecord_AlternateFeatureOffset;
                    if(TSByteSwap32InPlaceContext(Context, &SubstRecord->AlternateFeatureOffset, &SubstRecord_AlternateFeatureOffset))
                    {
                      TSfeature *Feature = QOR_PP_TS__POINTER_OFFSET(TSfeature, FeatureSubst, SubstRecord_AlternateFeatureOffset);
                      TSByteSwapFeature(Context, OnePastLastLookupIndex, Feature);
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }

  TSfeature_list *FeatureList = QOR_PP_TS__POINTER_OFFSET(TSfeature_list, Header, TSReadU16Unaligned(&Header->FeatureListOffset));
  size_t FeatureList_Count;
  if(TSByteSwap16InPlaceContext(Context, &FeatureList->Count, &FeatureList_Count))
  {
    TSfeature_record *FeatureRecords = QOR_PP_TS__POINTER_AFTER(TSfeature_record, FeatureList);
    QOR_PP_TS__FOR(FeatureRecordIndex, 0, FeatureList_Count)
    {
      TSfeature_record *FeatureRecord = &FeatureRecords[FeatureRecordIndex];

      QOR_PP_TS_DUMPF("Feature %llu %.4s\n", FeatureRecordIndex, (char *)&FeatureRecord->Tag);

      TSMarkOkToReadContext(Context, &FeatureRecord->Tag, 4);
      size_t FeatureRecord_Offset;
      if(TSByteSwap16InPlaceContext(Context, &FeatureRecord->Offset, &FeatureRecord_Offset))
      {
        TSfeature *Feature = QOR_PP_TS__POINTER_OFFSET(TSfeature, FeatureList, FeatureRecord_Offset);
        TSByteSwapFeature(Context, OnePastLastLookupIndex, Feature);
      }
    }
  }
}

bool TSByteSwapLookup(TSbyteswap_context *Context, TSlookup *Lookup)
{
  bool Result = 0;

  if(!TSAddressIsMarked(Context, Lookup))
  {
    Result = 1;

    TSByteSwapArray16Context(Context, &Lookup->Type, 3);
    uint16_t *SubtableOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Lookup);

    size_t U16Count = TSReadU16Unaligned(&Lookup->SubtableCount);
    if(TSReadU16Unaligned(&Lookup->Flag) & QOR_PP_TS__LOOKUP_FLAG_USE_MARK_FILTERING_SET)
    {
      U16Count += 1;
    }

    TSByteSwapArray16Context(Context, SubtableOffsets, U16Count);
  }

  return Result;
}

void TSByteSwapCoverage(TSbyteswap_context *Context, TScoverage *Coverage)
{
  if(!TSAddressIsMarked(Context, Coverage))
  {
    TSByteSwapArray16Context(Context, &Coverage->Format, 2);

    size_t U16Count = 0;
    uint16_t Coverage_Format = TSReadU16Unaligned(&Coverage->Format);
    size_t Coverage_Count = TSReadU16Unaligned(&Coverage->Count);

    if(Coverage_Format == 1)
    {
      U16Count = Coverage_Count;
    }
    else if(Coverage_Format == 2)
    {
      U16Count = Coverage_Count * 3;
    }

    TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Coverage), U16Count);
  }
}

void TSByteSwapDevice(TSbyteswap_context *Context, TSdevice *Device)
{
  if(!TSAddressIsMarked(Context, Device))
  {

    if(TSByteSwapArray16Context(Context, &Device->U.Device.StartSize, 3))
    {
      /* @Incomplete
      if(TSReadU16Unaligned(&Device->DeltaFormat) <= 3)
      {
      }
      */
    }
  }
}

void TSByteSwapAnchor(TSbyteswap_context *Context, TSanchor *Anchor)
{
  size_t Anchor_Format;
  if(!TSAddressIsMarked(Context, Anchor) &&
     TSByteSwap16InPlaceContext(Context, &Anchor->Format, &Anchor_Format))
  {
    size_t U16Count = 2;
    if(Anchor_Format == 2)
    {
      U16Count = 3;
    }
    else if(Anchor_Format == 3)
    {
      U16Count = 4;
    }

    TSByteSwapArray16Context(Context, (uint16_t *)&Anchor->X, U16Count);

    if(Anchor_Format == 3)
    {
      TSdevice *XDevice = QOR_PP_TS__POINTER_OFFSET(TSdevice, Anchor, Anchor->U.XDeviceOffset);
      TSByteSwapDevice(Context, XDevice);

      TSdevice *YDevice = QOR_PP_TS__POINTER_OFFSET(TSdevice, Anchor, Anchor->YDeviceOffset);
      TSByteSwapDevice(Context, YDevice);
    }
  }
}

void TSByteSwapBaseArray(TSbyteswap_context *Context, uint16_t MarkClassCount, TSbase_array *Array)
{
  if(!TSAddressIsMarked(Context, Array))
  {
    size_t Array_BaseCount;
    if(TSByteSwap16InPlaceContext(Context, &Array->BaseCount, &Array_BaseCount))
    {
      uint16_t *BaseAnchorOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Array);
      if(TSByteSwapArray16Context(Context, BaseAnchorOffsets, Array_BaseCount * MarkClassCount))
      {
        QOR_PP_TS__FOR(OffsetIndex, 0, Array_BaseCount * MarkClassCount)
        {
          uint16_t Offset = TSReadU16Unaligned(&BaseAnchorOffsets[OffsetIndex]);

          if(Offset)
          {
            TSByteSwapAnchor(Context, QOR_PP_TS__POINTER_OFFSET(TSanchor, Array, Offset));
          }
        }
      }
    }
  }
}

TSunpacked_value_record TSByteSwapValueRecord(TSbyteswap_context *Context, void *Parent, uint16_t ValueFormat, uint16_t *Record)
{
  TSunpacked_value_record Result = QOR_PP_TS__ZERO;

  if(ValueFormat &&
     !TSAddressIsMarked(Context, Record))
  {
    size_t U16Count = TSPopCount32(ValueFormat);

    TSByteSwapArray16Context(Context, Record, U16Count);

    Result = TSUnpackValueRecord(Parent, ValueFormat, Record);

    TSByteSwapDevice(Context, Result.PlacementXDevice);
    TSByteSwapDevice(Context, Result.PlacementYDevice);
    TSByteSwapDevice(Context, Result.AdvanceXDevice);
    TSByteSwapDevice(Context, Result.AdvanceYDevice);
  }

  return Result;
}

size_t TSDeltaSetIndexMapBytesPerEntry(TSdelta_set_index_map *Map)
{
  size_t Result = ((Map->EntryFormat >> 4) & 0x3) + 1;
  return Result;
}

size_t TSDeltaSetIndexMapBitsPerInnerIndex(TSdelta_set_index_map *Map)
{
  size_t Result = (Map->EntryFormat & 0xF) + 1;
  return Result;
}

void TSByteSwapDeltaSetIndexMap(TSbyteswap_context *Context, TSdelta_set_index_map *Map)
{
  if(!TSAddressIsMarked(Context, Map) &&
     TSMarkOkToReadContext(Context, Map, 2))
  {
    size_t MinimumSize = sizeof(*Map) + ((Map->Format == 0) ? sizeof(uint16_t) : sizeof(uint32_t));
    size_t BytesPerEntry = TSDeltaSetIndexMapBytesPerEntry(Map);

    if(QOR_PP_TS__POINTER_OFFSET(char, Map, MinimumSize) <= Context->FileEnd)
    {
      char *Entries = 0;
      size_t EntryCount = 0;

      switch(Map->Format)
      {
      case 0:
      {
        uint16_t *MapCount = QOR_PP_TS__POINTER_AFTER(uint16_t, Map);
        size_t MapCount_;
        if(TSByteSwap16InPlaceContext(Context, MapCount, &MapCount_))
        {
          Entries = QOR_PP_TS__POINTER_AFTER(char, MapCount);
          EntryCount = MapCount_;
        }
      } break;

      case 1:
      {
        uint32_t *MapCount = QOR_PP_TS__POINTER_AFTER(uint32_t, Map);
        size_t MapCount_;
        if(TSByteSwap32InPlaceContext(Context, MapCount, &MapCount_))
        {
          Entries = QOR_PP_TS__POINTER_AFTER(char, MapCount);
          EntryCount = MapCount_;
        }
      } break;
      }

      if((Entries + EntryCount * BytesPerEntry) > Context->FileEnd)
      {
        Context->ErrorInCurrentBounds |= 1;
      }

      // If BytesPerEntry == 1, we have nothing to byteswap.
      switch(BytesPerEntry)
      {
      case 1: break; // Nothing to do.

      case 2:
      {
        TSByteSwapArray16Context(Context, (uint16_t *)Entries, EntryCount);
      } break;

      case 3:
      {
        // Unfortunately, this can happen. UGH.
        // We don't bother byteswapping 24-bit integers because they are dumb anyway.
        TSMarkOkToReadContext(Context, Entries, EntryCount * BytesPerEntry);
      } break;

      case 4:
      {
        TSByteSwapArray32Context(Context, (uint32_t *)Entries, EntryCount);
      } break;

      default: Context->ErrorInCurrentBounds |= 1; break;
      }
    }
    else
    {
      Context->ErrorInCurrentBounds |= 1;
    }
  }
}

void TSByteSwapItemVariationStore(TSbyteswap_context *Context, TSitem_variation_store *Store)
{
  if(!TSAddressIsMarked(Context, Store))
  {
    uint32_t *Store_VariationRegionListOffset = TSitem_variation_store_VariationRegionListOffset(Store);
    uint16_t *Store_ItemVariationDataCount = TSitem_variation_store_ItemVariationDataCount(Store);
    uint32_t *Store_ItemVariationDataOffsets = TSitem_variation_store_ItemVariationDataOffsets(Store);

    if(TSByteSwap16InPlaceContext(Context, &Store->Format, 0))
    {
      size_t VariationRegionListOffset;
      size_t ItemVariationDataCount;
      if(TSByteSwap32InPlaceContext(Context, Store_VariationRegionListOffset, &VariationRegionListOffset) &&
         TSByteSwap16InPlaceContext(Context, Store_ItemVariationDataCount, &ItemVariationDataCount))
      {
        TSvariation_region_list *VariationRegionList = QOR_PP_TS__POINTER_OFFSET(TSvariation_region_list, Store, VariationRegionListOffset);
        TSregion_axis_coordinates *RegionAxes = QOR_PP_TS__POINTER_AFTER(TSregion_axis_coordinates, VariationRegionList);

        if(TSByteSwapArray16Context(Context, &VariationRegionList->AxisCount, 2))
        {
          size_t VariationRegionList_RegionCount = TSReadU16Unaligned(&VariationRegionList->RegionCount);
          size_t VariationRegionList_AxisCount = TSReadU16Unaligned(&VariationRegionList->AxisCount);

          TSByteSwapArray16Context(Context, (uint16_t *)RegionAxes, VariationRegionList_RegionCount * VariationRegionList_AxisCount * 3);
        }

        if(!Context->ErrorInCurrentBounds &&
           TSByteSwapArray32Context(Context, Store_ItemVariationDataOffsets, ItemVariationDataCount))
        {
          QOR_PP_TS__FOR(ItemVariationDataIndex, 0, ItemVariationDataCount)
          {
            size_t Offset = TSReadU32Unaligned(&Store_ItemVariationDataOffsets[ItemVariationDataIndex]);

            if(Offset)
            {
              TSitem_variation_data *Data = QOR_PP_TS__POINTER_OFFSET(TSitem_variation_data, Store, Offset);

              if(TSByteSwapArray16Context(Context, &Data->ItemCount, 3))
              {
                uint16_t *RegionIndices = QOR_PP_TS__POINTER_AFTER(uint16_t, Data);
                size_t Data_RegionIndexCount = TSReadU16Unaligned(&Data->RegionIndexCount);
                if(TSByteSwapArray16Context(Context, RegionIndices, Data_RegionIndexCount))
                {
                  // From the Microsoft docs:
                  //   The LONG_WORDS flag should only be used in top-level tables that include
                  //   32-bit values that can be variable - currently, only the COLR table.
                  // As such, we do not care about (Data->WordDeltaCount & 0x8000).

                  size_t WordDeltaCount = TSReadU16Unaligned(&Data->WordDeltaCount) & 0x7FFF;

                  char *DeltaRow = (char *)(RegionIndices + Data_RegionIndexCount);
                  size_t DeltaRowSize = Data_RegionIndexCount + WordDeltaCount;
                  size_t Data_ItemCount = TSReadU16Unaligned(&Data->ItemCount);
                  QOR_PP_TS__FOR(DataItemIndex, 0, Data_ItemCount)
                  {
                    if(!TSByteSwapArray16Context(Context, (uint16_t *)DeltaRow, WordDeltaCount))
                    {
                      break;
                    }

                    DeltaRow += DeltaRowSize;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

void TSByteSwapMarkArray(TSbyteswap_context *Context, TSmark_array *MarkArray)
{
  size_t MarkArray_Count;
  if(!TSAddressIsMarked(Context, MarkArray) &&
     TSByteSwap16InPlaceContext(Context, &MarkArray->Count, &MarkArray_Count) &&
     TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, MarkArray), MarkArray_Count * 2))
  {
    TSmark_record *MarkRecords = QOR_PP_TS__POINTER_AFTER(TSmark_record, MarkArray);
    QOR_PP_TS__FOR(MarkRecordIndex, 0, MarkArray_Count)
    {
      TSmark_record *MarkRecord = &MarkRecords[MarkRecordIndex];
      size_t MarkRecord_AnchorOffset = TSReadU16Unaligned(&MarkRecord->AnchorOffset);

      TSByteSwapAnchor(Context, QOR_PP_TS__POINTER_OFFSET(TSanchor, MarkArray, MarkRecord_AnchorOffset));
    }
  }
}

void TSByteSwapChainedSequenceRuleSet(TSbyteswap_context *Context, TSchained_sequence_rule_set *Set)
{
  if(!TSAddressIsMarked(Context, Set))
  {
    size_t Set_Count;
    if(TSByteSwap16InPlaceContext(Context, &Set->Count, &Set_Count) &&
       TSByteSwapArray16Context(Context, QOR_PP_TS__POINTER_AFTER(uint16_t, Set), Set_Count))
    {
      QOR_PP_TS__FOR(RuleIndex, 0, Set_Count)
      {
        TSchained_sequence_rule *Rule = TSGetChainedSequenceRule(Set, RuleIndex);

        if(!TSAddressIsMarked(Context, Rule))
        {
          size_t BacktrackCount;
          if(TSByteSwap16InPlaceContext(Context, &Rule->BacktrackGlyphCount, &BacktrackCount))
          {
            uint16_t *Backtrack = QOR_PP_TS__POINTER_AFTER(uint16_t, Rule);
            if(TSByteSwapArray16Context(Context, Backtrack, BacktrackCount))
            {
              size_t InputCount;
              if(TSByteSwap16InPlaceContext(Context, &Backtrack[BacktrackCount], &InputCount))
              {
                uint16_t *Input = Backtrack + BacktrackCount + 1;
                if(TSByteSwapArray16Context(Context, Input, InputCount))
                {
                  size_t LookaheadCount;
                  if(TSByteSwap16InPlaceContext(Context, &Input[InputCount - 1], &LookaheadCount))
                  {
                    uint16_t *Lookahead = Input + InputCount;
                    if(TSByteSwapArray16Context(Context, Lookahead, LookaheadCount))
                    {
                      size_t RecordCount;
                      if(TSByteSwap16InPlaceContext(Context, &Lookahead[LookaheadCount], &RecordCount))
                      {
                        TSsequence_lookup_record *Records = (TSsequence_lookup_record *)(Lookahead + LookaheadCount + 1);
                        TSByteSwapArray16Context(Context, &Records->SequenceIndex, RecordCount * 2);
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

}}//qor::textshaping