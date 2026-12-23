// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/windows1254.md

#ifndef QOR_PP_H_TEXT_CODEC_WINDOWS1254
#define QOR_PP_H_TEXT_CODEC_WINDOWS1254

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) Windows1254CodePage : public CodePage< char8_t, Mib::Windows1254 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) Windows1254CodePage();
		Windows1254CodePage& operator = (const Windows1254CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~Windows1254CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Windows1254>
	{
		typedef Windows1254CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_WINDOWS1254
