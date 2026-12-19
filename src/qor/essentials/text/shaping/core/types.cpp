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

// doc: docs/src/qor/essentials/text/shaping/core/types.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../ucd/tables.h"
#include "types.h"

namespace qor{ namespace textshaping{

void kbts_FontCoverageTestBegin(kbts_font_coverage_test *Test, kbts_font *Font)
{
  Test->Font = Font;
  Test->BaseParentCount = 0;
  Test->BaseCodepoint = 0;
  Test->CurrentBaseError = 0;
  Test->Error = 0;
}

void kbts_FontCoverageTestCodepoint(kbts_font_coverage_test *Test, int Codepoint)
{
  if(!Test->Error)
  {
    kbts_u32 UCodepoint = (kbts_u32)Codepoint;
    int RecomposeBase = 0;

    if(!kbts__GetUnicodeCombiningClass(UCodepoint))
    {
      Test->Error |= Test->CurrentBaseError;
      Test->CurrentBaseError = 0;
      Test->BaseCodepoint = UCodepoint;

      RecomposeBase = 1;
    }
    else
    {
      kbts_u16 Id = (kbts_u16)kbts_CodepointToGlyphId(Test->Font, Codepoint);

      if(!Id)
      {
        KBTS__FOR(ParentIndex, 0, Test->BaseParentCount)
        {
          kbts_glyph_parent *Parent = &Test->BaseParents[ParentIndex];

          if(Parent->Codepoint1 == UCodepoint)
          {
            Test->BaseCodepoint = Parent->Codepoint;
            RecomposeBase = 1;

            break;
          }
        }

        if(!RecomposeBase)
        {
          Test->Error = 1;
        }
      }
    }

    if(RecomposeBase)
    {
      kbts_u32 BaseCodepoint = Test->BaseCodepoint;
      kbts_u16 BaseId = (kbts_u16)kbts_CodepointToGlyphId(Test->Font, (int)Test->BaseCodepoint);
      kbts_un BaseParentCount = 0;

      kbts_b32 Done = 0;
      while(!Done)
      {
        kbts_u32 ParentInfo = kbts__GetUnicodeParentInfo(BaseCodepoint);
        kbts_s32 *ParentDeltas = kbts__GetParentInfoDeltas(ParentInfo);

        BaseParentCount = 0;

        Done = 1;

        KBTS__FOR(ParentIndex, 0, BaseParentCount)
        {
          kbts_glyph_parent Parent = KBTS__ZERO;
          Parent.Codepoint = BaseCodepoint + (kbts_u32)ParentDeltas[ParentIndex];

          kbts_u64 Decomposition = kbts__GetUnicodeDecomposition(Parent.Codepoint);
          Parent.Codepoint1 = kbts__GetDecompositionCodepoint(Decomposition, 1);

          kbts_u16 RecompositionId = (kbts_u16)kbts_CodepointToGlyphId(Test->Font, (int)Parent.Codepoint);

          if(RecompositionId)
          {
            if(kbts__GetDecompositionSize(Decomposition) == 1)
            {
              BaseCodepoint = Parent.Codepoint;
              BaseId = RecompositionId;

              Done = 0;

              break;
            }
            else
            {
              Test->BaseParents[BaseParentCount++] = Parent;
            }
          }
        }
      }

      Test->BaseCodepoint = BaseCodepoint;
      Test->BaseParentCount = (kbts_u32)BaseParentCount;

      if(!BaseId)
      {
        Test->CurrentBaseError = 1;
      }
    }
  }
}

int kbts_FontCoverageTestEnd(kbts_font_coverage_test *Test)
{
  int Result = Test->CurrentBaseError | Test->Error;
  Test->Error = Result;
  return !Result;
}

kbts__indic_script kbts__IndicScriptFromScript(kbts_script Script)
{
  kbts__indic_script Result = KBTS__INDIC_SCRIPT_NONE;

  switch(Script)
  {
  case KBTS_SCRIPT_BENGALI: Result = KBTS__INDIC_SCRIPT_BENGALI; break;
  case KBTS_SCRIPT_DEVANAGARI: Result = KBTS__INDIC_SCRIPT_DEVANAGARI; break;
  case KBTS_SCRIPT_GUJARATI: Result = KBTS__INDIC_SCRIPT_GUJARATI; break;
  case KBTS_SCRIPT_GURMUKHI: Result = KBTS__INDIC_SCRIPT_GURMUKHI; break;
  case KBTS_SCRIPT_KANNADA: Result = KBTS__INDIC_SCRIPT_KANNADA; break;
  case KBTS_SCRIPT_MALAYALAM: Result = KBTS__INDIC_SCRIPT_MALAYALAM; break;
  case KBTS_SCRIPT_ODIA: Result = KBTS__INDIC_SCRIPT_ODIA; break;
  case KBTS_SCRIPT_TAMIL: Result = KBTS__INDIC_SCRIPT_TAMIL; break;
  case KBTS_SCRIPT_TELUGU: Result = KBTS__INDIC_SCRIPT_TELUGU; break;
  }

  return Result;
}

int kbts__ShaperClearsMarkAdvancesInPostGposFixup(kbts_u32 Shaper)
{
  int Result = (1 << Shaper) & ((1 << KBTS_SHAPER_ARABIC) | (1 << KBTS_SHAPER_DEFAULT) | (1 << KBTS_SHAPER_HEBREW));
  return Result;
}

void kbts__ByteSwapArray16Unchecked(kbts_u16 *Array, kbts_un Count)
{
  KBTS__FOR(It, 0, Count)
  {
    kbts_u16 X = kbts__ReadU16Unaligned(&Array[It]);
    kbts__WriteU16Unaligned(&Array[It], kbts__ByteSwap16(X));
  }
}

void kbts__ByteSwapArray32Unchecked(kbts_u32 *Array, kbts_un Count)
{
  KBTS__FOR(WordIndex, 0, Count)
  {
    kbts_u32 Word = kbts__ReadU32Unaligned(&Array[WordIndex]);
    Word = kbts__ByteSwap32(Word);
    kbts__WriteU32Unaligned(&Array[WordIndex], Word);
  }
}

kbts_u16 kbts__ByteSwap16InPlaceUnchecked(kbts_u16 *X)
{
  kbts_u16 Result = kbts__ReadU16Unaligned(X);
  Result = kbts__ByteSwap16(Result);
  kbts__WriteU16Unaligned(X, Result);
  return Result;
}

kbts_u32 kbts__ByteSwap32InPlaceUnchecked(kbts_u32 *X)
{
  kbts_u32 Result = kbts__ReadU32Unaligned(X);
  Result = kbts__ByteSwap32(Result);
  kbts__WriteU32Unaligned(X, Result);
  return Result;
}

kbts_u64 kbts__ContainsFeature(kbts__feature_set *Set, kbts__feature_id Id)
{
  kbts_un WordIndex = Id / 64;
  kbts_un BitIndex = Id % 64;

  kbts_u64 Result = Set->Flags[WordIndex] & (1ull << BitIndex);
  return Result;
}

void kbts__AddFeature(kbts__feature_set *Set, kbts__feature_id Id)
{
  kbts_un WordIndex = Id / 64;
  kbts_un BitIndex = Id % 64;

  Set->Flags[WordIndex] |= 1ull << BitIndex;
}

}}//qor::textshaping
