// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/adobesymbolencoding.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "adobesymbolencoding.h"
#include "tables/adobesymbolencoding.h"

namespace
{
	const std::string aliases[] = {"csHPPSMath"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		const auto& codePoints = qor::tables::adobesymbolencodingEncodeCodePoint;
		const auto& bytes = qor::tables::adobesymbolencodingEncodeByte;
		for(size_t i = 0; i < codePoints.size(); ++i)
		{
			map.emplace(codePoints[i], static_cast<char8_t>(bytes[i]));
		}
		return map;
	}();
}

namespace qor
{
	AdobeSymbolEncodingCodePage::AdobeSymbolEncodingCodePage() : CodePage("Adobe-Symbol-Encoding", "Adobe-Symbol-Encoding", aliases, 1){ }

	AdobeSymbolEncodingCodePage::~AdobeSymbolEncodingCodePage() = default;

	bool AdobeSymbolEncodingCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint AdobeSymbolEncodingCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::adobesymbolencodingByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}