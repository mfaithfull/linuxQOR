// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso121canadian1.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso121canadian1.h"
#include "tables/iso121canadian1.h"

namespace
{
	const std::string aliases[] = {"iso-ir-121", "ISO646-CA", "csa7-1", "csa71", "ca", "csISO121Canadian1"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso121canadian1ByteToCodePoint[b];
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
	ISO121Canadian1CodePage::ISO121Canadian1CodePage() : CodePage("CSA_Z243.4-1985-1", "CSA_Z243.4-1985-1", aliases, 6){ }

	ISO121Canadian1CodePage::~ISO121Canadian1CodePage() = default;

	bool ISO121Canadian1CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO121Canadian1CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso121canadian1ByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}