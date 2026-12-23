// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/windows1250.md

#ifndef QOR_PP_H_TEXT_CODEC_WINDOWS1250
#define QOR_PP_H_TEXT_CODEC_WINDOWS1250

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) Windows1250CodePage : public CodePage< char8_t, Mib::Windows1250 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) Windows1250CodePage();
		Windows1250CodePage& operator = (const Windows1250CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~Windows1250CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Windows1250>
	{
		typedef Windows1250CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_WINDOWS1250
