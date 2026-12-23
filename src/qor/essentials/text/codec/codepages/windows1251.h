// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/windows1251.md

#ifndef QOR_PP_H_TEXT_CODEC_WINDOWS1251
#define QOR_PP_H_TEXT_CODEC_WINDOWS1251

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) Windows1251CodePage : public CodePage< char8_t, Mib::Windows1251 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) Windows1251CodePage();
		Windows1251CodePage& operator = (const Windows1251CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~Windows1251CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Windows1251>
	{
		typedef Windows1251CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_WINDOWS1251
