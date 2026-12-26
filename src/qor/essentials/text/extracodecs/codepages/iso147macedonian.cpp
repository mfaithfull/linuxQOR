// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso147macedonian.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso147macedonian.h"
#include "tables/iso147macedonian.h"

namespace
{
	const std::string aliases[] = {"macedonian", "iso-ir-147", "csISO147Macedonian"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso147macedonianByteToCodePoint[b];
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
	ISO147MacedonianCodePage::ISO147MacedonianCodePage() : CodePage("JUS_I.B1.003-mac", "JUS_I.B1.003-mac", aliases, 3){ }

	ISO147MacedonianCodePage::~ISO147MacedonianCodePage() = default;

	bool ISO147MacedonianCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO147MacedonianCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso147macedonianByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}