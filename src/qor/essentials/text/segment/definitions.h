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

// doc: docs/src/qor/essentials/text/segment/definitions.md

#ifndef QOR_PP_H_TEXT_SEGMENT_DEFINITIONS
#define QOR_PP_H_TEXT_SEGMENT_DEFINITIONS

#include "src/qor/essentials/text/unicode/scripts_ts.h"

namespace qor{ namespace textsegment{

using qor::unicode::TS_script;
using qor::unicode::TS_script_tag;
using qor::unicode::TS_script_enum;
using qor::unicode::TS_script_tag_enum;
using enum qor::unicode::TS_script_enum;
using enum qor::unicode::TS_script_tag_enum;
using qor::unicode::TS_ScriptTagToScript;

typedef uint32_t TS_break_flags;
enum TS_break_flags_enum
{
	// Direction changes from left-to-right to right-to-left, or vice versa.
	QOR_PP_TS_BREAK_FLAG_DIRECTION = 1 << 0,
	// Script changes.
	// Note that some characters, such as digits, are used in multiple
	// scripts and, as such, will not produce script breaks.
	QOR_PP_TS_BREAK_FLAG_SCRIPT = 1 << 1,
	// Graphemes are "visual units". They may be composed of more than one codepoint.
	// They are used as interaction boundaries in graphical interfaces, e.g. moving the
	// caret.
	QOR_PP_TS_BREAK_FLAG_GRAPHEME = 1 << 2,
	// In most scripts, words are broken up by whitespace, but Unicode word breaking has
	// better script coverage and also handles some special cases that a simple stateless
	// loop cannot handle.
	QOR_PP_TS_BREAK_FLAG_WORD = 1 << 3,
	// By default, you are not allowed to break a line.
	// Soft line breaks allow for line breaking, but do not require it.
	// This is useful for when you are doing line wrapping.
	QOR_PP_TS_BREAK_FLAG_LINE_SOFT = 1 << 4,
	// Hard line breaks are required. They signal the end of a paragraph.
	// (In Unicode, there is no meaningful distinction between a line and a paragraph.
	// a paragraph is pretty much just a line of text that can wrap.)
	QOR_PP_TS_BREAK_FLAG_LINE_HARD = 1 << 5,
	// Used for manual segmentation in the context.
	QOR_PP_TS_BREAK_FLAG_MANUAL = 1 << 6,

	QOR_PP_TS_BREAK_FLAG_PARAGRAPH_DIRECTION = 1 << 7,
	// Sentence boundaries (UAX #29 SB, decision D-4 / A14). Opt-in via
	// QOR_PP_TS_BREAK_CONFIG_FLAG_SENTENCE_SEGMENTATION; deliberately not part of
	// FLAG_ANY (which already excludes PARAGRAPH_DIRECTION and MANUAL).
	QOR_PP_TS_BREAK_FLAG_SENTENCE = 1 << 8,

	QOR_PP_TS_BREAK_FLAG_LINE = QOR_PP_TS_BREAK_FLAG_LINE_SOFT | QOR_PP_TS_BREAK_FLAG_LINE_HARD,
	QOR_PP_TS_BREAK_FLAG_ANY = QOR_PP_TS_BREAK_FLAG_DIRECTION | QOR_PP_TS_BREAK_FLAG_SCRIPT | QOR_PP_TS_BREAK_FLAG_GRAPHEME | QOR_PP_TS_BREAK_FLAG_WORD | QOR_PP_TS_BREAK_FLAG_LINE_SOFT | QOR_PP_TS_BREAK_FLAG_LINE_HARD,
};

// Japanese text contains "kinsoku" characters, around which breaking a line is forbidden.
// Exactly which characters are "kinsoku" or not depends on the context:
// - Strict style has the largest amount of kinsoku characters, which leads to longer lines.
// - Loose style has the smallest amount of kinsoku characters, which leads to smaller lines.
// - Normal style is somewhere in the middle.
// Note that, while the Unicode standard mentions all three of these styles, it does not mention
// any differences between the normal and loose styles.
// As such, normal and loose styles currently behave the same.
typedef uint8_t TS_japanese_line_break_style;
enum TS_japanese_line_break_style_enum
{
	// The Unicode standard does not define what strict style is used for.
	// Supposedly, it is used for anything that does not fall into the other two categories of text.
	QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_STRICT,

	// Normal style is used for books and documents.
	QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL,

	// Loose style is used for newspapers, and (I assume) any other narrow column format.
	QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_LOOSE,

	QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_COUNT,
};

typedef uint32_t TS_break_state_flags;
enum TS_break_state_flags_enum
{
	QOR_PP_TS_BREAK_STATE_FLAG_STARTED = 1,
	QOR_PP_TS_BREAK_STATE_FLAG_END = 2,

	// Bidirectional flags
	QOR_PP_TS_BREAK_STATE_FLAG_SAW_R_AFTER_L = 8,
	QOR_PP_TS_BREAK_STATE_FLAG_SAW_AL_AFTER_LR = 0x10,
	QOR_PP_TS_BREAK_STATE_FLAG_LAST_WAS_BRACKET = 0x20,
};

typedef uint32_t TS_text_format;
enum TS_text_format_enum
{
	QOR_PP_TS_TEXT_FORMAT_NONE,

	QOR_PP_TS_TEXT_FORMAT_UTF32,
	QOR_PP_TS_TEXT_FORMAT_UTF8,

	QOR_PP_TS_TEXT_FORMAT_COUNT,
};

typedef uint32_t TS_direction;
enum TS_direction_enum
{
	QOR_PP_TS_DIRECTION_DONT_KNOW,
	QOR_PP_TS_DIRECTION_LTR,
	QOR_PP_TS_DIRECTION_RTL,

	QOR_PP_TS_DIRECTION_COUNT,
};

typedef uint32_t TS_break_config_flags;
enum TS_break_config_flags_enum
{
	QOR_PP_TS_BREAK_CONFIG_FLAG_NONE,

	QOR_PP_TS_BREAK_CONFIG_FLAG_END_OF_TEXT_GENERATES_HARD_LINE_BREAK = 1,

	// Run the UAX #29 sentence-boundary (SB) machine and emit
	// QOR_PP_TS_BREAK_FLAG_SENTENCE breaks. Off by default so existing callers
	// (shaping, goldens) are unaffected.
	QOR_PP_TS_BREAK_CONFIG_FLAG_SENTENCE_SEGMENTATION = 2,
};

typedef uint8_t TS_unicode_bidirectional_class;
enum TS_unicode_bidirectional_class_enum
{
	QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_NI,
	QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_BN, // Formatting characters need to be ignored.
	QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_L,
	QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_R,
	QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_NSM,
	QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_AL,
	QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_AN,
	QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_EN,
	QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_ES,
	QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_ET,
	QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_CS,
	QOR_PP_TS_UNICODE_BIDIRECTIONAL_CLASS_COUNT,
};

typedef uint8_t TS_unicode_flags;
enum TS_unicode_flag_enum
{
	QOR_PP_TS_UNICODE_FLAG_MODIFIER_COMBINING_MARK = (1 << 0),
	QOR_PP_TS_UNICODE_FLAG_DEFAULT_IGNORABLE = (1 << 1),
	QOR_PP_TS_UNICODE_FLAG_OPEN_BRACKET = (1 << 2),
	QOR_PP_TS_UNICODE_FLAG_CLOSE_BRACKET = (1 << 3),
	QOR_PP_TS_UNICODE_FLAG_PART_OF_WORD = (1 << 4),
	QOR_PP_TS_UNICODE_FLAG_DECIMAL_DIGIT = (1 << 5),
	QOR_PP_TS_UNICODE_FLAG_NON_SPACING_MARK = (1 << 6),
	QOR_PP_TS_UNICODE_FLAG_RECOMPOSITION_RHS = (1 << 7),

