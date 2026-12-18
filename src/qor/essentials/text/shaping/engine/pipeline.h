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

// doc: docs/src/qor/essentials/text/shaping/engine/pipeline.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_PIPELINE
#define QOR_PP_H_TEXT_SHAPING_ENGINE_PIPELINE

typedef kbts_u8 kbts__reph_position;
enum kbts__reph_position_enum
{
  KBTS__REPH_POSITION_AFTER_POST,
  KBTS__REPH_POSITION_BEFORE_POST,
  KBTS__REPH_POSITION_BEFORE_SUBJOINED,
  KBTS__REPH_POSITION_AFTER_SUBJOINED,
  KBTS__REPH_POSITION_AFTER_MAIN,

  KBTS__REPH_POSITION_COUNT,
};

typedef kbts_u8 kbts__reph_encoding;
enum kbts__reph_encoding_enum
{
  KBTS__REPH_ENCODING_IMPLICIT,
  KBTS__REPH_ENCODING_EXPLICIT,
  KBTS__REPH_ENCODING_LOGICAL_REPHA,
  KBTS__REPH_ENCODING_VISUAL_REPHA,

  KBTS__REPH_ENCODING_COUNT,
};

typedef kbts_u8 kbts__syllabic_position;
enum kbts__syllabic_position_enum
{
  KBTS__SYLLABIC_POSITION_NONE,

  KBTS__SYLLABIC_POSITION_RA_TO_BECOME_REPH,

  KBTS__SYLLABIC_POSITION_PREBASE_MATRA,
  KBTS__SYLLABIC_POSITION_PREBASE_CONSONANT,

  KBTS__SYLLABIC_POSITION_SYLLABLE_BASE,
  KBTS__SYLLABIC_POSITION_AFTER_MAIN,

  KBTS__SYLLABIC_POSITION_ABOVEBASE_CONSONANT,

  KBTS__SYLLABIC_POSITION_BEFORE_SUBJOINED,
  KBTS__SYLLABIC_POSITION_BELOWBASE_CONSONANT,
  KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED,

  KBTS__SYLLABIC_POSITION_BEFORE_POST,
  KBTS__SYLLABIC_POSITION_POSTBASE_CONSONANT,
  KBTS__SYLLABIC_POSITION_AFTER_POST,

  KBTS__SYLLABIC_POSITION_FINAL_CONSONANT,
  KBTS__SYLLABIC_POSITION_SMVD,

  KBTS__SYLLABIC_POSITION_COUNT,
};


typedef kbts_u32 kbts__feature_id;
enum kbts__feature_id_enum
{
  KBTS__FEATURE_ID_UNREGISTERED, // Features that aren't pre-defined in the OpenType spec
  KBTS__FEATURE_ID_isol, // Isolated Forms
  KBTS__FEATURE_ID_fina, // Terminal Forms
  KBTS__FEATURE_ID_fin2, // Terminal Forms #2
  KBTS__FEATURE_ID_fin3, // Terminal Forms #3
  KBTS__FEATURE_ID_medi, // Medial Forms
  KBTS__FEATURE_ID_med2, // Medial Forms #2
  KBTS__FEATURE_ID_init, // Initial Forms
  KBTS__FEATURE_ID_ljmo, // Leading Jamo Forms
  KBTS__FEATURE_ID_vjmo, // Vowel Jamo Forms
  KBTS__FEATURE_ID_tjmo, // Trailing Jamo Forms
  KBTS__FEATURE_ID_rphf, // Reph Form
  KBTS__FEATURE_ID_blwf, // Below-base Forms
  KBTS__FEATURE_ID_half, // Half Forms
  KBTS__FEATURE_ID_pstf, // Post-base Forms
  KBTS__FEATURE_ID_abvf, // Above-base Forms
  KBTS__FEATURE_ID_pref, // Pre-base Forms
  KBTS__FEATURE_ID_numr, // Numerators
  KBTS__FEATURE_ID_frac, // Fractions
  KBTS__FEATURE_ID_dnom, // Denominators
  KBTS__FEATURE_ID_cfar, // Conjunct Form After Ro
  KBTS__FEATURE_ID_aalt, // Access All Alternates
  KBTS__FEATURE_ID_abvm, // Above-base Mark Positioning
  KBTS__FEATURE_ID_abvs, // Above-base Substitutions
  KBTS__FEATURE_ID_afrc, // Alternative Fractions
  KBTS__FEATURE_ID_akhn, // Akhand
  KBTS__FEATURE_ID_apkn, // Kerning for Alternate Proportional Widths
  KBTS__FEATURE_ID_blwm, // Below-base Mark Positioning
  KBTS__FEATURE_ID_blws, // Below-base Substitutions
  KBTS__FEATURE_ID_calt, // Contextual Alternates
  KBTS__FEATURE_ID_case, // Case-sensitive Forms
  KBTS__FEATURE_ID_ccmp, // Glyph Composition / Decomposition
  KBTS__FEATURE_ID_chws, // Contextual Half-width Spacing
  KBTS__FEATURE_ID_cjct, // Conjunct Forms
  KBTS__FEATURE_ID_clig, // Contextual Ligatures
  KBTS__FEATURE_ID_cpct, // Centered CJK Punctuation
  KBTS__FEATURE_ID_cpsp, // Capital Spacing
  KBTS__FEATURE_ID_cswh, // Contextual Swash
  KBTS__FEATURE_ID_curs, // Cursive Positioning
  KBTS__FEATURE_ID_cv01, // Character Variant 1
  KBTS__FEATURE_ID_cv02, // Character Variant 2
  KBTS__FEATURE_ID_cv03, // Character Variant 3
  KBTS__FEATURE_ID_cv04, // Character Variant 4
  KBTS__FEATURE_ID_cv05, // Character Variant 5
  KBTS__FEATURE_ID_cv06, // Character Variant 6
  KBTS__FEATURE_ID_cv07, // Character Variant 7
  KBTS__FEATURE_ID_cv08, // Character Variant 8
  KBTS__FEATURE_ID_cv09, // Character Variant 9
  KBTS__FEATURE_ID_cv10, // Character Variant 10
  KBTS__FEATURE_ID_cv11, // Character Variant 11
  KBTS__FEATURE_ID_cv12, // Character Variant 12
  KBTS__FEATURE_ID_cv13, // Character Variant 13
  KBTS__FEATURE_ID_cv14, // Character Variant 14
  KBTS__FEATURE_ID_cv15, // Character Variant 15
  KBTS__FEATURE_ID_cv16, // Character Variant 16
  KBTS__FEATURE_ID_cv17, // Character Variant 17
  KBTS__FEATURE_ID_cv18, // Character Variant 18
  KBTS__FEATURE_ID_cv19, // Character Variant 19
  KBTS__FEATURE_ID_cv20, // Character Variant 20
  KBTS__FEATURE_ID_cv21, // Character Variant 21
  KBTS__FEATURE_ID_cv22, // Character Variant 22
  KBTS__FEATURE_ID_cv23, // Character Variant 23
  KBTS__FEATURE_ID_cv24, // Character Variant 24
  KBTS__FEATURE_ID_cv25, // Character Variant 25
  KBTS__FEATURE_ID_cv26, // Character Variant 26
  KBTS__FEATURE_ID_cv27, // Character Variant 27
  KBTS__FEATURE_ID_cv28, // Character Variant 28
  KBTS__FEATURE_ID_cv29, // Character Variant 29
  KBTS__FEATURE_ID_cv30, // Character Variant 30
  KBTS__FEATURE_ID_cv31, // Character Variant 31
  KBTS__FEATURE_ID_cv32, // Character Variant 32
  KBTS__FEATURE_ID_cv33, // Character Variant 33
  KBTS__FEATURE_ID_cv34, // Character Variant 34
  KBTS__FEATURE_ID_cv35, // Character Variant 35
  KBTS__FEATURE_ID_cv36, // Character Variant 36
  KBTS__FEATURE_ID_cv37, // Character Variant 37
  KBTS__FEATURE_ID_cv38, // Character Variant 38
  KBTS__FEATURE_ID_cv39, // Character Variant 39
  KBTS__FEATURE_ID_cv40, // Character Variant 40
  KBTS__FEATURE_ID_cv41, // Character Variant 41
  KBTS__FEATURE_ID_cv42, // Character Variant 42
  KBTS__FEATURE_ID_cv43, // Character Variant 43
  KBTS__FEATURE_ID_cv44, // Character Variant 44
  KBTS__FEATURE_ID_cv45, // Character Variant 45
  KBTS__FEATURE_ID_cv46, // Character Variant 46
  KBTS__FEATURE_ID_cv47, // Character Variant 47
  KBTS__FEATURE_ID_cv48, // Character Variant 48
  KBTS__FEATURE_ID_cv49, // Character Variant 49
  KBTS__FEATURE_ID_cv50, // Character Variant 50
  KBTS__FEATURE_ID_cv51, // Character Variant 51
  KBTS__FEATURE_ID_cv52, // Character Variant 52
  KBTS__FEATURE_ID_cv53, // Character Variant 53
  KBTS__FEATURE_ID_cv54, // Character Variant 54
  KBTS__FEATURE_ID_cv55, // Character Variant 55
  KBTS__FEATURE_ID_cv56, // Character Variant 56
  KBTS__FEATURE_ID_cv57, // Character Variant 57
  KBTS__FEATURE_ID_cv58, // Character Variant 58
  KBTS__FEATURE_ID_cv59, // Character Variant 59
  KBTS__FEATURE_ID_cv60, // Character Variant 60
  KBTS__FEATURE_ID_cv61, // Character Variant 61
  KBTS__FEATURE_ID_cv62, // Character Variant 62
  KBTS__FEATURE_ID_cv63, // Character Variant 63
  KBTS__FEATURE_ID_cv64, // Character Variant 64
  KBTS__FEATURE_ID_cv65, // Character Variant 65
  KBTS__FEATURE_ID_cv66, // Character Variant 66
  KBTS__FEATURE_ID_cv67, // Character Variant 67
  KBTS__FEATURE_ID_cv68, // Character Variant 68
  KBTS__FEATURE_ID_cv69, // Character Variant 69
  KBTS__FEATURE_ID_cv70, // Character Variant 70
  KBTS__FEATURE_ID_cv71, // Character Variant 71
  KBTS__FEATURE_ID_cv72, // Character Variant 72
  KBTS__FEATURE_ID_cv73, // Character Variant 73
  KBTS__FEATURE_ID_cv74, // Character Variant 74
  KBTS__FEATURE_ID_cv75, // Character Variant 75
  KBTS__FEATURE_ID_cv76, // Character Variant 76
  KBTS__FEATURE_ID_cv77, // Character Variant 77
  KBTS__FEATURE_ID_cv78, // Character Variant 78
  KBTS__FEATURE_ID_cv79, // Character Variant 79
  KBTS__FEATURE_ID_cv80, // Character Variant 80
  KBTS__FEATURE_ID_cv81, // Character Variant 81
  KBTS__FEATURE_ID_cv82, // Character Variant 82
  KBTS__FEATURE_ID_cv83, // Character Variant 83
  KBTS__FEATURE_ID_cv84, // Character Variant 84
  KBTS__FEATURE_ID_cv85, // Character Variant 85
  KBTS__FEATURE_ID_cv86, // Character Variant 86
  KBTS__FEATURE_ID_cv87, // Character Variant 87
  KBTS__FEATURE_ID_cv88, // Character Variant 88
  KBTS__FEATURE_ID_cv89, // Character Variant 89
  KBTS__FEATURE_ID_cv90, // Character Variant 90
  KBTS__FEATURE_ID_cv91, // Character Variant 91
  KBTS__FEATURE_ID_cv92, // Character Variant 92
  KBTS__FEATURE_ID_cv93, // Character Variant 93
  KBTS__FEATURE_ID_cv94, // Character Variant 94
  KBTS__FEATURE_ID_cv95, // Character Variant 95
  KBTS__FEATURE_ID_cv96, // Character Variant 96
  KBTS__FEATURE_ID_cv97, // Character Variant 97
  KBTS__FEATURE_ID_cv98, // Character Variant 98
  KBTS__FEATURE_ID_cv99, // Character Variant 99
  KBTS__FEATURE_ID_c2pc, // Petite Capitals From Capitals
  KBTS__FEATURE_ID_c2sc, // Small Capitals From Capitals
  KBTS__FEATURE_ID_dist, // Distances
  KBTS__FEATURE_ID_dlig, // Discretionary Ligatures
  KBTS__FEATURE_ID_dtls, // Dotless Forms
  KBTS__FEATURE_ID_expt, // Expert Forms
  KBTS__FEATURE_ID_falt, // Final Glyph on Line Alternates
  KBTS__FEATURE_ID_flac, // Flattened Accent Forms
  KBTS__FEATURE_ID_fwid, // Full Widths
  KBTS__FEATURE_ID_haln, // Halant Forms
  KBTS__FEATURE_ID_halt, // Alternate Half Widths
  KBTS__FEATURE_ID_hist, // Historical Forms
  KBTS__FEATURE_ID_hkna, // Horizontal Kana Alternates
  KBTS__FEATURE_ID_hlig, // Historical Ligatures
  KBTS__FEATURE_ID_hngl, // Hangul
  KBTS__FEATURE_ID_hojo, // Hojo Kanji Forms (JIS X 0212-1990 Kanji Forms)
  KBTS__FEATURE_ID_hwid, // Half Widths
  KBTS__FEATURE_ID_ital, // Italics
  KBTS__FEATURE_ID_jalt, // Justification Alternates
  KBTS__FEATURE_ID_jp78, // JIS78 Forms
  KBTS__FEATURE_ID_jp83, // JIS83 Forms
  KBTS__FEATURE_ID_jp90, // JIS90 Forms
  KBTS__FEATURE_ID_jp04, // JIS2004 Forms
  KBTS__FEATURE_ID_kern, // Kerning
  KBTS__FEATURE_ID_lfbd, // Left Bounds
  KBTS__FEATURE_ID_liga, // Standard Ligatures
  KBTS__FEATURE_ID_lnum, // Lining Figures
  KBTS__FEATURE_ID_locl, // Localized Forms
  KBTS__FEATURE_ID_ltra, // Left-to-right Alternates
  KBTS__FEATURE_ID_ltrm, // Left-to-right Mirrored Forms
  KBTS__FEATURE_ID_mark, // Mark Positioning
  KBTS__FEATURE_ID_mgrk, // Mathematical Greek
  KBTS__FEATURE_ID_mkmk, // Mark to Mark Positioning
  KBTS__FEATURE_ID_mset, // Mark Positioning via Substitution
  KBTS__FEATURE_ID_nalt, // Alternate Annotation Forms
  KBTS__FEATURE_ID_nlck, // NLC Kanji Forms
  KBTS__FEATURE_ID_nukt, // Nukta Forms
  KBTS__FEATURE_ID_onum, // Oldstyle Figures
  KBTS__FEATURE_ID_opbd, // Optical Bounds
  KBTS__FEATURE_ID_ordn, // Ordinals
  KBTS__FEATURE_ID_ornm, // Ornaments
  KBTS__FEATURE_ID_palt, // Proportional Alternate Widths
  KBTS__FEATURE_ID_pcap, // Petite Capitals
  KBTS__FEATURE_ID_pkna, // Proportional Kana
  KBTS__FEATURE_ID_pnum, // Proportional Figures
  KBTS__FEATURE_ID_pres, // Pre-base Substitutions
  KBTS__FEATURE_ID_psts, // Post-base Substitutions
  KBTS__FEATURE_ID_pwid, // Proportional Widths
  KBTS__FEATURE_ID_qwid, // Quarter Widths
  KBTS__FEATURE_ID_rand, // Randomize
  KBTS__FEATURE_ID_rclt, // Required Contextual Alternates
  KBTS__FEATURE_ID_rkrf, // Rakar Forms
  KBTS__FEATURE_ID_rlig, // Required Ligatures
  KBTS__FEATURE_ID_rtbd, // Right Bounds
  KBTS__FEATURE_ID_rtla, // Right-to-left Alternates
  KBTS__FEATURE_ID_rtlm, // Right-to-left Mirrored Forms
  KBTS__FEATURE_ID_ruby, // Ruby Notation Forms
  KBTS__FEATURE_ID_rvrn, // Required Variation Alternates
  KBTS__FEATURE_ID_salt, // Stylistic Alternates
  KBTS__FEATURE_ID_sinf, // Scientific Inferiors
  KBTS__FEATURE_ID_size, // Optical size
  KBTS__FEATURE_ID_smcp, // Small Capitals
  KBTS__FEATURE_ID_smpl, // Simplified Forms
  KBTS__FEATURE_ID_ss01, // Stylistic Set 1
  KBTS__FEATURE_ID_ss02, // Stylistic Set 2
  KBTS__FEATURE_ID_ss03, // Stylistic Set 3
  KBTS__FEATURE_ID_ss04, // Stylistic Set 4
  KBTS__FEATURE_ID_ss05, // Stylistic Set 5
  KBTS__FEATURE_ID_ss06, // Stylistic Set 6
  KBTS__FEATURE_ID_ss07, // Stylistic Set 7
  KBTS__FEATURE_ID_ss08, // Stylistic Set 8
  KBTS__FEATURE_ID_ss09, // Stylistic Set 9
  KBTS__FEATURE_ID_ss10, // Stylistic Set 10
  KBTS__FEATURE_ID_ss11, // Stylistic Set 11
  KBTS__FEATURE_ID_ss12, // Stylistic Set 12
  KBTS__FEATURE_ID_ss13, // Stylistic Set 13
  KBTS__FEATURE_ID_ss14, // Stylistic Set 14
  KBTS__FEATURE_ID_ss15, // Stylistic Set 15
  KBTS__FEATURE_ID_ss16, // Stylistic Set 16
  KBTS__FEATURE_ID_ss17, // Stylistic Set 17
  KBTS__FEATURE_ID_ss18, // Stylistic Set 18
  KBTS__FEATURE_ID_ss19, // Stylistic Set 19
  KBTS__FEATURE_ID_ss20, // Stylistic Set 20
  KBTS__FEATURE_ID_ssty, // Math Script-style Alternates
  KBTS__FEATURE_ID_stch, // Stretching Glyph Decomposition
  KBTS__FEATURE_ID_subs, // Subscript
  KBTS__FEATURE_ID_sups, // Superscript
  KBTS__FEATURE_ID_swsh, // Swash
  KBTS__FEATURE_ID_test, // Test features, only for development
  KBTS__FEATURE_ID_titl, // Titling
  KBTS__FEATURE_ID_tnam, // Traditional Name Forms
  KBTS__FEATURE_ID_tnum, // Tabular Figures
  KBTS__FEATURE_ID_trad, // Traditional Forms
  KBTS__FEATURE_ID_twid, // Third Widths
  KBTS__FEATURE_ID_unic, // Unicase
  KBTS__FEATURE_ID_valt, // Alternate Vertical Metrics
  KBTS__FEATURE_ID_vapk, // Kerning for Alternate Proportional Vertical Metrics
  KBTS__FEATURE_ID_vatu, // Vattu Variants
  KBTS__FEATURE_ID_vchw, // Vertical Contextual Half-width Spacing
  KBTS__FEATURE_ID_vert, // Vertical Alternates
  KBTS__FEATURE_ID_vhal, // Alternate Vertical Half Metrics
  KBTS__FEATURE_ID_vkna, // Vertical Kana Alternates
  KBTS__FEATURE_ID_vkrn, // Vertical Kerning
  KBTS__FEATURE_ID_vpal, // Proportional Alternate Vertical Metrics
  KBTS__FEATURE_ID_vrt2, // Vertical Alternates and Rotation
  KBTS__FEATURE_ID_vrtr, // Vertical Alternates for Rotation
  KBTS__FEATURE_ID_zero, // Slashed Zero
  KBTS__FEATURE_ID_COUNT,
};

