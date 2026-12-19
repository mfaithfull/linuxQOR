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

#ifndef QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP_TABLES
#define QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP_TABLES

namespace qor{ namespace textshaping{

typedef struct kbts__cover_glyph_result
{
  int Valid;
  kbts_u32 Index;
} kbts__cover_glyph_result;

static int kbts__LookupBeginsWithCoverage(kbts_shaping_table ShapingTable, kbts_u16 LookupType, kbts_u16 Format)
{
  int Result = 0;
  if(ShapingTable == KBTS_SHAPING_TABLE_GSUB)
  {
    Result = (LookupType != 7) && (Format != 3);
  }
  else
  {
    Result = (LookupType != 9) && (Format != 3);
  }
  return Result;
}

// Except for lookup tables 5.3, 6.3 and 7, all tables begin with (kbts_u16 Format, kbts_u16 CoverageOffset).
qor_pp_forceinline int kbts__GsubLookupBeginsWithCoverage(kbts_u16 LookupType, kbts_u16 Format)
{
  int Result = kbts__LookupBeginsWithCoverage(KBTS_SHAPING_TABLE_GSUB, LookupType, Format);
  return Result;
}

qor_pp_forceinline int kbts__GposLookupBeginsWithCoverage(kbts_u16 LookupType, kbts_u16 Format)
{
  int Result = kbts__LookupBeginsWithCoverage(KBTS_SHAPING_TABLE_GPOS, LookupType, Format);
  return Result;
}

static void kbts__ByteSwapFeature(kbts__byteswap_context *Context, kbts_un OnePastLastLookupIndex, kbts__feature *Feature)
{
  kbts_u16 *LookupIndices = KBTS__POINTER_AFTER(kbts_u16, Feature);
  if(!kbts__AddressIsMarked(Context, Feature) &&
     kbts__ByteSwapArray16Context(Context, &Feature->FeatureParamsOffset, 2))
  {
    kbts_un Feature_LookupIndexCount = kbts__ReadU16Unaligned(&Feature->LookupIndexCount);
    if(kbts__ByteSwapArray16Context(Context, LookupIndices, Feature_LookupIndexCount))
    {
      // Clip out-of-bounds lookup indices.
      kbts_un ValidLookupIndexCount = 0;
      KBTS__FOR(LookupIndexIndex, 0, Feature_LookupIndexCount)
      {
        kbts_u16 LookupIndex = kbts__ReadU16Unaligned(&LookupIndices[LookupIndexIndex]);

        if(LookupIndex < OnePastLastLookupIndex)
        {
          kbts__WriteU16Unaligned_(&LookupIndices[ValidLookupIndexCount++], LookupIndex);
        }
      }

      // We require lookup indices to be sorted per feature for the lookup application order to match Harfbuzz.
      // Lookup indices are _typically_ sorted per feature, but we can't assume it is always the case.
      KBTS__FOR(Iter, 0, ValidLookupIndexCount)
      {
        KBTS__FOR(IndexIndex, 1, ValidLookupIndexCount)
        {
          kbts_u16 Left = kbts__ReadU16Unaligned(&LookupIndices[IndexIndex - 1]);
          kbts_u16 Right = kbts__ReadU16Unaligned(&LookupIndices[IndexIndex]);

          if(Left > Right)
          {
            kbts__WriteU16Unaligned_(&LookupIndices[IndexIndex - 1], Right);
            kbts__WriteU16Unaligned_(&LookupIndices[IndexIndex], Left);
          }
        }
      }

      #ifdef KBTS_DUMP
      KBTS__FOR(LookupIndexIndex, 0, ValidLookupIndexCount)
      {
        KBTS_DUMPF("  Lookup index %u\n", kbts__ReadU16Unaligned(&LookupIndices[LookupIndexIndex]));
      }
      #endif

      kbts__WriteU16Unaligned_(&Feature->LookupIndexCount, (kbts_u16)ValidLookupIndexCount);
    }
  }
}

static void kbts__ByteSwapGsubGposCommon(kbts__byteswap_context *Context, kbts__gsub_gpos *Header)
{
  kbts__ByteSwapArray16Context(Context, &Header->Major, 5);
  kbts_u16 Header_Minor = kbts__ReadU16Unaligned(&Header->Minor);

  if(Header_Minor == 1)
  {
    kbts__ByteSwap32InPlaceContext(Context, &Header->FeatureVariationsOffset, 0);
  }

  kbts_un OnePastLastLookupIndex;
  {
    kbts__lookup_list *LookupList = KBTS__POINTER_OFFSET(kbts__lookup_list, Header, kbts__ReadU16Unaligned(&Header->LookupListOffset));

    if(!kbts__ByteSwap16InPlaceContext(Context, &LookupList->Count, &OnePastLastLookupIndex))
    {
      return;
    }
  }

  kbts__script_list *ScriptList = KBTS__POINTER_OFFSET(kbts__script_list, Header, kbts__ReadU16Unaligned(&Header->ScriptListOffset));
  kbts_un ScriptListScriptCount;
  if(kbts__ByteSwap16InPlaceContext(Context, &ScriptList->Count, &ScriptListScriptCount))
  {
    kbts__script_record *ScriptRecords = KBTS__POINTER_AFTER(kbts__script_record, ScriptList);

    if((char *)(ScriptRecords + ScriptListScriptCount) > Context->BoundsEnd)
    {
      Context->ErrorInCurrentBounds = 1;
      return;
    }

    KBTS__FOR(It, 0, ScriptListScriptCount)
    {
      kbts__script_record *Record = &ScriptRecords[It];
      kbts__MarkOkToReadContext(Context, &Record->Tag, sizeof(Record->Tag));

      kbts_un RecordScriptOffset;
      if(kbts__ByteSwap16InPlaceContext(Context, &Record->Offset, &RecordScriptOffset))
      {
        KBTS_DUMPF("Script %.4s\n", (char *)&Record->Tag);

        kbts__ot_script *Script = KBTS__POINTER_OFFSET(kbts__ot_script, ScriptList, RecordScriptOffset);

        kbts_un ScriptLangsysCount;
        if(kbts__ByteSwap16InPlaceContext(Context, &Script->DefaultLangsysOffset, 0) &&
           kbts__ByteSwap16InPlaceContext(Context, &Script->Count, &ScriptLangsysCount))
        {
          kbts__langsys *DefaultLangsys = kbts__GetDefaultLangsys(Script);

          if(DefaultLangsys &&
             kbts__ByteSwapArray16Context(Context, &DefaultLangsys->LookupOrderOffset, 3))
          {
            kbts_un FeatureIndexCount = kbts__ReadU16Unaligned(&DefaultLangsys->FeatureIndexCount);
            kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, DefaultLangsys), FeatureIndexCount);
          }

          kbts__langsys_record *LangsysRecords = KBTS__POINTER_AFTER(kbts__langsys_record, Script);
          KBTS__FOR(LangsysIndex, 0, ScriptLangsysCount)
          {
            kbts__langsys_record *LangsysRecord = &LangsysRecords[LangsysIndex];
            kbts__MarkOkToReadContext(Context, &LangsysRecord->Tag, sizeof(LangsysRecord->Tag));
            kbts_un LangsysRecord_Offset;
            if(kbts__ByteSwap16InPlaceContext(Context, &LangsysRecord->Offset, &LangsysRecord_Offset))
            {
              kbts__langsys *Langsys = KBTS__POINTER_OFFSET(kbts__langsys, Script, LangsysRecord_Offset);
              if(kbts__ByteSwapArray16Context(Context, &Langsys->LookupOrderOffset, 3))
              {
                kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Langsys), kbts__ReadU16Unaligned(&Langsys->FeatureIndexCount));
              }
            }
          }

#  ifdef KBTS_DUMP
          if(DefaultLangsys)
          {
            KBTS_DUMPF("  Default langsys @ %zu\n", (char *)DefaultLangsys - Context->FileBase);
            KBTS_DUMPF("    Lookup order offset %u\n", kbts__ReadU16Unaligned(&DefaultLangsys->LookupOrderOffset));
            KBTS_DUMPF("    Required feature %u\n", kbts__ReadU16Unaligned(&DefaultLangsys->RequiredFeatureIndex));
            kbts_u16 *FeatureIndices = KBTS__POINTER_AFTER(kbts_u16, DefaultLangsys);
            KBTS__FOR(FeatureIndexIndex, 0, kbts__ReadU16Unaligned(&DefaultLangsys->FeatureIndexCount))
            {
              KBTS_DUMPF("      Feature %u\n", kbts__ReadU16Unaligned(&FeatureIndices[FeatureIndexIndex]));
            }
          }

          KBTS__FOR(LangsysIndex, 0, ScriptLangsysCount)
          {
            kbts__langsys_record *LangsysRecord = &LangsysRecords[LangsysIndex];
            kbts_un LangsysRecord_Offset = kbts__ReadU16Unaligned(&LangsysRecord->Offset);

            kbts__langsys *Langsys = KBTS__POINTER_OFFSET(kbts__langsys, Script, LangsysRecord_Offset);
            KBTS_DUMPF("    Langsys %.4s @ %zu\n", (char *)&LangsysRecord->Tag, (char *)Script + LangsysRecord_Offset - Context->FileBase);
            KBTS_DUMPF("    Lookup order offset %u\n"
                       "    Required feature %u\n",
                       kbts__ReadU16Unaligned(&Langsys->LookupOrderOffset), kbts__ReadU16Unaligned(&Langsys->RequiredFeatureIndex));
            kbts_u16 *FeatureIndices = KBTS__POINTER_AFTER(kbts_u16, Langsys);
            kbts_un Langsys_FeatureIndexCount = kbts__ReadU16Unaligned(&Langsys->FeatureIndexCount);
            KBTS__FOR(FeatureIndexIndex, 0, Langsys_FeatureIndexCount)
            {
              KBTS_DUMPF("      Feature %u\n", kbts__ReadU16Unaligned(&FeatureIndices[FeatureIndexIndex]));
            }
          }
  #  endif
        }
      }
    }

    kbts_un Header_FeatureVariationsOffset = kbts__ReadU32Unaligned(&Header->FeatureVariationsOffset);
    if((Header_Minor == 1) && Header_FeatureVariationsOffset)
    {
      kbts__feature_variations *FeatureVariations = KBTS__POINTER_OFFSET(kbts__feature_variations, Header, Header_FeatureVariationsOffset);

      kbts_un FeatureVariations_RecordCount;
      if(kbts__ByteSwapArray16Context(Context, &FeatureVariations->Major, 2) &&
         kbts__ByteSwap32InPlaceContext(Context, &FeatureVariations->RecordCount, &FeatureVariations_RecordCount))
      {
        kbts__feature_variation_record *Records = KBTS__POINTER_AFTER(kbts__feature_variation_record, FeatureVariations);

        KBTS__FOR(VariationIndex, 0, FeatureVariations_RecordCount)
        {
          kbts__feature_variation_record *Record = &Records[VariationIndex];

          if(kbts__ByteSwapArray32Context(Context, &Record->ConditionSetOffset, 2))
          {
            kbts_un ConditionSetOffset = kbts__ReadU32Unaligned(&Record->ConditionSetOffset);
            if(ConditionSetOffset)
            {
              kbts__condition_set *Set = KBTS__POINTER_OFFSET(kbts__condition_set, FeatureVariations, ConditionSetOffset);
              kbts_un Set_Count;
              if(kbts__ByteSwap16InPlaceContext(Context, &Set->Count, &Set_Count))
              {
                kbts_u32 *ConditionOffsets = KBTS__POINTER_AFTER(kbts_u32, Set);
                if(kbts__ByteSwapArray32Context(Context, ConditionOffsets, Set_Count))
                {
                  KBTS__FOR(ConditionIndex, 0, Set_Count)
                  {
                    kbts_un ConditionOffset = kbts__ReadU32Unaligned(&ConditionOffsets[ConditionIndex]);
                    kbts__condition_1 *Condition = KBTS__POINTER_OFFSET(kbts__condition_1, Set, ConditionOffset);

                    kbts__ByteSwapArray16Context(Context, &Condition->Format, 4);
                  }
                }
              }
            }

            kbts_un FeatureTableSubstitutionOffset = kbts__ReadU32Unaligned(&Record->FeatureTableSubstitutionOffset);
            if(FeatureTableSubstitutionOffset)
            {
              kbts__feature_table_substitution *FeatureSubst = KBTS__POINTER_OFFSET(kbts__feature_table_substitution, FeatureVariations, FeatureTableSubstitutionOffset);
              if(kbts__ByteSwapArray16Context(Context, &FeatureSubst->Major, 3))
              {
                kbts__feature_table_substitution_record *SubstRecords = KBTS__POINTER_AFTER(kbts__feature_table_substitution_record, FeatureSubst);
                kbts_un FeatureSubst_Count = kbts__ReadU16Unaligned(&FeatureSubst->Count);
                KBTS__FOR(SubstRecordIndex, 0, FeatureSubst_Count)
                {
                  kbts__feature_table_substitution_record *SubstRecord = &SubstRecords[SubstRecordIndex];
                  if(kbts__ByteSwap16InPlaceContext(Context, &SubstRecord->FeatureIndex, 0))
                  {
                    kbts_un SubstRecord_AlternateFeatureOffset;
                    if(kbts__ByteSwap32InPlaceContext(Context, &SubstRecord->AlternateFeatureOffset, &SubstRecord_AlternateFeatureOffset))
                    {
                      kbts__feature *Feature = KBTS__POINTER_OFFSET(kbts__feature, FeatureSubst, SubstRecord_AlternateFeatureOffset);
                      kbts__ByteSwapFeature(Context, OnePastLastLookupIndex, Feature);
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

  kbts__feature_list *FeatureList = KBTS__POINTER_OFFSET(kbts__feature_list, Header, kbts__ReadU16Unaligned(&Header->FeatureListOffset));
  kbts_un FeatureList_Count;
  if(kbts__ByteSwap16InPlaceContext(Context, &FeatureList->Count, &FeatureList_Count))
  {
    kbts__feature_record *FeatureRecords = KBTS__POINTER_AFTER(kbts__feature_record, FeatureList);
    KBTS__FOR(FeatureRecordIndex, 0, FeatureList_Count)
    {
      kbts__feature_record *FeatureRecord = &FeatureRecords[FeatureRecordIndex];

      KBTS_DUMPF("Feature %llu %.4s\n", FeatureRecordIndex, (char *)&FeatureRecord->Tag);

      kbts__MarkOkToReadContext(Context, &FeatureRecord->Tag, 4);
      kbts_un FeatureRecord_Offset;
      if(kbts__ByteSwap16InPlaceContext(Context, &FeatureRecord->Offset, &FeatureRecord_Offset))
      {
        kbts__feature *Feature = KBTS__POINTER_OFFSET(kbts__feature, FeatureList, FeatureRecord_Offset);
        kbts__ByteSwapFeature(Context, OnePastLastLookupIndex, Feature);
      }
    }
  }
}

static kbts_b32 kbts__ByteSwapLookup(kbts__byteswap_context *Context, kbts__lookup *Lookup)
{
  kbts_b32 Result = 0;

  if(!kbts__AddressIsMarked(Context, Lookup))
  {
    Result = 1;

    kbts__ByteSwapArray16Context(Context, &Lookup->Type, 3);
    kbts_u16 *SubtableOffsets = KBTS__POINTER_AFTER(kbts_u16, Lookup);

    kbts_un U16Count = kbts__ReadU16Unaligned(&Lookup->SubtableCount);
    if(kbts__ReadU16Unaligned(&Lookup->Flag) & KBTS__LOOKUP_FLAG_USE_MARK_FILTERING_SET)
    {
      U16Count += 1;
    }

    kbts__ByteSwapArray16Context(Context, SubtableOffsets, U16Count);
  }

  return Result;
}

#define KBTS__DLLIST_REMOVE(Node) do {(Node)->Prev->Next = (Node)->Next; (Node)->Next->Prev = (Node)->Prev;} while(0)
#define KBTS__DLLIST_INSERT_BEFORE(A, B) do{(A)->Next = (B); (A)->Prev = (B)->Prev; (A)->Prev->Next = (A)->Next->Prev = (A);} while(0)
#define KBTS__DLLIST_INSERT_AFTER(A, B) do{(A)->Prev = (B); (A)->Next = (B)->Next; (A)->Prev->Next = (A)->Next->Prev = (A);} while(0)
#define KBTS__DLLIST_SENTINEL_INIT(Sentinel) do{(Sentinel)->Prev = (Sentinel)->Next = (Sentinel);} while(0)

static void kbts__ByteSwapCoverage(kbts__byteswap_context *Context, kbts__coverage *Coverage)
{
  if(!kbts__AddressIsMarked(Context, Coverage))
  {
    kbts__ByteSwapArray16Context(Context, &Coverage->Format, 2);

    kbts_un U16Count = 0;
    kbts_u16 Coverage_Format = kbts__ReadU16Unaligned(&Coverage->Format);
    kbts_un Coverage_Count = kbts__ReadU16Unaligned(&Coverage->Count);

    if(Coverage_Format == 1)
    {
      U16Count = Coverage_Count;
    }
    else if(Coverage_Format == 2)
    {
      U16Count = Coverage_Count * 3;
    }

    kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Coverage), U16Count);
  }
}

static void kbts__ByteSwapDevice(kbts__byteswap_context *Context, kbts__device *Device)
{
  if(!kbts__AddressIsMarked(Context, Device))
  {

    if(kbts__ByteSwapArray16Context(Context, &Device->U.Device.StartSize, 3))
    {
      /* @Incomplete
      if(kbts__ReadU16Unaligned(&Device->DeltaFormat) <= 3)
      {
      }
      */
    }
  }
}

static void kbts__ByteSwapAnchor(kbts__byteswap_context *Context, kbts__anchor *Anchor)
{
  kbts_un Anchor_Format;
  if(!kbts__AddressIsMarked(Context, Anchor) &&
     kbts__ByteSwap16InPlaceContext(Context, &Anchor->Format, &Anchor_Format))
  {
    kbts_un U16Count = 2;
    if(Anchor_Format == 2)
    {
      U16Count = 3;
    }
    else if(Anchor_Format == 3)
    {
      U16Count = 4;
    }

    kbts__ByteSwapArray16Context(Context, (kbts_u16 *)&Anchor->X, U16Count);

    if(Anchor_Format == 3)
    {
      kbts__device *XDevice = KBTS__POINTER_OFFSET(kbts__device, Anchor, Anchor->U.XDeviceOffset);
      kbts__ByteSwapDevice(Context, XDevice);

      kbts__device *YDevice = KBTS__POINTER_OFFSET(kbts__device, Anchor, Anchor->YDeviceOffset);
      kbts__ByteSwapDevice(Context, YDevice);
    }
  }
}

static void kbts__ByteSwapBaseArray(kbts__byteswap_context *Context, kbts_u16 MarkClassCount, kbts__base_array *Array)
{
  if(!kbts__AddressIsMarked(Context, Array))
  {
    kbts_un Array_BaseCount;
    if(kbts__ByteSwap16InPlaceContext(Context, &Array->BaseCount, &Array_BaseCount))
    {
      kbts_u16 *BaseAnchorOffsets = KBTS__POINTER_AFTER(kbts_u16, Array);
      if(kbts__ByteSwapArray16Context(Context, BaseAnchorOffsets, Array_BaseCount * MarkClassCount))
      {
        KBTS__FOR(OffsetIndex, 0, Array_BaseCount * MarkClassCount)
        {
          kbts_u16 Offset = kbts__ReadU16Unaligned(&BaseAnchorOffsets[OffsetIndex]);

          if(Offset)
          {
            kbts__ByteSwapAnchor(Context, KBTS__POINTER_OFFSET(kbts__anchor, Array, Offset));
          }
        }
      }
    }
  }
}

static kbts__unpacked_value_record kbts__ByteSwapValueRecord(kbts__byteswap_context *Context, void *Parent, kbts_u16 ValueFormat, kbts_u16 *Record)
{
  kbts__unpacked_value_record Result = KBTS__ZERO;

  if(ValueFormat &&
     !kbts__AddressIsMarked(Context, Record))
  {
    kbts_un U16Count = kbts__PopCount32(ValueFormat);

    kbts__ByteSwapArray16Context(Context, Record, U16Count);

    Result = kbts__UnpackValueRecord(Parent, ValueFormat, Record);

    kbts__ByteSwapDevice(Context, Result.PlacementXDevice);
    kbts__ByteSwapDevice(Context, Result.PlacementYDevice);
    kbts__ByteSwapDevice(Context, Result.AdvanceXDevice);
    kbts__ByteSwapDevice(Context, Result.AdvanceYDevice);
  }

  return Result;
}

qor_pp_forceinline kbts_un kbts__DeltaSetIndexMapBytesPerEntry(kbts__delta_set_index_map *Map)
{
  kbts_un Result = ((Map->EntryFormat >> 4) & 0x3) + 1;
  return Result;
}

qor_pp_forceinline kbts_un kbts__DeltaSetIndexMapBitsPerInnerIndex(kbts__delta_set_index_map *Map)
{
  kbts_un Result = (Map->EntryFormat & 0xF) + 1;
  return Result;
}

static void kbts__ByteSwapDeltaSetIndexMap(kbts__byteswap_context *Context, kbts__delta_set_index_map *Map)
{
  if(!kbts__AddressIsMarked(Context, Map) &&
     kbts__MarkOkToReadContext(Context, Map, 2))
  {
    kbts_un MinimumSize = sizeof(*Map) + ((Map->Format == 0) ? sizeof(kbts_u16) : sizeof(kbts_u32));
    kbts_un BytesPerEntry = kbts__DeltaSetIndexMapBytesPerEntry(Map);

    if(KBTS__POINTER_OFFSET(char, Map, MinimumSize) <= Context->FileEnd)
    {
      char *Entries = 0;
      kbts_un EntryCount = 0;

      switch(Map->Format)
      {
      case 0:
      {
        kbts_u16 *MapCount = KBTS__POINTER_AFTER(kbts_u16, Map);
        kbts_un MapCount_;
        if(kbts__ByteSwap16InPlaceContext(Context, MapCount, &MapCount_))
        {
          Entries = KBTS__POINTER_AFTER(char, MapCount);
          EntryCount = MapCount_;
        }
      } break;

      case 1:
      {
        kbts_u32 *MapCount = KBTS__POINTER_AFTER(kbts_u32, Map);
        kbts_un MapCount_;
        if(kbts__ByteSwap32InPlaceContext(Context, MapCount, &MapCount_))
        {
          Entries = KBTS__POINTER_AFTER(char, MapCount);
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
        kbts__ByteSwapArray16Context(Context, (kbts_u16 *)Entries, EntryCount);
      } break;

      case 3:
      {
        // Unfortunately, this can happen. UGH.
        // We don't bother byteswapping 24-bit integers because they are dumb anyway.
        kbts__MarkOkToReadContext(Context, Entries, EntryCount * BytesPerEntry);
      } break;

      case 4:
      {
        kbts__ByteSwapArray32Context(Context, (kbts_u32 *)Entries, EntryCount);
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

static void kbts__ByteSwapItemVariationStore(kbts__byteswap_context *Context, kbts__item_variation_store *Store)
{
  if(!kbts__AddressIsMarked(Context, Store))
  {
    kbts_u32 *Store_VariationRegionListOffset = kbts__item_variation_store_VariationRegionListOffset(Store);
    kbts_u16 *Store_ItemVariationDataCount = kbts__item_variation_store_ItemVariationDataCount(Store);
    kbts_u32 *Store_ItemVariationDataOffsets = kbts__item_variation_store_ItemVariationDataOffsets(Store);

    if(kbts__ByteSwap16InPlaceContext(Context, &Store->Format, 0))
    {
      kbts_un VariationRegionListOffset;
      kbts_un ItemVariationDataCount;
      if(kbts__ByteSwap32InPlaceContext(Context, Store_VariationRegionListOffset, &VariationRegionListOffset) &&
         kbts__ByteSwap16InPlaceContext(Context, Store_ItemVariationDataCount, &ItemVariationDataCount))
      {
        kbts__variation_region_list *VariationRegionList = KBTS__POINTER_OFFSET(kbts__variation_region_list, Store, VariationRegionListOffset);
        kbts__region_axis_coordinates *RegionAxes = KBTS__POINTER_AFTER(kbts__region_axis_coordinates, VariationRegionList);

        if(kbts__ByteSwapArray16Context(Context, &VariationRegionList->AxisCount, 2))
        {
          kbts_un VariationRegionList_RegionCount = kbts__ReadU16Unaligned(&VariationRegionList->RegionCount);
          kbts_un VariationRegionList_AxisCount = kbts__ReadU16Unaligned(&VariationRegionList->AxisCount);

          kbts__ByteSwapArray16Context(Context, (kbts_u16 *)RegionAxes, VariationRegionList_RegionCount * VariationRegionList_AxisCount * 3);
        }

        if(!Context->ErrorInCurrentBounds &&
           kbts__ByteSwapArray32Context(Context, Store_ItemVariationDataOffsets, ItemVariationDataCount))
        {
          KBTS__FOR(ItemVariationDataIndex, 0, ItemVariationDataCount)
          {
            kbts_un Offset = kbts__ReadU32Unaligned(&Store_ItemVariationDataOffsets[ItemVariationDataIndex]);

            if(Offset)
            {
              kbts__item_variation_data *Data = KBTS__POINTER_OFFSET(kbts__item_variation_data, Store, Offset);

              if(kbts__ByteSwapArray16Context(Context, &Data->ItemCount, 3))
              {
                kbts_u16 *RegionIndices = KBTS__POINTER_AFTER(kbts_u16, Data);
                kbts_un Data_RegionIndexCount = kbts__ReadU16Unaligned(&Data->RegionIndexCount);
                if(kbts__ByteSwapArray16Context(Context, RegionIndices, Data_RegionIndexCount))
                {
                  // From the Microsoft docs:
                  //   The LONG_WORDS flag should only be used in top-level tables that include
                  //   32-bit values that can be variable - currently, only the COLR table.
                  // As such, we do not care about (Data->WordDeltaCount & 0x8000).

                  kbts_un WordDeltaCount = kbts__ReadU16Unaligned(&Data->WordDeltaCount) & 0x7FFF;

                  char *DeltaRow = (char *)(RegionIndices + Data_RegionIndexCount);
                  kbts_un DeltaRowSize = Data_RegionIndexCount + WordDeltaCount;
                  kbts_un Data_ItemCount = kbts__ReadU16Unaligned(&Data->ItemCount);
                  KBTS__FOR(DataItemIndex, 0, Data_ItemCount)
                  {
                    if(!kbts__ByteSwapArray16Context(Context, (kbts_u16 *)DeltaRow, WordDeltaCount))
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

static void kbts__ByteSwapMarkArray(kbts__byteswap_context *Context, kbts__mark_array *MarkArray)
{
  kbts_un MarkArray_Count;
  if(!kbts__AddressIsMarked(Context, MarkArray) &&
     kbts__ByteSwap16InPlaceContext(Context, &MarkArray->Count, &MarkArray_Count) &&
     kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, MarkArray), MarkArray_Count * 2))
  {
    kbts__mark_record *MarkRecords = KBTS__POINTER_AFTER(kbts__mark_record, MarkArray);
    KBTS__FOR(MarkRecordIndex, 0, MarkArray_Count)
    {
      kbts__mark_record *MarkRecord = &MarkRecords[MarkRecordIndex];
      kbts_un MarkRecord_AnchorOffset = kbts__ReadU16Unaligned(&MarkRecord->AnchorOffset);

      kbts__ByteSwapAnchor(Context, KBTS__POINTER_OFFSET(kbts__anchor, MarkArray, MarkRecord_AnchorOffset));
    }
  }
}

static void kbts__ByteSwapChainedSequenceRuleSet(kbts__byteswap_context *Context, kbts__chained_sequence_rule_set *Set)
{
  if(!kbts__AddressIsMarked(Context, Set))
  {
    kbts_un Set_Count;
    if(kbts__ByteSwap16InPlaceContext(Context, &Set->Count, &Set_Count) &&
       kbts__ByteSwapArray16Context(Context, KBTS__POINTER_AFTER(kbts_u16, Set), Set_Count))
    {
      KBTS__FOR(RuleIndex, 0, Set_Count)
      {
        kbts__chained_sequence_rule *Rule = kbts__GetChainedSequenceRule(Set, RuleIndex);

        if(!kbts__AddressIsMarked(Context, Rule))
        {
          kbts_un BacktrackCount;
          if(kbts__ByteSwap16InPlaceContext(Context, &Rule->BacktrackGlyphCount, &BacktrackCount))
          {
            kbts_u16 *Backtrack = KBTS__POINTER_AFTER(kbts_u16, Rule);
            if(kbts__ByteSwapArray16Context(Context, Backtrack, BacktrackCount))
            {
              kbts_un InputCount;
              if(kbts__ByteSwap16InPlaceContext(Context, &Backtrack[BacktrackCount], &InputCount))
              {
                kbts_u16 *Input = Backtrack + BacktrackCount + 1;
                if(kbts__ByteSwapArray16Context(Context, Input, InputCount))
                {
                  kbts_un LookaheadCount;
                  if(kbts__ByteSwap16InPlaceContext(Context, &Input[InputCount - 1], &LookaheadCount))
                  {
                    kbts_u16 *Lookahead = Input + InputCount;
                    if(kbts__ByteSwapArray16Context(Context, Lookahead, LookaheadCount))
                    {
                      kbts_un RecordCount;
                      if(kbts__ByteSwap16InPlaceContext(Context, &Lookahead[LookaheadCount], &RecordCount))
                      {
                        kbts__sequence_lookup_record *Records = (kbts__sequence_lookup_record *)(Lookahead + LookaheadCount + 1);
                        kbts__ByteSwapArray16Context(Context, &Records->SequenceIndex, RecordCount * 2);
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

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP_TABLES
