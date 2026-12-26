// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso14jisc6220ro.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso14jisc6220ro.h"
#include "tables/iso14jisc6220ro.h"

namespace
{
	const std::string aliases[] = {"jp", "ISO646-JP", "csISO14JISC6220ro"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso14jisc6220roByteToCodePoint[b];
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
	ISO14JISC6220roCodePage::ISO14JISC6220roCodePage() : CodePage("JIS_C6220-1969-ro", "JIS_C6220-1969-ro", aliases, 3){ }

	ISO14JISC6220roCodePage::~ISO14JISC6220roCodePage() = default;

	bool ISO14JISC6220roCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO14JISC6220roCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso14jisc6220roByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}