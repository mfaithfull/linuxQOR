// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codepage/codepages/utf16.md

#include "src/configuration/configuration.h"
#include "utf16.h"

namespace
{
	std::string aliases[] = {"csUTF16"};
	constexpr uint32_t ReplacementCodePoint = 0xFFFD;
	constexpr uint32_t SurrogateHighStart = 0xD800;
	constexpr uint32_t SurrogateHighEnd = 0xDBFF;
	constexpr uint32_t SurrogateLowStart = 0xDC00;
	constexpr uint32_t SurrogateLowEnd = 0xDFFF;
	constexpr uint32_t MaxBasicMultilingualPlane = 0xFFFF;
	constexpr uint32_t MaxLegalUnicode = 0x10FFFF;
}

namespace qor
{
	UTF16CodePage::UTF16CodePage() : CodePage("UTF-16", "UTF-16", aliases, 1){ }
	
	UTF16CodePage::~UTF16CodePage() = default;
	
	bool UTF16CodePage::Encode(const CodePoint & codePoint, char16_t*& space, size_t& available) const
	{
		if(space == nullptr || available < 1)
		{
			return false;
		}

		uint32_t cp = codePoint.Value();

		if(cp > MaxLegalUnicode || (cp >= SurrogateHighStart && cp <= SurrogateLowEnd))
		{
			*space++ = static_cast<char16_t>(ReplacementCodePoint);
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
			*space++ = static_cast<char16_t>(SurrogateHighStart + (twentybit >> 10));
			*space++ = static_cast<char16_t>(SurrogateLowStart + (twentybit & 0x3FF));
			available -= 2;
			return true;
		}

		*space++ = static_cast<char16_t>(cp);
		--available;
		return true;
	}

	CodePoint UTF16CodePage::Decode(const char16_t*& chars, size_t& available) const
	{
		uint32_t cp = ReplacementCodePoint;

		if(chars != nullptr && available > 0)
		{
			uint32_t c = static_cast<uint32_t>(*chars);

			if(c >= SurrogateHighStart && c <= SurrogateHighEnd)
			{
				if(available >= 2)
				{
					uint32_t low = static_cast<uint32_t>(chars[1]);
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
				return CodePoint(ReplacementCodePoint);
			}

			cp = c;
			chars += 1;
			--available;
		}

		return CodePoint(cp);
	}

	std::u16string ToUtf16(const std::u32string& text)
	{
		static const UTF16CodePage codePage;

		std::u16string utf16;
		utf16.reserve(text.size());

		for(char32_t ch : text)
		{
			CodePoint codePoint(static_cast<uint32_t>(ch));
			char16_t space[2];
			char16_t* out = space;
			size_t available(sizeof(space));

			if(codePage.Encode(codePoint, out, available))
			{
				const size_t consumed(sizeof(space) - available);
				utf16.append(space, consumed);
			}
		}

		return utf16;
	}

	std::u32string FromUtf16(const std::u16string& text)
	{
		static const UTF16CodePage codePage;

		std::u32string result;
		result.reserve(text.size());

		const char16_t* chars(reinterpret_cast<const char16_t*>(text.data()));
		const char16_t* end(chars + text.size());

		while(chars < end)
		{
			const char16_t* start(chars);
			size_t available(static_cast<size_t>(end - chars));

			CodePoint cp = codePage.Decode(chars, available);
			result.push_back(cp.UChar());

			if(chars <= start)
			{
				++chars;
			}
		}

		return result;
	}

}//qor