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

// doc: docs/src/qor/essentials/text/segment/break_entry.md

#include "src/configuration/configuration.h"

#include <cstring>

#include "definitions.h"
#include "api.h"
#define QOR_PP_TS__ZERO {}
#define QOR_PP_TS__MAX(A, B) (((A) < (B)) ? (B) : (A))
#define QOR_PP_TS__FOR(I, Start, End) for(size_t I = (Start); I < (End); ++I)
#include "break_engine.h"

namespace qor{ namespace textsegment{

	void TS_BreakBegin(TS_break_state *State, TS_direction ParagraphDirection, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags)
	{
		if(State)
		{
			// @Speed: Clearing all the brackets isn't great.
			std::memset(State, 0, sizeof(*State));
			State->UserParagraphDirection = (uint8_t)ParagraphDirection;
			State->ParagraphDirection = (uint8_t)ParagraphDirection;
			State->JapaneseLineBreakStyle = JapaneseLineBreakStyle;
			State->ConfigFlags = ConfigFlags;

			// Force a direction break at the start of the text.
			State->LastDirection = QOR_PP_TS_DIRECTION_COUNT;

			// Sentence segmentation: SB class 0 is ATerm, so the memset above would make the
			// first codepoint's predecessor read as ATerm. Seed the SB5-collapsed classes with
			// the SOT sentinel (only consumed when the SENTENCE_SEGMENTATION config flag is set).
			State->LastSentenceBreakClass = QOR_PP_TS_SENTENCE_BREAK_CLASS_SOT;
			State->LastSentenceBreakClass2 = QOR_PP_TS_SENTENCE_BREAK_CLASS_SOT;

			// These should be out-of-bounds while the buffers haven't filled up.
			State->PositionOffset2 = -100;
			State->PositionOffset3 = -100;
			State->WordBreak2PositionOffset = -100;
			State->LineBreak2PositionOffset = -100;
			State->LineBreak3PositionOffset = -100;
			State->Bidirectional1PositionOffset = -100;

			TSBreakStateStartParagraph(State);

			if(ParagraphDirection)
			{
				TSDoBreak(State, 0, QOR_PP_TS_BREAK_FLAG_PARAGRAPH_DIRECTION, 0, ParagraphDirection, 0);
			}
		}
	}

	void TS_BreakEntireString(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags,
															const void *Input, int InputSizeInBytes, TS_text_format InputFormat,
															TS_break *Breaks, int IBreakCapacity, int *BreakCount,
															TS_break_flags *BreakFlags, int IBreakFlagCapacity, int *BreakFlagCount)
	{
		TS_break_state BreakState = QOR_PP_TS__ZERO;
		TS_BreakBegin(&BreakState, Direction, JapaneseLineBreakStyle, ConfigFlags);

		char *InputElement = (char *)Input;
		char *End = (char *)Input + InputSizeInBytes;
		size_t BreaksWritten = 0;
		size_t BreakCapacityNeeded = 0;
		size_t MaxBreakPosition = 0;
		size_t BreakCapacity = (size_t)IBreakCapacity;
		size_t BreakFlagCapacity = (size_t)IBreakFlagCapacity;

		if(BreakFlags && BreakFlagCapacity)
		{
			std::memset(BreakFlags, 0, sizeof(TS_break_flags) * BreakFlagCapacity);
		}

		while(InputElement < End)
		{
			uint32_t Codepoint = 0;
			size_t InputElementSize = 1;
			size_t SourceCharacterCount = 1;

			switch(InputFormat)
			{
			case QOR_PP_TS_TEXT_FORMAT_UTF32:
			{
				Codepoint = *(uint32_t *)InputElement;

				InputElementSize = sizeof(uint32_t);
			} break;

			case QOR_PP_TS_TEXT_FORMAT_UTF8:
			{
				TS_decode Decode = TS_DecodeUtf8(InputElement, End - InputElement);

				if(Decode.Valid)
				{
					Codepoint = Decode.Codepoint;

					InputElementSize = Decode.SourceCharactersConsumed;
					SourceCharacterCount = Decode.SourceCharactersConsumed;
				}
			} break;
			}

			InputElement += InputElementSize;

			TS_BreakAddCodepoint(&BreakState, Codepoint, (uint32_t)SourceCharacterCount, InputElement >= End);
			TS_break Break;
			while(TS_Break(&BreakState, &Break))
			{
				int Found = 0;

				// @Speed: Binary search!
				for(size_t ExistingBreakIndex = BreaksWritten - 1;
						ExistingBreakIndex < BreaksWritten;
						--ExistingBreakIndex)
				{
					TS_break *Existing = &Breaks[ExistingBreakIndex];

					if(Existing->Position == Break.Position)
					{
						Existing->Flags |= Break.Flags;

						if(Break.Flags & QOR_PP_TS_BREAK_FLAG_SCRIPT)
						{
							Existing->Script = Break.Script;
						}

						if(Break.Flags & QOR_PP_TS_BREAK_FLAG_DIRECTION)
						{
							Existing->Direction = Break.Direction;
						}

						Found = 1;

						break;
					}
				}

				if(!Found)
				{
					if(Breaks &&
						(BreaksWritten < BreakCapacity))
					{
						Breaks[BreaksWritten++] = Break;
					}

					BreakCapacityNeeded += 1;
				}

				if(BreakFlags && ((uint32_t)Break.Position < BreakFlagCapacity))
				{
					BreakFlags[Break.Position] |= Break.Flags;
				}

				MaxBreakPosition = QOR_PP_TS__MAX(MaxBreakPosition, (uint32_t)Break.Position);
			}
		}

		if(BreakCount)
		{
			*BreakCount = (int)BreakCapacityNeeded;
		}
		if(BreakFlagCount)
		{
			*BreakFlagCount = (int)(MaxBreakPosition + 1);
		}
	}

