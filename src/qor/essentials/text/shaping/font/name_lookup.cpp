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

// doc: docs/src/qor/essentials/text/shaping/font/name_lookup.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/blob.h"
#include "../font/name_lookup.h"

namespace qor{ namespace textshaping{

int TS_LookupFontString(TS_font *Font, TS_font_info_string_id StringId, TS_windows_language_id LanguageId, char *String, int StringCapacity)
{
  int Result = 0;

  if(Font && Font->Blob)
  {
    size_t StringCapacityU = (size_t)StringCapacity;
    TSname *Name = TSBlobTableDataType(Font->Blob, QOR_PP_TS_BLOB_TABLE_ID_NAME, TSname);

    if(Name)
    {
      uint16_t OpenTypeStringId = (uint16_t)StringId;

      if(StringId < QOR_PP_TS_FONT_INFO_STRING_ID_COUNT1)
      {
        static const uint16_t KbtsStringIdToOpenType[QOR_PP_TS_FONT_INFO_STRING_ID_COUNT1] = {
          /* NONE */ 0xFFFFu,
          /* COPYRIGHT */ 0,
          /* FAMILY */ 1,
          /* SUBFAMILY */ 2,
          /* UID */ 3,
          /* FULL_NAME */ 4,
          /* VERSION */ 5,
          /* POSTSCRIPT_NAME */ 6,
          /* TRADEMARK */ 7,
          /* MANUFACTURER */ 8,
          /* DESIGNER */ 9,
          /* TYPOGRAPHIC_FAMILY */ 16,
          /* TYPOGRAPHIC_SUBFAMILY */ 17,
          /* DESCRIPTION */ 10,
          /* VENDOR_URL */ 11,
          /* DESIGNER_URL */ 12,
          /* LICENSE */ 13,
          /* LICENSE_URL */ 14,
          /* COMPATIBLE_FULL_NAME */ 18,
          /* SAMPLE_TEXT */ 19,
          /* POSTSCRIPT_CID_FINDFONT_NAME */ 20,
          /* WWS_FAMILY_NAME */ 21,
          /* WWS_SUBFAMILY_NAME */ 22,
          /* LIGHT_BACKGROUND_PALETTE */ 23,
          /* DARK_BACKGROUND_PALETTE */ 24,
          /* VARIATIONS_POSTSCRIPT_NAME_PREFIX */ 25,
          /* RESERVED */ 15,
        };

        OpenTypeStringId = KbtsStringIdToOpenType[StringId];
      }

      if(OpenTypeStringId != 0xFFFF)
      {
        TSname_record *Records = QOR_PP_TS__POINTER_AFTER(TSname_record, Name);
        char *StringBase = QOR_PP_TS__POINTER_OFFSET(char, Name, TSReadU16Unaligned(&Name->StringStorageOffset));

        // @Speed: Binary search?
        // From the Microsoft docs:
        //   As with encoding records in the 'cmap' table, name records must be sorted first by platform ID,
        //   then by platform-specific encoding ID, then by language ID, and then by name ID.
        size_t Name_Count = TSReadU16Unaligned(&Name->Count);
        QOR_PP_TS__FOR(RecordIndex, 0, Name_Count)
        {
          TSname_record *Record = &Records[RecordIndex];
          uint16_t Record_EncodingId = TSReadU16Unaligned(&Record->EncodingId);

          if((TSReadU16Unaligned(&Record->PlatformId) == 3) && // Windows platform
             ((Record_EncodingId < 3) || (Record_EncodingId > 5)) && // We don't support code pages for now.
             (TSReadU16Unaligned(&Record->LanguageId) == LanguageId) &&
             (TSReadU16Unaligned(&Record->NameId) == OpenTypeStringId))
          {
            uint16_t *Utf16 = QOR_PP_TS__POINTER_OFFSET(uint16_t, StringBase, TSReadU16Unaligned(&Record->StringOffset));
            size_t Utf16Length = TSReadU16Unaligned(&Record->Length) / 2;

            size_t WriteCursor = 0;
            size_t At = 0;
            while(At < Utf16Length)
            {
              TS_decode Decode = TS_DecodeUtf16(Utf16 + At, Utf16Length - At, QOR_PP_TS_DECODE_UTF16_FLAG_BIG_ENDIAN);

              if(Decode.Valid)
              {
                TS_encode_utf8 Encode = TS_EncodeUtf8(Decode.Codepoint);
                size_t EncodeLengthU = (size_t)Encode.EncodedLength;

                if((WriteCursor + EncodeLengthU) <= StringCapacityU)
                {
                  QOR_PP_TS__FOR(ByteIndex, 0, EncodeLengthU)
                  {
                    String[WriteCursor + ByteIndex] = Encode.Encoded[ByteIndex];
                  }
                }

                WriteCursor += EncodeLengthU;
              }

              At += Decode.SourceCharactersConsumed;
            }

            Result = (int)WriteCursor;

            break;
          }
        }
      }
    }
  }

  return Result;
}

}}//qor::textshaping