// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso151cuba.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso151cuba.h"
#include "tables/iso151cuba.h"

namespace
{
	const std::string aliases[] = {"cuba", "iso-ir-151", "ISO646-CU", "csISO151Cuba"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso151cubaByteToCodePoint[b];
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
	ISO151CubaCodePage::ISO151CubaCodePage() : CodePage("NC_NC00-10:81", "NC_NC00-10:81", aliases, 4){ }

	ISO151CubaCodePage::~ISO151CubaCodePage() = default;

	bool ISO151CubaCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO151CubaCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso151cubaByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}