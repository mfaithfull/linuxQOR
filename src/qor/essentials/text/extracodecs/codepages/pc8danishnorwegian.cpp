// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/pc8danishnorwegian.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "pc8danishnorwegian.h"
#include "tables/ibm865.h"

namespace
{
	const std::string aliases[] = {"csPC8DanishNorwegian"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::ibm865ByteToCodePoint[b];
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
	PC8DanishNorwegianCodePage::PC8DanishNorwegianCodePage() : CodePage("PC8-Danish-Norwegian", "PC8-Danish-Norwegian", aliases, 1){ }

	PC8DanishNorwegianCodePage::~PC8DanishNorwegianCodePage() = default;

	bool PC8DanishNorwegianCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint PC8DanishNorwegianCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::ibm865ByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}