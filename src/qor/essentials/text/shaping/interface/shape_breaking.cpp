// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_breaking.md

#include "src/configuration/configuration.h"

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../interface/shape_breaking.h"

namespace qor{ namespace textshaping{

	ShapeBreaking::ShapeBreaking()
	{
		std::memset(&m_state, 0, sizeof(m_state));
	}

	ShapeBreaking::ShapeBreaking(ShapeBreaking && src) noexcept :
		m_state(src.m_state)
	{
		std::memset(&src.m_state, 0, sizeof(src.m_state));
	}

	ShapeBreaking & ShapeBreaking::operator =(ShapeBreaking && src) noexcept
	{
		if(this != &src)
		{
			m_state = src.m_state;
			std::memset(&src.m_state, 0, sizeof(src.m_state));
		}

		return *this;
	}

	ShapeBreaking::~ShapeBreaking()
	{
	}

	void ShapeBreaking::Begin(TS_direction ParagraphDirection, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags)
	{
		TS_BreakBegin(&m_state, ParagraphDirection, JapaneseLineBreakStyle, ConfigFlags);
	}

	void ShapeBreaking::AddCodepoint(int Codepoint, int PositionIncrement, int EndOfText)
	{
		TS_BreakAddCodepoint(&m_state, Codepoint, PositionIncrement, EndOfText);
	}

	void ShapeBreaking::End()
	{
		TS_BreakEnd(&m_state);
	}

	int ShapeBreaking::Break(TS_break *Break)
	{
		return TS_Break(&m_state, Break);
	}

	void ShapeBreaking::BreakEntireString(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags, const void *Input, int InputSizeInBytes, TS_text_format InputFormat, TS_break *Breaks, int BreakCapacity, int *BreakCount, TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount)
	{
		TS_BreakEntireString(Direction, JapaneseLineBreakStyle, ConfigFlags, Input, InputSizeInBytes, InputFormat, Breaks, BreakCapacity, BreakCount, BreakFlags, BreakFlagCapacity, BreakFlagCount);
	}

	void ShapeBreaking::BreakEntireStringUtf32(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags, const int *Utf32, int Utf32Count, TS_break *Breaks, int BreakCapacity, int *BreakCount, TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount)
	{
		TS_BreakEntireStringUtf32(Direction, JapaneseLineBreakStyle, ConfigFlags, Utf32, Utf32Count, Breaks, BreakCapacity, BreakCount, BreakFlags, BreakFlagCapacity, BreakFlagCount);
	}

	void ShapeBreaking::BreakEntireStringUtf8(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags, const char *Utf8, int Utf8Length, TS_break *Breaks, int BreakCapacity, int *BreakCount, TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount)
	{
		TS_BreakEntireStringUtf8(Direction, JapaneseLineBreakStyle, ConfigFlags, Utf8, Utf8Length, Breaks, BreakCapacity, BreakCount, BreakFlags, BreakFlagCapacity, BreakFlagCount);
	}

	void ShapeBreaking::GuessTextProperties(void *Text, int TextSizeInBytes, TS_text_format Format, TS_direction *Direction, TS_script *Script)
	{
		TS_GuessTextProperties(Text, TextSizeInBytes, Format, Direction, Script);
	}

	void ShapeBreaking::GuessTextPropertiesUtf32(const int *Utf32, int Utf32Count, TS_direction *Direction, TS_script *Script)
	{
		TS_GuessTextPropertiesUtf32(Utf32, Utf32Count, Direction, Script);
	}

	void ShapeBreaking::GuessTextPropertiesUtf8(const char *Utf8, int Utf8Length, TS_direction *Direction, TS_script *Script)
	{
		TS_GuessTextPropertiesUtf8(Utf8, Utf8Length, Direction, Script);
	}

}}//qor::textshaping