// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/isolatin15.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "isolatin15.h"
#include "tables/isolatin15.h"

namespace
{
	const std::string aliases[] = {"ISO_8859-15", "Latin-9", "csISO885915"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			map.emplace(qor::tables::isolatin15ByteToCodePoint[b], static_cast<char8_t>(b));
		}
		return map;
	}();
}

namespace qor
{
	ISOLatin15CodePage::ISOLatin15CodePage() : CodePage("ISO-8859-15", "ISO-8859-15", aliases, 3){ }

	ISOLatin15CodePage::~ISOLatin15CodePage() = default;

	bool ISOLatin15CodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISOLatin15CodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::isolatin15ByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}//qor