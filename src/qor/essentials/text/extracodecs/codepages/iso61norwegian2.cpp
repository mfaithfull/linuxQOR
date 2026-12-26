// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso61norwegian2.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso61norwegian2.h"
#include "tables/iso61norwegian2.h"

namespace
{
	const std::string aliases[] = {"ISO646-NO2", "iso-ir-61", "no2", "csISO61Norwegian2"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso61norwegian2ByteToCodePoint[b];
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
	ISO61Norwegian2CodePage::ISO61Norwegian2CodePage() : CodePage("NS_4551-2", "NS_4551-2", aliases, 4){ }

	ISO61Norwegian2CodePage::~ISO61Norwegian2CodePage() = default;

	bool ISO61Norwegian2CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO61Norwegian2CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso61norwegian2ByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}