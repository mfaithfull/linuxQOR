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

typedef struct kbts__script_pointer
{
  kbts_u32 Tag;
  kbts__ot_script *Script;
} kbts__script_pointer;

typedef struct kbts__langsys_pointer
{
  kbts_u32 Tag;
  kbts__langsys *Langsys;
} kbts__langsys_pointer;

typedef struct kbts__feature_pointer
{
  kbts_u32 Tag;
  kbts__feature *Feature;
} kbts__feature_pointer;

typedef struct kbts__feature_variation_pointer
{
  kbts__condition_set *ConditionSet;
  kbts__feature_table_substitution *FeatureTableSubstitution;
} kbts__feature_variation_pointer;

typedef struct kbts__feature_substitution_pointer
{
  kbts_u16 SubstitutedFeatureIndex;
  kbts__feature *AlternateFeature;
} kbts__feature_substitution_pointer;

typedef struct kbts__cmap_subtable_pointer
{
  kbts_u16 PlatformId;
  kbts_u16 EncodingId;
  kbts_u16 *Subtable;
} kbts__cmap_subtable_pointer;

typedef struct kbts__unpacked_chained_sequence_rule
{
  kbts_u16 *Input;
  kbts_u16 *Backtrack;
  kbts_u16 *Lookahead;
  kbts__sequence_lookup_record *Records;

  kbts_u16 BacktrackCount;
  kbts_u16 InputCount;
  kbts_u16 LookaheadCount;
  kbts_u16 RecordCount;
} kbts__unpacked_chained_sequence_rule;

typedef struct kbts__unpacked_chained_sequence_context_3
{
  kbts_u16 *BacktrackCoverageOffsets;
  kbts_u16 *InputCoverageOffsets;
  kbts_u16 *LookaheadCoverageOffsets;
  kbts__sequence_lookup_record *Records;

  kbts_u16 BacktrackCount;
  kbts_u16 InputCount;
  kbts_u16 LookaheadCount;
  kbts_u16 RecordCount;
} kbts__unpacked_chained_sequence_context_3;

typedef struct kbts__unpacked_reverse_chain_substitution
{
  kbts_u16 *BacktrackCoverageOffsets;
  kbts_u16 *LookaheadCoverageOffsets;
  kbts_u16 *SubstituteGlyphIds;

  kbts_u16 BacktrackCount;
  kbts_u16 LookaheadCount;
  kbts_u16 GlyphCount;
} kbts__unpacked_reverse_chain_substitution;

typedef struct kbts__unpacked_value_record
{
  kbts_u16 Size;

  kbts_s16 PlacementX;
  kbts_s16 PlacementY;
  kbts_s16 AdvanceX;
  kbts_s16 AdvanceY;
  kbts__device *PlacementXDevice;
  kbts__device *PlacementYDevice;
  kbts__device *AdvanceXDevice;
  kbts__device *AdvanceYDevice;
} kbts__unpacked_value_record;

typedef struct kbts__resolved_value_record
{
  kbts_s16 PlacementX;
  kbts_s16 PlacementY;
  kbts_s16 AdvanceX;
  kbts_s16 AdvanceY;
} kbts__resolved_value_record;

kbts__unpacked_value_record kbts__UnpackValueRecord(void *Parent, kbts_u16 Format, kbts_u16 *Record);

kbts_s16 kbts__FloatToFixed2_14(float X);

float kbts__Fixed2_14ToFloat(kbts_s16 X);

float kbts__ItemVariationStoreDelta(kbts__item_variation_store *Store, kbts_un DeltaSetOuterIndex, kbts_un DeltaSetInnerIndex, kbts_s16 *VariationVectorNormalized);

float kbts__ResolveDevice(kbts__item_variation_store *Store, kbts_s16 *VariationVectorNormalized, kbts__device *Device);

kbts__resolved_value_record kbts__ResolveValueRecord(kbts_shape_scratchpad *Scratchpad, void *Parent, kbts_u16 Format, kbts_u16 *Record);

kbts__unpacked_reverse_chain_substitution kbts__UnpackReverseChainSubstitution(kbts__reverse_chain_substitution *Subst, int ByteSwap);

kbts__unpacked_chained_sequence_rule kbts__UnpackChainedSequenceRule(kbts__chained_sequence_rule *Rule, int ByteSwap);

kbts__unpacked_chained_sequence_context_3 kbts__UnpackChainedSequenceContext3(kbts__chained_sequence_context_3 *Subst, int ByteSwap);

typedef struct kbts__unpacked_lookup
{
  kbts_u16 *SubtableOffsets;
  kbts__coverage *MarkFilteringSet;
  kbts_u16 Type;
  kbts_u16 Flags;
  kbts_u16 SubtableCount;
} kbts__unpacked_lookup;

kbts__unpacked_lookup kbts__UnpackLookup(kbts__gdef *Gdef, kbts__lookup *Lookup);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_UNPACK
