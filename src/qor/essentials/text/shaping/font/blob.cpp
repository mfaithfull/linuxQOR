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

// doc: docs/src/qor/essentials/text/shaping/font/blob.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../font/ttf_classdef.h"
#include "../font/blob.h"

namespace qor{ namespace textshaping{

void *TSBlobTableData(TS_blob_header *Header, TS_blob_table_id TableId)
{
  void *Result = 0;
  TS_blob_table *Table = &Header->Tables[TableId];

  if(Table->Length)
  {
    Result = QOR_PP_TS__POINTER_OFFSET(void, Header, Table->OffsetFromStartOfFile);
  }

  return Result;
}

void *TSBlobTableHeaderCheckedManualSize(TS_blob_header *Header, TS_blob_table_id TableId, size_t HeaderSize, char **TableEnd, TS_load_font_error *Error)
{
  void *Result = 0;
  TS_blob_table *Table = &Header->Tables[TableId];
  size_t TableLength = Table->Length;

  if(TableLength)
  {
    if(TableLength >= HeaderSize)
    {
      Result = QOR_PP_TS__POINTER_OFFSET(void, Header, Table->OffsetFromStartOfFile);
      *TableEnd = QOR_PP_TS__POINTER_OFFSET(char, Result, TableLength);
    }
    else if(Error)
    {
      *Error = QOR_PP_TS_LOAD_FONT_ERROR_INVALID_FONT;
    }
  }

  return Result;
}

TS_glyph_classes TSGlyphClasses(TS_font *Font, uint32_t Id)
{
  TS_glyph_classes Result = QOR_PP_TS__ZERO;

  // Look up all glyph classes.
  TSgdef *Gdef = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_GDEF, TSgdef);
  if(Gdef)
  {
    size_t Gdef_ClassDefinitionOffset = TSReadU16Unaligned(&Gdef->ClassDefinitionOffset);
    size_t Gdef_MarkAttachmentClassDefinitionOffset = TSReadU16Unaligned(&Gdef->MarkAttachmentClassDefinitionOffset);

    if(Gdef_ClassDefinitionOffset)
    {
      uint16_t *ClassDefBase = QOR_PP_TS__POINTER_OFFSET(uint16_t, Gdef, Gdef_ClassDefinitionOffset);
      Result.Class = TSGlyphClassFromTable(ClassDefBase, Id).Class;

      if(Result.Class > QOR_PP_TS__GLYPH_CLASS_COMPONENT)
      {
        Result.Class = 0;
      }
    }

    if(Gdef_MarkAttachmentClassDefinitionOffset &&
       (Result.Class == QOR_PP_TS__GLYPH_CLASS_MARK))
    {
      uint16_t *MarkAttachmentClassDefBase = QOR_PP_TS__POINTER_OFFSET(uint16_t, Gdef, Gdef_MarkAttachmentClassDefinitionOffset);
      Result.MarkAttachmentClass = TSGlyphClassFromTable(MarkAttachmentClassDefBase, Id).Class;
    }
  }

  return Result;
}

}}//qor::textshaping