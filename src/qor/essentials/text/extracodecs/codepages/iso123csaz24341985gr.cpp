// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/extracodecs/codepages/iso123csaz24341985gr.md

#include "src/configuration/configuration.h"
#include <stdint.h>
#include <map>
#include "iso123csaz24341985gr.h"
#include "tables/iso123csaz24341985gr.h"

namespace
{
	const std::string aliases[] = {"iso-ir-123", "csISO123CSAZ24341985gr"};

	const std::map<uint32_t, char8_t> codePointToChar = []{
		std::map<uint32_t, char8_t> map;
		for(uint32_t b = 0; b < 0x100; ++b)
		{
			uint32_t cp = qor::tables::iso123csaz24341985grByteToCodePoint[b];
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
	ISO123CSAZ24341985grCodePage::ISO123CSAZ24341985grCodePage() : CodePage("CSA_Z243.4-1985-gr", "CSA_Z243.4-1985-gr", aliases, 2){ }

	ISO123CSAZ24341985grCodePage::~ISO123CSAZ24341985grCodePage() = default;

	bool ISO123CSAZ24341985grCodePage::Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const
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

	CodePoint ISO123CSAZ24341985grCodePage::Decode(const char8_t*& chars, size_t& available) const
	{
		if(chars == nullptr || available == 0)
		{
			return CodePoint(0xFFFD);
		}

		const uint32_t cp = qor::tables::iso123csaz24341985grByteToCodePoint[static_cast<uint8_t>(*chars)];
		chars++;
		--available;
		return CodePoint(cp);
	}
}