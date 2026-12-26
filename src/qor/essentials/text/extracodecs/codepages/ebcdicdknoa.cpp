// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/ebcdicdknoa.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "ebcdicdknoa.h"
#include "tables/ebcdicdknoa.h"

namespace
{
	const std::string aliases[] = {"csEBCDICDKNOA"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::ebcdicdknoaByteToCodePoint[b];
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
	EBCDICDKNOACodePage::EBCDICDKNOACodePage() : CodePage("EBCDIC-DK-NO-A", "EBCDIC-DK-NO-A", aliases, 1){ }

	EBCDICDKNOACodePage::~EBCDICDKNOACodePage() = default;

	bool EBCDICDKNOACodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint EBCDICDKNOACodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::ebcdicdknoaByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}