	void TS_BreakEntireStringUtf32(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags,
																	const int *Utf32, int Utf32Count,
																	TS_break *Breaks, int BreakCapacity, int *BreakCount,
																	TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount)
	{
		TS_BreakEntireString(Direction, JapaneseLineBreakStyle, ConfigFlags, Utf32, sizeof(int) * Utf32Count, QOR_PP_TS_TEXT_FORMAT_UTF32, Breaks, BreakCapacity, BreakCount, BreakFlags, BreakFlagCapacity, BreakFlagCount);
	}
	void TS_BreakEntireStringUtf8(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags,
																	const char *Utf8, int Utf8Length,
																	TS_break *Breaks, int BreakCapacity, int *BreakCount,
																	TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount)
	{
		TS_BreakEntireString(Direction, JapaneseLineBreakStyle, ConfigFlags, Utf8, Utf8Length, QOR_PP_TS_TEXT_FORMAT_UTF8, Breaks, BreakCapacity, BreakCount, BreakFlags, BreakFlagCapacity, BreakFlagCount);
	}

	TS_decode TS_DecodeUtf8(const char *Utf8, size_t Length)
	{
		TS_decode Result = QOR_PP_TS__ZERO;
		const char *Utf8Start = Utf8;

		if(Length)
		{
			uint8_t First = (uint8_t)*Utf8++;
			size_t FollowupCharacterCount = 0;

			switch((First & 0xF0) >> 4)
			{
			case 0:
			case 1:
			case 2:
			case 3:
			case 4:
			case 5:
			case 6:
			case 7:
			{
				Result.Codepoint = First & 0x7F;
				Result.Valid = 1;
			}
			break;

			case 0xC:
			case 0xD:
			{
				FollowupCharacterCount = 1;
				Result.Codepoint = First & 0x1F;
				Result.Valid = 1;
			}
			break;

			case 0xE:
			{
				FollowupCharacterCount = 2;
				Result.Codepoint = First & 0xF;
				Result.Valid = 1;
			}
			break;

			case 0xF:
			{
				FollowupCharacterCount = 3;
				Result.Codepoint = First & 7;
				Result.Valid = 1;
			}
			break;
			}

			if(Length > FollowupCharacterCount)
			{
				QOR_PP_TS__FOR(FollowupCharacterIndex, 0, FollowupCharacterCount)
				{
					uint8_t C = (uint8_t)*Utf8++;

					if((C & 0xC0) == 0x80)
					{
					Result.Codepoint = (Result.Codepoint << 6) | (C & 0x3F);
					}
					else
					{
					Result.Valid = 0;

					break;
					}
				}
			}
			else
			{
				Result.Valid = 0;
			}
		}

		Result.SourceCharactersConsumed = (uint32_t)(Utf8 - Utf8Start);

		return Result;
	}

}}//qor::textsegment