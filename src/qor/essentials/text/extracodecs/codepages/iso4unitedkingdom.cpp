// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso4unitedkingdom.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso4unitedkingdom.h"
#include "tables/iso4unitedkingdom.h"

namespace
{
	const std::string aliases[] = {"iso-ir-4", "ISO646-GB", "gb", "uk", "csISO4UnitedKingdom"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso4unitedkingdomByteToCodePoint[b];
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
	ISO4UnitedKingdomCodePage::ISO4UnitedKingdomCodePage() : CodePage("BS_4730", "BS_4730", aliases, 5){ }

	ISO4UnitedKingdomCodePage::~ISO4UnitedKingdomCodePage() = default;

	bool ISO4UnitedKingdomCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO4UnitedKingdomCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso4unitedkingdomByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}