	QOR_PP_TS_UNICODE_FLAG_MIRRORED = QOR_PP_TS_UNICODE_FLAG_OPEN_BRACKET | QOR_PP_TS_UNICODE_FLAG_CLOSE_BRACKET,
};

typedef uint8_t TS_line_break_class;
enum TS_line_break_class_enum
{
	/*  0 */ QOR_PP_TS_LINE_BREAK_CLASS_Onea,
	/*  1 */ QOR_PP_TS_LINE_BREAK_CLASS_Oea,
	/*  2 */ QOR_PP_TS_LINE_BREAK_CLASS_Ope,
	/*  3 */ QOR_PP_TS_LINE_BREAK_CLASS_BK,
	/*  4 */ QOR_PP_TS_LINE_BREAK_CLASS_CR,
	/*  5 */ QOR_PP_TS_LINE_BREAK_CLASS_LF,
	/*  6 */ QOR_PP_TS_LINE_BREAK_CLASS_NL,
	/*  7 */ QOR_PP_TS_LINE_BREAK_CLASS_SP,
	/*  8 */ QOR_PP_TS_LINE_BREAK_CLASS_ZW,
	/*  9 */ QOR_PP_TS_LINE_BREAK_CLASS_WJ,
	/* 10 */ QOR_PP_TS_LINE_BREAK_CLASS_GLnea,
	/* 11 */ QOR_PP_TS_LINE_BREAK_CLASS_GLea,
	/* 12 */ QOR_PP_TS_LINE_BREAK_CLASS_CLnea,
	/* 13 */ QOR_PP_TS_LINE_BREAK_CLASS_CLea,
	/* 14 */ QOR_PP_TS_LINE_BREAK_CLASS_CPnea,
	/* 15 */ QOR_PP_TS_LINE_BREAK_CLASS_CPea,
	/* 16 */ QOR_PP_TS_LINE_BREAK_CLASS_EXnea,
	/* 17 */ QOR_PP_TS_LINE_BREAK_CLASS_EXea,
	/* 18 */ QOR_PP_TS_LINE_BREAK_CLASS_SY,
	/* 19 */ QOR_PP_TS_LINE_BREAK_CLASS_BAnea,
	/* 20 */ QOR_PP_TS_LINE_BREAK_CLASS_BAea,
	/* 21 */ QOR_PP_TS_LINE_BREAK_CLASS_OPnea,
	/* 22 */ QOR_PP_TS_LINE_BREAK_CLASS_OPea,
	/* 23 */ QOR_PP_TS_LINE_BREAK_CLASS_QU,
	/* 24 */ QOR_PP_TS_LINE_BREAK_CLASS_QUPi,
	/* 25 */ QOR_PP_TS_LINE_BREAK_CLASS_QUPf,
	/* 26 */ QOR_PP_TS_LINE_BREAK_CLASS_IS,
	/* 27 */ QOR_PP_TS_LINE_BREAK_CLASS_NSnea,
	/* 28 */ QOR_PP_TS_LINE_BREAK_CLASS_NSea,
	/* 29 */ QOR_PP_TS_LINE_BREAK_CLASS_B2,
	/* 30 */ QOR_PP_TS_LINE_BREAK_CLASS_CB,
	/* 31 */ QOR_PP_TS_LINE_BREAK_CLASS_HY,
	/* 32 */ QOR_PP_TS_LINE_BREAK_CLASS_HH,
	/* 33 */ QOR_PP_TS_LINE_BREAK_CLASS_INnea,
	/* 34 */ QOR_PP_TS_LINE_BREAK_CLASS_INea,
	/* 35 */ QOR_PP_TS_LINE_BREAK_CLASS_BB,
	/* 36 */ QOR_PP_TS_LINE_BREAK_CLASS_HL,
	/* 37 */ QOR_PP_TS_LINE_BREAK_CLASS_ALnea,
	/* 38 */ QOR_PP_TS_LINE_BREAK_CLASS_ALea,
	/* 39 */ QOR_PP_TS_LINE_BREAK_CLASS_NU,
	/* 40 */ QOR_PP_TS_LINE_BREAK_CLASS_PRnea,
	/* 41 */ QOR_PP_TS_LINE_BREAK_CLASS_PRea,
	/* 42 */ QOR_PP_TS_LINE_BREAK_CLASS_IDnea,
	/* 43 */ QOR_PP_TS_LINE_BREAK_CLASS_IDea,
	/* 44 */ QOR_PP_TS_LINE_BREAK_CLASS_IDpe,
	/* 45 */ QOR_PP_TS_LINE_BREAK_CLASS_EBnea,
	/* 46 */ QOR_PP_TS_LINE_BREAK_CLASS_EBea,
	/* 47 */ QOR_PP_TS_LINE_BREAK_CLASS_EM,
	/* 48 */ QOR_PP_TS_LINE_BREAK_CLASS_POnea,
	/* 49 */ QOR_PP_TS_LINE_BREAK_CLASS_POea,
	/* 50 */ QOR_PP_TS_LINE_BREAK_CLASS_JL,
	/* 51 */ QOR_PP_TS_LINE_BREAK_CLASS_JV,
	/* 52 */ QOR_PP_TS_LINE_BREAK_CLASS_JT,
	/* 53 */ QOR_PP_TS_LINE_BREAK_CLASS_H2,
	/* 54 */ QOR_PP_TS_LINE_BREAK_CLASS_H3,
	/* 55 */ QOR_PP_TS_LINE_BREAK_CLASS_AP,
	/* 56 */ QOR_PP_TS_LINE_BREAK_CLASS_AK,
	/* 57 */ QOR_PP_TS_LINE_BREAK_CLASS_DOTTED_CIRCLE,
	/* 58 */ QOR_PP_TS_LINE_BREAK_CLASS_AS,
	/* 59 */ QOR_PP_TS_LINE_BREAK_CLASS_VF,
	/* 60 */ QOR_PP_TS_LINE_BREAK_CLASS_VI,
	/* 61 */ QOR_PP_TS_LINE_BREAK_CLASS_RI,
	/* 62 */ QOR_PP_TS_LINE_BREAK_CLASS_ALpe,

