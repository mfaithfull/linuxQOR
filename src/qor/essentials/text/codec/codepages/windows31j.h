// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/codec/codepages/windows31j.md

#ifndef QOR_PP_H_TEXT_CODEC_WINDOWS31J
#define QOR_PP_H_TEXT_CODEC_WINDOWS31J

#include "../codepage.h"

namespace qor{

	class qor_pp_module_interface_gcc(QOR_CODEC) Windows31JCodePage : public CodePage< char8_t, Mib::Windows31J >
	{
	public:

		qor_pp_module_interface(QOR_CODEC) Windows31JCodePage();
		Windows31JCodePage& operator = (const Windows31JCodePage&) = delete;
		qor_pp_module_interface(QOR_CODEC) virtual ~Windows31JCodePage();

		qor_pp_module_interface(QOR_CODEC) virtual bool Encode(const CodePoint & codePoint, char8_t*& space, size_t& available) const override;
		qor_pp_module_interface(QOR_CODEC) virtual CodePoint Decode(const char8_t*& chars, size_t& available) const override;
    };

	template<>
	struct charset_of<Mib::Windows31J>
	{
		typedef Windows31JCodePage type;
	};

}//qor

#endif//QOR_PP_H_TEXT_CODEC_WINDOWS31J