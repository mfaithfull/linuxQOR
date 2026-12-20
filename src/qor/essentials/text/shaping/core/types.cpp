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

kbts_u64 kbts__IndicScriptProperties[KBTS__INDIC_SCRIPT_COUNT] = {
  /* NONE */       0,
  /* BENGALI */    KBTS__INDIC_SCRIPT_PROPERTY_WORD(0x9CD, 0, KBTS__REPH_POSITION_AFTER_SUBJOINED,  KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_AFTER_POST,      KBTS__SYLLABIC_POSITION_NONE,             KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED),
  /* DEVANAGARI */ KBTS__INDIC_SCRIPT_PROPERTY_WORD(0x94D, 0, KBTS__REPH_POSITION_BEFORE_POST,      KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED, KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED,  KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED),
  /* GUJARATI */   KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xACD, 0, KBTS__REPH_POSITION_BEFORE_POST,      KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_AFTER_POST,      KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED,  KBTS__SYLLABIC_POSITION_AFTER_POST),
  /* GURMUKHI */   KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xA4D, 0, KBTS__REPH_POSITION_BEFORE_SUBJOINED, KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_AFTER_POST,      KBTS__SYLLABIC_POSITION_AFTER_POST,       KBTS__SYLLABIC_POSITION_AFTER_POST),
  /* KANNADA */    KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xCCD, 1, KBTS__REPH_POSITION_AFTER_POST,       KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_NONE,            KBTS__SYLLABIC_POSITION_BEFORE_SUBJOINED, KBTS__SYLLABIC_POSITION_BEFORE_SUBJOINED),
  /* MALAYALAM */  KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xD4D, 0, KBTS__REPH_POSITION_AFTER_MAIN,       KBTS__REPH_ENCODING_LOGICAL_REPHA, KBTS__SYLLABIC_POSITION_AFTER_POST,      KBTS__SYLLABIC_POSITION_NONE,             KBTS__SYLLABIC_POSITION_AFTER_POST),
  /* ODIA */       KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xB4D, 0, KBTS__REPH_POSITION_AFTER_MAIN,       KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_AFTER_POST,      KBTS__SYLLABIC_POSITION_AFTER_MAIN,       KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED),
  /* TAMIL */      KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xBCD, 0, KBTS__REPH_POSITION_AFTER_POST,       KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_AFTER_POST,      KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED,  KBTS__SYLLABIC_POSITION_AFTER_POST),
  /* TELUGU */     KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xC4D, 1, KBTS__REPH_POSITION_AFTER_POST,       KBTS__REPH_ENCODING_EXPLICIT,      KBTS__SYLLABIC_POSITION_NONE,            KBTS__SYLLABIC_POSITION_BEFORE_SUBJOINED, KBTS__SYLLABIC_POSITION_BEFORE_SUBJOINED),
};

kbts_u8 kbts__CmapFormatPrecedence[14] = {1, 0, 1, 0, 2, 0, 1, 0, 3, 0, 3, 0, 4, 5};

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

kbts_u32 kbts__IndicScriptProperties_ViramaCodepoint(kbts_u64 Properties)
{
  kbts_u32 Result = (kbts_u32)(Properties & 0x1FFFFF);
  return Result;
}

kbts_b32 kbts__IndicScriptProperties_BlwfPostOnly(kbts_u64 Properties)
{
  kbts_b32 Result = (kbts_b32)(Properties & 0x200000);
  return Result;
}

kbts__reph_position kbts__IndicScriptProperties_RephPosition(kbts_u64 Properties)
{
  kbts__reph_position Result = (kbts__reph_position)((Properties >> 22) & 7);
  return Result;
}

kbts__reph_encoding kbts__IndicScriptProperties_RephEncoding(kbts_u64 Properties)
{
  kbts__reph_encoding Result = (kbts__reph_encoding)((Properties >> 25) & 0xF);
  return Result;
}

kbts__syllabic_position kbts__IndicScriptProperties_RightSideMatraPosition(kbts_u64 Properties)
{
  kbts__syllabic_position Result = (kbts__syllabic_position)((Properties >> 29) & 0xF);
  return Result;
}

kbts__syllabic_position kbts__IndicScriptProperties_AboveBaseMatraPosition(kbts_u64 Properties)
{
  kbts__syllabic_position Result = (kbts__syllabic_position)((Properties >> 33) & 0xF);
  return Result;
}

kbts__syllabic_position kbts__IndicScriptProperties_BelowBaseMatraPosition(kbts_u64 Properties)
{
  kbts__syllabic_position Result = (kbts__syllabic_position)((Properties >> 37) & 0xF);
  return Result;
}

const kbts_u32 kbts__ShapeConfigCacheBinSizes[KBTS__SHAPE_CONFIG_CACHE_BIN_COUNT + 1] = {
  8 * 1024,
  32 * 1024,
  128 * 1024,
  512 * 1024,
};

