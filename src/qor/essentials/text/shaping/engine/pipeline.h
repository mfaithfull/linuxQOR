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

namespace qor{ namespace textshaping{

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

	extern kbts__op_list kbts__OpList_Default;
	extern kbts__op_list kbts__OpList_Hangul;
	extern kbts__op_list kbts__OpList_ArabicRclt;
	extern kbts__op_list kbts__OpList_ArabicNoRclt;
	extern kbts__op_list kbts__OpList_Indic;
	extern kbts__op_list kbts__OpList_Khmer;
	extern kbts__op_list kbts__OpList_Myanmar;
	extern kbts__op_list kbts__OpList_Tibetan;
	extern kbts__op_list kbts__OpList_Use;

	#define KBTS__MAXIMUM_DECOMPOSITION_CODEPOINTS 6

	struct kbts__script_properties
	{
		kbts_u32 Tag;
		kbts_shaper Shaper;
	};

	extern kbts__script_properties kbts__ScriptProperties[];

	kbts__feature_id kbts__FeatureTagToId(kbts_feature_tag Tag);
}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_PIPELINE
