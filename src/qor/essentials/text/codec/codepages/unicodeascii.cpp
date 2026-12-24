// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/unicodeascii.md

#include "src/configuration/configuration.h"
#include "unicodeascii.h"

namespace
{
	std::string aliases[] = {"csUnicodeASCII"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;
	constexpr uint32_t SurrogateHighStart = 0xD800;
	constexpr uint32_t SurrogateLowEnd = 0xDFFF;
	constexpr uint32_t ProfileMax = 0x7F;
	constexpr uint32_t MaxLegalUnicode = 0x10FFFF;
}

namespace qor
{
	UnicodeASCIICodePage::UnicodeASCIICodePage() : CodePage("ISO-10646-UCS-Basic", "ISO-10646-UCS-Basic", aliases, 1){ }

	UnicodeASCIICodePage::~UnicodeASCIICodePage() = default;

	bool UnicodeASCIICodePage::Encode(const CodePoint & codePoint, char16_t*& space, size_t& available) const
	{
		if(space == nullptr || available < 1)
		{
			return false;
		}

		uint32_t cp = codePoint.Value();

		if(cp > MaxLegalUnicode || (cp >= SurrogateHighStart && cp <= SurrogateLowEnd))
		{
			*space++ = static_cast< char16_t >(ReplacementCodePoint);
			--available;
			return true;
		}

		if(cp > ProfileMax)
		{
			// Basic Latin (collection 1) is the whole repertoire: a valid
			// code point outside U+0000-U+007F cannot be represented (CP-5).
			return false;
		}

		*space++ = static_cast< char16_t >(cp);
		--available;
		return true;
	}

	CodePoint UnicodeASCIICodePage::Decode(const char16_t*& chars, size_t& available) const
	{
		uint32_t cp = ReplacementCodePoint;

		if(chars != nullptr && available > 0)
		{
			uint32_t c = static_cast< uint32_t >(*chars);

			if(c >= SurrogateHighStart && c <= SurrogateLowEnd)
			{
				// No pair composition: a surrogate unit is not a scalar value.
				chars += 1;
				--available;
				return CodePoint(cp);
			}

			// The profile is an Encode-side domain rule: any BMP unit decodes.
			cp = c;
			chars += 1;
			--available;
		}

		return CodePoint(cp);
	}

}//qor