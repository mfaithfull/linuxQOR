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

// doc: docs/src/qor/essentials/text/shaping/segment/break_engine.md

#ifndef QOR_PP_H_TEXT_SHAPING_SEGMENT_BREAK_ENGINE
#define QOR_PP_H_TEXT_SHAPING_SEGMENT_BREAK_ENGINE

namespace qor{ namespace textshaping{

static void kbts__DoBreak(kbts_break_state *State, kbts_s32 Position, kbts_u8 Flags, kbts_direction Direction, kbts_direction ParagraphDirection, kbts_script Script)
{
  kbts_u32 BreakPosition = State->CurrentPosition + (kbts_u32)Position;
  if(Flags &&
     (BreakPosition <= State->CurrentPosition))
  {
    kbts_break Break = KBTS__ZERO;
    Break.Position = (int)BreakPosition;
    Break.Flags = Flags;
    Break.Direction = Direction;
    Break.ParagraphDirection = ParagraphDirection;
    Break.Script = Script;

    if((Flags & KBTS_BREAK_FLAG_SCRIPT) &&
       (State->LastScriptBreakScript))
    {
      kbts_un LastScriptBreakPosition = State->LastScriptBreakPosition;
      kbts_u8 LastScriptBreakScript = State->LastScriptBreakScript;

      // Resolve bracket scripts here.
      // The only span we can fully resolve is the _previous_ script, but we don't
      // know when it starts, so we might as well tag all of the brackets we have stored so far.
      for(kbts_un BracketIndex = State->BracketCount;
          BracketIndex;
          --BracketIndex)
      {
        kbts_bracket *Bracket = &State->Brackets[BracketIndex - 1];

        if(Bracket->Position >= BreakPosition)
        {
          Bracket->Script = (kbts_u8)Script;
        }
        else if(Bracket->Position >= LastScriptBreakPosition)
        {
          Bracket->Script = LastScriptBreakScript;
        }
        else
        {
          break;
        }
      }

      State->LastScriptBreakPosition = BreakPosition;
      State->LastScriptBreakScript = (kbts_u8)Script;
    }

    if((Flags & KBTS_BREAK_FLAG_DIRECTION) &&
       (State->LastDirectionBreakDirection))
    {
      kbts_un LastDirectionBreakPosition = State->LastDirectionBreakPosition;
      kbts_u8 LastDirectionBreakDirection = State->LastDirectionBreakDirection;

      for(kbts_un BracketIndex = State->BracketCount;
          BracketIndex;
          --BracketIndex)
      {
        kbts_bracket *Bracket = &State->Brackets[BracketIndex - 1];

        if(Bracket->Position >= BreakPosition)
        {
          Bracket->Direction = (kbts_u8)Direction;
        }
        else if(Bracket->Position >= LastDirectionBreakPosition)
        {
          Bracket->Direction = LastDirectionBreakDirection;
        }
        else
        {
          break;
        }
      }

      State->LastDirectionBreakPosition = BreakPosition;
      State->LastDirectionBreakDirection = (kbts_u8)Direction;
    }

    int Matched = 0;
    KBTS__FOR(BreakIndex, 0, State->BreakCount)
    {
      kbts_break *Existing = &State->Breaks[BreakIndex];

      if(Existing->Position == Break.Position)
      {
        Existing->Flags |= Break.Flags;

        if(Break.Flags & KBTS_BREAK_FLAG_DIRECTION)
        {
          Existing->Direction = Break.Direction;
        }

        if(Break.Flags & KBTS_BREAK_FLAG_PARAGRAPH_DIRECTION)
        {
          Existing->ParagraphDirection = Break.ParagraphDirection;
        }

        if(Break.Flags & KBTS_BREAK_FLAG_SCRIPT)
        {
          Existing->Script = Break.Script;
        }

        Matched = 1;

        break;
      }
      else if(Existing->Position < Break.Position)
      {
        // We order breaks in backwards order here, because we want to simply pop them off the top in Break().
        kbts_break Swap = *Existing;
        *Existing = Break;
        Break = Swap;
      }
      else if((Break.Flags & KBTS_BREAK_FLAG_PARAGRAPH_DIRECTION) &&
              (Existing->Flags & KBTS_BREAK_FLAG_DIRECTION) &&
              !Existing->Direction)
      {
        // Short-circuit coerce neutral blocks to the paragraph direction.
        Existing->Direction = Break.ParagraphDirection;
      }
    }

    State->Breaks[State->BreakCount] = Break;
    State->BreakCount += !Matched;
  }
}

// The line break state is a 4-character history. Each character is a bags of 12 bits (padded to 16 bits).
// Each character specifies allowed and required breaks on 6 levels of priority.
// A required break implies an allowed break.
// A priority N break implies priority 0..N-1 breaks.
enum {
  KBTS__LINE_BREAK_ALLOWED0 = 1,
  KBTS__LINE_BREAK_ALLOWED1 = 3,
  KBTS__LINE_BREAK_ALLOWED2 = 7,
  KBTS__LINE_BREAK_ALLOWED3 = 0xF,
  KBTS__LINE_BREAK_ALLOWED4 = 0x1F,
  KBTS__LINE_BREAK_ALLOWED5 = 0x3F,
  KBTS__LINE_BREAK_REQUIRED0 = (1 << 6) | KBTS__LINE_BREAK_ALLOWED0,
  KBTS__LINE_BREAK_REQUIRED1 = (3 << 6) | KBTS__LINE_BREAK_ALLOWED1,
  KBTS__LINE_BREAK_REQUIRED2 = (7 << 6) | KBTS__LINE_BREAK_ALLOWED2,
  KBTS__LINE_BREAK_REQUIRED3 = (0xF << 6) | KBTS__LINE_BREAK_ALLOWED3,
  KBTS__LINE_BREAK_REQUIRED4 = (0x1F << 6) | KBTS__LINE_BREAK_ALLOWED4,
  KBTS__LINE_BREAK_REQUIRED5 = (0x3F << 6) | KBTS__LINE_BREAK_ALLOWED5,
  KBTS__LINE_BREAK_REQUIRED_MASK = 0x3F << 6,
  KBTS__LINE_BREAK_ALLOWED_MASK = 0x3F,
  KBTS__LINE_BREAK_MASK = KBTS__LINE_BREAK_REQUIRED_MASK | KBTS__LINE_BREAK_ALLOWED_MASK,
};

static void kbts__DoLineBreak(kbts_break_state *State, int Position, kbts_u64 EffectiveLineBreaks)
{
  if(EffectiveLineBreaks & KBTS__LINE_BREAK_MASK)
  {
    kbts_u8 Flags = 0;

    if(EffectiveLineBreaks & KBTS__LINE_BREAK_ALLOWED_MASK)
    {
      Flags |= KBTS_BREAK_FLAG_LINE_SOFT;
    }

    if(EffectiveLineBreaks & KBTS__LINE_BREAK_REQUIRED_MASK)
    {
      Flags |= KBTS_BREAK_FLAG_LINE_HARD;
    }

    kbts__DoBreak(State, Position, Flags, 0, 0, 0);
  }
}

static void kbts__BreakStateStartParagraph(kbts_break_state *State)
{
  kbts_direction ParagraphDirection = State->UserParagraphDirection;
  // At the beginning of a paragraph, we want to pretend like start-of-text is an actual character
  // with bidirectional data that depends on its direction.
  kbts_u32 StartOfTextBidirectionalClass = KBTS_UNICODE_BIDIRECTIONAL_CLASS_NI;
  kbts_u32 Flags = 0;

  if(ParagraphDirection == KBTS_DIRECTION_LTR)
  {
    StartOfTextBidirectionalClass = KBTS_UNICODE_BIDIRECTIONAL_CLASS_L;
  }
  else if(ParagraphDirection == KBTS_DIRECTION_RTL)
  {
    Flags = KBTS_BREAK_STATE_FLAG_SAW_R_AFTER_L;
    StartOfTextBidirectionalClass = KBTS_UNICODE_BIDIRECTIONAL_CLASS_R;
  }

  State->ParagraphDirection = (kbts_u8)ParagraphDirection;
  State->BidirectionalClass1 = (kbts_u8)StartOfTextBidirectionalClass;
  State->Flags = Flags;
}

typedef kbts_u32 kbts__break_flush_flags;
enum kbts__break_flush_flags_enum
{
  KBTS__BREAK_FLUSH_FLAG_NONE,
  KBTS__BREAK_FLUSH_FLAG_SCRIPT = (1 << 0),
  KBTS__BREAK_FLUSH_FLAG_DIRECTION_2 = (1 << 1),
  KBTS__BREAK_FLUSH_FLAG_DIRECTION_1 = (1 << 2),
  KBTS__BREAK_FLUSH_FLAG_DIRECTION_PARAGRAPH = (1 << 3),
};

static void kbts__FlushDirection(kbts_break_state *State, kbts_direction *LastDirection, kbts_unicode_bidirectional_class BidirectionalClass, kbts_s16 PositionOffset)
{
  // @Incomplete: ET+ EN -> EN+ EN
  kbts_break_flags BreakFlags = 0;
  kbts_direction Direction = KBTS_DIRECTION_DONT_KNOW;

  switch(BidirectionalClass)
  {
  // @Incomplete: Surely, there are other edge cases we could handle here.
  case KBTS_UNICODE_BIDIRECTIONAL_CLASS_L:
    BreakFlags = KBTS_BREAK_FLAG_DIRECTION | KBTS_BREAK_FLAG_PARAGRAPH_DIRECTION;
    Direction = KBTS_DIRECTION_LTR;
  break;

  case KBTS_UNICODE_BIDIRECTIONAL_CLASS_R:
    BreakFlags = KBTS_BREAK_FLAG_DIRECTION | KBTS_BREAK_FLAG_PARAGRAPH_DIRECTION;
    Direction = KBTS_DIRECTION_RTL;
  break;

  case KBTS_UNICODE_BIDIRECTIONAL_CLASS_AN:
  case KBTS_UNICODE_BIDIRECTIONAL_CLASS_EN:
    // Digits are weak LTR, i.e. they do not influence the paragraph direction.
    BreakFlags = KBTS_BREAK_FLAG_DIRECTION;
    Direction = KBTS_DIRECTION_LTR;
  break;

  case KBTS_UNICODE_BIDIRECTIONAL_CLASS_NI:
    // We've already checked the ParagraphDirection earlier, when coercing neutrals to L or R.
    // If a neutral shows up here, it means that we did not find any way to resolve it to either direction.
    // In this case, neutrals get the unresolved embedding direction.
    BreakFlags = KBTS_BREAK_FLAG_DIRECTION;
  break;
  }

  if((BreakFlags & KBTS_BREAK_FLAG_DIRECTION) &&
     (Direction != *LastDirection))
  {
    *LastDirection = Direction;
    kbts__DoBreak(State, PositionOffset, KBTS_BREAK_FLAG_DIRECTION, Direction, 0, 0);
  }

  if((BreakFlags & KBTS_BREAK_FLAG_PARAGRAPH_DIRECTION) &&
     !State->ParagraphDirection)
  {
    kbts_s32 StartOfParagraphOffset = (kbts_s16)(State->ParagraphStartPosition - State->CurrentPosition);
    kbts__DoBreak(State, StartOfParagraphOffset, KBTS_BREAK_FLAG_PARAGRAPH_DIRECTION, 0, Direction, 0);
    State->ParagraphDirection = (kbts_u8)Direction;
  }
}

static void kbts__BreakAddCodepoint(kbts_break_state *State, kbts_u32 Codepoint, kbts_u32 PositionIncrement, int MaybeEndOfText)
{
  // In these macros, and in FlagState, and in the way we buffer our state in general,
  // index 0 means _after_ the codepoint currently being added,
  // index 1 means _before_ the codepoint currently being added.
#define KBTS_BREAK(Flags, Position) do {FlagState |= ((Flags) << (8 * (Position)));} while(0)
#define KBTS_BREAK2(Flags, Position0, Position1) do {FlagState |= ((Flags) << (8 * (Position0))) | ((Flags) << (8 * (Position1)));} while(0)

  kbts_unicode_bidirectional_class BidirectionalClass = kbts__GetUnicodeBidirectionalClass(Codepoint);
  kbts_u8 UnicodeFlags = kbts__GetUnicodeFlags(Codepoint);
  kbts_u32 MatchingBracket = kbts__GetUnicodeMirrorCodepoint(Codepoint);
  kbts_u8 GraphemeBreakClass = kbts__GetUnicodeGraphemeBreakClass(Codepoint);
  kbts_u8 LineBreakClass = kbts__GetUnicodeLineBreakClass(Codepoint);
  kbts_u8 WordBreakClass = kbts__GetUnicodeWordBreakClass(Codepoint);
  kbts_u16 CodepointScriptExtension = kbts__GetUnicodeScriptExtension(Codepoint);
  kbts_u32 CodepointScriptCount = (kbts_u32)kbts__ScriptExtensionCount(CodepointScriptExtension);
  kbts_u32 CodepointScriptOffset = (kbts_u32)kbts__ScriptExtensionOffset(CodepointScriptExtension);
  kbts_u8 *CodepointScripts = &kbts__ScriptExtensions[CodepointScriptOffset];
  kbts_u32 FlagState = State->FlagState << 8;
  kbts_u8 LastLineBreakClass = State->LastLineBreakClass;
  // Super secret cheat code for signaling end-of-text
  int EndOfText = (Codepoint == 3) && MaybeEndOfText;
  int StartOfText = !(State->Flags & KBTS_BREAK_STATE_FLAG_STARTED);
  kbts_u32 LineBreakHistory = State->LineBreakHistory;
  kbts_u32 WordBreakHistory = State->WordBreakHistory;
  kbts_u8 LastWordBreakClass = State->LastWordBreakClass;
  kbts_s16 WordBreak2PositionOffset = State->WordBreak2PositionOffset;
  kbts_u8 LastWordBreakClassIncludingIgnored = State->LastWordBreakClassIncludingIgnored;
  kbts_s16 PositionOffset2 = State->PositionOffset2;
  kbts_s16 PositionOffset3 = State->PositionOffset3;
  kbts_u32 Flags = State->Flags;
  kbts_direction LastDirection = State->LastDirection;
  kbts_u8 *ScriptSet = State->ScriptSet;
  kbts_s16 ScriptPositionOffset = State->ScriptPositionOffset;
  kbts_u32 ScriptCount = State->ScriptCount;
  kbts_u32 ScriptCountAtBeginningOfUpdate = ScriptCount;
  kbts_u8 BreakScript = ScriptSet[0];
  kbts__break_flush_flags FlushFlags = 0;
  kbts_s16 Bidirectional1PositionOffset = State->Bidirectional1PositionOffset;
  kbts_u8 Bidirectional2 = State->BidirectionalClass2;
  kbts_u8 Bidirectional1 = State->BidirectionalClass1;

  if(StartOfText)
  {
    LineBreakHistory = LastLineBreakClass = KBTS_LINE_BREAK_CLASS_SOT;
    WordBreakHistory = LastWordBreakClass = KBTS_WORD_BREAK_CLASS_SOT;
  }

  // Bracket pairing overrides default directions/scripts.
  if((UnicodeFlags & KBTS_UNICODE_FLAG_MIRRORED) == KBTS_UNICODE_FLAG_OPEN_BRACKET)
  {
    if(State->BracketCount < KBTS__ARRAY_LENGTH(State->Brackets))
    {
      kbts_bracket *Bracket = &State->Brackets[State->BracketCount++];

      // @Incomplete: Canonicalize the bracket.
      Bracket->Codepoint = Codepoint;
      Bracket->Position = State->CurrentPosition;

      // Unfortunately, because our script/direction breaks are arbitrary lookback now,
      // we have to wait until DoBreak() to resolve these.
      Bracket->Direction = KBTS_DIRECTION_DONT_KNOW;
      Bracket->Script = KBTS_SCRIPT_DONT_KNOW;

      State->Flags |= KBTS_BREAK_STATE_FLAG_LAST_WAS_BRACKET;
    }
  }
  else if((UnicodeFlags & KBTS_UNICODE_FLAG_MIRRORED) == KBTS_UNICODE_FLAG_CLOSE_BRACKET)
  {
    if(State->BracketCount)
    {
      kbts_un FoundBracketIndex = 0;
      kbts_bracket *FoundBracket = 0;

      // @Incomplete: Canonicalize the bracket.
      KBTS__FOR(BracketIndex, 0, State->BracketCount)
      {
        kbts_bracket *Bracket = &State->Brackets[State->BracketCount - 1 - BracketIndex];

        if(Bracket->Codepoint == MatchingBracket)
        {
          FoundBracket = Bracket;
          FoundBracketIndex = State->BracketCount - 1 - BracketIndex;

          break;
        }
      }

      if(FoundBracket)
      {
        // In case the bracket hasn't been resolved yet, take the current values.
        kbts_u8 BracketScript = FoundBracket->Script;
        kbts_u8 BracketDirection = FoundBracket->Direction;

        if(!BracketScript && ScriptCount)
        {
          BracketScript = ScriptSet[0];
        }

        if(!BracketDirection)
        {
          BracketDirection = (kbts_u8)LastDirection;
        }

        if(BracketDirection == KBTS_DIRECTION_LTR)
        {
          BidirectionalClass = KBTS_UNICODE_BIDIRECTIONAL_CLASS_L;
        }
        else if(BracketDirection == KBTS_DIRECTION_RTL)
        {
          BidirectionalClass = KBTS_UNICODE_BIDIRECTIONAL_CLASS_R;
        }

        BidirectionalClass = FoundBracket->Direction;
        CodepointScriptCount = 1;
        CodepointScriptOffset = BracketScript;

        State->BracketCount = (kbts_u32)FoundBracketIndex;
      }
    }
  }

  kbts_s16 LineBreak3PositionOffset = State->LineBreak3PositionOffset;
  kbts_s16 LineBreak2PositionOffset = State->LineBreak2PositionOffset;
  int HardLineBreak = 0;
  { // Line breaking.
    kbts_u64 LineBreaks = State->LineBreaks << 16;
    kbts_u64 LineUnbreaks = State->LineUnbreaks << 16;
    kbts_u64 LineUnbreaksAsync = State->LineUnbreaksAsync << 16;

    #define KBTS_C1(A) case KBTS_LINE_BREAK_CLASS_##A
    #define KBTS_C2(A, B) case (KBTS_LINE_BREAK_CLASS_##A << 8) | (KBTS_LINE_BREAK_CLASS_##B)
    #define KBTS_C3(A, B, C) case (KBTS_LINE_BREAK_CLASS_##A << 16) | (KBTS_LINE_BREAK_CLASS_##B << 8) | KBTS_LINE_BREAK_CLASS_##C
    #define KBTS_C4(A, B, C, D) case (KBTS_LINE_BREAK_CLASS_##A << 24) | (KBTS_LINE_BREAK_CLASS_##B << 16) | (KBTS_LINE_BREAK_CLASS_##C << 8) | KBTS_LINE_BREAK_CLASS_##D
    #define KBTS_REQUIRED_LINE_BREAK(Priority, Position) do {LineBreaks        |= (kbts_u64)KBTS__LINE_BREAK_REQUIRED##Priority << ((Position) * 16);} while(0)
    #define KBTS_LINE_BREAK(Priority, Position)          do {LineBreaks        |= (kbts_u64)KBTS__LINE_BREAK_ALLOWED##Priority  << ((Position) * 16);} while(0)
    #define KBTS_LINE_UNBREAK(Priority, Position)        do {LineUnbreaks      |= (kbts_u64)KBTS__LINE_BREAK_REQUIRED##Priority << ((Position) * 16);} while(0)
    #define KBTS_LINE_UNBREAK_ASYNC(Priority, Position)  do {LineUnbreaksAsync |= (kbts_u64)KBTS__LINE_BREAK_REQUIRED##Priority << ((Position) * 16);} while(0)

    if(EndOfText)
    {
      // Depending on the current line break state, we might need very different breaks.
      // For now, we copy the transitions from the first row of the transition table, but
      // we might want to special-case these.
      LineBreakClass = KBTS_LINE_BREAK_CLASS_Onea;
    }
    else if(LineBreakClass > KBTS_LINE_BREAK_CLASS_COUNT)
    {
      // These guys have special rules.
      if((LineBreakClass == KBTS_LINE_BREAK_CLASS_CM) || (LineBreakClass == KBTS_LINE_BREAK_CLASS_ZWJ))
      {
        if(LineBreakClass == KBTS_LINE_BREAK_CLASS_ZWJ)
        {
          KBTS_LINE_UNBREAK_ASYNC(3, 0);
        }

        switch(LastLineBreakClass)
        {
        case KBTS_LINE_BREAK_CLASS_SOT:
        case KBTS_LINE_BREAK_CLASS_BK:
        case KBTS_LINE_BREAK_CLASS_CR:
        case KBTS_LINE_BREAK_CLASS_LF:
        case KBTS_LINE_BREAK_CLASS_NL:
        case KBTS_LINE_BREAK_CLASS_SP:
        case KBTS_LINE_BREAK_CLASS_ZW:
          LineBreakClass = KBTS_LINE_BREAK_CLASS_ALnea;
          break;

        default:
          // The standard says to treat X [CM ZWJ]* as X.
          // This means that we need to hoist [CM ZWJ] completely out of the line breaking logic.
          // However, we give our results in index offsets relative to the current glyph, so we
          // do have to acknowledge that we are skipping glyphs.
          goto LineBreakAbsorbCharacter;
        }
      }
      else if(LineBreakClass == KBTS_LINE_BREAK_CLASS_CJ)
      {
        LineBreakClass = (kbts_u8)((State->JapaneseLineBreakStyle == KBTS_JAPANESE_LINE_BREAK_STYLE_STRICT) ? KBTS_LINE_BREAK_CLASS_NSea : KBTS_LINE_BREAK_CLASS_IDea);
      }
    }

    if(LastLineBreakClass == LineBreakClass)
    {
      // @Incomplete: Handle repeats that aren't SP*.
      if(LineBreakClass == KBTS_LINE_BREAK_CLASS_SP)
      {
        goto LineBreakAbsorbCharacter;
      }
    }

    LineBreakHistory = (LineBreakHistory << 8) | LineBreakClass;

    if(EndOfText)
    {
      // x QUPf _eot_
      if((LineBreakHistory & 0xFF00) == (KBTS_LINE_BREAK_CLASS_QUPf << 8))
      {
        KBTS_LINE_UNBREAK(3, 2);
      }

      if(State->ConfigFlags & KBTS_BREAK_CONFIG_FLAG_END_OF_TEXT_GENERATES_HARD_LINE_BREAK)
      {
        // Always break at the end of text.
        KBTS_REQUIRED_LINE_BREAK(5, 1);
      }
    }

    KBTS_LINE_BREAK(0, 0);
    KBTS_LINE_BREAK(0, 1);

    switch(LineBreakClass)
    {
    KBTS_C1(BK):
    KBTS_C1(CR):
    KBTS_C1(LF):
    KBTS_C1(NL):
    {
      KBTS_LINE_UNBREAK(4, 1);

      // This is the only place that's not the end of text where we generate hard line breaks.
      // When we see a hard line break, we want to reset the direction/script state, so that
      // we generate new direction/script breaks for the new paragraph.
      FlushFlags |= (KBTS__BREAK_FLUSH_FLAG_SCRIPT |
                     KBTS__BREAK_FLUSH_FLAG_DIRECTION_2 |
                     KBTS__BREAK_FLUSH_FLAG_DIRECTION_1 |
                     KBTS__BREAK_FLUSH_FLAG_DIRECTION_PARAGRAPH);
      ScriptCount = 0;
      HardLineBreak = 1;

      KBTS_REQUIRED_LINE_BREAK(5, 0);
    } break;

    KBTS_C1(ZW): KBTS_LINE_BREAK(4, 0); KBTS_LINE_UNBREAK(4, 1); break;
    KBTS_C1(BB): KBTS_LINE_UNBREAK(0, 0); break;

    KBTS_C1(GLea):
    KBTS_C1(GLnea):
    KBTS_C1(OPea):
    KBTS_C1(OPnea): KBTS_LINE_UNBREAK(3, 0); break;

    KBTS_C1(WJ): KBTS_LINE_UNBREAK(3, 0); KBTS_LINE_UNBREAK(3, 1); break;

    KBTS_C1(CLea):
    KBTS_C1(CLnea):
    KBTS_C1(CPea):
    KBTS_C1(CPnea):
    KBTS_C1(EXea):
    KBTS_C1(EXnea):
    KBTS_C1(SY): KBTS_LINE_UNBREAK(3, 1); break;

    KBTS_C1(IS): KBTS_LINE_UNBREAK(2, 1); break;

    KBTS_C1(SP): KBTS_LINE_UNBREAK(4, 1); KBTS_LINE_BREAK(2, 0); break;

    KBTS_C1(QU):   KBTS_LINE_UNBREAK(1, 1); KBTS_LINE_UNBREAK(1, 0); break;
    KBTS_C1(QUPi): KBTS_LINE_UNBREAK(1, 0); break;
    KBTS_C1(QUPf): KBTS_LINE_UNBREAK(1, 1); break;
    KBTS_C1(CB): KBTS_LINE_BREAK(1, 0); KBTS_LINE_BREAK(1, 1); break;

    KBTS_C1(BAnea):
    KBTS_C1(BAea):
    KBTS_C1(HH):
    KBTS_C1(HY):
    KBTS_C1(NSnea):
    KBTS_C1(NSea):
    KBTS_C1(INnea):
    KBTS_C1(INea):
    KBTS_LINE_UNBREAK(0, 1); break;
    }

    switch(LineBreakHistory & 0xFFFF)
    {
    KBTS_C2(CR, LF):   KBTS_LINE_UNBREAK(5, 1); break;
    KBTS_C2(ZW, SP):   KBTS_LINE_BREAK(4, 0); break;


    KBTS_C2(OPea, QUPi):
    KBTS_C2(GLea, QUPi):
    KBTS_C2(OPea, SP):
    KBTS_C2(OPnea,SP):
      KBTS_LINE_UNBREAK(3, 0);
      break;

    KBTS_C2(SOT, QUPi):
    KBTS_C2(BK, QUPi):
    KBTS_C2(CR, QUPi):
    KBTS_C2(LF, QUPi):
    KBTS_C2(NL, QUPi):
    KBTS_C2(SP, QUPi):
    KBTS_C2(ZW, QUPi):
    KBTS_C2(GLnea, QUPi):
    KBTS_C2(QU, QUPi):
    KBTS_C2(OPnea, QUPi):
      KBTS_LINE_UNBREAK(1, 1);
      KBTS_LINE_UNBREAK(1, 0);
      KBTS_LINE_UNBREAK(3, 0);
      break;

    KBTS_C2(QUPi, QUPi):
      KBTS_LINE_UNBREAK(3, 0);
      KBTS_LINE_UNBREAK(1, 2);
      KBTS_LINE_UNBREAK(1, 1);
      KBTS_LINE_UNBREAK(1, 0);
      break;

    KBTS_C2(QUPf, QUPi):
      KBTS_LINE_UNBREAK(1, 1);
      KBTS_LINE_UNBREAK(1, 0);
      KBTS_LINE_UNBREAK(3, 0);
      KBTS_LINE_UNBREAK(3, 2);
      KBTS_LINE_UNBREAK(1, 1);
      break;

    KBTS_C2(QUPf, GLnea):
      KBTS_LINE_UNBREAK(3, 2);
      KBTS_LINE_UNBREAK(3, 1);
      KBTS_LINE_UNBREAK(1, 1);
      break;

    KBTS_C2(QUPf, BK):
    KBTS_C2(QUPf, CR):
    KBTS_C2(QUPf, LF):
    KBTS_C2(QUPf, NL):
    KBTS_C2(QUPf, ZW):
    KBTS_C2(QUPf, WJ):
    KBTS_C2(QUPf, CLnea):
    KBTS_C2(QUPf, CPnea):
    KBTS_C2(QUPf, EXnea):
    KBTS_C2(QUPf, SY):
    KBTS_C2(QUPf, IS):
    KBTS_C2(QUPf, SP):
      KBTS_LINE_UNBREAK(3, 2);
      KBTS_LINE_UNBREAK(1, 1);
      break;

    KBTS_C2(QUPf, QUPf):
      KBTS_LINE_UNBREAK(3, 2);
      KBTS_LINE_UNBREAK(1, 1);
      KBTS_LINE_UNBREAK(1, 0);
      break;

    KBTS_C2(QUPf, QU):
      KBTS_LINE_UNBREAK(3, 2);
      KBTS_LINE_UNBREAK(1, 1);
      KBTS_LINE_UNBREAK(1, 0);
      break;

    KBTS_C2(QUPf, GLea):
      KBTS_LINE_UNBREAK(3, 2);
      KBTS_LINE_UNBREAK(3, 1);
      break;

    KBTS_C2(QUPf, CPea):
    KBTS_C2(QUPf, CLea):
    KBTS_C2(QUPf, EXea):
      KBTS_LINE_UNBREAK(3, 2);
      break;

    KBTS_C2(QUPi, QU):
      KBTS_LINE_UNBREAK(1, 1);
      KBTS_LINE_UNBREAK(1, 0);
      KBTS_LINE_UNBREAK(1, 2);
      break;

    KBTS_C2(QUPi, QUPf):
      KBTS_LINE_UNBREAK(1, 1);
      KBTS_LINE_UNBREAK(1, 0);
      KBTS_LINE_UNBREAK(1, 2);
      break;

    KBTS_C2(QUPi, GLnea):
      KBTS_LINE_UNBREAK(1, 2);
      KBTS_LINE_UNBREAK(3, 1);
      break;

    KBTS_C2(QUPi, Onea): KBTS_C2(QUPi, Ope): KBTS_C2(QUPi, BK): KBTS_C2(QUPi, CR): KBTS_C2(QUPi, LF): KBTS_C2(QUPi, NL): KBTS_C2(QUPi, SP): KBTS_C2(QUPi, ZW):
    KBTS_C2(QUPi, WJ): KBTS_C2(QUPi, CLnea): KBTS_C2(QUPi, CPnea): KBTS_C2(QUPi, EXnea): KBTS_C2(QUPi, SY): KBTS_C2(QUPi, BAnea):
    KBTS_C2(QUPi, OPnea): KBTS_C2(QUPi, IS): KBTS_C2(QUPi, NSnea): KBTS_C2(QUPi, B2): KBTS_C2(QUPi, CB):
    KBTS_C2(QUPi, HY): KBTS_C2(QUPi, HH): KBTS_C2(QUPi, INnea): KBTS_C2(QUPi, BB): KBTS_C2(QUPi, HL): KBTS_C2(QUPi, ALnea): KBTS_C2(QUPi, ALpe): KBTS_C2(QUPi, NU): KBTS_C2(QUPi, PRnea):
    KBTS_C2(QUPi, IDnea): KBTS_C2(QUPi, IDpe): KBTS_C2(QUPi, EBnea): KBTS_C2(QUPi, POnea): KBTS_C2(QUPi, JV): KBTS_C2(QUPi, JT): KBTS_C2(QUPi, AP): KBTS_C2(QUPi, AK):
    KBTS_C2(QUPi, DOTTED_CIRCLE): KBTS_C2(QUPi, AS): KBTS_C2(QUPi, VF): KBTS_C2(QUPi, VI): KBTS_C2(QUPi, RI):
      KBTS_LINE_UNBREAK(1, 2); break;


    KBTS_C2(QUPf, Onea): KBTS_C2(QUPf, Ope):
    KBTS_C2(QUPf, BAnea):
    KBTS_C2(QUPf, OPnea): KBTS_C2(QUPf, NSnea): KBTS_C2(QUPf, B2): KBTS_C2(QUPf, CB):
    KBTS_C2(QUPf, HY): KBTS_C2(QUPf, HH): KBTS_C2(QUPf, INnea): KBTS_C2(QUPf, BB): KBTS_C2(QUPf, HL): KBTS_C2(QUPf, ALnea): KBTS_C2(QUPf, ALpe): KBTS_C2(QUPf, NU): KBTS_C2(QUPf, PRnea):
    KBTS_C2(QUPf, IDnea): KBTS_C2(QUPf, IDpe): KBTS_C2(QUPf, EBnea): KBTS_C2(QUPf, POnea): KBTS_C2(QUPf, JV): KBTS_C2(QUPf, JT): KBTS_C2(QUPf, AP): KBTS_C2(QUPf, AK):
    KBTS_C2(QUPf, DOTTED_CIRCLE): KBTS_C2(QUPf, AS): KBTS_C2(QUPf, VF): KBTS_C2(QUPf, VI): KBTS_C2(QUPf, RI):
      KBTS_LINE_UNBREAK(1, 1); break;

    KBTS_C2(SOT, QU): KBTS_C2(SOT, QUPf):
    KBTS_C2(Onea, QU): KBTS_C2(Ope, QU): KBTS_C2(BK, QU): KBTS_C2(CR, QU): KBTS_C2(LF, QU): KBTS_C2(NL, QU): KBTS_C2(SP, QU): KBTS_C2(ZW, QU):
    KBTS_C2(WJ, QU): KBTS_C2(GLnea, QU): KBTS_C2(CLnea, QU): KBTS_C2(CPnea, QU): KBTS_C2(EXnea, QU): KBTS_C2(SY, QU): KBTS_C2(BAnea, QU):
    KBTS_C2(OPnea, QU): KBTS_C2(QU, QU): KBTS_C2(IS, QU): KBTS_C2(NSnea, QU): KBTS_C2(B2, QU): KBTS_C2(CB, QU):
    KBTS_C2(HY, QU): KBTS_C2(HH, QU): KBTS_C2(INnea, QU): KBTS_C2(BB, QU): KBTS_C2(HL, QU): KBTS_C2(ALnea, QU): KBTS_C2(ALpe, QU): KBTS_C2(NU, QU): KBTS_C2(PRnea, QU):
    KBTS_C2(IDnea, QU): KBTS_C2(IDpe, QU): KBTS_C2(EBnea, QU): KBTS_C2(POnea, QU): KBTS_C2(JV, QU): KBTS_C2(JT, QU): KBTS_C2(AP, QU): KBTS_C2(AK, QU):
    KBTS_C2(DOTTED_CIRCLE, QU): KBTS_C2(AS, QU): KBTS_C2(VF, QU): KBTS_C2(VI, QU): KBTS_C2(RI, QU):
    KBTS_C2(Onea, QUPi): KBTS_C2(Ope, QUPi):
    KBTS_C2(WJ, QUPi): KBTS_C2(CLnea, QUPi): KBTS_C2(CPnea, QUPi): KBTS_C2(EXnea, QUPi): KBTS_C2(SY, QUPi): KBTS_C2(BAnea, QUPi):
    KBTS_C2(IS, QUPi):
    KBTS_C2(NSnea, QUPi):
    KBTS_C2(B2, QUPi):
    KBTS_C2(CB, QUPi):
    KBTS_C2(HY, QUPi): KBTS_C2(HH, QUPi): KBTS_C2(INnea, QUPi): KBTS_C2(BB, QUPi): KBTS_C2(HL, QUPi): KBTS_C2(ALnea, QUPi): KBTS_C2(ALpe, QUPi): KBTS_C2(NU, QUPi): KBTS_C2(PRnea, QUPi):
    KBTS_C2(IDnea, QUPi): KBTS_C2(IDpe, QUPi): KBTS_C2(EBnea, QUPi): KBTS_C2(POnea, QUPi): KBTS_C2(JV, QUPi): KBTS_C2(JT, QUPi): KBTS_C2(AP, QUPi): KBTS_C2(AK, QUPi):
    KBTS_C2(DOTTED_CIRCLE, QUPi): KBTS_C2(AS, QUPi): KBTS_C2(VF, QUPi): KBTS_C2(VI, QUPi): KBTS_C2(RI, QUPi):
    KBTS_C2(Onea, QUPf): KBTS_C2(Ope, QUPf): KBTS_C2(BK, QUPf): KBTS_C2(CR, QUPf): KBTS_C2(LF, QUPf): KBTS_C2(NL, QUPf): KBTS_C2(SP, QUPf): KBTS_C2(ZW, QUPf):
    KBTS_C2(WJ, QUPf): KBTS_C2(GLnea, QUPf): KBTS_C2(CLnea, QUPf): KBTS_C2(CPnea, QUPf): KBTS_C2(EXnea, QUPf): KBTS_C2(SY, QUPf): KBTS_C2(BAnea, QUPf):
    KBTS_C2(OPnea, QUPf): KBTS_C2(QU, QUPf): KBTS_C2(IS, QUPf): KBTS_C2(NSnea, QUPf): KBTS_C2(B2, QUPf): KBTS_C2(CB, QUPf):
    KBTS_C2(HY, QUPf): KBTS_C2(HH, QUPf): KBTS_C2(INnea, QUPf): KBTS_C2(BB, QUPf): KBTS_C2(HL, QUPf): KBTS_C2(ALnea, QUPf): KBTS_C2(ALpe, QUPf): KBTS_C2(NU, QUPf): KBTS_C2(PRnea, QUPf):
    KBTS_C2(IDnea, QUPf): KBTS_C2(IDpe, QUPf): KBTS_C2(EBnea, QUPf): KBTS_C2(POnea, QUPf): KBTS_C2(JV, QUPf): KBTS_C2(JT, QUPf): KBTS_C2(AP, QUPf): KBTS_C2(AK, QUPf):
    KBTS_C2(DOTTED_CIRCLE, QUPf): KBTS_C2(AS, QUPf): KBTS_C2(VF, QUPf): KBTS_C2(VI, QUPf): KBTS_C2(RI, QUPf):
      KBTS_LINE_UNBREAK(1, 1); KBTS_LINE_UNBREAK(1, 0); break;

    KBTS_C2(HL, NU): KBTS_C2(ALnea, NU): KBTS_C2(ALpe, NU): KBTS_C2(ALea, NU): KBTS_C2(DOTTED_CIRCLE, NU):
    KBTS_C2(NU, ALnea): KBTS_C2(NU, ALpe): KBTS_C2(NU, ALea): KBTS_C2(NU, DOTTED_CIRCLE): KBTS_C2(NU, HL):
    KBTS_C2(PRnea, IDnea): KBTS_C2(PRnea, IDea): KBTS_C2(PRnea, IDpe): KBTS_C2(PRnea, EBea): KBTS_C2(PRnea, EBnea): KBTS_C2(PRnea, EM):
    KBTS_C2(PRea, IDnea): KBTS_C2(PRea, IDea): KBTS_C2(PRea, IDpe): KBTS_C2(PRea, EBea): KBTS_C2(PRea, EBnea): KBTS_C2(PRea, EM):
    KBTS_C2(IDnea, POea): KBTS_C2(IDnea, POnea): KBTS_C2(IDea, POea): KBTS_C2(IDea, POnea): KBTS_C2(IDpe, POea): KBTS_C2(IDpe, POnea):
    KBTS_C2(EBnea, POea): KBTS_C2(EBnea, POnea): KBTS_C2(EBea, POea): KBTS_C2(EBea, POnea): KBTS_C2(EM, POea): KBTS_C2(EM, POnea):
    KBTS_C2(PRea, ALea): KBTS_C2(PRea, ALnea): KBTS_C2(PRea, ALpe): KBTS_C2(PRea, DOTTED_CIRCLE): KBTS_C2(PRea, HL):
    KBTS_C2(PRnea, ALea): KBTS_C2(PRnea, ALnea): KBTS_C2(PRnea, ALpe): KBTS_C2(PRnea, DOTTED_CIRCLE): KBTS_C2(PRnea, HL):
    KBTS_C2(POea, ALea): KBTS_C2(POea, ALnea): KBTS_C2(POea, ALpe): KBTS_C2(POea, DOTTED_CIRCLE): KBTS_C2(POea, HL):
    KBTS_C2(POnea, ALea): KBTS_C2(POnea, ALnea): KBTS_C2(POnea, ALpe): KBTS_C2(POnea, DOTTED_CIRCLE): KBTS_C2(POnea, HL):
    KBTS_C2(ALea, PRea): KBTS_C2(ALea, PRnea): KBTS_C2(ALea, POea): KBTS_C2(ALea, POnea):
    KBTS_C2(ALnea, PRea): KBTS_C2(ALpe, PRea): KBTS_C2(ALnea, PRnea): KBTS_C2(ALpe, PRnea): KBTS_C2(ALnea, POea): KBTS_C2(ALpe, POea): KBTS_C2(ALnea, POnea): KBTS_C2(ALpe, POnea):
    KBTS_C2(DOTTED_CIRCLE, PRea): KBTS_C2(DOTTED_CIRCLE, PRnea): KBTS_C2(DOTTED_CIRCLE, POea): KBTS_C2(DOTTED_CIRCLE, POnea):
    KBTS_C2(HL, PRea): KBTS_C2(HL, PRnea): KBTS_C2(HL, POea): KBTS_C2(HL, POnea):
    KBTS_C2(NU, POea): KBTS_C2(NU, POnea): KBTS_C2(NU, PRea): KBTS_C2(NU, PRnea): KBTS_C2(NU, NU):
    KBTS_C2(POea, NU): KBTS_C2(POnea, NU): KBTS_C2(PRea, NU): KBTS_C2(PRnea, NU):
    KBTS_C2(SY, HL):
    KBTS_C2(JL, JL): KBTS_C2(JL, JV): KBTS_C2(JL, H2): KBTS_C2(JL, H3):
    KBTS_C2(JV, JV): KBTS_C2(JV, JT): KBTS_C2(H2, JV): KBTS_C2(H2, JT):
    KBTS_C2(JT, JT): KBTS_C2(H3, JT):
    KBTS_C2(JL, POea): KBTS_C2(JL, POnea): KBTS_C2(JV, POea): KBTS_C2(JV, POnea): KBTS_C2(JT, POea): KBTS_C2(JT, POnea):
    KBTS_C2(H2, POea): KBTS_C2(H2, POnea): KBTS_C2(H3, POea): KBTS_C2(H3, POnea):
    KBTS_C2(PRea, JL): KBTS_C2(PRea, JV): KBTS_C2(PRea, JT): KBTS_C2(PRea, H2): KBTS_C2(PRea, H3):
    KBTS_C2(PRnea, JL): KBTS_C2(PRnea, JV): KBTS_C2(PRnea, JT): KBTS_C2(PRnea, H2): KBTS_C2(PRnea, H3):
    KBTS_C2(ALea, ALea): KBTS_C2(ALea, ALnea): KBTS_C2(ALea, ALpe): KBTS_C2(ALea, DOTTED_CIRCLE): KBTS_C2(ALea, HL):
    KBTS_C2(ALnea, ALea): KBTS_C2(ALpe, ALea): KBTS_C2(ALnea, ALnea): KBTS_C2(ALpe, ALnea): KBTS_C2(ALnea, ALpe): KBTS_C2(ALpe, ALpe): KBTS_C2(ALnea, DOTTED_CIRCLE): KBTS_C2(ALpe, DOTTED_CIRCLE): KBTS_C2(ALnea, HL): KBTS_C2(ALpe, HL):
    KBTS_C2(DOTTED_CIRCLE, ALea): KBTS_C2(DOTTED_CIRCLE, ALnea): KBTS_C2(DOTTED_CIRCLE, ALpe): KBTS_C2(DOTTED_CIRCLE, DOTTED_CIRCLE): KBTS_C2(DOTTED_CIRCLE, HL):
    KBTS_C2(HL, ALea): KBTS_C2(HL, ALnea): KBTS_C2(HL, ALpe): KBTS_C2(HL, DOTTED_CIRCLE): KBTS_C2(HL, HL):
    KBTS_C2(AP, AK): KBTS_C2(AP, DOTTED_CIRCLE): KBTS_C2(AP, AS):
    KBTS_C2(AK, VF): KBTS_C2(AK, VI): KBTS_C2(DOTTED_CIRCLE, VF): KBTS_C2(DOTTED_CIRCLE, VI): KBTS_C2(AS, VF): KBTS_C2(AS, VI):
    KBTS_C2(IS, ALea): KBTS_C2(IS, ALnea): KBTS_C2(IS, ALpe): KBTS_C2(IS, DOTTED_CIRCLE): KBTS_C2(IS, HL):
    KBTS_C2(ALea, OPnea): KBTS_C2(ALnea, OPnea): KBTS_C2(ALpe, OPnea): KBTS_C2(DOTTED_CIRCLE, OPnea): KBTS_C2(HL, OPnea): KBTS_C2(NU, OPnea):
    KBTS_C2(CPnea, ALea): KBTS_C2(CPnea, ALnea): KBTS_C2(CPnea, ALpe): KBTS_C2(CPnea, DOTTED_CIRCLE): KBTS_C2(CPnea, HL): KBTS_C2(CPnea, NU):
    KBTS_C2(EBea, EM): KBTS_C2(EBnea, EM): KBTS_C2(Ope, EM): KBTS_C2(IDpe, EM): KBTS_C2(ALpe, EM):
    KBTS_C2(HY, NU): KBTS_C2(IS, NU):
      KBTS_LINE_UNBREAK(0, 1); break;

    KBTS_C2(Oea, GLea):KBTS_C2(Oea, GLnea):
    KBTS_C2(Onea, GLea):KBTS_C2(Onea, GLnea):
    KBTS_C2(Ope, GLea):KBTS_C2(Ope, GLnea):
    KBTS_C2(BK, GLea):KBTS_C2(BK, GLnea):
    KBTS_C2(CR, GLea):KBTS_C2(CR, GLnea):
    KBTS_C2(LF, GLea):KBTS_C2(LF, GLnea):
    KBTS_C2(NL, GLea):KBTS_C2(NL, GLnea):
    KBTS_C2(ZW, GLea):KBTS_C2(ZW, GLnea):
    KBTS_C2(WJ, GLea):KBTS_C2(WJ, GLnea):
    KBTS_C2(GLea, GLea):KBTS_C2(GLea, GLnea):
    KBTS_C2(GLnea, GLea):KBTS_C2(GLnea, GLnea):
    KBTS_C2(CLea, GLea):KBTS_C2(CLea, GLnea):
    KBTS_C2(CLnea, GLea):KBTS_C2(CLnea, GLnea):
    KBTS_C2(CPea, GLea):KBTS_C2(CPea, GLnea):
    KBTS_C2(CPnea, GLea):KBTS_C2(CPnea, GLnea):
    KBTS_C2(EXea, GLea):KBTS_C2(EXea, GLnea):
    KBTS_C2(EXnea, GLea):KBTS_C2(EXnea, GLnea):
    KBTS_C2(SY, GLea):KBTS_C2(SY, GLnea):
    KBTS_C2(BAea, GLea):KBTS_C2(BAea, GLnea):
    KBTS_C2(BAnea, GLea):KBTS_C2(BAnea, GLnea):
    KBTS_C2(OPea, GLea):KBTS_C2(OPea, GLnea):
    KBTS_C2(OPnea, GLea):KBTS_C2(OPnea, GLnea):
    KBTS_C2(QU, GLea):KBTS_C2(QU, GLnea):
    KBTS_C2(QUPi, GLea):
    KBTS_C2(IS, GLea):KBTS_C2(IS, GLnea):
    KBTS_C2(NSea, GLea):KBTS_C2(NSea, GLnea):
    KBTS_C2(NSnea, GLea):KBTS_C2(NSnea, GLnea):
    KBTS_C2(B2, GLea):KBTS_C2(B2, GLnea):
    KBTS_C2(CB, GLea):KBTS_C2(CB, GLnea):
    KBTS_C2(INea, GLea):KBTS_C2(INea, GLnea):
    KBTS_C2(INnea, GLea):KBTS_C2(INnea, GLnea):
    KBTS_C2(BB, GLea):KBTS_C2(BB, GLnea):
    KBTS_C2(HL, GLea):KBTS_C2(HL, GLnea):
    KBTS_C2(ALea, GLea):KBTS_C2(ALea, GLnea):
    KBTS_C2(ALnea, GLea):KBTS_C2(ALnea, GLnea):
    KBTS_C2(ALpe, GLea):KBTS_C2(ALpe, GLnea):
    KBTS_C2(NU, GLea):KBTS_C2(NU, GLnea):
    KBTS_C2(PRea, GLea):KBTS_C2(PRea, GLnea):
    KBTS_C2(PRnea, GLea):KBTS_C2(PRnea, GLnea):
    KBTS_C2(IDea, GLea):KBTS_C2(IDea, GLnea):
    KBTS_C2(IDnea, GLea):KBTS_C2(IDnea, GLnea):
    KBTS_C2(IDpe, GLea):KBTS_C2(IDpe, GLnea):
    KBTS_C2(EBea, GLea):KBTS_C2(EBea, GLnea):
    KBTS_C2(EBnea, GLea):KBTS_C2(EBnea, GLnea):
    KBTS_C2(EM, GLea):KBTS_C2(EM, GLnea):
    KBTS_C2(POea, GLea):KBTS_C2(POea, GLnea):
    KBTS_C2(POnea, GLea):KBTS_C2(POnea, GLnea):
    KBTS_C2(JL, GLea):KBTS_C2(JL, GLnea):
    KBTS_C2(JV, GLea):KBTS_C2(JV, GLnea):
    KBTS_C2(JT, GLea):KBTS_C2(JT, GLnea):
    KBTS_C2(H2, GLea):KBTS_C2(H2, GLnea):
    KBTS_C2(H3, GLea):KBTS_C2(H3, GLnea):
    KBTS_C2(AP, GLea):KBTS_C2(AP, GLnea):
    KBTS_C2(AK, GLea):KBTS_C2(AK, GLnea):
    KBTS_C2(DOTTED_CIRCLE, GLea):KBTS_C2(DOTTED_CIRCLE, GLnea):
    KBTS_C2(AS, GLea):KBTS_C2(AS, GLnea):
    KBTS_C2(VF, GLea):KBTS_C2(VF, GLnea):
    KBTS_C2(VI, GLea):KBTS_C2(VI, GLnea):
    KBTS_C2(RI, GLea):KBTS_C2(RI, GLnea):
      KBTS_LINE_UNBREAK(3, 1); break;


    KBTS_C2(CLea, NSnea): KBTS_C2(CLea, NSea): KBTS_C2(CLnea, NSnea): KBTS_C2(CLnea, NSea):
    KBTS_C2(CPea, NSnea): KBTS_C2(CPea, NSea): KBTS_C2(CPnea, NSnea): KBTS_C2(CPnea, NSea):
    KBTS_C2(B2, B2):
      KBTS_LINE_UNBREAK(2, 1); break;

    KBTS_C2(RI, RI): // (RI RI)* RI x RI
      KBTS_LINE_UNBREAK(0, 1);
      LineBreakHistory = 0;
      break;
    }

    switch(LineBreakHistory & 0xFFFFFF)
    {
    KBTS_C3(SOT, QUPi, SP): KBTS_C3(BK, QUPi, SP): KBTS_C3(CR, QUPi, SP): KBTS_C3(LF, QUPi, SP): KBTS_C3(NL, QUPi, SP): KBTS_C3(OPea, QUPi, SP): KBTS_C3(OPnea, QUPi, SP):
    KBTS_C3(SP, QUPi, SP): KBTS_C3(ZW, QUPi, SP): KBTS_C3(QU, QUPi, SP): KBTS_C3(QUPi, QUPi, SP): KBTS_C3(QUPf, QUPi, SP): KBTS_C3(GLea, QUPi, SP): KBTS_C3(GLnea, QUPi, SP):
      KBTS_LINE_UNBREAK(3, 0); break;

    KBTS_C3(SP, IS, NU):
      KBTS_LINE_BREAK(3, 2); break;

    KBTS_C3(CLea, SP, NSnea): KBTS_C3(CLea, SP, NSea): KBTS_C3(CLnea, SP, NSnea): KBTS_C3(CLnea, SP, NSea):
    KBTS_C3(CPea, SP, NSnea): KBTS_C3(CPea, SP, NSea): KBTS_C3(CPnea, SP, NSnea): KBTS_C3(CPnea, SP, NSea):
    KBTS_C3(B2, SP, B2):
      KBTS_LINE_UNBREAK(2, 1); break;

    KBTS_C3(SOT, HY, ALnea): KBTS_C3(SOT, HY, ALpe): KBTS_C3(SOT, HY, ALea): KBTS_C3(SOT, HY, DOTTED_CIRCLE): KBTS_C3(SOT, HH, ALnea): KBTS_C3(SOT, HH, ALpe): KBTS_C3(SOT, HH, ALea): KBTS_C3(SOT, HH, DOTTED_CIRCLE): KBTS_C3(SOT, HY, HL): KBTS_C3(SOT, HH, HL):
    KBTS_C3(BK, HY, ALnea): KBTS_C3(BK, HY, ALpe): KBTS_C3(BK, HY, ALea): KBTS_C3(BK, HY, DOTTED_CIRCLE): KBTS_C3(BK, HH, ALnea): KBTS_C3(BK, HH, ALpe): KBTS_C3(BK, HH, ALea): KBTS_C3(BK, HH, DOTTED_CIRCLE): KBTS_C3(BK, HY, HL): KBTS_C3(BK, HH, HL):
    KBTS_C3(LF, HY, ALnea): KBTS_C3(LF, HY, ALpe): KBTS_C3(LF, HY, ALea): KBTS_C3(LF, HY, DOTTED_CIRCLE): KBTS_C3(LF, HH, ALnea): KBTS_C3(LF, HH, ALpe): KBTS_C3(LF, HH, ALea): KBTS_C3(LF, HH, DOTTED_CIRCLE): KBTS_C3(LF, HY, HL): KBTS_C3(LF, HH, HL):
    KBTS_C3(NL, HY, ALnea): KBTS_C3(NL, HY, ALpe): KBTS_C3(NL, HY, ALea): KBTS_C3(NL, HY, DOTTED_CIRCLE): KBTS_C3(NL, HH, ALnea): KBTS_C3(NL, HH, ALpe): KBTS_C3(NL, HH, ALea): KBTS_C3(NL, HH, DOTTED_CIRCLE): KBTS_C3(NL, HY, HL): KBTS_C3(NL, HH, HL):
    KBTS_C3(CR, HY, ALnea): KBTS_C3(CR, HY, ALpe): KBTS_C3(CR, HY, ALea): KBTS_C3(CR, HY, DOTTED_CIRCLE): KBTS_C3(CR, HH, ALnea): KBTS_C3(CR, HH, ALpe): KBTS_C3(CR, HH, ALea): KBTS_C3(CR, HH, DOTTED_CIRCLE): KBTS_C3(CR, HY, HL): KBTS_C3(CR, HH, HL):
    KBTS_C3(SP, HY, ALnea): KBTS_C3(SP, HY, ALpe): KBTS_C3(SP, HY, ALea): KBTS_C3(SP, HY, DOTTED_CIRCLE): KBTS_C3(SP, HH, ALnea): KBTS_C3(SP, HH, ALpe): KBTS_C3(SP, HH, ALea): KBTS_C3(SP, HH, DOTTED_CIRCLE): KBTS_C3(SP, HY, HL): KBTS_C3(SP, HH, HL):
    KBTS_C3(ZW, HY, ALnea): KBTS_C3(ZW, HY, ALpe): KBTS_C3(ZW, HY, ALea): KBTS_C3(ZW, HY, DOTTED_CIRCLE): KBTS_C3(ZW, HH, ALnea): KBTS_C3(ZW, HH, ALpe): KBTS_C3(ZW, HH, ALea): KBTS_C3(ZW, HH, DOTTED_CIRCLE): KBTS_C3(ZW, HY, HL): KBTS_C3(ZW, HH, HL):
    KBTS_C3(CB, HY, ALnea): KBTS_C3(CB, HY, ALpe): KBTS_C3(CB, HY, ALea): KBTS_C3(CB, HY, DOTTED_CIRCLE): KBTS_C3(CB, HH, ALnea): KBTS_C3(CB, HH, ALpe): KBTS_C3(CB, HH, ALea): KBTS_C3(CB, HH, DOTTED_CIRCLE): KBTS_C3(CB, HY, HL): KBTS_C3(CB, HH, HL):
    KBTS_C3(GLnea, HY, ALnea): KBTS_C3(GLnea, HY, ALpe): KBTS_C3(GLnea, HY, ALea): KBTS_C3(GLnea, HY, DOTTED_CIRCLE): KBTS_C3(GLnea, HH, ALnea): KBTS_C3(GLnea, HH, ALpe): KBTS_C3(GLnea, HH, ALea): KBTS_C3(GLnea, HH, DOTTED_CIRCLE): KBTS_C3(GLnea, HY, HL): KBTS_C3(GLnea, HH, HL):
    KBTS_C3(GLea, HY, ALnea): KBTS_C3(GLea, HY, ALpe): KBTS_C3(GLea, HY, ALea): KBTS_C3(GLea, HY, DOTTED_CIRCLE): KBTS_C3(GLea, HH, ALnea): KBTS_C3(GLea, HH, ALpe): KBTS_C3(GLea, HH, ALea): KBTS_C3(GLea, HH, DOTTED_CIRCLE): KBTS_C3(GLea, HY, HL): KBTS_C3(GLea, HH, HL):
    KBTS_C3(NU, SY, POea): KBTS_C3(NU, SY, POnea): KBTS_C3(NU, SY, PRea): KBTS_C3(NU, SY, PRnea): KBTS_C3(NU, SY, NU):
    KBTS_C3(NU, IS, POea): KBTS_C3(NU, IS, POnea): KBTS_C3(NU, IS, PRea): KBTS_C3(NU, IS, PRnea): KBTS_C3(NU, IS, NU):
    KBTS_C3(NU, CLea, POea): KBTS_C3(NU, CLea, POnea): KBTS_C3(NU, CLea, PRea): KBTS_C3(NU, CLea, PRnea):
    KBTS_C3(NU, CLnea, POea): KBTS_C3(NU, CLnea, POnea): KBTS_C3(NU, CLnea, PRea): KBTS_C3(NU, CLnea, PRnea):
    KBTS_C3(NU, CPea, POea): KBTS_C3(NU, CPea, POnea): KBTS_C3(NU, CPea, PRea): KBTS_C3(NU, CPea, PRnea):
    KBTS_C3(NU, CPnea, POea): KBTS_C3(NU, CPnea, POnea): KBTS_C3(NU, CPnea, PRea): KBTS_C3(NU, CPnea, PRnea):
    KBTS_C3(AK, VI, AK): KBTS_C3(AK, VI, DOTTED_CIRCLE): KBTS_C3(DOTTED_CIRCLE, VI, AK): KBTS_C3(DOTTED_CIRCLE, VI, DOTTED_CIRCLE): KBTS_C3(AS, VI, AK): KBTS_C3(AS, VI, DOTTED_CIRCLE):
      KBTS_LINE_UNBREAK(0, 1); break;

    KBTS_C3(POea, OPea, NU): KBTS_C3(POea, OPnea, NU): KBTS_C3(POnea, OPea, NU): KBTS_C3(POnea, OPnea, NU):
    KBTS_C3(PRea, OPea, NU): KBTS_C3(PRea, OPnea, NU): KBTS_C3(PRnea, OPea, NU): KBTS_C3(PRnea, OPnea, NU):
      KBTS_LINE_UNBREAK(0, 2); break;

    KBTS_C3(AK, AK, VF): KBTS_C3(AK, DOTTED_CIRCLE, VF): KBTS_C3(AK, AS, VF):
    KBTS_C3(DOTTED_CIRCLE, AK, VF): KBTS_C3(DOTTED_CIRCLE, DOTTED_CIRCLE, VF): KBTS_C3(DOTTED_CIRCLE, AS, VF):
    KBTS_C3(AS, AK, VF): KBTS_C3(AS, DOTTED_CIRCLE, VF): KBTS_C3(AS, AS, VF):
      KBTS_LINE_UNBREAK(0, 2); break;

    KBTS_C3(HL, HH, Oea): KBTS_C3(HL, HH, Onea): KBTS_C3(HL, HH, Ope): KBTS_C3(HL, HH, BK): KBTS_C3(HL, HH, CR): KBTS_C3(HL, HH, LF):
    KBTS_C3(HL, HH, NL): KBTS_C3(HL, HH, SP): KBTS_C3(HL, HH, ZW): KBTS_C3(HL, HH, WJ): KBTS_C3(HL, HH, GLea): KBTS_C3(HL, HH, GLnea):
    KBTS_C3(HL, HH, CLea): KBTS_C3(HL, HH, CLnea): KBTS_C3(HL, HH, CPea): KBTS_C3(HL, HH, CPnea): KBTS_C3(HL, HH, EXea): KBTS_C3(HL, HH, EXnea):
    KBTS_C3(HL, HH, SY): KBTS_C3(HL, HH, BAea): KBTS_C3(HL, HH, BAnea): KBTS_C3(HL, HH, OPea): KBTS_C3(HL, HH, OPnea): KBTS_C3(HL, HH, QU):
    KBTS_C3(HL, HH, QUPi): KBTS_C3(HL, HH, QUPf): KBTS_C3(HL, HH, IS): KBTS_C3(HL, HH, NSea): KBTS_C3(HL, HH, NSnea): KBTS_C3(HL, HH, B2):
    KBTS_C3(HL, HH, CB): KBTS_C3(HL, HH, HY): KBTS_C3(HL, HH, HH): KBTS_C3(HL, HH, INea): KBTS_C3(HL, HH, INnea): KBTS_C3(HL, HH, BB):
    KBTS_C3(HL, HH, ALea): KBTS_C3(HL, HH, ALnea): KBTS_C3(HL, HH, ALpe): KBTS_C3(HL, HH, NU): KBTS_C3(HL, HH, PRea): KBTS_C3(HL, HH, PRnea): KBTS_C3(HL, HH, IDea):
    KBTS_C3(HL, HH, IDnea): KBTS_C3(HL, HH, IDpe): KBTS_C3(HL, HH, EBea): KBTS_C3(HL, HH, EBnea): KBTS_C3(HL, HH, EM): KBTS_C3(HL, HH, POea):
    KBTS_C3(HL, HH, POnea): KBTS_C3(HL, HH, JL): KBTS_C3(HL, HH, JV): KBTS_C3(HL, HH, JT): KBTS_C3(HL, HH, H2): KBTS_C3(HL, HH, H3):
    KBTS_C3(HL, HH, AP): KBTS_C3(HL, HH, AK): KBTS_C3(HL, HH, DOTTED_CIRCLE): KBTS_C3(HL, HH, AS): KBTS_C3(HL, HH, VF): KBTS_C3(HL, HH, VI): KBTS_C3(HL, HH, RI):
    KBTS_C3(HL, HY, Oea): KBTS_C3(HL, HY, Onea): KBTS_C3(HL, HY, Ope): KBTS_C3(HL, HY, BK): KBTS_C3(HL, HY, CR): KBTS_C3(HL, HY, LF):
    KBTS_C3(HL, HY, NL): KBTS_C3(HL, HY, SP): KBTS_C3(HL, HY, ZW): KBTS_C3(HL, HY, WJ): KBTS_C3(HL, HY, GLea): KBTS_C3(HL, HY, GLnea):
    KBTS_C3(HL, HY, CLea): KBTS_C3(HL, HY, CLnea): KBTS_C3(HL, HY, CPea): KBTS_C3(HL, HY, CPnea): KBTS_C3(HL, HY, EXea): KBTS_C3(HL, HY, EXnea):
    KBTS_C3(HL, HY, SY): KBTS_C3(HL, HY, BAea): KBTS_C3(HL, HY, BAnea): KBTS_C3(HL, HY, OPea): KBTS_C3(HL, HY, OPnea): KBTS_C3(HL, HY, QU):
    KBTS_C3(HL, HY, QUPi): KBTS_C3(HL, HY, QUPf): KBTS_C3(HL, HY, IS): KBTS_C3(HL, HY, NSea): KBTS_C3(HL, HY, NSnea): KBTS_C3(HL, HY, B2):
    KBTS_C3(HL, HY, CB): KBTS_C3(HL, HY, HY): KBTS_C3(HL, HY, HH): KBTS_C3(HL, HY, INea): KBTS_C3(HL, HY, INnea): KBTS_C3(HL, HY, BB):
    KBTS_C3(HL, HY, ALea): KBTS_C3(HL, HY, ALnea): KBTS_C3(HL, HY, ALpe): KBTS_C3(HL, HY, NU): KBTS_C3(HL, HY, PRea): KBTS_C3(HL, HY, PRnea): KBTS_C3(HL, HY, IDea):
    KBTS_C3(HL, HY, IDnea): KBTS_C3(HL, HY, IDpe): KBTS_C3(HL, HY, EBea): KBTS_C3(HL, HY, EBnea): KBTS_C3(HL, HY, EM): KBTS_C3(HL, HY, POea):
    KBTS_C3(HL, HY, POnea): KBTS_C3(HL, HY, JL): KBTS_C3(HL, HY, JV): KBTS_C3(HL, HY, JT): KBTS_C3(HL, HY, H2): KBTS_C3(HL, HY, H3):
    KBTS_C3(HL, HY, AP): KBTS_C3(HL, HY, AK): KBTS_C3(HL, HY, DOTTED_CIRCLE): KBTS_C3(HL, HY, AS): KBTS_C3(HL, HY, VF): KBTS_C3(HL, HY, VI): KBTS_C3(HL, HY, RI):
      KBTS_LINE_UNBREAK(0, 1); break;
    }

    switch(LineBreakHistory)
    {
    KBTS_C4(NU, SY, CLnea, POnea): KBTS_C4(NU, SY, CLnea, POea): KBTS_C4(NU, SY, CLnea, PRnea): KBTS_C4(NU, SY, CLnea, PRea):
    KBTS_C4(NU, SY, CLea, POnea): KBTS_C4(NU, SY, CLea, POea): KBTS_C4(NU, SY, CLea, PRnea): KBTS_C4(NU, SY, CLea, PRea):
    KBTS_C4(NU, SY, CPnea, POnea): KBTS_C4(NU, SY, CPnea, POea): KBTS_C4(NU, SY, CPnea, PRnea): KBTS_C4(NU, SY, CPnea, PRea):
    KBTS_C4(NU, SY, CPea, POnea): KBTS_C4(NU, SY, CPea, POea): KBTS_C4(NU, SY, CPea, PRnea): KBTS_C4(NU, SY, CPea, PRea):
    KBTS_C4(NU, IS, CLnea, POnea): KBTS_C4(NU, IS, CLnea, POea): KBTS_C4(NU, IS, CLnea, PRnea): KBTS_C4(NU, IS, CLnea, PRea):
    KBTS_C4(NU, IS, CLea, POnea): KBTS_C4(NU, IS, CLea, POea): KBTS_C4(NU, IS, CLea, PRnea): KBTS_C4(NU, IS, CLea, PRea):
    KBTS_C4(NU, IS, CPnea, POnea): KBTS_C4(NU, IS, CPnea, POea): KBTS_C4(NU, IS, CPnea, PRnea): KBTS_C4(NU, IS, CPnea, PRea):
    KBTS_C4(NU, IS, CPea, POnea): KBTS_C4(NU, IS, CPea, POea): KBTS_C4(NU, IS, CPea, PRnea): KBTS_C4(NU, IS, CPea, PRea):
      KBTS_LINE_UNBREAK(0, 1); break;

    KBTS_C4(POea, OPea, IS, NU): KBTS_C4(POea, OPnea, IS, NU): KBTS_C4(POnea, OPea, IS, NU): KBTS_C4(POnea, OPnea, IS, NU):
    KBTS_C4(PRea, OPea, IS, NU): KBTS_C4(PRea, OPnea, IS, NU): KBTS_C4(PRnea, OPea, IS, NU): KBTS_C4(PRnea, OPnea, IS, NU):
      KBTS_LINE_UNBREAK(0, 3); break;
    }

    if(StartOfText)
    {
      // Never break lines.
      KBTS_LINE_UNBREAK(5, 1);
      // Always break graphemes.
      KBTS_BREAK(KBTS_BREAK_FLAG_GRAPHEME, 1);
    }

    #undef KBTS_C1
    #undef KBTS_C2
    #undef KBTS_C3
    #undef KBTS_C4
    #undef KBTS_REQUIRED_LINE_BREAK
    #undef KBTS_LINE_BREAK
    #undef KBTS_LINE_UNBREAK

    {
      kbts_u64 EffectiveLineBreaks = LineBreaks & ~(LineUnbreaks | LineUnbreaksAsync);

      kbts__DoLineBreak(State, PositionOffset3 + LineBreak3PositionOffset, EffectiveLineBreaks >> 48);
      if(EndOfText)
      {
        kbts__DoLineBreak(State, PositionOffset2 + LineBreak2PositionOffset, EffectiveLineBreaks >> 32);
        { // @Cleanup: This is the same flag code as DoLineBreak, but we want to use FlagState buffering for this.
          // The only places where we want to manually call DoBreak is for asynchronous/buffered guys.
          kbts_u8 FlushedLineFlags = 0;
          if((EffectiveLineBreaks >> 16) & KBTS__LINE_BREAK_ALLOWED_MASK) FlushedLineFlags |= KBTS_BREAK_FLAG_LINE_SOFT;
          if((EffectiveLineBreaks >> 16) & KBTS__LINE_BREAK_REQUIRED_MASK) FlushedLineFlags |= KBTS_BREAK_FLAG_LINE_HARD;

          KBTS_BREAK(FlushedLineFlags, 1);
        }
        // Lines are never broken after the end of text.
      }
    }

    State->LineBreaks = LineBreaks;
    State->LineUnbreaks = LineUnbreaks;
    State->LineBreak2PositionOffset = 0;
    State->LineBreak3PositionOffset = LineBreak2PositionOffset;
    State->LastLineBreakClass = LineBreakClass;
    State->LineBreakHistory = LineBreakHistory;

    if(0)
    {
      LineBreakAbsorbCharacter:;
      // The buffered positions lag behind the current codepoint, so we have to step them
      // by the increments of the codepoints they lag by, not by PositionIncrement.
      // Increments do not have to be uniform, so these can differ.
      State->LineBreak2PositionOffset += PositionOffset2;
      State->LineBreak3PositionOffset += (kbts_s16)(PositionOffset3 - PositionOffset2);
    }

    // This always gets updated.
    State->LineUnbreaksAsync = LineUnbreaksAsync;
  }

  // Script breaking.
  if(EndOfText)
  {
    FlushFlags |= KBTS__BREAK_FLUSH_FLAG_SCRIPT;
  }

  if(CodepointScriptCount < 2)
  {
    // We special case this entire path because, supposedly, this is the common case.
    kbts_u8 CodepointScript = (kbts_u8)CodepointScriptOffset;

    if((CodepointScript == KBTS_SCRIPT_DONT_KNOW) ||
       (CodepointScript == KBTS_SCRIPT_DEFAULT) ||
       (CodepointScript == KBTS_SCRIPT_DEFAULT2))
    {
      // Nothing to do.
    }
    else
    {
      kbts_u32 ScriptSetMatch = 0;
      KBTS__FOR(ScriptIndex, 0, ScriptCount)
      {
        ScriptSetMatch |= (ScriptSet[ScriptIndex] == CodepointScript);
      }

      if(!ScriptSetMatch)
      {
        FlushFlags |= KBTS__BREAK_FLUSH_FLAG_SCRIPT;
      }

      ScriptCount = 1;
      ScriptSet[0] = CodepointScript;
    }
  }
  else
  {
    // Refine the script set.
    kbts_un NewScriptCount = 0;

    {
      kbts_un CodepointScriptIndex = 0;
      kbts_un ScriptIndex = 0;

      while((ScriptIndex < ScriptCount) &&
            (CodepointScriptIndex < CodepointScriptCount))
      {
        kbts_u8 CodepointScript = CodepointScripts[CodepointScriptIndex];
        kbts_u8 Script = ScriptSet[ScriptIndex];

        if(CodepointScript < Script)
        {
          CodepointScriptIndex += 1;
        }
        else if(Script < CodepointScript)
        {
          ScriptIndex += 1;
        }
        else
        {
          ScriptSet[NewScriptCount++] = Script;

          CodepointScriptIndex += 1;
          ScriptIndex += 1;
        }
      }
    }

    if(!NewScriptCount)
    {
      FlushFlags |= KBTS__BREAK_FLUSH_FLAG_SCRIPT;

      KBTS__FOR(CodepointScriptIndex, 0, CodepointScriptCount)
      {
        ScriptSet[CodepointScriptIndex] = CodepointScripts[CodepointScriptIndex];
      }
      ScriptCount = (kbts_u32)CodepointScriptCount;
    }
    else
    {
      ScriptCount = (kbts_u32)NewScriptCount;
    }
  }

  // Direction breaking.
  if(EndOfText)
  {
    BidirectionalClass = KBTS_UNICODE_BIDIRECTIONAL_CLASS_NI;
  }

  if(BidirectionalClass != KBTS_UNICODE_BIDIRECTIONAL_CLASS_BN) // Formatting characters should be ignored.
  {
    switch(BidirectionalClass)
    {
    case KBTS_UNICODE_BIDIRECTIONAL_CLASS_NSM: BidirectionalClass = Bidirectional1; break;

    case KBTS_UNICODE_BIDIRECTIONAL_CLASS_L:
      Flags &= ~(KBTS_BREAK_STATE_FLAG_SAW_R_AFTER_L | KBTS_BREAK_STATE_FLAG_SAW_AL_AFTER_LR);
      break;

    case KBTS_UNICODE_BIDIRECTIONAL_CLASS_R:
      Flags |= KBTS_BREAK_STATE_FLAG_SAW_R_AFTER_L;
      Flags &= ~KBTS_BREAK_STATE_FLAG_SAW_AL_AFTER_LR;
      break;

    case KBTS_UNICODE_BIDIRECTIONAL_CLASS_AL:
      // Rule W3 occurs before W7, so we treat AL as R for the purposes of rule W7.
      Flags |= (KBTS_BREAK_STATE_FLAG_SAW_AL_AFTER_LR | KBTS_BREAK_STATE_FLAG_SAW_R_AFTER_L);
      BidirectionalClass = KBTS_UNICODE_BIDIRECTIONAL_CLASS_R;
      break;

    case KBTS_UNICODE_BIDIRECTIONAL_CLASS_EN:
      if(Flags & KBTS_BREAK_STATE_FLAG_SAW_AL_AFTER_LR)
      {
        BidirectionalClass = KBTS_UNICODE_BIDIRECTIONAL_CLASS_AN;
        goto CaseAn;
      }
      if((Bidirectional2 == KBTS_UNICODE_BIDIRECTIONAL_CLASS_EN) &&
         ((Bidirectional1 == KBTS_UNICODE_BIDIRECTIONAL_CLASS_ES) ||
          (Bidirectional1 == KBTS_UNICODE_BIDIRECTIONAL_CLASS_CS)))
      {
        Bidirectional1 = KBTS_UNICODE_BIDIRECTIONAL_CLASS_EN;
      }

      // We test State->ParagraphDirection here because we do not want
      // digits to coerce to L when the paragrpah direction is unknown.
      // It might be cleaner to explicitly store the last strong direction seen,
      // with DONT_KNOW as an option.
      // @Cleanup
      if(State->ParagraphDirection &&
         !(Flags & KBTS_BREAK_STATE_FLAG_SAW_R_AFTER_L))
      {
        BidirectionalClass = KBTS_UNICODE_BIDIRECTIONAL_CLASS_L;
      }
      break;
    case KBTS_UNICODE_BIDIRECTIONAL_CLASS_AN:
      CaseAn:;
      if((Bidirectional2 == KBTS_UNICODE_BIDIRECTIONAL_CLASS_AN) &&
         (Bidirectional1 == KBTS_UNICODE_BIDIRECTIONAL_CLASS_CS))
      {
        Bidirectional1 = KBTS_UNICODE_BIDIRECTIONAL_CLASS_AN;
      }
      break;
    case KBTS_UNICODE_BIDIRECTIONAL_CLASS_ET:
      if(Bidirectional1 == KBTS_UNICODE_BIDIRECTIONAL_CLASS_EN)
      {
        BidirectionalClass = KBTS_UNICODE_BIDIRECTIONAL_CLASS_EN;
      }
      break;
    }

    // This rule has a lower priority than AN CS AN -> AN AN AN, so we have to wait until slot 1 to apply it.
    if(KBTS__IN_SET(Bidirectional1, KBTS__SET32((KBTS_UNICODE_BIDIRECTIONAL_CLASS_ET)
                                                (KBTS_UNICODE_BIDIRECTIONAL_CLASS_ES)
                                                (KBTS_UNICODE_BIDIRECTIONAL_CLASS_CS))))
    {
      Bidirectional1 = KBTS_UNICODE_BIDIRECTIONAL_CLASS_NI;
    }

    if(Bidirectional1 == KBTS_UNICODE_BIDIRECTIONAL_CLASS_NI)
    {
      if(!HardLineBreak &&
         KBTS__IN_SET(BidirectionalClass, KBTS__SET32((KBTS_UNICODE_BIDIRECTIONAL_CLASS_NI)
                                                      (KBTS_UNICODE_BIDIRECTIONAL_CLASS_ET)
                                                      (KBTS_UNICODE_BIDIRECTIONAL_CLASS_ES)
                                                      (KBTS_UNICODE_BIDIRECTIONAL_CLASS_CS))))
      {
        // All of these input classes end up resolving to NI later on anyway if they are preceded by NI.
        // We are in a situation where:
        // - We have an NI in slot 1
        // - The direction in slot 0 will eventually resolve to NI due to the NI in slot 1
        // - Storing multiple NIs in our shift buffer is redundant, because no rule necessitates multiple NIs
        // - NIs don't interact with anything, except that they resolve when surrounded by strong characters
        // - NIs are resolved in groups. As per the Unicode specification:
        //     N1. A sequence of NIs takes the direction of the surrounding strong text if the text on both
        //         sides has the same direction.
        // This means we can merge the current bidirectional class with the preceding NI, bump the offset,
        // and it just works.
        goto SkipDirectionBreak;
      }
      else if(((Bidirectional2 == KBTS_UNICODE_BIDIRECTIONAL_CLASS_R) ||
               (BidirectionalClass == KBTS_UNICODE_BIDIRECTIONAL_CLASS_R)) &&
              KBTS__IN_SET(Bidirectional2, KBTS__SET32((KBTS_UNICODE_BIDIRECTIONAL_CLASS_R)
                                                       (KBTS_UNICODE_BIDIRECTIONAL_CLASS_AN)
                                                       (KBTS_UNICODE_BIDIRECTIONAL_CLASS_EN))) &&
              KBTS__IN_SET(BidirectionalClass, KBTS__SET32((KBTS_UNICODE_BIDIRECTIONAL_CLASS_R)
                                                           (KBTS_UNICODE_BIDIRECTIONAL_CLASS_AN)
                                                           (KBTS_UNICODE_BIDIRECTIONAL_CLASS_EN))))
      {
        // From the Unicode Bidirectional Algorithm:
        //   European and Arabic numbers act as if they were R in terms of their influence on NIs.
        //
        // Note that the way we resolve digits is different from the way the Unicode standard specifies it.
        // This is because the standard assumes the paragraph direction is always known, whereas in our case it isn't.
        // We want neutral surrounded by uncoerced digits to resolve to the paragraph direction, which may be DONT_KNOW.
        Bidirectional1 = KBTS_UNICODE_BIDIRECTIONAL_CLASS_R;
      }
      else if((Bidirectional2 == KBTS_UNICODE_BIDIRECTIONAL_CLASS_L) &&
              (BidirectionalClass == KBTS_UNICODE_BIDIRECTIONAL_CLASS_L))
      {
        Bidirectional1 = KBTS_UNICODE_BIDIRECTIONAL_CLASS_L;
      }
      else
      {
        if     (State->ParagraphDirection == KBTS_DIRECTION_LTR) Bidirectional1 = KBTS_UNICODE_BIDIRECTIONAL_CLASS_L;
        else if(State->ParagraphDirection == KBTS_DIRECTION_RTL) Bidirectional1 = KBTS_UNICODE_BIDIRECTIONAL_CLASS_R;
        // Otherwise, don't coerce to anything.
      }
    }

    FlushFlags |= KBTS__BREAK_FLUSH_FLAG_DIRECTION_2 |
                  KBTS__BREAK_FLUSH_FLAG_DIRECTION_1;
    if(EndOfText)
    {
      FlushFlags |= KBTS__BREAK_FLUSH_FLAG_DIRECTION_1;
    }
  }
  else
  {
    SkipDirectionBreak:;
    State->Bidirectional1PositionOffset -= (kbts_s16)PositionIncrement;
  }

  { // Grapheme breaking.
    if(EndOfText && !StartOfText)
    {
      KBTS_BREAK(KBTS_BREAK_FLAG_GRAPHEME, 1);
      State->GraphemeBreakState = KBTS_GRAPHEME_BREAK_STATE_START;
    }
    else
    {
      kbts_u8 GraphemeBreakState = kbts_GraphemeBreakTransition[GraphemeBreakClass][State->GraphemeBreakState];
      switch(GraphemeBreakState)
      {
      case KBTS_GRAPHEME_BREAK_STATE_b01: KBTS_BREAK2(KBTS_BREAK_FLAG_GRAPHEME, 1, 0); GraphemeBreakState = KBTS_GRAPHEME_BREAK_STATE_START; break;
      case KBTS_GRAPHEME_BREAK_STATE_b0: KBTS_BREAK(KBTS_BREAK_FLAG_GRAPHEME, 0); GraphemeBreakState = KBTS_GRAPHEME_BREAK_STATE_START; break;

      case KBTS_GRAPHEME_BREAK_STATE_b1:
      case KBTS_GRAPHEME_BREAK_STATE_b1toCR:
      case KBTS_GRAPHEME_BREAK_STATE_b1toL:
      case KBTS_GRAPHEME_BREAK_STATE_b1toLVxV:
      case KBTS_GRAPHEME_BREAK_STATE_b1toLVTxT:
      case KBTS_GRAPHEME_BREAK_STATE_b1toIndicLinker:
      case KBTS_GRAPHEME_BREAK_STATE_b1toExtendedPictographic:
      case KBTS_GRAPHEME_BREAK_STATE_PADDING0: // Padding values are just here to help the compiler.
      case KBTS_GRAPHEME_BREAK_STATE_PADDING1:
      case KBTS_GRAPHEME_BREAK_STATE_b1toRI:
      case KBTS_GRAPHEME_BREAK_STATE_b1toSKIP:
        KBTS_BREAK(KBTS_BREAK_FLAG_GRAPHEME, 1);
        GraphemeBreakState -= KBTS_GRAPHEME_BREAK_STATE_b1;
      }

      State->GraphemeBreakState = GraphemeBreakState;
    }
  }

  // Word breaks.
  // We buffer 3 characters for word breaks.
  // Each character gets 3 bits (padded to 4) representing 3 levels of priority.
  #define KBTS_WORD_BREAK_BITS(Priority, Position) (((1u << ((Priority) + 1)) - 1) << ((Position) * 4))
  #define KBTS_C2(A, B) case (KBTS_WORD_BREAK_CLASS_##A << 8) | (KBTS_WORD_BREAK_CLASS_##B)
  #define KBTS_C3(A, B, C) case (KBTS_WORD_BREAK_CLASS_##A << 16) | (KBTS_WORD_BREAK_CLASS_##B << 8) | (KBTS_WORD_BREAK_CLASS_##C)

  // Ignore [EX FO ZWJ] after ^[_sot_ CR LF NL].
  // @Cleanup: This is the only time we explicitly use EX and FO. They can be merged.
  if(KBTS__IN_SET(WordBreakClass, KBTS__SET32((KBTS_WORD_BREAK_CLASS_EX)(KBTS_WORD_BREAK_CLASS_FO)(KBTS_WORD_BREAK_CLASS_ZWJ))) &&
     !KBTS__IN_SET(LastWordBreakClass, KBTS__SET32((KBTS_WORD_BREAK_CLASS_SOT)(KBTS_WORD_BREAK_CLASS_CR)(KBTS_WORD_BREAK_CLASS_LF)(KBTS_WORD_BREAK_CLASS_NL))))
  {
    // The buffered position lags behind the current codepoint, so we have to step it
    // by the increment of the codepoint it lags by, not by PositionIncrement.
    // Increments do not have to be uniform, so these can differ.
    WordBreak2PositionOffset += PositionOffset2;
    State->WordBreak2PositionOffset = WordBreak2PositionOffset;
  }
  else
  {
    kbts_u32 WordBreaks = State->WordBreaks << 4;
    kbts_u32 WordUnbreaks = State->WordUnbreaks << 4;
    WordBreakHistory = (WordBreakHistory << 8) | WordBreakClass;

    WordBreaks |= KBTS_WORD_BREAK_BITS(0, 1) | KBTS_WORD_BREAK_BITS(0, 0);
    if(StartOfText)
    {
      WordBreaks |= KBTS_WORD_BREAK_BITS(2, 1);
    }

    if(KBTS__IN_SET(WordBreakClass, KBTS__SET32((KBTS_WORD_BREAK_CLASS_CR)(KBTS_WORD_BREAK_CLASS_LF)(KBTS_WORD_BREAK_CLASS_NL))))
    {
      WordBreaks |= KBTS_WORD_BREAK_BITS(1, 1) | KBTS_WORD_BREAK_BITS(1, 0);
    }
    else if(KBTS__IN_SET(WordBreakClass, KBTS__SET32((KBTS_WORD_BREAK_CLASS_Oep)(KBTS_WORD_BREAK_CLASS_ALep))))
    {
      // ZWJ x {Extended_Pictographic}
      if(LastWordBreakClassIncludingIgnored == KBTS_WORD_BREAK_CLASS_ZWJ)
      {
        WordUnbreaks |= KBTS_WORD_BREAK_BITS(0, 1);
      }
    }

    switch(WordBreakHistory & 0xFFFF)
    {
      KBTS_C2(CR, LF): WordUnbreaks |= KBTS_WORD_BREAK_BITS(1, 1); break;

      KBTS_C2(WSS, WSS):
        // WSS x WSS is a special rule, because it is supposed to happen _before_ ignores.
        if(WordBreak2PositionOffset >= 0) WordUnbreaks |= KBTS_WORD_BREAK_BITS(0, 1);
        break;

      // (RI RI)* RI x RI
      KBTS_C2(RI, RI):
        WordBreakHistory = 0;
        [[fallthrough]];
      KBTS_C2(HL, SQ):
      KBTS_C2(ALnep, ALnep): KBTS_C2(ALnep, ALep): KBTS_C2(ALnep, HL): KBTS_C2(ALnep, NM): KBTS_C2(ALnep, ENL):
      KBTS_C2(ALep, ALnep): KBTS_C2(ALep, ALep): KBTS_C2(ALep, HL): KBTS_C2(ALep, NM): KBTS_C2(ALep, ENL):
      KBTS_C2(HL, ALnep): KBTS_C2(HL, ALep): KBTS_C2(HL, HL): KBTS_C2(HL, NM): KBTS_C2(HL, ENL):
      KBTS_C2(NM, ALnep): KBTS_C2(NM, ALep): KBTS_C2(NM, HL): KBTS_C2(NM, NM): KBTS_C2(NM, ENL):
      KBTS_C2(KA, KA): KBTS_C2(KA, ENL):
      KBTS_C2(ENL, ALnep): KBTS_C2(ENL, ALep): KBTS_C2(ENL, HL): KBTS_C2(ENL, NM): KBTS_C2(ENL, KA): KBTS_C2(ENL, ENL):
        WordUnbreaks |= KBTS_WORD_BREAK_BITS(0, 1); break;
    }

    switch(WordBreakHistory & 0xFFFFFF)
    {
      KBTS_C3(ALnep, ML, ALnep): KBTS_C3(ALnep, ML, ALep): KBTS_C3(ALnep, ML, HL):
      KBTS_C3(ALnep, MNL, ALnep): KBTS_C3(ALnep, MNL, ALep): KBTS_C3(ALnep, MNL, HL):
      KBTS_C3(ALnep, SQ, ALnep): KBTS_C3(ALnep, SQ, ALep): KBTS_C3(ALnep, SQ, HL):
      KBTS_C3(ALep, ML, ALnep): KBTS_C3(ALep, ML, ALep): KBTS_C3(ALep, ML, HL):
      KBTS_C3(ALep, MNL, ALnep): KBTS_C3(ALep, MNL, ALep): KBTS_C3(ALep, MNL, HL):
      KBTS_C3(ALep, SQ, ALnep): KBTS_C3(ALep, SQ, ALep): KBTS_C3(ALep, SQ, HL):
      KBTS_C3(HL, ML, ALnep): KBTS_C3(HL, ML, ALep): KBTS_C3(HL, ML, HL):
      KBTS_C3(HL, MNL, ALnep): KBTS_C3(HL, MNL, ALep): KBTS_C3(HL, MNL, HL):
      KBTS_C3(HL, SQ, ALnep): KBTS_C3(HL, SQ, ALep): KBTS_C3(HL, SQ, HL):
      KBTS_C3(HL, DQ, HL):
      KBTS_C3(NM, MN, NM): KBTS_C3(NM, MNL, NM): KBTS_C3(NM, SQ, NM):
        WordUnbreaks |= KBTS_WORD_BREAK_BITS(0, 1) | KBTS_WORD_BREAK_BITS(0, 2); break;
    }

    kbts_u32 EffectiveWordBreaks = WordBreaks & ~WordUnbreaks;
    if(EffectiveWordBreaks & KBTS_WORD_BREAK_BITS(2, 2))
    {
      kbts__DoBreak(State, PositionOffset2 + WordBreak2PositionOffset, KBTS_BREAK_FLAG_WORD, 0, 0, 0);
    }
    if(EndOfText)
    {
      // Always break at the end of the text.
      KBTS_BREAK(KBTS_BREAK_FLAG_WORD, 1);
      // Do not break after the end of the text.
    }

    State->WordBreaks = (kbts_u16)WordBreaks;
    State->WordUnbreaks = (kbts_u16)WordUnbreaks;
    State->LastWordBreakClass = WordBreakClass;
    State->WordBreak2PositionOffset = 0;
    State->WordBreakHistory = WordBreakHistory;
  }
  State->LastWordBreakClassIncludingIgnored = WordBreakClass;
  #undef KBTS_WORD_BREAK_BITS
  #undef KBTS_C2
  #undef KBTS_C3

  // We flush scripts late because hard line breaks also want to flush scripts.
  //
  // If we have no active script at all, then either we are at the very beginning of the text,
  // or we have only seen common/inherited scripts so far.
  // Either way, we want everything before us to coerce to our type, so don't actually break,
  // and do not update the script break position.
  if(FlushFlags & KBTS__BREAK_FLUSH_FLAG_SCRIPT)
  {
    if(ScriptCountAtBeginningOfUpdate)
    {
      kbts__DoBreak(State, ScriptPositionOffset, KBTS_BREAK_FLAG_SCRIPT, 0, 0, BreakScript);
      ScriptPositionOffset = 0;
    }

    if(HardLineBreak)
    {
      // Put the next script break after the newline.
      ScriptPositionOffset = (kbts_s16)PositionIncrement;
    }
  }

  if(FlushFlags & KBTS__BREAK_FLUSH_FLAG_DIRECTION_1)
  {
    kbts__FlushDirection(State, &LastDirection, Bidirectional1, Bidirectional1PositionOffset);
  }

  if(FlushFlags & KBTS__BREAK_FLUSH_FLAG_DIRECTION_PARAGRAPH)
  {
    // Reset direction state for the new paragraph.
    Bidirectional1 = 0;

    // Clear direction history.
    // This is necessary to uphold the invariant that the first direction break is always
    // on the first character of a paragraph.
    LastDirection = 0;

    // CAUTION: This needs to be updated _after_ calling kbts__FlushDirection!
    // Alternatively, we could load ParagraphStartPosition into a variable at the start of this function.
    State->ParagraphStartPosition = State->CurrentPosition + 1;

    kbts__BreakStateStartParagraph(State);

    if(State->UserParagraphDirection == KBTS_DIRECTION_DONT_KNOW)
    {
      kbts__DoBreak(State, 1, KBTS_BREAK_FLAG_PARAGRAPH_DIRECTION, 0, KBTS_DIRECTION_DONT_KNOW, 0);
    }
  }

  ScriptPositionOffset -= (kbts_s16)PositionIncrement;

  // This is where we flush the normal breaks that don't need any special position adjustment.
  kbts__DoBreak(State, PositionOffset3, (FlagState >> 24) & 0xFF, 0, 0, 0);
  if(EndOfText)
  {
    kbts__DoBreak(State, PositionOffset2, (FlagState >> 16) & 0xFF, 0, 0, 0);
    kbts__DoBreak(State, 0, (FlagState >> 8) & 0xFF, 0, 0, 0);
    kbts__DoBreak(State, (int)PositionIncrement, FlagState & 0xFF, 0, 0, 0);
  }

  State->FlagState = FlagState;
  Flags |= KBTS_BREAK_STATE_FLAG_STARTED;
  if(EndOfText) Flags |= KBTS_BREAK_STATE_FLAG_END;
  State->Flags = Flags;
  State->PositionOffset2 = (kbts_s16)-(int)PositionIncrement;
  State->PositionOffset3 = (kbts_s16)(PositionOffset2 - (int)PositionIncrement);
  State->CurrentPosition += PositionIncrement;

  if(FlushFlags & KBTS__BREAK_FLUSH_FLAG_DIRECTION_2)
  {
    // Only update the buffer if we've actually flushed something.
    State->BidirectionalClass2 = Bidirectional1;
    State->BidirectionalClass1 = BidirectionalClass;
    State->Bidirectional1PositionOffset = (kbts_s16)-(int)PositionIncrement;
  }
  State->LastDirection = (kbts_u8)LastDirection;

  State->ScriptPositionOffset = ScriptPositionOffset;
  State->ScriptCount = ScriptCount;
#undef KBTS_BREAK
#undef KBTS_BREAK2
}

void kbts_BreakEnd(kbts_break_state *State)
{
  // We pass 3, aka. ASCII end-of-text, at the end of text.
  kbts__BreakAddCodepoint(State, 3, 0, 1);
}

void kbts_BreakAddCodepoint(kbts_break_state *State, int Codepoint, int PositionIncrement, int EndOfText)
{
  kbts__BreakAddCodepoint(State, Codepoint, (kbts_u32)PositionIncrement, 0);

  if(EndOfText)
  {
    kbts_BreakEnd(State);
  }
}

int kbts_Break(kbts_break_state *State, kbts_break *Break)
{
  int Result = 0;

  if(State->BreakCount)
  {
    kbts_break *ToFlush = &State->Breaks[--State->BreakCount];

    *Break = *ToFlush;
    Result = 1;
  }

  return Result;
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_SEGMENT_BREAK_ENGINE
