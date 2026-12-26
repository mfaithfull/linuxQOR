// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso50inis8.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso50inis8.h"
#include "tables/iso50inis8.h"

namespace
{
	const std::string aliases[] = {"iso-ir-50", "csISO50INIS8"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso50inis8ByteToCodePoint[b];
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
	ISO50INIS8CodePage::ISO50INIS8CodePage() : CodePage("INIS-8", "INIS-8", aliases, 2){ }

	ISO50INIS8CodePage::~ISO50INIS8CodePage() = default;

	bool ISO50INIS8CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO50INIS8CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso50inis8ByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}