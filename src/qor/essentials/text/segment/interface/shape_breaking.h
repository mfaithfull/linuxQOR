// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/segment/interface/shape_breaking.md

#ifndef QOR_PP_H_TEXT_SEGMENT_INTERFACE_SHAPE_BREAKING
#define QOR_PP_H_TEXT_SEGMENT_INTERFACE_SHAPE_BREAKING

#include "src/configuration/configuration.h"

#include "../definitions.h"

namespace qor{ namespace textsegment{

	class qor_pp_module_interface(QOR_TEXTSEGMENT) ShapeBreaking
	{
	public:

		ShapeBreaking();

		ShapeBreaking(const ShapeBreaking & src) = delete;
		ShapeBreaking & operator =(const ShapeBreaking & src) = delete;

		ShapeBreaking(ShapeBreaking && src) noexcept;
		ShapeBreaking & operator =(ShapeBreaking && src) noexcept;

		~ShapeBreaking();

		void Begin(TS_direction ParagraphDirection, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags);
		void AddCodepoint(int Codepoint, int PositionIncrement, int EndOfText);
		void End();
		int Break(TS_break *Break);

		static void BreakEntireString(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags, const void *Input, int InputSizeInBytes, TS_text_format InputFormat, TS_break *Breaks, int BreakCapacity, int *BreakCount, TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount);
		static void BreakEntireStringUtf32(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags, const int *Utf32, int Utf32Count, TS_break *Breaks, int BreakCapacity, int *BreakCount, TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount);
		static void BreakEntireStringUtf8(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags, const char *Utf8, int Utf8Length, TS_break *Breaks, int BreakCapacity, int *BreakCount, TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount);

		static void GuessTextProperties(void *Text, int TextSizeInBytes, TS_text_format Format, TS_direction *Direction, TS_script *Script);
		static void GuessTextPropertiesUtf32(const int *Utf32, int Utf32Count, TS_direction *Direction, TS_script *Script);
		static void GuessTextPropertiesUtf8(const char *Utf8, int Utf8Length, TS_direction *Direction, TS_script *Script);

	private:

		TS_break_state m_state;
	};

}}//qor::textsegment

#endif//QOR_PP_H_TEXT_SEGMENT_INTERFACE_SHAPE_BREAKING