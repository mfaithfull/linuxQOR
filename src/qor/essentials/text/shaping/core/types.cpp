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

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../ucd/tables.h"
#include "types.h"

namespace qor{ namespace textshaping{

uint64_t TSIndicScriptProperties[QOR_PP_TS__INDIC_SCRIPT_COUNT] = {
  /* NONE */       0,
  /* BENGALI */    QOR_PP_TS__INDIC_SCRIPT_PROPERTY_WORD(0x9CD, 0, QOR_PP_TS__REPH_POSITION_AFTER_SUBJOINED,  QOR_PP_TS__REPH_ENCODING_IMPLICIT,      QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST,      QOR_PP_TS__SYLLABIC_POSITION_NONE,             QOR_PP_TS__SYLLABIC_POSITION_AFTER_SUBJOINED),
  /* DEVANAGARI */ QOR_PP_TS__INDIC_SCRIPT_PROPERTY_WORD(0x94D, 0, QOR_PP_TS__REPH_POSITION_BEFORE_POST,      QOR_PP_TS__REPH_ENCODING_IMPLICIT,      QOR_PP_TS__SYLLABIC_POSITION_AFTER_SUBJOINED, QOR_PP_TS__SYLLABIC_POSITION_AFTER_SUBJOINED,  QOR_PP_TS__SYLLABIC_POSITION_AFTER_SUBJOINED),
  /* GUJARATI */   QOR_PP_TS__INDIC_SCRIPT_PROPERTY_WORD(0xACD, 0, QOR_PP_TS__REPH_POSITION_BEFORE_POST,      QOR_PP_TS__REPH_ENCODING_IMPLICIT,      QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST,      QOR_PP_TS__SYLLABIC_POSITION_AFTER_SUBJOINED,  QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST),
  /* GURMUKHI */   QOR_PP_TS__INDIC_SCRIPT_PROPERTY_WORD(0xA4D, 0, QOR_PP_TS__REPH_POSITION_BEFORE_SUBJOINED, QOR_PP_TS__REPH_ENCODING_IMPLICIT,      QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST,      QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST,       QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST),
  /* KANNADA */    QOR_PP_TS__INDIC_SCRIPT_PROPERTY_WORD(0xCCD, 1, QOR_PP_TS__REPH_POSITION_AFTER_POST,       QOR_PP_TS__REPH_ENCODING_IMPLICIT,      QOR_PP_TS__SYLLABIC_POSITION_NONE,            QOR_PP_TS__SYLLABIC_POSITION_BEFORE_SUBJOINED, QOR_PP_TS__SYLLABIC_POSITION_BEFORE_SUBJOINED),
  /* MALAYALAM */  QOR_PP_TS__INDIC_SCRIPT_PROPERTY_WORD(0xD4D, 0, QOR_PP_TS__REPH_POSITION_AFTER_MAIN,       QOR_PP_TS__REPH_ENCODING_LOGICAL_REPHA, QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST,      QOR_PP_TS__SYLLABIC_POSITION_NONE,             QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST),
  /* ODIA */       QOR_PP_TS__INDIC_SCRIPT_PROPERTY_WORD(0xB4D, 0, QOR_PP_TS__REPH_POSITION_AFTER_MAIN,       QOR_PP_TS__REPH_ENCODING_IMPLICIT,      QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST,      QOR_PP_TS__SYLLABIC_POSITION_AFTER_MAIN,       QOR_PP_TS__SYLLABIC_POSITION_AFTER_SUBJOINED),
  /* TAMIL */      QOR_PP_TS__INDIC_SCRIPT_PROPERTY_WORD(0xBCD, 0, QOR_PP_TS__REPH_POSITION_AFTER_POST,       QOR_PP_TS__REPH_ENCODING_IMPLICIT,      QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST,      QOR_PP_TS__SYLLABIC_POSITION_AFTER_SUBJOINED,  QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST),
  /* TELUGU */     QOR_PP_TS__INDIC_SCRIPT_PROPERTY_WORD(0xC4D, 1, QOR_PP_TS__REPH_POSITION_AFTER_POST,       QOR_PP_TS__REPH_ENCODING_EXPLICIT,      QOR_PP_TS__SYLLABIC_POSITION_NONE,            QOR_PP_TS__SYLLABIC_POSITION_BEFORE_SUBJOINED, QOR_PP_TS__SYLLABIC_POSITION_BEFORE_SUBJOINED),
};

uint8_t TSCmapFormatPrecedence[14] = {1, 0, 1, 0, 2, 0, 1, 0, 3, 0, 3, 0, 4, 5};

void TS_FontCoverageTestBegin(TS_font_coverage_test *Test, TS_font *Font)
{
  Test->Font = Font;
  Test->BaseParentCount = 0;
  Test->BaseCodepoint = 0;
  Test->CurrentBaseError = 0;
  Test->Error = 0;
}

void TS_FontCoverageTestCodepoint(TS_font_coverage_test *Test, int Codepoint)
{
  if(!Test->Error)
  {
    uint32_t UCodepoint = (uint32_t)Codepoint;
    int RecomposeBase = 0;

    if(!TSGetUnicodeCombiningClass(UCodepoint))
    {
      Test->Error |= Test->CurrentBaseError;
      Test->CurrentBaseError = 0;
      Test->BaseCodepoint = UCodepoint;

      RecomposeBase = 1;
    }
    else
    {
      uint16_t Id = (uint16_t)TS_CodepointToGlyphId(Test->Font, Codepoint);

      if(!Id)
      {
        QOR_PP_TS__FOR(ParentIndex, 0, Test->BaseParentCount)
        {
          TS_glyph_parent *Parent = &Test->BaseParents[ParentIndex];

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
      uint32_t BaseCodepoint = Test->BaseCodepoint;
      uint16_t BaseId = (uint16_t)TS_CodepointToGlyphId(Test->Font, (int)Test->BaseCodepoint);
      size_t BaseParentCount = 0;

      bool Done = 0;
      while(!Done)
      {
        uint32_t ParentInfo = TSGetUnicodeParentInfo(BaseCodepoint);
        int32_t *ParentDeltas = TSGetParentInfoDeltas(ParentInfo);

        BaseParentCount = 0;

        Done = 1;

        QOR_PP_TS__FOR(ParentIndex, 0, BaseParentCount)
        {
          TS_glyph_parent Parent = QOR_PP_TS__ZERO;
          Parent.Codepoint = BaseCodepoint + (uint32_t)ParentDeltas[ParentIndex];

          uint64_t Decomposition = TSGetUnicodeDecomposition(Parent.Codepoint);
          Parent.Codepoint1 = TSGetDecompositionCodepoint(Decomposition, 1);

          uint16_t RecompositionId = (uint16_t)TS_CodepointToGlyphId(Test->Font, (int)Parent.Codepoint);

          if(RecompositionId)
          {
            if(TSGetDecompositionSize(Decomposition) == 1)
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
      Test->BaseParentCount = (uint32_t)BaseParentCount;

      if(!BaseId)
      {
        Test->CurrentBaseError = 1;
      }
    }
  }
}

int TS_FontCoverageTestEnd(TS_font_coverage_test *Test)
{
  int Result = Test->CurrentBaseError | Test->Error;
  Test->Error = Result;
  return !Result;
}

TSindic_script TSIndicScriptFromScript(TS_script Script)
{
  TSindic_script Result = QOR_PP_TS__INDIC_SCRIPT_NONE;

  switch(Script)
  {
  case QOR_PP_TS_SCRIPT_BENGALI: Result = QOR_PP_TS__INDIC_SCRIPT_BENGALI; break;
  case QOR_PP_TS_SCRIPT_DEVANAGARI: Result = QOR_PP_TS__INDIC_SCRIPT_DEVANAGARI; break;
  case QOR_PP_TS_SCRIPT_GUJARATI: Result = QOR_PP_TS__INDIC_SCRIPT_GUJARATI; break;
  case QOR_PP_TS_SCRIPT_GURMUKHI: Result = QOR_PP_TS__INDIC_SCRIPT_GURMUKHI; break;
  case QOR_PP_TS_SCRIPT_KANNADA: Result = QOR_PP_TS__INDIC_SCRIPT_KANNADA; break;
  case QOR_PP_TS_SCRIPT_MALAYALAM: Result = QOR_PP_TS__INDIC_SCRIPT_MALAYALAM; break;
  case QOR_PP_TS_SCRIPT_ODIA: Result = QOR_PP_TS__INDIC_SCRIPT_ODIA; break;
  case QOR_PP_TS_SCRIPT_TAMIL: Result = QOR_PP_TS__INDIC_SCRIPT_TAMIL; break;
  case QOR_PP_TS_SCRIPT_TELUGU: Result = QOR_PP_TS__INDIC_SCRIPT_TELUGU; break;
  }

  return Result;
}

uint32_t TSIndicScriptProperties_ViramaCodepoint(uint64_t Properties)
{
  uint32_t Result = (uint32_t)(Properties & 0x1FFFFF);
  return Result;
}

bool TSIndicScriptProperties_BlwfPostOnly(uint64_t Properties)
{
  bool Result = (bool)(Properties & 0x200000);
  return Result;
}

TSreph_position TSIndicScriptProperties_RephPosition(uint64_t Properties)
{
  TSreph_position Result = (TSreph_position)((Properties >> 22) & 7);
  return Result;
}

TSreph_encoding TSIndicScriptProperties_RephEncoding(uint64_t Properties)
{
  TSreph_encoding Result = (TSreph_encoding)((Properties >> 25) & 0xF);
  return Result;
}

TSsyllabic_position TSIndicScriptProperties_RightSideMatraPosition(uint64_t Properties)
{
  TSsyllabic_position Result = (TSsyllabic_position)((Properties >> 29) & 0xF);
  return Result;
}

TSsyllabic_position TSIndicScriptProperties_AboveBaseMatraPosition(uint64_t Properties)
{
  TSsyllabic_position Result = (TSsyllabic_position)((Properties >> 33) & 0xF);
  return Result;
}

TSsyllabic_position TSIndicScriptProperties_BelowBaseMatraPosition(uint64_t Properties)
{
  TSsyllabic_position Result = (TSsyllabic_position)((Properties >> 37) & 0xF);
  return Result;
}

const uint32_t TSShapeConfigCacheBinSizes[QOR_PP_TS__SHAPE_CONFIG_CACHE_BIN_COUNT + 1] = {
  8 * 1024,
  32 * 1024,
  128 * 1024,
  512 * 1024,
};

bool TSExistingShapeConfigBlockIsValid(TS_shape_context *Context, TSexisting_shape_config_block *Block)
{
  bool Result = &Block->Header != &Context->ExistingShapeConfigBlockSentinel;
  return Result;
}

bool TSExistingGlyphConfigBlockIsValid(TS_shape_context *Context, TSexisting_glyph_config_block *Block)
{
  bool Result = &Block->Header != &Context->ExistingGlyphConfigBlockSentinel;
  return Result;
}

uint16_t *TSshape_config_FeatureStageFirstLookupIndices(TS_shape_config *Config)
{
  uint16_t *Result = QOR_PP_TS__POINTER_OFFSET(uint16_t, Config, Config->OffsetToFeatureStageFirstLookupIndices);
  return Result;
}

TSsequential_lookup *TSshape_config_SequentialLookups(TS_shape_config *Config)
{
  TSsequential_lookup *Result = QOR_PP_TS__POINTER_OFFSET(TSsequential_lookup, Config, Config->OffsetToSequentialLookups);
  return Result;
}

uint32_t *TSshape_config_IdSequentialLookupMatrix(TS_shape_config *Config)
{
  uint32_t *Result = QOR_PP_TS__POINTER_OFFSET(uint32_t, Config, Config->OffsetToIdSequentialLookupMatrix);
  return Result;
}

size_t TSReadPackedUnsigned(void *Base, size_t Index, size_t Width)
{
  size_t Result;
  if(Width == 1)
  {
    Result = ((uint8_t *)Base)[Index];
  }
  else if(Width == 2)
  {
    Result = ((uint16_t *)Base)[Index];
  }
  else
  {
    Result = ((uint32_t *)Base)[Index];
  }
  return Result;
}

size_t TSMatrixWordsPerRow(size_t SequentialLookupCount)
{
  size_t Result = (SequentialLookupCount + 31) / 32;
  return Result;
}

uint32_t TSBlockMatrixWord(TS_shape_config *Config, void *BlockEquivalenceClassesPacked, uint32_t *Blocks, size_t FlatWordIndex)
{
  size_t BlockIndex = FlatWordIndex >> QOR_PP_TS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK;
  size_t EquivalenceClassCount = Config->MatrixBlockEquivalenceClassCount;

  if(BlockIndex >= EquivalenceClassCount)
  {
    BlockIndex = EquivalenceClassCount - 1;
  }

  size_t Block = TSReadPackedUnsigned(BlockEquivalenceClassesPacked, BlockIndex, Config->BytesPerMatrixBlockIndex);

  uint32_t Result = Blocks[(Block << QOR_PP_TS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK) + (FlatWordIndex & ((1u << QOR_PP_TS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK) - 1))];
  return Result;
}

int TSShaperClearsMarkAdvancesInPostGposFixup(uint32_t Shaper)
{
  int Result = (1 << Shaper) & ((1 << QOR_PP_TS_SHAPER_ARABIC) | (1 << QOR_PP_TS_SHAPER_DEFAULT) | (1 << QOR_PP_TS_SHAPER_HEBREW));
  return Result;
}

uint32_t TSReadU32Unaligned_(uint32_t *Data)
{
  uint32_t Result;
  std::memcpy(&Result, (void *)Data, sizeof(uint32_t));
  return Result;
}

uint16_t TSReadU16Unaligned_(const uint16_t *Data)
{
  uint16_t Result;
  std::memcpy(&Result, (void *)Data, sizeof(uint16_t));
  return Result;
}

int16_t TSReadS16Unaligned_(int16_t *Data)
{
  int16_t Result;
  std::memcpy(&Result, (void *)Data, sizeof(int16_t));
  return Result;
}

void TSWriteU32Unaligned_(uint32_t *Dest, uint32_t Value)
{
  std::memcpy((void *)Dest, &Value, sizeof(uint32_t));
}

void TSWriteU16Unaligned_(uint16_t *Dest, uint16_t Value)
{
  std::memcpy((void *)Dest, &Value, sizeof(uint16_t));
}

uint32_t TSReadU32UnalignedEndOfBuffer(void *Data, size_t Left)
{
  size_t Overhang = 4 - Left;
  uint32_t Result = TSReadU32Unaligned((uint32_t *)((char *)Data - Overhang));
  // @Endianness
  Result >>= Overhang * 8;
  return Result;
}

void TSByteSwapArray16Unchecked(uint16_t *Array, size_t Count)
{
  QOR_PP_TS__FOR(It, 0, Count)
  {
    uint16_t X = TSReadU16Unaligned(&Array[It]);
    TSWriteU16Unaligned(&Array[It], TSByteSwap16(X));
  }
}

void TSByteSwapArray32Unchecked(uint32_t *Array, size_t Count)
{
  QOR_PP_TS__FOR(WordIndex, 0, Count)
  {
    uint32_t Word = TSReadU32Unaligned(&Array[WordIndex]);
    Word = TSByteSwap32(Word);
    TSWriteU32Unaligned(&Array[WordIndex], Word);
  }
}

uint16_t TSReadU16Be(uint16_t *Pointer)
{
  // We use ReadU16Unaligned_ instead of the wrapper macro because validation only happens once we
  // start byteswapping.
  uint16_t Result = TSByteSwap16(TSReadU16Unaligned_(Pointer));
  return Result;
}

uint16_t TSByteSwap16InPlaceUnchecked(uint16_t *X)
{
  uint16_t Result = TSReadU16Unaligned(X);
  Result = TSByteSwap16(Result);
  TSWriteU16Unaligned(X, Result);
  return Result;
}

uint32_t TSByteSwap32InPlaceUnchecked(uint32_t *X)
{
  uint32_t Result = TSReadU32Unaligned(X);
  Result = TSByteSwap32(Result);
  TSWriteU32Unaligned(X, Result);
  return Result;
}

uint64_t TSContainsFeature(TSfeature_set *Set, TSfeature_id Id)
{
  size_t WordIndex = Id / 64;
  size_t BitIndex = Id % 64;

  uint64_t Result = Set->Flags[WordIndex] & (1ull << BitIndex);
  return Result;
}

void TSAddFeature(TSfeature_set *Set, TSfeature_id Id)
{
  size_t WordIndex = Id / 64;
  size_t BitIndex = Id % 64;

  Set->Flags[WordIndex] |= 1ull << BitIndex;
}

}}//qor::textshaping