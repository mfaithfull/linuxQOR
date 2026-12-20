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

// doc: docs/src/qor/essentials/text/shaping/font/load.md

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
#include "../engine/glyph_storage.h"
#include "../font/blob.h"
#include "../font/load.h"

namespace qor{ namespace textshaping{

int kbts_FontCount(void *Data, int Size)
{
  int Result = 0;

  if(Data && (Size >= 4))
  {
    kbts_u32 Magic = kbts__ReadU32Unaligned((kbts_u32 *)Data);

    if(Magic == KBTS_FOURCC('t', 't', 'c', 'f'))
    {
      kbts__ttc_header *Header = (kbts__ttc_header *)Data;

      if(kbts__ReadU32Unaligned(&Header->Magic) == KBTS_FOURCC('t', 't', 'c', 'f'))
      {
        Result = (int)kbts__ByteSwap32(kbts__ReadU32Unaligned(&Header->FontCount));
      }
    }
    else if((Magic == KBTS_FOURCC('O', 'T', 'T', 'O')) ||
            (Magic == KBTS__U32BE(0x10000)) ||
            (Magic == KBTS_FOURCC('k', 'b', 't', 's')))
    {
      Result = 1;
    }
  }

  return Result;
}

kbts__cmap_subtable_pointer kbts__SelectCmapSubtable(kbts__cmap *Cmap, kbts_b32 ByteSwap, char *TableEnd, kbts__cmap_14 **Cmap14, kbts_u16 *ResultFormat)
{
  kbts__cmap_subtable_pointer Result = KBTS__ZERO;

  kbts_u16 PreferredFormat = 1;
  kbts_un Cmap_TableCount = kbts__ReadU16Unaligned(&Cmap->TableCount);
  KBTS__FOR(It, 0, Cmap_TableCount)
  {
    kbts__cmap_subtable_pointer Subtable = kbts__GetCmapSubtable(Cmap, It);
    if((char *)(Subtable.Subtable + 1) <= TableEnd)
    {
      kbts_u16 Format = kbts__ReadU16Unaligned(Subtable.Subtable);

      if(ByteSwap)
      {
        Format = kbts__ByteSwap16(Format);
      }

      if(Format == 14)
      {
        if((char *)(Subtable.Subtable + sizeof(kbts__cmap_14)) <= TableEnd)
        {
          if(Cmap14)
          {
            *Cmap14 = (kbts__cmap_14 *)Subtable.Subtable;
          }
        }
      }
      else if(!Result.Subtable)
      {
        Result = Subtable;
      }
      else if(Format < KBTS__ARRAY_LENGTH(kbts__CmapFormatPrecedence))
      {
        kbts_u16 Precedence = kbts__CmapFormatPrecedence[Format];
        kbts_u16 PreferredPrecedence = kbts__CmapFormatPrecedence[PreferredFormat];

        if((Precedence > PreferredPrecedence) || ((Precedence == PreferredPrecedence) && (Subtable.PlatformId == 3)))
        {
          Result = Subtable;
          if(ResultFormat)
          {
            *ResultFormat = Format;
          }
        }
      }
    }
  }

  return Result;
}

kbts__cmap_subtable_pointer kbts__SelectCmapSubtableFromBlob(kbts_blob_header *Header, kbts_blob_table *CmapTable, kbts__cmap_14 **Cmap14, kbts_u16 *ResultFormat)
{
  kbts__cmap_subtable_pointer Result = KBTS__ZERO;

  if(CmapTable->Length >= sizeof(kbts__cmap))
  {
    char *TableEnd = KBTS__POINTER_OFFSET(char, Header, CmapTable->OffsetFromStartOfFile + CmapTable->Length);
    kbts__cmap *Cmap = KBTS__POINTER_OFFSET(kbts__cmap, Header, CmapTable->OffsetFromStartOfFile);

    Result = kbts__SelectCmapSubtable(Cmap, 0, TableEnd, Cmap14, ResultFormat);
  }

  return Result;
}

kbts_load_font_error kbts_LoadFont(kbts_font *Font, kbts_load_font_state *State, void *FontData, int FontDataSize, int FontIndex, int *ScratchSize_, int *OutputSize_)
{
  kbts_load_font_error Result = 0;

  if(FontDataSize >= 4)
  {
    char *FileEnd = (char *)FontData + FontDataSize;
    kbts_u32 Magic = kbts__ReadU32Unaligned((kbts_u32 *)FontData);
    kbts_un DirectoryOffset = 0;

    if(Magic == KBTS_FOURCC('t', 't', 'c', 'f'))
    {
      Magic = 0;

      if(FontDataSize >= (int)sizeof(kbts__ttc_header))
      {
        kbts__ttc_header *Header = (kbts__ttc_header *)FontData;
        kbts_un FontCount = kbts__ByteSwap32(kbts__ReadU32Unaligned(&Header->FontCount));

        if(((kbts_u32)FontIndex < FontCount) &&
           ((kbts_un)FontDataSize >= (sizeof(kbts__ttc_header) + sizeof(kbts_u32) * FontCount)))
        {
          kbts_u32 *TableDirectoryOffsets = KBTS__POINTER_AFTER(kbts_u32, Header);
          DirectoryOffset = kbts__ByteSwap32(kbts__ReadU32Unaligned(&TableDirectoryOffsets[FontIndex]));

          Magic = KBTS__U32BE(0x10000);
        }
      }
    }

    if((Magic == KBTS_FOURCC('O', 'T', 'T', 'O')) ||
       (Magic == KBTS__U32BE(0x10000)))
    {
      Result = KBTS_LOAD_FONT_ERROR_NEED_TO_CREATE_BLOB;

      State->FontData = FontData;
      State->FontDataSize = (kbts_u32)FontDataSize;

      kbts__table_directory *Directory = KBTS__POINTER_OFFSET(kbts__table_directory, FontData, DirectoryOffset);
      if((char *)(Directory + 1) > FileEnd)
      {
        goto InvalidFont;
      }

      kbts_un DirectoryTableCount = kbts__ReadU16Be(&Directory->TableCount);

      kbts__table_record *Tables = KBTS__POINTER_AFTER(kbts__table_record, Directory);

      kbts_un DirectoryTableCapacity = (kbts_un)(FileEnd - (char *)Tables) / sizeof(kbts__table_record);
      if(DirectoryTableCount <= DirectoryTableCapacity)
      {
        for(kbts_un TableIndex = 0; TableIndex < DirectoryTableCount; ++TableIndex)
        {
          kbts__table_record *Table = &Tables[TableIndex];
          kbts_u32 TableOffset = kbts__ByteSwap32(kbts__ReadU32Unaligned(&Table->Offset));
          kbts_u32 TableLength = kbts__ByteSwap32(kbts__ReadU32Unaligned(&Table->Length));

          void *TableBase = KBTS__POINTER_OFFSET(void, FontData, TableOffset);
          char *TableEnd = (char *)TableBase + TableLength;
          if(((char *)TableBase >= (char *)(Tables + DirectoryTableCount)) && (TableEnd <= FileEnd))
          {
            kbts_blob_table_id TableId = 0;

            switch(kbts__ReadU32Unaligned(&Table->Tag))
            {
            case KBTS_FOURCC('h', 'e', 'a', 'd'): TableId = KBTS_BLOB_TABLE_ID_HEAD; break;
            case KBTS_FOURCC('c', 'm', 'a', 'p'): TableId = KBTS_BLOB_TABLE_ID_CMAP; break;
            case KBTS_FOURCC('G', 'D', 'E', 'F'): TableId = KBTS_BLOB_TABLE_ID_GDEF; break;
            case KBTS_FOURCC('G', 'S', 'U', 'B'): TableId = KBTS_BLOB_TABLE_ID_GSUB; break;
            case KBTS_FOURCC('G', 'P', 'O', 'S'): TableId = KBTS_BLOB_TABLE_ID_GPOS; break;
            case KBTS_FOURCC('h', 'h', 'e', 'a'): TableId = KBTS_BLOB_TABLE_ID_HHEA; break;
            case KBTS_FOURCC('v', 'h', 'e', 'a'): TableId = KBTS_BLOB_TABLE_ID_VHEA; break;
            case KBTS_FOURCC('h', 'm', 't', 'x'): TableId = KBTS_BLOB_TABLE_ID_HMTX; break;
            case KBTS_FOURCC('v', 'm', 't', 'x'): TableId = KBTS_BLOB_TABLE_ID_VMTX; break;
            case KBTS_FOURCC('m', 'a', 'x', 'p'): TableId = KBTS_BLOB_TABLE_ID_MAXP; break;
            case KBTS_FOURCC('O', 'S', '/', '2'): TableId = KBTS_BLOB_TABLE_ID_OS2;  break;
            case KBTS_FOURCC('n', 'a', 'm', 'e'): TableId = KBTS_BLOB_TABLE_ID_NAME; break;
            case KBTS_FOURCC('f', 'v', 'a', 'r'): TableId = KBTS_BLOB_TABLE_ID_FVAR; break;
            case KBTS_FOURCC('a', 'v', 'a', 'r'): TableId = KBTS_BLOB_TABLE_ID_AVAR; break;
            case KBTS_FOURCC('M', 'V', 'A', 'R'): TableId = KBTS_BLOB_TABLE_ID_MVAR; break;
            case KBTS_FOURCC('H', 'V', 'A', 'R'): TableId = KBTS_BLOB_TABLE_ID_HVAR; break;
            case KBTS_FOURCC('V', 'V', 'A', 'R'): TableId = KBTS_BLOB_TABLE_ID_VVAR; break;
            }

            if(TableId)
            {
              kbts_blob_table *ReadTable = &State->Tables[TableId];
              ReadTable->OffsetFromStartOfFile = TableOffset;
              ReadTable->Length = TableLength;
            }
          }
        }
      }

      {
        kbts_un TotalLookupCount = 0;
        kbts_un TotalSubtableCount = 0;

        kbts_blob_table_id GsubGposTableIds[] = {KBTS_BLOB_TABLE_ID_GSUB, KBTS_BLOB_TABLE_ID_GPOS};
        kbts_blob_table *GsubGposTables[] = {&State->Tables[KBTS_BLOB_TABLE_ID_GSUB], &State->Tables[KBTS_BLOB_TABLE_ID_GPOS]};
        KBTS__FOR(GsubGposTableIndex, 0, KBTS__ARRAY_LENGTH(GsubGposTables))
        {
          kbts_blob_table *Table = GsubGposTables[GsubGposTableIndex];

          if(Table->Length)
          {
            kbts__gsub_gpos *GsubGpos = KBTS__POINTER_OFFSET(kbts__gsub_gpos, FontData, Table->OffsetFromStartOfFile);
            char *TableEnd = (char *)GsubGpos + Table->Length;

            if(Table->Length >= 10)
            {
              if((kbts__ReadU16Be(&GsubGpos->Major) == 1) &&
                 (kbts__ReadU16Be(&GsubGpos->Minor) == 1) &&
                 (Table->Length < 14))
              {
                goto InvalidFont;
              }

              kbts_u16 ScriptListOffset = kbts__ReadU16Be(&GsubGpos->ScriptListOffset);
              kbts_u16 FeatureListOffset = kbts__ReadU16Be(&GsubGpos->FeatureListOffset);
              kbts_u16 LookupListOffset = kbts__ReadU16Be(&GsubGpos->LookupListOffset);

              if(!ScriptListOffset ||
                 !FeatureListOffset ||
                 !LookupListOffset)
              {
                // Apparently, this is a valid way of specifying an empty table.
                kbts_blob_table_id TableId = GsubGposTableIds[GsubGposTableIndex];

                KBTS__ZERO_TYPE(&State->Tables[TableId]);
              }
              else if(((ScriptListOffset + sizeof(kbts__script_list)) > Table->Length) ||
                      ((FeatureListOffset + sizeof(kbts__feature_list)) > Table->Length) ||
                      ((LookupListOffset + sizeof(kbts__lookup_list)) > Table->Length))
              {
                goto InvalidFont;
              }
              else
              {
                kbts__lookup_list *LookupList = KBTS__POINTER_OFFSET(kbts__lookup_list, GsubGpos, kbts__ReadU16Be(&GsubGpos->LookupListOffset));
                kbts_u16 *LookupOffsets = KBTS__POINTER_AFTER(kbts_u16, LookupList);
                kbts_un LookupCount = kbts__ReadU16Be(&LookupList->Count);

                if((char *)(LookupOffsets + LookupCount) <= TableEnd)
                {
                  KBTS__FOR(LookupIndex, 0, LookupCount)
                  {
                    kbts_un LookupOffset = kbts__ReadU16Be(&LookupOffsets[LookupIndex]);
                    kbts__lookup *Lookup = KBTS__POINTER_OFFSET(kbts__lookup, LookupList, LookupOffset);

                    if((char *)(Lookup + 1) <= TableEnd)
                    {
                      TotalSubtableCount += kbts__ReadU16Be(&Lookup->SubtableCount);
                    }
                    else
                    {
                      return KBTS_LOAD_FONT_ERROR_INVALID_FONT;
                    }
                  }

                  TotalLookupCount += LookupCount;
                }
                else
                {
                  goto InvalidFont;
                }
              }
            }
          }
        }

        State->LookupCount = (kbts_u32)TotalLookupCount;
        State->LookupSubtableCount = (kbts_u32)TotalSubtableCount;
      }

      {
        kbts_un GlyphCount = 0;

        kbts_blob_table *MaxpTable = &State->Tables[KBTS_BLOB_TABLE_ID_MAXP];
        if(MaxpTable->Length)
        {
          kbts__maxp *Maxp = KBTS__POINTER_OFFSET(kbts__maxp, FontData, MaxpTable->OffsetFromStartOfFile);

          if((char *)(Maxp + 1) > FileEnd)
          {
            goto InvalidFont;
          }

          GlyphCount = kbts__ReadU16Be(&Maxp->GlyphCount);
        }

        State->GlyphCount = (kbts_u32)GlyphCount;
      }

      kbts_un GlyphLookupMatrixSizeInWords = 0;
      if(State->LookupCount &&
         State->GlyphCount)
      {
        kbts__matrix_index LastIndex = kbts__GlyphLookupMatrixIndex(State->LookupCount - 1, State->GlyphCount - 1, State->GlyphCount);
        GlyphLookupMatrixSizeInWords = LastIndex.WordIndex + 1;
      }

      kbts_un GlyphLookupSubtableMatrixSizeInWords = 0;
      if(State->LookupSubtableCount &&
         State->GlyphCount)
      {
        kbts__matrix_index LastIndex = kbts__GlyphLookupSubtableMatrixIndex(State->LookupSubtableCount - 1, State->LookupSubtableCount, State->GlyphCount - 1, State->GlyphCount);
        GlyphLookupSubtableMatrixSizeInWords = LastIndex.WordIndex + 1;
      }

      kbts__pointer_bump_allocator Bump = kbts__PointerBumpAllocator(0);

      kbts__PointerPushType(&Bump, kbts_blob_header);

      KBTS__FOR(TableId, 0, KBTS_BLOB_TABLE_ID_COUNT)
      {
        kbts__PointerPush(&Bump, State->Tables[TableId].Length, 4);
      }

      kbts__PointerPushArray(&Bump, kbts_u32, GlyphLookupMatrixSizeInWords);
      kbts__PointerPushArray(&Bump, kbts_u32, GlyphLookupSubtableMatrixSizeInWords);
      kbts__PointerPushArray(&Bump, kbts_u32, State->LookupCount);

      // Add the align just to make sure we can accept any pointer.
      kbts_un OutputSize = Bump.At + std::alignment_of<kbts_blob_header>::value;

      kbts_un BlobSizeExcludingHeader = OutputSize - sizeof(kbts_blob_header);
      kbts_un ScratchSize = (kbts_un)KBTS__IDIV_ROUND_UP(BlobSizeExcludingHeader, 32) * sizeof(kbts_u32);

      if((ScratchSize > 0x7FFFFFFF) ||
         (OutputSize > 0x7FFFFFFF))
      {
        goto InvalidFont;
      }

      *ScratchSize_ = (int)ScratchSize;
      *OutputSize_ = (int)OutputSize;

      State->ScratchSize = (kbts_u32)ScratchSize;
      State->GlyphLookupMatrixSizeInBytes = (kbts_u32)(GlyphLookupMatrixSizeInWords * sizeof(kbts_u32));
      State->GlyphLookupSubtableMatrixSizeInBytes = (kbts_u32)(GlyphLookupSubtableMatrixSizeInWords * sizeof(kbts_u32));
      State->TotalSize = (kbts_u32)OutputSize;
    }
    else if(Magic == KBTS_FOURCC('k', 'b', 't', 's'))
    {
      if((kbts_un)FontDataSize >= sizeof(kbts_blob_header))
      {
        kbts_blob_header *Header = (kbts_blob_header *)FontData;

        if(Header->Version != KBTS_BLOB_VERSION_CURRENT)
        {
          goto InvalidFont;
        }

        KBTS__FOR(BlobTableId, 0, KBTS_BLOB_TABLE_ID_COUNT)
        {
          kbts_blob_table *Table = &Header->Tables[BlobTableId];

          if((Table->OffsetFromStartOfFile + Table->Length) > (kbts_un)FontDataSize)
          {
            goto InvalidFont;
          }
        }

        Font->Blob = Header;

        kbts__cmap_subtable_pointer PreferredSubtable = KBTS__ZERO;
        {
          char *TableEnd;
          kbts__cmap *Cmap = kbts__BlobTableHeaderChecked(Header, KBTS_BLOB_TABLE_ID_CMAP, kbts__cmap, &TableEnd, &Result);
          if(Cmap)
          {
            PreferredSubtable = kbts__SelectCmapSubtable(Cmap, 0, TableEnd, &Font->Cmap14, 0);
          }
        }

        Font->Cmap = PreferredSubtable.Subtable;
      }
      else
      {
        goto InvalidFont;
      }
    }
    else
    {
      Result = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
    }
  }
  else
  {
    Result = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
  }

  if(0)
  {
    InvalidFont:;
    Result = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
  }

  Font->Error = Result;

  return Result;
}

int kbts_FontIsValid(kbts_font *Font)
{
  int Result = Font && !Font->Error && Font->Blob;
  return Result;
}

}}//qor::textshaping