	/* 63 */ QOR_PP_TS_LINE_BREAK_CLASS_COUNT,

	/* 64 */ QOR_PP_TS_LINE_BREAK_CLASS_CM,
	/* 65 */ QOR_PP_TS_LINE_BREAK_CLASS_ZWJ,

	// CJ resolves to either NS or ID depending on the (Japanese) line break style.
	// NS is strict line breaking, used for long lines.
	// ID is normal line breaking, used for normal body text.
	/* 66 */ QOR_PP_TS_LINE_BREAK_CLASS_CJ,

	/* 67 */ QOR_PP_TS_LINE_BREAK_CLASS_SOT,
	/* 68 */ QOR_PP_TS_LINE_BREAK_CLASS_EOT,
};

// @Cleanup: Merge EX and FO.
typedef uint8_t TS_word_break_class;
enum TS_word_break_class_enum
{
	QOR_PP_TS_WORD_BREAK_CLASS_Onep,
	QOR_PP_TS_WORD_BREAK_CLASS_Oep,
	QOR_PP_TS_WORD_BREAK_CLASS_CR,
	QOR_PP_TS_WORD_BREAK_CLASS_LF,
	QOR_PP_TS_WORD_BREAK_CLASS_NL,
	QOR_PP_TS_WORD_BREAK_CLASS_EX,
	QOR_PP_TS_WORD_BREAK_CLASS_ZWJ,
	QOR_PP_TS_WORD_BREAK_CLASS_RI,
	QOR_PP_TS_WORD_BREAK_CLASS_FO,
	QOR_PP_TS_WORD_BREAK_CLASS_KA,
	QOR_PP_TS_WORD_BREAK_CLASS_HL,
	QOR_PP_TS_WORD_BREAK_CLASS_ALnep,
	QOR_PP_TS_WORD_BREAK_CLASS_ALep,
	QOR_PP_TS_WORD_BREAK_CLASS_SQ,
	QOR_PP_TS_WORD_BREAK_CLASS_DQ,
	QOR_PP_TS_WORD_BREAK_CLASS_MNL,
	QOR_PP_TS_WORD_BREAK_CLASS_ML,
	QOR_PP_TS_WORD_BREAK_CLASS_MN,
	QOR_PP_TS_WORD_BREAK_CLASS_NM,
	QOR_PP_TS_WORD_BREAK_CLASS_ENL,
	QOR_PP_TS_WORD_BREAK_CLASS_WSS,

	QOR_PP_TS_WORD_BREAK_CLASS_SOT,
};

// UAX #29 Sentence_Break property values (UCD 18.0.0). The ordinals mirror
// qor_unicode's ucd_sb_names order (ucdtables_gen.hh) so that
// TSGetUnicodeSentenceBreakClass returns the class value directly.
typedef uint8_t TS_sentence_break_class;
enum TS_sentence_break_class_enum
{
	/*  0 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_ATerm,
	/*  1 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_CR,
	/*  2 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_Close,
	/*  3 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_Extend,
	/*  4 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_Format,
	/*  5 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_LF,
	/*  6 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_Lower,
	/*  7 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_Numeric,
	/*  8 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_OLetter,
	/*  9 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_Other,
	/* 10 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_SContinue,
	/* 11 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_STerm,
	/* 12 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_Sep,
	/* 13 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_Sp,
	/* 14 */ QOR_PP_TS_SENTENCE_BREAK_CLASS_Upper,

	QOR_PP_TS_SENTENCE_BREAK_CLASS_COUNT,

