// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/windows1258.md

#ifndef QOR_PP_H_TEXT_CODEC_WINDOWS1258
#define QOR_PP_H_TEXT_CODEC_WINDOWS1258

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) Windows1258CodePage : public CodePage< char8_t, Mib::Windows1258 >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) Windows1258CodePage();
		Windows1258CodePage& operator = (const Windows1258CodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~Windows1258CodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Windows1258>
	{
		typedef Windows1258CodePage type;
	};

}

#endif//QOR_PP_H_TEXT_CODEC_WINDOWS1258
