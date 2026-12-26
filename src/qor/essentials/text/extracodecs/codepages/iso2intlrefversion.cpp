// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso2intlrefversion.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso2intlrefversion.h"
#include "tables/iso2intlrefversion.h"

namespace
{
	const std::string aliases[] = {"iso-ir-2", "irv", "csISO2IntlRefVersion"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso2intlrefversionByteToCodePoint[b];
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
	ISO2IntlRefVersionCodePage::ISO2IntlRefVersionCodePage() : CodePage("ISO_646.irv:1983", "ISO_646.irv:1983", aliases, 3){ }

	ISO2IntlRefVersionCodePage::~ISO2IntlRefVersionCodePage() = default;

	bool ISO2IntlRefVersionCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO2IntlRefVersionCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso2intlrefversionByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}