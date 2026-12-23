// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/isolatingreek.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "isolatingreek.h"
#include "tables/isolatingreek.h"

namespace
{
	const std::string aliases[] = {"iso-ir-126", "csISO88597", "latin7", "l7", "elot"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::isolatingreekByteToCodePoint[b];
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
	ISOLatinGreekCodePage::ISOLatinGreekCodePage() : CodePage("ISO-8859-7", "ISO-8859-7", aliases, 5){ }

	ISOLatinGreekCodePage::~ISOLatinGreekCodePage() = default;

	bool ISOLatinGreekCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISOLatinGreekCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::isolatingreekByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}
