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

// doc: docs/src/qor/essentials/text/shaping/font/ttf_unpack.md

#ifndef QOR_PP_H_TEXT_SHAPING_FONT_TTF_UNPACK
#define QOR_PP_H_TEXT_SHAPING_FONT_TTF_UNPACK

namespace qor{ namespace textshaping{
//
// Unpack functions for TTF structs.
//

typedef struct TSscript_pointer
{
  uint32_t Tag;
  TSot_script *Script;
} TSscript_pointer;

typedef struct TSlangsys_pointer
{
  uint32_t Tag;
  TSlangsys *Langsys;
} TSlangsys_pointer;

typedef struct TSfeature_pointer
{
  uint32_t Tag;
  TSfeature *Feature;
} TSfeature_pointer;

typedef struct TSfeature_variation_pointer
{
  TScondition_set *ConditionSet;
  TSfeature_table_substitution *FeatureTableSubstitution;
} TSfeature_variation_pointer;

typedef struct TSfeature_substitution_pointer
{
  uint16_t SubstitutedFeatureIndex;
  TSfeature *AlternateFeature;
} TSfeature_substitution_pointer;

typedef struct TScmap_subtable_pointer
{
  uint16_t PlatformId;
  uint16_t EncodingId;
  uint16_t *Subtable;
} TScmap_subtable_pointer;

typedef struct TSunpacked_chained_sequence_rule
{
  uint16_t *Input;
  uint16_t *Backtrack;
  uint16_t *Lookahead;
  TSsequence_lookup_record *Records;

  uint16_t BacktrackCount;
  uint16_t InputCount;
  uint16_t LookaheadCount;
  uint16_t RecordCount;
} TSunpacked_chained_sequence_rule;

typedef struct TSunpacked_chained_sequence_context_3
{
  uint16_t *BacktrackCoverageOffsets;
  uint16_t *InputCoverageOffsets;
  uint16_t *LookaheadCoverageOffsets;
  TSsequence_lookup_record *Records;

  uint16_t BacktrackCount;
  uint16_t InputCount;
  uint16_t LookaheadCount;
  uint16_t RecordCount;
} TSunpacked_chained_sequence_context_3;

typedef struct TSunpacked_reverse_chain_substitution
{
  uint16_t *BacktrackCoverageOffsets;
  uint16_t *LookaheadCoverageOffsets;
  uint16_t *SubstituteGlyphIds;

  uint16_t BacktrackCount;
  uint16_t LookaheadCount;
  uint16_t GlyphCount;
} TSunpacked_reverse_chain_substitution;

typedef struct TSunpacked_value_record
{
  uint16_t Size;

  int16_t PlacementX;
  int16_t PlacementY;
  int16_t AdvanceX;
  int16_t AdvanceY;
  TSdevice *PlacementXDevice;
  TSdevice *PlacementYDevice;
  TSdevice *AdvanceXDevice;
  TSdevice *AdvanceYDevice;
} TSunpacked_value_record;

typedef struct TSresolved_value_record
{
  int16_t PlacementX;
  int16_t PlacementY;
  int16_t AdvanceX;
  int16_t AdvanceY;
} TSresolved_value_record;

TSunpacked_value_record TSUnpackValueRecord(void *Parent, uint16_t Format, uint16_t *Record);

int16_t TSFloatToFixed2_14(float X);

float TSFixed2_14ToFloat(int16_t X);

float TSItemVariationStoreDelta(TSitem_variation_store *Store, size_t DeltaSetOuterIndex, size_t DeltaSetInnerIndex, int16_t *VariationVectorNormalized);

float TSResolveDevice(TSitem_variation_store *Store, int16_t *VariationVectorNormalized, TSdevice *Device);

TSresolved_value_record TSResolveValueRecord(TS_shape_scratchpad *Scratchpad, void *Parent, uint16_t Format, uint16_t *Record);

TSunpacked_reverse_chain_substitution TSUnpackReverseChainSubstitution(TSreverse_chain_substitution *Subst, int ByteSwap);

TSunpacked_chained_sequence_rule TSUnpackChainedSequenceRule(TSchained_sequence_rule *Rule, int ByteSwap);

TSunpacked_chained_sequence_context_3 TSUnpackChainedSequenceContext3(TSchained_sequence_context_3 *Subst, int ByteSwap);

typedef struct TSunpacked_lookup
{
  uint16_t *SubtableOffsets;
  TScoverage *MarkFilteringSet;
  uint16_t Type;
  uint16_t Flags;
  uint16_t SubtableCount;
} TSunpacked_lookup;

TSunpacked_lookup TSUnpackLookup(TSgdef *Gdef, TSlookup *Lookup);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_UNPACK
