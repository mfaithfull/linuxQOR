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

// doc: docs/src/qor/essentials/text/shaping/font/blob_place.md

#include "src/configuration/configuration.h"

#include <cstring>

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
#include "../font/ttf_classdef.h"
#include "../engine/lookup_filter.h"
#include "../font/ttf_byteswap_subtables.h"
#include "../font/blob.h"
#include "../engine/glyph_storage.h"
#include "../font/load.h"
#include "../font/matrix.h"
#include "../font/blob_place.h"

namespace qor{ namespace textshaping{

TS_load_font_error TS_PlaceBlob(TS_font *Font, TS_load_font_state *State, void *ScratchMemory, void *OutputMemory)
{
  TS_load_font_error Result = 0;

  if(!Font)
  {
    Result = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
  }

  if((State->ScratchSize && !ScratchMemory) ||
     (State->TotalSize && !OutputMemory))
  {
    Result = QOR_PP_TS_LOAD_FONT_ERROR_OUT_OF_MEMORY;
  }

  if((Result == QOR_PP_TS_LOAD_FONT_ERROR_NONE) &&
     State->TotalSize)
  {
    TSpointer_bump_allocator Bump = TSPointerBumpAllocator(OutputMemory);

    TS_blob_header *Header = TSPointerPushType(&Bump, TS_blob_header);
    std::memset(Header, 0, sizeof(*Header));
    Header->Magic = QOR_PP_TS_FOURCC('k', 'b', 't', 's');
    Header->Version = QOR_PP_TS_BLOB_VERSION_CURRENT;
    Header->LookupCount = State->LookupCount;
    Header->LookupSubtableCount = State->LookupSubtableCount;

    // Stamp packed font data.
    QOR_PP_TS__FOR(TableId, 0, QOR_PP_TS_BLOB_TABLE_ID_COUNT)
    {
      TS_blob_table InTable = State->Tables[TableId];
      TS_blob_table *OutTable = &Header->Tables[TableId];

      char *TableBase = (char *)TSPointerPush(&Bump, InTable.Length, 4);
      OutTable->OffsetFromStartOfFile = QOR_PP_TS__POINTER_DIFF32(TableBase, Header);
      OutTable->Length = InTable.Length;

      void *InData = QOR_PP_TS__POINTER_OFFSET(void, State->FontData, InTable.OffsetFromStartOfFile);
      std::memcpy(TableBase, InData, InTable.Length);
    }

    Font->Blob = Header;

    // Byteswap it.

    TSbyteswap_context ByteSwapContext = QOR_PP_TS__ZERO;
    // We don't need to track our own header.
    ByteSwapContext.FileBase = (char *)Header;
    ByteSwapContext.FileEnd = (char *)Header + State->TotalSize;

    size_t FileSizeExcludingHeader = (size_t)(ByteSwapContext.FileEnd - ByteSwapContext.FileBase) - sizeof(TS_blob_header);
    size_t MarkedBytesBitfieldSize = QOR_PP_TS__IDIV_ROUND_UP(FileSizeExcludingHeader, 32) * sizeof(uint32_t);
    ByteSwapContext.MarkedBytesBitfield = (uint32_t *)ScratchMemory;
    std::memset(ByteSwapContext.MarkedBytesBitfield, 0, MarkedBytesBitfieldSize);

    {
      char *TableEnd;
      TShead *Head = TSBlobTableHeaderChecked(Header, QOR_PP_TS_BLOB_TABLE_ID_HEAD, TShead, &TableEnd, &Result);
      if(Head &&
         ((size_t)(TableEnd - (char *)Head) >= sizeof(TShead)))
      {
        TSByteSwapArray16Unchecked(&Head->Major, 2);
        TSByteSwapArray32Unchecked(&Head->Revision, 2);
        // We do not swap the magic number.
        TSByteSwapArray16Unchecked(&Head->Flags, 2);
        // We do not swap file times.
        TSByteSwapArray16Unchecked((uint16_t *)&Head->XMin, 9);
      }
    }

    {
      char *TableEnd;
      TScmap *Cmap = TSBlobTableHeaderChecked(Header, QOR_PP_TS_BLOB_TABLE_ID_CMAP, TScmap, &TableEnd, &Result);
      if(Cmap)
      {
        TSbounds Bounds = TSBeginBounds(&ByteSwapContext, Cmap, TableEnd);

        int TableValid = 0;

        if(TSByteSwap16InPlaceContext(&ByteSwapContext, &Cmap->Version, 0) &&
           TSByteSwap16InPlaceContext(&ByteSwapContext, &Cmap->TableCount, 0))
        {
          TSencoding_record *Records = QOR_PP_TS__POINTER_AFTER(TSencoding_record, Cmap);
          size_t Cmap_TableCount = TSReadU16Unaligned(&Cmap->TableCount);

          if((char *)(Records + Cmap_TableCount) <= TableEnd)
          {
            QOR_PP_TS__FOR(It, 0, Cmap_TableCount)
            {
              TSencoding_record *Record = &Records[It];
              TSByteSwap16InPlaceContext(&ByteSwapContext, &Record->EncodingId, 0);
              TSByteSwap16InPlaceContext(&ByteSwapContext, &Record->PlatformId, 0);
              TSByteSwap32InPlaceContext(&ByteSwapContext, &Record->SubtableOffset, 0);
            }

            uint16_t PreferredFormat = 1;

            TScmap_subtable_pointer PreferredSubtable = TSSelectCmapSubtable(Cmap, 1, TableEnd, &Font->Cmap14, &PreferredFormat);

            TScmap_14 *Cmap14 = Font->Cmap14;
            if(Cmap14)
            {
              TSByteSwap16InPlaceContext(&ByteSwapContext, &Cmap14->Format, 0);
              TSByteSwap32InPlaceContext(&ByteSwapContext, &Cmap14->Length, 0);
              TSByteSwap32InPlaceContext(&ByteSwapContext, &Cmap14->SelectorCount, 0);

              size_t VariationSelectorCount = TSReadU32Unaligned(&Cmap14->SelectorCount);
              TSvariation_selector *VariationSelectors = QOR_PP_TS__POINTER_AFTER(TSvariation_selector, Cmap14);
              QOR_PP_TS__FOR(VariationSelectorIndex, 0, VariationSelectorCount)
              {
                TSvariation_selector *VariationSelector = &VariationSelectors[VariationSelectorIndex];

                size_t DefaultUvsOffset, NonDefaultUvsOffset;
                if(TSByteSwap32InPlaceContext(&ByteSwapContext, &VariationSelector->DefaultUvsOffset, &DefaultUvsOffset) &&
                   TSByteSwap32InPlaceContext(&ByteSwapContext, &VariationSelector->NonDefaultUvsOffset, &NonDefaultUvsOffset))
                {
                  if(DefaultUvsOffset)
                  {
                    TSdefault_uvs *Uvs = QOR_PP_TS__POINTER_OFFSET(TSdefault_uvs, Cmap14, DefaultUvsOffset);
                    TSByteSwap32InPlaceContext(&ByteSwapContext, &Uvs->RangeCount, 0);
                  }

                  if(NonDefaultUvsOffset)
                  {
                    TSnon_default_uvs *Uvs = QOR_PP_TS__POINTER_OFFSET(TSnon_default_uvs, Cmap14, NonDefaultUvsOffset);
                    size_t MappingCount;
                    if(TSByteSwap32InPlaceContext(&ByteSwapContext, &Uvs->MappingCount, &MappingCount))
                    {
                      TSuvs_mapping *Mappings = QOR_PP_TS__POINTER_AFTER(TSuvs_mapping, Uvs);

                      QOR_PP_TS__FOR(MappingIndex, 0, MappingCount)
                      {
                        TSByteSwap16InPlaceContext(&ByteSwapContext, &Mappings[MappingIndex].GlyphId, 0);
                      }
                    }
                  }
                }
              }
            }

            if(PreferredSubtable.Subtable)
            {
              size_t SubtableFormat;
              if(TSByteSwap16InPlaceContext(&ByteSwapContext, PreferredSubtable.Subtable, &SubtableFormat))
              {
                switch(SubtableFormat)
                {
                case 0:
                {
                  TScmap_0 *Cmap0 = (TScmap_0 *)PreferredSubtable.Subtable;
                  if(TSByteSwap16InPlaceContext(&ByteSwapContext, &Cmap0->Length, 0) &&
                     TSByteSwap16InPlaceContext(&ByteSwapContext, &Cmap0->Language, 0))
                  {
                    TableValid = 1;

                    TSMarkOkToReadContext(&ByteSwapContext, Cmap0->GlyphIdArray, sizeof(Cmap0->GlyphIdArray));
                  }
                }
                break;

                case 2:
                {
                  TScmap_2 *Cmap2 = (TScmap_2 *)PreferredSubtable.Subtable;
                  if(TSByteSwapArray16Context(&ByteSwapContext, &Cmap2->Length, 258))
                  {
                    size_t SubHeaderCount = 0;
                    QOR_PP_TS__FOR(It, 0, 256)
                    {
                      size_t SubHeaderIndex = TSReadU16Unaligned(&Cmap2->SubHeaderKeys[It]);
                      SubHeaderCount = QOR_PP_TS__MAX(SubHeaderCount, SubHeaderIndex + 1);
                    }

                    TSsub_header *SubHeaders = QOR_PP_TS__POINTER_AFTER(TSsub_header, Cmap2);
                    if(TSByteSwapArray16Context(&ByteSwapContext, &SubHeaders->FirstCode, 4 * SubHeaderCount))
                    {
                      uint16_t *GlyphIds = (uint16_t *)(SubHeaders + SubHeaderCount);

                      ptrdiff_t GlyphIdCount = 0;
                      QOR_PP_TS__FOR(It, 0, SubHeaderCount)
                      {
                        TSsub_header *SubHeader = &SubHeaders[It];
                        uint16_t SubHeader_IdRangeOffset = TSReadU16Unaligned(&SubHeader->IdRangeOffset);
                        uint16_t SubHeader_EntryCount = TSReadU16Unaligned(&SubHeader->EntryCount);

                        uint16_t *OnePastLastGlyphId = &SubHeader->IdRangeOffset + SubHeader_IdRangeOffset / 2 + SubHeader_EntryCount;
                        GlyphIdCount = QOR_PP_TS__MAX(GlyphIdCount, OnePastLastGlyphId - GlyphIds);
                      }

                      if(TSByteSwapArray16Context(&ByteSwapContext, GlyphIds, (size_t)GlyphIdCount))
                      {
                        TableValid = 1;
                      }
                    }
                  }
                }
                break;

                case 4:
                {
                  TScmap_4 *Cmap4 = (TScmap_4 *)PreferredSubtable.Subtable;

                  if(TSByteSwapArray16Context(&ByteSwapContext, &Cmap4->Length, 5))
                  {
                    uint16_t Cmap4_SegmentCountTimesTwo = TSReadU16Unaligned(&Cmap4->SegmentCountTimesTwo);

                    if(TSByteSwapArray16Context(&ByteSwapContext, QOR_PP_TS__POINTER_AFTER(uint16_t, Cmap4), Cmap4_SegmentCountTimesTwo * 2 + 1))
                    {
                      size_t SegmentCount = Cmap4_SegmentCountTimesTwo / 2;
                      uint16_t *EndCodes = QOR_PP_TS__POINTER_AFTER(uint16_t, Cmap4);
                      uint16_t *StartCodes = EndCodes + SegmentCount + 1;
                      int16_t *IdDeltas = (int16_t *)(StartCodes + SegmentCount);
                      uint16_t *IdRangeOffsets = (uint16_t *)(IdDeltas + SegmentCount);
                      uint16_t *GlyphIds = IdRangeOffsets + SegmentCount;

                      ptrdiff_t GlyphIdCount = 0;

                      QOR_PP_TS__FOR(SegmentIndex, 0, SegmentCount)
                      {
                        uint16_t Offset = TSReadU16Unaligned(&IdRangeOffsets[SegmentIndex]);
                        uint16_t StartCode = TSReadU16Unaligned(&StartCodes[SegmentIndex]);
                        uint16_t EndCode = TSReadU16Unaligned(&EndCodes[SegmentIndex]);

                        if((StartCode == 0xFFFF) && (EndCode == 0xFFFF))
                        {
                          TSOverwriteU16Unaligned(&IdRangeOffsets[SegmentIndex], 0);

                          Offset = 0;
                        }

                        if(Offset)
                        {
                          uint16_t *OnePastIdLookup = &IdRangeOffsets[SegmentIndex] + (EndCode - StartCode + 1) + Offset / 2;

                          GlyphIdCount = QOR_PP_TS__MAX(GlyphIdCount, (ptrdiff_t)(OnePastIdLookup - GlyphIds));
                        }
                      }

                      if(TSByteSwapArray16Context(&ByteSwapContext, GlyphIds, (size_t)GlyphIdCount))
                      {
                        TableValid = 1;
                      }
                    }
                  }
                }
                break;

                case 6:
                {
                  TScmap_6 *Cmap6 = (TScmap_6 *)PreferredSubtable.Subtable;
                  if(TSByteSwapArray16Context(&ByteSwapContext, &Cmap6->Length, 4) &&
                     TSByteSwapArray16Context(&ByteSwapContext, QOR_PP_TS__POINTER_AFTER(uint16_t, Cmap6), TSReadU16Unaligned(&Cmap6->EntryCount)))
                  {
                    TableValid = 1;
                  }
                }
                break;

                case 12:
                {
                  TScmap_12_13 *Cmap12 = (TScmap_12_13 *)PreferredSubtable.Subtable;
                  if(TSByteSwapArray32Context(&ByteSwapContext, &Cmap12->Length, 3) &&
                     TSByteSwapArray32Context(&ByteSwapContext, QOR_PP_TS__POINTER_AFTER(uint32_t, Cmap12), TSReadU32Unaligned(&Cmap12->GroupCount) * 3))
                  {
                    TableValid = 1;
                  }
                }
                break;
                }
              }

              Font->Cmap = PreferredSubtable.Subtable;
            }
          }
        }

        bool ContextError = TSEndBounds(&ByteSwapContext, &Bounds);
        if(ContextError | !TableValid)
        {
          Font->Cmap = 0;
          Font->Blob->Tables[QOR_PP_TS_BLOB_TABLE_ID_CMAP].Length = 0;
        }
      }
    }

    TSgdef *Gdef;
    { // @Cleanup: Merge this with the other GDEF pass.
      char *TableEnd;
      Gdef = (TSgdef *)TSBlobTableHeaderCheckedManualSize(Header, QOR_PP_TS_BLOB_TABLE_ID_GDEF, 12, &TableEnd, &Result);

      if(Gdef)
      {
        TSbounds Bounds = TSBeginBounds(&ByteSwapContext, Gdef, TableEnd);

        if(TSByteSwapArray16Context(&ByteSwapContext, &Gdef->Major, 6))
        {
          uint16_t Gdef_Minor = TSReadU16Unaligned(&Gdef->Minor);

          if(Gdef_Minor >= 2)
          {
            if(TSByteSwap16InPlaceContext(&ByteSwapContext, &Gdef->MarkGlyphSetsDefinitionOffset, 0))
            {
              if(Gdef_Minor >= 3)
              {
                TSByteSwap32InPlaceContext(&ByteSwapContext, &Gdef->ItemVariationStoreOffset, 0);
              }
            }
          }
        }
        else
        {
          Result = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
        }

        size_t Gdef_ClassDefinitionOffset = TSReadU16Unaligned(&Gdef->ClassDefinitionOffset);
        if(Gdef_ClassDefinitionOffset)
        {
          uint16_t *ClassDefBase = QOR_PP_TS__POINTER_OFFSET(uint16_t, Gdef, Gdef_ClassDefinitionOffset);
          TSByteSwapClassDefinition(&ByteSwapContext, ClassDefBase);
        }

        size_t Gdef_MarkAttachmentClassDefinitionOffset = TSReadU16Unaligned(&Gdef->MarkAttachmentClassDefinitionOffset);
        if(Gdef_MarkAttachmentClassDefinitionOffset)
        {
          uint16_t *ClassDefBase = QOR_PP_TS__POINTER_OFFSET(uint16_t, Gdef, Gdef_MarkAttachmentClassDefinitionOffset);
          TSByteSwapClassDefinition(&ByteSwapContext, ClassDefBase);
        }

        uint16_t Gdef_Minor = TSReadU16Unaligned(&Gdef->Minor);
        if(Gdef_Minor >= 2)
        {
          size_t Gdef_MarkGlyphSetsDefinitionOffset = TSReadU16Unaligned(&Gdef->MarkGlyphSetsDefinitionOffset);

          if(Gdef_MarkGlyphSetsDefinitionOffset)
          {
            TSmark_glyph_sets *MarkGlyphSets = QOR_PP_TS__POINTER_OFFSET(TSmark_glyph_sets, Gdef, Gdef_MarkGlyphSetsDefinitionOffset);
            if(TSByteSwapArray16Context(&ByteSwapContext, &MarkGlyphSets->Format, 2))
            {
              if(TSReadU16Unaligned(&MarkGlyphSets->Format) == 1)
              {
                size_t MarkGlyphSets_MarkGlyphSetCount = TSReadU16Unaligned(&MarkGlyphSets->MarkGlyphSetCount);

                uint32_t *CoverageOffsets = QOR_PP_TS__POINTER_AFTER(uint32_t, MarkGlyphSets);
                if(TSByteSwapArray32Context(&ByteSwapContext, CoverageOffsets, MarkGlyphSets_MarkGlyphSetCount))
                {
                  QOR_PP_TS__FOR(MarkGlyphSetIndex, 0, MarkGlyphSets_MarkGlyphSetCount)
                  {
                    size_t CoverageOffset = TSReadU32Unaligned(&CoverageOffsets[MarkGlyphSetIndex]);
                    TScoverage *Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, MarkGlyphSets, CoverageOffset);
                    TSByteSwapCoverage(&ByteSwapContext, Coverage);

                    if(ByteSwapContext.ErrorInCurrentBounds)
                    {
                      goto InvalidFont;
                    }
                  }
                }
              }
            }
          }
        }

        if(Gdef_Minor >= 3)
        {
          size_t Gdef_ItemVariationStoreOffset = TSReadU32Unaligned(&Gdef->ItemVariationStoreOffset);

          if(Gdef_ItemVariationStoreOffset)
          {
            TSByteSwapItemVariationStore(&ByteSwapContext, QOR_PP_TS__POINTER_OFFSET(TSitem_variation_store, Gdef, Gdef_ItemVariationStoreOffset));
          }
        }

        if(TSEndBounds(&ByteSwapContext, &Bounds))
        {
          Font->Blob->Tables[QOR_PP_TS_BLOB_TABLE_ID_GDEF].Length = 0;
        }
      }
    }

    {
      TS_blob_table_id HeaTableIds[2] = {QOR_PP_TS_BLOB_TABLE_ID_HHEA, QOR_PP_TS_BLOB_TABLE_ID_VHEA};
      QOR_PP_TS__FOR(HeaTableIndex, 0, QOR_PP_TS__ARRAY_LENGTH(HeaTableIds))
      {
        char *TableEnd;
        TShea *Hea = TSBlobTableHeaderChecked(Header, HeaTableIds[HeaTableIndex], TShea, &TableEnd, &Result);

        if(Hea)
        {
          TSbounds Bounds = TSBeginBounds(&ByteSwapContext, Hea, TableEnd);

          TSByteSwapArray16Context(&ByteSwapContext, (uint16_t *)Hea, sizeof(TShea) / sizeof(uint16_t));

          if(TSEndBounds(&ByteSwapContext, &Bounds))
          {
            Font->Blob->Tables[HeaTableIds[HeaTableIndex]].Length = 0;
          }
        }
      }
    }

    {
      TS_blob_table_id MtxTableIds[2] = {QOR_PP_TS_BLOB_TABLE_ID_HMTX, QOR_PP_TS_BLOB_TABLE_ID_VMTX};

      QOR_PP_TS__FOR(MtxTableIndex, 0, QOR_PP_TS__ARRAY_LENGTH(MtxTableIds))
      {
        char *TableEnd;
        uint16_t *Mtx = TSBlobTableHeaderChecked(Header, MtxTableIds[MtxTableIndex], uint16_t, &TableEnd, &Result);

        if(Mtx)
        {
          TSByteSwapArray16Unchecked(Mtx, (size_t)(TableEnd - (char *)Mtx) / sizeof(uint16_t));
        }
      }
    }

    {
      TS_blob_table *MaxpTable = &Header->Tables[QOR_PP_TS_BLOB_TABLE_ID_MAXP];

      if(MaxpTable->Length)
      {
        if(MaxpTable->Length >= 6)
        {
          TSmaxp *Maxp = QOR_PP_TS__POINTER_OFFSET(TSmaxp, Header, MaxpTable->OffsetFromStartOfFile);
          char *TableEnd = QOR_PP_TS__POINTER_OFFSET(char, Header, MaxpTable->OffsetFromStartOfFile + MaxpTable->Length);

          TSbounds Bounds = TSBeginBounds(&ByteSwapContext, Maxp, TableEnd);

          size_t Maxp_Major;
          size_t Maxp_Minor;
          if(TSByteSwap16InPlaceContext(&ByteSwapContext, &Maxp->Major, &Maxp_Major) &&
             TSByteSwap16InPlaceContext(&ByteSwapContext, &Maxp->Minor, &Maxp_Minor))
          {
            size_t U16Count = 0;
            if(!Maxp_Major && (Maxp_Minor == 0x5000))
            {
              U16Count = 1;
            }
            else if((Maxp_Major == 1) && !Maxp_Minor)
            {
              U16Count = 14;
            }

            if(U16Count)
            {
              if(TSByteSwapArray16Context(&ByteSwapContext, &Maxp->GlyphCount, U16Count))
              {
                Header->GlyphCount = TSReadU16Unaligned(&Maxp->GlyphCount);
              }
              else
              {
                // We need a valid MAXP table.
                Result = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
              }
            }
          }

          if(TSEndBounds(&ByteSwapContext, &Bounds))
          {
            Font->Blob->Tables[QOR_PP_TS_BLOB_TABLE_ID_MAXP].Length = 0;
          }
        }
        else
        {
          Result = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
        }
      }
    }

    {
      TS_blob_table *Os2Table = &Header->Tables[QOR_PP_TS_BLOB_TABLE_ID_OS2];

      if(Os2Table->Length)
      {
        TSos2 *Os2 = QOR_PP_TS__POINTER_OFFSET(TSos2, Header, Os2Table->OffsetFromStartOfFile);
        size_t Length = Os2Table->Length;

        if(Length >= 68)
        {
          TSByteSwapArray16Unchecked(&Os2->Version, 16);
          TSByteSwapArray32Unchecked(Os2->UnicodeRange, 4);
          TSByteSwapArray16Unchecked(&Os2->Selection, 3);

          size_t Version = TSReadU16Unaligned(&Os2->Version);

          if(Length >= 78)
          {
            TSByteSwapArray16Unchecked((uint16_t *)&Os2->TypoAscender, 5);

            if(Version >= 1)
            {
              if(Length >= 86)
              {
                TSByteSwapArray32Unchecked(Os2->CodePageRange, 2);

                if(Version >= 2)
                {
                  if(Length >= 96)
                  {
                    TSByteSwapArray16Unchecked((uint16_t *)&Os2->Height, 5);

                    if(Version >= 5)
                    {
                      if(Length >= 100)
                      {
                        TSByteSwapArray16Unchecked(&Os2->LowerOpticalPointSize, 2);
                      }
                      else
                      {
                        Result = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
                      }
                    }
                  }
                  else
                  {
                    Result = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
                  }
                }
              }
              else
              {
                Result = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
              }
            }
          }
        }
        else
        {
          Result = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
        }
      }
      // We should normally set Result to INVALID_FONT if there is no OS/2 table.
      // However, one Harfbuzz test has a font with no OS/2 table.
    }

    {
      char *TableEnd;
      TSname *Name = TSBlobTableHeaderChecked(Header, QOR_PP_TS_BLOB_TABLE_ID_NAME, TSname, &TableEnd, &Result);
      if(Name)
      {
        TSbounds Bounds = TSBeginBounds(&ByteSwapContext, Name, TableEnd);

        if(TSByteSwapArray16Context(&ByteSwapContext, &Name->Version, 3))
        {
          TSname_record *NameRecords = QOR_PP_TS__POINTER_AFTER(TSname_record, Name);

          size_t Name_Count = TSReadU16Unaligned(&Name->Count);
          if(TSByteSwapArray16Context(&ByteSwapContext, &NameRecords->PlatformId, Name_Count * 6))
          {
            TSMarkOkToReadContext(&ByteSwapContext, NameRecords + Name_Count, TableEnd - (char *)(NameRecords + Name_Count));
          }
        }

        if(TSEndBounds(&ByteSwapContext, &Bounds))
        {
          Font->Blob->Tables[QOR_PP_TS_BLOB_TABLE_ID_NAME].Length = 0;
        }
      }

      // We should normally set Result to INVALID_FONT if there is no name table.
      // However, one Harfbuzz test has a font with no name table.
    }

    {
      char *TableEnd;
      TSfvar *Fvar = TSBlobTableHeaderChecked(Header, QOR_PP_TS_BLOB_TABLE_ID_FVAR, TSfvar, &TableEnd, &Result);
      if(Fvar)
      {
        TSbounds Bounds = TSBeginBounds(&ByteSwapContext, Fvar, TableEnd);

        if(TSByteSwapArray16Context(&ByteSwapContext, &Fvar->Major, 8))
        {
          TSvariation_axis_record *Axes = QOR_PP_TS__POINTER_OFFSET(TSvariation_axis_record, Fvar, TSReadU16Unaligned(&Fvar->AxesArrayOffset));
          size_t AxisCount = TSReadU16Unaligned(&Fvar->AxisCount);

          TSinstance_record *Instances = (TSinstance_record *)(Axes + AxisCount);
          size_t InstanceCount = TSReadU16Unaligned(&Fvar->InstanceCount);
          size_t InstanceSize = TSReadU16Unaligned(&Fvar->InstanceSize);

          if((char *)(Axes + AxisCount) <= TableEnd)
          {
            QOR_PP_TS__FOR(AxisIndex, 0, AxisCount)
            {
              TSvariation_axis_record *Axis = &Axes[AxisIndex];

              TSMarkOkToReadContext(&ByteSwapContext, &Axis->Tag, sizeof(Axis->Tag));
              TSByteSwapArray32Context(&ByteSwapContext, (uint32_t *)&Axis->MinValue, 3);
              TSByteSwapArray16Context(&ByteSwapContext, &Axis->Flags, 2);
            }

            bool InstancesContainPostscriptNameId = (InstanceSize >= (sizeof(TSinstance_record) + sizeof(TSfixed16_16) * AxisCount + sizeof(uint16_t)));

            QOR_PP_TS__FOR(InstanceIndex, 0, InstanceCount)
            {
              TSinstance_record *Instance = QOR_PP_TS__POINTER_OFFSET(TSinstance_record, Instances, InstanceIndex * InstanceSize);
              TSfixed16_16 *InstanceCoordinates = QOR_PP_TS__POINTER_AFTER(TSfixed16_16, Instance);

              TSByteSwap16InPlaceContext(&ByteSwapContext, &Instance->SubfamilyNameId, 0);
              TSByteSwapArray32Context(&ByteSwapContext, (uint32_t *)InstanceCoordinates, AxisCount);

              if(InstancesContainPostscriptNameId)
              {
                uint16_t *InstancePostscriptNameId = (uint16_t *)(InstanceCoordinates + AxisCount);
                TSByteSwap16InPlaceContext(&ByteSwapContext, InstancePostscriptNameId, 0);
              }
            }
          }
        }

        if(TSEndBounds(&ByteSwapContext, &Bounds))
        {
          Font->Blob->Tables[QOR_PP_TS_BLOB_TABLE_ID_FVAR].Length = 0;
        }
      }
    }

    {
      char *TableEnd;
      TSavar *Avar = TSBlobTableHeaderChecked(Header, QOR_PP_TS_BLOB_TABLE_ID_AVAR, TSavar, &TableEnd, &Result);
      if(Avar)
      {
        TSbounds Bounds = TSBeginBounds(&ByteSwapContext, Avar, TableEnd);

        if(TSByteSwapArray16Context(&ByteSwapContext, &Avar->Major, 4))
        {
          char *At = QOR_PP_TS__POINTER_AFTER(char, Avar);
          size_t Avar_AxisCount = TSReadU16Unaligned(&Avar->AxisCount);

          QOR_PP_TS__FOR(AxisIndex, 0, Avar_AxisCount)
          {
            TSsegment_maps *SegmentMaps = (TSsegment_maps *)At;

            if((char *)(SegmentMaps + 1) <= TableEnd)
            {
              size_t SegmentMaps_PositionMapCount;
              if(TSByteSwap16InPlaceContext(&ByteSwapContext, &SegmentMaps->PositionMapCount, &SegmentMaps_PositionMapCount))
              {
                TSaxis_value_map *AxisValueMaps = QOR_PP_TS__POINTER_AFTER(TSaxis_value_map, SegmentMaps);
                if(TSByteSwapArray16Context(&ByteSwapContext, (uint16_t *)&AxisValueMaps->FromCoordinate, 2 * SegmentMaps_PositionMapCount))
                {
                  At = (char *)(AxisValueMaps + SegmentMaps_PositionMapCount);
                }
                else
                {
                  break;
                }
              }
              else
              {
                break;
              }
            }
          }
        }

        if(TSEndBounds(&ByteSwapContext, &Bounds))
        {
          Font->Blob->Tables[QOR_PP_TS_BLOB_TABLE_ID_AVAR].Length = 0;
        }
      }
    }

    {
      TS_blob_table_id TableIds[] = {QOR_PP_TS_BLOB_TABLE_ID_HVAR, QOR_PP_TS_BLOB_TABLE_ID_VVAR};
      uint32_t HeaderSizes[] = {sizeof(TShvar_vvar_common), sizeof(TSvvar)};

      QOR_PP_TS__FOR(TableIdIndex, 0, QOR_PP_TS__ARRAY_LENGTH(TableIds))
      {
        uint32_t TableId = TableIds[TableIdIndex];
        size_t HeaderSize = HeaderSizes[TableIdIndex];

        char *TableEnd;
        TShvar_vvar_common *HvarVvar = (TShvar_vvar_common *)TSBlobTableHeaderCheckedManualSize(Header, TableId, HeaderSize, &TableEnd, &Result);

        if(HvarVvar)
        {
          TSbounds Bounds = TSBeginBounds(&ByteSwapContext, HvarVvar, TableEnd);

          TSByteSwapArray16Context(&ByteSwapContext, &HvarVvar->Major, 2);
          TSByteSwapArray32Context(&ByteSwapContext, &HvarVvar->ItemVariationStoreOffset, 4);

          TSByteSwapItemVariationStore(&ByteSwapContext, QOR_PP_TS__POINTER_OFFSET(TSitem_variation_store, HvarVvar, TSReadU32Unaligned(&HvarVvar->ItemVariationStoreOffset)));

          size_t HvarVvar_AdvanceWidthMappingOffset = TSReadU32Unaligned(&HvarVvar->AdvanceWidthMappingOffset);
          if(HvarVvar_AdvanceWidthMappingOffset)
          {
            TSByteSwapDeltaSetIndexMap(&ByteSwapContext, QOR_PP_TS__POINTER_OFFSET(TSdelta_set_index_map, HvarVvar, HvarVvar_AdvanceWidthMappingOffset));
          }

          size_t HvarVvar_LsbMappingOffset = TSReadU32Unaligned(&HvarVvar->LsbMappingOffset);
          if(HvarVvar_LsbMappingOffset)
          {
            TSByteSwapDeltaSetIndexMap(&ByteSwapContext, QOR_PP_TS__POINTER_OFFSET(TSdelta_set_index_map, HvarVvar, HvarVvar_LsbMappingOffset));
          }

          size_t HvarVvar_RsbMappingOffset = TSReadU32Unaligned(&HvarVvar->RsbMappingOffset);
          if(HvarVvar_RsbMappingOffset)
          {
            TSByteSwapDeltaSetIndexMap(&ByteSwapContext, QOR_PP_TS__POINTER_OFFSET(TSdelta_set_index_map, HvarVvar, HvarVvar_RsbMappingOffset));
          }

          if(TableId == QOR_PP_TS_BLOB_TABLE_ID_VVAR)
          {
            TSvvar *Vvar = (TSvvar *)(HvarVvar);
            size_t Vvar_OriginMappingOffset;
            if(TSByteSwap32InPlaceContext(&ByteSwapContext, &Vvar->OriginMappingOffset, &Vvar_OriginMappingOffset) &&
               Vvar_OriginMappingOffset)
            {
              TSByteSwapDeltaSetIndexMap(&ByteSwapContext, QOR_PP_TS__POINTER_OFFSET(TSdelta_set_index_map, Vvar, Vvar_OriginMappingOffset));
            }
          }

          if(TSEndBounds(&ByteSwapContext, &Bounds))
          {
            Font->Blob->Tables[TableId].Length = 0;
          }
        }
      }
    }

    {
      char *TableEnd;
      TSmvar *Mvar = TSBlobTableHeaderChecked(Header, QOR_PP_TS_BLOB_TABLE_ID_MVAR, TSmvar, &TableEnd, &Result);

      if(Mvar)
      {
        TSbounds Bounds = TSBeginBounds(&ByteSwapContext, Mvar, TableEnd);

        if(TSByteSwapArray16Context(&ByteSwapContext, &Mvar->Major, 6))
        {
          size_t ValueRecordCount = TSReadU16Unaligned(&Mvar->ValueRecordCount);
          size_t ValueRecordSize = TSReadU16Unaligned(&Mvar->ValueRecordSize);

          char *ValueRecordAt = QOR_PP_TS__POINTER_AFTER(char, Mvar);
          if((ValueRecordSize >= sizeof(TSmvar_value_record)) &&
             ((ValueRecordAt + ValueRecordCount * ValueRecordSize) <= TableEnd))
          {
            QOR_PP_TS__FOR(ValueRecordIndex, 0, ValueRecordCount)
            {
              TSmvar_value_record *ValueRecord = (TSmvar_value_record *)ValueRecordAt;
              TSMarkOkToReadContext(&ByteSwapContext, &ValueRecord->Tag, sizeof(ValueRecord->Tag));

              if(TSByteSwapArray16Context(&ByteSwapContext, &ValueRecord->DeltaSetOuterIndex, 2))
              {
                ValueRecordAt += ValueRecordSize;
              }
              else
              {
                break;
              }
            }

            TSByteSwapItemVariationStore(&ByteSwapContext, QOR_PP_TS__POINTER_OFFSET(TSitem_variation_store, Mvar, TSReadU16Unaligned(&Mvar->ItemVariationStoreOffset)));
          }
          else
          {
            ByteSwapContext.ErrorInCurrentBounds |= 1;
          }
        }

        if(TSEndBounds(&ByteSwapContext, &Bounds))
        {
          Font->Blob->Tables[QOR_PP_TS_BLOB_TABLE_ID_MVAR].Length = 0;
        }
      }
    }

    char *GsubTableEnd;
    TSgsub_gpos *Gsub = (TSgsub_gpos *)TSBlobTableHeaderCheckedManualSize(Header, QOR_PP_TS_BLOB_TABLE_ID_GSUB, 10, &GsubTableEnd, 0);
    if(Gsub)
    {
      TSbounds Bounds = TSBeginBounds(&ByteSwapContext, Gsub, GsubTableEnd);

      TSByteSwapGsubGposCommon(&ByteSwapContext, Gsub);

      if(!ByteSwapContext.ErrorInCurrentBounds)
      {
        uint16_t LookupListOffset = TSReadU16Unaligned(&Gsub->LookupListOffset);
        uint16_t ScriptListOffset = TSReadU16Unaligned(&Gsub->ScriptListOffset);
        uint16_t FeatureListOffset = TSReadU16Unaligned(&Gsub->FeatureListOffset);

        // @Robustness: Is this enough?
        if((LookupListOffset >= 10) &&
           (LookupListOffset != ScriptListOffset) &&
           (LookupListOffset != FeatureListOffset))
        {
          TSlookup_list *LookupList = TSGetLookupList(Gsub);
          size_t LookupList_Count = TSReadU16Unaligned(&LookupList->Count);

          uint16_t *LookupList_Offsets = QOR_PP_TS__POINTER_AFTER(uint16_t, LookupList);
          if(TSByteSwapArray16Context(&ByteSwapContext, LookupList_Offsets, LookupList_Count))
          {
            QOR_PP_TS__FOR(LookupIndex, 0, LookupList_Count)
            {
              TSlookup *PackedLookup = TSGetLookup(LookupList, LookupIndex);

              QOR_PP_TS_DUMPF("GSUB Lookup %llu:\n", LookupIndex);

              if(TSByteSwapLookup(&ByteSwapContext, PackedLookup) &&
                 !ByteSwapContext.ErrorInCurrentBounds)
              {
                TSunpacked_lookup Lookup = TSUnpackLookup(Gdef, PackedLookup);
                QOR_PP_TS_DUMPF("  Flags %u\n", Lookup.Flags);

                QOR_PP_TS__FOR(SubstitutionIndex, 0, Lookup.SubtableCount)
                {
                  uint16_t *Base = QOR_PP_TS__POINTER_OFFSET(uint16_t, PackedLookup, TSReadU16Unaligned(&Lookup.SubtableOffsets[SubstitutionIndex]));

                  QOR_PP_TS_DUMPF("  Subtable %llu:\n", SubstitutionIndex);

                  TSByteSwapGsubLookupSubtable(&ByteSwapContext, Lookup.Type, Base);
                }
              }
            }
          }
        }
      }

      if(TSEndBounds(&ByteSwapContext, &Bounds))
      {
        Font->Blob->Tables[QOR_PP_TS_BLOB_TABLE_ID_GSUB].Length = 0;
      }
    }

    {
      char *TableEnd;
      TSgsub_gpos *Gpos = (TSgsub_gpos *)TSBlobTableHeaderCheckedManualSize(Header, QOR_PP_TS_BLOB_TABLE_ID_GPOS, 10, &TableEnd, 0);

      if(Gpos)
      {
        TSbounds Bounds = TSBeginBounds(&ByteSwapContext, Gpos, TableEnd);

        TSByteSwapGsubGposCommon(&ByteSwapContext, Gpos);
        if(!ByteSwapContext.ErrorInCurrentBounds)
        {
          TSlookup_list *LookupList = TSGetLookupList(Gpos);
          size_t LookupList_Count = TSReadU16Unaligned(&LookupList->Count);

          if(TSByteSwapArray16Context(&ByteSwapContext, QOR_PP_TS__POINTER_AFTER(uint16_t, LookupList), LookupList_Count))
          {
            QOR_PP_TS__FOR(LookupIndex, 0, LookupList_Count)
            {
              TSlookup *PackedLookup = TSGetLookup(LookupList, LookupIndex);

              QOR_PP_TS_DUMPF("GPOS Lookup %llu:\n", LookupIndex);

              if(TSByteSwapLookup(&ByteSwapContext, PackedLookup) &&
                 !ByteSwapContext.ErrorInCurrentBounds)
              {
                TSunpacked_lookup Lookup = TSUnpackLookup(Gdef, PackedLookup);

                QOR_PP_TS_DUMPF("  Flags %x\n", Lookup.Flags);

                QOR_PP_TS__FOR(SubstitutionIndex, 0, Lookup.SubtableCount)
                {
                  uint16_t *Base = QOR_PP_TS__POINTER_OFFSET(uint16_t, PackedLookup, TSReadU16Unaligned(&Lookup.SubtableOffsets[SubstitutionIndex]));

                  QOR_PP_TS_DUMPF("  Subtable %llu:\n", (size_t)SubstitutionIndex);

                  TSByteSwapGposLookupSubtable(&ByteSwapContext, LookupList, Lookup.Type, Base);
                }
              }
            }
          }
        }

        if(TSEndBounds(&ByteSwapContext, &Bounds))
        {
          Font->Blob->Tables[QOR_PP_TS_BLOB_TABLE_ID_GPOS].Length = 0;
        }
      }
    }

    // At this point, we are done byteswapping the file, so we can start reusing scratch memory.

    // Bake our own data.

    if(!Result && Header->Tables[QOR_PP_TS_BLOB_TABLE_ID_MAXP].Length)
    {
      size_t GlyphCount = Header->GlyphCount;
      size_t LookupCount = Header->LookupCount;
      size_t SubtableCount = Header->LookupSubtableCount;

      uint32_t *GlyphLookupMatrix = TSPointerPushArray(&Bump, uint32_t, State->GlyphLookupMatrixSizeInBytes / sizeof(uint32_t));
      uint32_t *GlyphLookupSubtableMatrix = TSPointerPushArray(&Bump, uint32_t, State->GlyphLookupSubtableMatrixSizeInBytes / sizeof(uint32_t));
      uint32_t *LookupSubtableIndexOffsets = TSPointerPushArray(&Bump, uint32_t, State->LookupCount);

      std::memset(GlyphLookupMatrix, 0, State->GlyphLookupMatrixSizeInBytes);
      std::memset(GlyphLookupSubtableMatrix, 0, State->GlyphLookupSubtableMatrixSizeInBytes);
      std::memset(LookupSubtableIndexOffsets, 0, sizeof(uint32_t) * State->LookupCount);

      size_t GposLookupIndexOffset = 0;
      size_t RunningLookupIndex = 0;
      size_t RunningSubtableIndex = 0;

      TS_blob_table_id TableIds[2] = {QOR_PP_TS_BLOB_TABLE_ID_GSUB, QOR_PP_TS_BLOB_TABLE_ID_GPOS};
      QOR_PP_TS__FOR(TableIdIndex, 0, QOR_PP_TS__ARRAY_LENGTH(TableIds))
      {
        TS_blob_table_id TableId = TableIds[TableIdIndex];
        TS_blob_table *Table = &Header->Tables[TableId];

        if(Table->Length)
        {
          TSgsub_gpos *ShapingTable = QOR_PP_TS__POINTER_OFFSET(TSgsub_gpos, Header, Table->OffsetFromStartOfFile);
          int InGpos = (TableId == QOR_PP_TS_BLOB_TABLE_ID_GPOS);
          TS_shaping_table ShapingTableId = (TS_shaping_table)(InGpos ? QOR_PP_TS_SHAPING_TABLE_GPOS : QOR_PP_TS_SHAPING_TABLE_GSUB);

          if(ShapingTable)
          {
            TSbounds Bounds = TSBeginBounds(&ByteSwapContext, ShapingTable, (char *)ShapingTable + Table->Length);

            TSlookup_list *LookupList = TSGetLookupList(ShapingTable);
            if(!TSSpanIsInBounds(&ByteSwapContext, LookupList, LookupList + 1))
            {
              goto InvalidTable;
            }

            size_t LookupList_Count = TSReadU16Unaligned(&LookupList->Count);

            QOR_PP_TS__FOR(LookupIndex, 0, LookupList_Count)
            {
              TSlookup *PackedLookup = TSGetLookup(LookupList, LookupIndex);
              if(!TSSpanIsInBounds(&ByteSwapContext, PackedLookup, PackedLookup + 1))
              {
                goto InvalidTable;
              }

              uint16_t Lookup_Type = TSReadU16Unaligned(&PackedLookup->Type);
              size_t Lookup_SubtableCount = TSReadU16Unaligned(&PackedLookup->SubtableCount);
              size_t OffsetCount = Lookup_SubtableCount;
              if(TSReadU16Unaligned(&PackedLookup->Flag) & QOR_PP_TS__LOOKUP_FLAG_USE_MARK_FILTERING_SET)
              {
                OffsetCount += 1;
              }

              uint16_t *Lookup_SubtableOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, PackedLookup);
              if(!TSSpanIsInBounds(&ByteSwapContext, Lookup_SubtableOffsets, Lookup_SubtableOffsets + OffsetCount))
              {
                goto InvalidTable;
              }

              LookupSubtableIndexOffsets[RunningLookupIndex] = (uint32_t)RunningSubtableIndex;

              QOR_PP_TS__FOR(SubtableIndex, 0, Lookup_SubtableCount)
              {
                uint16_t LookupType = Lookup_Type;
                uint16_t *Base = QOR_PP_TS__POINTER_OFFSET(uint16_t, PackedLookup, TSReadU16Unaligned(&Lookup_SubtableOffsets[SubtableIndex]));

                while((!InGpos && (LookupType == 7)) ||
                      (InGpos && (LookupType == 9)))
                {
                  TSextension *Extension = (TSextension *)Base;
                  if(!TSSpanIsInBounds(&ByteSwapContext, Extension, Extension + 1))
                  {
                    goto InvalidTable;
                  }

                  // CAREFUL: Here, we remap LookupType only.
                  // Do not use Lookup.Type beyond this point!
                  LookupType = TSReadU16Unaligned(&Extension->LookupType);
                  Base = QOR_PP_TS__POINTER_OFFSET(uint16_t, Extension, TSReadU32Unaligned(&Extension->Offset));
                }

                TScoverage *Coverage = 0;

                if(!TSSpanIsInBounds(&ByteSwapContext, Base, Base + 1))
                {
                  goto InvalidTable;
                }

                if(TSLookupBeginsWithCoverage(ShapingTableId, LookupType, TSReadU16Unaligned(&Base[0])))
                {
                  Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Base, TSReadU16Unaligned(&Base[1]));
                }

                if(!InGpos && (LookupType == 4))
                {
                  TSligature_substitution *Subst = (TSligature_substitution *)Base;
                  if(!TSSpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                  {
                    goto InvalidTable;
                  }

                  size_t Subst_LigatureSetCount = TSReadU16Unaligned(&Subst->LigatureSetCount);

                  QOR_PP_TS__FOR(SetIndex, 0, Subst_LigatureSetCount)
                  {
                    TSligature_set *Set = TSGetLigatureSet(Subst, SetIndex);
                    if(!TSSpanIsInBounds(&ByteSwapContext, Set, Set + 1))
                    {
                      goto InvalidTable;
                    }

                    size_t Set_Count = TSReadU16Unaligned(&Set->Count);
                    uint16_t *LigatureOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Set);
                    if(!TSSpanIsInBounds(&ByteSwapContext, LigatureOffsets, LigatureOffsets + Set_Count))
                    {
                      goto InvalidTable;
                    }

                    QOR_PP_TS__FOR(LigatureIndex, 0, Set_Count)
                    {
                      TSligature *Ligature = TSGetLigature(Set, LigatureIndex);
                      if(!TSSpanIsInBounds(&ByteSwapContext, Ligature, Ligature + 1))
                      {
                        goto InvalidTable;
                      }

                      size_t Ligature_ComponentCount = TSReadU16Unaligned(&Ligature->ComponentCount);
                      uint16_t *Ids = QOR_PP_TS__POINTER_AFTER(uint16_t, Ligature);
                      if(!TSSpanIsInBounds(&ByteSwapContext, Ids, Ids + Ligature_ComponentCount - 1))
                      {
                        goto InvalidTable;
                      }

                      QOR_PP_TS__FOR(IdIndex, 1, Ligature_ComponentCount)
                      {
                        size_t GlyphId = TSReadU16Unaligned(&Ids[IdIndex - 1]);

                        TSmatrix_index SubtableMatrixIndex = TSGlyphLookupSubtableMatrixIndex(RunningSubtableIndex, SubtableCount, GlyphId, GlyphCount);
                        if(SubtableMatrixIndex.Valid)
                        {
                          GlyphLookupSubtableMatrix[SubtableMatrixIndex.WordIndex] |= 1u << SubtableMatrixIndex.BitIndex;
                        }
                        else
                        {
                          goto InvalidTable;
                        }
                      }
                    }
                  }
                }
                else if((!InGpos && (LookupType == 5)) ||
                        (InGpos && (LookupType == 7)))
                {
                  switch(TSReadU16Unaligned(&Base[0]))
                  {
                  case 1:
                  {
                    TSsequence_context_1 *Subst = (TSsequence_context_1 *)Base;
                    if(!TSSpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                    {
                      goto InvalidTable;
                    }
                    size_t Subst_SeqRuleSetCount = TSReadU16Unaligned(&Subst->SeqRuleSetCount);

                    uint16_t *SequenceRuleSetOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
                    if(!TSSpanIsInBounds(&ByteSwapContext, SequenceRuleSetOffsets, SequenceRuleSetOffsets + Subst_SeqRuleSetCount))
                    {
                      goto InvalidTable;
                    }

                    QOR_PP_TS__FOR(SetIndex, 0, Subst_SeqRuleSetCount)
                    {
                      TSsequence_rule_set *Set = TSGetSequenceRuleSet(Subst, SetIndex);

                      if(Set)
                      {
                        if(!TSSpanIsInBounds(&ByteSwapContext, Set, Set + 1))
                        {
                          goto InvalidTable;
                        }
                        size_t Set_Count = TSReadU16Unaligned(&Set->Count);

                        QOR_PP_TS__FOR(RuleIndex, 0, Set_Count)
                        {
                          TSsequence_rule *Rule = TSGetSequenceRule(Set, RuleIndex);
                          if(!TSSpanIsInBounds(&ByteSwapContext, Rule, Rule + 1))
                          {
                            goto InvalidTable;
                          }
                          size_t Rule_GlyphCount = TSReadU16Unaligned(&Rule->GlyphCount);

                          uint16_t *SequenceGlyphIds = QOR_PP_TS__POINTER_AFTER(uint16_t, Rule);
                          if(!TSSpanIsInBounds(&ByteSwapContext, SequenceGlyphIds, SequenceGlyphIds + Rule_GlyphCount))
                          {
                            goto InvalidTable;
                          }

                          QOR_PP_TS__FOR(InputIndex, 1, Rule_GlyphCount)
                          {
                            size_t GlyphId = TSReadU16Unaligned(&SequenceGlyphIds[InputIndex - 1]);

                            TSmatrix_index SubtableMatrixIndex = TSGlyphLookupSubtableMatrixIndex(RunningSubtableIndex, SubtableCount, GlyphId, GlyphCount);
                            if(SubtableMatrixIndex.Valid)
                            {
                              GlyphLookupSubtableMatrix[SubtableMatrixIndex.WordIndex] |= 1u << SubtableMatrixIndex.BitIndex;
                            }
                            else
                            {
                              goto InvalidTable;
                            }
                          }
                        }
                      }
                    }
                  } break;

                  case 2:
                  {
                    TSsequence_context_2 *Subst = (TSsequence_context_2 *)Base;
                    if(!TSSpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                    {
                      goto InvalidTable;
                    }
                    size_t Subst_ClassSequenceRuleSetCount = TSReadU16Unaligned(&Subst->ClassSequenceRuleSetCount);

                    uint16_t *ClassSequenceRuleSetOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
                    if(!TSSpanIsInBounds(&ByteSwapContext, ClassSequenceRuleSetOffsets, ClassSequenceRuleSetOffsets + Subst_ClassSequenceRuleSetCount))
                    {
                      goto InvalidTable;
                    }

                    uint64_t ClassesIncluded[16] = QOR_PP_TS__ZERO;

                    QOR_PP_TS__FOR(SetIndex, 0, Subst_ClassSequenceRuleSetCount)
                    {
                      TSclass_sequence_rule_set *Set = TSGetClassSequenceRuleSet(Subst, SetIndex);
                      if(Set)
                      {
                        if(!TSSpanIsInBounds(&ByteSwapContext, Set, Set + 1))
                        {
                          goto InvalidTable;
                        }
                        size_t Set_Count = TSReadU16Unaligned(&Set->Count);

                        QOR_PP_TS__FOR(RuleIndex, 0, Set_Count)
                        {
                          TSclass_sequence_rule *Rule = TSGetClassSequenceRule(Set, RuleIndex);
                          if(!TSSpanIsInBounds(&ByteSwapContext, Rule, Rule + 1))
                          {
                            goto InvalidTable;
                          }
                          size_t Rule_GlyphCount = TSReadU16Unaligned(&Rule->GlyphCount);

                          uint16_t *SequenceClasses = QOR_PP_TS__POINTER_AFTER(uint16_t, Rule);
                          if(!TSSpanIsInBounds(&ByteSwapContext, SequenceClasses, SequenceClasses + Rule_GlyphCount - 1))
                          {
                            goto InvalidTable;
                          }

                          QOR_PP_TS__FOR(SequenceIndex, 1, Rule_GlyphCount)
                          {
                            size_t Class = TSReadU16Unaligned(&SequenceClasses[SequenceIndex - 1]);

                            if(Class < (QOR_PP_TS__ARRAY_LENGTH(ClassesIncluded) * 64))
                            {
                              ClassesIncluded[Class / 64] |= 1ull << (Class % 64);
                            }
                          }
                        }
                      }
                    }

                    uint16_t *ClassDefBase = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, TSReadU16Unaligned(&Subst->ClassDefOffset));
                    TSMarkMatrixClassDef(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, ClassDefBase, ClassesIncluded, QOR_PP_TS__ARRAY_LENGTH(ClassesIncluded));
                  } break;

                  case 3:
                  {
                    TSsequence_context_3 *Subst = (TSsequence_context_3 *)Base;
                    if(!TSSpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                    {
                      goto InvalidTable;
                    }
                    size_t Subst_GlyphCount = TSReadU16Unaligned(&Subst->GlyphCount);

                    uint16_t *CoverageOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
                    if(!TSSpanIsInBounds(&ByteSwapContext, CoverageOffsets, CoverageOffsets + Subst_GlyphCount))
                    {
                      goto InvalidTable;
                    }

                    QOR_PP_TS__FOR(CoverageIndex, 1, Subst_GlyphCount)
                    {
                      TScoverage *SubstCoverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&CoverageOffsets[CoverageIndex]));

                      TSMarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, SubstCoverage, 1);
                    }

                    Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&CoverageOffsets[0]));
                  } break;
                  }
                }
                else if((!InGpos && (LookupType == 6)) ||
                        (InGpos && (LookupType == 8)))
                {
                  switch(TSReadU16Unaligned(&Base[0]))
                  {
                  case 1:
                  {
                    TSchained_sequence_context_1 *Subst = (TSchained_sequence_context_1 *)Base;
                    if(!TSSpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                    {
                      goto InvalidTable;
                    }
                    size_t Subst_ChainedSequenceRuleSetCount = TSReadU16Unaligned(&Subst->ChainedSequenceRuleSetCount);

                    uint16_t *ChainedSequenceRuleSetOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
                    if(!TSSpanIsInBounds(&ByteSwapContext, ChainedSequenceRuleSetOffsets, ChainedSequenceRuleSetOffsets + Subst_ChainedSequenceRuleSetCount))
                    {
                      goto InvalidTable;
                    }

                    QOR_PP_TS__FOR(SetIndex, 0, Subst_ChainedSequenceRuleSetCount)
                    {
                      TSchained_sequence_rule_set *Set = QOR_PP_TS__POINTER_OFFSET(TSchained_sequence_rule_set, Subst, TSReadU16Unaligned(&ChainedSequenceRuleSetOffsets[SetIndex]));
                      if(!TSSpanIsInBounds(&ByteSwapContext, Set, Set + 1))
                      {
                        goto InvalidTable;
                      }
                      size_t Set_Count = TSReadU16Unaligned(&Set->Count);

                      uint16_t *ChainedClassSequenceRuleOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Set);
                      if(!TSSpanIsInBounds(&ByteSwapContext, ChainedClassSequenceRuleOffsets, ChainedClassSequenceRuleOffsets + Set_Count))
                      {
                        goto InvalidTable;
                      }

                      QOR_PP_TS__FOR(RuleIndex, 0, Set_Count)
                      {
                        TSchained_sequence_rule *Rule = TSGetChainedClassSequenceRule(Set, RuleIndex);

                        TSunpacked_chained_sequence_rule Unpacked;
                        if(!TSUnpackChainedSequenceRuleChecked(&ByteSwapContext, Rule, &Unpacked))
                        {
                          goto InvalidTable;
                        }

                        QOR_PP_TS__FOR(BacktrackIndex, 0, Unpacked.BacktrackCount)
                        {
                          size_t GlyphId = TSReadU16Unaligned(&Unpacked.Backtrack[BacktrackIndex]);
                          TSmatrix_index SubtableMatrixIndex = TSGlyphLookupSubtableMatrixIndex(RunningSubtableIndex, SubtableCount, GlyphId, GlyphCount);
                          if(SubtableMatrixIndex.Valid)
                          {
                            GlyphLookupSubtableMatrix[SubtableMatrixIndex.WordIndex] |= 1u << SubtableMatrixIndex.BitIndex;
                          }
                        }

                        QOR_PP_TS__FOR(InputIndex, 1, Unpacked.InputCount)
                        {
                          size_t GlyphId = TSReadU16Unaligned(&Unpacked.Input[InputIndex - 1]);
                          TSmatrix_index SubtableMatrixIndex = TSGlyphLookupSubtableMatrixIndex(RunningSubtableIndex, SubtableCount, GlyphId, GlyphCount);
                          if(SubtableMatrixIndex.Valid)
                          {
                            GlyphLookupSubtableMatrix[SubtableMatrixIndex.WordIndex] |= 1u << SubtableMatrixIndex.BitIndex;
                          }
                        }

                        QOR_PP_TS__FOR(LookaheadIndex, 0, Unpacked.LookaheadCount)
                        {
                          size_t GlyphId = TSReadU16Unaligned(&Unpacked.Lookahead[LookaheadIndex]);
                          TSmatrix_index SubtableMatrixIndex = TSGlyphLookupSubtableMatrixIndex(RunningSubtableIndex, SubtableCount, GlyphId, GlyphCount);
                          if(SubtableMatrixIndex.Valid)
                          {
                            GlyphLookupSubtableMatrix[SubtableMatrixIndex.WordIndex] |= 1u << SubtableMatrixIndex.BitIndex;
                          }
                        }
                      }
                    }
                  } break;

                  case 2:
                  {
                    TSchained_sequence_context_2 *Subst = (TSchained_sequence_context_2 *)Base;
                    if(!TSSpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                    {
                      goto InvalidTable;
                    }

                    size_t BacktrackClassDefOffset = TSReadU16Unaligned(&Subst->BacktrackClassDefOffset);
                    size_t InputClassDefOffset = TSReadU16Unaligned(&Subst->InputClassDefOffset);
                    size_t LookaheadClassDefOffset = TSReadU16Unaligned(&Subst->LookaheadClassDefOffset);

                    uint16_t *BacktrackClassDefinition = 0;
                    if(BacktrackClassDefOffset)
                    {
                      BacktrackClassDefinition = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, BacktrackClassDefOffset);
                    }

                    uint16_t *InputClassDefinition = 0;
                    if(InputClassDefOffset)
                    {
                      InputClassDefinition = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, InputClassDefOffset);
                    }

                    uint16_t *LookaheadClassDefinition = 0;
                    if(LookaheadClassDefOffset)
                    {
                      LookaheadClassDefinition = QOR_PP_TS__POINTER_OFFSET(uint16_t, Subst, LookaheadClassDefOffset);
                    }

                    uint64_t BacktrackClassesIncluded[16] = QOR_PP_TS__ZERO;
                    uint64_t InputClassesIncluded[16] = QOR_PP_TS__ZERO;
                    uint64_t LookaheadClassesIncluded[16] = QOR_PP_TS__ZERO;

                    size_t Subst_ChainedClassSequenceRuleSetCount = TSReadU16Unaligned(&Subst->ChainedClassSequenceRuleSetCount);
                    uint16_t *ChainedClassSequenceRuleSetOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
                    if(!TSSpanIsInBounds(&ByteSwapContext, ChainedClassSequenceRuleSetOffsets, ChainedClassSequenceRuleSetOffsets + Subst_ChainedClassSequenceRuleSetCount))
                    {
                      goto InvalidTable;
                    }

                    QOR_PP_TS__FOR(SetIndex, 0, Subst_ChainedClassSequenceRuleSetCount)
                    {
                      TSchained_sequence_rule_set *Set = TSGetChainedClassSequenceRuleSet(Subst, SetIndex);
                      if(Set)
                      {
                        if(!TSSpanIsInBounds(&ByteSwapContext, Set, Set + 1))
                        {
                          goto InvalidTable;
                        }

                        size_t Set_Count = TSReadU16Unaligned(&Set->Count);

                        uint16_t *ChainedSequenceRuleOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Set);
                        if(!TSSpanIsInBounds(&ByteSwapContext, ChainedSequenceRuleOffsets, ChainedSequenceRuleOffsets + Set_Count))
                        {
                          goto InvalidTable;
                        }

                        QOR_PP_TS__FOR(RuleIndex, 0, Set_Count)
                        {
                          TSchained_sequence_rule *Rule = TSGetChainedSequenceRule(Set, RuleIndex);

                          TSunpacked_chained_sequence_rule Unpacked;
                          if(!TSUnpackChainedSequenceRuleChecked(&ByteSwapContext, Rule, &Unpacked))
                          {
                            goto InvalidTable;
                          }

                          QOR_PP_TS__FOR(BacktrackIndex, 0, Unpacked.BacktrackCount)
                          {
                            size_t Class = TSReadU16Unaligned(&Unpacked.Backtrack[BacktrackIndex]);
                            if(Class < (QOR_PP_TS__ARRAY_LENGTH(BacktrackClassesIncluded) * 64))
                            {
                              BacktrackClassesIncluded[Class / 64] |= 1ull << (Class % 64);
                            }
                          }

                          QOR_PP_TS__FOR(InputIndex, 1, Unpacked.InputCount)
                          {
                            size_t Class = TSReadU16Unaligned(&Unpacked.Input[InputIndex - 1]);
                            if(Class < (QOR_PP_TS__ARRAY_LENGTH(InputClassesIncluded) * 64))
                            {
                              InputClassesIncluded[Class / 64] |= 1ull << (Class % 64);
                            }
                          }

                          QOR_PP_TS__FOR(LookaheadIndex, 0, Unpacked.LookaheadCount)
                          {
                            size_t Class = TSReadU16Unaligned(&Unpacked.Lookahead[LookaheadIndex]);
                            if(Class < (QOR_PP_TS__ARRAY_LENGTH(LookaheadClassesIncluded) * 64))
                            {
                              LookaheadClassesIncluded[Class / 64] |= 1ull << (Class % 64);
                            }
                          }
                        }
                      }
                    }

                    TSMarkMatrixClassDef(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, BacktrackClassDefinition, BacktrackClassesIncluded, QOR_PP_TS__ARRAY_LENGTH(BacktrackClassesIncluded));
                    TSMarkMatrixClassDef(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, InputClassDefinition, InputClassesIncluded, QOR_PP_TS__ARRAY_LENGTH(InputClassesIncluded));
                    TSMarkMatrixClassDef(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, LookaheadClassDefinition, LookaheadClassesIncluded, QOR_PP_TS__ARRAY_LENGTH(LookaheadClassesIncluded));
                  } break;

                  case 3:
                  {
                    TSchained_sequence_context_3 *Subst = (TSchained_sequence_context_3 *)Base;
                    if(!TSSpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                    {
                      goto InvalidTable;
                    }

                    size_t BacktrackCount = TSReadU16Unaligned(&Subst->BacktrackGlyphCount);
                    uint16_t *BacktrackCoverageOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
                    if(!TSSpanIsInBounds(&ByteSwapContext, BacktrackCoverageOffsets, BacktrackCoverageOffsets + BacktrackCount + 1))
                    {
                      goto InvalidTable;
                    }

                    size_t InputCount = TSReadU16Unaligned(&BacktrackCoverageOffsets[BacktrackCount]);
                    uint16_t *InputCoverageOffsets = BacktrackCoverageOffsets + BacktrackCount + 1;
                    if(!TSSpanIsInBounds(&ByteSwapContext, InputCoverageOffsets, InputCoverageOffsets + InputCount + 1))
                    {
                      goto InvalidTable;
                    }

                    size_t LookaheadCount = TSReadU16Unaligned(&InputCoverageOffsets[InputCount]);
                    uint16_t *LookaheadCoverageOffsets = InputCoverageOffsets + InputCount + 1;
                    if(!TSSpanIsInBounds(&ByteSwapContext, LookaheadCoverageOffsets, LookaheadCoverageOffsets + LookaheadCount + 1))
                    {
                      goto InvalidTable;
                    }

                    size_t RecordCount = TSReadU16Unaligned(&LookaheadCoverageOffsets[LookaheadCount]);
                    TSsequence_lookup_record *Records = (TSsequence_lookup_record *)(LookaheadCoverageOffsets + LookaheadCount + 1);
                    if(!TSSpanIsInBounds(&ByteSwapContext, Records, Records + RecordCount))
                    {
                      goto InvalidTable;
                    }

                    Coverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&InputCoverageOffsets[0]));

                    QOR_PP_TS__FOR(BacktrackCoverageIndex, 0, BacktrackCount)
                    {
                      TScoverage *SubCoverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&BacktrackCoverageOffsets[BacktrackCoverageIndex]));
                      TSMarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, SubCoverage, 1);
                    }

