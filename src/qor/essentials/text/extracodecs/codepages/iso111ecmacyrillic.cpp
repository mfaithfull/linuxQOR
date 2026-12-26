// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso111ecmacyrillic.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso111ecmacyrillic.h"
#include "tables/iso111ecmacyrillic.h"

namespace
{
	const std::string aliases[] = {"iso-ir-111", "KOI8-E", "csISO111ECMACyrillic"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso111ecmacyrillicByteToCodePoint[b];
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
	ISO111ECMACyrillicCodePage::ISO111ECMACyrillicCodePage() : CodePage("ECMA-cyrillic", "ECMA-cyrillic", aliases, 3){ }

	ISO111ECMACyrillicCodePage::~ISO111ECMACyrillicCodePage() = default;

	bool ISO111ECMACyrillicCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO111ECMACyrillicCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso111ecmacyrillicByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}