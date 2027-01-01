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

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/blob.h"
#include "../font/info.h"

namespace qor{ namespace textshaping{

void TS_GetFontInfo2(TS_font *Font, TS_font_info2 *Info)
{
  if(Info && Info->Size)
  {
    size_t InfoSize = Info->Size;
    std::memset(Info, 0, InfoSize);
    Info->Size = (uint32_t)InfoSize;

    TS_blob_header *Blob = Font->Blob;

    if(Font && TS_FontIsValid(Font) && Blob)
    {
      TSname *Name = TSBlobTableDataType(Blob, QOR_PP_TS_BLOB_TABLE_ID_NAME, TSname);
      TSos2 *Os2 = TSBlobTableDataType(Blob, QOR_PP_TS_BLOB_TABLE_ID_OS2, TSos2);
      // @Incomplete: Support vhea, too.
      TShea *Hhea = TSBlobTableDataType(Blob, QOR_PP_TS_BLOB_TABLE_ID_HHEA, TShea);
      TShead *Head = TSBlobTableDataType(Blob, QOR_PP_TS_BLOB_TABLE_ID_HEAD, TShead);

      switch(InfoSize)
      {
      case sizeof(TS_font_info2_2):
      {
        TS_font_info2_2 *Info2_2 = (TS_font_info2_2 *)Info;

        if(Os2)
        {
          Info2_2->CapitalHeight = TSReadS16Unaligned(&Os2->CapHeight);
        }
      }
      [[fallthrough]];

      case sizeof(TS_font_info2_1):
      {
        TS_font_info2_1 *Info2_1 = (TS_font_info2_1 *)Info;

        if(Os2)
        {
          Info2_1->Ascent = TSReadS16Unaligned(&Os2->TypoAscender);
          Info2_1->Descent = TSReadS16Unaligned(&Os2->TypoDescender);
          Info2_1->LineGap = TSReadS16Unaligned(&Os2->TypoLineGap);
        }
        else if(Hhea)
        {
          Info2_1->Ascent = TSReadS16Unaligned(&Hhea->Ascent);
          Info2_1->Descent = TSReadS16Unaligned(&Hhea->Descent);
          Info2_1->LineGap = TSReadS16Unaligned(&Hhea->LineGap);
        }

        if(Head)
        {
          Info2_1->UnitsPerEm = TSReadU16Unaligned(&Head->UnitsPerEm);

          Info2_1->XMin = TSReadS16Unaligned(&Head->XMin);
          Info2_1->YMin = TSReadS16Unaligned(&Head->YMin);
          Info2_1->XMax = TSReadS16Unaligned(&Head->XMax);
          Info2_1->YMax = TSReadS16Unaligned(&Head->YMax);
        }
      }
      [[fallthrough]];

      case sizeof(TS_font_info2):
      {
        if(Name)
        {
          TSname_record *Records = QOR_PP_TS__POINTER_AFTER(TSname_record, Name);
          char *StringBase = QOR_PP_TS__POINTER_OFFSET(char, Name, TSReadU16Unaligned(&Name->StringStorageOffset));
          size_t Name_Count = TSReadU16Unaligned(&Name->Count);

          QOR_PP_TS__FOR(RecordIndex, 0, Name_Count)
          {
            TSname_record *Record = &Records[RecordIndex];

            if(!TSReadU16Unaligned(&Record->LanguageId))
            {
              TS_font_info_string_id Id = QOR_PP_TS_FONT_INFO_STRING_ID_NONE;

              switch(TSReadU16Unaligned(&Record->NameId))
              {
              case 0: Id = QOR_PP_TS_FONT_INFO_STRING_ID_COPYRIGHT; break;
              case 1: Id = QOR_PP_TS_FONT_INFO_STRING_ID_FAMILY; break;
              case 2: Id = QOR_PP_TS_FONT_INFO_STRING_ID_SUBFAMILY; break;
              case 3: Id = QOR_PP_TS_FONT_INFO_STRING_ID_UID; break;
              case 4: Id = QOR_PP_TS_FONT_INFO_STRING_ID_FULL_NAME; break;
              case 5: Id = QOR_PP_TS_FONT_INFO_STRING_ID_VERSION; break;
              case 6: Id = QOR_PP_TS_FONT_INFO_STRING_ID_POSTSCRIPT_NAME; break;
              case 7: Id = QOR_PP_TS_FONT_INFO_STRING_ID_TRADEMARK; break;
              case 8: Id = QOR_PP_TS_FONT_INFO_STRING_ID_MANUFACTURER; break;
              case 9: Id = QOR_PP_TS_FONT_INFO_STRING_ID_DESIGNER; break;
              case 10: Id = QOR_PP_TS_FONT_INFO_STRING_ID_TYPOGRAPHIC_FAMILY; break;
              case 11: Id = QOR_PP_TS_FONT_INFO_STRING_ID_TYPOGRAPHIC_SUBFAMILY; break;
              }

              if(Id)
              {
                Info->Strings[Id] = QOR_PP_TS__POINTER_OFFSET(char, StringBase, TSReadU16Unaligned(&Record->StringOffset));
                Info->StringLengths[Id] = TSReadU16Unaligned(&Record->Length);
              }
            }
          }

          if(!Info->Strings[QOR_PP_TS_FONT_INFO_STRING_ID_TYPOGRAPHIC_FAMILY])
          {
            Info->Strings[QOR_PP_TS_FONT_INFO_STRING_ID_TYPOGRAPHIC_FAMILY] = Info->Strings[QOR_PP_TS_FONT_INFO_STRING_ID_FAMILY];
            Info->StringLengths[QOR_PP_TS_FONT_INFO_STRING_ID_TYPOGRAPHIC_FAMILY] = Info->StringLengths[QOR_PP_TS_FONT_INFO_STRING_ID_FAMILY];
          }

          if(!Info->Strings[QOR_PP_TS_FONT_INFO_STRING_ID_TYPOGRAPHIC_SUBFAMILY])
          {
            Info->Strings[QOR_PP_TS_FONT_INFO_STRING_ID_TYPOGRAPHIC_SUBFAMILY] = Info->Strings[QOR_PP_TS_FONT_INFO_STRING_ID_SUBFAMILY];
            Info->StringLengths[QOR_PP_TS_FONT_INFO_STRING_ID_TYPOGRAPHIC_SUBFAMILY] = Info->StringLengths[QOR_PP_TS_FONT_INFO_STRING_ID_SUBFAMILY];
          }
        }

        if(Os2)
        {
          TS_font_weight Weight = QOR_PP_TS_FONT_WEIGHT_UNKNOWN;
          TS_font_width Width = QOR_PP_TS_FONT_WIDTH_UNKNOWN;
          TS_font_style_flags StyleFlags = QOR_PP_TS_FONT_STYLE_FLAG_NONE;

          switch(TSReadU16Unaligned(&Os2->WeightClass))
          {
          case 100: Weight = QOR_PP_TS_FONT_WEIGHT_THIN; break;
          case 200: Weight = QOR_PP_TS_FONT_WEIGHT_EXTRA_LIGHT; break;
          case 300: Weight = QOR_PP_TS_FONT_WEIGHT_LIGHT; break;
          case 400: Weight = QOR_PP_TS_FONT_WEIGHT_NORMAL; break;
          case 500: Weight = QOR_PP_TS_FONT_WEIGHT_MEDIUM; break;
          case 600: Weight = QOR_PP_TS_FONT_WEIGHT_SEMI_BOLD; break;
          case 700: Weight = QOR_PP_TS_FONT_WEIGHT_BOLD; break;
          case 800: Weight = QOR_PP_TS_FONT_WEIGHT_EXTRA_BOLD; break;
          case 900: Weight = QOR_PP_TS_FONT_WEIGHT_BLACK; break;
          }

          switch(TSReadU16Unaligned(&Os2->WidthClass))
          {
          case 1: Width = QOR_PP_TS_FONT_WIDTH_ULTRA_CONDENSED; break;
          case 2: Width = QOR_PP_TS_FONT_WIDTH_EXTRA_CONDENSED; break;
          case 3: Width = QOR_PP_TS_FONT_WIDTH_CONDENSED; break;
          case 4: Width = QOR_PP_TS_FONT_WIDTH_SEMI_CONDENSED; break;
          case 5: Width = QOR_PP_TS_FONT_WIDTH_NORMAL; break;
          case 6: Width = QOR_PP_TS_FONT_WIDTH_SEMI_EXPANDED; break;
          case 7: Width = QOR_PP_TS_FONT_WIDTH_EXPANDED; break;
          case 8: Width = QOR_PP_TS_FONT_WIDTH_EXTRA_EXPANDED; break;
          case 9: Width = QOR_PP_TS_FONT_WIDTH_ULTRA_EXPANDED; break;
          }

          uint16_t Os2_Selection = TSReadU16Unaligned(&Os2->Selection);
          if(Os2_Selection & (QOR_PP_TS__OS2_SELECTION_FLAG_ITALIC | QOR_PP_TS__OS2_SELECTION_FLAG_OBLIQUE))
          {
            StyleFlags |= QOR_PP_TS_FONT_STYLE_FLAG_ITALIC;
          }
          if(Os2_Selection & QOR_PP_TS__OS2_SELECTION_FLAG_BOLD)
          {
            StyleFlags |= QOR_PP_TS_FONT_STYLE_FLAG_BOLD;
          }
          if(Os2_Selection & QOR_PP_TS__OS2_SELECTION_FLAG_REGULAR)
          {
            StyleFlags |= QOR_PP_TS_FONT_STYLE_FLAG_REGULAR;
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

void TS_GetFontInfo(TS_font *Font, TS_font_info *Info)
{
  TS_font_info2 Info2;
  Info2.Size = sizeof(Info2);

  TS_GetFontInfo2(Font, &Info2);

  std::memcpy(Info, Info2.Strings, sizeof(*Info));
}

}}//qor::textshaping