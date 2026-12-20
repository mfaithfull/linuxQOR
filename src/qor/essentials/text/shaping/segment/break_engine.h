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

// doc: docs/src/qor/essentials/text/shaping/segment/break_engine.md

#ifndef QOR_PP_H_TEXT_SHAPING_SEGMENT_BREAK_ENGINE
#define QOR_PP_H_TEXT_SHAPING_SEGMENT_BREAK_ENGINE

namespace qor{ namespace textshaping{

	void kbts__DoBreak(kbts_break_state *State, kbts_s32 Position, kbts_u8 Flags, kbts_direction Direction, kbts_direction ParagraphDirection, kbts_script Script);

	// The line break state is a 4-character history. Each character is a bags of 12 bits (padded to 16 bits).
	// Each character specifies allowed and required breaks on 6 levels of priority.
	// A required break implies an allowed break.
	// A priority N break implies priority 0..N-1 breaks.
	enum
	{
		KBTS__LINE_BREAK_ALLOWED0 = 1,
		KBTS__LINE_BREAK_ALLOWED1 = 3,
		KBTS__LINE_BREAK_ALLOWED2 = 7,
		KBTS__LINE_BREAK_ALLOWED3 = 0xF,
		KBTS__LINE_BREAK_ALLOWED4 = 0x1F,
		KBTS__LINE_BREAK_ALLOWED5 = 0x3F,
		KBTS__LINE_BREAK_REQUIRED0 = (1 << 6) | KBTS__LINE_BREAK_ALLOWED0,
		KBTS__LINE_BREAK_REQUIRED1 = (3 << 6) | KBTS__LINE_BREAK_ALLOWED1,
		KBTS__LINE_BREAK_REQUIRED2 = (7 << 6) | KBTS__LINE_BREAK_ALLOWED2,
		KBTS__LINE_BREAK_REQUIRED3 = (0xF << 6) | KBTS__LINE_BREAK_ALLOWED3,
		KBTS__LINE_BREAK_REQUIRED4 = (0x1F << 6) | KBTS__LINE_BREAK_ALLOWED4,
		KBTS__LINE_BREAK_REQUIRED5 = (0x3F << 6) | KBTS__LINE_BREAK_ALLOWED5,
		KBTS__LINE_BREAK_REQUIRED_MASK = 0x3F << 6,
		KBTS__LINE_BREAK_ALLOWED_MASK = 0x3F,
		KBTS__LINE_BREAK_MASK = KBTS__LINE_BREAK_REQUIRED_MASK | KBTS__LINE_BREAK_ALLOWED_MASK,
	};

	void kbts__DoLineBreak(kbts_break_state *State, int Position, kbts_u64 EffectiveLineBreaks);
	void kbts__BreakStateStartParagraph(kbts_break_state *State);

	typedef kbts_u32 kbts__break_flush_flags;

	enum kbts__break_flush_flags_enum
	{
		KBTS__BREAK_FLUSH_FLAG_NONE,
		KBTS__BREAK_FLUSH_FLAG_SCRIPT = (1 << 0),
		KBTS__BREAK_FLUSH_FLAG_DIRECTION_2 = (1 << 1),
		KBTS__BREAK_FLUSH_FLAG_DIRECTION_1 = (1 << 2),
		KBTS__BREAK_FLUSH_FLAG_DIRECTION_PARAGRAPH = (1 << 3),
	};

	void kbts__FlushDirection(kbts_break_state *State, kbts_direction *LastDirection, kbts_unicode_bidirectional_class BidirectionalClass, kbts_s16 PositionOffset);
	void kbts__BreakAddCodepoint(kbts_break_state *State, kbts_u32 Codepoint, kbts_u32 PositionIncrement, int MaybeEndOfText);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_SEGMENT_BREAK_ENGINE
