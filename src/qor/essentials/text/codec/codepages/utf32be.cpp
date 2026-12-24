// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/utf32be.md

#include "src/configuration/configuration.h"
#include "utf32be.h"

namespace
{
	std::string aliases[] = {"csUTF32BE"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;
	constexpr uint32_t SurrogateHighStart = 0xD800;
	constexpr uint32_t SurrogateLowEnd = 0xDFFF;
	constexpr uint32_t MaxLegalUnicode = 0x10FFFF;

	// TR #19 serialises UTF-32BE most significant octet first. The C type
	// stays a code unit, so the page byte-swaps every unit it writes or reads:
	// on a little-endian host the buffer's bytes are the TR #19 BE stream.
	char32_t ByteSwapUnit(uint32_t unit)
	{
		return static_cast< char32_t >(((unit & 0xFF) << 24) | ((unit & 0xFF00) << 8) | ((unit >> 8) & 0xFF00) | ((unit >> 24) & 0xFF));
	}
}

namespace qor
{
	UTF32BECodePage::UTF32BECodePage() : CodePage("UTF-32BE", "UTF-32BE", aliases, 1){ }

	UTF32BECodePage::~UTF32BECodePage() = default;

	bool UTF32BECodePage::Encode(const CodePoint & codePoint, char32_t*& space, size_t& available) const
	{
		if(available == 0 || space == nullptr)
		{
			return false;
		}

		uint32_t cp = codePoint.Value();
		// Validate Unicode scalar value: 0x0-0x10FFFF excluding surrogates 0xD800-0xDFFF
		if(cp > MaxLegalUnicode || (cp >= SurrogateHighStart && cp <= SurrogateLowEnd))
		{
			cp = ReplacementCodePoint; // replacement character
		}
		*space++ = ByteSwapUnit(cp);
		--available;
		return true;
	}

	CodePoint UTF32BECodePage::Decode(const char32_t*& chars, size_t& available) const
	{
		uint32_t cp = ReplacementCodePoint;
		if(chars != nullptr && available > 0)
		{
			cp = ByteSwapUnit(static_cast< uint32_t >(*chars++));
			if(cp > MaxLegalUnicode || (cp >= SurrogateHighStart && cp <= SurrogateLowEnd))
			{
				cp = ReplacementCodePoint; // replacement character
			}
			--available;
		}
		return CodePoint(cp);
	}

}//qor