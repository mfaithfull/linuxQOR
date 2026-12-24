// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/ucs4.md

#include "src/configuration/configuration.h"
#include "ucs4.h"

namespace
{
	std::string aliases[] = {"csUCS4"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;
	constexpr uint32_t SurrogateHighStart = 0xD800;
	constexpr uint32_t SurrogateLowEnd = 0xDFFF;
	constexpr uint32_t MaxLegalUnicode = 0x10FFFF;
}

namespace qor
{
	UCS4CodePage::UCS4CodePage() : CodePage("ISO-10646-UCS-4", "ISO-10646-UCS-4", aliases, 1){ }

	UCS4CodePage::~UCS4CodePage() = default;

	bool UCS4CodePage::Encode(const CodePoint & codePoint, char32_t*& space, size_t& available) const
	{
		if(space == nullptr || available < 1)
		{
			return false;
		}

		uint32_t cp = codePoint.Value();

		if(cp > MaxLegalUnicode || (cp >= SurrogateHighStart && cp <= SurrogateLowEnd))
		{
			*space++ = static_cast< char32_t >(ReplacementCodePoint);
			--available;
			return true;
		}

		*space++ = static_cast< char32_t >(cp);
		--available;
		return true;
	}

	CodePoint UCS4CodePage::Decode(const char32_t*& chars, size_t& available) const
	{
		uint32_t cp = ReplacementCodePoint;

		if(chars != nullptr && available > 0)
		{
			uint32_t c = static_cast< uint32_t >(*chars);

			if(c > MaxLegalUnicode || (c >= SurrogateHighStart && c <= SurrogateLowEnd))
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