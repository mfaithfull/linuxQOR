// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/isolatinarabic.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "isolatinarabic.h"
#include "tables/isolatinarabic.h"

namespace
{
	const std::string aliases[] = {"iso-ir-89", "csISO88596", "latin6", "l6"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::isolatinarabicByteToCodePoint[b];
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
	ISOLatinArabicCodePage::ISOLatinArabicCodePage() : CodePage("ISO-8859-6", "ISO-8859-6", aliases, 4){ }

	ISOLatinArabicCodePage::~ISOLatinArabicCodePage() = default;

	bool ISOLatinArabicCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISOLatinArabicCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::isolatinarabicByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}
