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

// doc: docs/src/qor/essentials/text/shaping/codec/utf.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../codec/utf.h"

namespace qor{ namespace textshaping{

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

	TS_encode_utf8 TS_EncodeUtf8(int Codepoint)
	{
		TS_encode_utf8 Result = QOR_PP_TS__ZERO;

		if(Codepoint <= 0x7F)
		{
			Result.Encoded[0] = (char)Codepoint;
			Result.EncodedLength = 1;
		}
		else if(Codepoint <= 0x7FF)
		{
			Result.Encoded[1] = (char)((Codepoint & 0x3F) | 0x80);
			Result.Encoded[0] = (char)(((Codepoint >> 6) & 0x1F) | 0xC0);
			Result.EncodedLength = 2;
		}
		else if(Codepoint <= 0xFFFF)
		{
			Result.Encoded[2] = (char)((Codepoint & 0x3F) | 0x80);
			Result.Encoded[1] = (char)(((Codepoint >> 6) & 0x3F) | 0x80);
			Result.Encoded[0] = (char)(((Codepoint >> 12) & 0xF) | 0xE0);
			Result.EncodedLength = 3;
		}
		else if(Codepoint <= 0x10FFFF)
		{
			Result.Encoded[3] = (char)((Codepoint & 0x3F) | 0x80);
			Result.Encoded[2] = (char)(((Codepoint >> 6) & 0x3F) | 0x80);
			Result.Encoded[1] = (char)(((Codepoint >> 12) & 0x3F) | 0x80);
			Result.Encoded[0] = (char)(((Codepoint >> 18) & 0x7) | 0xF0);
			Result.EncodedLength = 4;
		}

		Result.Valid = Result.EncodedLength > 0;
		return Result;
	}

	TS_decode TS_DecodeUtf16(const uint16_t *Utf16, size_t Length, TS_decode_utf16_flags Flags)
	{
		TS_decode Result = QOR_PP_TS__ZERO;

		if(Length)
		{
			uint16_t High = TSReadU16Unaligned(Utf16);
			if(Flags & QOR_PP_TS_DECODE_UTF16_FLAG_BIG_ENDIAN)
			{
				High = TSByteSwap16(High);
			}

			if((High < 0xD800) || (High > 0xDBFF))
			{
				Result.Codepoint = High;
				Result.SourceCharactersConsumed = 1;
				Result.Valid = 1;
			}
			else
			{
				// Surrogate pair.
				if(Length > 1)
				{
					uint16_t Low = TSReadU16Unaligned(&Utf16[1]);
					if(Flags & QOR_PP_TS_DECODE_UTF16_FLAG_BIG_ENDIAN)
					{
						Low = TSByteSwap16(Low);
					}

					Result.Codepoint = (int)(0x10000 + ((size_t)High - 0xD800) * 0x400 + ((size_t)Low - 0xDC00));
					Result.SourceCharactersConsumed = 2;
					Result.Valid = 1;
				}
			}
		}

		return Result;
	}

}}//qor::textshaping
