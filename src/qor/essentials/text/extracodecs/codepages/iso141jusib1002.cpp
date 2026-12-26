// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso141jusib1002.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso141jusib1002.h"
#include "tables/iso141jusib1002.h"

namespace
{
	const std::string aliases[] = {"iso-ir-141", "ISO646-YU", "js", "yu", "csISO141JUSIB1002"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso141jusib1002ByteToCodePoint[b];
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
	ISO141JUSIB1002CodePage::ISO141JUSIB1002CodePage() : CodePage("JUS_I.B1.002", "JUS_I.B1.002", aliases, 5){ }

	ISO141JUSIB1002CodePage::~ISO141JUSIB1002CodePage() = default;

	bool ISO141JUSIB1002CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO141JUSIB1002CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso141jusib1002ByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}