typedef struct kbts__feature_set
{
  kbts_u64 Flags[(KBTS__FEATURE_ID_COUNT + 63) / 64];
} kbts__feature_set;
typedef kbts_u8 kbts__op_kind;
enum kbts__op_kind_enum
{
  KBTS__OP_KIND_END,
  KBTS__OP_KIND_PRE_NORMALIZE_DOTTED_CIRCLES,
  KBTS__OP_KIND_NORMALIZE,
  KBTS__OP_KIND_NORMALIZE_HANGUL,
  KBTS__OP_KIND_FLAG_JOINING_LETTERS,
  KBTS__OP_KIND_BEGIN_GSUB,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES_WITH_USER,
  KBTS__OP_KIND_GPOS_METRICS,
  KBTS__OP_KIND_GPOS_FEATURES,
  KBTS__OP_KIND_POST_GPOS_FIXUP,
  KBTS__OP_KIND_STCH_POSTPASS,
  KBTS__OP_KIND_BEGIN_CLUSTER,
  KBTS__OP_KIND_END_CLUSTER,
  KBTS__OP_KIND_END_SYLLABLE,
  KBTS__OP_KIND_COUNT,
};
typedef struct kbts__feature_stage
{
  kbts_u32 FeatureCount;
  kbts__feature_set Features;
} kbts__feature_stage;
typedef struct kbts__op_list
{
  kbts_u32 TotalFeatureCount;
  kbts_u32 FeatureStageCount;
  kbts__feature_stage *FeatureStages;
  kbts_u32 OpCount;
  kbts__op_kind *Ops;
} kbts__op_list;
static kbts__op_kind kbts__Ops_Default[] = {
  KBTS__OP_KIND_NORMALIZE,
  KBTS__OP_KIND_BEGIN_GSUB,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES_WITH_USER,
  KBTS__OP_KIND_GPOS_METRICS,
  KBTS__OP_KIND_GPOS_FEATURES,
  KBTS__OP_KIND_POST_GPOS_FIXUP,
};
static kbts__feature_stage kbts__FeatureStages_Default[] = {
  {1, {{0ull, 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(rvrn)}}},
  {19, {{0ull | KBTS__FEATURE_FLAG0(frac) | KBTS__FEATURE_FLAG0(numr) | KBTS__FEATURE_FLAG0(dnom) | KBTS__FEATURE_FLAG0(ccmp) | KBTS__FEATURE_FLAG0(clig) | KBTS__FEATURE_FLAG0(calt) | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(ltra) | KBTS__FEATURE_FLAG2(ltrm) | KBTS__FEATURE_FLAG2(locl) | KBTS__FEATURE_FLAG2(rlig) | KBTS__FEATURE_FLAG2(liga) | KBTS__FEATURE_FLAG2(rclt) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern), 0ull}}},
  {7, {{0ull | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern), 0ull}}},
};
static kbts__op_list kbts__OpList_Default = {27, KBTS__ARRAY_LENGTH(kbts__FeatureStages_Default), kbts__FeatureStages_Default, KBTS__ARRAY_LENGTH(kbts__Ops_Default), kbts__Ops_Default};
static kbts__op_kind kbts__Ops_Hangul[] = {
  KBTS__OP_KIND_NORMALIZE,
  KBTS__OP_KIND_NORMALIZE_HANGUL,
  KBTS__OP_KIND_BEGIN_GSUB,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES_WITH_USER,
  KBTS__OP_KIND_GPOS_METRICS,
  KBTS__OP_KIND_GPOS_FEATURES,
  KBTS__OP_KIND_POST_GPOS_FIXUP,
};
static kbts__feature_stage kbts__FeatureStages_Hangul[] = {
  {1, {{0ull, 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(rvrn)}}},
  {21, {{0ull | KBTS__FEATURE_FLAG0(frac) | KBTS__FEATURE_FLAG0(numr) | KBTS__FEATURE_FLAG0(dnom) | KBTS__FEATURE_FLAG0(ljmo) | KBTS__FEATURE_FLAG0(vjmo) | KBTS__FEATURE_FLAG0(tjmo) | KBTS__FEATURE_FLAG0(ccmp) | KBTS__FEATURE_FLAG0(clig) | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(ltra) | KBTS__FEATURE_FLAG2(ltrm) | KBTS__FEATURE_FLAG2(rlig) | KBTS__FEATURE_FLAG2(liga) | KBTS__FEATURE_FLAG2(locl) | KBTS__FEATURE_FLAG2(rclt) | KBTS__FEATURE_FLAG2(mkmk) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern), 0ull}}},
  {7, {{0ull | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(mkmk) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern), 0ull}}},
};
static kbts__op_list kbts__OpList_Hangul = {29, KBTS__ARRAY_LENGTH(kbts__FeatureStages_Hangul), kbts__FeatureStages_Hangul, KBTS__ARRAY_LENGTH(kbts__Ops_Hangul), kbts__Ops_Hangul};
static kbts__op_kind kbts__Ops_ArabicRclt[] = {
  KBTS__OP_KIND_NORMALIZE,
  KBTS__OP_KIND_FLAG_JOINING_LETTERS,
  KBTS__OP_KIND_BEGIN_GSUB,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES_WITH_USER,
  KBTS__OP_KIND_GPOS_METRICS,
  KBTS__OP_KIND_GPOS_FEATURES,
  KBTS__OP_KIND_STCH_POSTPASS,
  KBTS__OP_KIND_POST_GPOS_FIXUP,
};
static kbts__feature_stage kbts__FeatureStages_ArabicRclt[] = {
  {1, {{0ull, 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(rvrn)}}},
  {5, {{0ull | KBTS__FEATURE_FLAG0(frac) | KBTS__FEATURE_FLAG0(numr) | KBTS__FEATURE_FLAG0(dnom), 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(rtla) | KBTS__FEATURE_FLAG3(rtlm)}}},
  {1, {{0ull, 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(stch)}}},
  {2, {{0ull | KBTS__FEATURE_FLAG0(ccmp), 0ull, 0ull | KBTS__FEATURE_FLAG2(locl), 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(isol), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(fina), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(fin2), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(fin3), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(medi), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(med2), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(init), 0ull, 0ull, 0ull}}},
  {1, {{0ull, 0ull, 0ull | KBTS__FEATURE_FLAG2(rlig), 0ull}}},
  {12, {{0ull | KBTS__FEATURE_FLAG0(calt) | KBTS__FEATURE_FLAG0(clig) | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(liga) | KBTS__FEATURE_FLAG2(mset) | KBTS__FEATURE_FLAG2(rclt) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern), 0ull}}},
  {7, {{0ull | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern), 0ull}}},
};
static kbts__op_list kbts__OpList_ArabicRclt = {36, KBTS__ARRAY_LENGTH(kbts__FeatureStages_ArabicRclt), kbts__FeatureStages_ArabicRclt, KBTS__ARRAY_LENGTH(kbts__Ops_ArabicRclt), kbts__Ops_ArabicRclt};
static kbts__op_kind kbts__Ops_ArabicNoRclt[] = {
  KBTS__OP_KIND_NORMALIZE,
  KBTS__OP_KIND_FLAG_JOINING_LETTERS,
  KBTS__OP_KIND_BEGIN_GSUB,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES_WITH_USER,
  KBTS__OP_KIND_GPOS_METRICS,
  KBTS__OP_KIND_GPOS_FEATURES,
  KBTS__OP_KIND_STCH_POSTPASS,
  KBTS__OP_KIND_POST_GPOS_FIXUP,
};
static kbts__feature_stage kbts__FeatureStages_ArabicNoRclt[] = {
  {1, {{0ull, 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(rvrn)}}},
  {5, {{0ull | KBTS__FEATURE_FLAG0(frac) | KBTS__FEATURE_FLAG0(numr) | KBTS__FEATURE_FLAG0(dnom), 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(rtla) | KBTS__FEATURE_FLAG3(rtlm)}}},
  {1, {{0ull, 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(stch)}}},
  {2, {{0ull | KBTS__FEATURE_FLAG0(ccmp), 0ull, 0ull | KBTS__FEATURE_FLAG2(locl), 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(isol), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(fina), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(fin2), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(fin3), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(medi), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(med2), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(init), 0ull, 0ull, 0ull}}},
  {1, {{0ull, 0ull, 0ull | KBTS__FEATURE_FLAG2(rlig), 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(calt), 0ull, 0ull, 0ull}}},
  {10, {{0ull | KBTS__FEATURE_FLAG0(clig) | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(liga) | KBTS__FEATURE_FLAG2(mset) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern), 0ull}}},
  {7, {{0ull | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern), 0ull}}},
};
static kbts__op_list kbts__OpList_ArabicNoRclt = {35, KBTS__ARRAY_LENGTH(kbts__FeatureStages_ArabicNoRclt), kbts__FeatureStages_ArabicNoRclt, KBTS__ARRAY_LENGTH(kbts__Ops_ArabicNoRclt), kbts__Ops_ArabicNoRclt};
static kbts__op_kind kbts__Ops_Indic[] = {
  KBTS__OP_KIND_PRE_NORMALIZE_DOTTED_CIRCLES,
  KBTS__OP_KIND_NORMALIZE,
  KBTS__OP_KIND_BEGIN_GSUB,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_BEGIN_CLUSTER,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_END_CLUSTER,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_END_SYLLABLE,
  KBTS__OP_KIND_GSUB_FEATURES_WITH_USER,
  KBTS__OP_KIND_GPOS_METRICS,
  KBTS__OP_KIND_GPOS_FEATURES,
  KBTS__OP_KIND_POST_GPOS_FIXUP,
};
static kbts__feature_stage kbts__FeatureStages_Indic[] = {
  {1, {{0ull, 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(rvrn)}}},
  {5, {{0ull | KBTS__FEATURE_FLAG0(frac) | KBTS__FEATURE_FLAG0(numr) | KBTS__FEATURE_FLAG0(dnom), 0ull, 0ull | KBTS__FEATURE_FLAG2(ltra) | KBTS__FEATURE_FLAG2(ltrm), 0ull}}},
  {1, {{0ull, 0ull, 0ull | KBTS__FEATURE_FLAG2(nukt), 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(akhn), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(rphf), 0ull, 0ull, 0ull}}},
  {1, {{0ull, 0ull, 0ull | KBTS__FEATURE_FLAG2(rkrf), 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(pref), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(blwf), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(abvf), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(half), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(pstf), 0ull, 0ull, 0ull}}},
  {1, {{0ull, 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(vatu)}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(cjct), 0ull, 0ull, 0ull}}},
  {6, {{0ull | KBTS__FEATURE_FLAG0(abvs) | KBTS__FEATURE_FLAG0(blws) | KBTS__FEATURE_FLAG0(init), 0ull, 0ull | KBTS__FEATURE_FLAG2(haln) | KBTS__FEATURE_FLAG2(pres) | KBTS__FEATURE_FLAG2(psts), 0ull}}},
  {12, {{0ull | KBTS__FEATURE_FLAG0(calt) | KBTS__FEATURE_FLAG0(clig) | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(locl) | KBTS__FEATURE_FLAG2(rlig) | KBTS__FEATURE_FLAG2(rclt) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern), 0ull}}},
  {7, {{0ull | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern), 0ull}}},
};
static kbts__op_list kbts__OpList_Indic = {42, KBTS__ARRAY_LENGTH(kbts__FeatureStages_Indic), kbts__FeatureStages_Indic, KBTS__ARRAY_LENGTH(kbts__Ops_Indic), kbts__Ops_Indic};
static kbts__op_kind kbts__Ops_Khmer[] = {
  KBTS__OP_KIND_PRE_NORMALIZE_DOTTED_CIRCLES,
  KBTS__OP_KIND_NORMALIZE,
  KBTS__OP_KIND_BEGIN_GSUB,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_BEGIN_CLUSTER,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_END_CLUSTER,
  KBTS__OP_KIND_END_SYLLABLE,
  KBTS__OP_KIND_GSUB_FEATURES_WITH_USER,
  KBTS__OP_KIND_GPOS_METRICS,
  KBTS__OP_KIND_GPOS_FEATURES,
  KBTS__OP_KIND_POST_GPOS_FIXUP,
};
static kbts__feature_stage kbts__FeatureStages_Khmer[] = {
  {1, {{0ull, 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(rvrn)}}},
  {5, {{0ull | KBTS__FEATURE_FLAG0(frac) | KBTS__FEATURE_FLAG0(numr) | KBTS__FEATURE_FLAG0(dnom), 0ull, 0ull | KBTS__FEATURE_FLAG2(ltra) | KBTS__FEATURE_FLAG2(ltrm), 0ull}}},
  {7, {{0ull | KBTS__FEATURE_FLAG0(ccmp) | KBTS__FEATURE_FLAG0(pref) | KBTS__FEATURE_FLAG0(blwf) | KBTS__FEATURE_FLAG0(abvf) | KBTS__FEATURE_FLAG0(pstf) | KBTS__FEATURE_FLAG0(cfar), 0ull, 0ull | KBTS__FEATURE_FLAG2(locl), 0ull}}},
  {15, {{0ull | KBTS__FEATURE_FLAG0(abvs) | KBTS__FEATURE_FLAG0(blws) | KBTS__FEATURE_FLAG0(calt) | KBTS__FEATURE_FLAG0(clig) | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(pres) | KBTS__FEATURE_FLAG2(psts) | KBTS__FEATURE_FLAG2(rclt) | KBTS__FEATURE_FLAG2(rlig) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk), 0ull}}},
  {7, {{0ull | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk), 0ull}}},
};
static kbts__op_list kbts__OpList_Khmer = {35, KBTS__ARRAY_LENGTH(kbts__FeatureStages_Khmer), kbts__FeatureStages_Khmer, KBTS__ARRAY_LENGTH(kbts__Ops_Khmer), kbts__Ops_Khmer};
static kbts__op_kind kbts__Ops_Myanmar[] = {
  KBTS__OP_KIND_PRE_NORMALIZE_DOTTED_CIRCLES,
  KBTS__OP_KIND_NORMALIZE,
  KBTS__OP_KIND_BEGIN_GSUB,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_BEGIN_CLUSTER,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_END_CLUSTER,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_END_SYLLABLE,
  KBTS__OP_KIND_GSUB_FEATURES_WITH_USER,
  KBTS__OP_KIND_GPOS_METRICS,
  KBTS__OP_KIND_GPOS_FEATURES,
  KBTS__OP_KIND_POST_GPOS_FIXUP,
};
static kbts__feature_stage kbts__FeatureStages_Myanmar[] = {
  {1, {{0ull, 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(rvrn)}}},
  {5, {{0ull | KBTS__FEATURE_FLAG0(frac) | KBTS__FEATURE_FLAG0(numr) | KBTS__FEATURE_FLAG0(dnom), 0ull, 0ull | KBTS__FEATURE_FLAG2(ltra) | KBTS__FEATURE_FLAG2(ltrm), 0ull}}},
  {2, {{0ull | KBTS__FEATURE_FLAG0(ccmp), 0ull, 0ull | KBTS__FEATURE_FLAG2(locl), 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(rphf), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(pref), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(blwf), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(pstf), 0ull, 0ull, 0ull}}},
  {16, {{0ull | KBTS__FEATURE_FLAG0(abvs) | KBTS__FEATURE_FLAG0(blws) | KBTS__FEATURE_FLAG0(calt) | KBTS__FEATURE_FLAG0(clig) | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(pres) | KBTS__FEATURE_FLAG2(psts) | KBTS__FEATURE_FLAG2(rlig) | KBTS__FEATURE_FLAG2(liga) | KBTS__FEATURE_FLAG2(rclt) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk), 0ull}}},
  {7, {{0ull | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk), 0ull}}},
};
static kbts__op_list kbts__OpList_Myanmar = {35, KBTS__ARRAY_LENGTH(kbts__FeatureStages_Myanmar), kbts__FeatureStages_Myanmar, KBTS__ARRAY_LENGTH(kbts__Ops_Myanmar), kbts__Ops_Myanmar};
static kbts__op_kind kbts__Ops_Tibetan[] = {
  KBTS__OP_KIND_BEGIN_GSUB,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES_WITH_USER,
  KBTS__OP_KIND_GPOS_METRICS,
  KBTS__OP_KIND_GPOS_FEATURES,
  KBTS__OP_KIND_POST_GPOS_FIXUP,
};
static kbts__feature_stage kbts__FeatureStages_Tibetan[] = {
  {1, {{0ull, 0ull, 0ull | KBTS__FEATURE_FLAG2(locl), 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(ccmp), 0ull, 0ull, 0ull}}},
  {8, {{0ull | KBTS__FEATURE_FLAG0(abvs) | KBTS__FEATURE_FLAG0(blws) | KBTS__FEATURE_FLAG0(calt) | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm), 0ull, 0ull | KBTS__FEATURE_FLAG2(liga) | KBTS__FEATURE_FLAG2(kern) | KBTS__FEATURE_FLAG2(mkmk), 0ull}}},
  {4, {{0ull | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm), 0ull, 0ull | KBTS__FEATURE_FLAG2(kern) | KBTS__FEATURE_FLAG2(mkmk), 0ull}}},
};
static kbts__op_list kbts__OpList_Tibetan = {14, KBTS__ARRAY_LENGTH(kbts__FeatureStages_Tibetan), kbts__FeatureStages_Tibetan, KBTS__ARRAY_LENGTH(kbts__Ops_Tibetan), kbts__Ops_Tibetan};
static kbts__op_kind kbts__Ops_Use[] = {
  KBTS__OP_KIND_PRE_NORMALIZE_DOTTED_CIRCLES,
  KBTS__OP_KIND_NORMALIZE,
  KBTS__OP_KIND_FLAG_JOINING_LETTERS,
  KBTS__OP_KIND_BEGIN_GSUB,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_BEGIN_CLUSTER,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_END_CLUSTER,
  KBTS__OP_KIND_END_SYLLABLE,
  KBTS__OP_KIND_GSUB_FEATURES,
  KBTS__OP_KIND_GSUB_FEATURES_WITH_USER,
  KBTS__OP_KIND_GPOS_METRICS,
  KBTS__OP_KIND_GPOS_FEATURES,
  KBTS__OP_KIND_POST_GPOS_FIXUP,
};
static kbts__feature_stage kbts__FeatureStages_Use[] = {
  {1, {{0ull, 0ull, 0ull, 0ull | KBTS__FEATURE_FLAG3(rvrn)}}},
  {5, {{0ull | KBTS__FEATURE_FLAG0(frac) | KBTS__FEATURE_FLAG0(numr) | KBTS__FEATURE_FLAG0(dnom), 0ull, 0ull | KBTS__FEATURE_FLAG2(ltra) | KBTS__FEATURE_FLAG2(ltrm), 0ull}}},
  {4, {{0ull | KBTS__FEATURE_FLAG0(ccmp) | KBTS__FEATURE_FLAG0(akhn), 0ull, 0ull | KBTS__FEATURE_FLAG2(locl) | KBTS__FEATURE_FLAG2(nukt), 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(rphf), 0ull, 0ull, 0ull}}},
  {1, {{0ull | KBTS__FEATURE_FLAG0(pref), 0ull, 0ull, 0ull}}},
  {7, {{0ull | KBTS__FEATURE_FLAG0(abvf) | KBTS__FEATURE_FLAG0(blwf) | KBTS__FEATURE_FLAG0(cjct) | KBTS__FEATURE_FLAG0(half) | KBTS__FEATURE_FLAG0(pstf), 0ull, 0ull | KBTS__FEATURE_FLAG2(rkrf), 0ull | KBTS__FEATURE_FLAG3(vatu)}}},
  {4, {{0ull | KBTS__FEATURE_FLAG0(fina) | KBTS__FEATURE_FLAG0(init) | KBTS__FEATURE_FLAG0(isol) | KBTS__FEATURE_FLAG0(medi), 0ull, 0ull, 0ull}}},
  {24, {{0ull | KBTS__FEATURE_FLAG0(abvs) | KBTS__FEATURE_FLAG0(blws) | KBTS__FEATURE_FLAG0(calt) | KBTS__FEATURE_FLAG0(clig) | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs) | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(haln) | KBTS__FEATURE_FLAG2(pres) | KBTS__FEATURE_FLAG2(psts) | KBTS__FEATURE_FLAG2(liga) | KBTS__FEATURE_FLAG2(rclt) | KBTS__FEATURE_FLAG2(rlig) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk) | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk), 0ull}}},
  {7, {{0ull | KBTS__FEATURE_FLAG0(abvm) | KBTS__FEATURE_FLAG0(blwm) | KBTS__FEATURE_FLAG0(curs), 0ull, 0ull | KBTS__FEATURE_FLAG2(dist) | KBTS__FEATURE_FLAG2(kern) | KBTS__FEATURE_FLAG2(mark) | KBTS__FEATURE_FLAG2(mkmk), 0ull}}},
};
static kbts__op_list kbts__OpList_Use = {54, KBTS__ARRAY_LENGTH(kbts__FeatureStages_Use), kbts__FeatureStages_Use, KBTS__ARRAY_LENGTH(kbts__Ops_Use), kbts__Ops_Use};
#define KBTS__MAXIMUM_DECOMPOSITION_CODEPOINTS 6
typedef struct kbts__script_properties {
  kbts_u32 Tag;
  kbts_shaper Shaper;
} kbts__script_properties;

