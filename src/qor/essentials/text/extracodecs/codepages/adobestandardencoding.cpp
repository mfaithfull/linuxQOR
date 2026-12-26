// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/adobestandardencoding.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "adobestandardencoding.h"
#include "tables/adobestandardencoding.h"

namespace
{
	const std::string aliases[] = {"csAdobeStandardEncoding"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		const auto& codePoints = qor::tables::adobestandardencodingEncodeCodePoint;
		const auto& bytes = qor::tables::adobestandardencodingEncodeByte;
		for(size_t i = 0; i < codePoints.size(); ++i)
		{
			map.emplace(codePoints[i], static_cast<char8_t>(bytes[i]));
		}
		return map;
	}();
}

namespace qor
{
	AdobeStandardEncodingCodePage::AdobeStandardEncodingCodePage() : CodePage("Adobe-Standard-Encoding", "Adobe-Standard-Encoding", aliases, 1){ }

	AdobeStandardEncodingCodePage::~AdobeStandardEncodingCodePage() = default;

	bool AdobeStandardEncodingCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint AdobeStandardEncodingCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::adobestandardencodingByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}