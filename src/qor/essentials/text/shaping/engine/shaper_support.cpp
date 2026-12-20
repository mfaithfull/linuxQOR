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

// doc: docs/src/qor/essentials/text/shaping/engine/shaper_support.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../segment/classification.h"
#include "../engine/shaper_support.h"

namespace qor{ namespace textshaping{

kbts__hangul_syllable_info kbts__HangulSyllableInfo(kbts_u32 Codepoint)
{
  kbts__hangul_syllable_info Result = KBTS__ZERO;

  if((Codepoint >= 0x1100) && (Codepoint <= 0x115F))
  {
    Result.Type = KBTS__HANGUL_SYLLABLE_TYPE_L;
    Result.Composable = (Codepoint < 0x1113);
  }
  else if((Codepoint >= 0x1160) && (Codepoint <= 0x11A7))
  {
    Result.Type = KBTS__HANGUL_SYLLABLE_TYPE_V;
    Result.Composable = ((Codepoint >= 0x1161) & (Codepoint <= 0x1175));
  }
  else if((Codepoint >= 0x11A8) && (Codepoint <= 0x11FF))
  {
    Result.Type = KBTS__HANGUL_SYLLABLE_TYPE_T;
    Result.Composable = (Codepoint < 0x11C3);
  }
  else if((Codepoint >= 0xA960) && (Codepoint <= 0xA97C))
  {
    Result.Type = KBTS__HANGUL_SYLLABLE_TYPE_L;
  }
  else if((Codepoint >= 0xAC00) && (Codepoint <= 0xD7A3))
  {
    Result.Type = KBTS__HANGUL_SYLLABLE_TYPE_LVT;

    if(!((Codepoint - 0xAC00) % 28))
    {
      Result.Type = KBTS__HANGUL_SYLLABLE_TYPE_LV;
    }
  }
  else if((Codepoint >= 0xD7B0) && (Codepoint <= 0xD7C6))
  {
    Result.Type = KBTS__HANGUL_SYLLABLE_TYPE_V;
  }
  else if((Codepoint >= 0xD7CB) && (Codepoint <= 0xD7FB))
  {
    Result.Type = KBTS__HANGUL_SYLLABLE_TYPE_T;
  }

  return Result;
}

kbts_u64 kbts__SyllabicClassIsConsonant(kbts_indic_syllabic_class Class)
{
  kbts_u64 Result = KBTS__IN_SET64(Class, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_CONSONANT)(KBTS_INDIC_SYLLABIC_CLASS_RA)(KBTS_INDIC_SYLLABIC_CLASS_CONSONANT_WITH_STACKER)(KBTS_INDIC_SYLLABIC_CLASS_CONSONANT_MEDIAL)));
  return Result;
}

}}//qor::textshaping