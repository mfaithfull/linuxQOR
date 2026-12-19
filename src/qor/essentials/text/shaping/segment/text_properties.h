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

// doc: docs/src/qor/essentials/text/shaping/segment/text_properties.md

#ifndef QOR_PP_H_TEXT_SHAPING_SEGMENT_TEXT_PROPERTIES
#define QOR_PP_H_TEXT_SHAPING_SEGMENT_TEXT_PROPERTIES

namespace qor{ namespace textshaping{

void kbts_GuessTextProperties(void *Text, int TextSizeInBytes, kbts_text_format Format, kbts_direction *Direction_, kbts_script *Script_)
{
  kbts_script Script = KBTS_SCRIPT_DONT_KNOW;
  kbts_direction Direction = KBTS_DIRECTION_DONT_KNOW;

  if(Text && (TextSizeInBytes > 0) && Format)
  {
    const char *At = (const char *)Text;
    const char *End = (const char *)Text + TextSizeInBytes;

    kbts_break_state BreakState;
    kbts_BreakBegin(&BreakState, KBTS_DIRECTION_DONT_KNOW, KBTS_JAPANESE_LINE_BREAK_STYLE_NORMAL, 0);

    while(((Script == KBTS_SCRIPT_DONT_KNOW) ||
           (Direction == KBTS_DIRECTION_DONT_KNOW)) &&
          (At < End))
    {
      kbts_u32 Codepoint = 0;
      kbts_u32 PositionIncrement = 1;

      switch(Format)
      {
      case KBTS_TEXT_FORMAT_UTF32:
      {
        Codepoint = *(kbts_u32 *)At;
        PositionIncrement = 4;

      } break;

      case KBTS_TEXT_FORMAT_UTF8:
      {
        kbts_decode Decode = kbts_DecodeUtf8(At, End - At);

        PositionIncrement = Decode.SourceCharactersConsumed;

        if(Decode.Valid)
        {
          Codepoint = Decode.Codepoint;
        }
      } break;
      }

      kbts_BreakAddCodepoint(&BreakState, Codepoint, PositionIncrement, (At + PositionIncrement) == End);
      kbts_break Break;
      while(kbts_Break(&BreakState, &Break))
      {
        if((Script == KBTS_SCRIPT_DONT_KNOW) && (Break.Flags & KBTS_BREAK_FLAG_SCRIPT))
        {
          Script = Break.Script;
        }

        if((Direction == KBTS_DIRECTION_DONT_KNOW) && (Break.Flags & KBTS_BREAK_FLAG_DIRECTION))
        {
          Direction = Break.Direction;
        }
      }

      At += PositionIncrement;
    }
  }

  if(Script_)
  {
    *Script_ = Script;
  }

  if(Direction_)
  {
    *Direction_ = Direction;
  }
}

void kbts_GuessTextPropertiesUtf32(const int *Utf32, int Utf32Count, kbts_direction *Direction, kbts_script *Script)
{
  kbts_GuessTextProperties((void *)Utf32, sizeof(int) * Utf32Count, KBTS_TEXT_FORMAT_UTF32, Direction, Script);
}

void kbts_GuessTextPropertiesUtf8(const char *Utf8, int Utf8Length, kbts_direction *Direction, kbts_script *Script)
{
  kbts_GuessTextProperties((void *)Utf8, Utf8Length, KBTS_TEXT_FORMAT_UTF8, Direction, Script);
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_SEGMENT_TEXT_PROPERTIES
