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

int kbts_LookupFontString(kbts_font *Font, kbts_font_info_string_id StringId, kbts_windows_language_id LanguageId, char *String, int StringCapacity)
{
  int Result = 0;

  if(Font && Font->Blob)
  {
    kbts_un StringCapacityU = (kbts_un)StringCapacity;
    kbts__name *Name = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_NAME, kbts__name);

    if(Name)
    {
      kbts_u16 OpenTypeStringId = (kbts_u16)StringId;

      if(StringId < KBTS_FONT_INFO_STRING_ID_COUNT1)
      {
        static const kbts_u16 KbtsStringIdToOpenType[KBTS_FONT_INFO_STRING_ID_COUNT1] = {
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
        kbts__name_record *Records = KBTS__POINTER_AFTER(kbts__name_record, Name);
        char *StringBase = KBTS__POINTER_OFFSET(char, Name, kbts__ReadU16Unaligned(&Name->StringStorageOffset));

        // @Speed: Binary search?
        // From the Microsoft docs:
        //   As with encoding records in the 'cmap' table, name records must be sorted first by platform ID,
        //   then by platform-specific encoding ID, then by language ID, and then by name ID.
        kbts_un Name_Count = kbts__ReadU16Unaligned(&Name->Count);
        KBTS__FOR(RecordIndex, 0, Name_Count)
        {
          kbts__name_record *Record = &Records[RecordIndex];
          kbts_u16 Record_EncodingId = kbts__ReadU16Unaligned(&Record->EncodingId);

          if((kbts__ReadU16Unaligned(&Record->PlatformId) == 3) && // Windows platform
             ((Record_EncodingId < 3) || (Record_EncodingId > 5)) && // We don't support code pages for now.
             (kbts__ReadU16Unaligned(&Record->LanguageId) == LanguageId) &&
             (kbts__ReadU16Unaligned(&Record->NameId) == OpenTypeStringId))
          {
            kbts_u16 *Utf16 = KBTS__POINTER_OFFSET(kbts_u16, StringBase, kbts__ReadU16Unaligned(&Record->StringOffset));
            kbts_un Utf16Length = kbts__ReadU16Unaligned(&Record->Length) / 2;

            kbts_un WriteCursor = 0;
            kbts_un At = 0;
            while(At < Utf16Length)
            {
              kbts_decode Decode = kbts_DecodeUtf16(Utf16 + At, Utf16Length - At, KBTS_DECODE_UTF16_FLAG_BIG_ENDIAN);

              if(Decode.Valid)
              {
                kbts_encode_utf8 Encode = kbts_EncodeUtf8(Decode.Codepoint);
                kbts_un EncodeLengthU = (kbts_un)Encode.EncodedLength;

                if((WriteCursor + EncodeLengthU) <= StringCapacityU)
                {
                  KBTS__FOR(ByteIndex, 0, EncodeLengthU)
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