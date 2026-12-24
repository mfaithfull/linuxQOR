// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/unicodejapanese.md

#include "src/configuration/configuration.h"
#include "unicodejapanese.h"

namespace
{
	std::string aliases[] = {"csUnicodeJapanese"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;
	constexpr uint32_t SurrogateHighStart = 0xD800;
	constexpr uint32_t SurrogateLowEnd = 0xDFFF;
	constexpr uint32_t MaxBasicMultilingualPlane = 0xFFFF;
	constexpr uint32_t MaxLegalUnicode = 0x10FFFF;
}

namespace qor
{
	UnicodeJapaneseCodePage::UnicodeJapaneseCodePage() : CodePage("ISO-10646-J-1", "ISO-10646-J-1", aliases, 1){ }

	UnicodeJapaneseCodePage::~UnicodeJapaneseCodePage() = default;

	bool UnicodeJapaneseCodePage::Encode(const CodePoint & codePoint, char16_t*& space, size_t& available) const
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

		if(cp > MaxBasicMultilingualPlane)
		{
			// The J-1 transform carries only the BMP: a valid astral scalar
			// value cannot be represented in 16 bits (CP-5).
			return false;
		}

		// RFC 1815 profiles J-1 to a non-contiguous repertoire; enforcing
		// membership would need a JIS X 0208 table, so the full BMP transform
		// is implemented and the profile documented (contract doc, §9 open item).
		*space++ = static_cast< char16_t >(cp);
		--available;
		return true;
	}

	CodePoint UnicodeJapaneseCodePage::Decode(const char16_t*& chars, size_t& available) const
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

			cp = c;
			chars += 1;
			--available;
		}

		return CodePoint(cp);
	}

}//qor