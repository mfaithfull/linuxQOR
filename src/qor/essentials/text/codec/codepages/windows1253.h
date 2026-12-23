// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/windows1253.md

#ifndef QOR_PP_H_TEXT_CODEC_WINDOWS1253
#define QOR_PP_H_TEXT_CODEC_WINDOWS1253

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) Windows1253CodePage : public CodePage< char8_t, Mib::Windows1253 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) Windows1253CodePage();
		Windows1253CodePage& operator = (const Windows1253CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~Windows1253CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Windows1253>
	{
		typedef Windows1253CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_WINDOWS1253
