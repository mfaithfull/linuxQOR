// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/windows1256.md

#ifndef QOR_PP_H_TEXT_CODEC_WINDOWS1256
#define QOR_PP_H_TEXT_CODEC_WINDOWS1256

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) Windows1256CodePage : public CodePage< char8_t, Mib::Windows1256 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) Windows1256CodePage();
		Windows1256CodePage& operator = (const Windows1256CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~Windows1256CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Windows1256>
	{
		typedef Windows1256CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_WINDOWS1256
