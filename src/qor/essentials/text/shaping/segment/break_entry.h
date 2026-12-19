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

// doc: docs/src/qor/essentials/text/shaping/segment/break_entry.md

#ifndef QOR_PP_H_TEXT_SHAPING_SEGMENT_BREAK_ENTRY
#define QOR_PP_H_TEXT_SHAPING_SEGMENT_BREAK_ENTRY

namespace qor{ namespace textshaping{

void kbts_BreakBegin(kbts_break_state *State, kbts_direction ParagraphDirection, kbts_japanese_line_break_style JapaneseLineBreakStyle, kbts_break_config_flags ConfigFlags)
{
  if(State)
  {
    // @Speed: Clearing all the brackets isn't great.
    std::memset(State, 0, sizeof(*State));
    State->UserParagraphDirection = (kbts_u8)ParagraphDirection;
    State->ParagraphDirection = (kbts_u8)ParagraphDirection;
    State->JapaneseLineBreakStyle = JapaneseLineBreakStyle;
    State->ConfigFlags = ConfigFlags;

    // Force a direction break at the start of the text.
    State->LastDirection = KBTS_DIRECTION_COUNT;

    // These should be out-of-bounds while the buffers haven't filled up.
    State->PositionOffset2 = -100;
    State->PositionOffset3 = -100;
    State->WordBreak2PositionOffset = -100;
    State->LineBreak2PositionOffset = -100;
    State->LineBreak3PositionOffset = -100;
    State->Bidirectional1PositionOffset = -100;

    kbts__BreakStateStartParagraph(State);

    if(ParagraphDirection)
    {
      kbts__DoBreak(State, 0, KBTS_BREAK_FLAG_PARAGRAPH_DIRECTION, 0, ParagraphDirection, 0);
    }
  }
}

void kbts_BreakEntireString(kbts_direction Direction, kbts_japanese_line_break_style JapaneseLineBreakStyle, kbts_break_config_flags ConfigFlags,
                                        const void *Input, int InputSizeInBytes, kbts_text_format InputFormat,
                                        kbts_break *Breaks, int IBreakCapacity, int *BreakCount,
                                        kbts_break_flags *BreakFlags, int IBreakFlagCapacity, int *BreakFlagCount)
{
  kbts_break_state BreakState = KBTS__ZERO;
  kbts_BreakBegin(&BreakState, Direction, JapaneseLineBreakStyle, ConfigFlags);

  char *InputElement = (char *)Input;
  char *End = (char *)Input + InputSizeInBytes;
  kbts_un BreaksWritten = 0;
  kbts_un BreakCapacityNeeded = 0;
  kbts_un MaxBreakPosition = 0;
  kbts_un BreakCapacity = (kbts_un)IBreakCapacity;
  kbts_un BreakFlagCapacity = (kbts_un)IBreakFlagCapacity;

  if(BreakFlags && BreakFlagCapacity)
  {
    std::memset(BreakFlags, 0, sizeof(kbts_break_flags) * BreakFlagCapacity);
  }

  while(InputElement < End)
  {
    kbts_u32 Codepoint = 0;
    kbts_un InputElementSize = 1;
    kbts_un SourceCharacterCount = 1;

    switch(InputFormat)
    {
    case KBTS_TEXT_FORMAT_UTF32:
    {
      Codepoint = *(kbts_u32 *)InputElement;

      InputElementSize = sizeof(kbts_u32);
    } break;

    case KBTS_TEXT_FORMAT_UTF8:
    {
      kbts_decode Decode = kbts_DecodeUtf8(InputElement, End - InputElement);

      if(Decode.Valid)
      {
        Codepoint = Decode.Codepoint;

        InputElementSize = Decode.SourceCharactersConsumed;
        SourceCharacterCount = Decode.SourceCharactersConsumed;
      }
    } break;
    }

    InputElement += InputElementSize;

    kbts_BreakAddCodepoint(&BreakState, Codepoint, (kbts_u32)SourceCharacterCount, InputElement >= End);
    kbts_break Break;
    while(kbts_Break(&BreakState, &Break))
    {
      int Found = 0;

      // @Speed: Binary search!
      for(kbts_un ExistingBreakIndex = BreaksWritten - 1;
          ExistingBreakIndex < BreaksWritten;
          --ExistingBreakIndex)
      {
        kbts_break *Existing = &Breaks[ExistingBreakIndex];

        if(Existing->Position == Break.Position)
        {
          Existing->Flags |= Break.Flags;

          if(Break.Flags & KBTS_BREAK_FLAG_SCRIPT)
          {
            Existing->Script = Break.Script;
          }

          if(Break.Flags & KBTS_BREAK_FLAG_DIRECTION)
          {
            Existing->Direction = Break.Direction;
          }

          Found = 1;

          break;
        }
      }

      if(!Found)
      {
        if(Breaks &&
           (BreaksWritten < BreakCapacity))
        {
          Breaks[BreaksWritten++] = Break;
        }

        BreakCapacityNeeded += 1;
      }

      if(BreakFlags && ((kbts_u32)Break.Position < BreakFlagCapacity))
      {
        BreakFlags[Break.Position] |= Break.Flags;
      }

      MaxBreakPosition = KBTS__MAX(MaxBreakPosition, (kbts_u32)Break.Position);
    }
  }

  if(BreakCount)
  {
    *BreakCount = (int)BreakCapacityNeeded;
  }
  if(BreakFlagCount)
  {
    *BreakFlagCount = (int)(MaxBreakPosition + 1);
  }
}

void kbts_BreakEntireStringUtf32(kbts_direction Direction, kbts_japanese_line_break_style JapaneseLineBreakStyle, kbts_break_config_flags ConfigFlags,
                                             const int *Utf32, int Utf32Count,
                                             kbts_break *Breaks, int BreakCapacity, int *BreakCount,
                                             kbts_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount)
{
  kbts_BreakEntireString(Direction, JapaneseLineBreakStyle, ConfigFlags, Utf32, sizeof(int) * Utf32Count, KBTS_TEXT_FORMAT_UTF32, Breaks, BreakCapacity, BreakCount, BreakFlags, BreakFlagCapacity, BreakFlagCount);
}
void kbts_BreakEntireStringUtf8(kbts_direction Direction, kbts_japanese_line_break_style JapaneseLineBreakStyle, kbts_break_config_flags ConfigFlags,
                                            const char *Utf8, int Utf8Length,
                                            kbts_break *Breaks, int BreakCapacity, int *BreakCount,
                                            kbts_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount)
{
  kbts_BreakEntireString(Direction, JapaneseLineBreakStyle, ConfigFlags, Utf8, Utf8Length, KBTS_TEXT_FORMAT_UTF8, Breaks, BreakCapacity, BreakCount, BreakFlags, BreakFlagCapacity, BreakFlagCount);
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_SEGMENT_BREAK_ENTRY
