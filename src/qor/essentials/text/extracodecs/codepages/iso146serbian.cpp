// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso146serbian.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso146serbian.h"
#include "tables/iso146serbian.h"

namespace
{
	const std::string aliases[] = {"iso-ir-146", "serbian", "csISO146Serbian"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso146serbianByteToCodePoint[b];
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
	ISO146SerbianCodePage::ISO146SerbianCodePage() : CodePage("JUS_I.B1.003-serb", "JUS_I.B1.003-serb", aliases, 3){ }

	ISO146SerbianCodePage::~ISO146SerbianCodePage() = default;

	bool ISO146SerbianCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO146SerbianCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso146serbianByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}