kbts_b32 kbts__ExistingShapeConfigBlockIsValid(kbts_shape_context *Context, kbts__existing_shape_config_block *Block)
{
  kbts_b32 Result = &Block->Header != &Context->ExistingShapeConfigBlockSentinel;
  return Result;
}

kbts_b32 kbts__ExistingGlyphConfigBlockIsValid(kbts_shape_context *Context, kbts__existing_glyph_config_block *Block)
{
  kbts_b32 Result = &Block->Header != &Context->ExistingGlyphConfigBlockSentinel;
  return Result;
}

kbts_u16 *kbts__shape_config_FeatureStageFirstLookupIndices(kbts_shape_config *Config)
{
  kbts_u16 *Result = KBTS__POINTER_OFFSET(kbts_u16, Config, Config->OffsetToFeatureStageFirstLookupIndices);
  return Result;
}

kbts__sequential_lookup *kbts__shape_config_SequentialLookups(kbts_shape_config *Config)
{
  kbts__sequential_lookup *Result = KBTS__POINTER_OFFSET(kbts__sequential_lookup, Config, Config->OffsetToSequentialLookups);
  return Result;
}

kbts_u32 *kbts__shape_config_IdSequentialLookupMatrix(kbts_shape_config *Config)
{
  kbts_u32 *Result = KBTS__POINTER_OFFSET(kbts_u32, Config, Config->OffsetToIdSequentialLookupMatrix);
  return Result;
}

kbts_un kbts__ReadPackedUnsigned(void *Base, kbts_un Index, kbts_un Width)
{
  kbts_un Result;
  if(Width == 1)
  {
    Result = ((kbts_u8 *)Base)[Index];
  }
  else if(Width == 2)
  {
    Result = ((kbts_u16 *)Base)[Index];
  }
  else
  {
    Result = ((kbts_u32 *)Base)[Index];
  }
  return Result;
}

kbts_un kbts__MatrixWordsPerRow(kbts_un SequentialLookupCount)
{
  kbts_un Result = (SequentialLookupCount + 31) / 32;
  return Result;
}

kbts_u32 kbts__BlockMatrixWord(kbts_shape_config *Config, void *BlockEquivalenceClassesPacked, kbts_u32 *Blocks, kbts_un FlatWordIndex)
{
  kbts_un BlockIndex = FlatWordIndex >> KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK;
  kbts_un EquivalenceClassCount = Config->MatrixBlockEquivalenceClassCount;

  if(BlockIndex >= EquivalenceClassCount)
  {
    BlockIndex = EquivalenceClassCount - 1;
  }

  kbts_un Block = kbts__ReadPackedUnsigned(BlockEquivalenceClassesPacked, BlockIndex, Config->BytesPerMatrixBlockIndex);

  kbts_u32 Result = Blocks[(Block << KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK) + (FlatWordIndex & ((1u << KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK) - 1))];
  return Result;
}

int kbts__ShaperClearsMarkAdvancesInPostGposFixup(kbts_u32 Shaper)
{
  int Result = (1 << Shaper) & ((1 << KBTS_SHAPER_ARABIC) | (1 << KBTS_SHAPER_DEFAULT) | (1 << KBTS_SHAPER_HEBREW));
  return Result;
}

kbts_u32 kbts__ReadU32Unaligned_(kbts_u32 *Data)
{
  kbts_u32 Result;
  std::memcpy(&Result, (void *)Data, sizeof(kbts_u32));
  return Result;
}

kbts_u16 kbts__ReadU16Unaligned_(const kbts_u16 *Data)
{
  kbts_u16 Result;
  std::memcpy(&Result, (void *)Data, sizeof(kbts_u16));
  return Result;
}

kbts_s16 kbts__ReadS16Unaligned_(kbts_s16 *Data)
{
  kbts_s16 Result;
  std::memcpy(&Result, (void *)Data, sizeof(kbts_s16));
  return Result;
}

void kbts__WriteU32Unaligned_(kbts_u32 *Dest, kbts_u32 Value)
{
  std::memcpy((void *)Dest, &Value, sizeof(kbts_u32));
}

void kbts__WriteU16Unaligned_(kbts_u16 *Dest, kbts_u16 Value)
{
  std::memcpy((void *)Dest, &Value, sizeof(kbts_u16));
}

kbts_u32 kbts__ReadU32UnalignedEndOfBuffer(void *Data, kbts_un Left)
{
  kbts_un Overhang = 4 - Left;
  kbts_u32 Result = kbts__ReadU32Unaligned((kbts_u32 *)((char *)Data - Overhang));
  // @Endianness
  Result >>= Overhang * 8;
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

kbts_u16 kbts__ReadU16Be(kbts_u16 *Pointer)
{
  // We use ReadU16Unaligned_ instead of the wrapper macro because validation only happens once we
  // start byteswapping.
  kbts_u16 Result = kbts__ByteSwap16(kbts__ReadU16Unaligned_(Pointer));
  return Result;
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