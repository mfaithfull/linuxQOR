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

#include <cstring>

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

int TS_FontCount(void *Data, int Size)
{
  int Result = 0;

  if(Data && (Size >= 4))
  {
    uint32_t Magic = TSReadU32Unaligned((uint32_t *)Data);

    if(Magic == QOR_PP_TS_FOURCC('t', 't', 'c', 'f'))
    {
      TSttc_header *Header = (TSttc_header *)Data;

      if(TSReadU32Unaligned(&Header->Magic) == QOR_PP_TS_FOURCC('t', 't', 'c', 'f'))
      {
        Result = (int)TSByteSwap32(TSReadU32Unaligned(&Header->FontCount));
      }
    }
    else if((Magic == QOR_PP_TS_FOURCC('O', 'T', 'T', 'O')) ||
            (Magic == QOR_PP_TS__U32BE(0x10000)) ||
            (Magic == QOR_PP_TS_FOURCC('k', 'b', 't', 's')))
    {
      Result = 1;
    }
  }

  return Result;
}

TScmap_subtable_pointer TSSelectCmapSubtable(TScmap *Cmap, bool ByteSwap, char *TableEnd, TScmap_14 **Cmap14, uint16_t *ResultFormat)
{
  TScmap_subtable_pointer Result = QOR_PP_TS__ZERO;

  uint16_t PreferredFormat = 1;
  size_t Cmap_TableCount = TSReadU16Unaligned(&Cmap->TableCount);
  QOR_PP_TS__FOR(It, 0, Cmap_TableCount)
  {
    TScmap_subtable_pointer Subtable = TSGetCmapSubtable(Cmap, It);
    if((char *)(Subtable.Subtable + 1) <= TableEnd)
    {
      uint16_t Format = TSReadU16Unaligned(Subtable.Subtable);

      if(ByteSwap)
      {
        Format = TSByteSwap16(Format);
      }

      if(Format == 14)
      {
        if((char *)(Subtable.Subtable + sizeof(TScmap_14)) <= TableEnd)
        {
          if(Cmap14)
          {
            *Cmap14 = (TScmap_14 *)Subtable.Subtable;
          }
        }
      }
      else if(!Result.Subtable)
      {
        Result = Subtable;
      }
      else if(Format < QOR_PP_TS__ARRAY_LENGTH(TSCmapFormatPrecedence))
      {
        uint16_t Precedence = TSCmapFormatPrecedence[Format];
        uint16_t PreferredPrecedence = TSCmapFormatPrecedence[PreferredFormat];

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

TScmap_subtable_pointer TSSelectCmapSubtableFromBlob(TS_blob_header *Header, TS_blob_table *CmapTable, TScmap_14 **Cmap14, uint16_t *ResultFormat)
{
  TScmap_subtable_pointer Result = QOR_PP_TS__ZERO;

  if(CmapTable->Length >= sizeof(TScmap))
  {
    char *TableEnd = QOR_PP_TS__POINTER_OFFSET(char, Header, CmapTable->OffsetFromStartOfFile + CmapTable->Length);
    TScmap *Cmap = QOR_PP_TS__POINTER_OFFSET(TScmap, Header, CmapTable->OffsetFromStartOfFile);

    Result = TSSelectCmapSubtable(Cmap, 0, TableEnd, Cmap14, ResultFormat);
  }

  return Result;
}

TS_load_font_error TS_LoadFont(TS_font *Font, TS_load_font_state *State, void *FontData, int FontDataSize, int FontIndex, int *ScratchSize_, int *OutputSize_)
{
  TS_load_font_error Result = 0;

  if(FontDataSize >= 4)
  {
    char *FileEnd = (char *)FontData + FontDataSize;
    uint32_t Magic = TSReadU32Unaligned((uint32_t *)FontData);
    size_t DirectoryOffset = 0;

    if(Magic == QOR_PP_TS_FOURCC('t', 't', 'c', 'f'))
    {
      Magic = 0;

      if(FontDataSize >= (int)sizeof(TSttc_header))
      {
        TSttc_header *Header = (TSttc_header *)FontData;
        size_t FontCount = TSByteSwap32(TSReadU32Unaligned(&Header->FontCount));

        if(((uint32_t)FontIndex < FontCount) &&
           ((size_t)FontDataSize >= (sizeof(TSttc_header) + sizeof(uint32_t) * FontCount)))
        {
          uint32_t *TableDirectoryOffsets = QOR_PP_TS__POINTER_AFTER(uint32_t, Header);
          DirectoryOffset = TSByteSwap32(TSReadU32Unaligned(&TableDirectoryOffsets[FontIndex]));

          Magic = QOR_PP_TS__U32BE(0x10000);
        }
      }
    }

    if((Magic == QOR_PP_TS_FOURCC('O', 'T', 'T', 'O')) ||
       (Magic == QOR_PP_TS__U32BE(0x10000)))
    {
      Result = QOR_PP_TS_LOAD_FONT_ERROR_NEED_TO_CREATE_BLOB;

      State->FontData = FontData;
      State->FontDataSize = (uint32_t)FontDataSize;

      TStable_directory *Directory = QOR_PP_TS__POINTER_OFFSET(TStable_directory, FontData, DirectoryOffset);
      if((char *)(Directory + 1) > FileEnd)
      {
        goto InvalidFont;
      }

      size_t DirectoryTableCount = TSReadU16Be(&Directory->TableCount);

      TStable_record *Tables = QOR_PP_TS__POINTER_AFTER(TStable_record, Directory);

      size_t DirectoryTableCapacity = (size_t)(FileEnd - (char *)Tables) / sizeof(TStable_record);
      if(DirectoryTableCount <= DirectoryTableCapacity)
      {
        for(size_t TableIndex = 0; TableIndex < DirectoryTableCount; ++TableIndex)
        {
          TStable_record *Table = &Tables[TableIndex];
          uint32_t TableOffset = TSByteSwap32(TSReadU32Unaligned(&Table->Offset));
          uint32_t TableLength = TSByteSwap32(TSReadU32Unaligned(&Table->Length));

          void *TableBase = QOR_PP_TS__POINTER_OFFSET(void, FontData, TableOffset);
          char *TableEnd = (char *)TableBase + TableLength;
          if(((char *)TableBase >= (char *)(Tables + DirectoryTableCount)) && (TableEnd <= FileEnd))
          {
            TS_blob_table_id TableId = 0;

            switch(TSReadU32Unaligned(&Table->Tag))
            {
            case QOR_PP_TS_FOURCC('h', 'e', 'a', 'd'): TableId = QOR_PP_TS_BLOB_TABLE_ID_HEAD; break;
            case QOR_PP_TS_FOURCC('c', 'm', 'a', 'p'): TableId = QOR_PP_TS_BLOB_TABLE_ID_CMAP; break;
            case QOR_PP_TS_FOURCC('G', 'D', 'E', 'F'): TableId = QOR_PP_TS_BLOB_TABLE_ID_GDEF; break;
            case QOR_PP_TS_FOURCC('G', 'S', 'U', 'B'): TableId = QOR_PP_TS_BLOB_TABLE_ID_GSUB; break;
            case QOR_PP_TS_FOURCC('G', 'P', 'O', 'S'): TableId = QOR_PP_TS_BLOB_TABLE_ID_GPOS; break;
            case QOR_PP_TS_FOURCC('h', 'h', 'e', 'a'): TableId = QOR_PP_TS_BLOB_TABLE_ID_HHEA; break;
            case QOR_PP_TS_FOURCC('v', 'h', 'e', 'a'): TableId = QOR_PP_TS_BLOB_TABLE_ID_VHEA; break;
            case QOR_PP_TS_FOURCC('h', 'm', 't', 'x'): TableId = QOR_PP_TS_BLOB_TABLE_ID_HMTX; break;
            case QOR_PP_TS_FOURCC('v', 'm', 't', 'x'): TableId = QOR_PP_TS_BLOB_TABLE_ID_VMTX; break;
            case QOR_PP_TS_FOURCC('m', 'a', 'x', 'p'): TableId = QOR_PP_TS_BLOB_TABLE_ID_MAXP; break;
            case QOR_PP_TS_FOURCC('O', 'S', '/', '2'): TableId = QOR_PP_TS_BLOB_TABLE_ID_OS2;  break;
            case QOR_PP_TS_FOURCC('n', 'a', 'm', 'e'): TableId = QOR_PP_TS_BLOB_TABLE_ID_NAME; break;
            case QOR_PP_TS_FOURCC('f', 'v', 'a', 'r'): TableId = QOR_PP_TS_BLOB_TABLE_ID_FVAR; break;
            case QOR_PP_TS_FOURCC('a', 'v', 'a', 'r'): TableId = QOR_PP_TS_BLOB_TABLE_ID_AVAR; break;
            case QOR_PP_TS_FOURCC('M', 'V', 'A', 'R'): TableId = QOR_PP_TS_BLOB_TABLE_ID_MVAR; break;
            case QOR_PP_TS_FOURCC('H', 'V', 'A', 'R'): TableId = QOR_PP_TS_BLOB_TABLE_ID_HVAR; break;
            case QOR_PP_TS_FOURCC('V', 'V', 'A', 'R'): TableId = QOR_PP_TS_BLOB_TABLE_ID_VVAR; break;
            }

            if(TableId)
            {
              TS_blob_table *ReadTable = &State->Tables[TableId];
              ReadTable->OffsetFromStartOfFile = TableOffset;
              ReadTable->Length = TableLength;
            }
          }
        }
      }

      {
        size_t TotalLookupCount = 0;
        size_t TotalSubtableCount = 0;

        TS_blob_table_id GsubGposTableIds[] = {QOR_PP_TS_BLOB_TABLE_ID_GSUB, QOR_PP_TS_BLOB_TABLE_ID_GPOS};
        TS_blob_table *GsubGposTables[] = {&State->Tables[QOR_PP_TS_BLOB_TABLE_ID_GSUB], &State->Tables[QOR_PP_TS_BLOB_TABLE_ID_GPOS]};
        QOR_PP_TS__FOR(GsubGposTableIndex, 0, QOR_PP_TS__ARRAY_LENGTH(GsubGposTables))
        {
          TS_blob_table *Table = GsubGposTables[GsubGposTableIndex];

          if(Table->Length)
          {
            TSgsub_gpos *GsubGpos = QOR_PP_TS__POINTER_OFFSET(TSgsub_gpos, FontData, Table->OffsetFromStartOfFile);
            char *TableEnd = (char *)GsubGpos + Table->Length;

            if(Table->Length >= 10)
            {
              if((TSReadU16Be(&GsubGpos->Major) == 1) &&
                 (TSReadU16Be(&GsubGpos->Minor) == 1) &&
                 (Table->Length < 14))
              {
                goto InvalidFont;
              }

              uint16_t ScriptListOffset = TSReadU16Be(&GsubGpos->ScriptListOffset);
              uint16_t FeatureListOffset = TSReadU16Be(&GsubGpos->FeatureListOffset);
              uint16_t LookupListOffset = TSReadU16Be(&GsubGpos->LookupListOffset);

              if(!ScriptListOffset ||
                 !FeatureListOffset ||
                 !LookupListOffset)
              {
                // Apparently, this is a valid way of specifying an empty table.
                TS_blob_table_id TableId = GsubGposTableIds[GsubGposTableIndex];

                QOR_PP_TS__ZERO_TYPE(&State->Tables[TableId]);
              }
              else if(((ScriptListOffset + sizeof(TSscript_list)) > Table->Length) ||
                      ((FeatureListOffset + sizeof(TSfeature_list)) > Table->Length) ||
                      ((LookupListOffset + sizeof(TSlookup_list)) > Table->Length))
              {
                goto InvalidFont;
              }
              else
              {
                TSlookup_list *LookupList = QOR_PP_TS__POINTER_OFFSET(TSlookup_list, GsubGpos, TSReadU16Be(&GsubGpos->LookupListOffset));
                uint16_t *LookupOffsets = QOR_PP_TS__POINTER_AFTER(uint16_t, LookupList);
                size_t LookupCount = TSReadU16Be(&LookupList->Count);

                if((char *)(LookupOffsets + LookupCount) <= TableEnd)
                {
                  QOR_PP_TS__FOR(LookupIndex, 0, LookupCount)
                  {
                    size_t LookupOffset = TSReadU16Be(&LookupOffsets[LookupIndex]);
                    TSlookup *Lookup = QOR_PP_TS__POINTER_OFFSET(TSlookup, LookupList, LookupOffset);

                    if((char *)(Lookup + 1) <= TableEnd)
                    {
                      TotalSubtableCount += TSReadU16Be(&Lookup->SubtableCount);
                    }
                    else
                    {
                      return QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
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

        State->LookupCount = (uint32_t)TotalLookupCount;
        State->LookupSubtableCount = (uint32_t)TotalSubtableCount;
      }

      {
        size_t GlyphCount = 0;

        TS_blob_table *MaxpTable = &State->Tables[QOR_PP_TS_BLOB_TABLE_ID_MAXP];
        if(MaxpTable->Length)
        {
          TSmaxp *Maxp = QOR_PP_TS__POINTER_OFFSET(TSmaxp, FontData, MaxpTable->OffsetFromStartOfFile);

          if((char *)(Maxp + 1) > FileEnd)
          {
            goto InvalidFont;
          }

          GlyphCount = TSReadU16Be(&Maxp->GlyphCount);
        }

        State->GlyphCount = (uint32_t)GlyphCount;
      }

      size_t GlyphLookupMatrixSizeInWords = 0;
      if(State->LookupCount &&
         State->GlyphCount)
      {
        TSmatrix_index LastIndex = TSGlyphLookupMatrixIndex(State->LookupCount - 1, State->GlyphCount - 1, State->GlyphCount);
        GlyphLookupMatrixSizeInWords = LastIndex.WordIndex + 1;
      }

      size_t GlyphLookupSubtableMatrixSizeInWords = 0;
      if(State->LookupSubtableCount &&
         State->GlyphCount)
      {
        TSmatrix_index LastIndex = TSGlyphLookupSubtableMatrixIndex(State->LookupSubtableCount - 1, State->LookupSubtableCount, State->GlyphCount - 1, State->GlyphCount);
        GlyphLookupSubtableMatrixSizeInWords = LastIndex.WordIndex + 1;
      }

      TSpointer_bump_allocator Bump = TSPointerBumpAllocator(0);

      TSPointerPushType(&Bump, TS_blob_header);

      QOR_PP_TS__FOR(TableId, 0, QOR_PP_TS_BLOB_TABLE_ID_COUNT)
      {
        TSPointerPush(&Bump, State->Tables[TableId].Length, 4);
      }

      TSPointerPushArray(&Bump, uint32_t, GlyphLookupMatrixSizeInWords);
      TSPointerPushArray(&Bump, uint32_t, GlyphLookupSubtableMatrixSizeInWords);
      TSPointerPushArray(&Bump, uint32_t, State->LookupCount);

      // Add the align just to make sure we can accept any pointer.
      size_t OutputSize = Bump.At + std::alignment_of<TS_blob_header>::value;

      size_t BlobSizeExcludingHeader = OutputSize - sizeof(TS_blob_header);
      size_t ScratchSize = (size_t)QOR_PP_TS__IDIV_ROUND_UP(BlobSizeExcludingHeader, 32) * sizeof(uint32_t);

      if((ScratchSize > 0x7FFFFFFF) ||
         (OutputSize > 0x7FFFFFFF))
      {
        goto InvalidFont;
      }

      *ScratchSize_ = (int)ScratchSize;
      *OutputSize_ = (int)OutputSize;

      State->ScratchSize = (uint32_t)ScratchSize;
      State->GlyphLookupMatrixSizeInBytes = (uint32_t)(GlyphLookupMatrixSizeInWords * sizeof(uint32_t));
      State->GlyphLookupSubtableMatrixSizeInBytes = (uint32_t)(GlyphLookupSubtableMatrixSizeInWords * sizeof(uint32_t));
      State->TotalSize = (uint32_t)OutputSize;
    }
    else if(Magic == QOR_PP_TS_FOURCC('k', 'b', 't', 's'))
    {
      if((size_t)FontDataSize >= sizeof(TS_blob_header))
      {
        TS_blob_header *Header = (TS_blob_header *)FontData;

        if(Header->Version != QOR_PP_TS_BLOB_VERSION_CURRENT)
        {
          goto InvalidFont;
        }

        QOR_PP_TS__FOR(BlobTableId, 0, QOR_PP_TS_BLOB_TABLE_ID_COUNT)
        {
          TS_blob_table *Table = &Header->Tables[BlobTableId];

          if((Table->OffsetFromStartOfFile + Table->Length) > (size_t)FontDataSize)
          {
            goto InvalidFont;
          }
        }

        Font->Blob = Header;

        TScmap_subtable_pointer PreferredSubtable = QOR_PP_TS__ZERO;
        {
          char *TableEnd;
          TScmap *Cmap = TSBlobTableHeaderChecked(Header, QOR_PP_TS_BLOB_TABLE_ID_CMAP, TScmap, &TableEnd, &Result);
          if(Cmap)
          {
            PreferredSubtable = TSSelectCmapSubtable(Cmap, 0, TableEnd, &Font->Cmap14, 0);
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
      Result = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
    }
  }
  else
  {
    Result = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
  }

  if(0)
  {
    InvalidFont:;
    Result = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
  }

  Font->Error = Result;

  return Result;
}

int TS_FontIsValid(TS_font *Font)
{
  int Result = Font && !Font->Error && Font->Blob;
  return Result;
}

}}//qor::textshaping