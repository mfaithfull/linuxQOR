// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/isolatincyrillic.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "isolatincyrillic.h"
#include "tables/isolatincyrillic.h"

namespace
{
	const std::string aliases[] = {"iso-ir-14", "csISO88595", "latin5", "l5"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::isolatincyrillicByteToCodePoint[b];
			if(cp != 0)
			{
				map.emplace(cp, static_cast<char8_t>(b));
			}
		}
		return map;
	}();
}

namespace qor
{
	ISOLatinCyrillicCodePage::ISOLatinCyrillicCodePage() : CodePage("ISO-8859-5", "ISO-8859-5", aliases, 4){ }

	ISOLatinCyrillicCodePage::~ISOLatinCyrillicCodePage() = default;

	bool ISOLatinCyrillicCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
	{
		if(space == nullptr || available == 0)
		{
			return false;
		}

		auto it = codePointToChar.find(codePoint.Value());
		if(it == codePointToChar.end())
		{
			return false;
		}

		*space++ = it->second;
		--available;
		return true;
	}

	CodePoint ISOLatinCyrillicCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::isolatincyrillicByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}
