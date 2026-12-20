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

	typedef uint32_t TSmcm_sequence_state;

	enum TSmcm_sequence_state_enum
	{
		QOR_PP_TS__MCM_SEQUENCE_STATE_NONE,
		QOR_PP_TS__MCM_SEQUENCE_STATE_OUT,
		QOR_PP_TS__MCM_SEQUENCE_STATE_IN,
	};

	typedef uint32_t TShangul_syllable_type;

	enum TShangul_syllable_type_enum
	{
		QOR_PP_TS__HANGUL_SYLLABLE_TYPE_NONE,

		QOR_PP_TS__HANGUL_SYLLABLE_TYPE_L,
		QOR_PP_TS__HANGUL_SYLLABLE_TYPE_V,
		QOR_PP_TS__HANGUL_SYLLABLE_TYPE_T,
		QOR_PP_TS__HANGUL_SYLLABLE_TYPE_LV,
		QOR_PP_TS__HANGUL_SYLLABLE_TYPE_LVT,

		QOR_PP_TS__HANGUL_SYLLABLE_TYPE_COUNT,
	};

	struct TShangul_syllable_info
	{
		TShangul_syllable_type Type;
		uint32_t Composable;
	};

	TShangul_syllable_info TSHangulSyllableInfo(uint32_t Codepoint);

	uint64_t TSSyllabicClassIsConsonant(TS_indic_syllabic_class Class);

	enum
	{
		QOR_PP_TS__FEATURE_MATCH_FLAG_KA_JA = (1 << 0),
		QOR_PP_TS__FEATURE_MATCH_FLAG_SSA_NYA = (1 << 1),
		QOR_PP_TS__FEATURE_MATCH_FLAG_RA_HA_VA = (1 << 2),
		QOR_PP_TS__FEATURE_MATCH_FLAG_YA = (1 << 3),
		QOR_PP_TS__FEATURE_MATCH_FLAG_CONSONANT = (1 << 4),
		QOR_PP_TS__FEATURE_MATCH_FLAG_NUKTA = (1 << 5),
		QOR_PP_TS__FEATURE_MATCH_FLAG_HALANT = (1 << 6),
		QOR_PP_TS__FEATURE_MATCH_FLAG_ZWJ = (1 << 7),
		QOR_PP_TS__FEATURE_MATCH_FLAG_ZWNJ = (1 << 8),
		QOR_PP_TS__FEATURE_MATCH_FLAG_INITIAL = (1 << 10),
		QOR_PP_TS__FEATURE_MATCH_FLAG_POST_BASE = (1 << 11),

		QOR_PP_TS__FEATURE_MATCH_FLAG_RPHF = QOR_PP_TS__FEATURE_FLAG0(rphf),
	};
#  define QOR_PP_TS__FEATURE_MATCH_MASK(W0, W1, W2, W3) (((uint64_t)(W0) << 48) | ((uint64_t)(W1) << 32) | ((uint64_t)(W0) << 16) | (uint64_t)(W0))
#  define QOR_PP_TS__FEATURE_MATCH_MASK_AKHN QOR_PP_TS__FEATURE_MATCH_MASK(0, QOR_PP_TS__FEATURE_MATCH_FLAG_KA_JA, QOR_PP_TS__FEATURE_MATCH_FLAG_HALANT, QOR_PP_TS__FEATURE_MATCH_FLAG_SSA_NYA)
#  define QOR_PP_TS__FEATURE_MATCH_MASK_BLWF_PRE QOR_PP_TS__FEATURE_MATCH_MASK(0, 0, QOR_PP_TS__FEATURE_MATCH_FLAG_RA_HA_VA | QOR_PP_TS__FEATURE_MATCH_FLAG_INITIAL, QOR_PP_TS__FEATURE_MATCH_FLAG_HALANT)
#  define QOR_PP_TS__FEATURE_MATCH_MASK_BLWF_PRE_OK QOR_PP_TS__FEATURE_MATCH_MASK(0, 0, QOR_PP_TS__FEATURE_MATCH_FLAG_RA_HA_VA, QOR_PP_TS__FEATURE_MATCH_FLAG_HALANT)
#  define QOR_PP_TS__FEATURE_MATCH_MASK_BLWF_POST QOR_PP_TS__FEATURE_MATCH_MASK(0, 0, QOR_PP_TS__FEATURE_MATCH_FLAG_HALANT, QOR_PP_TS__FEATURE_MATCH_FLAG_RA_HA_VA)
#  define QOR_PP_TS__FEATURE_MATCH_MASK_CJCT QOR_PP_TS__FEATURE_MATCH_MASK(0, QOR_PP_TS__FEATURE_MATCH_FLAG_CONSONANT, QOR_PP_TS__FEATURE_MATCH_FLAG_HALANT, QOR_PP_TS__FEATURE_MATCH_FLAG_CONSONANT)
#  define QOR_PP_TS__FEATURE_MATCH_MASK_HALF QOR_PP_TS__FEATURE_MATCH_MASK(QOR_PP_TS__FEATURE_MATCH_FLAG_CONSONANT | QOR_PP_TS__FEATURE_MATCH_FLAG_RPHF | QOR_PP_TS__FEATURE_MATCH_FLAG_POST_BASE, QOR_PP_TS__FEATURE_MATCH_FLAG_HALANT, QOR_PP_TS__FEATURE_MATCH_FLAG_ZWNJ, QOR_PP_TS__FEATURE_MATCH_FLAG_CONSONANT)
#  define QOR_PP_TS__FEATURE_MATCH_MASK_HALF_OK QOR_PP_TS__FEATURE_MATCH_MASK(QOR_PP_TS__FEATURE_MATCH_FLAG_CONSONANT, QOR_PP_TS__FEATURE_MATCH_FLAG_HALANT, 0, 0)
#  define QOR_PP_TS__FEATURE_MATCH_MASK_NUKT QOR_PP_TS__FEATURE_MATCH_MASK(0, 0, QOR_PP_TS__FEATURE_MATCH_FLAG_CONSONANT, QOR_PP_TS__FEATURE_MATCH_FLAG_HALANT)
#  define QOR_PP_TS__FEATURE_MATCH_MASK_PSTF QOR_PP_TS__FEATURE_MATCH_MASK(0, 0, QOR_PP_TS__FEATURE_MATCH_FLAG_HALANT | QOR_PP_TS__FEATURE_MATCH_FLAG_INITIAL, QOR_PP_TS__FEATURE_MATCH_FLAG_YA)
#  define QOR_PP_TS__FEATURE_MATCH_MASK_VATU QOR_PP_TS__FEATURE_MATCH_MASK(0, QOR_PP_TS__FEATURE_MATCH_FLAG_CONSONANT, QOR_PP_TS__FEATURE_MATCH_FLAG_HALANT, QOR_PP_TS__FEATURE_MATCH_FLAG_RA_HA_VA)

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_SHAPER_SUPPORT
