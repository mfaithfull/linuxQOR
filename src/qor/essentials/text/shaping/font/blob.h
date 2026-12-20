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

void *TSBlobTableData(TS_blob_header *Header, TS_blob_table_id TableId);
#define TSBlobTableDataType(Header, TableId, Type) (Type *)TSBlobTableData((Header), (TableId))

void *TSBlobTableHeaderCheckedManualSize(TS_blob_header *Header, TS_blob_table_id TableId, size_t HeaderSize, char **TableEnd, TS_load_font_error *Error);
#define TSBlobTableHeaderChecked(Header, TableId, HeaderType, TableEnd, Error) (HeaderType *)TSBlobTableHeaderCheckedManualSize((Header), (TableId), sizeof(HeaderType), (TableEnd), (Error))

TS_glyph_classes TSGlyphClasses(TS_font *Font, uint32_t Id);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_BLOB
