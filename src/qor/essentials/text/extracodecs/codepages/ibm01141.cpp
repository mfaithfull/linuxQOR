// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ibm01141.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "ibm01141.h"
#include "tables/ibm01141.h"

namespace
{
	const std::string aliases[] = {"CCSID01141", "CP01141", "ebcdic-de-273+euro", "csIBM01141"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::ibm01141ByteToCodePoint[b];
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
	IBM01141CodePage::IBM01141CodePage() : CodePage("IBM01141", "IBM01141", aliases, 4){ }

	IBM01141CodePage::~IBM01141CodePage() = default;

	bool IBM01141CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint IBM01141CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::ibm01141ByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}