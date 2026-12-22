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

// doc: docs/src/qor/essentials/text/segment/text_properties.md

#include "src/configuration/configuration.h"

#include "definitions.h"
#include "api.h"

namespace qor{ namespace textsegment{

void TS_GuessTextProperties(void *Text, int TextSizeInBytes, TS_text_format Format, TS_direction *Direction_, TS_script *Script_)
{
	TS_script Script = QOR_PP_TS_SCRIPT_DONT_KNOW;
	TS_direction Direction = QOR_PP_TS_DIRECTION_DONT_KNOW;

	if(Text && (TextSizeInBytes > 0) && Format)
	{
		const char *At = (const char *)Text;
		const char *End = (const char *)Text + TextSizeInBytes;

		TS_break_state BreakState;
		TS_BreakBegin(&BreakState, QOR_PP_TS_DIRECTION_DONT_KNOW, QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL, 0);

		while(((Script == QOR_PP_TS_SCRIPT_DONT_KNOW) ||
					 (Direction == QOR_PP_TS_DIRECTION_DONT_KNOW)) &&
					(At < End))
		{
			uint32_t Codepoint = 0;
			uint32_t PositionIncrement = 1;

			switch(Format)
			{
			case QOR_PP_TS_TEXT_FORMAT_UTF32:
			{
				Codepoint = *(uint32_t *)At;
				PositionIncrement = 4;

			} break;

			case QOR_PP_TS_TEXT_FORMAT_UTF8:
			{
				TS_decode Decode = TS_DecodeUtf8(At, End - At);

				PositionIncrement = Decode.SourceCharactersConsumed;

				if(Decode.Valid)
				{
					Codepoint = Decode.Codepoint;
				}
			} break;
			}

			TS_BreakAddCodepoint(&BreakState, Codepoint, PositionIncrement, (At + PositionIncrement) == End);
			TS_break Break;
			while(TS_Break(&BreakState, &Break))
			{
				if((Script == QOR_PP_TS_SCRIPT_DONT_KNOW) && (Break.Flags & QOR_PP_TS_BREAK_FLAG_SCRIPT))
				{
					Script = Break.Script;
				}

				if((Direction == QOR_PP_TS_DIRECTION_DONT_KNOW) && (Break.Flags & QOR_PP_TS_BREAK_FLAG_DIRECTION))
				{
					Direction = Break.Direction;
				}
			}

			At += PositionIncrement;
		}
	}

	if(Script_)
	{
		*Script_ = Script;
	}

	if(Direction_)
	{
		*Direction_ = Direction;
	}
}

void TS_GuessTextPropertiesUtf32(const int *Utf32, int Utf32Count, TS_direction *Direction, TS_script *Script)
{
	TS_GuessTextProperties((void *)Utf32, sizeof(int) * Utf32Count, QOR_PP_TS_TEXT_FORMAT_UTF32, Direction, Script);
}

void TS_GuessTextPropertiesUtf8(const char *Utf8, int Utf8Length, TS_direction *Direction, TS_script *Script)
{
	TS_GuessTextProperties((void *)Utf8, Utf8Length, QOR_PP_TS_TEXT_FORMAT_UTF8, Direction, Script);
}

// Pure vocabulary check moved out of shaping's engine/script_shaper.cpp (qor_text_plan_3 Q-7).
TS_direction TS_ScriptDirection(TS_script Script)
{
	TS_direction Result = ((Script == QOR_PP_TS_SCRIPT_ARABIC) || (Script == QOR_PP_TS_SCRIPT_HEBREW)) ? QOR_PP_TS_DIRECTION_RTL : QOR_PP_TS_DIRECTION_LTR;
	return Result;
}

}}//qor::textsegment