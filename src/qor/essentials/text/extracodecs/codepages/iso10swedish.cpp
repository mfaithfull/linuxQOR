// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso10swedish.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso10swedish.h"
#include "tables/iso10swedish.h"

namespace
{
	const std::string aliases[] = {"iso-ir-10", "FI", "ISO646-FI", "ISO646-SE", "se", "csISO10Swedish"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso10swedishByteToCodePoint[b];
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
	ISO10SwedishCodePage::ISO10SwedishCodePage() : CodePage("SEN_850200_B", "SEN_850200_B", aliases, 6){ }

	ISO10SwedishCodePage::~ISO10SwedishCodePage() = default;

	bool ISO10SwedishCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO10SwedishCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso10swedishByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}