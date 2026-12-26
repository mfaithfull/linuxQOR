// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso153gost1976874.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso153gost1976874.h"
#include "tables/iso153gost1976874.h"

namespace
{
	const std::string aliases[] = {"ST_SEV_358-88", "iso-ir-153", "csISO153GOST1976874"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso153gost1976874ByteToCodePoint[b];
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
	ISO153GOST1976874CodePage::ISO153GOST1976874CodePage() : CodePage("GOST_19768-74", "GOST_19768-74", aliases, 3){ }

	ISO153GOST1976874CodePage::~ISO153GOST1976874CodePage() = default;

	bool ISO153GOST1976874CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO153GOST1976874CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso153gost1976874ByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}