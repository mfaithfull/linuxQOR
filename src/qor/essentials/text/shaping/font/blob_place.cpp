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

kbts_load_font_error kbts_PlaceBlob(kbts_font *Font, kbts_load_font_state *State, void *ScratchMemory, void *OutputMemory)
{
  kbts_load_font_error Result = 0;

  if(!Font)
  {
    Result = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
  }

  if((State->ScratchSize && !ScratchMemory) ||
     (State->TotalSize && !OutputMemory))
  {
    Result = KBTS_LOAD_FONT_ERROR_OUT_OF_MEMORY;
  }

  if((Result == KBTS_LOAD_FONT_ERROR_NONE) &&
     State->TotalSize)
  {
    kbts__pointer_bump_allocator Bump = kbts__PointerBumpAllocator(OutputMemory);

    kbts_blob_header *Header = kbts__PointerPushType(&Bump, kbts_blob_header);
    std::memset(Header, 0, sizeof(*Header));
    Header->Magic = KBTS_FOURCC('k', 'b', 't', 's');
    Header->Version = KBTS_BLOB_VERSION_CURRENT;
    Header->LookupCount = State->LookupCount;
    Header->LookupSubtableCount = State->LookupSubtableCount;

    // Stamp packed font data.
    KBTS__FOR(TableId, 0, KBTS_BLOB_TABLE_ID_COUNT)
    {
      kbts_blob_table InTable = State->Tables[TableId];
      kbts_blob_table *OutTable = &Header->Tables[TableId];

      char *TableBase = (char *)kbts__PointerPush(&Bump, InTable.Length, 4);
      OutTable->OffsetFromStartOfFile = KBTS__POINTER_DIFF32(TableBase, Header);
      OutTable->Length = InTable.Length;

      void *InData = KBTS__POINTER_OFFSET(void, State->FontData, InTable.OffsetFromStartOfFile);
      std::memcpy(TableBase, InData, InTable.Length);
    }

    Font->Blob = Header;

    // Byteswap it.

    kbts__byteswap_context ByteSwapContext = KBTS__ZERO;
    // We don't need to track our own header.
    ByteSwapContext.FileBase = (char *)Header;
    ByteSwapContext.FileEnd = (char *)Header + State->TotalSize;

    kbts_un FileSizeExcludingHeader = (kbts_un)(ByteSwapContext.FileEnd - ByteSwapContext.FileBase) - sizeof(kbts_blob_header);
    kbts_un MarkedBytesBitfieldSize = KBTS__IDIV_ROUND_UP(FileSizeExcludingHeader, 32) * sizeof(kbts_u32);
    ByteSwapContext.MarkedBytesBitfield = (kbts_u32 *)ScratchMemory;
    std::memset(ByteSwapContext.MarkedBytesBitfield, 0, MarkedBytesBitfieldSize);

    {
      char *TableEnd;
      kbts__head *Head = kbts__BlobTableHeaderChecked(Header, KBTS_BLOB_TABLE_ID_HEAD, kbts__head, &TableEnd, &Result);
      if(Head &&
         ((kbts_un)(TableEnd - (char *)Head) >= sizeof(kbts__head)))
      {
        kbts__ByteSwapArray16Unchecked(&Head->Major, 2);
        kbts__ByteSwapArray32Unchecked(&Head->Revision, 2);
        // We do not swap the magic number.
        kbts__ByteSwapArray16Unchecked(&Head->Flags, 2);
        // We do not swap file times.
        kbts__ByteSwapArray16Unchecked((kbts_u16 *)&Head->XMin, 9);
      }
    }

    {
      char *TableEnd;
      kbts__cmap *Cmap = kbts__BlobTableHeaderChecked(Header, KBTS_BLOB_TABLE_ID_CMAP, kbts__cmap, &TableEnd, &Result);
      if(Cmap)
      {
        kbts__bounds Bounds = kbts__BeginBounds(&ByteSwapContext, Cmap, TableEnd);

        int TableValid = 0;

        if(kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &Cmap->Version, 0) &&
           kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &Cmap->TableCount, 0))
        {
          kbts__encoding_record *Records = KBTS__POINTER_AFTER(kbts__encoding_record, Cmap);
          kbts_un Cmap_TableCount = kbts__ReadU16Unaligned(&Cmap->TableCount);

          if((char *)(Records + Cmap_TableCount) <= TableEnd)
          {
            KBTS__FOR(It, 0, Cmap_TableCount)
            {
              kbts__encoding_record *Record = &Records[It];
              kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &Record->EncodingId, 0);
              kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &Record->PlatformId, 0);
              kbts__ByteSwap32InPlaceContext(&ByteSwapContext, &Record->SubtableOffset, 0);
            }

            kbts_u16 PreferredFormat = 1;

            kbts__cmap_subtable_pointer PreferredSubtable = kbts__SelectCmapSubtable(Cmap, 1, TableEnd, &Font->Cmap14, &PreferredFormat);

            kbts__cmap_14 *Cmap14 = Font->Cmap14;
            if(Cmap14)
            {
              kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &Cmap14->Format, 0);
              kbts__ByteSwap32InPlaceContext(&ByteSwapContext, &Cmap14->Length, 0);
              kbts__ByteSwap32InPlaceContext(&ByteSwapContext, &Cmap14->SelectorCount, 0);

              kbts_un VariationSelectorCount = kbts__ReadU32Unaligned(&Cmap14->SelectorCount);
              kbts__variation_selector *VariationSelectors = KBTS__POINTER_AFTER(kbts__variation_selector, Cmap14);
              KBTS__FOR(VariationSelectorIndex, 0, VariationSelectorCount)
              {
                kbts__variation_selector *VariationSelector = &VariationSelectors[VariationSelectorIndex];

                kbts_un DefaultUvsOffset, NonDefaultUvsOffset;
                if(kbts__ByteSwap32InPlaceContext(&ByteSwapContext, &VariationSelector->DefaultUvsOffset, &DefaultUvsOffset) &&
                   kbts__ByteSwap32InPlaceContext(&ByteSwapContext, &VariationSelector->NonDefaultUvsOffset, &NonDefaultUvsOffset))
                {
                  if(DefaultUvsOffset)
                  {
                    kbts__default_uvs *Uvs = KBTS__POINTER_OFFSET(kbts__default_uvs, Cmap14, DefaultUvsOffset);
                    kbts__ByteSwap32InPlaceContext(&ByteSwapContext, &Uvs->RangeCount, 0);
                  }

                  if(NonDefaultUvsOffset)
                  {
                    kbts__non_default_uvs *Uvs = KBTS__POINTER_OFFSET(kbts__non_default_uvs, Cmap14, NonDefaultUvsOffset);
                    kbts_un MappingCount;
                    if(kbts__ByteSwap32InPlaceContext(&ByteSwapContext, &Uvs->MappingCount, &MappingCount))
                    {
                      kbts__uvs_mapping *Mappings = KBTS__POINTER_AFTER(kbts__uvs_mapping, Uvs);

                      KBTS__FOR(MappingIndex, 0, MappingCount)
                      {
                        kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &Mappings[MappingIndex].GlyphId, 0);
                      }
                    }
                  }
                }
              }
            }

            if(PreferredSubtable.Subtable)
            {
              kbts_un SubtableFormat;
              if(kbts__ByteSwap16InPlaceContext(&ByteSwapContext, PreferredSubtable.Subtable, &SubtableFormat))
              {
                switch(SubtableFormat)
                {
                case 0:
                {
                  kbts__cmap_0 *Cmap0 = (kbts__cmap_0 *)PreferredSubtable.Subtable;
                  if(kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &Cmap0->Length, 0) &&
                     kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &Cmap0->Language, 0))
                  {
                    TableValid = 1;

                    kbts__MarkOkToReadContext(&ByteSwapContext, Cmap0->GlyphIdArray, sizeof(Cmap0->GlyphIdArray));
                  }
                }
                break;

                case 2:
                {
                  kbts__cmap_2 *Cmap2 = (kbts__cmap_2 *)PreferredSubtable.Subtable;
                  if(kbts__ByteSwapArray16Context(&ByteSwapContext, &Cmap2->Length, 258))
                  {
                    kbts_un SubHeaderCount = 0;
                    KBTS__FOR(It, 0, 256)
                    {
                      kbts_un SubHeaderIndex = kbts__ReadU16Unaligned(&Cmap2->SubHeaderKeys[It]);
                      SubHeaderCount = KBTS__MAX(SubHeaderCount, SubHeaderIndex + 1);
                    }

                    kbts__sub_header *SubHeaders = KBTS__POINTER_AFTER(kbts__sub_header, Cmap2);
                    if(kbts__ByteSwapArray16Context(&ByteSwapContext, &SubHeaders->FirstCode, 4 * SubHeaderCount))
                    {
                      kbts_u16 *GlyphIds = (kbts_u16 *)(SubHeaders + SubHeaderCount);

                      kbts_sn GlyphIdCount = 0;
                      KBTS__FOR(It, 0, SubHeaderCount)
                      {
                        kbts__sub_header *SubHeader = &SubHeaders[It];
                        kbts_u16 SubHeader_IdRangeOffset = kbts__ReadU16Unaligned(&SubHeader->IdRangeOffset);
                        kbts_u16 SubHeader_EntryCount = kbts__ReadU16Unaligned(&SubHeader->EntryCount);

                        kbts_u16 *OnePastLastGlyphId = &SubHeader->IdRangeOffset + SubHeader_IdRangeOffset / 2 + SubHeader_EntryCount;
                        GlyphIdCount = KBTS__MAX(GlyphIdCount, OnePastLastGlyphId - GlyphIds);
                      }

                      if(kbts__ByteSwapArray16Context(&ByteSwapContext, GlyphIds, (kbts_un)GlyphIdCount))
                      {
                        TableValid = 1;
                      }
                    }
                  }
                }
                break;

                case 4:
                {
                  kbts__cmap_4 *Cmap4 = (kbts__cmap_4 *)PreferredSubtable.Subtable;

                  if(kbts__ByteSwapArray16Context(&ByteSwapContext, &Cmap4->Length, 5))
                  {
                    kbts_u16 Cmap4_SegmentCountTimesTwo = kbts__ReadU16Unaligned(&Cmap4->SegmentCountTimesTwo);

                    if(kbts__ByteSwapArray16Context(&ByteSwapContext, KBTS__POINTER_AFTER(kbts_u16, Cmap4), Cmap4_SegmentCountTimesTwo * 2 + 1))
                    {
                      kbts_un SegmentCount = Cmap4_SegmentCountTimesTwo / 2;
                      kbts_u16 *EndCodes = KBTS__POINTER_AFTER(kbts_u16, Cmap4);
                      kbts_u16 *StartCodes = EndCodes + SegmentCount + 1;
                      kbts_s16 *IdDeltas = (kbts_s16 *)(StartCodes + SegmentCount);
                      kbts_u16 *IdRangeOffsets = (kbts_u16 *)(IdDeltas + SegmentCount);
                      kbts_u16 *GlyphIds = IdRangeOffsets + SegmentCount;

                      kbts_sn GlyphIdCount = 0;

                      KBTS__FOR(SegmentIndex, 0, SegmentCount)
                      {
                        kbts_u16 Offset = kbts__ReadU16Unaligned(&IdRangeOffsets[SegmentIndex]);
                        kbts_u16 StartCode = kbts__ReadU16Unaligned(&StartCodes[SegmentIndex]);
                        kbts_u16 EndCode = kbts__ReadU16Unaligned(&EndCodes[SegmentIndex]);

                        if((StartCode == 0xFFFF) && (EndCode == 0xFFFF))
                        {
                          kbts__OverwriteU16Unaligned(&IdRangeOffsets[SegmentIndex], 0);

                          Offset = 0;
                        }

                        if(Offset)
                        {
                          kbts_u16 *OnePastIdLookup = &IdRangeOffsets[SegmentIndex] + (EndCode - StartCode + 1) + Offset / 2;

                          GlyphIdCount = KBTS__MAX(GlyphIdCount, (kbts_sn)(OnePastIdLookup - GlyphIds));
                        }
                      }

                      if(kbts__ByteSwapArray16Context(&ByteSwapContext, GlyphIds, (kbts_un)GlyphIdCount))
                      {
                        TableValid = 1;
                      }
                    }
                  }
                }
                break;

                case 6:
                {
                  kbts__cmap_6 *Cmap6 = (kbts__cmap_6 *)PreferredSubtable.Subtable;
                  if(kbts__ByteSwapArray16Context(&ByteSwapContext, &Cmap6->Length, 4) &&
                     kbts__ByteSwapArray16Context(&ByteSwapContext, KBTS__POINTER_AFTER(kbts_u16, Cmap6), kbts__ReadU16Unaligned(&Cmap6->EntryCount)))
                  {
                    TableValid = 1;
                  }
                }
                break;

                case 12:
                {
                  kbts__cmap_12_13 *Cmap12 = (kbts__cmap_12_13 *)PreferredSubtable.Subtable;
                  if(kbts__ByteSwapArray32Context(&ByteSwapContext, &Cmap12->Length, 3) &&
                     kbts__ByteSwapArray32Context(&ByteSwapContext, KBTS__POINTER_AFTER(kbts_u32, Cmap12), kbts__ReadU32Unaligned(&Cmap12->GroupCount) * 3))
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

        kbts_b32 ContextError = kbts__EndBounds(&ByteSwapContext, &Bounds);
        if(ContextError | !TableValid)
        {
          Font->Cmap = 0;
          Font->Blob->Tables[KBTS_BLOB_TABLE_ID_CMAP].Length = 0;
        }
      }
    }

    kbts__gdef *Gdef;
    { // @Cleanup: Merge this with the other GDEF pass.
      char *TableEnd;
      Gdef = (kbts__gdef *)kbts__BlobTableHeaderCheckedManualSize(Header, KBTS_BLOB_TABLE_ID_GDEF, 12, &TableEnd, &Result);

      if(Gdef)
      {
        kbts__bounds Bounds = kbts__BeginBounds(&ByteSwapContext, Gdef, TableEnd);

        if(kbts__ByteSwapArray16Context(&ByteSwapContext, &Gdef->Major, 6))
        {
          kbts_u16 Gdef_Minor = kbts__ReadU16Unaligned(&Gdef->Minor);

          if(Gdef_Minor >= 2)
          {
            if(kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &Gdef->MarkGlyphSetsDefinitionOffset, 0))
            {
              if(Gdef_Minor >= 3)
              {
                kbts__ByteSwap32InPlaceContext(&ByteSwapContext, &Gdef->ItemVariationStoreOffset, 0);
              }
            }
          }
        }
        else
        {
          Result = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
        }

        kbts_un Gdef_ClassDefinitionOffset = kbts__ReadU16Unaligned(&Gdef->ClassDefinitionOffset);
        if(Gdef_ClassDefinitionOffset)
        {
          kbts_u16 *ClassDefBase = KBTS__POINTER_OFFSET(kbts_u16, Gdef, Gdef_ClassDefinitionOffset);
          kbts__ByteSwapClassDefinition(&ByteSwapContext, ClassDefBase);
        }

        kbts_un Gdef_MarkAttachmentClassDefinitionOffset = kbts__ReadU16Unaligned(&Gdef->MarkAttachmentClassDefinitionOffset);
        if(Gdef_MarkAttachmentClassDefinitionOffset)
        {
          kbts_u16 *ClassDefBase = KBTS__POINTER_OFFSET(kbts_u16, Gdef, Gdef_MarkAttachmentClassDefinitionOffset);
          kbts__ByteSwapClassDefinition(&ByteSwapContext, ClassDefBase);
        }

        kbts_u16 Gdef_Minor = kbts__ReadU16Unaligned(&Gdef->Minor);
        if(Gdef_Minor >= 2)
        {
          kbts_un Gdef_MarkGlyphSetsDefinitionOffset = kbts__ReadU16Unaligned(&Gdef->MarkGlyphSetsDefinitionOffset);

          if(Gdef_MarkGlyphSetsDefinitionOffset)
          {
            kbts__mark_glyph_sets *MarkGlyphSets = KBTS__POINTER_OFFSET(kbts__mark_glyph_sets, Gdef, Gdef_MarkGlyphSetsDefinitionOffset);
            if(kbts__ByteSwapArray16Context(&ByteSwapContext, &MarkGlyphSets->Format, 2))
            {
              if(kbts__ReadU16Unaligned(&MarkGlyphSets->Format) == 1)
              {
                kbts_un MarkGlyphSets_MarkGlyphSetCount = kbts__ReadU16Unaligned(&MarkGlyphSets->MarkGlyphSetCount);

                kbts_u32 *CoverageOffsets = KBTS__POINTER_AFTER(kbts_u32, MarkGlyphSets);
                if(kbts__ByteSwapArray32Context(&ByteSwapContext, CoverageOffsets, MarkGlyphSets_MarkGlyphSetCount))
                {
                  KBTS__FOR(MarkGlyphSetIndex, 0, MarkGlyphSets_MarkGlyphSetCount)
                  {
                    kbts_un CoverageOffset = kbts__ReadU32Unaligned(&CoverageOffsets[MarkGlyphSetIndex]);
                    kbts__coverage *Coverage = KBTS__POINTER_OFFSET(kbts__coverage, MarkGlyphSets, CoverageOffset);
                    kbts__ByteSwapCoverage(&ByteSwapContext, Coverage);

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
          kbts_un Gdef_ItemVariationStoreOffset = kbts__ReadU32Unaligned(&Gdef->ItemVariationStoreOffset);

          if(Gdef_ItemVariationStoreOffset)
          {
            kbts__ByteSwapItemVariationStore(&ByteSwapContext, KBTS__POINTER_OFFSET(kbts__item_variation_store, Gdef, Gdef_ItemVariationStoreOffset));
          }
        }

        if(kbts__EndBounds(&ByteSwapContext, &Bounds))
        {
          Font->Blob->Tables[KBTS_BLOB_TABLE_ID_GDEF].Length = 0;
        }
      }
    }

    {
      kbts_blob_table_id HeaTableIds[2] = {KBTS_BLOB_TABLE_ID_HHEA, KBTS_BLOB_TABLE_ID_VHEA};
      KBTS__FOR(HeaTableIndex, 0, KBTS__ARRAY_LENGTH(HeaTableIds))
      {
        char *TableEnd;
        kbts__hea *Hea = kbts__BlobTableHeaderChecked(Header, HeaTableIds[HeaTableIndex], kbts__hea, &TableEnd, &Result);

        if(Hea)
        {
          kbts__bounds Bounds = kbts__BeginBounds(&ByteSwapContext, Hea, TableEnd);

          kbts__ByteSwapArray16Context(&ByteSwapContext, (kbts_u16 *)Hea, sizeof(kbts__hea) / sizeof(kbts_u16));

          if(kbts__EndBounds(&ByteSwapContext, &Bounds))
          {
            Font->Blob->Tables[HeaTableIds[HeaTableIndex]].Length = 0;
          }
        }
      }
    }

    {
      kbts_blob_table_id MtxTableIds[2] = {KBTS_BLOB_TABLE_ID_HMTX, KBTS_BLOB_TABLE_ID_VMTX};

      KBTS__FOR(MtxTableIndex, 0, KBTS__ARRAY_LENGTH(MtxTableIds))
      {
        char *TableEnd;
        kbts_u16 *Mtx = kbts__BlobTableHeaderChecked(Header, MtxTableIds[MtxTableIndex], kbts_u16, &TableEnd, &Result);

        if(Mtx)
        {
          kbts__ByteSwapArray16Unchecked(Mtx, (kbts_un)(TableEnd - (char *)Mtx) / sizeof(kbts_u16));
        }
      }
    }

    {
      kbts_blob_table *MaxpTable = &Header->Tables[KBTS_BLOB_TABLE_ID_MAXP];

      if(MaxpTable->Length)
      {
        if(MaxpTable->Length >= 6)
        {
          kbts__maxp *Maxp = KBTS__POINTER_OFFSET(kbts__maxp, Header, MaxpTable->OffsetFromStartOfFile);
          char *TableEnd = KBTS__POINTER_OFFSET(char, Header, MaxpTable->OffsetFromStartOfFile + MaxpTable->Length);

          kbts__bounds Bounds = kbts__BeginBounds(&ByteSwapContext, Maxp, TableEnd);

          kbts_un Maxp_Major;
          kbts_un Maxp_Minor;
          if(kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &Maxp->Major, &Maxp_Major) &&
             kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &Maxp->Minor, &Maxp_Minor))
          {
            kbts_un U16Count = 0;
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
              if(kbts__ByteSwapArray16Context(&ByteSwapContext, &Maxp->GlyphCount, U16Count))
              {
                Header->GlyphCount = kbts__ReadU16Unaligned(&Maxp->GlyphCount);
              }
              else
              {
                // We need a valid MAXP table.
                Result = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
              }
            }
          }

          if(kbts__EndBounds(&ByteSwapContext, &Bounds))
          {
            Font->Blob->Tables[KBTS_BLOB_TABLE_ID_MAXP].Length = 0;
          }
        }
        else
        {
          Result = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
        }
      }
    }

    {
      kbts_blob_table *Os2Table = &Header->Tables[KBTS_BLOB_TABLE_ID_OS2];

      if(Os2Table->Length)
      {
        kbts__os2 *Os2 = KBTS__POINTER_OFFSET(kbts__os2, Header, Os2Table->OffsetFromStartOfFile);
        kbts_un Length = Os2Table->Length;

        if(Length >= 68)
        {
          kbts__ByteSwapArray16Unchecked(&Os2->Version, 16);
          kbts__ByteSwapArray32Unchecked(Os2->UnicodeRange, 4);
          kbts__ByteSwapArray16Unchecked(&Os2->Selection, 3);

          kbts_un Version = kbts__ReadU16Unaligned(&Os2->Version);

          if(Length >= 78)
          {
            kbts__ByteSwapArray16Unchecked((kbts_u16 *)&Os2->TypoAscender, 5);

            if(Version >= 1)
            {
              if(Length >= 86)
              {
                kbts__ByteSwapArray32Unchecked(Os2->CodePageRange, 2);

                if(Version >= 2)
                {
                  if(Length >= 96)
                  {
                    kbts__ByteSwapArray16Unchecked((kbts_u16 *)&Os2->Height, 5);

                    if(Version >= 5)
                    {
                      if(Length >= 100)
                      {
                        kbts__ByteSwapArray16Unchecked(&Os2->LowerOpticalPointSize, 2);
                      }
                      else
                      {
                        Result = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
                      }
                    }
                  }
                  else
                  {
                    Result = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
                  }
                }
              }
              else
              {
                Result = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
              }
            }
          }
        }
        else
        {
          Result = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
        }
      }
      // We should normally set Result to INVALID_FONT if there is no OS/2 table.
      // However, one Harfbuzz test has a font with no OS/2 table.
    }

    {
      char *TableEnd;
      kbts__name *Name = kbts__BlobTableHeaderChecked(Header, KBTS_BLOB_TABLE_ID_NAME, kbts__name, &TableEnd, &Result);
      if(Name)
      {
        kbts__bounds Bounds = kbts__BeginBounds(&ByteSwapContext, Name, TableEnd);

        if(kbts__ByteSwapArray16Context(&ByteSwapContext, &Name->Version, 3))
        {
          kbts__name_record *NameRecords = KBTS__POINTER_AFTER(kbts__name_record, Name);

          kbts_un Name_Count = kbts__ReadU16Unaligned(&Name->Count);
          if(kbts__ByteSwapArray16Context(&ByteSwapContext, &NameRecords->PlatformId, Name_Count * 6))
          {
            kbts__MarkOkToReadContext(&ByteSwapContext, NameRecords + Name_Count, TableEnd - (char *)(NameRecords + Name_Count));
          }
        }

        if(kbts__EndBounds(&ByteSwapContext, &Bounds))
        {
          Font->Blob->Tables[KBTS_BLOB_TABLE_ID_NAME].Length = 0;
        }
      }

      // We should normally set Result to INVALID_FONT if there is no name table.
      // However, one Harfbuzz test has a font with no name table.
    }

    {
      char *TableEnd;
      kbts__fvar *Fvar = kbts__BlobTableHeaderChecked(Header, KBTS_BLOB_TABLE_ID_FVAR, kbts__fvar, &TableEnd, &Result);
      if(Fvar)
      {
        kbts__bounds Bounds = kbts__BeginBounds(&ByteSwapContext, Fvar, TableEnd);

        if(kbts__ByteSwapArray16Context(&ByteSwapContext, &Fvar->Major, 8))
        {
          kbts__variation_axis_record *Axes = KBTS__POINTER_OFFSET(kbts__variation_axis_record, Fvar, kbts__ReadU16Unaligned(&Fvar->AxesArrayOffset));
          kbts_un AxisCount = kbts__ReadU16Unaligned(&Fvar->AxisCount);

          kbts__instance_record *Instances = (kbts__instance_record *)(Axes + AxisCount);
          kbts_un InstanceCount = kbts__ReadU16Unaligned(&Fvar->InstanceCount);
          kbts_un InstanceSize = kbts__ReadU16Unaligned(&Fvar->InstanceSize);

          if((char *)(Axes + AxisCount) <= TableEnd)
          {
            KBTS__FOR(AxisIndex, 0, AxisCount)
            {
              kbts__variation_axis_record *Axis = &Axes[AxisIndex];

              kbts__MarkOkToReadContext(&ByteSwapContext, &Axis->Tag, sizeof(Axis->Tag));
              kbts__ByteSwapArray32Context(&ByteSwapContext, (kbts_u32 *)&Axis->MinValue, 3);
              kbts__ByteSwapArray16Context(&ByteSwapContext, &Axis->Flags, 2);
            }

            kbts_b32 InstancesContainPostscriptNameId = (InstanceSize >= (sizeof(kbts__instance_record) + sizeof(kbts__fixed16_16) * AxisCount + sizeof(kbts_u16)));

            KBTS__FOR(InstanceIndex, 0, InstanceCount)
            {
              kbts__instance_record *Instance = KBTS__POINTER_OFFSET(kbts__instance_record, Instances, InstanceIndex * InstanceSize);
              kbts__fixed16_16 *InstanceCoordinates = KBTS__POINTER_AFTER(kbts__fixed16_16, Instance);

              kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &Instance->SubfamilyNameId, 0);
              kbts__ByteSwapArray32Context(&ByteSwapContext, (kbts_u32 *)InstanceCoordinates, AxisCount);

              if(InstancesContainPostscriptNameId)
              {
                kbts_u16 *InstancePostscriptNameId = (kbts_u16 *)(InstanceCoordinates + AxisCount);
                kbts__ByteSwap16InPlaceContext(&ByteSwapContext, InstancePostscriptNameId, 0);
              }
            }
          }
        }

        if(kbts__EndBounds(&ByteSwapContext, &Bounds))
        {
          Font->Blob->Tables[KBTS_BLOB_TABLE_ID_FVAR].Length = 0;
        }
      }
    }

    {
      char *TableEnd;
      kbts__avar *Avar = kbts__BlobTableHeaderChecked(Header, KBTS_BLOB_TABLE_ID_AVAR, kbts__avar, &TableEnd, &Result);
      if(Avar)
      {
        kbts__bounds Bounds = kbts__BeginBounds(&ByteSwapContext, Avar, TableEnd);

        if(kbts__ByteSwapArray16Context(&ByteSwapContext, &Avar->Major, 4))
        {
          char *At = KBTS__POINTER_AFTER(char, Avar);
          kbts_un Avar_AxisCount = kbts__ReadU16Unaligned(&Avar->AxisCount);

          KBTS__FOR(AxisIndex, 0, Avar_AxisCount)
          {
            kbts__segment_maps *SegmentMaps = (kbts__segment_maps *)At;

            if((char *)(SegmentMaps + 1) <= TableEnd)
            {
              kbts_un SegmentMaps_PositionMapCount;
              if(kbts__ByteSwap16InPlaceContext(&ByteSwapContext, &SegmentMaps->PositionMapCount, &SegmentMaps_PositionMapCount))
              {
                kbts__axis_value_map *AxisValueMaps = KBTS__POINTER_AFTER(kbts__axis_value_map, SegmentMaps);
                if(kbts__ByteSwapArray16Context(&ByteSwapContext, (kbts_u16 *)&AxisValueMaps->FromCoordinate, 2 * SegmentMaps_PositionMapCount))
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

        if(kbts__EndBounds(&ByteSwapContext, &Bounds))
        {
          Font->Blob->Tables[KBTS_BLOB_TABLE_ID_AVAR].Length = 0;
        }
      }
    }

    {
      kbts_blob_table_id TableIds[] = {KBTS_BLOB_TABLE_ID_HVAR, KBTS_BLOB_TABLE_ID_VVAR};
      kbts_u32 HeaderSizes[] = {sizeof(kbts__hvar_vvar_common), sizeof(kbts__vvar)};

      KBTS__FOR(TableIdIndex, 0, KBTS__ARRAY_LENGTH(TableIds))
      {
        kbts_u32 TableId = TableIds[TableIdIndex];
        kbts_un HeaderSize = HeaderSizes[TableIdIndex];

        char *TableEnd;
        kbts__hvar_vvar_common *HvarVvar = (kbts__hvar_vvar_common *)kbts__BlobTableHeaderCheckedManualSize(Header, TableId, HeaderSize, &TableEnd, &Result);

        if(HvarVvar)
        {
          kbts__bounds Bounds = kbts__BeginBounds(&ByteSwapContext, HvarVvar, TableEnd);

          kbts__ByteSwapArray16Context(&ByteSwapContext, &HvarVvar->Major, 2);
          kbts__ByteSwapArray32Context(&ByteSwapContext, &HvarVvar->ItemVariationStoreOffset, 4);

          kbts__ByteSwapItemVariationStore(&ByteSwapContext, KBTS__POINTER_OFFSET(kbts__item_variation_store, HvarVvar, kbts__ReadU32Unaligned(&HvarVvar->ItemVariationStoreOffset)));

          kbts_un HvarVvar_AdvanceWidthMappingOffset = kbts__ReadU32Unaligned(&HvarVvar->AdvanceWidthMappingOffset);
          if(HvarVvar_AdvanceWidthMappingOffset)
          {
            kbts__ByteSwapDeltaSetIndexMap(&ByteSwapContext, KBTS__POINTER_OFFSET(kbts__delta_set_index_map, HvarVvar, HvarVvar_AdvanceWidthMappingOffset));
          }

          kbts_un HvarVvar_LsbMappingOffset = kbts__ReadU32Unaligned(&HvarVvar->LsbMappingOffset);
          if(HvarVvar_LsbMappingOffset)
          {
            kbts__ByteSwapDeltaSetIndexMap(&ByteSwapContext, KBTS__POINTER_OFFSET(kbts__delta_set_index_map, HvarVvar, HvarVvar_LsbMappingOffset));
          }

          kbts_un HvarVvar_RsbMappingOffset = kbts__ReadU32Unaligned(&HvarVvar->RsbMappingOffset);
          if(HvarVvar_RsbMappingOffset)
          {
            kbts__ByteSwapDeltaSetIndexMap(&ByteSwapContext, KBTS__POINTER_OFFSET(kbts__delta_set_index_map, HvarVvar, HvarVvar_RsbMappingOffset));
          }

          if(TableId == KBTS_BLOB_TABLE_ID_VVAR)
          {
            kbts__vvar *Vvar = (kbts__vvar *)(HvarVvar);
            kbts_un Vvar_OriginMappingOffset;
            if(kbts__ByteSwap32InPlaceContext(&ByteSwapContext, &Vvar->OriginMappingOffset, &Vvar_OriginMappingOffset) &&
               Vvar_OriginMappingOffset)
            {
              kbts__ByteSwapDeltaSetIndexMap(&ByteSwapContext, KBTS__POINTER_OFFSET(kbts__delta_set_index_map, Vvar, Vvar_OriginMappingOffset));
            }
          }

          if(kbts__EndBounds(&ByteSwapContext, &Bounds))
          {
            Font->Blob->Tables[TableId].Length = 0;
          }
        }
      }
    }

    {
      char *TableEnd;
      kbts__mvar *Mvar = kbts__BlobTableHeaderChecked(Header, KBTS_BLOB_TABLE_ID_MVAR, kbts__mvar, &TableEnd, &Result);

      if(Mvar)
      {
        kbts__bounds Bounds = kbts__BeginBounds(&ByteSwapContext, Mvar, TableEnd);

        if(kbts__ByteSwapArray16Context(&ByteSwapContext, &Mvar->Major, 6))
        {
          kbts_un ValueRecordCount = kbts__ReadU16Unaligned(&Mvar->ValueRecordCount);
          kbts_un ValueRecordSize = kbts__ReadU16Unaligned(&Mvar->ValueRecordSize);

          char *ValueRecordAt = KBTS__POINTER_AFTER(char, Mvar);
          if((ValueRecordSize >= sizeof(kbts__mvar_value_record)) &&
             ((ValueRecordAt + ValueRecordCount * ValueRecordSize) <= TableEnd))
          {
            KBTS__FOR(ValueRecordIndex, 0, ValueRecordCount)
            {
              kbts__mvar_value_record *ValueRecord = (kbts__mvar_value_record *)ValueRecordAt;
              kbts__MarkOkToReadContext(&ByteSwapContext, &ValueRecord->Tag, sizeof(ValueRecord->Tag));

              if(kbts__ByteSwapArray16Context(&ByteSwapContext, &ValueRecord->DeltaSetOuterIndex, 2))
              {
                ValueRecordAt += ValueRecordSize;
              }
              else
              {
                break;
              }
            }

            kbts__ByteSwapItemVariationStore(&ByteSwapContext, KBTS__POINTER_OFFSET(kbts__item_variation_store, Mvar, kbts__ReadU16Unaligned(&Mvar->ItemVariationStoreOffset)));
          }
          else
          {
            ByteSwapContext.ErrorInCurrentBounds |= 1;
          }
        }

        if(kbts__EndBounds(&ByteSwapContext, &Bounds))
        {
          Font->Blob->Tables[KBTS_BLOB_TABLE_ID_MVAR].Length = 0;
        }
      }
    }

    char *GsubTableEnd;
    kbts__gsub_gpos *Gsub = (kbts__gsub_gpos *)kbts__BlobTableHeaderCheckedManualSize(Header, KBTS_BLOB_TABLE_ID_GSUB, 10, &GsubTableEnd, 0);
    if(Gsub)
    {
      kbts__bounds Bounds = kbts__BeginBounds(&ByteSwapContext, Gsub, GsubTableEnd);

      kbts__ByteSwapGsubGposCommon(&ByteSwapContext, Gsub);

      if(!ByteSwapContext.ErrorInCurrentBounds)
      {
        kbts_u16 LookupListOffset = kbts__ReadU16Unaligned(&Gsub->LookupListOffset);
        kbts_u16 ScriptListOffset = kbts__ReadU16Unaligned(&Gsub->ScriptListOffset);
        kbts_u16 FeatureListOffset = kbts__ReadU16Unaligned(&Gsub->FeatureListOffset);

        // @Robustness: Is this enough?
        if((LookupListOffset >= 10) &&
           (LookupListOffset != ScriptListOffset) &&
           (LookupListOffset != FeatureListOffset))
        {
          kbts__lookup_list *LookupList = kbts__GetLookupList(Gsub);
          kbts_un LookupList_Count = kbts__ReadU16Unaligned(&LookupList->Count);

          kbts_u16 *LookupList_Offsets = KBTS__POINTER_AFTER(kbts_u16, LookupList);
          if(kbts__ByteSwapArray16Context(&ByteSwapContext, LookupList_Offsets, LookupList_Count))
          {
            KBTS__FOR(LookupIndex, 0, LookupList_Count)
            {
              kbts__lookup *PackedLookup = kbts__GetLookup(LookupList, LookupIndex);

              KBTS_DUMPF("GSUB Lookup %llu:\n", LookupIndex);

              if(kbts__ByteSwapLookup(&ByteSwapContext, PackedLookup) &&
                 !ByteSwapContext.ErrorInCurrentBounds)
              {
                kbts__unpacked_lookup Lookup = kbts__UnpackLookup(Gdef, PackedLookup);
                KBTS_DUMPF("  Flags %u\n", Lookup.Flags);

                KBTS__FOR(SubstitutionIndex, 0, Lookup.SubtableCount)
                {
                  kbts_u16 *Base = KBTS__POINTER_OFFSET(kbts_u16, PackedLookup, kbts__ReadU16Unaligned(&Lookup.SubtableOffsets[SubstitutionIndex]));

                  KBTS_DUMPF("  Subtable %llu:\n", SubstitutionIndex);

                  kbts__ByteSwapGsubLookupSubtable(&ByteSwapContext, Lookup.Type, Base);
                }
              }
            }
          }
        }
      }

      if(kbts__EndBounds(&ByteSwapContext, &Bounds))
      {
        Font->Blob->Tables[KBTS_BLOB_TABLE_ID_GSUB].Length = 0;
      }
    }

    {
      char *TableEnd;
      kbts__gsub_gpos *Gpos = (kbts__gsub_gpos *)kbts__BlobTableHeaderCheckedManualSize(Header, KBTS_BLOB_TABLE_ID_GPOS, 10, &TableEnd, 0);

      if(Gpos)
      {
        kbts__bounds Bounds = kbts__BeginBounds(&ByteSwapContext, Gpos, TableEnd);

        kbts__ByteSwapGsubGposCommon(&ByteSwapContext, Gpos);
        if(!ByteSwapContext.ErrorInCurrentBounds)
        {
          kbts__lookup_list *LookupList = kbts__GetLookupList(Gpos);
          kbts_un LookupList_Count = kbts__ReadU16Unaligned(&LookupList->Count);

          if(kbts__ByteSwapArray16Context(&ByteSwapContext, KBTS__POINTER_AFTER(kbts_u16, LookupList), LookupList_Count))
          {
            KBTS__FOR(LookupIndex, 0, LookupList_Count)
            {
              kbts__lookup *PackedLookup = kbts__GetLookup(LookupList, LookupIndex);

              KBTS_DUMPF("GPOS Lookup %llu:\n", LookupIndex);

              if(kbts__ByteSwapLookup(&ByteSwapContext, PackedLookup) &&
                 !ByteSwapContext.ErrorInCurrentBounds)
              {
                kbts__unpacked_lookup Lookup = kbts__UnpackLookup(Gdef, PackedLookup);

                KBTS_DUMPF("  Flags %x\n", Lookup.Flags);

                KBTS__FOR(SubstitutionIndex, 0, Lookup.SubtableCount)
                {
                  kbts_u16 *Base = KBTS__POINTER_OFFSET(kbts_u16, PackedLookup, kbts__ReadU16Unaligned(&Lookup.SubtableOffsets[SubstitutionIndex]));

                  KBTS_DUMPF("  Subtable %llu:\n", (kbts_un)SubstitutionIndex);

                  kbts__ByteSwapGposLookupSubtable(&ByteSwapContext, LookupList, Lookup.Type, Base);
                }
              }
            }
          }
        }

        if(kbts__EndBounds(&ByteSwapContext, &Bounds))
        {
          Font->Blob->Tables[KBTS_BLOB_TABLE_ID_GPOS].Length = 0;
        }
      }
    }

    // At this point, we are done byteswapping the file, so we can start reusing scratch memory.

    // Bake our own data.

    if(!Result && Header->Tables[KBTS_BLOB_TABLE_ID_MAXP].Length)
    {
      kbts_un GlyphCount = Header->GlyphCount;
      kbts_un LookupCount = Header->LookupCount;
      kbts_un SubtableCount = Header->LookupSubtableCount;

      kbts_u32 *GlyphLookupMatrix = kbts__PointerPushArray(&Bump, kbts_u32, State->GlyphLookupMatrixSizeInBytes / sizeof(kbts_u32));
      kbts_u32 *GlyphLookupSubtableMatrix = kbts__PointerPushArray(&Bump, kbts_u32, State->GlyphLookupSubtableMatrixSizeInBytes / sizeof(kbts_u32));
      kbts_u32 *LookupSubtableIndexOffsets = kbts__PointerPushArray(&Bump, kbts_u32, State->LookupCount);

      std::memset(GlyphLookupMatrix, 0, State->GlyphLookupMatrixSizeInBytes);
      std::memset(GlyphLookupSubtableMatrix, 0, State->GlyphLookupSubtableMatrixSizeInBytes);
      std::memset(LookupSubtableIndexOffsets, 0, sizeof(kbts_u32) * State->LookupCount);

      kbts_un GposLookupIndexOffset = 0;
      kbts_un RunningLookupIndex = 0;
      kbts_un RunningSubtableIndex = 0;

      kbts_blob_table_id TableIds[2] = {KBTS_BLOB_TABLE_ID_GSUB, KBTS_BLOB_TABLE_ID_GPOS};
      KBTS__FOR(TableIdIndex, 0, KBTS__ARRAY_LENGTH(TableIds))
      {
        kbts_blob_table_id TableId = TableIds[TableIdIndex];
        kbts_blob_table *Table = &Header->Tables[TableId];

        if(Table->Length)
        {
          kbts__gsub_gpos *ShapingTable = KBTS__POINTER_OFFSET(kbts__gsub_gpos, Header, Table->OffsetFromStartOfFile);
          int InGpos = (TableId == KBTS_BLOB_TABLE_ID_GPOS);
          kbts_shaping_table ShapingTableId = (kbts_shaping_table)(InGpos ? KBTS_SHAPING_TABLE_GPOS : KBTS_SHAPING_TABLE_GSUB);

          if(ShapingTable)
          {
            kbts__bounds Bounds = kbts__BeginBounds(&ByteSwapContext, ShapingTable, (char *)ShapingTable + Table->Length);

            kbts__lookup_list *LookupList = kbts__GetLookupList(ShapingTable);
            if(!kbts__SpanIsInBounds(&ByteSwapContext, LookupList, LookupList + 1))
            {
              goto InvalidTable;
            }

            kbts_un LookupList_Count = kbts__ReadU16Unaligned(&LookupList->Count);

            KBTS__FOR(LookupIndex, 0, LookupList_Count)
            {
              kbts__lookup *PackedLookup = kbts__GetLookup(LookupList, LookupIndex);
              if(!kbts__SpanIsInBounds(&ByteSwapContext, PackedLookup, PackedLookup + 1))
              {
                goto InvalidTable;
              }

              kbts_u16 Lookup_Type = kbts__ReadU16Unaligned(&PackedLookup->Type);
              kbts_un Lookup_SubtableCount = kbts__ReadU16Unaligned(&PackedLookup->SubtableCount);
              kbts_un OffsetCount = Lookup_SubtableCount;
              if(kbts__ReadU16Unaligned(&PackedLookup->Flag) & KBTS__LOOKUP_FLAG_USE_MARK_FILTERING_SET)
              {
                OffsetCount += 1;
              }

              kbts_u16 *Lookup_SubtableOffsets = KBTS__POINTER_AFTER(kbts_u16, PackedLookup);
              if(!kbts__SpanIsInBounds(&ByteSwapContext, Lookup_SubtableOffsets, Lookup_SubtableOffsets + OffsetCount))
              {
                goto InvalidTable;
              }

              LookupSubtableIndexOffsets[RunningLookupIndex] = (kbts_u32)RunningSubtableIndex;

              KBTS__FOR(SubtableIndex, 0, Lookup_SubtableCount)
              {
                kbts_u16 LookupType = Lookup_Type;
                kbts_u16 *Base = KBTS__POINTER_OFFSET(kbts_u16, PackedLookup, kbts__ReadU16Unaligned(&Lookup_SubtableOffsets[SubtableIndex]));

                while((!InGpos && (LookupType == 7)) ||
                      (InGpos && (LookupType == 9)))
                {
                  kbts__extension *Extension = (kbts__extension *)Base;
                  if(!kbts__SpanIsInBounds(&ByteSwapContext, Extension, Extension + 1))
                  {
                    goto InvalidTable;
                  }

                  // CAREFUL: Here, we remap LookupType only.
                  // Do not use Lookup.Type beyond this point!
                  LookupType = kbts__ReadU16Unaligned(&Extension->LookupType);
                  Base = KBTS__POINTER_OFFSET(kbts_u16, Extension, kbts__ReadU32Unaligned(&Extension->Offset));
                }

                kbts__coverage *Coverage = 0;

                if(!kbts__SpanIsInBounds(&ByteSwapContext, Base, Base + 1))
                {
                  goto InvalidTable;
                }

                if(kbts__LookupBeginsWithCoverage(ShapingTableId, LookupType, kbts__ReadU16Unaligned(&Base[0])))
                {
                  Coverage = KBTS__POINTER_OFFSET(kbts__coverage, Base, kbts__ReadU16Unaligned(&Base[1]));
                }

                if(!InGpos && (LookupType == 4))
                {
                  kbts__ligature_substitution *Subst = (kbts__ligature_substitution *)Base;
                  if(!kbts__SpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                  {
                    goto InvalidTable;
                  }

                  kbts_un Subst_LigatureSetCount = kbts__ReadU16Unaligned(&Subst->LigatureSetCount);

                  KBTS__FOR(SetIndex, 0, Subst_LigatureSetCount)
                  {
                    kbts__ligature_set *Set = kbts__GetLigatureSet(Subst, SetIndex);
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, Set, Set + 1))
                    {
                      goto InvalidTable;
                    }

                    kbts_un Set_Count = kbts__ReadU16Unaligned(&Set->Count);
                    kbts_u16 *LigatureOffsets = KBTS__POINTER_AFTER(kbts_u16, Set);
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, LigatureOffsets, LigatureOffsets + Set_Count))
                    {
                      goto InvalidTable;
                    }

                    KBTS__FOR(LigatureIndex, 0, Set_Count)
                    {
                      kbts__ligature *Ligature = kbts__GetLigature(Set, LigatureIndex);
                      if(!kbts__SpanIsInBounds(&ByteSwapContext, Ligature, Ligature + 1))
                      {
                        goto InvalidTable;
                      }

                      kbts_un Ligature_ComponentCount = kbts__ReadU16Unaligned(&Ligature->ComponentCount);
                      kbts_u16 *Ids = KBTS__POINTER_AFTER(kbts_u16, Ligature);
                      if(!kbts__SpanIsInBounds(&ByteSwapContext, Ids, Ids + Ligature_ComponentCount - 1))
                      {
                        goto InvalidTable;
                      }

                      KBTS__FOR(IdIndex, 1, Ligature_ComponentCount)
                      {
                        kbts_un GlyphId = kbts__ReadU16Unaligned(&Ids[IdIndex - 1]);

                        kbts__matrix_index SubtableMatrixIndex = kbts__GlyphLookupSubtableMatrixIndex(RunningSubtableIndex, SubtableCount, GlyphId, GlyphCount);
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
                  switch(kbts__ReadU16Unaligned(&Base[0]))
                  {
                  case 1:
                  {
                    kbts__sequence_context_1 *Subst = (kbts__sequence_context_1 *)Base;
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                    {
                      goto InvalidTable;
                    }
                    kbts_un Subst_SeqRuleSetCount = kbts__ReadU16Unaligned(&Subst->SeqRuleSetCount);

                    kbts_u16 *SequenceRuleSetOffsets = KBTS__POINTER_AFTER(kbts_u16, Subst);
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, SequenceRuleSetOffsets, SequenceRuleSetOffsets + Subst_SeqRuleSetCount))
                    {
                      goto InvalidTable;
                    }

                    KBTS__FOR(SetIndex, 0, Subst_SeqRuleSetCount)
                    {
                      kbts__sequence_rule_set *Set = kbts__GetSequenceRuleSet(Subst, SetIndex);

                      if(Set)
                      {
                        if(!kbts__SpanIsInBounds(&ByteSwapContext, Set, Set + 1))
                        {
                          goto InvalidTable;
                        }
                        kbts_un Set_Count = kbts__ReadU16Unaligned(&Set->Count);

                        KBTS__FOR(RuleIndex, 0, Set_Count)
                        {
                          kbts__sequence_rule *Rule = kbts__GetSequenceRule(Set, RuleIndex);
                          if(!kbts__SpanIsInBounds(&ByteSwapContext, Rule, Rule + 1))
                          {
                            goto InvalidTable;
                          }
                          kbts_un Rule_GlyphCount = kbts__ReadU16Unaligned(&Rule->GlyphCount);

                          kbts_u16 *SequenceGlyphIds = KBTS__POINTER_AFTER(kbts_u16, Rule);
                          if(!kbts__SpanIsInBounds(&ByteSwapContext, SequenceGlyphIds, SequenceGlyphIds + Rule_GlyphCount))
                          {
                            goto InvalidTable;
                          }

                          KBTS__FOR(InputIndex, 1, Rule_GlyphCount)
                          {
                            kbts_un GlyphId = kbts__ReadU16Unaligned(&SequenceGlyphIds[InputIndex - 1]);

                            kbts__matrix_index SubtableMatrixIndex = kbts__GlyphLookupSubtableMatrixIndex(RunningSubtableIndex, SubtableCount, GlyphId, GlyphCount);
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
                    kbts__sequence_context_2 *Subst = (kbts__sequence_context_2 *)Base;
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                    {
                      goto InvalidTable;
                    }
                    kbts_un Subst_ClassSequenceRuleSetCount = kbts__ReadU16Unaligned(&Subst->ClassSequenceRuleSetCount);

                    kbts_u16 *ClassSequenceRuleSetOffsets = KBTS__POINTER_AFTER(kbts_u16, Subst);
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, ClassSequenceRuleSetOffsets, ClassSequenceRuleSetOffsets + Subst_ClassSequenceRuleSetCount))
                    {
                      goto InvalidTable;
                    }

                    kbts_u64 ClassesIncluded[16] = KBTS__ZERO;

                    KBTS__FOR(SetIndex, 0, Subst_ClassSequenceRuleSetCount)
                    {
                      kbts__class_sequence_rule_set *Set = kbts__GetClassSequenceRuleSet(Subst, SetIndex);
                      if(Set)
                      {
                        if(!kbts__SpanIsInBounds(&ByteSwapContext, Set, Set + 1))
                        {
                          goto InvalidTable;
                        }
                        kbts_un Set_Count = kbts__ReadU16Unaligned(&Set->Count);

                        KBTS__FOR(RuleIndex, 0, Set_Count)
                        {
                          kbts__class_sequence_rule *Rule = kbts__GetClassSequenceRule(Set, RuleIndex);
                          if(!kbts__SpanIsInBounds(&ByteSwapContext, Rule, Rule + 1))
                          {
                            goto InvalidTable;
                          }
                          kbts_un Rule_GlyphCount = kbts__ReadU16Unaligned(&Rule->GlyphCount);

                          kbts_u16 *SequenceClasses = KBTS__POINTER_AFTER(kbts_u16, Rule);
                          if(!kbts__SpanIsInBounds(&ByteSwapContext, SequenceClasses, SequenceClasses + Rule_GlyphCount - 1))
                          {
                            goto InvalidTable;
                          }

                          KBTS__FOR(SequenceIndex, 1, Rule_GlyphCount)
                          {
                            kbts_un Class = kbts__ReadU16Unaligned(&SequenceClasses[SequenceIndex - 1]);

                            if(Class < (KBTS__ARRAY_LENGTH(ClassesIncluded) * 64))
                            {
                              ClassesIncluded[Class / 64] |= 1ull << (Class % 64);
                            }
                          }
                        }
                      }
                    }

                    kbts_u16 *ClassDefBase = KBTS__POINTER_OFFSET(kbts_u16, Subst, kbts__ReadU16Unaligned(&Subst->ClassDefOffset));
                    kbts__MarkMatrixClassDef(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, ClassDefBase, ClassesIncluded, KBTS__ARRAY_LENGTH(ClassesIncluded));
                  } break;

                  case 3:
                  {
                    kbts__sequence_context_3 *Subst = (kbts__sequence_context_3 *)Base;
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                    {
                      goto InvalidTable;
                    }
                    kbts_un Subst_GlyphCount = kbts__ReadU16Unaligned(&Subst->GlyphCount);

                    kbts_u16 *CoverageOffsets = KBTS__POINTER_AFTER(kbts_u16, Subst);
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, CoverageOffsets, CoverageOffsets + Subst_GlyphCount))
                    {
                      goto InvalidTable;
                    }

                    KBTS__FOR(CoverageIndex, 1, Subst_GlyphCount)
                    {
                      kbts__coverage *SubstCoverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&CoverageOffsets[CoverageIndex]));

                      kbts__MarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, SubstCoverage, 1);
                    }

                    Coverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&CoverageOffsets[0]));
                  } break;
                  }
                }
                else if((!InGpos && (LookupType == 6)) ||
                        (InGpos && (LookupType == 8)))
                {
                  switch(kbts__ReadU16Unaligned(&Base[0]))
                  {
                  case 1:
                  {
                    kbts__chained_sequence_context_1 *Subst = (kbts__chained_sequence_context_1 *)Base;
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                    {
                      goto InvalidTable;
                    }
                    kbts_un Subst_ChainedSequenceRuleSetCount = kbts__ReadU16Unaligned(&Subst->ChainedSequenceRuleSetCount);

                    kbts_u16 *ChainedSequenceRuleSetOffsets = KBTS__POINTER_AFTER(kbts_u16, Subst);
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, ChainedSequenceRuleSetOffsets, ChainedSequenceRuleSetOffsets + Subst_ChainedSequenceRuleSetCount))
                    {
                      goto InvalidTable;
                    }

                    KBTS__FOR(SetIndex, 0, Subst_ChainedSequenceRuleSetCount)
                    {
                      kbts__chained_sequence_rule_set *Set = KBTS__POINTER_OFFSET(kbts__chained_sequence_rule_set, Subst, kbts__ReadU16Unaligned(&ChainedSequenceRuleSetOffsets[SetIndex]));
                      if(!kbts__SpanIsInBounds(&ByteSwapContext, Set, Set + 1))
                      {
                        goto InvalidTable;
                      }
                      kbts_un Set_Count = kbts__ReadU16Unaligned(&Set->Count);

                      kbts_u16 *ChainedClassSequenceRuleOffsets = KBTS__POINTER_AFTER(kbts_u16, Set);
                      if(!kbts__SpanIsInBounds(&ByteSwapContext, ChainedClassSequenceRuleOffsets, ChainedClassSequenceRuleOffsets + Set_Count))
                      {
                        goto InvalidTable;
                      }

                      KBTS__FOR(RuleIndex, 0, Set_Count)
                      {
                        kbts__chained_sequence_rule *Rule = kbts__GetChainedClassSequenceRule(Set, RuleIndex);

                        kbts__unpacked_chained_sequence_rule Unpacked;
                        if(!kbts__UnpackChainedSequenceRuleChecked(&ByteSwapContext, Rule, &Unpacked))
                        {
                          goto InvalidTable;
                        }

                        KBTS__FOR(BacktrackIndex, 0, Unpacked.BacktrackCount)
                        {
                          kbts_un GlyphId = kbts__ReadU16Unaligned(&Unpacked.Backtrack[BacktrackIndex]);
                          kbts__matrix_index SubtableMatrixIndex = kbts__GlyphLookupSubtableMatrixIndex(RunningSubtableIndex, SubtableCount, GlyphId, GlyphCount);
                          if(SubtableMatrixIndex.Valid)
                          {
                            GlyphLookupSubtableMatrix[SubtableMatrixIndex.WordIndex] |= 1u << SubtableMatrixIndex.BitIndex;
                          }
                        }

                        KBTS__FOR(InputIndex, 1, Unpacked.InputCount)
                        {
                          kbts_un GlyphId = kbts__ReadU16Unaligned(&Unpacked.Input[InputIndex - 1]);
                          kbts__matrix_index SubtableMatrixIndex = kbts__GlyphLookupSubtableMatrixIndex(RunningSubtableIndex, SubtableCount, GlyphId, GlyphCount);
                          if(SubtableMatrixIndex.Valid)
                          {
                            GlyphLookupSubtableMatrix[SubtableMatrixIndex.WordIndex] |= 1u << SubtableMatrixIndex.BitIndex;
                          }
                        }

                        KBTS__FOR(LookaheadIndex, 0, Unpacked.LookaheadCount)
                        {
                          kbts_un GlyphId = kbts__ReadU16Unaligned(&Unpacked.Lookahead[LookaheadIndex]);
                          kbts__matrix_index SubtableMatrixIndex = kbts__GlyphLookupSubtableMatrixIndex(RunningSubtableIndex, SubtableCount, GlyphId, GlyphCount);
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
                    kbts__chained_sequence_context_2 *Subst = (kbts__chained_sequence_context_2 *)Base;
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                    {
                      goto InvalidTable;
                    }

                    kbts_un BacktrackClassDefOffset = kbts__ReadU16Unaligned(&Subst->BacktrackClassDefOffset);
                    kbts_un InputClassDefOffset = kbts__ReadU16Unaligned(&Subst->InputClassDefOffset);
                    kbts_un LookaheadClassDefOffset = kbts__ReadU16Unaligned(&Subst->LookaheadClassDefOffset);

                    kbts_u16 *BacktrackClassDefinition = 0;
                    if(BacktrackClassDefOffset)
                    {
                      BacktrackClassDefinition = KBTS__POINTER_OFFSET(kbts_u16, Subst, BacktrackClassDefOffset);
                    }

                    kbts_u16 *InputClassDefinition = 0;
                    if(InputClassDefOffset)
                    {
                      InputClassDefinition = KBTS__POINTER_OFFSET(kbts_u16, Subst, InputClassDefOffset);
                    }

                    kbts_u16 *LookaheadClassDefinition = 0;
                    if(LookaheadClassDefOffset)
                    {
                      LookaheadClassDefinition = KBTS__POINTER_OFFSET(kbts_u16, Subst, LookaheadClassDefOffset);
                    }

                    kbts_u64 BacktrackClassesIncluded[16] = KBTS__ZERO;
                    kbts_u64 InputClassesIncluded[16] = KBTS__ZERO;
                    kbts_u64 LookaheadClassesIncluded[16] = KBTS__ZERO;

                    kbts_un Subst_ChainedClassSequenceRuleSetCount = kbts__ReadU16Unaligned(&Subst->ChainedClassSequenceRuleSetCount);
                    kbts_u16 *ChainedClassSequenceRuleSetOffsets = KBTS__POINTER_AFTER(kbts_u16, Subst);
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, ChainedClassSequenceRuleSetOffsets, ChainedClassSequenceRuleSetOffsets + Subst_ChainedClassSequenceRuleSetCount))
                    {
                      goto InvalidTable;
                    }

                    KBTS__FOR(SetIndex, 0, Subst_ChainedClassSequenceRuleSetCount)
                    {
                      kbts__chained_sequence_rule_set *Set = kbts__GetChainedClassSequenceRuleSet(Subst, SetIndex);
                      if(Set)
                      {
                        if(!kbts__SpanIsInBounds(&ByteSwapContext, Set, Set + 1))
                        {
                          goto InvalidTable;
                        }

                        kbts_un Set_Count = kbts__ReadU16Unaligned(&Set->Count);

                        kbts_u16 *ChainedSequenceRuleOffsets = KBTS__POINTER_AFTER(kbts_u16, Set);
                        if(!kbts__SpanIsInBounds(&ByteSwapContext, ChainedSequenceRuleOffsets, ChainedSequenceRuleOffsets + Set_Count))
                        {
                          goto InvalidTable;
                        }

                        KBTS__FOR(RuleIndex, 0, Set_Count)
                        {
                          kbts__chained_sequence_rule *Rule = kbts__GetChainedSequenceRule(Set, RuleIndex);

                          kbts__unpacked_chained_sequence_rule Unpacked;
                          if(!kbts__UnpackChainedSequenceRuleChecked(&ByteSwapContext, Rule, &Unpacked))
                          {
                            goto InvalidTable;
                          }

                          KBTS__FOR(BacktrackIndex, 0, Unpacked.BacktrackCount)
                          {
                            kbts_un Class = kbts__ReadU16Unaligned(&Unpacked.Backtrack[BacktrackIndex]);
                            if(Class < (KBTS__ARRAY_LENGTH(BacktrackClassesIncluded) * 64))
                            {
                              BacktrackClassesIncluded[Class / 64] |= 1ull << (Class % 64);
                            }
                          }

                          KBTS__FOR(InputIndex, 1, Unpacked.InputCount)
                          {
                            kbts_un Class = kbts__ReadU16Unaligned(&Unpacked.Input[InputIndex - 1]);
                            if(Class < (KBTS__ARRAY_LENGTH(InputClassesIncluded) * 64))
                            {
                              InputClassesIncluded[Class / 64] |= 1ull << (Class % 64);
                            }
                          }

                          KBTS__FOR(LookaheadIndex, 0, Unpacked.LookaheadCount)
                          {
                            kbts_un Class = kbts__ReadU16Unaligned(&Unpacked.Lookahead[LookaheadIndex]);
                            if(Class < (KBTS__ARRAY_LENGTH(LookaheadClassesIncluded) * 64))
                            {
                              LookaheadClassesIncluded[Class / 64] |= 1ull << (Class % 64);
                            }
                          }
                        }
                      }
                    }

                    kbts__MarkMatrixClassDef(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, BacktrackClassDefinition, BacktrackClassesIncluded, KBTS__ARRAY_LENGTH(BacktrackClassesIncluded));
                    kbts__MarkMatrixClassDef(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, InputClassDefinition, InputClassesIncluded, KBTS__ARRAY_LENGTH(InputClassesIncluded));
                    kbts__MarkMatrixClassDef(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, LookaheadClassDefinition, LookaheadClassesIncluded, KBTS__ARRAY_LENGTH(LookaheadClassesIncluded));
                  } break;

                  case 3:
                  {
                    kbts__chained_sequence_context_3 *Subst = (kbts__chained_sequence_context_3 *)Base;
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                    {
                      goto InvalidTable;
                    }

                    kbts_un BacktrackCount = kbts__ReadU16Unaligned(&Subst->BacktrackGlyphCount);
                    kbts_u16 *BacktrackCoverageOffsets = KBTS__POINTER_AFTER(kbts_u16, Subst);
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, BacktrackCoverageOffsets, BacktrackCoverageOffsets + BacktrackCount + 1))
                    {
                      goto InvalidTable;
                    }

                    kbts_un InputCount = kbts__ReadU16Unaligned(&BacktrackCoverageOffsets[BacktrackCount]);
                    kbts_u16 *InputCoverageOffsets = BacktrackCoverageOffsets + BacktrackCount + 1;
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, InputCoverageOffsets, InputCoverageOffsets + InputCount + 1))
                    {
                      goto InvalidTable;
                    }

                    kbts_un LookaheadCount = kbts__ReadU16Unaligned(&InputCoverageOffsets[InputCount]);
                    kbts_u16 *LookaheadCoverageOffsets = InputCoverageOffsets + InputCount + 1;
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, LookaheadCoverageOffsets, LookaheadCoverageOffsets + LookaheadCount + 1))
                    {
                      goto InvalidTable;
                    }

                    kbts_un RecordCount = kbts__ReadU16Unaligned(&LookaheadCoverageOffsets[LookaheadCount]);
                    kbts__sequence_lookup_record *Records = (kbts__sequence_lookup_record *)(LookaheadCoverageOffsets + LookaheadCount + 1);
                    if(!kbts__SpanIsInBounds(&ByteSwapContext, Records, Records + RecordCount))
                    {
                      goto InvalidTable;
                    }

                    Coverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&InputCoverageOffsets[0]));

                    KBTS__FOR(BacktrackCoverageIndex, 0, BacktrackCount)
                    {
                      kbts__coverage *SubCoverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&BacktrackCoverageOffsets[BacktrackCoverageIndex]));
                      kbts__MarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, SubCoverage, 1);
                    }

                    KBTS__FOR(InputCoverageIndex, 1, InputCount)
                    {
                      kbts__coverage *SubCoverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&InputCoverageOffsets[InputCoverageIndex]));
                      kbts__MarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, SubCoverage, 1);
                    }

                    KBTS__FOR(LookaheadCoverageIndex, 0, LookaheadCount)
                    {
                      kbts__coverage *SubCoverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&LookaheadCoverageOffsets[LookaheadCoverageIndex]));
                      kbts__MarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, SubCoverage, 1);
                    }
                  } break;
                  }
                }
                else if(!InGpos && (LookupType == 8))
                {
                  kbts__reverse_chain_substitution *Subst = (kbts__reverse_chain_substitution *)Base;
                  if(!kbts__SpanIsInBounds(&ByteSwapContext, Subst, Subst + 1))
                  {
                    goto InvalidTable;
                  }

                  kbts_un BacktrackCount = kbts__ReadU16Unaligned(&Subst->BacktrackGlyphCount);
                  kbts_u16 *BacktrackCoverageOffsets = KBTS__POINTER_AFTER(kbts_u16, Subst);
                  if(!kbts__SpanIsInBounds(&ByteSwapContext, BacktrackCoverageOffsets, BacktrackCoverageOffsets + BacktrackCount + 1))
                  {
                    goto InvalidTable;
                  }

                  kbts_un LookaheadCount = kbts__ReadU16Unaligned(&BacktrackCoverageOffsets[BacktrackCount]);
                  kbts_u16 *LookaheadCoverageOffsets = BacktrackCoverageOffsets + BacktrackCount + 1;
                  if(!kbts__SpanIsInBounds(&ByteSwapContext, LookaheadCoverageOffsets, LookaheadCoverageOffsets + LookaheadCount + 1))
                  {
                    goto InvalidTable;
                  }

                  kbts_un SubstituteGlyphCount = kbts__ReadU16Unaligned(&LookaheadCoverageOffsets[LookaheadCount]);
                  kbts_u16 *SubstituteGlyphIds = LookaheadCoverageOffsets + LookaheadCount + 1;
                  if(!kbts__SpanIsInBounds(&ByteSwapContext, SubstituteGlyphIds, SubstituteGlyphIds + SubstituteGlyphCount))
                  {
                    goto InvalidTable;
                  }

                  KBTS__FOR(BacktrackIndex, 0, BacktrackCount)
                  {
                    kbts__coverage *SubCoverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&BacktrackCoverageOffsets[BacktrackIndex]));
                    kbts__MarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, SubCoverage, 1);
                  }

                  KBTS__FOR(LookaheadIndex, 0, LookaheadCount)
                  {
                    kbts__coverage *SubCoverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&LookaheadCoverageOffsets[LookaheadIndex]));
                    kbts__MarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, SubCoverage, 1);
                  }
                }

                kbts__MarkMatrixCoverage(GlyphLookupMatrix, RunningLookupIndex, LookupCount, GlyphCount, Coverage, 0);
                kbts__MarkMatrixCoverage(GlyphLookupSubtableMatrix, RunningSubtableIndex, SubtableCount, GlyphCount, Coverage, 1);

                RunningSubtableIndex += 1;
              }

              RunningLookupIndex += 1;
            }

            kbts__EndBounds(&ByteSwapContext, &Bounds);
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

      Header->GposLookupIndexOffset = (kbts_u32)GposLookupIndexOffset;
      Header->GlyphLookupMatrixOffsetFromStartOfFile = KBTS__POINTER_DIFF32(GlyphLookupMatrix, Header);
      Header->GlyphLookupSubtableMatrixOffsetFromStartOfFile = KBTS__POINTER_DIFF32(GlyphLookupSubtableMatrix, Header);
      Header->LookupSubtableIndexOffsetsOffsetFromStartOfFile = KBTS__POINTER_DIFF32(LookupSubtableIndexOffsets, Header);
    }
  }

  if(0)
  {
    InvalidFont:;
    Result = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
  }

  if(Result != KBTS_LOAD_FONT_ERROR_NONE)
  {
    Font->Blob = 0;
  }
  Font->Error = Result;

  return Result;
}

}}//qor::textshaping
