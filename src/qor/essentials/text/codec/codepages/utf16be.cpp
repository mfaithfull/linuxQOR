// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/utf16be.md

#include "src/configuration/configuration.h"
#include "utf16be.h"

namespace
{
	std::string aliases[] = {"csUTF16BE"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;
	constexpr uint32_t SurrogateHighStart = 0xD800;
	constexpr uint32_t SurrogateHighEnd = 0xDBFF;
	constexpr uint32_t SurrogateLowStart = 0xDC00;
	constexpr uint32_t SurrogateLowEnd = 0xDFFF;
	constexpr uint32_t MaxBasicMultilingualPlane = 0xFFFF;
	constexpr uint32_t MaxLegalUnicode = 0x10FFFF;

	// RFC 2781 serialises UTF-16BE most significant octet first. The C type
	// stays a code unit, so the page byte-swaps every unit it writes or reads:
	// on a little-endian host the buffer's bytes are the RFC 2781 BE stream.
	char16_t ByteSwapUnit(uint32_t unit)
	{
		return static_cast< char16_t >(((unit >> 8) & 0xFF) | ((unit & 0xFF) << 8));
	}
}

namespace qor
{
	UTF16BECodePage::UTF16BECodePage() : CodePage("UTF-16BE", "UTF-16BE", aliases, 1){ }

	UTF16BECodePage::~UTF16BECodePage() = default;

	bool UTF16BECodePage::Encode(const CodePoint & codePoint, char16_t*& space, size_t& available) const
	{
		if(space == nullptr || available < 1)
		{
			return false;
		}

		uint32_t cp = codePoint.Value();

		if(cp > MaxLegalUnicode || (cp >= SurrogateHighStart && cp <= SurrogateLowEnd))
		{
			*space++ = ByteSwapUnit(ReplacementCodePoint);
			--available;
			return true;
		}

		if(cp > MaxBasicMultilingualPlane)
		{
			if(available < 2)
			{
				return false;
			}
			uint32_t twentybit = cp - 0x10000;
			*space++ = ByteSwapUnit(SurrogateHighStart + (twentybit >> 10));
			*space++ = ByteSwapUnit(SurrogateLowStart + (twentybit & 0x3FF));
			available -= 2;
			return true;
		}

		*space++ = ByteSwapUnit(cp);
		--available;
		return true;
	}

	CodePoint UTF16BECodePage::Decode(const char16_t*& chars, size_t& available) const
	{
		uint32_t cp = ReplacementCodePoint;

		if(chars != nullptr && available > 0)
		{
			uint32_t c = ByteSwapUnit(static_cast< uint32_t >(*chars));

			if(c >= SurrogateHighStart && c <= SurrogateHighEnd)
			{
				if(available >= 2)
				{
					uint32_t low = ByteSwapUnit(static_cast< uint32_t >(chars[1]));
					if(low >= SurrogateLowStart && low <= SurrogateLowEnd)
					{
						cp = 0x10000 + ((c - SurrogateHighStart) << 10) + (low - SurrogateLowStart);
						chars += 2;
						available -= 2;
						return CodePoint(cp);
					}
				}
				chars += 1;
				--available;
				return CodePoint(cp);
			}

			if(c >= SurrogateLowStart && c <= SurrogateLowEnd)
			{
				chars += 1;
				--available;
				return CodePoint(cp);
			}

			cp = c;
			chars += 1;
			--available;
		}

		return CodePoint(cp);
	}

}//qor