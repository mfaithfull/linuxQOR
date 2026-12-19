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

#ifndef QOR_PP_H_TEXT_SHAPING_FONT_BLOB
#define QOR_PP_H_TEXT_SHAPING_FONT_BLOB

namespace qor{ namespace textshaping{

static void *kbts__BlobTableData(kbts_blob_header *Header, kbts_blob_table_id TableId)
{
  void *Result = 0;
  kbts_blob_table *Table = &Header->Tables[TableId];

  if(Table->Length)
  {
    Result = KBTS__POINTER_OFFSET(void, Header, Table->OffsetFromStartOfFile);
  }

  return Result;
}
#define kbts__BlobTableDataType(Header, TableId, Type) (Type *)kbts__BlobTableData((Header), (TableId))

static void *kbts__BlobTableHeaderCheckedManualSize(kbts_blob_header *Header, kbts_blob_table_id TableId, kbts_un HeaderSize, char **TableEnd, kbts_load_font_error *Error)
{
  void *Result = 0;
  kbts_blob_table *Table = &Header->Tables[TableId];
  kbts_un TableLength = Table->Length;

  if(TableLength)
  {
    if(TableLength >= HeaderSize)
    {
      Result = KBTS__POINTER_OFFSET(void, Header, Table->OffsetFromStartOfFile);
      *TableEnd = KBTS__POINTER_OFFSET(char, Result, TableLength);
    }
    else if(Error)
    {
      *Error = KBTS_LOAD_FONT_ERROR_INVALID_FONT;
    }
  }

  return Result;
}
#define kbts__BlobTableHeaderChecked(Header, TableId, HeaderType, TableEnd, Error) (HeaderType *)kbts__BlobTableHeaderCheckedManualSize((Header), (TableId), sizeof(HeaderType), (TableEnd), (Error))

static kbts_glyph_classes kbts__GlyphClasses(kbts_font *Font, kbts_u32 Id)
{
  kbts_glyph_classes Result = KBTS__ZERO;

  // Look up all glyph classes.
  kbts__gdef *Gdef = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_GDEF, kbts__gdef);
  if(Gdef)
  {
    kbts_un Gdef_ClassDefinitionOffset = kbts__ReadU16Unaligned(&Gdef->ClassDefinitionOffset);
    kbts_un Gdef_MarkAttachmentClassDefinitionOffset = kbts__ReadU16Unaligned(&Gdef->MarkAttachmentClassDefinitionOffset);

    if(Gdef_ClassDefinitionOffset)
    {
      kbts_u16 *ClassDefBase = KBTS__POINTER_OFFSET(kbts_u16, Gdef, Gdef_ClassDefinitionOffset);
      Result.Class = kbts__GlyphClassFromTable(ClassDefBase, Id).Class;

      if(Result.Class > KBTS__GLYPH_CLASS_COMPONENT)
      {
        Result.Class = 0;
      }
    }

    if(Gdef_MarkAttachmentClassDefinitionOffset &&
       (Result.Class == KBTS__GLYPH_CLASS_MARK))
    {
      kbts_u16 *MarkAttachmentClassDefBase = KBTS__POINTER_OFFSET(kbts_u16, Gdef, Gdef_MarkAttachmentClassDefinitionOffset);
      Result.MarkAttachmentClass = kbts__GlyphClassFromTable(MarkAttachmentClassDefBase, Id).Class;
    }
  }

  return Result;
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_BLOB
