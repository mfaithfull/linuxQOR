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

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPER_SUPPORT
#define QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPER_SUPPORT

namespace qor{ namespace textshaping{

typedef kbts_u32 kbts__mcm_sequence_state;
enum kbts__mcm_sequence_state_enum
{
  KBTS__MCM_SEQUENCE_STATE_NONE,
  KBTS__MCM_SEQUENCE_STATE_OUT,
  KBTS__MCM_SEQUENCE_STATE_IN,
};

typedef kbts_u32 kbts__hangul_syllable_type;
enum kbts__hangul_syllable_type_enum
{
  KBTS__HANGUL_SYLLABLE_TYPE_NONE,

  KBTS__HANGUL_SYLLABLE_TYPE_L,
  KBTS__HANGUL_SYLLABLE_TYPE_V,
  KBTS__HANGUL_SYLLABLE_TYPE_T,
  KBTS__HANGUL_SYLLABLE_TYPE_LV,
  KBTS__HANGUL_SYLLABLE_TYPE_LVT,

  KBTS__HANGUL_SYLLABLE_TYPE_COUNT,
};

typedef struct kbts__hangul_syllable_info
{
  kbts__hangul_syllable_type Type;
  kbts_u32 Composable;
} kbts__hangul_syllable_info;

static kbts__hangul_syllable_info kbts__HangulSyllableInfo(kbts_u32 Codepoint)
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

qor_pp_forceinline kbts_u64 kbts__SyllabicClassIsConsonant(kbts_indic_syllabic_class Class)
{
  kbts_u64 Result = KBTS__IN_SET64(Class, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_CONSONANT)(KBTS_INDIC_SYLLABIC_CLASS_RA)(KBTS_INDIC_SYLLABIC_CLASS_CONSONANT_WITH_STACKER)(KBTS_INDIC_SYLLABIC_CLASS_CONSONANT_MEDIAL)));
  return Result;
}

enum
{
  KBTS__FEATURE_MATCH_FLAG_KA_JA = (1 << 0),
  KBTS__FEATURE_MATCH_FLAG_SSA_NYA = (1 << 1),
  KBTS__FEATURE_MATCH_FLAG_RA_HA_VA = (1 << 2),
  KBTS__FEATURE_MATCH_FLAG_YA = (1 << 3),
  KBTS__FEATURE_MATCH_FLAG_CONSONANT = (1 << 4),
  KBTS__FEATURE_MATCH_FLAG_NUKTA = (1 << 5),
  KBTS__FEATURE_MATCH_FLAG_HALANT = (1 << 6),
  KBTS__FEATURE_MATCH_FLAG_ZWJ = (1 << 7),
  KBTS__FEATURE_MATCH_FLAG_ZWNJ = (1 << 8),
  KBTS__FEATURE_MATCH_FLAG_INITIAL = (1 << 10),
  KBTS__FEATURE_MATCH_FLAG_POST_BASE = (1 << 11),

  KBTS__FEATURE_MATCH_FLAG_RPHF = KBTS__FEATURE_FLAG0(rphf),
};
#  define KBTS__FEATURE_MATCH_MASK(W0, W1, W2, W3) (((kbts_u64)(W0) << 48) | ((kbts_u64)(W1) << 32) | ((kbts_u64)(W0) << 16) | (kbts_u64)(W0))
#  define KBTS__FEATURE_MATCH_MASK_AKHN KBTS__FEATURE_MATCH_MASK(0, KBTS__FEATURE_MATCH_FLAG_KA_JA, KBTS__FEATURE_MATCH_FLAG_HALANT, KBTS__FEATURE_MATCH_FLAG_SSA_NYA)
#  define KBTS__FEATURE_MATCH_MASK_BLWF_PRE KBTS__FEATURE_MATCH_MASK(0, 0, KBTS__FEATURE_MATCH_FLAG_RA_HA_VA | KBTS__FEATURE_MATCH_FLAG_INITIAL, KBTS__FEATURE_MATCH_FLAG_HALANT)
#  define KBTS__FEATURE_MATCH_MASK_BLWF_PRE_OK KBTS__FEATURE_MATCH_MASK(0, 0, KBTS__FEATURE_MATCH_FLAG_RA_HA_VA, KBTS__FEATURE_MATCH_FLAG_HALANT)
#  define KBTS__FEATURE_MATCH_MASK_BLWF_POST KBTS__FEATURE_MATCH_MASK(0, 0, KBTS__FEATURE_MATCH_FLAG_HALANT, KBTS__FEATURE_MATCH_FLAG_RA_HA_VA)
#  define KBTS__FEATURE_MATCH_MASK_CJCT KBTS__FEATURE_MATCH_MASK(0, KBTS__FEATURE_MATCH_FLAG_CONSONANT, KBTS__FEATURE_MATCH_FLAG_HALANT, KBTS__FEATURE_MATCH_FLAG_CONSONANT)
#  define KBTS__FEATURE_MATCH_MASK_HALF KBTS__FEATURE_MATCH_MASK(KBTS__FEATURE_MATCH_FLAG_CONSONANT | KBTS__FEATURE_MATCH_FLAG_RPHF | KBTS__FEATURE_MATCH_FLAG_POST_BASE, KBTS__FEATURE_MATCH_FLAG_HALANT, KBTS__FEATURE_MATCH_FLAG_ZWNJ, KBTS__FEATURE_MATCH_FLAG_CONSONANT)
#  define KBTS__FEATURE_MATCH_MASK_HALF_OK KBTS__FEATURE_MATCH_MASK(KBTS__FEATURE_MATCH_FLAG_CONSONANT, KBTS__FEATURE_MATCH_FLAG_HALANT, 0, 0)
#  define KBTS__FEATURE_MATCH_MASK_NUKT KBTS__FEATURE_MATCH_MASK(0, 0, KBTS__FEATURE_MATCH_FLAG_CONSONANT, KBTS__FEATURE_MATCH_FLAG_HALANT)
#  define KBTS__FEATURE_MATCH_MASK_PSTF KBTS__FEATURE_MATCH_MASK(0, 0, KBTS__FEATURE_MATCH_FLAG_HALANT | KBTS__FEATURE_MATCH_FLAG_INITIAL, KBTS__FEATURE_MATCH_FLAG_YA)
#  define KBTS__FEATURE_MATCH_MASK_VATU KBTS__FEATURE_MATCH_MASK(0, KBTS__FEATURE_MATCH_FLAG_CONSONANT, KBTS__FEATURE_MATCH_FLAG_HALANT, KBTS__FEATURE_MATCH_FLAG_RA_HA_VA)

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPER_SUPPORT
