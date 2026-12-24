// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/cesu8.md

#include "src/configuration/configuration.h"
#include "cesu8.h"

namespace
{
	std::string aliases[] = {"csCESU8", "csCESU-8"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;
	constexpr uint32_t SurrogateHighStart = 0xD800;
	constexpr uint32_t SurrogateHighEnd = 0xDBFF;
	constexpr uint32_t SurrogateLowStart = 0xDC00;
	constexpr uint32_t SurrogateLowEnd = 0xDFFF;
	constexpr uint32_t MaxBasicLatin = 0x007F;
	constexpr uint32_t MaxTwoByteCodePoint = 0x07FF;
	constexpr uint32_t MaxBasicMultilingualPlane = 0xFFFF;
	constexpr uint32_t MaxLegalUnicode = 0x10FFFF;

	bool IsContinuation(char8_t byte)
	{
		const uint8_t value = static_cast< uint8_t >(byte);
		return value >= 0x80 && value <= 0xBF;
	}

	// CESU-8 encodes each 16-bit quantity (BMP value or surrogate half) as a
	// standard 3-byte UTF-8 sequence; there are no 4-byte sequences.
	void WriteThreeByteUtf8(char8_t*& space, uint32_t value)
	{
		*space++ = static_cast< char8_t >((value >> 12) | 0xE0);
		*space++ = static_cast< char8_t >(((value >> 6) & 0x3F) | 0x80);
		*space++ = static_cast< char8_t >((value & 0x3F) | 0x80);
	}
}

namespace qor
{
	CESU8CodePage::CESU8CodePage() : CodePage("CESU-8", "CESU-8", aliases, 2){ }

	CESU8CodePage::~CESU8CodePage() = default;

	bool CESU8CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		uint32_t cp = codePoint.Value();

		if(space == nullptr || available < 1)
		{
			return false;
		}

		if(cp > MaxLegalUnicode || (cp >= SurrogateHighStart && cp <= SurrogateLowEnd))
		{
			if(available < 3)
			{
				return false;
			}
			*space++ = static_cast< char8_t >(0xEF);
			*space++ = static_cast< char8_t >(0xBF);
			*space++ = static_cast< char8_t >(0xBD);
			available -= 3;
			return true;
		}

		if(cp > MaxBasicMultilingualPlane)
		{
			// Astral: split into surrogate halves, each a 3-byte sequence.
			if(available < 6)
			{
				return false;
			}
			const uint32_t twentybit = cp - 0x10000;
			const uint32_t high = SurrogateHighStart + (twentybit >> 10);
			const uint32_t low = SurrogateLowStart + (twentybit & 0x3FF);
			WriteThreeByteUtf8(space, high);
			WriteThreeByteUtf8(space, low);
			available -= 6;
			return true;
		}

		if(cp <= MaxBasicLatin)
		{
			*space++ = static_cast< char8_t >(cp);
			--available;
			return true;
		}

		if(cp <= MaxTwoByteCodePoint)
		{
			if(available < 2)
			{
				return false;
			}
			*space++ = static_cast< char8_t >((cp >> 6) | 0xC0);
			*space++ = static_cast< char8_t >((cp & 0x3F) | 0x80);
			available -= 2;
			return true;
		}

		if(available < 3)
		{
			return false;
		}
		WriteThreeByteUtf8(space, cp);
		available -= 3;
		return true;
	}

	CodePoint CESU8CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		uint32_t cp = ReplacementCodePoint;

		if(chars != nullptr && available > 0)
		{
			const uint8_t lead = static_cast< uint8_t >(*chars);

			if(lead <= MaxBasicLatin)
			{
				cp = lead;
				chars += 1;
				--available;
				return CodePoint(cp);
			}

			if(lead >= 0xC0 && lead <= 0xDF)
			{
				if(available < 2 || !IsContinuation(chars[1]))
				{
					chars += 1;
					--available;
					return CodePoint(ReplacementCodePoint);
				}
				const uint32_t value = ((lead & 0x1F) << 6) | (static_cast< uint8_t >(chars[1]) & 0x3F);
				if(value < 0x80)
				{
					// Overlong two-byte sequence.
					chars += 1;
					--available;
					return CodePoint(ReplacementCodePoint);
				}
				chars += 2;
				available -= 2;
				return CodePoint(value);
			}

			if(lead >= 0xE0 && lead <= 0xEF)
			{
				if(available < 3 || !IsContinuation(chars[1]) || !IsContinuation(chars[2]))
				{
					chars += 1;
					--available;
					return CodePoint(ReplacementCodePoint);
				}
				const uint32_t value = ((lead & 0x0F) << 12) | ((static_cast< uint8_t >(chars[1]) & 0x3F) << 6) | (static_cast< uint8_t >(chars[2]) & 0x3F);
				if(value < 0x800)
				{
					// Overlong three-byte sequence.
					chars += 1;
					--available;
					return CodePoint(ReplacementCodePoint);
				}

				if(value >= SurrogateHighStart && value <= SurrogateHighEnd)
				{
					// High half: compose with a following low-half sequence.
					if(available >= 6 && static_cast< uint8_t >(chars[3]) == 0xED &&
					   IsContinuation(chars[4]) && IsContinuation(chars[5]))
					{
						const uint32_t low = ((static_cast< uint8_t >(chars[3]) & 0x0F) << 12) |
							((static_cast< uint8_t >(chars[4]) & 0x3F) << 6) |
							(static_cast< uint8_t >(chars[5]) & 0x3F);
						if(low >= SurrogateLowStart && low <= SurrogateLowEnd)
						{
							cp = 0x10000 + ((value - SurrogateHighStart) << 10) + (low - SurrogateLowStart);
							chars += 6;
							available -= 6;
							return CodePoint(cp);
						}
					}
					// Lone high half.
					chars += 3;
					available -= 3;
					return CodePoint(ReplacementCodePoint);
				}

				if(value >= SurrogateLowStart && value <= SurrogateLowEnd)
				{
					// Lone low half.
					chars += 3;
					available -= 3;
					return CodePoint(ReplacementCodePoint);
				}

				cp = value;
				chars += 3;
				available -= 3;
				return CodePoint(cp);
			}

			// 0x80-0xBF stray continuation, or 0xF0-0xFF: CESU-8 has no
			// 4-byte sequences, so these lead bytes are invalid.
			chars += 1;
			--available;
			return CodePoint(ReplacementCodePoint);
		}

		return CodePoint(cp);
	}

}//qor