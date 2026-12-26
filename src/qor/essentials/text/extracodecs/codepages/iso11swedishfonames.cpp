// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso11swedishfonames.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso11swedishfonames.h"
#include "tables/iso11swedishfonames.h"

namespace
{
	const std::string aliases[] = {"iso-ir-11", "ISO646-SE2", "se2", "csISO11SwedishForNames"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso11swedishfonamesByteToCodePoint[b];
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
	ISO11SwedishForNamesCodePage::ISO11SwedishForNamesCodePage() : CodePage("SEN_850200_C", "SEN_850200_C", aliases, 4){ }

	ISO11SwedishForNamesCodePage::~ISO11SwedishForNamesCodePage() = default;

	bool ISO11SwedishForNamesCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO11SwedishForNamesCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso11swedishfonamesByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}