	// Sentinel for "start of text". SB class 0 is ATerm, so a memset-zeroed state
	// would otherwise read the first codepoint's predecessor as ATerm; TS_BreakBegin
	// must initialise the last-class fields to this.
	QOR_PP_TS_SENTENCE_BREAK_CLASS_SOT = 0xFF,
};

// Position within an "SATerm Close* Sp*" chain, used by the SB8/SB8a/SB9/SB10/SB11
// rules. NONE means no active chain.
typedef uint8_t TS_sentence_break_chain;
enum TS_sentence_break_chain_enum
{
	QOR_PP_TS_SENTENCE_BREAK_CHAIN_NONE,
	QOR_PP_TS_SENTENCE_BREAK_CHAIN_TERM,  // just saw a SATerm
	QOR_PP_TS_SENTENCE_BREAK_CHAIN_CLOSE, // SATerm followed by Close+
	QOR_PP_TS_SENTENCE_BREAK_CHAIN_SP,    // SATerm Close* Sp+
};

typedef struct TS_break
{
	// The break code mostly works in relative positions, but we convert to absolute positions for the user.
	// That way, breaks can be trivially stored and compared and such and it just works.
	int Position;
	TS_break_flags Flags;
	TS_direction Direction; // Only valid if (Flags & QOR_PP_TS_BREAK_FLAG_DIRECTION).
	TS_direction ParagraphDirection; // Only valid if (Flags & QOR_PP_TS_BREAK_FLAG_PARAGRAPH_DIRECTION).
	TS_script Script;       // Only valid if (Flags & QOR_PP_TS_BREAK_FLAG_SCRIPT).
} TS_break;

typedef struct TS_bracket
{
	uint32_t Codepoint;
	uint32_t Position;
	uint8_t Direction;
	uint8_t Script;
} TS_bracket;

#define QOR_PP_TS_MAXIMUM_CODEPOINT_SCRIPTS 23

// In the worst case, a single call to BreakAddCodepoint would generate 4 breaks.
// We buffer breaks to reorder them before returning them to the user.
// This potentially requires infinite memory, which we don't have, so you may want to tweak this constant,
// although, really, if the defaults don't work, then you have likely found very strange/adversarial text.
typedef struct TS_break_state
{
	TS_break Breaks[8];
	uint32_t BreakCount;

	TS_direction ParagraphDirection;
	TS_direction UserParagraphDirection;

	uint32_t CurrentPosition;
	uint32_t ParagraphStartPosition;

	uint32_t LastScriptBreakPosition;
	uint32_t LastDirectionBreakPosition;
	uint8_t LastScriptBreakScript;
	uint8_t LastDirectionBreakDirection;

	int16_t ScriptPositionOffset;
	uint32_t ScriptCount;
	uint8_t ScriptSet[QOR_PP_TS_MAXIMUM_CODEPOINT_SCRIPTS];

	TS_bracket Brackets[64];
	uint32_t BracketCount;
	TS_break_state_flags Flags;

	uint32_t FlagState; // u8(TS_break_flags)x4
	int16_t PositionOffset2;
	int16_t PositionOffset3;

	uint32_t WordBreakHistory; // u8x4
	uint16_t WordBreaks; // u4x4
	uint16_t WordUnbreaks; // u4x4
	int16_t WordBreak2PositionOffset;

	uint64_t LineBreaks; // u16x4
	// Instead of staying synchronized with LineBreaks/LineUnbreaks,
	// this advances every character always.
	// (This is only needed because ZWJ can create an unbreak while simultaneously being ignored.)
	uint64_t LineUnbreaksAsync; // u16x4
	uint64_t LineUnbreaks; // u16x4
	uint32_t LineBreakHistory; // u8(line_break_class)x4
	int16_t LineBreak2PositionOffset;
	int16_t LineBreak3PositionOffset;

	uint8_t LastDirection;
	uint8_t BidirectionalClass2;
	uint8_t BidirectionalClass1;
	int16_t Bidirectional1PositionOffset;
	int16_t Bidirectional2PositionOffset; // Unused

	TS_japanese_line_break_style JapaneseLineBreakStyle;
	TS_break_config_flags ConfigFlags;
	uint8_t GraphemeBreakState;
	uint8_t LastLineBreakClass;
	uint8_t LastWordBreakClass;
	uint8_t LastWordBreakClassIncludingIgnored;

	// Sentence segmentation (UAX #29 SB). LastSentenceBreakClass/2 hold the SB5-collapsed
	// previous class(es); the chain fields track an "SATerm Close* Sp*" run; the SB8 fields
	// defer the Lower-reachability lookahead. Initialised to SOT by TS_BreakBegin.
	uint8_t LastSentenceBreakClass;
	uint8_t LastSentenceBreakClass2;
	TS_sentence_break_chain SentenceBreakChain;
	uint8_t SentenceBreakChainIsATerm;
	uint8_t SentenceBreakSB8Pending;
	uint32_t SentenceBreakSB8Position;
} TS_break_state;

typedef struct TS_decode
{
	int Codepoint;

	int SourceCharactersConsumed;
	int Valid;
} TS_decode;

}}//qor::textsegment

#endif//QOR_PP_H_TEXT_SEGMENT_DEFINITIONS
