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

	typedef uint8_t TSreph_position;

	enum TSreph_position_enum
	{
		QOR_PP_TS__REPH_POSITION_AFTER_POST,
		QOR_PP_TS__REPH_POSITION_BEFORE_POST,
		QOR_PP_TS__REPH_POSITION_BEFORE_SUBJOINED,
		QOR_PP_TS__REPH_POSITION_AFTER_SUBJOINED,
		QOR_PP_TS__REPH_POSITION_AFTER_MAIN,

		QOR_PP_TS__REPH_POSITION_COUNT,
	};

	typedef uint8_t TSreph_encoding;

	enum TSreph_encoding_enum
	{
		QOR_PP_TS__REPH_ENCODING_IMPLICIT,
		QOR_PP_TS__REPH_ENCODING_EXPLICIT,
		QOR_PP_TS__REPH_ENCODING_LOGICAL_REPHA,
		QOR_PP_TS__REPH_ENCODING_VISUAL_REPHA,

		QOR_PP_TS__REPH_ENCODING_COUNT,
	};

	typedef uint8_t TSsyllabic_position;

	enum TSsyllabic_position_enum
	{
		QOR_PP_TS__SYLLABIC_POSITION_NONE,

		QOR_PP_TS__SYLLABIC_POSITION_RA_TO_BECOME_REPH,

		QOR_PP_TS__SYLLABIC_POSITION_PREBASE_MATRA,
		QOR_PP_TS__SYLLABIC_POSITION_PREBASE_CONSONANT,

		QOR_PP_TS__SYLLABIC_POSITION_SYLLABLE_BASE,
		QOR_PP_TS__SYLLABIC_POSITION_AFTER_MAIN,

		QOR_PP_TS__SYLLABIC_POSITION_ABOVEBASE_CONSONANT,

		QOR_PP_TS__SYLLABIC_POSITION_BEFORE_SUBJOINED,
		QOR_PP_TS__SYLLABIC_POSITION_BELOWBASE_CONSONANT,
		QOR_PP_TS__SYLLABIC_POSITION_AFTER_SUBJOINED,

		QOR_PP_TS__SYLLABIC_POSITION_BEFORE_POST,
		QOR_PP_TS__SYLLABIC_POSITION_POSTBASE_CONSONANT,
		QOR_PP_TS__SYLLABIC_POSITION_AFTER_POST,

		QOR_PP_TS__SYLLABIC_POSITION_FINAL_CONSONANT,
		QOR_PP_TS__SYLLABIC_POSITION_SMVD,

		QOR_PP_TS__SYLLABIC_POSITION_COUNT,
	};

	typedef uint32_t TSfeature_id;

	enum TSfeature_id_enum
	{
		QOR_PP_TS__FEATURE_ID_UNREGISTERED, // Features that aren't pre-defined in the OpenType spec
		QOR_PP_TS__FEATURE_ID_isol, // Isolated Forms
		QOR_PP_TS__FEATURE_ID_fina, // Terminal Forms
		QOR_PP_TS__FEATURE_ID_fin2, // Terminal Forms #2
		QOR_PP_TS__FEATURE_ID_fin3, // Terminal Forms #3
		QOR_PP_TS__FEATURE_ID_medi, // Medial Forms
		QOR_PP_TS__FEATURE_ID_med2, // Medial Forms #2
		QOR_PP_TS__FEATURE_ID_init, // Initial Forms
		QOR_PP_TS__FEATURE_ID_ljmo, // Leading Jamo Forms
		QOR_PP_TS__FEATURE_ID_vjmo, // Vowel Jamo Forms
		QOR_PP_TS__FEATURE_ID_tjmo, // Trailing Jamo Forms
		QOR_PP_TS__FEATURE_ID_rphf, // Reph Form
		QOR_PP_TS__FEATURE_ID_blwf, // Below-base Forms
		QOR_PP_TS__FEATURE_ID_half, // Half Forms
		QOR_PP_TS__FEATURE_ID_pstf, // Post-base Forms
		QOR_PP_TS__FEATURE_ID_abvf, // Above-base Forms
		QOR_PP_TS__FEATURE_ID_pref, // Pre-base Forms
		QOR_PP_TS__FEATURE_ID_numr, // Numerators
		QOR_PP_TS__FEATURE_ID_frac, // Fractions
		QOR_PP_TS__FEATURE_ID_dnom, // Denominators
		QOR_PP_TS__FEATURE_ID_cfar, // Conjunct Form After Ro
		QOR_PP_TS__FEATURE_ID_aalt, // Access All Alternates
		QOR_PP_TS__FEATURE_ID_abvm, // Above-base Mark Positioning
		QOR_PP_TS__FEATURE_ID_abvs, // Above-base Substitutions
		QOR_PP_TS__FEATURE_ID_afrc, // Alternative Fractions
		QOR_PP_TS__FEATURE_ID_akhn, // Akhand
		QOR_PP_TS__FEATURE_ID_apkn, // Kerning for Alternate Proportional Widths
		QOR_PP_TS__FEATURE_ID_blwm, // Below-base Mark Positioning
		QOR_PP_TS__FEATURE_ID_blws, // Below-base Substitutions
		QOR_PP_TS__FEATURE_ID_calt, // Contextual Alternates
		QOR_PP_TS__FEATURE_ID_case, // Case-sensitive Forms
		QOR_PP_TS__FEATURE_ID_ccmp, // Glyph Composition / Decomposition
		QOR_PP_TS__FEATURE_ID_chws, // Contextual Half-width Spacing
		QOR_PP_TS__FEATURE_ID_cjct, // Conjunct Forms
		QOR_PP_TS__FEATURE_ID_clig, // Contextual Ligatures
		QOR_PP_TS__FEATURE_ID_cpct, // Centered CJK Punctuation
		QOR_PP_TS__FEATURE_ID_cpsp, // Capital Spacing
		QOR_PP_TS__FEATURE_ID_cswh, // Contextual Swash
		QOR_PP_TS__FEATURE_ID_curs, // Cursive Positioning
		QOR_PP_TS__FEATURE_ID_cv01, // Character Variant 1
		QOR_PP_TS__FEATURE_ID_cv02, // Character Variant 2
		QOR_PP_TS__FEATURE_ID_cv03, // Character Variant 3
		QOR_PP_TS__FEATURE_ID_cv04, // Character Variant 4
		QOR_PP_TS__FEATURE_ID_cv05, // Character Variant 5
		QOR_PP_TS__FEATURE_ID_cv06, // Character Variant 6
		QOR_PP_TS__FEATURE_ID_cv07, // Character Variant 7
		QOR_PP_TS__FEATURE_ID_cv08, // Character Variant 8
		QOR_PP_TS__FEATURE_ID_cv09, // Character Variant 9
		QOR_PP_TS__FEATURE_ID_cv10, // Character Variant 10
		QOR_PP_TS__FEATURE_ID_cv11, // Character Variant 11
		QOR_PP_TS__FEATURE_ID_cv12, // Character Variant 12
		QOR_PP_TS__FEATURE_ID_cv13, // Character Variant 13
		QOR_PP_TS__FEATURE_ID_cv14, // Character Variant 14
		QOR_PP_TS__FEATURE_ID_cv15, // Character Variant 15
		QOR_PP_TS__FEATURE_ID_cv16, // Character Variant 16
		QOR_PP_TS__FEATURE_ID_cv17, // Character Variant 17
		QOR_PP_TS__FEATURE_ID_cv18, // Character Variant 18
		QOR_PP_TS__FEATURE_ID_cv19, // Character Variant 19
		QOR_PP_TS__FEATURE_ID_cv20, // Character Variant 20
		QOR_PP_TS__FEATURE_ID_cv21, // Character Variant 21
		QOR_PP_TS__FEATURE_ID_cv22, // Character Variant 22
		QOR_PP_TS__FEATURE_ID_cv23, // Character Variant 23
		QOR_PP_TS__FEATURE_ID_cv24, // Character Variant 24
		QOR_PP_TS__FEATURE_ID_cv25, // Character Variant 25
		QOR_PP_TS__FEATURE_ID_cv26, // Character Variant 26
		QOR_PP_TS__FEATURE_ID_cv27, // Character Variant 27
		QOR_PP_TS__FEATURE_ID_cv28, // Character Variant 28
		QOR_PP_TS__FEATURE_ID_cv29, // Character Variant 29
		QOR_PP_TS__FEATURE_ID_cv30, // Character Variant 30
		QOR_PP_TS__FEATURE_ID_cv31, // Character Variant 31
		QOR_PP_TS__FEATURE_ID_cv32, // Character Variant 32
		QOR_PP_TS__FEATURE_ID_cv33, // Character Variant 33
		QOR_PP_TS__FEATURE_ID_cv34, // Character Variant 34
		QOR_PP_TS__FEATURE_ID_cv35, // Character Variant 35
		QOR_PP_TS__FEATURE_ID_cv36, // Character Variant 36
		QOR_PP_TS__FEATURE_ID_cv37, // Character Variant 37
		QOR_PP_TS__FEATURE_ID_cv38, // Character Variant 38
		QOR_PP_TS__FEATURE_ID_cv39, // Character Variant 39
		QOR_PP_TS__FEATURE_ID_cv40, // Character Variant 40
		QOR_PP_TS__FEATURE_ID_cv41, // Character Variant 41
		QOR_PP_TS__FEATURE_ID_cv42, // Character Variant 42
		QOR_PP_TS__FEATURE_ID_cv43, // Character Variant 43
		QOR_PP_TS__FEATURE_ID_cv44, // Character Variant 44
		QOR_PP_TS__FEATURE_ID_cv45, // Character Variant 45
		QOR_PP_TS__FEATURE_ID_cv46, // Character Variant 46
		QOR_PP_TS__FEATURE_ID_cv47, // Character Variant 47
		QOR_PP_TS__FEATURE_ID_cv48, // Character Variant 48
		QOR_PP_TS__FEATURE_ID_cv49, // Character Variant 49
		QOR_PP_TS__FEATURE_ID_cv50, // Character Variant 50
		QOR_PP_TS__FEATURE_ID_cv51, // Character Variant 51
		QOR_PP_TS__FEATURE_ID_cv52, // Character Variant 52
		QOR_PP_TS__FEATURE_ID_cv53, // Character Variant 53
		QOR_PP_TS__FEATURE_ID_cv54, // Character Variant 54
		QOR_PP_TS__FEATURE_ID_cv55, // Character Variant 55
		QOR_PP_TS__FEATURE_ID_cv56, // Character Variant 56
		QOR_PP_TS__FEATURE_ID_cv57, // Character Variant 57
		QOR_PP_TS__FEATURE_ID_cv58, // Character Variant 58
		QOR_PP_TS__FEATURE_ID_cv59, // Character Variant 59
		QOR_PP_TS__FEATURE_ID_cv60, // Character Variant 60
		QOR_PP_TS__FEATURE_ID_cv61, // Character Variant 61
		QOR_PP_TS__FEATURE_ID_cv62, // Character Variant 62
		QOR_PP_TS__FEATURE_ID_cv63, // Character Variant 63
		QOR_PP_TS__FEATURE_ID_cv64, // Character Variant 64
		QOR_PP_TS__FEATURE_ID_cv65, // Character Variant 65
		QOR_PP_TS__FEATURE_ID_cv66, // Character Variant 66
		QOR_PP_TS__FEATURE_ID_cv67, // Character Variant 67
		QOR_PP_TS__FEATURE_ID_cv68, // Character Variant 68
		QOR_PP_TS__FEATURE_ID_cv69, // Character Variant 69
		QOR_PP_TS__FEATURE_ID_cv70, // Character Variant 70
		QOR_PP_TS__FEATURE_ID_cv71, // Character Variant 71
		QOR_PP_TS__FEATURE_ID_cv72, // Character Variant 72
		QOR_PP_TS__FEATURE_ID_cv73, // Character Variant 73
		QOR_PP_TS__FEATURE_ID_cv74, // Character Variant 74
		QOR_PP_TS__FEATURE_ID_cv75, // Character Variant 75
		QOR_PP_TS__FEATURE_ID_cv76, // Character Variant 76
		QOR_PP_TS__FEATURE_ID_cv77, // Character Variant 77
		QOR_PP_TS__FEATURE_ID_cv78, // Character Variant 78
		QOR_PP_TS__FEATURE_ID_cv79, // Character Variant 79
		QOR_PP_TS__FEATURE_ID_cv80, // Character Variant 80
		QOR_PP_TS__FEATURE_ID_cv81, // Character Variant 81
		QOR_PP_TS__FEATURE_ID_cv82, // Character Variant 82
		QOR_PP_TS__FEATURE_ID_cv83, // Character Variant 83
		QOR_PP_TS__FEATURE_ID_cv84, // Character Variant 84
		QOR_PP_TS__FEATURE_ID_cv85, // Character Variant 85
		QOR_PP_TS__FEATURE_ID_cv86, // Character Variant 86
		QOR_PP_TS__FEATURE_ID_cv87, // Character Variant 87
		QOR_PP_TS__FEATURE_ID_cv88, // Character Variant 88
		QOR_PP_TS__FEATURE_ID_cv89, // Character Variant 89
		QOR_PP_TS__FEATURE_ID_cv90, // Character Variant 90
		QOR_PP_TS__FEATURE_ID_cv91, // Character Variant 91
		QOR_PP_TS__FEATURE_ID_cv92, // Character Variant 92
		QOR_PP_TS__FEATURE_ID_cv93, // Character Variant 93
		QOR_PP_TS__FEATURE_ID_cv94, // Character Variant 94
		QOR_PP_TS__FEATURE_ID_cv95, // Character Variant 95
		QOR_PP_TS__FEATURE_ID_cv96, // Character Variant 96
		QOR_PP_TS__FEATURE_ID_cv97, // Character Variant 97
		QOR_PP_TS__FEATURE_ID_cv98, // Character Variant 98
		QOR_PP_TS__FEATURE_ID_cv99, // Character Variant 99
		QOR_PP_TS__FEATURE_ID_c2pc, // Petite Capitals From Capitals
		QOR_PP_TS__FEATURE_ID_c2sc, // Small Capitals From Capitals
		QOR_PP_TS__FEATURE_ID_dist, // Distances
		QOR_PP_TS__FEATURE_ID_dlig, // Discretionary Ligatures
		QOR_PP_TS__FEATURE_ID_dtls, // Dotless Forms
		QOR_PP_TS__FEATURE_ID_expt, // Expert Forms
		QOR_PP_TS__FEATURE_ID_falt, // Final Glyph on Line Alternates
		QOR_PP_TS__FEATURE_ID_flac, // Flattened Accent Forms
		QOR_PP_TS__FEATURE_ID_fwid, // Full Widths
		QOR_PP_TS__FEATURE_ID_haln, // Halant Forms
		QOR_PP_TS__FEATURE_ID_halt, // Alternate Half Widths
		QOR_PP_TS__FEATURE_ID_hist, // Historical Forms
		QOR_PP_TS__FEATURE_ID_hkna, // Horizontal Kana Alternates
		QOR_PP_TS__FEATURE_ID_hlig, // Historical Ligatures
		QOR_PP_TS__FEATURE_ID_hngl, // Hangul
		QOR_PP_TS__FEATURE_ID_hojo, // Hojo Kanji Forms (JIS X 0212-1990 Kanji Forms)
		QOR_PP_TS__FEATURE_ID_hwid, // Half Widths
		QOR_PP_TS__FEATURE_ID_ital, // Italics
		QOR_PP_TS__FEATURE_ID_jalt, // Justification Alternates
		QOR_PP_TS__FEATURE_ID_jp78, // JIS78 Forms
		QOR_PP_TS__FEATURE_ID_jp83, // JIS83 Forms
		QOR_PP_TS__FEATURE_ID_jp90, // JIS90 Forms
		QOR_PP_TS__FEATURE_ID_jp04, // JIS2004 Forms
		QOR_PP_TS__FEATURE_ID_kern, // Kerning
		QOR_PP_TS__FEATURE_ID_lfbd, // Left Bounds
		QOR_PP_TS__FEATURE_ID_liga, // Standard Ligatures
		QOR_PP_TS__FEATURE_ID_lnum, // Lining Figures
		QOR_PP_TS__FEATURE_ID_locl, // Localized Forms
		QOR_PP_TS__FEATURE_ID_ltra, // Left-to-right Alternates
		QOR_PP_TS__FEATURE_ID_ltrm, // Left-to-right Mirrored Forms
		QOR_PP_TS__FEATURE_ID_mark, // Mark Positioning
		QOR_PP_TS__FEATURE_ID_mgrk, // Mathematical Greek
		QOR_PP_TS__FEATURE_ID_mkmk, // Mark to Mark Positioning
		QOR_PP_TS__FEATURE_ID_mset, // Mark Positioning via Substitution
		QOR_PP_TS__FEATURE_ID_nalt, // Alternate Annotation Forms
		QOR_PP_TS__FEATURE_ID_nlck, // NLC Kanji Forms
		QOR_PP_TS__FEATURE_ID_nukt, // Nukta Forms
		QOR_PP_TS__FEATURE_ID_onum, // Oldstyle Figures
		QOR_PP_TS__FEATURE_ID_opbd, // Optical Bounds
		QOR_PP_TS__FEATURE_ID_ordn, // Ordinals
		QOR_PP_TS__FEATURE_ID_ornm, // Ornaments
		QOR_PP_TS__FEATURE_ID_palt, // Proportional Alternate Widths
		QOR_PP_TS__FEATURE_ID_pcap, // Petite Capitals
		QOR_PP_TS__FEATURE_ID_pkna, // Proportional Kana
		QOR_PP_TS__FEATURE_ID_pnum, // Proportional Figures
		QOR_PP_TS__FEATURE_ID_pres, // Pre-base Substitutions
		QOR_PP_TS__FEATURE_ID_psts, // Post-base Substitutions
		QOR_PP_TS__FEATURE_ID_pwid, // Proportional Widths
		QOR_PP_TS__FEATURE_ID_qwid, // Quarter Widths
		QOR_PP_TS__FEATURE_ID_rand, // Randomize
		QOR_PP_TS__FEATURE_ID_rclt, // Required Contextual Alternates
		QOR_PP_TS__FEATURE_ID_rkrf, // Rakar Forms
		QOR_PP_TS__FEATURE_ID_rlig, // Required Ligatures
		QOR_PP_TS__FEATURE_ID_rtbd, // Right Bounds
		QOR_PP_TS__FEATURE_ID_rtla, // Right-to-left Alternates
		QOR_PP_TS__FEATURE_ID_rtlm, // Right-to-left Mirrored Forms
		QOR_PP_TS__FEATURE_ID_ruby, // Ruby Notation Forms
		QOR_PP_TS__FEATURE_ID_rvrn, // Required Variation Alternates
		QOR_PP_TS__FEATURE_ID_salt, // Stylistic Alternates
		QOR_PP_TS__FEATURE_ID_sinf, // Scientific Inferiors
		QOR_PP_TS__FEATURE_ID_size, // Optical size
		QOR_PP_TS__FEATURE_ID_smcp, // Small Capitals
		QOR_PP_TS__FEATURE_ID_smpl, // Simplified Forms
		QOR_PP_TS__FEATURE_ID_ss01, // Stylistic Set 1
		QOR_PP_TS__FEATURE_ID_ss02, // Stylistic Set 2
		QOR_PP_TS__FEATURE_ID_ss03, // Stylistic Set 3
		QOR_PP_TS__FEATURE_ID_ss04, // Stylistic Set 4
		QOR_PP_TS__FEATURE_ID_ss05, // Stylistic Set 5
		QOR_PP_TS__FEATURE_ID_ss06, // Stylistic Set 6
		QOR_PP_TS__FEATURE_ID_ss07, // Stylistic Set 7
		QOR_PP_TS__FEATURE_ID_ss08, // Stylistic Set 8
		QOR_PP_TS__FEATURE_ID_ss09, // Stylistic Set 9
		QOR_PP_TS__FEATURE_ID_ss10, // Stylistic Set 10
		QOR_PP_TS__FEATURE_ID_ss11, // Stylistic Set 11
		QOR_PP_TS__FEATURE_ID_ss12, // Stylistic Set 12
		QOR_PP_TS__FEATURE_ID_ss13, // Stylistic Set 13
		QOR_PP_TS__FEATURE_ID_ss14, // Stylistic Set 14
		QOR_PP_TS__FEATURE_ID_ss15, // Stylistic Set 15
		QOR_PP_TS__FEATURE_ID_ss16, // Stylistic Set 16
		QOR_PP_TS__FEATURE_ID_ss17, // Stylistic Set 17
		QOR_PP_TS__FEATURE_ID_ss18, // Stylistic Set 18
		QOR_PP_TS__FEATURE_ID_ss19, // Stylistic Set 19
		QOR_PP_TS__FEATURE_ID_ss20, // Stylistic Set 20
		QOR_PP_TS__FEATURE_ID_ssty, // Math Script-style Alternates
		QOR_PP_TS__FEATURE_ID_stch, // Stretching Glyph Decomposition
		QOR_PP_TS__FEATURE_ID_subs, // Subscript
		QOR_PP_TS__FEATURE_ID_sups, // Superscript
		QOR_PP_TS__FEATURE_ID_swsh, // Swash
		QOR_PP_TS__FEATURE_ID_test, // Test features, only for development
		QOR_PP_TS__FEATURE_ID_titl, // Titling
		QOR_PP_TS__FEATURE_ID_tnam, // Traditional Name Forms
		QOR_PP_TS__FEATURE_ID_tnum, // Tabular Figures
		QOR_PP_TS__FEATURE_ID_trad, // Traditional Forms
		QOR_PP_TS__FEATURE_ID_twid, // Third Widths
		QOR_PP_TS__FEATURE_ID_unic, // Unicase
		QOR_PP_TS__FEATURE_ID_valt, // Alternate Vertical Metrics
		QOR_PP_TS__FEATURE_ID_vapk, // Kerning for Alternate Proportional Vertical Metrics
		QOR_PP_TS__FEATURE_ID_vatu, // Vattu Variants
		QOR_PP_TS__FEATURE_ID_vchw, // Vertical Contextual Half-width Spacing
		QOR_PP_TS__FEATURE_ID_vert, // Vertical Alternates
		QOR_PP_TS__FEATURE_ID_vhal, // Alternate Vertical Half Metrics
		QOR_PP_TS__FEATURE_ID_vkna, // Vertical Kana Alternates
		QOR_PP_TS__FEATURE_ID_vkrn, // Vertical Kerning
		QOR_PP_TS__FEATURE_ID_vpal, // Proportional Alternate Vertical Metrics
		QOR_PP_TS__FEATURE_ID_vrt2, // Vertical Alternates and Rotation
		QOR_PP_TS__FEATURE_ID_vrtr, // Vertical Alternates for Rotation
		QOR_PP_TS__FEATURE_ID_zero, // Slashed Zero
		QOR_PP_TS__FEATURE_ID_COUNT,
	};

	typedef struct TSfeature_set
	{
		uint64_t Flags[(QOR_PP_TS__FEATURE_ID_COUNT + 63) / 64];
	} TSfeature_set;

	typedef uint8_t TSop_kind;

	enum TSop_kind_enum
	{
		QOR_PP_TS__OP_KIND_END,
		QOR_PP_TS__OP_KIND_PRE_NORMALIZE_DOTTED_CIRCLES,
		QOR_PP_TS__OP_KIND_NORMALIZE,
		QOR_PP_TS__OP_KIND_NORMALIZE_HANGUL,
		QOR_PP_TS__OP_KIND_FLAG_JOINING_LETTERS,
		QOR_PP_TS__OP_KIND_BEGIN_GSUB,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES,
		QOR_PP_TS__OP_KIND_GSUB_FEATURES_WITH_USER,
		QOR_PP_TS__OP_KIND_GPOS_METRICS,
		QOR_PP_TS__OP_KIND_GPOS_FEATURES,
		QOR_PP_TS__OP_KIND_POST_GPOS_FIXUP,
		QOR_PP_TS__OP_KIND_STCH_POSTPASS,
		QOR_PP_TS__OP_KIND_BEGIN_CLUSTER,
		QOR_PP_TS__OP_KIND_END_CLUSTER,
		QOR_PP_TS__OP_KIND_END_SYLLABLE,
		QOR_PP_TS__OP_KIND_COUNT,
	};

	typedef struct TSfeature_stage
	{
		uint32_t FeatureCount;
		TSfeature_set Features;
	} TSfeature_stage;

	typedef struct TSop_list
	{
		uint32_t TotalFeatureCount;
		uint32_t FeatureStageCount;
		TSfeature_stage *FeatureStages;
		uint32_t OpCount;
		TSop_kind *Ops;
	} TSop_list;

	extern TSop_list TSOpList_Default;
	extern TSop_list TSOpList_Hangul;
	extern TSop_list TSOpList_ArabicRclt;
	extern TSop_list TSOpList_ArabicNoRclt;
	extern TSop_list TSOpList_Indic;
	extern TSop_list TSOpList_Khmer;
	extern TSop_list TSOpList_Myanmar;
	extern TSop_list TSOpList_Tibetan;
	extern TSop_list TSOpList_Use;

	#define QOR_PP_TS__MAXIMUM_DECOMPOSITION_CODEPOINTS 6

	struct TSscript_properties
	{
		uint32_t Tag;
		TS_shaper Shaper;
	};

	extern TSscript_properties TSScriptProperties[];

	TSfeature_id TSFeatureTagToId(TS_feature_tag Tag);
}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_PIPELINE
