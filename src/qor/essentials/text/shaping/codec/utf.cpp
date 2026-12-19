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
#include "../ucd/tables.h"
#include "../segment/classification.h"
#include "../codec/utf.h"
#include "src/qor/essentials/text/shaping/core/types.h"

namespace qor{ namespace textshaping{

    kbts_decode kbts_DecodeUtf8(const char *Utf8, kbts_un Length)
    {
        kbts_decode Result = KBTS__ZERO;
        const char *Utf8Start = Utf8;

        if(Length)
        {
            kbts_u8 First = (kbts_u8)*Utf8++;
            kbts_un FollowupCharacterCount = 0;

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
                KBTS__FOR(FollowupCharacterIndex, 0, FollowupCharacterCount)
                {
                    kbts_u8 C = (kbts_u8)*Utf8++;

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

        Result.SourceCharactersConsumed = (kbts_u32)(Utf8 - Utf8Start);

        return Result;
    }

    kbts_encode_utf8 kbts_EncodeUtf8(int Codepoint)
    {
        kbts_encode_utf8 Result = KBTS__ZERO;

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

    kbts_decode kbts_DecodeUtf16(const kbts_u16 *Utf16, kbts_un Length, kbts_decode_utf16_flags Flags)
    {
        kbts_decode Result = KBTS__ZERO;

        if(Length)
        {
            kbts_u16 High = kbts__ReadU16Unaligned(Utf16);
            if(Flags & KBTS_DECODE_UTF16_FLAG_BIG_ENDIAN)
            {
                High = kbts__ByteSwap16(High);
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
                    kbts_u16 Low = kbts__ReadU16Unaligned(&Utf16[1]);
                    if(Flags & KBTS_DECODE_UTF16_FLAG_BIG_ENDIAN)
                    {
                        Low = kbts__ByteSwap16(Low);
                    }

                    Result.Codepoint = (int)(0x10000 + ((kbts_un)High - 0xD800) * 0x400 + ((kbts_un)Low - 0xDC00));
                    Result.SourceCharactersConsumed = 2;
                    Result.Valid = 1;
                }
            }
        }

        return Result;
    }

}}//qor::textshaping