static kbts__script_properties kbts__ScriptProperties[KBTS_SCRIPT_COUNT] = {
  {KBTS_FOURCC(' ', ' ', ' ', ' '), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('a', 'd', 'l', 'm'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('a', 'h', 'o', 'm'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('h', 'l', 'u', 'w'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('a', 'r', 'a', 'b'), KBTS_SHAPER_ARABIC},
  {KBTS_FOURCC('a', 'r', 'm', 'n'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('a', 'v', 's', 't'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('b', 'a', 'l', 'i'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('b', 'a', 'm', 'u'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('b', 'a', 's', 's'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('b', 'a', 't', 'k'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('b', 'n', 'g', '2'), KBTS_SHAPER_INDIC},
  {KBTS_FOURCC('b', 'h', 'k', 's'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('b', 'o', 'p', 'o'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('b', 'r', 'a', 'h'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('b', 'u', 'g', 'i'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('b', 'u', 'h', 'd'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('c', 'a', 'n', 's'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('c', 'a', 'r', 'i'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('a', 'g', 'h', 'b'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('c', 'a', 'k', 'm'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('c', 'h', 'a', 'm'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('c', 'h', 'e', 'r'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('c', 'h', 'r', 's'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('h', 'a', 'n', 'i'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('c', 'o', 'p', 't'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('c', 'p', 'r', 't'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('c', 'p', 'm', 'n'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('c', 'y', 'r', 'l'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('D', 'F', 'L', 'T'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('D', 'F', 'L', 'T'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('d', 's', 'r', 't'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('d', 'e', 'v', '2'), KBTS_SHAPER_INDIC},
  {KBTS_FOURCC('d', 'i', 'a', 'k'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('d', 'o', 'g', 'r'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('d', 'u', 'p', 'l'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('e', 'g', 'y', 'p'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('e', 'l', 'b', 'a'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('e', 'l', 'y', 'm'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('e', 't', 'h', 'i'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('g', 'a', 'r', 'a'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('g', 'e', 'o', 'r'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('g', 'l', 'a', 'g'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('g', 'o', 't', 'h'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('g', 'r', 'a', 'n'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('g', 'r', 'e', 'k'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('g', 'j', 'r', '2'), KBTS_SHAPER_INDIC},
  {KBTS_FOURCC('g', 'o', 'n', 'g'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('g', 'u', 'r', '2'), KBTS_SHAPER_INDIC},
  {KBTS_FOURCC('g', 'u', 'k', 'h'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('h', 'a', 'n', 'g'), KBTS_SHAPER_HANGUL},
  {KBTS_FOURCC('r', 'o', 'h', 'g'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('h', 'a', 'n', 'o'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('h', 'a', 't', 'r'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('h', 'e', 'b', 'r'), KBTS_SHAPER_HEBREW},
  {KBTS_FOURCC('k', 'a', 'n', 'a'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('a', 'r', 'm', 'i'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('p', 'h', 'l', 'i'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('p', 'r', 't', 'i'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('j', 'a', 'v', 'a'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('k', 't', 'h', 'i'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('k', 'n', 'd', '2'), KBTS_SHAPER_INDIC},
  {KBTS_FOURCC('k', 'a', 'n', 'a'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('k', 'a', 'w', 'i'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('k', 'a', 'l', 'i'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('k', 'h', 'a', 'r'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('k', 'i', 't', 's'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('k', 'h', 'm', 'r'), KBTS_SHAPER_KHMER},
  {KBTS_FOURCC('k', 'h', 'o', 'j'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'i', 'n', 'd'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('k', 'r', 'a', 'i'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('l', 'a', 'o', ' '), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('l', 'a', 't', 'n'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('l', 'e', 'p', 'c'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('l', 'i', 'm', 'b'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('l', 'i', 'n', 'a'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('l', 'i', 'n', 'b'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('l', 'i', 's', 'u'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('l', 'y', 'c', 'i'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('l', 'y', 'd', 'i'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('m', 'a', 'h', 'j'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 'a', 'k', 'a'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 'l', 'm', '2'), KBTS_SHAPER_INDIC},
  {KBTS_FOURCC('m', 'a', 'n', 'd'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 'a', 'n', 'i'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 'a', 'r', 'c'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('g', 'o', 'n', 'm'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 'e', 'd', 'f'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 't', 'e', 'i'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 'e', 'n', 'd'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 'e', 'r', 'c'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 'e', 'r', 'o'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('p', 'l', 'r', 'd'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 'o', 'd', 'i'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 'o', 'n', 'g'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 'r', 'o', 'o'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('m', 'u', 'l', 't'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('m', 'y', 'm', '2'), KBTS_SHAPER_MYANMAR},
  {KBTS_FOURCC('n', 'b', 'a', 't'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('n', 'a', 'g', 'm'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('n', 'a', 'n', 'd'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('n', 'e', 'w', 'a'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'a', 'l', 'u'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('n', 'k', 'o', ' '), KBTS_SHAPER_USE},
  {KBTS_FOURCC('n', 's', 'h', 'u'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('h', 'm', 'n', 'p'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('o', 'g', 'a', 'm'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('o', 'l', 'c', 'k'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('o', 'n', 'a', 'o'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('i', 't', 'a', 'l'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('h', 'u', 'n', 'g'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('n', 'a', 'r', 'b'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('p', 'e', 'r', 'm'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('x', 'p', 'e', 'o'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'o', 'g', 'o'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'a', 'r', 'b'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('o', 'r', 'k', 'h'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('o', 'u', 'g', 'r'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('o', 'r', 'y', '2'), KBTS_SHAPER_INDIC},
  {KBTS_FOURCC('o', 's', 'g', 'e'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('o', 's', 'm', 'a'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('h', 'm', 'n', 'g'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('p', 'a', 'l', 'm'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('p', 'a', 'u', 'c'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('p', 'h', 'a', 'g'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('p', 'h', 'n', 'x'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('p', 'h', 'l', 'p'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('r', 'j', 'n', 'g'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('r', 'u', 'n', 'r'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('s', 'a', 'm', 'r'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('s', 'a', 'u', 'r'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'h', 'r', 'd'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'h', 'a', 'w'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('s', 'i', 'd', 'd'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'g', 'n', 'w'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'o', 'g', 'd'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'i', 'n', 'h'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'o', 'r', 'a'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'o', 'y', 'o'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('x', 's', 'u', 'x'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'u', 'n', 'd'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'u', 'n', 'u'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'y', 'l', 'o'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'y', 'r', 'c'), KBTS_SHAPER_ARABIC},
  {KBTS_FOURCC('t', 'g', 'l', 'g'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'a', 'g', 'b'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'a', 'l', 'e'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('l', 'a', 'n', 'a'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'a', 'v', 't'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'a', 'k', 'r'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'm', 'l', '2'), KBTS_SHAPER_INDIC},
  {KBTS_FOURCC('t', 'n', 's', 'a'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'a', 'n', 'g'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'e', 'l', '2'), KBTS_SHAPER_INDIC},
  {KBTS_FOURCC('t', 'h', 'a', 'a'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('t', 'h', 'a', 'i'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('t', 'i', 'b', 't'), KBTS_SHAPER_TIBETAN},
  {KBTS_FOURCC('t', 'f', 'n', 'g'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'i', 'r', 'h'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'o', 'd', 'r'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'o', 't', 'o'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'u', 't', 'g'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('u', 'g', 'a', 'r'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('v', 'a', 'i', ' '), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('v', 'i', 't', 'h'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('w', 'c', 'h', 'o'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('w', 'a', 'r', 'a'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('y', 'e', 'z', 'i'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('y', 'i', ' ', ' '), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('z', 'a', 'n', 'b'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('b', 'r', 'a', 'i'), KBTS_SHAPER_DEFAULT},
  {KBTS_FOURCC('s', 'i', 'd', 't'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'o', 'l', 's'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('b', 'e', 'r', 'f'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('t', 'a', 'y', 'o'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('j', 'u', 'r', 'c'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('s', 'e', 'a', 'l'), KBTS_SHAPER_USE},
  {KBTS_FOURCC('p', 'c', 'u', 'n'), KBTS_SHAPER_USE},
};

kbts_script kbts_ScriptTagToScript(kbts_script_tag Tag)
{
  kbts_script Result = 0;
  switch(Tag)
  {
  case KBTS_SCRIPT_TAG_DONT_KNOW: Result = KBTS_SCRIPT_DONT_KNOW; break;
  case KBTS_SCRIPT_TAG_ADLAM: Result = KBTS_SCRIPT_ADLAM; break;
  case KBTS_SCRIPT_TAG_AHOM: Result = KBTS_SCRIPT_AHOM; break;
  case KBTS_SCRIPT_TAG_ANATOLIAN_HIEROGLYPHS: Result = KBTS_SCRIPT_ANATOLIAN_HIEROGLYPHS; break;
  case KBTS_SCRIPT_TAG_ARABIC: Result = KBTS_SCRIPT_ARABIC; break;
  case KBTS_SCRIPT_TAG_ARMENIAN: Result = KBTS_SCRIPT_ARMENIAN; break;
  case KBTS_SCRIPT_TAG_AVESTAN: Result = KBTS_SCRIPT_AVESTAN; break;
  case KBTS_SCRIPT_TAG_BALINESE: Result = KBTS_SCRIPT_BALINESE; break;
  case KBTS_SCRIPT_TAG_BAMUM: Result = KBTS_SCRIPT_BAMUM; break;
  case KBTS_SCRIPT_TAG_BASSA_VAH: Result = KBTS_SCRIPT_BASSA_VAH; break;
  case KBTS_SCRIPT_TAG_BATAK: Result = KBTS_SCRIPT_BATAK; break;
  case KBTS_SCRIPT_TAG_BENGALI: Result = KBTS_SCRIPT_BENGALI; break;
  case KBTS_SCRIPT_TAG_BHAIKSUKI: Result = KBTS_SCRIPT_BHAIKSUKI; break;
  case KBTS_SCRIPT_TAG_BOPOMOFO: Result = KBTS_SCRIPT_BOPOMOFO; break;
  case KBTS_SCRIPT_TAG_BRAHMI: Result = KBTS_SCRIPT_BRAHMI; break;
  case KBTS_SCRIPT_TAG_BUGINESE: Result = KBTS_SCRIPT_BUGINESE; break;
  case KBTS_SCRIPT_TAG_BUHID: Result = KBTS_SCRIPT_BUHID; break;
  case KBTS_SCRIPT_TAG_CANADIAN_SYLLABICS: Result = KBTS_SCRIPT_CANADIAN_SYLLABICS; break;
  case KBTS_SCRIPT_TAG_CARIAN: Result = KBTS_SCRIPT_CARIAN; break;
  case KBTS_SCRIPT_TAG_CAUCASIAN_ALBANIAN: Result = KBTS_SCRIPT_CAUCASIAN_ALBANIAN; break;
  case KBTS_SCRIPT_TAG_CHAKMA: Result = KBTS_SCRIPT_CHAKMA; break;
  case KBTS_SCRIPT_TAG_CHAM: Result = KBTS_SCRIPT_CHAM; break;
  case KBTS_SCRIPT_TAG_CHEROKEE: Result = KBTS_SCRIPT_CHEROKEE; break;
  case KBTS_SCRIPT_TAG_CHORASMIAN: Result = KBTS_SCRIPT_CHORASMIAN; break;
  case KBTS_SCRIPT_TAG_CJK_IDEOGRAPHIC: Result = KBTS_SCRIPT_CJK_IDEOGRAPHIC; break;
  case KBTS_SCRIPT_TAG_COPTIC: Result = KBTS_SCRIPT_COPTIC; break;
  case KBTS_SCRIPT_TAG_CYPRIOT_SYLLABARY: Result = KBTS_SCRIPT_CYPRIOT_SYLLABARY; break;
  case KBTS_SCRIPT_TAG_CYPRO_MINOAN: Result = KBTS_SCRIPT_CYPRO_MINOAN; break;
  case KBTS_SCRIPT_TAG_CYRILLIC: Result = KBTS_SCRIPT_CYRILLIC; break;
  case KBTS_SCRIPT_TAG_DEFAULT: Result = KBTS_SCRIPT_DEFAULT; break;
  case KBTS_SCRIPT_TAG_DESERET: Result = KBTS_SCRIPT_DESERET; break;
  case KBTS_SCRIPT_TAG_DEVANAGARI: Result = KBTS_SCRIPT_DEVANAGARI; break;
  case KBTS_SCRIPT_TAG_DIVES_AKURU: Result = KBTS_SCRIPT_DIVES_AKURU; break;
  case KBTS_SCRIPT_TAG_DOGRA: Result = KBTS_SCRIPT_DOGRA; break;
  case KBTS_SCRIPT_TAG_DUPLOYAN: Result = KBTS_SCRIPT_DUPLOYAN; break;
  case KBTS_SCRIPT_TAG_EGYPTIAN_HIEROGLYPHS: Result = KBTS_SCRIPT_EGYPTIAN_HIEROGLYPHS; break;
  case KBTS_SCRIPT_TAG_ELBASAN: Result = KBTS_SCRIPT_ELBASAN; break;
  case KBTS_SCRIPT_TAG_ELYMAIC: Result = KBTS_SCRIPT_ELYMAIC; break;
  case KBTS_SCRIPT_TAG_ETHIOPIC: Result = KBTS_SCRIPT_ETHIOPIC; break;
  case KBTS_SCRIPT_TAG_GARAY: Result = KBTS_SCRIPT_GARAY; break;
  case KBTS_SCRIPT_TAG_GEORGIAN: Result = KBTS_SCRIPT_GEORGIAN; break;
  case KBTS_SCRIPT_TAG_GLAGOLITIC: Result = KBTS_SCRIPT_GLAGOLITIC; break;
  case KBTS_SCRIPT_TAG_GOTHIC: Result = KBTS_SCRIPT_GOTHIC; break;
  case KBTS_SCRIPT_TAG_GRANTHA: Result = KBTS_SCRIPT_GRANTHA; break;
  case KBTS_SCRIPT_TAG_GREEK: Result = KBTS_SCRIPT_GREEK; break;
  case KBTS_SCRIPT_TAG_GUJARATI: Result = KBTS_SCRIPT_GUJARATI; break;
  case KBTS_SCRIPT_TAG_GUNJALA_GONDI: Result = KBTS_SCRIPT_GUNJALA_GONDI; break;
  case KBTS_SCRIPT_TAG_GURMUKHI: Result = KBTS_SCRIPT_GURMUKHI; break;
  case KBTS_SCRIPT_TAG_GURUNG_KHEMA: Result = KBTS_SCRIPT_GURUNG_KHEMA; break;
  case KBTS_SCRIPT_TAG_HANGUL: Result = KBTS_SCRIPT_HANGUL; break;
  case KBTS_SCRIPT_TAG_HANIFI_ROHINGYA: Result = KBTS_SCRIPT_HANIFI_ROHINGYA; break;
  case KBTS_SCRIPT_TAG_HANUNOO: Result = KBTS_SCRIPT_HANUNOO; break;
  case KBTS_SCRIPT_TAG_HATRAN: Result = KBTS_SCRIPT_HATRAN; break;
  case KBTS_SCRIPT_TAG_HEBREW: Result = KBTS_SCRIPT_HEBREW; break;
  case KBTS_SCRIPT_TAG_HIRAGANA: Result = KBTS_SCRIPT_HIRAGANA; break;
  case KBTS_SCRIPT_TAG_IMPERIAL_ARAMAIC: Result = KBTS_SCRIPT_IMPERIAL_ARAMAIC; break;
  case KBTS_SCRIPT_TAG_INSCRIPTIONAL_PAHLAVI: Result = KBTS_SCRIPT_INSCRIPTIONAL_PAHLAVI; break;
  case KBTS_SCRIPT_TAG_INSCRIPTIONAL_PARTHIAN: Result = KBTS_SCRIPT_INSCRIPTIONAL_PARTHIAN; break;
  case KBTS_SCRIPT_TAG_JAVANESE: Result = KBTS_SCRIPT_JAVANESE; break;
  case KBTS_SCRIPT_TAG_KAITHI: Result = KBTS_SCRIPT_KAITHI; break;
  case KBTS_SCRIPT_TAG_KANNADA: Result = KBTS_SCRIPT_KANNADA; break;
  case KBTS_SCRIPT_TAG_KAWI: Result = KBTS_SCRIPT_KAWI; break;
  case KBTS_SCRIPT_TAG_KAYAH_LI: Result = KBTS_SCRIPT_KAYAH_LI; break;
  case KBTS_SCRIPT_TAG_KHAROSHTHI: Result = KBTS_SCRIPT_KHAROSHTHI; break;
  case KBTS_SCRIPT_TAG_KHITAN_SMALL_SCRIPT: Result = KBTS_SCRIPT_KHITAN_SMALL_SCRIPT; break;
  case KBTS_SCRIPT_TAG_KHMER: Result = KBTS_SCRIPT_KHMER; break;
  case KBTS_SCRIPT_TAG_KHOJKI: Result = KBTS_SCRIPT_KHOJKI; break;
  case KBTS_SCRIPT_TAG_KHUDAWADI: Result = KBTS_SCRIPT_KHUDAWADI; break;
  case KBTS_SCRIPT_TAG_KIRAT_RAI: Result = KBTS_SCRIPT_KIRAT_RAI; break;
  case KBTS_SCRIPT_TAG_LAO: Result = KBTS_SCRIPT_LAO; break;
  case KBTS_SCRIPT_TAG_LATIN: Result = KBTS_SCRIPT_LATIN; break;
  case KBTS_SCRIPT_TAG_LEPCHA: Result = KBTS_SCRIPT_LEPCHA; break;
  case KBTS_SCRIPT_TAG_LIMBU: Result = KBTS_SCRIPT_LIMBU; break;
  case KBTS_SCRIPT_TAG_LINEAR_A: Result = KBTS_SCRIPT_LINEAR_A; break;
  case KBTS_SCRIPT_TAG_LINEAR_B: Result = KBTS_SCRIPT_LINEAR_B; break;
  case KBTS_SCRIPT_TAG_LISU: Result = KBTS_SCRIPT_LISU; break;
  case KBTS_SCRIPT_TAG_LYCIAN: Result = KBTS_SCRIPT_LYCIAN; break;
  case KBTS_SCRIPT_TAG_LYDIAN: Result = KBTS_SCRIPT_LYDIAN; break;
  case KBTS_SCRIPT_TAG_MAHAJANI: Result = KBTS_SCRIPT_MAHAJANI; break;
  case KBTS_SCRIPT_TAG_MAKASAR: Result = KBTS_SCRIPT_MAKASAR; break;
  case KBTS_SCRIPT_TAG_MALAYALAM: Result = KBTS_SCRIPT_MALAYALAM; break;
  case KBTS_SCRIPT_TAG_MANDAIC: Result = KBTS_SCRIPT_MANDAIC; break;
  case KBTS_SCRIPT_TAG_MANICHAEAN: Result = KBTS_SCRIPT_MANICHAEAN; break;
  case KBTS_SCRIPT_TAG_MARCHEN: Result = KBTS_SCRIPT_MARCHEN; break;
  case KBTS_SCRIPT_TAG_MASARAM_GONDI: Result = KBTS_SCRIPT_MASARAM_GONDI; break;
  case KBTS_SCRIPT_TAG_MEDEFAIDRIN: Result = KBTS_SCRIPT_MEDEFAIDRIN; break;
  case KBTS_SCRIPT_TAG_MEETEI_MAYEK: Result = KBTS_SCRIPT_MEETEI_MAYEK; break;
  case KBTS_SCRIPT_TAG_MENDE_KIKAKUI: Result = KBTS_SCRIPT_MENDE_KIKAKUI; break;
  case KBTS_SCRIPT_TAG_MEROITIC_CURSIVE: Result = KBTS_SCRIPT_MEROITIC_CURSIVE; break;
  case KBTS_SCRIPT_TAG_MEROITIC_HIEROGLYPHS: Result = KBTS_SCRIPT_MEROITIC_HIEROGLYPHS; break;
  case KBTS_SCRIPT_TAG_MIAO: Result = KBTS_SCRIPT_MIAO; break;
  case KBTS_SCRIPT_TAG_MODI: Result = KBTS_SCRIPT_MODI; break;
  case KBTS_SCRIPT_TAG_MONGOLIAN: Result = KBTS_SCRIPT_MONGOLIAN; break;
  case KBTS_SCRIPT_TAG_MRO: Result = KBTS_SCRIPT_MRO; break;
  case KBTS_SCRIPT_TAG_MULTANI: Result = KBTS_SCRIPT_MULTANI; break;
  case KBTS_SCRIPT_TAG_MYANMAR: Result = KBTS_SCRIPT_MYANMAR; break;
  case KBTS_SCRIPT_TAG_NABATAEAN: Result = KBTS_SCRIPT_NABATAEAN; break;
  case KBTS_SCRIPT_TAG_NAG_MUNDARI: Result = KBTS_SCRIPT_NAG_MUNDARI; break;
  case KBTS_SCRIPT_TAG_NANDINAGARI: Result = KBTS_SCRIPT_NANDINAGARI; break;
  case KBTS_SCRIPT_TAG_NEWA: Result = KBTS_SCRIPT_NEWA; break;
  case KBTS_SCRIPT_TAG_NEW_TAI_LUE: Result = KBTS_SCRIPT_NEW_TAI_LUE; break;
  case KBTS_SCRIPT_TAG_NKO: Result = KBTS_SCRIPT_NKO; break;
  case KBTS_SCRIPT_TAG_NUSHU: Result = KBTS_SCRIPT_NUSHU; break;
  case KBTS_SCRIPT_TAG_NYIAKENG_PUACHUE_HMONG: Result = KBTS_SCRIPT_NYIAKENG_PUACHUE_HMONG; break;
  case KBTS_SCRIPT_TAG_OGHAM: Result = KBTS_SCRIPT_OGHAM; break;
  case KBTS_SCRIPT_TAG_OL_CHIKI: Result = KBTS_SCRIPT_OL_CHIKI; break;
  case KBTS_SCRIPT_TAG_OL_ONAL: Result = KBTS_SCRIPT_OL_ONAL; break;
  case KBTS_SCRIPT_TAG_OLD_ITALIC: Result = KBTS_SCRIPT_OLD_ITALIC; break;
  case KBTS_SCRIPT_TAG_OLD_HUNGARIAN: Result = KBTS_SCRIPT_OLD_HUNGARIAN; break;
  case KBTS_SCRIPT_TAG_OLD_NORTH_ARABIAN: Result = KBTS_SCRIPT_OLD_NORTH_ARABIAN; break;
  case KBTS_SCRIPT_TAG_OLD_PERMIC: Result = KBTS_SCRIPT_OLD_PERMIC; break;
  case KBTS_SCRIPT_TAG_OLD_PERSIAN_CUNEIFORM: Result = KBTS_SCRIPT_OLD_PERSIAN_CUNEIFORM; break;
  case KBTS_SCRIPT_TAG_OLD_SOGDIAN: Result = KBTS_SCRIPT_OLD_SOGDIAN; break;
  case KBTS_SCRIPT_TAG_OLD_SOUTH_ARABIAN: Result = KBTS_SCRIPT_OLD_SOUTH_ARABIAN; break;
  case KBTS_SCRIPT_TAG_OLD_TURKIC: Result = KBTS_SCRIPT_OLD_TURKIC; break;
  case KBTS_SCRIPT_TAG_OLD_UYGHUR: Result = KBTS_SCRIPT_OLD_UYGHUR; break;
  case KBTS_SCRIPT_TAG_ODIA: Result = KBTS_SCRIPT_ODIA; break;
  case KBTS_SCRIPT_TAG_OSAGE: Result = KBTS_SCRIPT_OSAGE; break;
  case KBTS_SCRIPT_TAG_OSMANYA: Result = KBTS_SCRIPT_OSMANYA; break;
  case KBTS_SCRIPT_TAG_PAHAWH_HMONG: Result = KBTS_SCRIPT_PAHAWH_HMONG; break;
  case KBTS_SCRIPT_TAG_PALMYRENE: Result = KBTS_SCRIPT_PALMYRENE; break;
  case KBTS_SCRIPT_TAG_PAU_CIN_HAU: Result = KBTS_SCRIPT_PAU_CIN_HAU; break;
  case KBTS_SCRIPT_TAG_PHAGS_PA: Result = KBTS_SCRIPT_PHAGS_PA; break;
  case KBTS_SCRIPT_TAG_PHOENICIAN: Result = KBTS_SCRIPT_PHOENICIAN; break;
  case KBTS_SCRIPT_TAG_PSALTER_PAHLAVI: Result = KBTS_SCRIPT_PSALTER_PAHLAVI; break;
  case KBTS_SCRIPT_TAG_REJANG: Result = KBTS_SCRIPT_REJANG; break;
  case KBTS_SCRIPT_TAG_RUNIC: Result = KBTS_SCRIPT_RUNIC; break;
  case KBTS_SCRIPT_TAG_SAMARITAN: Result = KBTS_SCRIPT_SAMARITAN; break;
  case KBTS_SCRIPT_TAG_SAURASHTRA: Result = KBTS_SCRIPT_SAURASHTRA; break;
  case KBTS_SCRIPT_TAG_SHARADA: Result = KBTS_SCRIPT_SHARADA; break;
  case KBTS_SCRIPT_TAG_SHAVIAN: Result = KBTS_SCRIPT_SHAVIAN; break;
  case KBTS_SCRIPT_TAG_SIDDHAM: Result = KBTS_SCRIPT_SIDDHAM; break;
  case KBTS_SCRIPT_TAG_SIGN_WRITING: Result = KBTS_SCRIPT_SIGN_WRITING; break;
  case KBTS_SCRIPT_TAG_SOGDIAN: Result = KBTS_SCRIPT_SOGDIAN; break;
  case KBTS_SCRIPT_TAG_SINHALA: Result = KBTS_SCRIPT_SINHALA; break;
  case KBTS_SCRIPT_TAG_SORA_SOMPENG: Result = KBTS_SCRIPT_SORA_SOMPENG; break;
  case KBTS_SCRIPT_TAG_SOYOMBO: Result = KBTS_SCRIPT_SOYOMBO; break;
  case KBTS_SCRIPT_TAG_SUMERO_AKKADIAN_CUNEIFORM: Result = KBTS_SCRIPT_SUMERO_AKKADIAN_CUNEIFORM; break;
  case KBTS_SCRIPT_TAG_SUNDANESE: Result = KBTS_SCRIPT_SUNDANESE; break;
  case KBTS_SCRIPT_TAG_SUNUWAR: Result = KBTS_SCRIPT_SUNUWAR; break;
  case KBTS_SCRIPT_TAG_SYLOTI_NAGRI: Result = KBTS_SCRIPT_SYLOTI_NAGRI; break;
  case KBTS_SCRIPT_TAG_SYRIAC: Result = KBTS_SCRIPT_SYRIAC; break;
  case KBTS_SCRIPT_TAG_TAGALOG: Result = KBTS_SCRIPT_TAGALOG; break;
  case KBTS_SCRIPT_TAG_TAGBANWA: Result = KBTS_SCRIPT_TAGBANWA; break;
  case KBTS_SCRIPT_TAG_TAI_LE: Result = KBTS_SCRIPT_TAI_LE; break;
  case KBTS_SCRIPT_TAG_TAI_THAM: Result = KBTS_SCRIPT_TAI_THAM; break;
  case KBTS_SCRIPT_TAG_TAI_VIET: Result = KBTS_SCRIPT_TAI_VIET; break;
  case KBTS_SCRIPT_TAG_TAKRI: Result = KBTS_SCRIPT_TAKRI; break;
  case KBTS_SCRIPT_TAG_TAMIL: Result = KBTS_SCRIPT_TAMIL; break;
  case KBTS_SCRIPT_TAG_TANGSA: Result = KBTS_SCRIPT_TANGSA; break;
  case KBTS_SCRIPT_TAG_TANGUT: Result = KBTS_SCRIPT_TANGUT; break;
  case KBTS_SCRIPT_TAG_TELUGU: Result = KBTS_SCRIPT_TELUGU; break;
  case KBTS_SCRIPT_TAG_THAANA: Result = KBTS_SCRIPT_THAANA; break;
  case KBTS_SCRIPT_TAG_THAI: Result = KBTS_SCRIPT_THAI; break;
  case KBTS_SCRIPT_TAG_TIBETAN: Result = KBTS_SCRIPT_TIBETAN; break;
  case KBTS_SCRIPT_TAG_TIFINAGH: Result = KBTS_SCRIPT_TIFINAGH; break;
  case KBTS_SCRIPT_TAG_TIRHUTA: Result = KBTS_SCRIPT_TIRHUTA; break;
  case KBTS_SCRIPT_TAG_TODHRI: Result = KBTS_SCRIPT_TODHRI; break;
  case KBTS_SCRIPT_TAG_TOTO: Result = KBTS_SCRIPT_TOTO; break;
  case KBTS_SCRIPT_TAG_TULU_TIGALARI: Result = KBTS_SCRIPT_TULU_TIGALARI; break;
  case KBTS_SCRIPT_TAG_UGARITIC_CUNEIFORM: Result = KBTS_SCRIPT_UGARITIC_CUNEIFORM; break;
  case KBTS_SCRIPT_TAG_VAI: Result = KBTS_SCRIPT_VAI; break;
  case KBTS_SCRIPT_TAG_VITHKUQI: Result = KBTS_SCRIPT_VITHKUQI; break;
  case KBTS_SCRIPT_TAG_WANCHO: Result = KBTS_SCRIPT_WANCHO; break;
  case KBTS_SCRIPT_TAG_WARANG_CITI: Result = KBTS_SCRIPT_WARANG_CITI; break;
  case KBTS_SCRIPT_TAG_YEZIDI: Result = KBTS_SCRIPT_YEZIDI; break;
  case KBTS_SCRIPT_TAG_YI: Result = KBTS_SCRIPT_YI; break;
  case KBTS_SCRIPT_TAG_ZANABAZAR_SQUARE: Result = KBTS_SCRIPT_ZANABAZAR_SQUARE; break;
  case KBTS_SCRIPT_TAG_BRAILLE: Result = KBTS_SCRIPT_BRAILLE; break;
  case KBTS_SCRIPT_TAG_SIDETIC: Result = KBTS_SCRIPT_SIDETIC; break;
  case KBTS_SCRIPT_TAG_TOLONG_SIKI: Result = KBTS_SCRIPT_TOLONG_SIKI; break;
  case KBTS_SCRIPT_TAG_BERIA_ERFE: Result = KBTS_SCRIPT_BERIA_ERFE; break;
  case KBTS_SCRIPT_TAG_TAI_YO: Result = KBTS_SCRIPT_TAI_YO; break;
  case KBTS_SCRIPT_TAG_JURCHEN: Result = KBTS_SCRIPT_JURCHEN; break;
  case KBTS_SCRIPT_TAG_SEAL: Result = KBTS_SCRIPT_SEAL; break;
  case KBTS_SCRIPT_TAG_PROTO_CUNEIFORM: Result = KBTS_SCRIPT_PROTO_CUNEIFORM; break;
  default: break;
  }
  return Result;
}

static kbts__feature_id kbts__FeatureTagToId(kbts_feature_tag Tag)
{
  kbts__feature_id Result = 0;
  switch(Tag)
  {
  case KBTS_FEATURE_TAG_isol: Result = KBTS__FEATURE_ID_isol; break;
  case KBTS_FEATURE_TAG_fina: Result = KBTS__FEATURE_ID_fina; break;
  case KBTS_FEATURE_TAG_fin2: Result = KBTS__FEATURE_ID_fin2; break;
  case KBTS_FEATURE_TAG_fin3: Result = KBTS__FEATURE_ID_fin3; break;
  case KBTS_FEATURE_TAG_medi: Result = KBTS__FEATURE_ID_medi; break;
  case KBTS_FEATURE_TAG_med2: Result = KBTS__FEATURE_ID_med2; break;
  case KBTS_FEATURE_TAG_init: Result = KBTS__FEATURE_ID_init; break;
  case KBTS_FEATURE_TAG_ljmo: Result = KBTS__FEATURE_ID_ljmo; break;
  case KBTS_FEATURE_TAG_vjmo: Result = KBTS__FEATURE_ID_vjmo; break;
  case KBTS_FEATURE_TAG_tjmo: Result = KBTS__FEATURE_ID_tjmo; break;
  case KBTS_FEATURE_TAG_rphf: Result = KBTS__FEATURE_ID_rphf; break;
  case KBTS_FEATURE_TAG_blwf: Result = KBTS__FEATURE_ID_blwf; break;
  case KBTS_FEATURE_TAG_half: Result = KBTS__FEATURE_ID_half; break;
  case KBTS_FEATURE_TAG_pstf: Result = KBTS__FEATURE_ID_pstf; break;
  case KBTS_FEATURE_TAG_abvf: Result = KBTS__FEATURE_ID_abvf; break;
  case KBTS_FEATURE_TAG_pref: Result = KBTS__FEATURE_ID_pref; break;
  case KBTS_FEATURE_TAG_numr: Result = KBTS__FEATURE_ID_numr; break;
  case KBTS_FEATURE_TAG_frac: Result = KBTS__FEATURE_ID_frac; break;
  case KBTS_FEATURE_TAG_dnom: Result = KBTS__FEATURE_ID_dnom; break;
  case KBTS_FEATURE_TAG_cfar: Result = KBTS__FEATURE_ID_cfar; break;
  case KBTS_FEATURE_TAG_aalt: Result = KBTS__FEATURE_ID_aalt; break;
  case KBTS_FEATURE_TAG_abvm: Result = KBTS__FEATURE_ID_abvm; break;
  case KBTS_FEATURE_TAG_abvs: Result = KBTS__FEATURE_ID_abvs; break;
  case KBTS_FEATURE_TAG_afrc: Result = KBTS__FEATURE_ID_afrc; break;
  case KBTS_FEATURE_TAG_akhn: Result = KBTS__FEATURE_ID_akhn; break;
  case KBTS_FEATURE_TAG_apkn: Result = KBTS__FEATURE_ID_apkn; break;
  case KBTS_FEATURE_TAG_blwm: Result = KBTS__FEATURE_ID_blwm; break;
  case KBTS_FEATURE_TAG_blws: Result = KBTS__FEATURE_ID_blws; break;
  case KBTS_FEATURE_TAG_calt: Result = KBTS__FEATURE_ID_calt; break;
  case KBTS_FEATURE_TAG_case: Result = KBTS__FEATURE_ID_case; break;
  case KBTS_FEATURE_TAG_ccmp: Result = KBTS__FEATURE_ID_ccmp; break;
  case KBTS_FEATURE_TAG_chws: Result = KBTS__FEATURE_ID_chws; break;
  case KBTS_FEATURE_TAG_cjct: Result = KBTS__FEATURE_ID_cjct; break;
  case KBTS_FEATURE_TAG_clig: Result = KBTS__FEATURE_ID_clig; break;
  case KBTS_FEATURE_TAG_cpct: Result = KBTS__FEATURE_ID_cpct; break;
  case KBTS_FEATURE_TAG_cpsp: Result = KBTS__FEATURE_ID_cpsp; break;
  case KBTS_FEATURE_TAG_cswh: Result = KBTS__FEATURE_ID_cswh; break;
  case KBTS_FEATURE_TAG_curs: Result = KBTS__FEATURE_ID_curs; break;
  case KBTS_FEATURE_TAG_cv01: Result = KBTS__FEATURE_ID_cv01; break;
  case KBTS_FEATURE_TAG_cv02: Result = KBTS__FEATURE_ID_cv02; break;
  case KBTS_FEATURE_TAG_cv03: Result = KBTS__FEATURE_ID_cv03; break;
  case KBTS_FEATURE_TAG_cv04: Result = KBTS__FEATURE_ID_cv04; break;
  case KBTS_FEATURE_TAG_cv05: Result = KBTS__FEATURE_ID_cv05; break;
  case KBTS_FEATURE_TAG_cv06: Result = KBTS__FEATURE_ID_cv06; break;
  case KBTS_FEATURE_TAG_cv07: Result = KBTS__FEATURE_ID_cv07; break;
  case KBTS_FEATURE_TAG_cv08: Result = KBTS__FEATURE_ID_cv08; break;
  case KBTS_FEATURE_TAG_cv09: Result = KBTS__FEATURE_ID_cv09; break;
  case KBTS_FEATURE_TAG_cv10: Result = KBTS__FEATURE_ID_cv10; break;
  case KBTS_FEATURE_TAG_cv11: Result = KBTS__FEATURE_ID_cv11; break;
  case KBTS_FEATURE_TAG_cv12: Result = KBTS__FEATURE_ID_cv12; break;
  case KBTS_FEATURE_TAG_cv13: Result = KBTS__FEATURE_ID_cv13; break;
  case KBTS_FEATURE_TAG_cv14: Result = KBTS__FEATURE_ID_cv14; break;
  case KBTS_FEATURE_TAG_cv15: Result = KBTS__FEATURE_ID_cv15; break;
  case KBTS_FEATURE_TAG_cv16: Result = KBTS__FEATURE_ID_cv16; break;
  case KBTS_FEATURE_TAG_cv17: Result = KBTS__FEATURE_ID_cv17; break;
  case KBTS_FEATURE_TAG_cv18: Result = KBTS__FEATURE_ID_cv18; break;
  case KBTS_FEATURE_TAG_cv19: Result = KBTS__FEATURE_ID_cv19; break;
  case KBTS_FEATURE_TAG_cv20: Result = KBTS__FEATURE_ID_cv20; break;
  case KBTS_FEATURE_TAG_cv21: Result = KBTS__FEATURE_ID_cv21; break;
  case KBTS_FEATURE_TAG_cv22: Result = KBTS__FEATURE_ID_cv22; break;
  case KBTS_FEATURE_TAG_cv23: Result = KBTS__FEATURE_ID_cv23; break;
  case KBTS_FEATURE_TAG_cv24: Result = KBTS__FEATURE_ID_cv24; break;
  case KBTS_FEATURE_TAG_cv25: Result = KBTS__FEATURE_ID_cv25; break;
  case KBTS_FEATURE_TAG_cv26: Result = KBTS__FEATURE_ID_cv26; break;
  case KBTS_FEATURE_TAG_cv27: Result = KBTS__FEATURE_ID_cv27; break;
  case KBTS_FEATURE_TAG_cv28: Result = KBTS__FEATURE_ID_cv28; break;
  case KBTS_FEATURE_TAG_cv29: Result = KBTS__FEATURE_ID_cv29; break;
  case KBTS_FEATURE_TAG_cv30: Result = KBTS__FEATURE_ID_cv30; break;
  case KBTS_FEATURE_TAG_cv31: Result = KBTS__FEATURE_ID_cv31; break;
  case KBTS_FEATURE_TAG_cv32: Result = KBTS__FEATURE_ID_cv32; break;
  case KBTS_FEATURE_TAG_cv33: Result = KBTS__FEATURE_ID_cv33; break;
  case KBTS_FEATURE_TAG_cv34: Result = KBTS__FEATURE_ID_cv34; break;
  case KBTS_FEATURE_TAG_cv35: Result = KBTS__FEATURE_ID_cv35; break;
  case KBTS_FEATURE_TAG_cv36: Result = KBTS__FEATURE_ID_cv36; break;
  case KBTS_FEATURE_TAG_cv37: Result = KBTS__FEATURE_ID_cv37; break;
  case KBTS_FEATURE_TAG_cv38: Result = KBTS__FEATURE_ID_cv38; break;
  case KBTS_FEATURE_TAG_cv39: Result = KBTS__FEATURE_ID_cv39; break;
  case KBTS_FEATURE_TAG_cv40: Result = KBTS__FEATURE_ID_cv40; break;
  case KBTS_FEATURE_TAG_cv41: Result = KBTS__FEATURE_ID_cv41; break;
  case KBTS_FEATURE_TAG_cv42: Result = KBTS__FEATURE_ID_cv42; break;
  case KBTS_FEATURE_TAG_cv43: Result = KBTS__FEATURE_ID_cv43; break;
  case KBTS_FEATURE_TAG_cv44: Result = KBTS__FEATURE_ID_cv44; break;
  case KBTS_FEATURE_TAG_cv45: Result = KBTS__FEATURE_ID_cv45; break;
  case KBTS_FEATURE_TAG_cv46: Result = KBTS__FEATURE_ID_cv46; break;
  case KBTS_FEATURE_TAG_cv47: Result = KBTS__FEATURE_ID_cv47; break;
  case KBTS_FEATURE_TAG_cv48: Result = KBTS__FEATURE_ID_cv48; break;
  case KBTS_FEATURE_TAG_cv49: Result = KBTS__FEATURE_ID_cv49; break;
  case KBTS_FEATURE_TAG_cv50: Result = KBTS__FEATURE_ID_cv50; break;
  case KBTS_FEATURE_TAG_cv51: Result = KBTS__FEATURE_ID_cv51; break;
  case KBTS_FEATURE_TAG_cv52: Result = KBTS__FEATURE_ID_cv52; break;
  case KBTS_FEATURE_TAG_cv53: Result = KBTS__FEATURE_ID_cv53; break;
  case KBTS_FEATURE_TAG_cv54: Result = KBTS__FEATURE_ID_cv54; break;
  case KBTS_FEATURE_TAG_cv55: Result = KBTS__FEATURE_ID_cv55; break;
  case KBTS_FEATURE_TAG_cv56: Result = KBTS__FEATURE_ID_cv56; break;
  case KBTS_FEATURE_TAG_cv57: Result = KBTS__FEATURE_ID_cv57; break;
  case KBTS_FEATURE_TAG_cv58: Result = KBTS__FEATURE_ID_cv58; break;
  case KBTS_FEATURE_TAG_cv59: Result = KBTS__FEATURE_ID_cv59; break;
  case KBTS_FEATURE_TAG_cv60: Result = KBTS__FEATURE_ID_cv60; break;
  case KBTS_FEATURE_TAG_cv61: Result = KBTS__FEATURE_ID_cv61; break;
  case KBTS_FEATURE_TAG_cv62: Result = KBTS__FEATURE_ID_cv62; break;
  case KBTS_FEATURE_TAG_cv63: Result = KBTS__FEATURE_ID_cv63; break;
  case KBTS_FEATURE_TAG_cv64: Result = KBTS__FEATURE_ID_cv64; break;
  case KBTS_FEATURE_TAG_cv65: Result = KBTS__FEATURE_ID_cv65; break;
  case KBTS_FEATURE_TAG_cv66: Result = KBTS__FEATURE_ID_cv66; break;
  case KBTS_FEATURE_TAG_cv67: Result = KBTS__FEATURE_ID_cv67; break;
  case KBTS_FEATURE_TAG_cv68: Result = KBTS__FEATURE_ID_cv68; break;
  case KBTS_FEATURE_TAG_cv69: Result = KBTS__FEATURE_ID_cv69; break;
  case KBTS_FEATURE_TAG_cv70: Result = KBTS__FEATURE_ID_cv70; break;
  case KBTS_FEATURE_TAG_cv71: Result = KBTS__FEATURE_ID_cv71; break;
  case KBTS_FEATURE_TAG_cv72: Result = KBTS__FEATURE_ID_cv72; break;
  case KBTS_FEATURE_TAG_cv73: Result = KBTS__FEATURE_ID_cv73; break;
  case KBTS_FEATURE_TAG_cv74: Result = KBTS__FEATURE_ID_cv74; break;
  case KBTS_FEATURE_TAG_cv75: Result = KBTS__FEATURE_ID_cv75; break;
  case KBTS_FEATURE_TAG_cv76: Result = KBTS__FEATURE_ID_cv76; break;
  case KBTS_FEATURE_TAG_cv77: Result = KBTS__FEATURE_ID_cv77; break;
  case KBTS_FEATURE_TAG_cv78: Result = KBTS__FEATURE_ID_cv78; break;
  case KBTS_FEATURE_TAG_cv79: Result = KBTS__FEATURE_ID_cv79; break;
  case KBTS_FEATURE_TAG_cv80: Result = KBTS__FEATURE_ID_cv80; break;
  case KBTS_FEATURE_TAG_cv81: Result = KBTS__FEATURE_ID_cv81; break;
  case KBTS_FEATURE_TAG_cv82: Result = KBTS__FEATURE_ID_cv82; break;
  case KBTS_FEATURE_TAG_cv83: Result = KBTS__FEATURE_ID_cv83; break;
  case KBTS_FEATURE_TAG_cv84: Result = KBTS__FEATURE_ID_cv84; break;
  case KBTS_FEATURE_TAG_cv85: Result = KBTS__FEATURE_ID_cv85; break;
  case KBTS_FEATURE_TAG_cv86: Result = KBTS__FEATURE_ID_cv86; break;
  case KBTS_FEATURE_TAG_cv87: Result = KBTS__FEATURE_ID_cv87; break;
  case KBTS_FEATURE_TAG_cv88: Result = KBTS__FEATURE_ID_cv88; break;
  case KBTS_FEATURE_TAG_cv89: Result = KBTS__FEATURE_ID_cv89; break;
  case KBTS_FEATURE_TAG_cv90: Result = KBTS__FEATURE_ID_cv90; break;
  case KBTS_FEATURE_TAG_cv91: Result = KBTS__FEATURE_ID_cv91; break;
  case KBTS_FEATURE_TAG_cv92: Result = KBTS__FEATURE_ID_cv92; break;
  case KBTS_FEATURE_TAG_cv93: Result = KBTS__FEATURE_ID_cv93; break;
  case KBTS_FEATURE_TAG_cv94: Result = KBTS__FEATURE_ID_cv94; break;
  case KBTS_FEATURE_TAG_cv95: Result = KBTS__FEATURE_ID_cv95; break;
  case KBTS_FEATURE_TAG_cv96: Result = KBTS__FEATURE_ID_cv96; break;
  case KBTS_FEATURE_TAG_cv97: Result = KBTS__FEATURE_ID_cv97; break;
  case KBTS_FEATURE_TAG_cv98: Result = KBTS__FEATURE_ID_cv98; break;
  case KBTS_FEATURE_TAG_cv99: Result = KBTS__FEATURE_ID_cv99; break;
  case KBTS_FEATURE_TAG_c2pc: Result = KBTS__FEATURE_ID_c2pc; break;
  case KBTS_FEATURE_TAG_c2sc: Result = KBTS__FEATURE_ID_c2sc; break;
  case KBTS_FEATURE_TAG_dist: Result = KBTS__FEATURE_ID_dist; break;
  case KBTS_FEATURE_TAG_dlig: Result = KBTS__FEATURE_ID_dlig; break;
  case KBTS_FEATURE_TAG_dtls: Result = KBTS__FEATURE_ID_dtls; break;
  case KBTS_FEATURE_TAG_expt: Result = KBTS__FEATURE_ID_expt; break;
  case KBTS_FEATURE_TAG_falt: Result = KBTS__FEATURE_ID_falt; break;
  case KBTS_FEATURE_TAG_flac: Result = KBTS__FEATURE_ID_flac; break;
  case KBTS_FEATURE_TAG_fwid: Result = KBTS__FEATURE_ID_fwid; break;
  case KBTS_FEATURE_TAG_haln: Result = KBTS__FEATURE_ID_haln; break;
  case KBTS_FEATURE_TAG_halt: Result = KBTS__FEATURE_ID_halt; break;
  case KBTS_FEATURE_TAG_hist: Result = KBTS__FEATURE_ID_hist; break;
  case KBTS_FEATURE_TAG_hkna: Result = KBTS__FEATURE_ID_hkna; break;
  case KBTS_FEATURE_TAG_hlig: Result = KBTS__FEATURE_ID_hlig; break;
  case KBTS_FEATURE_TAG_hngl: Result = KBTS__FEATURE_ID_hngl; break;
  case KBTS_FEATURE_TAG_hojo: Result = KBTS__FEATURE_ID_hojo; break;
  case KBTS_FEATURE_TAG_hwid: Result = KBTS__FEATURE_ID_hwid; break;
  case KBTS_FEATURE_TAG_ital: Result = KBTS__FEATURE_ID_ital; break;
  case KBTS_FEATURE_TAG_jalt: Result = KBTS__FEATURE_ID_jalt; break;
  case KBTS_FEATURE_TAG_jp78: Result = KBTS__FEATURE_ID_jp78; break;
  case KBTS_FEATURE_TAG_jp83: Result = KBTS__FEATURE_ID_jp83; break;
  case KBTS_FEATURE_TAG_jp90: Result = KBTS__FEATURE_ID_jp90; break;
  case KBTS_FEATURE_TAG_jp04: Result = KBTS__FEATURE_ID_jp04; break;
  case KBTS_FEATURE_TAG_kern: Result = KBTS__FEATURE_ID_kern; break;
  case KBTS_FEATURE_TAG_lfbd: Result = KBTS__FEATURE_ID_lfbd; break;
  case KBTS_FEATURE_TAG_liga: Result = KBTS__FEATURE_ID_liga; break;
  case KBTS_FEATURE_TAG_lnum: Result = KBTS__FEATURE_ID_lnum; break;
  case KBTS_FEATURE_TAG_locl: Result = KBTS__FEATURE_ID_locl; break;
  case KBTS_FEATURE_TAG_ltra: Result = KBTS__FEATURE_ID_ltra; break;
  case KBTS_FEATURE_TAG_ltrm: Result = KBTS__FEATURE_ID_ltrm; break;
  case KBTS_FEATURE_TAG_mark: Result = KBTS__FEATURE_ID_mark; break;
  case KBTS_FEATURE_TAG_mgrk: Result = KBTS__FEATURE_ID_mgrk; break;
  case KBTS_FEATURE_TAG_mkmk: Result = KBTS__FEATURE_ID_mkmk; break;
  case KBTS_FEATURE_TAG_mset: Result = KBTS__FEATURE_ID_mset; break;
  case KBTS_FEATURE_TAG_nalt: Result = KBTS__FEATURE_ID_nalt; break;
  case KBTS_FEATURE_TAG_nlck: Result = KBTS__FEATURE_ID_nlck; break;
  case KBTS_FEATURE_TAG_nukt: Result = KBTS__FEATURE_ID_nukt; break;
  case KBTS_FEATURE_TAG_onum: Result = KBTS__FEATURE_ID_onum; break;
  case KBTS_FEATURE_TAG_opbd: Result = KBTS__FEATURE_ID_opbd; break;
  case KBTS_FEATURE_TAG_ordn: Result = KBTS__FEATURE_ID_ordn; break;
  case KBTS_FEATURE_TAG_ornm: Result = KBTS__FEATURE_ID_ornm; break;
  case KBTS_FEATURE_TAG_palt: Result = KBTS__FEATURE_ID_palt; break;
  case KBTS_FEATURE_TAG_pcap: Result = KBTS__FEATURE_ID_pcap; break;
  case KBTS_FEATURE_TAG_pkna: Result = KBTS__FEATURE_ID_pkna; break;
  case KBTS_FEATURE_TAG_pnum: Result = KBTS__FEATURE_ID_pnum; break;
  case KBTS_FEATURE_TAG_pres: Result = KBTS__FEATURE_ID_pres; break;
  case KBTS_FEATURE_TAG_psts: Result = KBTS__FEATURE_ID_psts; break;
  case KBTS_FEATURE_TAG_pwid: Result = KBTS__FEATURE_ID_pwid; break;
  case KBTS_FEATURE_TAG_qwid: Result = KBTS__FEATURE_ID_qwid; break;
  case KBTS_FEATURE_TAG_rand: Result = KBTS__FEATURE_ID_rand; break;
  case KBTS_FEATURE_TAG_rclt: Result = KBTS__FEATURE_ID_rclt; break;
  case KBTS_FEATURE_TAG_rkrf: Result = KBTS__FEATURE_ID_rkrf; break;
  case KBTS_FEATURE_TAG_rlig: Result = KBTS__FEATURE_ID_rlig; break;
  case KBTS_FEATURE_TAG_rtbd: Result = KBTS__FEATURE_ID_rtbd; break;
  case KBTS_FEATURE_TAG_rtla: Result = KBTS__FEATURE_ID_rtla; break;
  case KBTS_FEATURE_TAG_rtlm: Result = KBTS__FEATURE_ID_rtlm; break;
  case KBTS_FEATURE_TAG_ruby: Result = KBTS__FEATURE_ID_ruby; break;
  case KBTS_FEATURE_TAG_rvrn: Result = KBTS__FEATURE_ID_rvrn; break;
  case KBTS_FEATURE_TAG_salt: Result = KBTS__FEATURE_ID_salt; break;
  case KBTS_FEATURE_TAG_sinf: Result = KBTS__FEATURE_ID_sinf; break;
  case KBTS_FEATURE_TAG_size: Result = KBTS__FEATURE_ID_size; break;
  case KBTS_FEATURE_TAG_smcp: Result = KBTS__FEATURE_ID_smcp; break;
  case KBTS_FEATURE_TAG_smpl: Result = KBTS__FEATURE_ID_smpl; break;
  case KBTS_FEATURE_TAG_ss01: Result = KBTS__FEATURE_ID_ss01; break;
  case KBTS_FEATURE_TAG_ss02: Result = KBTS__FEATURE_ID_ss02; break;
  case KBTS_FEATURE_TAG_ss03: Result = KBTS__FEATURE_ID_ss03; break;
  case KBTS_FEATURE_TAG_ss04: Result = KBTS__FEATURE_ID_ss04; break;
  case KBTS_FEATURE_TAG_ss05: Result = KBTS__FEATURE_ID_ss05; break;
  case KBTS_FEATURE_TAG_ss06: Result = KBTS__FEATURE_ID_ss06; break;
  case KBTS_FEATURE_TAG_ss07: Result = KBTS__FEATURE_ID_ss07; break;
  case KBTS_FEATURE_TAG_ss08: Result = KBTS__FEATURE_ID_ss08; break;
  case KBTS_FEATURE_TAG_ss09: Result = KBTS__FEATURE_ID_ss09; break;
  case KBTS_FEATURE_TAG_ss10: Result = KBTS__FEATURE_ID_ss10; break;
  case KBTS_FEATURE_TAG_ss11: Result = KBTS__FEATURE_ID_ss11; break;
  case KBTS_FEATURE_TAG_ss12: Result = KBTS__FEATURE_ID_ss12; break;
  case KBTS_FEATURE_TAG_ss13: Result = KBTS__FEATURE_ID_ss13; break;
  case KBTS_FEATURE_TAG_ss14: Result = KBTS__FEATURE_ID_ss14; break;
  case KBTS_FEATURE_TAG_ss15: Result = KBTS__FEATURE_ID_ss15; break;
  case KBTS_FEATURE_TAG_ss16: Result = KBTS__FEATURE_ID_ss16; break;
  case KBTS_FEATURE_TAG_ss17: Result = KBTS__FEATURE_ID_ss17; break;
  case KBTS_FEATURE_TAG_ss18: Result = KBTS__FEATURE_ID_ss18; break;
  case KBTS_FEATURE_TAG_ss19: Result = KBTS__FEATURE_ID_ss19; break;
  case KBTS_FEATURE_TAG_ss20: Result = KBTS__FEATURE_ID_ss20; break;
  case KBTS_FEATURE_TAG_ssty: Result = KBTS__FEATURE_ID_ssty; break;
  case KBTS_FEATURE_TAG_stch: Result = KBTS__FEATURE_ID_stch; break;
  case KBTS_FEATURE_TAG_subs: Result = KBTS__FEATURE_ID_subs; break;
  case KBTS_FEATURE_TAG_sups: Result = KBTS__FEATURE_ID_sups; break;
  case KBTS_FEATURE_TAG_swsh: Result = KBTS__FEATURE_ID_swsh; break;
  case KBTS_FEATURE_TAG_test: Result = KBTS__FEATURE_ID_test; break;
  case KBTS_FEATURE_TAG_titl: Result = KBTS__FEATURE_ID_titl; break;
  case KBTS_FEATURE_TAG_tnam: Result = KBTS__FEATURE_ID_tnam; break;
  case KBTS_FEATURE_TAG_tnum: Result = KBTS__FEATURE_ID_tnum; break;
  case KBTS_FEATURE_TAG_trad: Result = KBTS__FEATURE_ID_trad; break;
  case KBTS_FEATURE_TAG_twid: Result = KBTS__FEATURE_ID_twid; break;
  case KBTS_FEATURE_TAG_unic: Result = KBTS__FEATURE_ID_unic; break;
  case KBTS_FEATURE_TAG_valt: Result = KBTS__FEATURE_ID_valt; break;
  case KBTS_FEATURE_TAG_vapk: Result = KBTS__FEATURE_ID_vapk; break;
  case KBTS_FEATURE_TAG_vatu: Result = KBTS__FEATURE_ID_vatu; break;
  case KBTS_FEATURE_TAG_vchw: Result = KBTS__FEATURE_ID_vchw; break;
  case KBTS_FEATURE_TAG_vert: Result = KBTS__FEATURE_ID_vert; break;
  case KBTS_FEATURE_TAG_vhal: Result = KBTS__FEATURE_ID_vhal; break;
  case KBTS_FEATURE_TAG_vkna: Result = KBTS__FEATURE_ID_vkna; break;
  case KBTS_FEATURE_TAG_vkrn: Result = KBTS__FEATURE_ID_vkrn; break;
  case KBTS_FEATURE_TAG_vpal: Result = KBTS__FEATURE_ID_vpal; break;
  case KBTS_FEATURE_TAG_vrt2: Result = KBTS__FEATURE_ID_vrt2; break;
  case KBTS_FEATURE_TAG_vrtr: Result = KBTS__FEATURE_ID_vrtr; break;
  case KBTS_FEATURE_TAG_zero: Result = KBTS__FEATURE_ID_zero; break;
  default: break;
  }
  return Result;
}

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_PIPELINE
