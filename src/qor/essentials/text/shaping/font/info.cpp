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

// doc: docs/src/qor/essentials/text/shaping/font/info.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/blob.h"
#include "../font/info.h"

namespace qor{ namespace textshaping{

void kbts_GetFontInfo2(kbts_font *Font, kbts_font_info2 *Info)
{
  if(Info && Info->Size)
  {
    kbts_un InfoSize = Info->Size;
    std::memset(Info, 0, InfoSize);
    Info->Size = (kbts_u32)InfoSize;

    kbts_blob_header *Blob = Font->Blob;

    if(Font && kbts_FontIsValid(Font) && Blob)
    {
      kbts__name *Name = kbts__BlobTableDataType(Blob, KBTS_BLOB_TABLE_ID_NAME, kbts__name);
      kbts__os2 *Os2 = kbts__BlobTableDataType(Blob, KBTS_BLOB_TABLE_ID_OS2, kbts__os2);
      // @Incomplete: Support vhea, too.
      kbts__hea *Hhea = kbts__BlobTableDataType(Blob, KBTS_BLOB_TABLE_ID_HHEA, kbts__hea);
      kbts__head *Head = kbts__BlobTableDataType(Blob, KBTS_BLOB_TABLE_ID_HEAD, kbts__head);

      switch(InfoSize)
      {
      case sizeof(kbts_font_info2_2):
      {
        kbts_font_info2_2 *Info2_2 = (kbts_font_info2_2 *)Info;

        if(Os2)
        {
          Info2_2->CapitalHeight = kbts__ReadS16Unaligned(&Os2->CapHeight);
        }
      }
      [[fallthrough]];

      case sizeof(kbts_font_info2_1):
      {
        kbts_font_info2_1 *Info2_1 = (kbts_font_info2_1 *)Info;

        if(Os2)
        {
          Info2_1->Ascent = kbts__ReadS16Unaligned(&Os2->TypoAscender);
          Info2_1->Descent = kbts__ReadS16Unaligned(&Os2->TypoDescender);
          Info2_1->LineGap = kbts__ReadS16Unaligned(&Os2->TypoLineGap);
        }
        else if(Hhea)
        {
          Info2_1->Ascent = kbts__ReadS16Unaligned(&Hhea->Ascent);
          Info2_1->Descent = kbts__ReadS16Unaligned(&Hhea->Descent);
          Info2_1->LineGap = kbts__ReadS16Unaligned(&Hhea->LineGap);
        }

        if(Head)
        {
          Info2_1->UnitsPerEm = kbts__ReadU16Unaligned(&Head->UnitsPerEm);

          Info2_1->XMin = kbts__ReadS16Unaligned(&Head->XMin);
          Info2_1->YMin = kbts__ReadS16Unaligned(&Head->YMin);
          Info2_1->XMax = kbts__ReadS16Unaligned(&Head->XMax);
          Info2_1->YMax = kbts__ReadS16Unaligned(&Head->YMax);
        }
      }
      [[fallthrough]];

      case sizeof(kbts_font_info2):
      {
        if(Name)
        {
          kbts__name_record *Records = KBTS__POINTER_AFTER(kbts__name_record, Name);
          char *StringBase = KBTS__POINTER_OFFSET(char, Name, kbts__ReadU16Unaligned(&Name->StringStorageOffset));
          kbts_un Name_Count = kbts__ReadU16Unaligned(&Name->Count);

          KBTS__FOR(RecordIndex, 0, Name_Count)
          {
            kbts__name_record *Record = &Records[RecordIndex];

            if(!kbts__ReadU16Unaligned(&Record->LanguageId))
            {
              kbts_font_info_string_id Id = KBTS_FONT_INFO_STRING_ID_NONE;

              switch(kbts__ReadU16Unaligned(&Record->NameId))
              {
              case 0: Id = KBTS_FONT_INFO_STRING_ID_COPYRIGHT; break;
              case 1: Id = KBTS_FONT_INFO_STRING_ID_FAMILY; break;
              case 2: Id = KBTS_FONT_INFO_STRING_ID_SUBFAMILY; break;
              case 3: Id = KBTS_FONT_INFO_STRING_ID_UID; break;
              case 4: Id = KBTS_FONT_INFO_STRING_ID_FULL_NAME; break;
              case 5: Id = KBTS_FONT_INFO_STRING_ID_VERSION; break;
              case 6: Id = KBTS_FONT_INFO_STRING_ID_POSTSCRIPT_NAME; break;
              case 7: Id = KBTS_FONT_INFO_STRING_ID_TRADEMARK; break;
              case 8: Id = KBTS_FONT_INFO_STRING_ID_MANUFACTURER; break;
              case 9: Id = KBTS_FONT_INFO_STRING_ID_DESIGNER; break;
              case 10: Id = KBTS_FONT_INFO_STRING_ID_TYPOGRAPHIC_FAMILY; break;
              case 11: Id = KBTS_FONT_INFO_STRING_ID_TYPOGRAPHIC_SUBFAMILY; break;
              }

              if(Id)
              {
                Info->Strings[Id] = KBTS__POINTER_OFFSET(char, StringBase, kbts__ReadU16Unaligned(&Record->StringOffset));
                Info->StringLengths[Id] = kbts__ReadU16Unaligned(&Record->Length);
              }
            }
          }

          if(!Info->Strings[KBTS_FONT_INFO_STRING_ID_TYPOGRAPHIC_FAMILY])
          {
            Info->Strings[KBTS_FONT_INFO_STRING_ID_TYPOGRAPHIC_FAMILY] = Info->Strings[KBTS_FONT_INFO_STRING_ID_FAMILY];
            Info->StringLengths[KBTS_FONT_INFO_STRING_ID_TYPOGRAPHIC_FAMILY] = Info->StringLengths[KBTS_FONT_INFO_STRING_ID_FAMILY];
          }

          if(!Info->Strings[KBTS_FONT_INFO_STRING_ID_TYPOGRAPHIC_SUBFAMILY])
          {
            Info->Strings[KBTS_FONT_INFO_STRING_ID_TYPOGRAPHIC_SUBFAMILY] = Info->Strings[KBTS_FONT_INFO_STRING_ID_SUBFAMILY];
            Info->StringLengths[KBTS_FONT_INFO_STRING_ID_TYPOGRAPHIC_SUBFAMILY] = Info->StringLengths[KBTS_FONT_INFO_STRING_ID_SUBFAMILY];
          }
        }

        if(Os2)
        {
          kbts_font_weight Weight = KBTS_FONT_WEIGHT_UNKNOWN;
          kbts_font_width Width = KBTS_FONT_WIDTH_UNKNOWN;
          kbts_font_style_flags StyleFlags = KBTS_FONT_STYLE_FLAG_NONE;

          switch(kbts__ReadU16Unaligned(&Os2->WeightClass))
          {
          case 100: Weight = KBTS_FONT_WEIGHT_THIN; break;
          case 200: Weight = KBTS_FONT_WEIGHT_EXTRA_LIGHT; break;
          case 300: Weight = KBTS_FONT_WEIGHT_LIGHT; break;
          case 400: Weight = KBTS_FONT_WEIGHT_NORMAL; break;
          case 500: Weight = KBTS_FONT_WEIGHT_MEDIUM; break;
          case 600: Weight = KBTS_FONT_WEIGHT_SEMI_BOLD; break;
          case 700: Weight = KBTS_FONT_WEIGHT_BOLD; break;
          case 800: Weight = KBTS_FONT_WEIGHT_EXTRA_BOLD; break;
          case 900: Weight = KBTS_FONT_WEIGHT_BLACK; break;
          }

          switch(kbts__ReadU16Unaligned(&Os2->WidthClass))
          {
          case 1: Width = KBTS_FONT_WIDTH_ULTRA_CONDENSED; break;
          case 2: Width = KBTS_FONT_WIDTH_EXTRA_CONDENSED; break;
          case 3: Width = KBTS_FONT_WIDTH_CONDENSED; break;
          case 4: Width = KBTS_FONT_WIDTH_SEMI_CONDENSED; break;
          case 5: Width = KBTS_FONT_WIDTH_NORMAL; break;
          case 6: Width = KBTS_FONT_WIDTH_SEMI_EXPANDED; break;
          case 7: Width = KBTS_FONT_WIDTH_EXPANDED; break;
          case 8: Width = KBTS_FONT_WIDTH_EXTRA_EXPANDED; break;
          case 9: Width = KBTS_FONT_WIDTH_ULTRA_EXPANDED; break;
          }

          kbts_u16 Os2_Selection = kbts__ReadU16Unaligned(&Os2->Selection);
          if(Os2_Selection & (KBTS__OS2_SELECTION_FLAG_ITALIC | KBTS__OS2_SELECTION_FLAG_OBLIQUE))
          {
            StyleFlags |= KBTS_FONT_STYLE_FLAG_ITALIC;
          }
          if(Os2_Selection & KBTS__OS2_SELECTION_FLAG_BOLD)
          {
            StyleFlags |= KBTS_FONT_STYLE_FLAG_BOLD;
          }
          if(Os2_Selection & KBTS__OS2_SELECTION_FLAG_REGULAR)
          {
            StyleFlags |= KBTS_FONT_STYLE_FLAG_REGULAR;
          }

          Info->Weight = Weight;
          Info->Width = Width;
          Info->StyleFlags = StyleFlags;
        }
      } break;
      }
    }
  }
}

void kbts_GetFontInfo(kbts_font *Font, kbts_font_info *Info)
{
  kbts_font_info2 Info2;
  Info2.Size = sizeof(Info2);

  kbts_GetFontInfo2(Font, &Info2);

  std::memcpy(Info, Info2.Strings, sizeof(*Info));
}

}}//qor::textshaping