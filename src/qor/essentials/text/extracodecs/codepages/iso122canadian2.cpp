// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso122canadian2.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso122canadian2.h"
#include "tables/iso122canadian2.h"

namespace
{
	const std::string aliases[] = {"iso-ir-122", "ISO646-CA2", "csa7-2", "csa72", "csISO122Canadian2"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso122canadian2ByteToCodePoint[b];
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
	ISO122Canadian2CodePage::ISO122Canadian2CodePage() : CodePage("CSA_Z243.4-1985-2", "CSA_Z243.4-1985-2", aliases, 5){ }

	ISO122Canadian2CodePage::~ISO122Canadian2CodePage() = default;

	bool ISO122Canadian2CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO122Canadian2CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso122canadian2ByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}