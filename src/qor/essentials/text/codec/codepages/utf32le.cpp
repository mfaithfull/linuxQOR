// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/utf32le.md

#include "src/configuration/configuration.h"
#include "utf32le.h"

namespace
{
	std::string aliases[] = {"csUTF32LE"};
}//

namespace qor
{
	UTF32LECodePage::UTF32LECodePage() : CodePage("UTF-32LE", "UTF-32LE", aliases, 1){ }

	UTF32LECodePage::~UTF32LECodePage() = default;

	bool UTF32LECodePage::Encode(const CodePoint & codePoint, char32_t*& space, size_t& available) const
	{
		if(available == 0 || space == nullptr)
		{
			return false;
		}
		char32_t cp = codePoint.UChar();
		// Validate Unicode scalar value: 0x0-0x10FFFF excluding surrogates 0xD800-0xDFFF
		if(cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF))
		{
			cp = 0xFFFD; // replacement character
		}
		*space++ = cp;
		--available;
		return true;
	}

	CodePoint UTF32LECodePage::Decode(const char32_t*& chars, size_t& available) const
	{
		uint32_t cp = 0xFFFD;
		if(chars != nullptr && available > 0)
		{
			cp = static_cast< uint32_t >(*chars++);
			if(cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF))
			{
				cp = 0xFFFD; // replacement character
			}
			--available;
		}
		return CodePoint(cp);
	}

}//qor