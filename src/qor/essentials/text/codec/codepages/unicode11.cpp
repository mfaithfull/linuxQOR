// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/unicode11.md

#include "src/configuration/configuration.h"
#include "unicode11.h"

namespace
{
	std::string aliases[] = {"csUnicode11"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;
	constexpr uint32_t SurrogateHighStart = 0xD800;
	constexpr uint32_t SurrogateLowEnd = 0xDFFF;
	constexpr uint32_t MaxBasicMultilingualPlane = 0xFFFF;
	constexpr uint32_t MaxLegalUnicode = 0x10FFFF;
}

namespace qor
{
	Unicode11CodePage::Unicode11CodePage() : CodePage("UNICODE-1-1", "UNICODE-1-1", aliases, 1){ }

	Unicode11CodePage::~Unicode11CodePage() = default;

	bool Unicode11CodePage::Encode(const CodePoint & codePoint, char16_t*& space, size_t& available) const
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
			// RFC 1641 codes Unicode 1.1 as UCS-2, a 16-bit BMP form: a valid
			// astral scalar value cannot be represented (CP-5).
			return false;
		}

		*space++ = static_cast< char16_t >(cp);
		--available;
		return true;
	}

	CodePoint Unicode11CodePage::Decode(const char16_t*& chars, size_t& available) const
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