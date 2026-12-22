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

// doc: docs/src/qor/essentials/text/segment/break_engine.md

#ifndef QOR_PP_H_TEXT_SEGMENT_BREAK_ENGINE
#define QOR_PP_H_TEXT_SEGMENT_BREAK_ENGINE

namespace qor{ namespace textsegment{

	// Flags is TS_break_flags (uint32_t), not uint8_t: QOR_PP_TS_BREAK_FLAG_SENTENCE is
	// 1 << 8, which does not fit in a byte. TS_break.Flags is already uint32_t.
	void TSDoBreak(TS_break_state *State, int32_t Position, TS_break_flags Flags, TS_direction Direction, TS_direction ParagraphDirection, TS_script Script);

	// The line break state is a 4-character history. Each character is a bags of 12 bits (padded to 16 bits).
	// Each character specifies allowed and required breaks on 6 levels of priority.
	// A required break implies an allowed break.
	// A priority N break implies priority 0..N-1 breaks.
	enum
	{
		QOR_PP_TS__LINE_BREAK_ALLOWED0 = 1,
		QOR_PP_TS__LINE_BREAK_ALLOWED1 = 3,
		QOR_PP_TS__LINE_BREAK_ALLOWED2 = 7,
		QOR_PP_TS__LINE_BREAK_ALLOWED3 = 0xF,
		QOR_PP_TS__LINE_BREAK_ALLOWED4 = 0x1F,
		QOR_PP_TS__LINE_BREAK_ALLOWED5 = 0x3F,
		QOR_PP_TS__LINE_BREAK_REQUIRED0 = (1 << 6) | QOR_PP_TS__LINE_BREAK_ALLOWED0,
		QOR_PP_TS__LINE_BREAK_REQUIRED1 = (3 << 6) | QOR_PP_TS__LINE_BREAK_ALLOWED1,
		QOR_PP_TS__LINE_BREAK_REQUIRED2 = (7 << 6) | QOR_PP_TS__LINE_BREAK_ALLOWED2,
		QOR_PP_TS__LINE_BREAK_REQUIRED3 = (0xF << 6) | QOR_PP_TS__LINE_BREAK_ALLOWED3,
		QOR_PP_TS__LINE_BREAK_REQUIRED4 = (0x1F << 6) | QOR_PP_TS__LINE_BREAK_ALLOWED4,
		QOR_PP_TS__LINE_BREAK_REQUIRED5 = (0x3F << 6) | QOR_PP_TS__LINE_BREAK_ALLOWED5,
		QOR_PP_TS__LINE_BREAK_REQUIRED_MASK = 0x3F << 6,
		QOR_PP_TS__LINE_BREAK_ALLOWED_MASK = 0x3F,
		QOR_PP_TS__LINE_BREAK_MASK = QOR_PP_TS__LINE_BREAK_REQUIRED_MASK | QOR_PP_TS__LINE_BREAK_ALLOWED_MASK,
	};

	void TSDoLineBreak(TS_break_state *State, int Position, uint64_t EffectiveLineBreaks);
	void TSBreakStateStartParagraph(TS_break_state *State);

	typedef uint32_t TSbreak_flush_flags;

	enum TSbreak_flush_flags_enum
	{
		QOR_PP_TS__BREAK_FLUSH_FLAG_NONE,
		QOR_PP_TS__BREAK_FLUSH_FLAG_SCRIPT = (1 << 0),
		QOR_PP_TS__BREAK_FLUSH_FLAG_DIRECTION_2 = (1 << 1),
		QOR_PP_TS__BREAK_FLUSH_FLAG_DIRECTION_1 = (1 << 2),
		QOR_PP_TS__BREAK_FLUSH_FLAG_DIRECTION_PARAGRAPH = (1 << 3),
	};

	void TSFlushDirection(TS_break_state *State, TS_direction *LastDirection, TS_unicode_bidirectional_class BidirectionalClass, int16_t PositionOffset);
	void TSBreakAddCodepoint(TS_break_state *State, uint32_t Codepoint, uint32_t PositionIncrement, int MaybeEndOfText);

}}//qor::textsegment

#endif//QOR_PP_H_TEXT_SEGMENT_BREAK_ENGINE