                    QOR_PP_TS__FOR(InputCoverageIndex, 1, InputCount)
                    {
                      TScoverage *SubCoverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&InputCoverageOffsets[InputCoverageIndex]));
                      TSMarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, SubCoverage, 1);
                    }

                    QOR_PP_TS__FOR(LookaheadCoverageIndex, 0, LookaheadCount)
                    {
                      TScoverage *SubCoverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&LookaheadCoverageOffsets[LookaheadCoverageIndex]));
                      TSMarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, SubCoverage, 1);
                    }
                  } break;
                  }
                }
                else if(!InGpos && (LookupType == 8))
                {
                  TSreverse_chain_substitution *Subst = (TSreverse_chain_substitution *)Base;
                  if(!TSSpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                  {
                    goto InvalidTable;
                  }

                  size_t BacktrackCount = TSReadU16Unaligned(&Subst->BacktrackGlyphCount);
                  uint16_t *BacktrackCoverageOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Subst);
                  if(!TSSpanIsInBounds(&ByteSwapContext, BacktrackCoverageOffsets, BacktrackCoverageOffsets + BacktrackCount + 1))
                  {
                    goto InvalidTable;
                  }

                  size_t LookaheadCount = TSReadU16Unaligned(&BacktrackCoverageOffsets[BacktrackCount]);
                  uint16_t *LookaheadCoverageOffsets = BacktrackCoverageOffsets + BacktrackCount + 1;
                  if(!TSSpanIsInBounds(&ByteSwapContext, LookaheadCoverageOffsets, LookaheadCoverageOffsets + LookaheadCount + 1))
                  {
                    goto InvalidTable;
                  }

                  size_t SubstituteGlyphCount = TSReadU16Unaligned(&LookaheadCoverageOffsets[LookaheadCount]);
                  uint16_t *SubstituteGlyphIds = LookaheadCoverageOffsets + LookaheadCount + 1;
                  if(!TSSpanIsInBounds(&ByteSwapContext, SubstituteGlyphIds, SubstituteGlyphIds + SubstituteGlyphCount))
                  {
                    goto InvalidTable;
                  }

                  QOR_PP_TS__FOR(BacktrackIndex, 0, BacktrackCount)
                  {
                    TScoverage *SubCoverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&BacktrackCoverageOffsets[BacktrackIndex]));
                    TSMarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, SubCoverage, 1);
                  }

                  QOR_PP_TS__FOR(LookaheadIndex, 0, LookaheadCount)
                  {
                    TScoverage *SubCoverage = QOR_PP_TS__POINTER_OFFSET(TScoverage, Subst, TSReadU16Unaligned(&LookaheadCoverageOffsets[LookaheadIndex]));
                    TSMarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, SubCoverage, 1);
                  }
                }

                TSMarkMatrixCoverage(GlyphLookupMatrix, RunningLookupIndex, LookupCount, GlyphCount, Coverage, 0);
                TSMarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, Coverage, 1);

                RunningSubtableIndex += 1;
              }

              RunningLookupIndex += 1;
            }

            TSEndBounds(&ByteSwapContext, &Bounds);
          }

          if(0)
          {
            InvalidTable:;
            Font->Blob->Tables[TableId].Length = 0;

            RunningLookupIndex = (InGpos) ? GposLookupIndexOffset : 0;
          }

          if(!InGpos)
          {
            GposLookupIndexOffset = RunningLookupIndex;
          }
        }
      }

      Header->GposLookupIndexOffset = (uint32_t)GposLookupIndexOffset;
      Header->GlyphLookupMatrixOffsetFromStartOfFile = QOR_PP_TS__POINTER_DIFF32(GlyphLookupMatrix, Header);
      Header->GlyphLookupSubtableMatrixOffsetFromStartOfFile = QOR_PP_TS__POINTER_DIFF32(GlyphLookupSubtableMatrix, Header);
      Header->LookupSubtableIndexOffsetsOffsetFromStartOfFile = QOR_PP_TS__POINTER_DIFF32(LookupSubtableIndexOffsets, Header);
    }
  }

  if(0)
  {
    InvalidFont:;
    Result = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
  }

  if(Result != QOR_PP_TS_LOAD_FONT_ERROR_NONE)
  {
    Font->Blob = 0;
  }
  Font->Error = Result;

  return Result;
}

}}//qor::textshaping
