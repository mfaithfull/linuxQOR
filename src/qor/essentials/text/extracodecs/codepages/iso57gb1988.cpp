// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso57gb1988.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso57gb1988.h"
#include "tables/iso57gb1988.h"

namespace
{
	const std::string aliases[] = {"iso-ir-57", "cn", "ISO646-CN", "csISO57GB1988"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso57gb1988ByteToCodePoint[b];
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
	ISO57GB1988CodePage::ISO57GB1988CodePage() : CodePage("GB_1988-80", "GB_1988-80", aliases, 4){ }

	ISO57GB1988CodePage::~ISO57GB1988CodePage() = default;

	bool ISO57GB1988CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO57GB1988CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso57gb1988ByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}