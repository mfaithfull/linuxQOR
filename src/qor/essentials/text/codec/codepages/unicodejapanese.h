// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/unicodejapanese.md

#ifndef QOR_PP_H_TEXT_CODEC_UNICODEJAPANESE
#define QOR_PP_H_TEXT_CODEC_UNICODEJAPANESE

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) UnicodeJapaneseCodePage : public CodePage< char16_t, Mib::UnicodeJapanese >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) UnicodeJapaneseCodePage();
		UnicodeJapaneseCodePage& operator = (const UnicodeJapaneseCodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~UnicodeJapaneseCodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char16_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char16_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::UnicodeJapanese>
	{
		typedef UnicodeJapaneseCodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_UNICODEJAPANESE